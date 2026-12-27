import { Fragment, useLayoutEffect, useRef, useState, type CSSProperties, type PointerEvent } from 'react';
import { send, type ControlField, type EquipmentPresentation, type Slot, type Translate } from '../api';
import { clamp } from '../shared/clamp';
import { usePanelEdits } from './hardware/usePanelEdits';
import type { MicPicker } from './CabinetMicrophones';
import './microphoneLevels.css';

type Cabinet = Extract<EquipmentPresentation, { kind:'cabinet' }>;
type Props = {
  slot: Slot; design: Cabinet; generation: string; tr: Translate;
  menu?: MicPicker; setMenu(menu?: MicPicker): void; hidden?: boolean;
};

// Older controls start at silence. Newer controls reserve one extra value
// for the untouched microphone level stored in the cabinet profile.
const inherited = -62;
const silence = -61;
const minimumDb = -60;
const maximumDb = 6;

function levelField(slot: Slot, mic: string) {
  const key = mic + '.db';
  return slot.fields.find((field): field is ControlField =>
    field.kind === 'control' && field.key === key && field.max === maximumDb &&
    (field.min === silence || field.min === inherited));
}

export function hasMicrophoneLevels(slot: Slot, design: Cabinet) {
  return design.micKeys.every(key => {
    const level = levelField(slot, key);
    if (!level || (level.min === inherited && !design.profileMicDb10)) return false;
    return slot.fields.some(field => field.key === key && field.kind === 'choice');
  });
}

type Drag = { id:number; start:number; last:number; pos:number; value:number; frame?:number; sent?:number };

function profileDb(design: Cabinet, profile: number, index: number, selected: number) {
  const unconnectedDb10 = -2010;
  const tenth = design.profileMicDb10?.[profile]?.[index];
  if (tenth === undefined) return 0;
  // A capture explicitly plugged into an unconnected channel starts at unity.
  if (tenth === unconnectedDb10 && selected > 1) return 0;
  return normalize(tenth / 10);
}

// Each pair gives a level in dB and its position down the rail in percent.
const stops = [
  [maximumDb, 0], [3, 10], [0, 20], [-3, 30], [-6, 40], [-9, 48],
  [-12, 56], [-18, 65], [-24, 74], [-36, 83], [minimumDb, 92], [silence, 100]
];

function levelText(db: number, digits = 1) {
  if (db < minimumDb) return '−∞';
  return (db > 0 ? '+' : '') + db.toFixed(digits).replace('-', '−');
}

function curve(n:number, axis:0|1) {
  const j=1-axis;
  for(let i=1;i<stops.length;i++) {
    const a=stops[i-1], b=stops[i];
    if(axis?n<=b[axis]:n>=b[axis])
      return a[j]+(b[j]-a[j])*(n-a[axis])/(b[axis]-a[axis]);
  }
  return stops[stops.length-1][j];
}
function normalize(db: number) {
  if (db < (silence + minimumDb) / 2) return silence;
  return Math.round(clamp(db, minimumDb, maximumDb) * 10) / 10;
}
const fromPos = (p:number) => normalize(curve(clamp(p,0,100),1));
const toPos = (n:number) => curve(n,0);

function Scale() {
  return <div className="mic-scale" aria-hidden="true">
    {stops.map(([d,p],i)=><Fragment key={p}><span className="mic-mark" data-db={d} style={{top:p+'%'}}>
      {levelText(d, 0)}</span>{i<stops.length-1&&d!==minimumDb&&<i className="mic-sub" style={{top:((stops[i+1][1]+p)/2)+'%'}}/>}
    </Fragment>)}
  </div>;
}


