import { useLayoutEffect, useState } from 'react';
import type { Slot, Field } from '../src/api';
import { isCabinetStudy } from '../src/modules/hardware/cabinetStudies';
import type { Finish } from './optics';

declare global {
  interface Window {
    ToneCoilArt: {slots:Record<string,Slot>; finishes:Record<string,Finish>};
  }
}
function model(kind:'nam'|'ir'):Slot {
  const level:Field={kind:'control',key:'output_db',min:-60,max:12,step:.1,value:0,unit:'dB',name:'Выход'};
  const mode:Field={kind:'choice',key:'nam_mode',name:'Режим',items:['Full','Lite'],value:0};
  const peaks=Array.from({length:96},(_,n)=>Math.exp(-n/21)*(.25+.75*Math.abs(Math.cos(n*1.76))));
  return {
    ...window.ToneCoilArt.slots['ds-1'],id:kind,instance:kind,localAudio:true,
    family:kind.toUpperCase(),name:kind==='nam'?'NAM · Studio Lead':'IR · Studio 4×12',
    panel:undefined, collection:'Локальные модели',version:undefined,iconUrl:undefined,
    fields:kind==='nam'?[level,mode]:[level],irPreview:peaks,namFormat:'Full/Lite',irSeconds:.16,irChannels:2
  };
}
export const library:Record<string,Slot>={...window.ToneCoilArt.slots,nam:model('nam'),ir:model('ir')};
export const families=['Crimson Flight','Sunset Drive','Iron Horizon','Velvet Room','Tweed Custom','California Drive','Metal Pedals','Локальные модели'];
export type Side = 'front'|'rear'|'mics';
export const labels={front:'Панель',rear:'Задняя панель',mics:'Динамики'};
export function sides(slug:string):Side[] {
  const eq=library[slug].panel?.equipment;
  const options:Side[]=['front'];
  if(eq?.kind==='cabinet')return isCabinetStudy(slug)?['mics','rear']:['mics'];
  if((eq?.kind==='combo'?eq.amp:eq)?.flip)options.push('rear');
  if(eq?.kind==='combo')options.push('mics');
  return options;
}

type Command={action:string; instance:string; value:number|boolean|[number,number]|null;key?:string;secondKey?:string};

// Echo only well-formed edits on the mounted fixture. No plug-ins or sound
// devices are loaded, and the original JSON is never mutated.
export function useSlot(initial:Slot) {
  const [slot,setSlot]=useState(initial);
  useLayoutEffect(()=>{
    // Swapping the local preset replaces the preview state as one unit.
    setSlot(initial);
    function echo(event:Event){
      const {action,instance,key,secondKey,value}=(event as CustomEvent<Command>).detail;
      if(instance!==initial.instance)return;
      if(action==='bypass'&&typeof value==='boolean'){
        setSlot(s=>({...s,bypassed:value}));return;
      }
      // The control itself draws the live drag. An audition is only for
      // the audio engine. Echoing it here would commit it even on Escape.
      if(!['control','choice','controlPair'].includes(action))return;
      setSlot(s=>({...s,fields:s.fields.map((field,i)=>{
        if(field.key!==key && field.key!==secondKey)return field;
        const next=value===null?initial.fields[i].value:Array.isArray(value)?value[Number(field.key===secondKey)]:value;
        return typeof next==='number' && Number.isFinite(next) ? {...field,value:next}:field;
      })}));
    }
    window.addEventListener('studio-edit',echo);
    return ()=>window.removeEventListener('studio-edit',echo);
  },[initial]);
  return slot;
}
export function download(url:string,name:string){
  const link=document.createElement('a');
  link.href=url;
  link.download=name;
  link.click();
}
export function saveJson(input:unknown,name:string){
  const url=URL.createObjectURL(new Blob([JSON.stringify(input,null,2)+'\n'],{type:'application/json'}));
  download(url,name+'.json');
  window.setTimeout(()=>URL.revokeObjectURL(url),2000);
}
