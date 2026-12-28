import { useCallback, useState, type CSSProperties, type SyntheticEvent, type PointerEvent } from 'react';
import { needsModuleRelease, send, type EquipmentPoint, type EquipmentPart, type EquipmentPresentation, type EquipmentRect, type Field, type Slot, type Translate } from '../api';
import { Rotary } from './Rotary';
import { useFieldEdit } from './useFieldEdit';
import { EquipmentLever, hasLever } from './EquipmentLever';
import { equipmentBindings } from './equipmentBindings';
import { EquipmentSprite, frameSize } from './EquipmentSprite';
import { CabinetMicrophones, type MicPicker } from './CabinetMicrophones';
import { MicrophoneLevels, hasMicrophoneLevels } from './MicrophoneLevels';
import { EquipmentViewport } from './EquipmentViewport';
import { TweedPanel, tweedDevice } from './tweed/TweedPanel';
import type { Design } from './hardware/design';
import { drawingFor, instruments } from './hardware/registry';
import { Instrument } from './hardware/Instrument';
import { CabinetArt } from './hardware/CabinetArt';
import { baffleFor } from './hardware/baffles';
import { isCabinetStudy } from './hardware/cabinetStudies';
import './equipment.css';

export function equipmentFor(slot: Slot | undefined) {
  if (!slot?.equipmentUrl || slot.missing || slot.parametersFailed || needsModuleRelease(slot.revisionIssue))
    return undefined;
  // An incompatible factory revision can still expose its parameters in the inspector.
  if (instruments.has(slot.id) && !drawingFor(slot)) return undefined;
  return slot.panel?.equipment;
}

const pointStyle = ([x, y]: EquipmentPoint) => ({ left: x / 10 + '%', top: y / 10 + '%' });
const regionStyle = (rect: EquipmentRect) => ({
  ...pointStyle([rect[0] + rect[2] / 2, rect[1] + rect[3] / 2]), ...frameSize(rect)
});
type Amp = Extract<EquipmentPresentation, { kind: 'amp' }>;

type InstrumentProps = { slot: Slot; tr: Translate; generation: string; toggle(): void };

function AmpControl({ slot, field: source, name, generation, point, sprites, sweep, tr, unavailable }: {
  slot: Slot; field: Field; name: string; generation: string; point: EquipmentPoint;
  sprites: Amp['sprites']; sweep?: number; tr: Translate; unavailable: boolean;
}) {
  const { field, update } = useFieldEdit(source, slot.instance, generation);
  const options = field.items;
  if (options?.length !== 2) {
    const motion = (['dial', 'counter', 'fader'] as const).find(type => sprites?.[type + '.' + name]);
    const frame = motion ? sprites?.[motion + '.' + name] : options ? sprites?.mode : sprites?.knob;
    return <Rotary slot={slot} field={field} update={update} point={point}
      frame={frame} motion={motion} sweep={sweep} tr={tr}/>;
  }
  const slide = sprites?.['slide.' + name];
  const state = ((unavailable || slot.bypassed) && sprites?.['dark.' + name])
    || sprites?.[(field.value === 1 ? 'on.' : 'off.') + name];
  const text = field.name + ' · ' + (options[field.value] ?? '');
  return <button type="button" className="equipment-anchor equipment-rocker"
    data-parameter={field.key} data-photo={Boolean(state || sprites?.bright)}
    style={{ ...pointStyle(point), ...(state && frameSize(state)) }}
    aria-label={field.name} aria-pressed={!unavailable && field.value === 1} title={unavailable ? field.name : text}
    disabled={unavailable} data-slide={!!slide}
    onKeyDown={event => {
      if (!slide || !['ArrowLeft', 'ArrowRight'].includes(event.key)) return;
      event.preventDefault();
      update(event.key === 'ArrowLeft' ? 0 : 1);
    }}
    onClick={() => update(field.value === 0 ? 1 : 0)}>
    {state ? <EquipmentSprite frame={state} className="equipment-overlay"/>
      : sprites?.bright ? <EquipmentSprite frame={sprites.bright} className="equipment-rocker-photo"/> : <i aria-hidden="true"/>}
  </button>;
}