// Process pointer motion as a single audition. Queue at most one DSP update per
// frame and only store the edited channel in the preset on release.
type FaderProps = {
  letter: string; off: boolean; tr: Translate; instance: string; generation: string;
  source: ControlField; other: ControlField; factory: number; write(field: ControlField, value: number): void;
};
function Level({letter,off,tr,instance,generation,source,other,factory,write}: FaderProps) {
  const [draft,setDraft] = useState<number>();
  const [entry,edit] = useState<string>();
  const gate = useRef<HTMLDivElement>(null);
  const moving = useRef<Drag|null>(null);
  const canceled = useRef(false);
  const level = source.value === inherited ? factory : normalize(source.value);
  const value = off ? silence : draft ?? level;
  const bindings = useRef({source,other,write,level});
  bindings.current = {source,other,write,level};
  const key = source.key, secondKey = other.key;
  const unit = tr('unit.decibels');
  const decimal = tr('preference.decimalSeparator');
  const display = levelText(value).replace('.', decimal);

  function update(n:number) {
    const {source,write} = bindings.current;
    if(n !== source.value)write(source,n);
  }
  function step(delta: number) {
    const current = bindings.current.level;
    if (current === silence && delta > 0) return update(minimumDb);
    if (current === minimumDb && delta < 0) return update(silence);
    update(normalize(current + delta));
  }
  function release(commit:boolean) {
    const hold = moving.current;
    if(!hold)return;
    moving.current = null;
    gate.current?.removeAttribute('data-moving');
    if(hold.frame!==undefined)cancelAnimationFrame(hold.frame);
    if(commit && hold.value!==hold.start)update(hold.value);
    if(hold.sent!==undefined)send('endControlPreview',{instance,key,secondKey});
    setDraft(undefined);
  }
  function preview(hold:Drag) {
    const n=fromPos(hold.pos);
    if(hold.value===n)return;
    hold.value=n;
    setDraft(n);
    if(hold.frame!==undefined)return;
    hold.frame=requestAnimationFrame(()=>{
      hold.frame=undefined;
      if(hold.sent===hold.value || moving.current!==hold)return;
      hold.sent=hold.value;
      send('previewControlPair',{instance,generation,key,secondKey,value:[hold.value,bindings.current.other.value]});
    });
  }
  useLayoutEffect(()=>{
    const rail=gate.current!;
    const path=rail.querySelector('.mic-path')!;
    const observer=new ResizeObserver(([entry])=>{
      const {width,height}=entry.contentRect;
      rail.setAttribute('aria-orientation',width>height?'horizontal':'vertical');
    });
    observer.observe(path);
    function wheel(e:WheelEvent) {
      if(off || e.ctrlKey || !e.deltaY || moving.current)return;
      e.preventDefault();
      step(-Math.sign(e.deltaY)*(e.shiftKey ? .1 : 1));
    }
    function cancel(){release(false)}
    function escape(e:KeyboardEvent) {
      if(e.key==='Escape'&&moving.current){e.preventDefault();e.stopPropagation();cancel()}
    }
    rail.addEventListener('wheel',wheel,{passive:false});
    window.addEventListener('keydown',escape,true);
    window.addEventListener('blur',cancel);
    return ()=>{
      cancel();
      observer.disconnect();
      rail.removeEventListener('wheel',wheel);
      window.removeEventListener('keydown',escape,true);
      window.removeEventListener('blur',cancel);
    };
  },[off,instance,generation,key,secondKey]);

  function drag(e:PointerEvent<HTMLDivElement>,start=false) {
    if(off || !e.isPrimary || (start && e.button!==0))return;
    const node=e.currentTarget;
    const r=node.querySelector('.mic-path')!.getBoundingClientRect();
    const vertical=r.height>r.width;
    const size=vertical?r.height:r.width;
    if(!size)return;
    const at=vertical?e.clientY-r.top:r.right-e.clientX;
    if(start){
      if(moving.current)return;
      node.focus({preventScroll:true});
      node.setPointerCapture(e.pointerId);
      node.setAttribute('data-moving','');
      const thumb=(e.target as Element).closest('.mic-cap');
      const pos=thumb||e.shiftKey?toPos(value):clamp(at/size*100,0,100);
      moving.current={id:e.pointerId,start:value,last:at,pos,value};
      if(!thumb&&!e.shiftKey)preview(moving.current);
      return;
    }
    const hold=moving.current;
    if(!hold || hold.id!==e.pointerId || hold.last===at)return;
    hold.pos=clamp(hold.pos+(at-hold.last)/size*(e.shiftKey?10:100),0,100);
    hold.last=at;
    preview(hold);
  }
  function finish(e:PointerEvent<HTMLDivElement>,cancel=false){
    if(moving.current?.id===e.pointerId)release(!cancel);
  }
  function commit(text:string) {
    const s=text.trim().replace(',','.').replace('−','-');
    if(!canceled.current && s){
      if (['-∞', '-inf', '∞'].includes(s)) update(silence);
      else if(Number.isFinite(Number(s)))update(normalize(Number(s)));
    }
    edit(undefined);
  }

  const label=tr('cabinet.micGain',{letter});
  return <>
    <div role="slider" className="mic-fader" ref={gate} aria-label={label} aria-disabled={off} data-parameter={key}
      title={off?tr('cabinet.off'):tr(source.min===inherited?'cabinet.micProfileHint':'cabinet.micLevelHint')}
      tabIndex={off?-1:0} aria-valuemin={silence} aria-valuemax={maximumDb} aria-valuenow={value}
      aria-valuetext={off?tr('cabinet.off'):display+' '+unit}
      style={{'--level':toPos(value)+'%'} as CSSProperties}
      onPointerDown={e=>drag(e,true)} onPointerMove={e=>drag(e)}
      onPointerUp={e=>{drag(e);finish(e)}} onPointerCancel={e=>finish(e,true)} onLostPointerCapture={e=>finish(e,true)}
      onDoubleClick={()=>{if(!off)update(source.min===inherited?inherited:0)}}
      onKeyDown={e=>{
        if(off||moving.current)return;
        switch(e.key){
          case 'ArrowUp':case 'ArrowRight':step(e.shiftKey ? .1 : 1);break;
          case 'ArrowDown':case 'ArrowLeft':step(e.shiftKey ? -.1 : -1);break;
          case 'PageUp':step(3);break;
          case 'PageDown':step(-3);break;
          case 'Home': update(silence); break;
          case 'End': update(maximumDb); break;
          case '0':update(0);break;
          default:return;
        }
        e.preventDefault();
        e.stopPropagation();
      }}>
      <div className="mic-path" data-layer="travel">
        <div className="mic-slot"><i/></div>
        <div className="mic-cap" data-layer="fader">
          <div className="mic-shoe"/><div className="mic-grip"><i/></div>
        </div>
      </div>
    </div>
    {entry!==undefined&&!off?

      <input className="mic-value" autoFocus aria-label={label+' · '+unit} inputMode="decimal" value={entry}
        onFocus={e=>e.target.select()} onBlur={e=>commit(e.target.value)}
        onChange={e=>edit(e.target.value)}
        onKeyDown={e=>{
          e.stopPropagation();
          if(e.key==='Enter'||e.key==='Escape'){
            e.preventDefault();
            canceled.current=e.key==='Escape';
            e.currentTarget.blur();
            gate.current?.focus({preventScroll:true});
          }
        }}/>:
      <button className="mic-value" type="button" disabled={off}
        title={tr('cabinet.micEntry')} aria-label={label+' · '+display+' '+unit+' · '+tr('cabinet.micEntry')}
        onClick={() => {
          canceled.current = false;
          edit(value < minimumDb ? '-∞' : value.toFixed(1).replace('.', decimal));
        }}>
        {off?tr('controls.off'):<>{display}<small>{unit}</small></>}
      </button>}
  </>;
}

