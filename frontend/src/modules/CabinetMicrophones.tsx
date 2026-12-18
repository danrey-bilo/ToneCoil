import { useEffect, useMemo, useRef, useState, type CSSProperties, type PointerEvent, type RefObject } from 'react';
import { createPortal } from 'react-dom';
import { send, type EquipmentPresentation, type EquipmentRect, type Field, type Slot, type Translate } from '../api';
import { clamp } from '../shared/clamp';
import { EquipmentSprite } from './EquipmentSprite';
import { MicrophoneChooser, type MicrophoneOption } from './MicrophoneChooser';

type Cabinet = Extract<EquipmentPresentation, { kind: 'cabinet' }>;
type Position = { x: number; y: number };
type Capture = Position & { index: number; name: string };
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

function readCaptures(items: readonly string[] | undefined, anchor: Position) {
  return (items ?? []).flatMap((label, index): Capture[] => {
    // The first two cabinet options inherit the profile or switch the capture off.
    if (index <= offIndex) return [];
    const match = label.match(/^(.+?) · X (\S+) Y (\S+) D /);
    const horizontal = Number(match?.[2]), vertical = Number(match?.[3]);
    if (!match || !Number.isFinite(horizontal) || !Number.isFinite(vertical))
      return [{ index, name: label, ...anchor }];
    return [{ index, name: match[1], x: clamp((horizontal + 1) / 2, 0, 1), y: clamp((1 - vertical) / 2, 0, 1) }];
  });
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

function chooserOptions(effectiveIndex: number, captures: Capture[], position: Position, sprites: Cabinet['sprites'], tr: Translate) {
  const available = new Map<string, Capture>();
  const distance = (point: Capture) => (point.x - position.x) ** 2 + (point.y - position.y) ** 2;
  for (const capture of captures) {
    const previous = available.get(capture.name);
    if (!previous || capture.index === effectiveIndex ||
      (previous.index !== effectiveIndex && distance(capture) < distance(previous)))
      available.set(capture.name, capture);
  }
  const options: MicrophoneOption[] = Array.from(available.values(), capture => ({
    value: capture.index, label: capture.name, selected: capture.index === effectiveIndex,
    image: microphoneFrame(sprites, capture.name)
  }));
  options.push({ value: offIndex, label: tr('cabinet.turnOff'), selected: effectiveIndex === offIndex });
  return options;
}

function Microphone({ area, slot, field, profileCapture, letter, spriteSheet, sprites, circle, generation, tr }: {
  area: RefObject<HTMLDivElement | null>; slot: Slot; field: Field; profileCapture: number;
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
  const [chooser, setChooser] = useState<Position>();
  const button = useRef<HTMLButtonElement>(null);
  const press = useRef<Press | null>(null);
  const hold = useRef<number | null>(null);
  const moved = useRef(false);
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
    setChooser(at);
  }

  function dismiss(restoreFocus: boolean) {
    setChooser(undefined);
    if (restoreFocus) button.current?.focus({ preventScroll: true });
  }

  function pointerPosition(event: PointerEvent<HTMLButtonElement>) {
    const active = press.current;
    const bounds = area.current?.getBoundingClientRect();
    if (!active || active.id !== event.pointerId || !bounds?.width || !bounds.height) return;
    const dx = event.clientX - active.pointer.x, dy = event.clientY - active.pointer.y;
    moved.current ||= Math.hypot(dx, dy) > 3;
    if (!moved.current) return;
    stopHold();
    if (movable)
      return withinCircle({ x: active.origin.x + dx / bounds.width, y: active.origin.y + dy / bounds.height }, circle);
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
    if (!x || !y || (Math.abs(committed.x - next.x) < 1e-8 && Math.abs(committed.y - next.y) < 1e-8)) return;
    setPending(x.value === next.x && y.value === next.y ? undefined : next);
    send('controlPair', { instance: slot.instance, key: x.key, secondKey: y.key, generation, value: [next.x, next.y] });
  }

  const dialog = button.current?.closest('dialog');
  return <>
    <button ref={button} type="button" className="equipment-mic" data-mic={letter} data-position={effectiveIndex}
      data-on={Boolean(capture)} data-movable={movable} data-dragging={Boolean(draft)}
      aria-label={title} aria-haspopup="menu" aria-expanded={Boolean(chooser)}
      style={{ left: position.x * 100 + '%', top: position.y * 100 + '%', '--capsule-offset': -offset + '%' } as CSSProperties}
      onContextMenu={event => {
        event.preventDefault();
        event.stopPropagation();
        const bounds = event.currentTarget.getBoundingClientRect();
        showChooser({ x: event.clientX || bounds.right, y: event.clientY || bounds.top });
      }}
      onClick={event => {
        if (event.detail !== 0 || chooser) return;
        const bounds = event.currentTarget.getBoundingClientRect();
        showChooser({ x: bounds.right, y: bounds.top });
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
        const current = pointerPosition(event);
        if (current) apply(current);
        finish();
      }}
      onPointerCancel={finish} onLostPointerCapture={finish}
      onKeyDown={event => {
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
      {frame && spriteSheet ? <EquipmentSprite frame={frame} className="equipment-mic-photo"/> :
        <span className="equipment-mic-fallback" aria-hidden="true"/>}
      <span className="equipment-mic-letter" aria-hidden="true">{letter}</span>
    </button>
    {chooser && dialog && createPortal(<MicrophoneChooser at={chooser} title={field.name} spriteSheet={spriteSheet}
      options={[{ value: 0, selected: field.value === 0, label: tr('cabinet.useProfile', {
        name: captures.find(item => item.index === profileCapture)?.name ?? tr('cabinet.off')
      }) }, ...chooserOptions(field.value, captures, position, spriteSheet ? sprites : undefined, tr)]}
      dismiss={dismiss} choose={value => {
        if (value !== field.value) send(field.kind, { instance: slot.instance, generation, key: field.key, value });
        dismiss(true);
      }}/>, dialog)}
  </>;
}

export function CabinetMicrophones({ slot, design, spriteSheet, generation, tr }: {
  slot: Slot; design: Cabinet; spriteSheet?: string; generation: string; tr: Translate;
}) {
  const profile = slot.fields.find(field => field.key === design.profileKey)?.value ?? 0;
  const profileCaptures = design.profileMics[profile] ?? [];
  const area = useRef<HTMLDivElement>(null);
  const [left, top, width, height] = design.area.map(value => value / 10 + '%');
  return <div ref={area} className="equipment-mic-area" style={{ left, top, width, height }}
    role="group" aria-label={tr('cabinet.microphonePositions')}>
    {design.micKeys.map((key, index) => {
      const field = slot.fields.find(item => item.key === key);
      if (!field) return null;
      const profileCapture = profileCaptures[index] ?? offIndex;
      return <Microphone key={key + ':' + profileCapture} area={area} slot={slot} field={field} profileCapture={profileCapture}
        letter={index === 0 ? 'A' : 'B'} spriteSheet={spriteSheet} sprites={design.sprites}
        circle={design.speakerCircles?.[index]} generation={generation} tr={tr}/>;
    })}
  </div>;
}
