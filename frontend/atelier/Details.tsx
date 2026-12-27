import { useState } from 'react';
import { type Design } from '../src/modules/hardware/design';
import { type Change, type Group, type Value, types } from '../src/modules/hardware/layout';
import { asChange, checked, readValue, propsFor, titles, type Property } from './adjust';
import { partNames } from './LightTable';

type Hierarchy={group:Group;index:number};
type Props={
  design:Design; page:number; selection:Hierarchy;
  choose(value:Hierarchy):void; update(change:Change):void; revert(change:Change):void;
  changed:boolean; openPart(id:string):void; highlight(visible:boolean):void; focus:boolean;
};

const trim=(v:string)=>v.replace(/^@power$/,'Питание').replace(/_[A-Za-z0-9._-]+$/,'')
  .replace(/([a-z])([A-Z])/g,'$1 $2');

function NumberInput({prop,value,set}: {prop:Property;value:number;set(v:Value):void}) {
  const [draft,setDraft]=useState<string>();
  const {min,max,step,label}=prop;
  function apply(text:string){
    const number=Number(text);
    if(text!=='' && Number.isFinite(number))set(Math.min(max!,Math.max(min!,number)));
    setDraft(undefined);
  }
  return <label className="number">
    <span>{label}</span>
    <input type="number" step={step} min={min} max={max} value={draft??+value.toFixed(3)}
      onChange={e=>{
        const text=e.currentTarget.value;
        setDraft(text);
        if(text!=='' && +text>=min! && +text<=max!)set(+text);
      }}
      onBlur={e=>apply(e.currentTarget.value)}
      onKeyDown={e=>{if(e.key==='Enter')e.currentTarget.blur();}}/>
    <input type="range" min={min} max={max} value={value} step={step} aria-label={label}
      onChange={e=>set(+e.currentTarget.value)}/>
  </label>;
}

export function Details({design,page,selection,choose,update,revert,changed,openPart,highlight,focus}:Props){
  const view=design.pages[page];
  const {group,index}=selection;
  const entry=asChange(design.slug,page,group,index);
  const props=propsFor(design,page,group,index);
  const part=view[group][index];
  const fixture:Record<string,string>={screw:'phillips',jack:'jack',din:'din5',iec:'mains'};
  const plate='key' in part?part.dial??part.foot:group==='fittings'&&'type' in part?fixture[part.type]:undefined;
  function field(prop:Property){
    const value=readValue(design,entry,prop);
    const set=(v:Value)=>update(checked({...entry,set:{[prop.key]:v}}));
    if(prop.options)return <label key={prop.key}>{prop.label}
      <select value={value} onChange={e=>set(e.currentTarget.value)}>
        {prop.options.map(m=><option key={m} value={m}>{prop.key==='dial'?partNames[m]:m}</option>)}
      </select>
    </label>;
    if(prop.text)return <label key={prop.key}>{prop.label}
      <input type="text" maxLength={80} value={value} onChange={e=>set(e.currentTarget.value)}/>
    </label>;
    if(prop.color)return <label className="tint" key={prop.key}>{prop.label}
      <input type="color" value={String(value).slice(0,7)} onChange={e=>set(e.currentTarget.value)}/>
    </label>;
    return <NumberInput key={entry.ref+prop.key} prop={prop} value={Number(value)} set={set}/>;
  }
  return <section className="details">
    <div className="more"><h2>Деталь</h2>
      <button className="plain" aria-pressed={focus} onClick={()=>highlight(!focus)}>{focus?'Скрыть контур':'Показать контур'}</button>
    </div>
    <select aria-label="Группа" value={group} onChange={e=>choose({group:e.currentTarget.value as Group,index:0})}>
      {types.filter(k=>view[k].length).map(k=><option value={k} key={k}>{titles[k]} · {view[k].length}</option>)}
    </select>
    <select aria-label="Деталь" value={index} onChange={e=>choose({group,index:+e.currentTarget.value})}>
      {view[group].map((p,i)=>{
        const desc='key' in p?trim(p.key)+(p.option!==undefined?' · '+p.option:'')
          :'text' in p?p.text:'bounds' in p?p.metal:'mounting'in p?p.mounting+' · '+p.color:p.type;
        return <option value={i} key={i}>{String(i+1).padStart(2,'0')} · {desc}</option>;
      })}
    </select>
    <div className="stack props">{props.map(field)}</div>
    <div className="more">
      {plate?<button className="plain" onClick={()=>openPart(plate)}>Материал ↗</button>:<span/>}
      <button className="plain" disabled={!changed} onClick={()=>revert(entry)}>Вернуть деталь</button>
    </div>
  </section>;
}
