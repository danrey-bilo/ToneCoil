import { useLayoutEffect, useMemo, useRef, useState, type MouseEvent } from 'react';
import { translator } from '../src/i18n';
import { CabinetSurface } from '../src/modules/hardware/CabinetSurface';
import { baffleFor } from '../src/modules/hardware/baffles';
import { EquipmentPanel } from '../src/modules/EquipmentPanel';
import { PanelFeedback, PanelReadout } from '../src/modules/hardware/Readout';
import { AudioPanel } from '../src/modules/AudioPedal';
import { type Change, type Group, withChanges } from '../src/modules/hardware/layout';
import saved from '../src/modules/hardware/changes.json';
import { type Box } from '../src/modules/hardware/design';
import { library, useSlot, labels, sides, type Side } from './bridge';
import { drawings, merge, asChange, same, inspect } from './adjust';
import { Details } from './Details';
import { Layers } from './Layers';

const tr=translator('ru');
const fixed=saved as Change[];
type Props = {
  slug:string; side:Side; setSide(value:Side):void; changes:Change[]; update(value:Change[]):void;
  openPart(value:string):void; message(value:string):void; grid:boolean; toggleGrid():void;
};
type Item={group:Group;index:number};
type Bounds = { x:number;y:number; w?:number; h?:number; d?:number; size?:number; width?:number; bounds?:Box };
function box(p:Bounds|{bounds:Box}):Box{
  if(p.bounds)return p.bounds;
  const item=p as Bounds;
  const w=item.w??item.d??item.width??48;
  const h=item.h??item.d??item.size??24;
  return [item.x-w/2,item.y-h/2,w,h];
}

export function Bench({slug,side,setSide,changes,update,openPart,message,grid,toggleGrid}:Props){
  const area=useRef<HTMLDivElement>(null);
  const slot=useSlot(library[slug]);
  const selectors=useMemo(()=>new Map<string,number>(),[slot.instance]);
  const options=sides(slug);
  const [focus,highlight]=useState(false);
  const [selection,select]=useState<Item>({group:'controls',index:0});
  const page=Number(side==='rear');
  const template=drawings.get(slug);
  const design=useMemo(()=>template && withChanges(template,merge(fixed,changes)),[template,changes]);
  const view=side==='mics'?undefined:design?.pages[page];
  const entry=view&&asChange(slug,page,selection.group,selection.index);
  const issues=useMemo(()=>inspect(merge(fixed,changes)),[changes]);
  const equipment=slot.panel?.equipment;
  const rearCabinet=side==='rear' && equipment?.kind==='cabinet' && baffleFor(slot.id);
  function choose(value:Item){select(value);highlight(true);}
  function pick(e:MouseEvent){
    if(!view||!e.altKey||!area.current)return;
    const rect=area.current.querySelector('.hp-body')?.getBoundingClientRect();
    if(!rect)return;
    e.preventDefault();
    e.stopPropagation();
    const [x,y,w,h]=view.crop;
    const u=(e.clientX-rect.x)/rect.width*w+x,v=(e.clientY-rect.y)/rect.height*h+y;
    const candidates=([selection.group,'controls','print','lamps','fittings','plates'] as Group[])
      .flatMap((group,priority)=>view[group].map((p,index)=>{
        const [l,t,a,b]=box(p);
        const ux=Math.abs(u-l-a/2),uy=Math.abs(v-t-b/2);
        const distance=(ux/(a/2+5))**2+(uy/(b/2+5))**2;
        return {group,index,score:distance+priority*.04+(group==='plates'?.39:0)};
      }));
    const best=candidates.sort((a,b)=>a.score-b.score)[0];
    if(best && best.score<1.6)choose({group:best.group,index:best.index});
  }
  useLayoutEffect(()=>{
    const body=area.current?.querySelector<HTMLElement>('.hp-body');
    if(!body || !focus || !view)return;
    const target=view[selection.group][selection.index];
    const [x,y,w,h]=view.crop;
    const [l,t,a,b]=box(target);
    const marker=document.createElement('span');
    marker.className='highlight';
    marker.setAttribute('aria-hidden','true');
    Object.assign(marker.style,{left:(l-x)/w*100+'%',top:(t-y)/h*100+'%',width:a/w*100+'%',height:b/h*100+'%'});
    body.appendChild(marker);
    return ()=>marker.remove();
  },[focus,selection,view]);
  const panel={slot,generation:'preview',tr};
  return <>
    <PanelFeedback>
    <div className="work-area">
      <div className="desk-tools">
        {options.length>1?<div className="tabs">{options.map(option=>
          <button key={option} data-side-tab={option} aria-pressed={side===option} onClick={()=>{
            select({group:'controls',index:0});highlight(false);setSide(option);
          }}>{labels[option]}</button>)}</div>:
          <small className="tag">{slot.collection} &nbsp; / &nbsp; {slot.family}</small>}
        <button className="tool" aria-pressed={grid} onClick={toggleGrid}>
          <svg width="16" height="16" viewBox="0 0 16 16" stroke="currentColor" fill="none" aria-hidden>
            <rect x="1" y="1" width="14" height="14" rx="1"/><path d="M1 6H15M1 10H15M6 1V15M10 1V15"/>
          </svg>Сетка</button>
      </div>
      <div className="stage" data-grid={grid} ref={area} onClickCapture={pick}
        onPointerDownCapture={e=>{if(view && e.altKey){e.preventDefault();e.stopPropagation();}}}>
        <div className="mat">
          {rearCabinet?
            <section className="equipment-body cabinet-on-bench" data-side="rear" data-baffle={slug}
              style={{aspectRatio:rearCabinet.ratio,width:'calc(min(94cqw, 89cqh * '+rearCabinet.ratio+') * var(--zoom))'}}>
              <CabinetSurface face={rearCabinet} side="rear" fail={()=>message('Не удалось прочитать заднюю панель.')}/>
            </section>:
          equipment?<EquipmentPanel {...panel} drawing={design} equipment={equipment} speaker={side==='mics'}
            rear={side==='rear'} selectors={selectors}/>:
            <AudioPanel {...panel} kind={slug==='nam'?'nam':'ir'}
              changeModel={()=>message('Демонстрационная модель. Выбрать собственный файл можно в ToneCoil.')}/>}
        </div>
      </div>
      <div className="note">
        <PanelReadout/>
        {issues.length?<span role="alert">{issues[0]}</span>:view?
          <span><kbd>Alt</kbd> + щелчок для выбора · <kbd>Ctrl</kbd> поворот по кругу · <kbd>Shift</kbd> точная настройка</span>:
          rearCabinet?<span>Проверяйте крепления, проёмы и маркировку. Видимость деталей меняется в списке слоёв.</span>:
          side==='mics'?<span>Тяните микрофон за корпус. Щелчок открывает выбор модели, двойной щелчок возвращает позицию.</span>:
          <span>Тяните вверх или вниз. С <kbd>Ctrl</kbd> крутите по кругу. С <kbd>Shift</kbd> настраивайте точнее.</span>}
        {view && <small>{view.crop[2]} × {view.crop[3]}</small>}
      </div>
    </div>
    </PanelFeedback>
    <aside className="properties" key={side}>
      {view && design && entry &&
        <Details {...{design,page,selection,choose,openPart,highlight,focus}} changed={changes.some(c=>same(c,entry))}
          update={c=>update(merge(changes,[c]))} revert={c=>update(changes.filter(k=>!same(c,k)))}/>}
      <Layers {...{area,slug,side,openPart}}/>
    </aside>
  </>;
}
