import { cabinetStudies, isCabinetStudy } from './hardware/cabinetStudies';
import { useEffect, useLayoutEffect, useMemo, useRef, useState, type CSSProperties, type PointerEvent, type RefObject } from 'react';
import { createPortal } from 'react-dom';
import { send, type EquipmentPresentation, type EquipmentRect, type Field, type Slot, type Translate } from '../api';
import { clamp } from '../shared/clamp';
import { EquipmentSprite } from './EquipmentSprite';
import { MicrophoneChooser, type MicrophoneOption } from './MicrophoneChooser';
import { baffleFor, projection, type Baffle } from './hardware/baffles';
import { axialStand } from './hardware/lead';
import { MicBody, MicCable, microphonePhoto, rigGeometry } from './hardware/MicrophoneRig';

type Cabinet = Extract<EquipmentPresentation, { kind: 'cabinet' }>;
type Position = { x: number; y: number };
type Capture = Position & { index: number; name: string };
export type MicPicker = { key: string; at: Position; pending?: boolean; anchor?: HTMLButtonElement };
type Press = { id: number; origin: Position; pointer: Position };
type Audition = {
  frame: number | null;
  active?: { instance: string; key: string; secondKey: string };
  last?: Position;
};
const holdDelay = 480;
const offIndex = 1;

function microphoneFrame(sprites: Cabinet['sprites'], name: string) {
  const frame = sprites?.[name.toLowerCase().replace(/[^a-z0-9]+/g, '-')];
  return Array.isArray(frame) ? frame : undefined;
}

function readCapture(label: string, index: number, anchor: Position): Capture {
  const match = label.match(/^(.+?) · X (\S+) Y (\S+) D /);
  const horizontal = Number(match?.[2]), vertical = Number(match?.[3]);
  if (!match || !Number.isFinite(horizontal) || !Number.isFinite(vertical))
    return { index, name: label, ...anchor };
  return { index, name: match[1], x: clamp((horizontal + 1) / 2, 0, 1), y: clamp((1 - vertical) / 2, 0, 1) };
}

export function readCaptures(items: readonly string[] | undefined, anchor: Position) {
  // The first two cabinet options inherit the profile or switch the capture off.
  return (items ?? []).flatMap((label, index) =>
    index <= offIndex ? [] : [readCapture(label, index, anchor)]);
}

function center(circle: EquipmentRect): Position {
  return { x: (circle[0] + circle[2] / 2) / 1000, y: (circle[1] + circle[3] / 2) / 1000 };
}

function withinCircle(point: Position, circle?: EquipmentRect): Position {
  if (!circle) return { x: clamp(point.x, 0, 1), y: clamp(point.y, 0, 1) };
  const origin = center(circle);
  const x = point.x - origin.x, y = point.y - origin.y;
  const length = Math.hypot(x / (circle[2] / 2000), y / (circle[3] / 2000));
  return length > 1 ? { x: origin.x + x / length, y: origin.y + y / length } : point;
}

function stopAudition(audition: Audition) {
  if (audition.frame !== null) cancelAnimationFrame(audition.frame);
  if (audition.active) send('endControlPreview', audition.active);
  audition.frame = null;
  audition.active = undefined;
  audition.last = undefined;
}

export function chooserOptions(effectiveIndex: number, captures: Capture[], position: Position, sprites: Cabinet['sprites'], tr: Translate, preferred?: number, recallProfileMic = false) {
  const available = new Map<string, Capture>();
  const distance = (point: Capture) => (point.x - position.x) ** 2 + (point.y - position.y) ** 2;
  for (const capture of captures) {
    const previous = available.get(capture.name);
    // Some profiles were recorded at exactly the same x/y. Returning to the
    // same capsule there should not pick a different recording by file order.
    const tied = capture.index === preferred && previous &&
      previous.x === capture.x && previous.y === capture.y;
    if (!previous || capture.index === effectiveIndex ||
      (previous.index !== effectiveIndex && (tied || distance(capture) < distance(previous))))
      available.set(capture.name, capture);
  }
  // A capsule may be recorded on both sides of a divided cabinet.
  // Switching back to the profile's capsule should restore its own take.
  // Keep the current selection and any manually placed coordinates intact.
  if (recallProfileMic) {
    const original = captures.find(capture => capture.index === preferred);
    if (original && available.get(original.name)?.index !== effectiveIndex)
      available.set(original.name, original);
  }
  const options: MicrophoneOption[] = Array.from(available.values(), capture => ({
    value: capture.index, label: capture.name, selected: capture.index === effectiveIndex,
    image: microphoneFrame(sprites, capture.name)
  }));
  options.push({ value: offIndex, label: tr('cabinet.turnOff'), selected: effectiveIndex === offIndex });
  return options;
}

