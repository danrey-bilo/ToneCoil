import { loadHardwareFonts } from './fonts';
import { revealControl } from './revealControl';
import { HardwareControl } from './HardwareControl';
import { usePanelHint } from './Readout';
import { useCallback, useLayoutEffect, useMemo, useState, type CSSProperties, type SyntheticEvent } from 'react';
import { send, type EquipmentPart, type Slot, type Translate } from '../../api';
import { EquipmentSprite } from '../EquipmentSprite';
import { EquipmentViewport } from '../EquipmentViewport';
import { hasCompactCasting } from './CompactHardware';
import { equipmentBindings } from '../equipmentBindings';
import { type Conditions, type Design, POWER } from './design';
import { isMetalPedal } from './MetalPedals';
import { hasStudy } from './StudyHead';
import { Faceplate } from './Faceplate';
import { Lens } from './Parts';
import { usePanelEdits } from './usePanelEdits';
import './studio.css';
import './switches.css';

type Props = {
  slot: Slot; tr: Translate; generation: string; design: Design;
  equipment: Extract<EquipmentPart,{kind:'amp'}>; rear?: boolean; magnified?: boolean;
  selectors?: Map<string,number>; embedded?: boolean;
};

// Chromium may keep :focus-visible after Escape followed by a click on
// the same control. Keep keyboard focus, but remove its ring for pointer use.
function controlFocus(event: SyntheticEvent<HTMLElement>) {
  if (!(event.target instanceof Element)) return;
  event.target.closest('.hp-control,.hp-lamp-choice')?.toggleAttribute('data-pointer-focus',event.type==='pointerdown');
}

const controlFocusEvents = {
  onPointerDownCapture:controlFocus, onKeyDownCapture:controlFocus, onBlurCapture:controlFocus
};

