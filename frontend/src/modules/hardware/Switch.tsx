import { useLayoutEffect, useRef, useState, type CSSProperties, type KeyboardEvent } from 'react';
import { type Field, type Slot, type Translate } from '../../api';
import { POWER, type Color, type Control } from './design';
import { controlName, switchPositions } from './controlName';
import { detentKey } from './detents';
import { useLever } from './useLever';
import { pressTravel } from './lighting';
import { bindTread } from './tread';
import { ToggleImage } from './Parts';

type SwitchProps = {
  slot: Pick<Slot, 'instance' | 'name' | 'bypassed'>; spec: Control; field?: Field; linked?: Field; disabled: boolean; tr: Translate;
  style: CSSProperties; selectors?: Map<string, number>;
  update(field: Field, value: number): void;
  bypass(): void;
  show(info: string): void;
};
const modes: Color[] = ['green','amber','red'];

export function Switch({ slot, spec, field, linked, disabled, selectors, style, tr,
  update, bypass, show }: SwitchProps) {
  const button = useRef<HTMLButtonElement>(null);
  const { type, key, option, flip } = spec;
  const power = key === POWER;
  const items = switchPositions(spec, field, tr);
  const source = power ? Number(!slot.bypassed) : field?.value ?? 0;
  const channel = option !== undefined;
  const split = type==='override' || type==='select';
  const owner = slot.instance+'/'+key;
  const [armed,setArmed] = useState(() => selectors?.get(owner) ?? 0);
  const count = split || channel ? 2 : field?.items?.length ?? 2;
  const selected = source===2 ? armed : source;
  const value = type==='override' ? Number(source===2) : type==='select' ? selected
    : channel ? Number(source===option) : source;
  const label = power && (type==='pad'||type==='foot') ? slot.name+' · '+tr(slot.bypassed?'board.bypassed':'board.on')
    : type==='override' ? tr('equipment.channelNumber', { n: 3 })
    : type==='select' ? tr('equipment.pickChannel')
    : controlName(spec.legend, power ? tr('equipment.ampPower') : field?.name ?? '');
  const position = channel ? items?.[option] : type==='override' ? (value ? items?.[2] : tr('equipment.pickChannel')) :
    type==='select' ? items?.[selected] : items?.[value];
  const title = [label,position,linked?.items?.[linked.value]].filter(Boolean).join(' · ');
  const hint = spec.hintOnFocus ? title : undefined;
  useLayoutEffect(() => {
    // Use the acknowledged switch position, including host bypass changes.
    if (hint && button.current === document.activeElement) show(hint);
  }, [hint,show]);
  const lever = ['lever','override','select','slide'].includes(type);
  const nextDirection = flip ? 1 : -1;
  const top = flip ? 0 : count-1;
  const directional = lever || type==='rocker' || type==='paddle';
  const stops = {value,count,top,horizontal:spec.horizontal,linear:type==='slide',touchRelease:spec.touchRelease};
  const hand = useLever(button,directional,stops,change);
  const angle = hand.value/(count-1);
  const active = !disabled && !slot.bypassed && value!==0;
  const lamp = linked ? modes[linked.value] ?? 'red' : spec.accent ?? 'red';

  useLayoutEffect(() => {
    if (type !== 'select' || source === 2) return;
    selectors?.set(owner,source);
    setArmed(source);
  },[type,source,selectors,owner]);

  useLayoutEffect(() => {
    const element = button.current;
    if (element && type==='pad')
      return spec.filmedTread ? bindTread(element) : pressTravel(element);
  },[type,spec.filmedTread]);

  function change(index: number) {
    if (disabled || index<0 || index>=count) return;
    if (power) { if (index!==value) bypass(); return; }
    if (!field) return;
    if (channel) {
      if (linked && linked.items?.length) {
        const mode=(linked.value+1)%linked.items.length;
        update(linked,mode);
        show([label,position,linked.items[mode]].join(' · '));
      } else if (option!==source) {
        update(field,option);
        show(title);
      }
      return;
    }
    if (index===value) return;
    if (type==='select') {
      selectors?.set(owner,index);
      setArmed(index);
      if (source===2) { show(label+' · '+items?.[index]); return; }
    }
    const next=type==='override' ? (index ? 2 : selectors?.get(owner) ?? selected) : index;
    update(field,next);
    if (!hint) show(label+' · '+(items?.[next] ?? next));
  }

  function keyboard(event: KeyboardEvent<HTMLButtonElement>) {
    // Key repeat on Enter must not repeatedly change the bypass state.
    const singlePress=spec.singlePress || type==='pad' || type==='foot' || type==='push' || type==='channel';
    if (singlePress && event.repeat && (event.key==='Enter'||event.key===' ')) {
      event.preventDefault();
      return;
    }
    if (channel || directional || event.ctrlKey || event.metaKey || event.altKey) return;
    // The software selector reads from left to right. A physical toggle
    // uses the top stop for Home, but the leftmost option starts this row.
    const next = spec.visual==='gcb95-mode' && event.key==='Home' ? 0
      : spec.visual==='gcb95-mode' && event.key==='End' ? count-1
      : detentKey(stops,event.key);
    if (next === undefined) return;
    event.preventDefault();
    event.stopPropagation();
    change(next);
  }
  return <button type="button" ref={button} disabled={disabled}
    className={'hp-control hp-'+type+(power?' equipment-power':'')}
    data-layer="switch" data-parameter={field?.key} data-option={option}
    data-gripped={hand.dragging && (spec.lever?.startsWith('jet-')||spec.lever?.startsWith('hi-')||spec.lever?.startsWith('mark-')||spec.lever==='tc-power'||spec.lever==='v3-toggle'||!!spec.ribbed||spec.rocker==='v3-power'||spec.rocker==='power-amber') || undefined}
    data-lever={lever?(split?type:'mode'):undefined} data-position={value}
    data-state={source} data-power={power||undefined} style={style}
    aria-label={title} aria-pressed={count===2 ? value===1 : undefined} title={title}
    onFocus={hint ? () => show(hint) : spec.visual || spec.filmedTread ? () => show('') : undefined}
    onKeyDown={keyboard}
    onClick={directional ? undefined : event => {
      if(spec.visual==='gcb95-mode' && event.detail>0){
        const tiles=event.currentTarget.querySelectorAll<HTMLElement>('[data-mode-index]');
        for(const tile of tiles){
          const {left,right}=tile.getBoundingClientRect();
          if(event.clientX>=left&&event.clientX<right){
            change(Number(tile.dataset.modeIndex));
            return;
          }
        }
      }
      change((value+nextDirection+count)%count);
    }}>
    <ToggleImage state={flip?1-angle:angle} spec={spec} dragging={hand.dragging}
      lit={active} lamp={lamp} label={field?.name}/>
  </button>;
}