// A player can drag the lower end of a microphone until its diaphragm
// leaves a magnified view. Do not pan while the pointer is captured.
// Once the gesture commits, reveal the capsule using the shortest scroll.
function revealCapsule(control: HTMLButtonElement | null) {
  const pane = control?.closest<HTMLElement>('.equipment-viewport[data-magnified=true]');
  if (!control || !pane) return;
  requestAnimationFrame(() => {
    if (!control.isConnected || control.dataset.dragging === 'true' || pane.dataset.magnified !== 'true') return;
    const mark = control.querySelector('.hp-contact')?.getBoundingClientRect();
    if (!mark) return;
    const frame = pane.getBoundingClientRect();
    const shift = (pos: number, size: number) => {
      const room = Math.min(size * .44, mark.width * .55 + 7);
      return pos - clamp(pos, room, size - room);
    };
    const left = shift(mark.left + mark.width / 2 - frame.left - pane.clientLeft, pane.clientWidth);
    const top = shift(mark.top + mark.height / 2 - frame.top - pane.clientTop, pane.clientHeight);
    if (Math.abs(left) < 1 && Math.abs(top) < 1) return;
    const reduce = matchMedia('(prefers-reduced-motion: reduce)').matches;
    pane.scrollBy({left, top, behavior: reduce ? 'instant' : 'smooth'});
  });
}

