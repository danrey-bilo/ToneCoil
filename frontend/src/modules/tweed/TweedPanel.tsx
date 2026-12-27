import { useLayoutEffect, useMemo, useRef, type CSSProperties, type PointerEvent } from 'react';
import { editor, send, type Slot, type Translate } from '../../api';
import { ids, initial } from './catalog';
import { asNative, asPanel, mapping } from './bindings';
import { mountSurface, models, type Device, type Surface } from './hardware';
import { tweedText } from './text';
import { usePanelHint } from '../hardware/Readout';
import './tweed.css';

export function tweedDevice(slot: Slot) {
  const name = ids[slot.id];
  return models.find(model => model.id === name);
}
type Props = {
  slot: Slot; tr: Translate; generation: string; model: Device; magnified?: boolean;
};

export function TweedPanel({slot,model,generation,tr,magnified}: Props) {
  const host=useRef<HTMLDivElement>(null);
  const viewport=useRef<HTMLDivElement>(null);
  const api=useRef<Surface | null>(null);
  const hint=usePanelHint(model.id);
  const map=useMemo(()=>mapping(model),[model]);
  const ready = slot.parametersReady && slot.fields.length>0;
  const target=useMemo(()=>({instance:slot.instance,generation}),[slot.instance,generation]);
  const current = asPanel(model,map,Object.fromEntries(slot.fields.map(f=>[f.key,f.value])),slot.bypassed);
  const latest = useRef(current);
  latest.current = current;
  const fields = useRef(slot.fields);
  fields.current = slot.fields;
  const drag = useRef({x:0,y:0});
  // Keep the native slot identity stable through control echoes and graph rebuilds.
  useLayoutEffect(()=>{
    if(!ready || !host.current)return;
    const defaults=asPanel(model,map,initial[model.id],false);
    const screen=mountSurface(host.current,model,latest.current,defaults,{
      hint, text:tweedText(tr,map,fields.current),
      change(changes){
        for(const [role,value] of Object.entries(changes)){
          if (role==='enabled'||role==='power') send('bypass',{...target,value:!value});
          else {
            const key=map.get(role);
            const field=fields.current.find(f=>f.key===key);
            if (!key||!field)continue;
            const converted=asNative(model.id,role,value);
            send(field.kind,{...target,key,value:converted});
          }
        }
      }
    });
    api.current=screen;
    const unsubscribe=model.id==='rack'?editor.on('live',live=>{
      screen.meter(live.muted ? -72 : Math.max(live.peaks[2]??-72,live.peaks[3]??-72));
    }):undefined;
    return ()=>{
      unsubscribe?.();
      screen.cleanup();
      api.current=null;
    };
  },[model,target,map,ready,hint,tr]);
  useLayoutEffect(()=>{
    api.current?.apply(current);
  });
  useLayoutEffect(()=>{
    const area=viewport.current;
    if(!area)return;
    const frame=requestAnimationFrame(()=>{
      area.scrollLeft=(area.scrollWidth-area.clientWidth)/2;
      area.scrollTop=(area.scrollHeight-area.clientHeight)*(model.kind==='amp'?.78:.4);
    });
    return ()=>cancelAnimationFrame(frame);
  },[model,magnified,ready]);
  function pan(event:PointerEvent<HTMLDivElement>){
    if(!magnified || !event.isPrimary || event.button!==0 ||
      event.nativeEvent.composedPath().some(el=>el instanceof HTMLButtonElement))return;
    const area=event.currentTarget;
    area.setPointerCapture(event.pointerId);
    drag.current={x:area.scrollLeft+event.clientX,y:area.scrollTop+event.clientY};
  }
  if(!ready)return <div className="equipment-retry">{tr('module.loadingControls')}</div>;
  const style={'--tw-ratio':model.w/model.h} as CSSProperties;
  return <section className="tw-panel" data-device={model.id} data-kind={model.kind}
    data-zoom={!!magnified} style={style} data-dialog-entry tabIndex={-1}>
    <div className="tw-main">
      <div className="tw-stage" ref={viewport} onPointerDown={pan} onPointerMove={event=>{
        const area=event.currentTarget;
        if(!area.hasPointerCapture(event.pointerId))return;
        area.scrollLeft=drag.current.x-event.clientX;
        area.scrollTop=drag.current.y-event.clientY;
      }}>
        <div ref={host} className="tw-hardware"/>
      </div>
    </div>
  </section>;
}