function AmpFace({ slot, tr, generation, toggle, design, spriteSheet, rear, flip, selectors }: InstrumentProps & {
  selectors?: Map<string, number>;
  design: Amp; spriteSheet?: string; rear: boolean; flip(): void;
}) {
  const turn = rear ? design.flip?.front : design.flip?.back;
  const turnLabel = rear ? tr('equipment.showFront') : tr('equipment.showRear');
  const onSide = (point: EquipmentPoint) => !design.flip || (point[1] >= 500) === rear;
  const sprites = spriteSheet ? design.sprites : undefined;
  const indicators = sprites && !rear ? design.indicators : undefined;
  const power = slot.bypassed ? sprites?.powerOff : sprites?.powerOn;
  const pilot = slot.bypassed ? sprites?.pilotOff : sprites?.pilotOn;
  const { fields, bound, cycling, disabled } = equipmentBindings(slot, sprites);
  const sweeps = new Map<string, number>();
  const lamps = [];
  for (const [name, region] of Object.entries(sprites ?? {})) {
    const dial = /^dial(\d{1,3})\.(.+)$/.exec(name);
    if (dial && +dial[1] > 0 && +dial[1] <= 360) sweeps.set(dial[2], +dial[1]);
    if (slot.bypassed || !name.startsWith('lamp.') || !onSide([region[0], region[1]])) continue;
    const condition = name.slice(5);
    const frame = sprites?.['lit.' + condition];
    const terms = condition.split('.');
    if (frame && terms.length % 2 === 0 && terms.every((term, i) =>
      i % 2 === 1 || fields.get(term)?.value === Number(terms[i + 1]))) {
      lamps.push(<span key={name} data-light={condition} className="equipment-anchor equipment-indicator" style={regionStyle(region)}>
        <EquipmentSprite frame={frame} className="equipment-overlay"/>
      </span>);
    }
  }
  const bright = indicators && sprites?.bright && slot.fields.find(field => field.items?.length === 2
    && Object.prototype.hasOwnProperty.call(design.anchors, field.key));
  return <>
    {!rear && !slot.bypassed && sprites?.grille && sprites.grilleOn &&
      <span className="equipment-anchor equipment-indicator" style={regionStyle(sprites.grille)}>
        <EquipmentSprite frame={sprites.grilleOn} className="equipment-overlay"/>
      </span>}
    {lamps}
    {Object.entries(design.anchors).map(([key, point]) => {
      const field = bound.get(key) ?? fields.get(key);
      if (!field || !onSide(point)) return null;
      const options = field.items;
      if (sprites && hasLever(sprites, key, field))
        return <EquipmentLever key={key} name={key} field={field} point={point} frames={sprites}
          generation={generation} slot={slot} selectors={selectors}/>;
      if (sprites && options?.length && options.every((_, i) =>
        sprites['option.' + i + '.' + key] && sprites['active.' + i + '.' + key])) {
        return options.map((option, i) => {
          const suffix = i + '.' + key;
          const selected = i === field.value;
          const cycle = selected ? cycling.get(suffix) : undefined;
          const linked = cycle?.field;
          const label = [field.name, option, linked?.items?.[linked.value]].filter(Boolean).join(' · ');
          const choose = () => {
            const target = linked ?? field;
            const value = linked?.items?.length ? (linked.value + 1) % linked.items.length : i;
            send(target.kind, { instance: slot.instance, generation, key: target.key, value });
          };
          return <button key={suffix} type="button" className="equipment-anchor equipment-rocker"
            style={regionStyle(sprites['option.' + suffix])} data-photo="true" data-parameter={field.key} data-option={i}
            aria-label={label} aria-pressed={selected} title={label}
            onClick={choose}>
            {selected && !slot.bypassed && <EquipmentSprite frame={cycle?.frame ?? sprites['active.' + suffix]} className="equipment-overlay"/>}
          </button>;
        });
      }
      return <AmpControl key={key + ':' + field.key} name={key} field={field} slot={slot}
        point={point} generation={generation} sprites={sprites} sweep={sweeps.get(key)}
        tr={tr} unavailable={disabled.has(key)}/>;
    })}
    {indicators && bright && <span className="equipment-bright-lens"
      style={pointStyle(indicators[bright.value === 1 ? 1 : 2])} aria-hidden="true"/>}
    {indicators && sprites?.lamp && <span className="equipment-lamp" style={pointStyle(indicators[0])}
      data-on={!slot.bypassed} aria-hidden="true">
      <EquipmentSprite frame={sprites.lamp}/>
    </span>}
    {indicators && pilot && <span className="equipment-anchor" style={{ ...pointStyle(indicators[0]), ...frameSize(pilot) }}>
      <EquipmentSprite frame={pilot} className="equipment-overlay"/>
    </span>}
    {slot.canBypass && !sprites?.toolbarPower && onSide(design.power) && <button className="equipment-anchor equipment-rocker equipment-power" type="button"
      data-photo={Boolean(power || sprites?.power)} data-lamp={Boolean(power || (indicators && sprites?.lamp))}
      style={{ ...pointStyle(design.power), ...(power && frameSize(power)) }} aria-pressed={!slot.bypassed}
      aria-label={tr('equipment.ampPower')} title={tr('equipment.ampPower')}
      onClick={toggle}>
      {power ? <EquipmentSprite frame={power} className="equipment-overlay"/>
        : sprites?.power ? <EquipmentSprite frame={sprites.power} className="equipment-rocker-photo"/> : <i aria-hidden="true"/>}
    </button>}
    {turn && <button type="button" className="equipment-turn" onClick={flip}
      data-action={rear ? 'show-front' : 'show-rear'}
      aria-label={turnLabel} title={turnLabel}
      style={{ left: turn[0] / 10 + '%', top: turn[1] / 10 + '%', ...frameSize(turn) }}/>}
  </>;
}