// The strip's selector opens the same popup as the microphone. This keeps
// the capture nearest to the capsule and preserves each model's profile.
export function MicrophoneLevels({slot,design,generation,tr,menu,setMenu,hidden}: Props) {
  const { effective, write } = usePanelEdits(slot,generation);
  const profile=slot.fields.find(f=>f.key===design.profileKey)?.value??0;
  const levels = design.micKeys.map(key => levelField(effective, key)!);
  const strip=(i:number)=>{
    const letter=i===0?'A':'B';
    const key=design.micKeys[i];
    const field=slot.fields.find(f=>f.key===key)!;
    const selected=field.value || design.profileMics[profile]?.[i] || 1;
    const items=(field.kind==='choice'?field.captureItems:undefined)??field.items;
    const name=items?.[selected]?.split(' · X ')[0];
    const off=selected===1 || !name;
    const label=off?tr('controls.off'):name;
    return <section className="mic-strip" data-strip={letter} data-off={off}>
      <button className="mic-pick" type="button" aria-label={tr('tweed.microphone')+' '+letter+' · '+label}
        aria-haspopup="menu" aria-expanded={menu?.key===key&&!!menu.anchor}
        onClick={e=>{
          const anchor=e.currentTarget;
          const r=anchor.getBoundingClientRect();
          setMenu({key,anchor,at:{x:r.right-231,y:r.bottom-3}});
        }}>
        <b>{letter}</b>
        <span>{label}</span>
        <svg viewBox="0 0 12 8" aria-hidden="true"><path d="M1 1.5L6 6.5L11 1.5"/></svg>
      </button>
      {!hidden&&<Level letter={letter} off={off} tr={tr} instance={slot.instance} generation={generation}
        source={levels[i]} other={levels[1-i]} factory={profileDb(design,profile,i,field.value)} write={write}/>}
    </section>;
  };
  return <aside className="mic-desk" hidden={hidden} aria-label={tr('cabinet.micLevels')} style={{
    '--paint':'var(--mic-paint,url(/factory/hardware/stock/paint.webp))',
    '--brushed':'var(--mic-brushed,url(/factory/hardware/stock/brush.webp))',
    '--screw':'var(--mic-screw,url(/factory/hardware/parts/phillips.webp))'
  } as CSSProperties}>
    <h2>{tr('cabinet.micLevels')}</h2>
    <div className="mic-bank">
      {strip(0)}
      <Scale/>
      {strip(1)}
    </div>
  </aside>;
}