export function Instrument({ slot, design, equipment, generation, tr, magnified, rear, selectors, embedded }: Props) {
  useLayoutEffect(loadHardwareFonts, []);
  const bindTouch = useCallback((surface: HTMLElement | null) => {
    const { slug } = design;
    if (!surface || (slug !== 'california-tweed' && slug !== 'mark-v' && !isMetalPedal(slug))) return;
    // A fast turn can be treated as a fling, consuming the next tap.
    // Only the captured control owns this drag. Leave taps and panning alone.
    const keepDrag = (event: TouchEvent) => {
      if (event.cancelable && event.target instanceof Element && event.target.closest('.hp-control.held'))
        event.preventDefault();
    };
    surface.addEventListener('touchmove', keepDrag, {passive:false});
    return () => surface.removeEventListener('touchmove', keepDrag);
  }, [design.slug]);
  const [failed,setFailed] = useState(false);
  const { effective, write } = usePanelEdits(slot,generation);
  const { fields, bound, cycling, disabled } = equipmentBindings(effective,equipment.sprites);
  const page = design.pages[Number(!!rear)] ?? design.pages[0];
  const [left,top,w,h] = page.crop;
  const ratio = w/h;
  const lamps = page.illumination;
  const illumination = lamps && (fields.get(lamps.enabled)?.value===1 ?
    fields.get(lamps.color)?.value===1?'red':'blue' : 'off');
  const side = rear ? 'rear' : 'front';
  const visible = (when: Conditions) => Object.entries(when).every(([key,v]) => fields.get(key)?.value===v);
  const rect = (x:number,y:number,width:number,height=width): CSSProperties => ({
    left:(x-left)/w*100+'%',top:(y-top)/h*100+'%',width:width/w*100+'%',height:height/h*100+'%'
  });
  const locate = (x:number,y:number,width:number,height=width) => rect(x-width/2,y-height/2,width,height);
  const show = usePanelHint(side);
  const fail=useCallback(()=>setFailed(true),[]);
  const { instance, id, name, bypassed } = slot;
  const panel = useMemo(() => ({
    slot: { instance, id, name, bypassed }, tr, show, write, selectors, crop: page.crop,
    bypass: () => send('bypass', { instance, generation, value: !bypassed })
  }), [instance, id, name, bypassed, generation, tr, show, write, selectors, page.crop]);
  if (failed) return <div className="equipment-retry">
    <p role="alert">{tr('equipment.artworkUnavailable')}</p>
    <button type="button" onClick={()=>setFailed(false)}>{tr('common.retry')}</button>
  </div>;
  const focusSpan = page.focusSpan;
  const valveSet = rear && design.slug === 'mark-v'
    ? fields.get('EL34_6L6_MesaMarkV')?.value ?? 1
    : rear && design.slug === 'triple-crown' ? fields.get('EL34_6L6_MesaTripleCrown')?.value : undefined;
  const body=<section ref={bindTouch} className="equipment-body hp-body" data-device="amp" data-side={side}
      data-hardware-id={design.slug} data-metal-pedal={isMetalPedal(design.slug)||undefined} data-study={hasStudy(design.slug)||undefined} data-compact={hasCompactCasting(design.slug)||undefined} data-mounted={slot.family==='Amp'?'head':'pedal'}
      {...(design.slug==='v3m' || design.slug==='hiamp' || design.slug==='jca100h' || design.slug==='powerball' || design.slug==='vh4' || design.slug==='jazz-combo' || design.slug==='mark-iic-plus'||(isMetalPedal(design.slug)||hasStudy(design.slug)) ? controlFocusEvents : {})}
      onFocusCapture={focusSpan ? event=>revealControl(event,w,focusSpan) : undefined}
      data-on={!slot.bypassed} data-illumination={illumination} data-dialog-entry tabIndex={-1}
      style={{'--art-ratio':ratio,
        '--m108-diode':design.slug==='mxr-m108'?'url("'+('/factory/hardware/stock/m108-diode.webp')+'")':undefined,
        '--shimmer-ring':design.slug==='shimmer'?'url("'+('/factory/hardware/stock/shimmer-ring.webp')+'")':undefined,
        '--shimmer-led':design.slug==='shimmer'?'url("'+('/factory/hardware/stock/shimmer-lens.webp')+'")':undefined,
        '--octave-ring':design.slug==='ultimate-octave'?'url("'+('/factory/hardware/stock/octave-ring.webp')+'")':undefined,
        '--octave-led':design.slug==='ultimate-octave'?'url("'+('/factory/hardware/stock/octave-lens.webp')+'")':undefined,
        '--jc-glass':design.slug==='jca100h'?'url("'+('/factory/hardware/stock/jc-glass.webp')+'")':undefined,
        '--jc-gloss':design.slug==='jca100h'?'url("'+('/factory/hardware/stock/jc-gloss.webp')+'")':undefined,
        '--jc-light':design.slug==='jca100h'?'url("'+('/factory/hardware/stock/jc-light.webp')+'")':undefined,
        '--hi-glass':design.slug==='hiamp'?'url("'+('/factory/hardware/stock/hi-glass.webp')+'")':undefined,
        '--hi-gloss':design.slug==='hiamp'?'url("'+('/factory/hardware/stock/hi-gloss.webp')+'")':undefined,
        '--hi-filament':design.slug==='hiamp'?'url("'+('/factory/hardware/stock/hi-filament.webp')+'")':undefined,
        '--driver-led':design.slug==='tube-driver'?'url("'+('/factory/hardware/stock/driver-lens.webp')+'")':undefined,
        '--red-pilot':design.slug==='super-sonic'?'url("'+('/factory/hardware/stock/pilot.webp')+'")':undefined,
        '--equipment-sprites':slot.equipmentSpritesUrl ? 'url("'+slot.equipmentSpritesUrl+'")' : undefined} as CSSProperties}>
      <Faceplate embedded={embedded}
        valveSet={valveSet}
        powered={design.slug==='powerball'||design.slug==='mark-iic-plus'||hasStudy(design.slug) ? !slot.bypassed : undefined} art={slot.equipmentUrl!} page={page} design={design} fail={fail}/>
      {!slot.bypassed && page.glows.map(({rect:box,sprite,when})=>{
        const frame = equipment.sprites?.[sprite];
        if (!frame || !visible(when)) return null;
        return <span key={sprite} data-layer="valves" className="hp-valves" data-light={sprite}
          style={rect(...box)}><EquipmentSprite frame={frame} className="equipment-overlay"/></span>;
      })}
      <div className="hp-lamps" data-layer="indicators">
        {page.lamps.map(({ x,y,d,color,when,mounting,otherwise,independent },i)=>{
          const on=visible(when);
          return <Lens key={i} style={locate(x,y,d,mounting==='slot'?d*.61:d)}
            active={(independent || !slot.bypassed) && (on||Boolean(otherwise))}
            wired={design.slug==='v3m'||hasStudy(design.slug) ? on : undefined}
            color={(!on && otherwise)||color} mounting={mounting}/>;
        })}
      </div>
      {page.controls.map((spec, i) => {
        const { key } = spec;
        const field = bound.get(key) ?? fields.get(key);
        if (!field && (key !== POWER || !slot.canBypass)) return null;
        const identity = [side, i, field?.key ?? key].join(':');
        const linked = field && spec.option === field.value ? cycling.get(spec.option + '.' + key)?.field : undefined;
        return <HardwareControl key={identity} panel={panel} spec={spec} field={field}
          linked={linked} disabled={disabled.has(key)}/>;
      })}
      {page.lamps.map(({ choice }) => {
        if (!choice) return null;
        const { key, option, area } = choice;
        const field = fields.get(key);
        if (field?.kind !== 'choice' || !field.items?.[option]) return null;
        const selected = field.value === option;
        const label = field.name + ' · ' + field.items[option];
        return <button key={key + ':' + option} type="button" className="hp-lamp-choice"
          data-action="lamp-choice" aria-label={label} aria-pressed={selected}
          disabled={disabled.has(key)} style={rect(...area)}
          onFocus={event => { if (event.currentTarget.matches(':focus-visible')) show(label); }}
          onClick={() => {
            if (!selected) write(field,option);
            show(label);
          }}/>;
      })}
    </section>;
  return embedded ? body : <EquipmentViewport magnified={magnified} name={tr('equipment.pan')}
    ratio={ratio} rear={!!rear}>{body}</EquipmentViewport>;
}