function Microphone({ area, rect, face, menu, setMenu, slot, field, profileCapture, reverse, letter, spriteSheet, sprites, circle, generation, tr }: {
  rect: EquipmentRect; face?: Baffle;
  menu?: MicPicker; setMenu(menu?: MicPicker): void;
  area: RefObject<HTMLDivElement | null>; slot: Slot; field: Field; profileCapture: number; reverse: boolean;
  letter: 'A' | 'B'; spriteSheet?: string; sprites?: Record<string, EquipmentRect>; circle?: EquipmentRect;
  generation: string; tr: Translate;
}) {
  const captureItems = (field.kind === 'choice' ? field.captureItems : undefined) ?? field.items;
  const anchor = useMemo(() => circle ? center(circle) : { x: letter === 'A' ? .25 : .75, y: .5 }, [circle, letter]);
  const captures = useMemo(() => readCaptures(captureItems, anchor), [captureItems, anchor]);
  const effectiveIndex = field.value || profileCapture;
  const capture = captures.find(point => point.index === effectiveIndex);
  const image = capture ?? captures.find(point => point.index === profileCapture) ?? captures[0];
  const coordinate = (key: string) => slot.fields.find(item =>
    item.key === key && item.kind === 'control' && item.min <= 0 && item.max >= 1);
  const x = coordinate(field.key + '.x');
  const y = coordinate(field.key + '.y');
  const [draft, setDraft] = useState<Position>();
  const [pending, setPending] = useState<Position>();
  const chooser=menu?.key===field.key && !menu.pending ? menu.at : undefined;
  const button = useRef<HTMLButtonElement>(null);
  const press = useRef<Press | null>(null);
  const hold = useRef<number | null>(null);
  const moved = useRef(false);
  const firstMoved = useRef(false);
  const audition = useRef<Audition>({ frame: null });

  useEffect(() => { setPending(undefined); }, [effectiveIndex, x?.value, y?.value]);
  useEffect(() => {
    const preview = audition.current;
    return () => {
      if (hold.current !== null) window.clearTimeout(hold.current);
      stopAudition(preview);
    };
  }, []);

  if (!image) return null;
  const measured = withinCircle(capture ?? anchor, circle);
  const selectedPosition = withinCircle({
    x: x && x.value >= 0 ? x.value : measured.x,
    y: y && y.value >= 0 ? y.value : measured.y,
  }, circle);
  const committed = pending ?? selectedPosition;
  const position = draft ?? committed;
  const movable = Boolean(capture && x && y);
  const frame = microphoneFrame(sprites, image.name);
  const title = field.name + ' · ' + (capture ? capture.name : tr('cabinet.off'));
  // Current sheets align the photographed capsule to 20% from the left.
  const capsule = (x || y || circle || !frame) ? 20 : 5.75;
  const offset = letter === 'A' ? 100 - capsule : capsule;
  const placement=projection(face,rect,circle,letter==='A'?0:1);
  const projected=placement.project(position);
  const rig = face && capture ? rigGeometry(face,rect,letter,capture.name,projected,reverse) : undefined;
  const add = face && !capture;
  const label = face ? tr('tweed.microphone')+' '+letter : field.name;
  const preferred = isCabinetStudy(face?.slug) || face?.slug === 'satch-60' || face?.slug === 'satch-green' || face?.slug === 'hiwatt-cab' || face?.slug === 'mesa-cab' || face?.slug === 'jazz-combo' ? profileCapture : undefined;
  const recallProfileMic = face && cabinetStudies[face.slug]?.recallProfileMic;
  const options = () => chooserOptions(effectiveIndex, captures, position, spriteSheet ? sprites : undefined, tr, preferred, recallProfileMic)
    .map(option => {
      const photo = face && microphonePhoto(option.label);
      return photo ? { ...option, photo, image: undefined } : option;
    });

  function stopHold() {
    if (hold.current === null) return;
    window.clearTimeout(hold.current);
    hold.current = null;
  }

  function finish() {
    stopHold();
    stopAudition(audition.current);
    press.current = null;
    setDraft(undefined);
  }

  function showChooser(at: Position) {
    finish();
    setMenu({key:field.key,at});
  }

  function dismiss(restoreFocus: boolean) {
    setMenu(undefined);
    if (restoreFocus) (menu?.anchor ?? button.current)?.focus({ preventScroll: true });
  }

  function pointerPosition(event: PointerEvent<HTMLButtonElement>) {
    const active = press.current;
    const bounds = area.current?.getBoundingClientRect();
    if (!active || active.id !== event.pointerId || !bounds?.width || !bounds.height) return;
    const dx = event.clientX - active.pointer.x, dy = event.clientY - active.pointer.y;
    moved.current ||= Math.hypot(dx, dy) > 3;
    if (!moved.current) return;
    stopHold();
    if (movable) {
      const offset=placement.delta({x:dx/bounds.width,y:dy/bounds.height});
      return withinCircle({ x:active.origin.x+offset.x, y:active.origin.y+offset.y },circle);
    }
  }

  function auditionPosition(next: Position) {
    if (!x || !y) return;
    const keys = { instance: slot.instance, key: x.key, secondKey: y.key };
    const preview = audition.current;
    if (preview.frame !== null) cancelAnimationFrame(preview.frame);
    preview.frame = requestAnimationFrame(() => {
      preview.frame = null;
      if (preview.last?.x === next.x && preview.last.y === next.y) return;
      preview.active = keys;
      preview.last = next;
      send('previewControlPair', { ...keys, generation, value: [next.x, next.y] });
    });
  }

  function apply(next: Position) {
    if (!x || !y) return;
    // A fast preview can echo the same value before release. Visibility
    // depends on the gesture, even when there is no second edit to send.
    if (axialStand(face?.slug)) revealCapsule(button.current);
    if (Math.abs(committed.x - next.x) < 1e-8 && Math.abs(committed.y - next.y) < 1e-8) return;
    setPending(x.value === next.x && y.value === next.y ? undefined : next);
    send('controlPair', { instance: slot.instance, key: x.key, secondKey: y.key, generation, value: [next.x, next.y] });
  }

  function restore() {
    setMenu(undefined);
    if (!movable || !x || !y) return;
    setPending(undefined);
    if (axialStand(face?.slug)) revealCapsule(button.current);
    if (x.value < 0 && y.value < 0) return;
    send('controlPair', { instance: slot.instance, key: x.key, secondKey: y.key, generation, value: [-1, -1] });
  }

  // Inside the host the menu must share the native dialog's top layer.
  // The standalone workshop mounts the same control in a regular document.
  const popupHost = chooser && (button.current?.closest('dialog') ?? button.current?.ownerDocument.body);
  return <>
    {rig && <MicCable rig={rig} letter={letter} moving={Boolean(draft)}/>}
    <button ref={button} type="button" className={add?'hp-add':rig?'equipment-mic hp-rig':'equipment-mic'}
      data-axial={axialStand(face?.slug) || undefined}
      data-mic={letter} data-letter={letter} data-position={effectiveIndex} data-key={add?'add-'+letter:'mic-'+letter}
      data-capsule={rig?.slug} data-x={position.x} data-y={position.y}
      data-photo-x={projected.x} data-photo-y={projected.y}
      data-on={Boolean(capture)} data-movable={movable} data-dragging={Boolean(draft)}
      aria-label={add?tr('tweed.chooseMic')+' '+letter:title} aria-haspopup="menu" aria-expanded={Boolean(chooser && !menu?.anchor)}
      title={add?tr('tweed.chooseMic')+' '+letter:label+' · '+(capture?.name??tr('cabinet.off'))}
      style={add ? {left:letter==='A'?'17%':'83%'} : rig ? rig.style : {
        left: position.x * 100 + '%', top: position.y * 100 + '%', '--capsule-offset': -offset + '%'
      } as CSSProperties}
      onContextMenu={event => {
        event.preventDefault();
        event.stopPropagation();
        const bounds = event.currentTarget.getBoundingClientRect();
        showChooser({ x: event.clientX || bounds.right, y: event.clientY || bounds.top });
      }}
      onClick={event => {
        if (event.detail === 1) firstMoved.current = moved.current;
        if ((event.detail !== 0 && !add) || chooser) return;
        const bounds = event.currentTarget.getBoundingClientRect();
        showChooser({ x: bounds.right, y: bounds.top });
      }}
      onDoubleClick={event => {
        event.preventDefault();
        if (!moved.current && !firstMoved.current) restore();
      }}
      onPointerDown={event => {
        if (event.button !== 0 || !event.isPrimary || press.current) return;
        moved.current = false;
        const pointer = { x: event.clientX, y: event.clientY };
        press.current = { id: event.pointerId, origin: position, pointer };
        event.currentTarget.focus({ preventScroll: true });
        event.currentTarget.setPointerCapture(event.pointerId);
        hold.current = window.setTimeout(() => showChooser(pointer), holdDelay);
      }}
      onPointerMove={event => {
        const current = pointerPosition(event);
        if (current) {
          setDraft(current);
          auditionPosition(current);
        }
      }}
      onPointerUp={event => {
        if (press.current?.id !== event.pointerId) return;
        const current = pointerPosition(event);
        if (current) apply(current);
        if (!add && !moved.current && !chooser) {
          const at = { x: event.clientX, y: event.clientY };
          setMenu({key:field.key,at,pending:true});
        }
        finish();
      }}
      onPointerCancel={finish} onLostPointerCapture={finish}
      onKeyDown={event => {
        if (movable && (event.key === 'Home' || event.key === 'End')) {
          event.preventDefault();
          event.stopPropagation();
          if (event.key === 'Home') apply(anchor);
          else restore();
          return;
        }
        if (event.key === 'ContextMenu' || (event.shiftKey && event.key === 'F10')) {
          event.preventDefault();
          const bounds = event.currentTarget.getBoundingClientRect();
          showChooser({ x: bounds.right, y: bounds.top });
          return;
        }
        if (event.key === 'Escape' && press.current) {
          event.preventDefault();
          event.stopPropagation();
          finish();
          return;
        }
        const dx = event.key === 'ArrowLeft' ? -1 : event.key === 'ArrowRight' ? 1 : 0;
        const dy = event.key === 'ArrowUp' ? -1 : event.key === 'ArrowDown' ? 1 : 0;
        if (!movable || (!dx && !dy)) return;
        event.preventDefault();
        const step = event.shiftKey ? .002 : .015;
        apply(withinCircle({ x: position.x + dx * step, y: position.y + dy * step }, circle));
      }}>
      {add ? '+ '+letter : rig ? <MicBody name={capture!.name} letter={letter} frame={frame} lead={rig.lead}/> : <>
        {frame && spriteSheet ? <EquipmentSprite frame={frame} className="equipment-mic-photo"/> :
          <span className="equipment-mic-fallback" aria-hidden="true"/>}
        <span className="equipment-mic-letter" aria-hidden="true">{letter}</span>
      </>}
    </button>
    {chooser && popupHost && createPortal(<MicrophoneChooser at={chooser} title={label} spriteSheet={spriteSheet}
      options={options()}
      dismiss={dismiss} choose={value => {
        const index=value===profileCapture ? 0 : value;
        if (index !== field.value) send(field.kind, { instance: slot.instance, generation, key: field.key, value:index });
        dismiss(true);
      }}/>, popupHost)}
  </>;
}