type PanelProps = {
  slot: Slot; generation: string; tr: Translate;
  drawing?: Design;
  speaker?: boolean;
  levelsHidden?: boolean;
  rear?: boolean;
  magnified?: boolean;
  selectors?: Map<string, number>;
};

// Explicit focus keeps arrow controls available after a captured drag.
// Chromium can inherit the previous keyboard ring on that same focus call.
function microphoneFocus(event: SyntheticEvent<HTMLDivElement>) {
  if (!(event.target instanceof Element)) return;
  const control = event.target.closest('.mic-fader, .hp-rig');
  if (!control) return;
  if (event.type === 'keydown' && control.matches("[data-moving], [data-dragging='true']")) return;
  control.toggleAttribute('data-pointer-focus', event.type === 'pointerdown');
}

const microphoneFocusEvents = {
  // Emulated mouse hover may linger on the last strip after a touchscreen
  // gesture. Use the actual pointing device on hybrid displays.
  onPointerOverCapture: (event: PointerEvent<HTMLDivElement>) => {
    event.currentTarget.toggleAttribute('data-touch', event.pointerType === 'touch');
  },
  onPointerDownCapture: microphoneFocus,
  onKeyDownCapture: microphoneFocus,
  onBlurCapture: microphoneFocus
};

function EquipmentFace({ slot, equipment, art, spriteSheet, cropTop = 0, generation, tr, magnified, levelsHidden, selectors, drawing: override }: PanelProps & {
  equipment: EquipmentPart; art?: string; spriteSheet?: string; cropTop?: number;
}) {
  const [rear, setRear] = useState(false);
  const [menu, setMenu] = useState<MicPicker>();
  const [failedArt, setFailedArt] = useState<string>();
  const [ratio, setRatio] = useState(equipment.kind === 'amp' ? 4 : 4 / 3);
  const failCabinet=useCallback(()=>setFailedArt(art),[art]);
  if (!art || failedArt === art) return <div className="equipment-retry">
    <p role="alert">{tr('equipment.artworkUnavailable')}</p>
    {art && <button type="button" onClick={() => setFailedArt(undefined)}>{tr('common.retry')}</button>}
  </div>;
  const twoSided = equipment.kind === 'amp' && !!equipment.flip;
  const baffle = equipment.kind === 'cabinet' ? baffleFor(slot.id) : undefined;
  if (baffle) cropTop = 0;
  const aspect = baffle?.ratio ?? ratio;
  const visible = twoSided ? .5 : 1 - cropTop / 1000;
  const top = twoSided ? (rear ? .5 : 0) : cropTop / 1000;
  const toggle = () => send('bypass', { instance: slot.instance, value: !slot.bypassed, generation });
  const body=<section className="equipment-body" data-precision={equipment.kind === 'amp' && !!equipment.sprites?.photoControls}
      data-device={equipment.kind} data-cropped={visible < 1} data-baffle={baffle?.slug}
      data-side={twoSided ? (rear ? 'rear' : 'front') : undefined}
      data-dialog-entry tabIndex={-1} style={{
        '--art-ratio': aspect / visible,
        '--equipment-sprites': spriteSheet ? 'url("' + spriteSheet + '")' : undefined
      } as CSSProperties}>
      <div className="equipment-frame" style={{ height: 100 / visible + '%', top: -100 * top / visible + '%' }}>
        {baffle && equipment.kind==='cabinet' ?
          <CabinetArt face={baffle} art={art} fail={failCabinet}/> :
          <img src={art} alt={slot.name} draggable={false} onError={() => setFailedArt(art)}
          onLoad={event => {
            const { naturalWidth, naturalHeight } = event.currentTarget;
            setRatio(naturalWidth / naturalHeight);
          }}/>}
        {equipment.kind === 'amp'
          ? <AmpFace selectors={selectors} slot={slot} tr={tr} generation={generation} toggle={toggle} design={equipment} spriteSheet={spriteSheet}
              rear={rear} flip={() => setRear(current => !current)}/>
          : <CabinetMicrophones menu={menu} setMenu={setMenu} slot={slot} design={equipment} magnified={magnified} generation={generation} tr={tr} spriteSheet={spriteSheet}/>}
      </div>
    </section>;
  const combo=slot.panel?.equipment;
  const drawing=baffle?.mount && (override ?? drawingFor(slot));
  let viewport;
  if (baffle && drawing && combo?.kind==='combo' && slot.equipmentUrl) {
    const [, ,fw,fh]=drawing.pages[0].crop;
    const height=1/aspect;
    const total=baffle.mount==='inset'?height:height+fh/fw-.002;
    viewport=<EquipmentViewport magnified={magnified} name={tr('equipment.pan')} ratio={1/total} rear={false} fitOnResize>
      <section className="equipment-body hp-combo" data-model={baffle.slug} data-mount={baffle.mount}
        style={{'--art-ratio':1/total} as CSSProperties}>
        <div className="hp-stack-top">
          <Instrument embedded slot={slot} equipment={combo.amp} generation={generation} tr={tr} design={drawing}
            selectors={selectors}/>
        </div>
        <div className="hp-stack-bottom" style={{height:height/total*100+'%'}}>{body}</div>
      </section>
    </EquipmentViewport>;
  } else {
    viewport=<EquipmentViewport magnified={magnified} name={tr('equipment.pan')} ratio={aspect} rear={rear}
      fitOnResize={!!baffle}>{body}</EquipmentViewport>;
  }
  if (equipment.kind !== 'cabinet' || !hasMicrophoneLevels(slot,equipment)) return viewport;
  return <div className="mic-stage" data-mixer={!levelsHidden}
    {...(isCabinetStudy(baffle?.slug) ? microphoneFocusEvents : {})}>
    {viewport}
    <MicrophoneLevels slot={slot} design={equipment} generation={generation} tr={tr} hidden={levelsHidden}
      menu={menu} setMenu={setMenu}/>
  </div>;
}

export function EquipmentPanel({ equipment, ...props }: PanelProps & { equipment: EquipmentPresentation }) {
  const { slot } = props;
  if (equipment.kind==='combo' && props.speaker)
    return <EquipmentFace key="cabinet" {...props} equipment={equipment.cabinet} art={slot.cabinetUrl}
      spriteSheet={slot.cabinetSpritesUrl} cropTop={equipment.cabinetCropTop}/>;
  const tweed = tweedDevice(slot);
  if (tweed) return <TweedPanel key={tweed.id} {...props} model={tweed}/>;
  const face=equipment.kind==='combo'?equipment.amp:equipment;
  const design=props.drawing ?? drawingFor(slot);
  if (design && face.kind==='amp' && slot.equipmentUrl)
    return <Instrument key={slot.instance} {...props} equipment={face} design={design}/>;
  return <EquipmentFace {...props} equipment={face} art={slot.equipmentUrl} spriteSheet={slot.equipmentSpritesUrl}/>;
}
