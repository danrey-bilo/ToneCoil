import { useEffect, useRef, useState, type CSSProperties } from 'react';
import { createRoot } from 'react-dom/client';
import '../src/app.css';
import { Bench } from './Bench';
import { LightTable, partNames, projection, catalogParts } from './LightTable';
import { decodeFinish, settings, type Settings } from './optics';
import { families, library, sides, saveJson, type Side } from './bridge';
import { decode, inspect, merge } from './adjust';
import { type Change } from '../src/modules/hardware/layout';
import saved from '../src/modules/hardware/changes.json';
import logo from '../../Config/ToneCoilIcon.png';
import './style.css';

type Mode='instruments'|'light';
type Revision={changes:Change[];lights:Record<string,Settings>};
const empty:Revision={changes:[],lights:{}};
const groups=families.map(name=>({name,items:Object.keys(library).filter(slug=>library[slug].collection===name)}));
const materials=catalogParts();
const slugFromHash=location.hash.slice(1).split('/')[0];
const first=Object.hasOwn(library,slugFromHash)?slugFromHash:'v3m';
const launchSide=location.hash.slice(1).split('/')[1] as Side;
const start=sides(first).includes(launchSide)?launchSide:sides(first)[0];

function App() {
  const [mode,show]=useState<Mode>('instruments');
  const [slug,select]=useState(first);
  const [side,setSide]=useState<Side>(start);
  const [part,selectPart]=useState('crown');
  const [zoom,scale]=useState(100);
  const [grid,toggle]=useState(false);
  const [search,query]=useState('');
  const [left,libraryOpen]=useState(window.innerWidth>900);
  const [right,toolsOpen]=useState(window.innerWidth>900);
  const [status,message]=useState('');
  const [{history,cursor},setHistory]=useState({history:[empty],cursor:0});
  const dragging=useRef<HTMLInputElement|null>(null);
  const grouped=useRef(false);
  const {changes,lights}=history[cursor];
  const file=useRef<HTMLInputElement>(null);
  const stage=useRef<HTMLDivElement>(null);
  const active=mode==='light';
  const issue=inspect(merge(saved as Change[],changes))[0];
  const mixes=lights[part]??settings(projection(part));
  const order=active?materials:groups;
  const title=active?partNames[part]:library[slug].name;
  const focused=active?part:slug;
  const groupResults=order.map(group=>({...group,items:group.items.filter(item=>{
    const term=search.trim().toLocaleLowerCase();
    const name=active?partNames[item]:library[item].name+' '+library[item].family;
    return [item,name,group.name].join(' ').toLocaleLowerCase().includes(term);
  })})).filter(g=>g.items.length);
  const goTo=(n:number)=>setHistory(data=>({...data,cursor:Math.min(data.history.length-1,Math.max(0,n))}));
  const adjustZoom=(n:number)=>scale(Math.min(300,Math.max(60,n)));
  function move(item:string){
    if(active)selectPart(item);
    else {select(item);setSide(sides(item)[0]);}
    scale(100);
    if(window.innerWidth<900)libraryOpen(false);
  }
  function changeMode(value:Mode) {show(value);query('');scale(100);}
  function openPart(id:string){selectPart(id);changeMode('light');}
  function commit(value:Revision){
    if(JSON.stringify(value)===JSON.stringify(history[cursor]))return;
    // One drag remains one undo step even after the history reaches its cap.
    const replace=!!dragging.current && grouped.current;
    const list=history.slice(Math.max(0,cursor-126),cursor+(replace?0:1)).concat(value);
    grouped.current=!!dragging.current;
    setHistory({history:list,cursor:list.length-1});
  }
  useEffect(()=>{
    const listener=(e:KeyboardEvent)=>{
      if((e.target as HTMLElement)?.matches('input,textarea,select'))return;
      if(e.key==='Escape'){message('');return;}
      if(!e.ctrlKey && !e.metaKey)return;
      if(e.code==='KeyZ'||e.code==='KeyY'){
        e.preventDefault();goTo(cursor+(e.shiftKey||e.code==='KeyY'?1:-1));
      }
    };
    function begin(event:PointerEvent){
      const target=event.target;
      dragging.current=target instanceof HTMLInputElement && target.type==='range'?target:null;
      grouped.current=false;
    }
    function finish(){dragging.current=null;grouped.current=false;}
    document.addEventListener('keydown',listener);
    document.addEventListener('pointerdown',begin,true);
    window.addEventListener('pointerup',finish);
    window.addEventListener('pointercancel',finish);
    window.addEventListener('blur',finish);
    return ()=>{
      document.removeEventListener('keydown',listener);
      document.removeEventListener('pointerdown',begin,true);
      window.removeEventListener('pointerup',finish);
      window.removeEventListener('pointercancel',finish);
      window.removeEventListener('blur',finish);
    };
  },[cursor]);
  useEffect(()=>{
    const id=window.setTimeout(()=>message(''),5000);
    return ()=>window.clearTimeout(id);
  },[status]);
  useEffect(()=>{
    const el=stage.current?.querySelector('.stage');
    if(el){el.scrollLeft=(el.scrollWidth-el.clientWidth)/2;el.scrollTop=(el.scrollHeight-el.clientHeight)/2;}
  },[zoom,side,slug,part,mode,left,right]);
  useEffect(()=>{
    if(!search)document.querySelector('.catalog [aria-current="true"]')?.scrollIntoView({block:'nearest'});
  },[mode,search,focused,left]);
  async function read(file:File){
    try{
      if(file.size>2e6)throw new Error('Файл больше 2 МБ');
      const data=JSON.parse((await file.text()).replace(/^\uFEFF/,''));
      if(data?.format==='tonecoil-finish/1'){
        const loaded=decodeFinish(data);
        commit({changes,lights:{...lights,[loaded.id]:loaded.finish}});
        openPart(loaded.id);
      }else{
        const patch=decode(data);
        if(!patch.length)throw new Error('Файл без правок');
        const next=merge(changes,patch);
        const invalid=inspect(merge(saved as Change[],next))[0];
        if(invalid)throw new Error(invalid);
        commit({lights,changes:next});
        changeMode('instruments');
        select(patch[0].module);
        setSide(patch[0].page?'rear':'front');
      }
      message('Загружено · '+file.name);
    }catch(error){message(error instanceof Error?error.message:'Не удалось разобрать файл');}
  }
  return <div ref={stage} className="atelier" data-left={left} data-right={right} data-mode={mode}
    style={{'--zoom':zoom/100} as CSSProperties}>
    <header className="main-head">
      <div className="brand"><img src={logo} width="34" height="34" alt=""/>
        <b>ToneCoil</b><span>Мастерская</span></div>
      <nav className="tabs" aria-label="Режим мастерской">
        <button aria-pressed={!active} onClick={()=>changeMode('instruments')}>Модули</button>
        <button aria-pressed={active} onClick={()=>changeMode('light')}>Свет и детали</button>
      </nav>
      <div className="end">
        <input hidden ref={file} type="file" accept=".json,application/json" onChange={event=>{
          const input=event.currentTarget;if(input.files?.[0])void read(input.files[0]);input.value='';
        }}/>
        <button className="tool" onClick={()=>file.current?.click()}>Открыть JSON</button>
        {!active&&<button className="primary" disabled={!changes.length||!!issue}
          title={issue??'Сохранить правки ко всем чертежам'}
          onClick={()=>saveJson({format:'tonecoil-art/1',changes},'tonecoil-art')}>
          Сохранить{changes.length?' · '+changes.length:''}</button>}
      </div>
    </header>
    <div className="sub-head">
      <button className="tool icon" title="Библиотека" aria-pressed={left} onClick={()=>{if(window.innerWidth<=900)toolsOpen(false);libraryOpen(!left);}}>
        <svg viewBox="0 0 20 20"><rect x="1.5" y="3" width="17" height="14" rx="2"/><path d="M7 3V17"/></svg>
      </button>
      <h1 title={title}>{title}</h1>
      <div className="history">
        <button className="icon" title="Отменить правку · Ctrl Z" onClick={()=>goTo(cursor-1)} disabled={cursor===0}>
          <svg viewBox="0 0 20 20"><path d="M7 3L2 8L7 13M2 8H12Q19 8 18 13Q18 17 11 17H9"/></svg></button>
        <button className="icon" title="Повторить правку · Ctrl Y" onClick={()=>goTo(cursor+1)} disabled={cursor===history.length-1}>
          <svg viewBox="0 0 20 20"><path d="M13 3L18 8L13 13M18 8H8Q1 8 2 13Q2 17 9 17H11"/></svg></button>
      </div>
      <div className="zoom">
        <button title="Уменьшить" onClick={()=>adjustZoom(zoom-20)} disabled={zoom<=60}>−</button>
        <button title="Вписать" onClick={()=>scale(100)}>{zoom}%</button>
        <button title="Увеличить" onClick={()=>adjustZoom(zoom+20)} disabled={zoom>=300}>+</button>
      </div>
      <button className="tool icon" title="Свойства и слои" aria-pressed={right} onClick={()=>{if(window.innerWidth<=900)libraryOpen(false);toolsOpen(!right);}}>
        <svg viewBox="0 0 20 20"><rect x="1.5" y="3" width="17" height="14" rx="2"/><path d="M13 3V17"/></svg>
      </button>
    </div>
    <nav className="shelf" aria-label="Библиотека">
      <label className="find"><svg viewBox="0 0 20 20"><circle cx="8" cy="8" r="6"/><path d="M12 12L18 18"/></svg>
        <input value={search} onChange={e=>query(e.currentTarget.value)} type="search" aria-label="Поиск"
          placeholder={active?'Найти деталь':'Найти модуль'}/></label>
      <div className="catalog">
        {!groupResults.length&&<p className="subtle">Нет совпадений</p>}
        {groupResults.map(g=><section key={g.name}>
          <h3>{g.name} <span>{g.items.length}</span></h3>
          {g.items.map(id=>{
            const name=active?partNames[id]:library[id].name;
            const thumb=active?'assets/parts/'+id+'.webp':library[id].iconUrl;
            return <button key={id} title={name} data-entry={id} aria-current={focused===id} onClick={()=>move(id)}>
              {thumb?<img width="46" height="40" alt="" src={thumb} draggable={false}/>:
                <em>{id.toUpperCase()}</em>}
              <span>{name}{active && <small>{id}</small>}</span>
              {(active?!!lights[id]:changes.some(p=>p.module===id))&&<i aria-label="Есть правки"/>}
            </button>;
          })}
        </section>)}
      </div>
      <div className="silent"><i/> Предпросмотр без звука</div>
    </nav>
    {active?<LightTable key={part} id={part} mix={mixes} zoom={zoom/100} update={m=>commit({changes,lights:{...lights,[part]:m}})}/>:
      <Bench key={slug} {...{slug,side,setSide,changes,openPart,message,grid}} update={c=>commit({changes:c,lights})} toggleGrid={()=>toggle(!grid)}/>}
    {status&&<button role="status" className="toast" onClick={()=>message('')}>{status}</button>}
  </div>;
}
createRoot(document.getElementById('root')!).render(<App/>);