export function CabinetMicrophones({ slot, design, spriteSheet, generation, tr, magnified, menu, setMenu }: {
  menu?: MicPicker; setMenu: React.Dispatch<React.SetStateAction<MicPicker | undefined>>;
  magnified?: boolean;
  slot: Slot; design: Cabinet; spriteSheet?: string; generation: string; tr: Translate;
}) {
  const profile = slot.fields.find(field => field.key === design.profileKey)?.value ?? 0;
  const profileCaptures = design.profileMics[profile] ?? [];
  const face = baffleFor(slot.id);
  // Rehang the pair on a capture change only, including manual coordinates
  // from a saved preset. Dragging a diaphragm never flips either stand.
  const hangKey = face?.slug === 'super-sonic' ? [slot.instance, profile, ...design.micKeys.map((key, index) =>
    slot.fields.find(f => f.key === key)?.value || profileCaptures[index] || offIndex)].join('/') : '';
  function hangPair() {
    const [a, b] = hangKey ? design.micKeys.map((key, index) => {
      const field = slot.fields.find(f => f.key === key);
      const selected = field?.value || profileCaptures[index] || offIndex;
      if (!field || selected <= offIndex) return;
      const items = (field.kind === 'choice' ? field.captureItems : undefined) ?? field.items;
      if (!items?.[selected]) return;
      const circle = design.speakerCircles?.[index];
      const recorded = readCapture(items[selected], selected, circle ? center(circle) : {x: .5, y: .5});
      const manual = (axis: 'x' | 'y') => {
        const coordinate = slot.fields.find(item => item.key === key + '.' + axis);
        return coordinate && coordinate.value >= 0 ? coordinate.value : recorded[axis];
      };
      const position = withinCircle({x: manual('x'), y: manual('y')}, circle);
      return projection(face, design.area, circle, index).project(position);
    }) : [];
    return { key: hangKey, reverse: !!a && !!b && b.x < a.x - .009 };
  }
  const [stand, setStand] = useState(hangPair);
  if (stand.key !== hangKey) setStand(hangPair());
  const reverse = stand.reverse;
  // A single owner for A and B, including the double-click grace period.
  // An unrelated click must cancel a pending menu before it can steal focus.
  useLayoutEffect(()=>{setMenu(undefined);},[magnified,slot.instance,profile]);
  useLayoutEffect(()=>{
    if(!menu?.pending)return;
    const cancel=()=>setMenu(current=>current===menu?undefined:current);
    const timer=window.setTimeout(()=>{
      setMenu(current=>current===menu?{...menu,pending:false}:current);
    },245);
    window.addEventListener('pointerdown',cancel,true);
    window.addEventListener('keydown',cancel,true);
    window.addEventListener('resize',cancel);
    window.addEventListener('blur',cancel);
    return ()=>{
      window.clearTimeout(timer);
      window.removeEventListener('pointerdown',cancel,true);
      window.removeEventListener('keydown',cancel,true);
      window.removeEventListener('resize',cancel);
      window.removeEventListener('blur',cancel);
    };
  },[menu]);
  const area = useRef<HTMLDivElement>(null);
  const [left, top, width, height] = design.area.map(value => value / 10 + '%');
  return <div ref={area} className="equipment-mic-area" style={{ left, top, width, height }}
    role="group" aria-label={tr('cabinet.microphonePositions')}>
    {design.micKeys.map((key, index) => {
      const field = slot.fields.find(item => item.key === key);
      if (!field) return null;
      const profileCapture = profileCaptures[index] ?? offIndex;
      return <Microphone key={key + ':' + profileCapture} area={area} menu={menu} setMenu={setMenu} rect={design.area} face={face} reverse={reverse}
        slot={slot} field={field} profileCapture={profileCapture}
        letter={index === 0 ? 'A' : 'B'} spriteSheet={spriteSheet} sprites={design.sprites}
        circle={design.speakerCircles?.[index]} generation={generation} tr={tr}/>;
    })}
  </div>;
}
