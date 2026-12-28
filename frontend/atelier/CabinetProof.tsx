// Standalone silent view. Both cameras share the same cabinet slot.
import { useEffect, useLayoutEffect, useMemo, useRef, useState, type CSSProperties } from 'react';
import { createRoot } from 'react-dom/client';
import '../src/app.css';
import { send } from '../src/api';
import { translator } from '../src/i18n';
import { EquipmentPanel } from '../src/modules/EquipmentPanel';
import { EquipmentViewport } from '../src/modules/EquipmentViewport';
import { CabinetSurface } from '../src/modules/hardware/CabinetSurface';
import { baffleFor } from '../src/modules/hardware/baffles';
import { library, useSlot } from './bridge';
import mark from '../../Config/ToneCoilIcon.png';
import { mixerTextures } from './embeddedHardware';
import './compare.css';
import './cabinet-proof.css';

type Study = {
  slug:string;brand:string;title:string;subtitle:string;profiles:string[];
  anchor:number;speaker:string;
};
const model=(window as unknown as {proofModel:Study}).proofModel;
const factory=library[model.slug];
const face=baffleFor(factory.id)!;
const tr=translator('ru');
const names=model.profiles.map(name=>name.split(' · ').pop()??name);
// Preserve the factory numbers when two titles differ only by spacing.
const groupedNames=names.map(title=>title.toLowerCase().replace(/\s+/g,''));
// In narrow views, keep the part that distinguishes sibling presets.
const prefix = names[0]?.split(' ')[0] + ' ';
const common = names.length > 1 && names.every(name => name.startsWith(prefix) && name.length > prefix.length);
const compactNames = names.map((title,i) => {
  if (groupedNames.indexOf(groupedNames[i]) !== groupedNames.lastIndexOf(groupedNames[i])) return model.profiles[i];
  return common ? title.slice(prefix.length) : title;
});
const icons={
  power:'M12 2v10 M6.8 4.7A9 9 0 1 0 17.2 4.7',
  grille:'M4 3H20Q21 3 21 4V20Q21 21 20 21H4Q3 21 3 20V4Q3 3 4 3ZM9 4V20M15 4V20M4 9H20M4 15H20',
  mic:'M8.5 6a3.5 3.5 0 0 1 7 0v5a3.5 3.5 0 0 1-7 0ZM5 10v1a7 7 0 0 0 14 0v-1M12 18v4M8 22h8',
  mixer:'M6 3V8M6 13V21M18 3V12M18 17V21M3 8H9V13H3ZM15 12H21V17H15Z',
  zoom:'M9.8 17.4a7.6 7.6 0 1 1 0-15.2 7.6 7.6 0 0 1 0 15.2Zm5.6-2 6.2 6.2M6.5 9.8h6.6M9.8 6.5v6.6',
  fit:'M8 3H3v5m13-5h5v5M3 16v5h5m8 0h5v-5M8 8h8v8H8z',
  help:'M21 12a9 9 0 1 1-18 0 9 9 0 1 1 18 0M9 9a3 3 0 1 1 4.8 2.4Q12 12.6 12 14M12 17v.2'
};
type Tool=[id:string,icon:keyof typeof icons,label:string,on:boolean,click:()=>void];
function Proof(){
  const [shortNames,compact]=useState(()=>window.innerWidth<590);
  useEffect(()=>{
    const query=matchMedia('(max-width:589px)');
    const onWidth=()=>compact(query.matches);
    query.addEventListener('change',onWidth);
    return ()=>query.removeEventListener('change',onWidth);
  },[]);
  const [profile,choose]=useState({index:model.anchor,bypassed:false});
  const initial=useMemo(()=>({...factory,bypassed:profile.bypassed,fields:factory.fields.map(field=>
    field.key==='cab.profile'?{...field,value:profile.index}:field)}),[profile]);
  const slot=useSlot(initial);
  // Several input events can arrive before the test slot echoes the edit.
  // Both the toolbar and the shortcut toggle the last requested state.
  const requestedBypass=useRef(slot.bypassed);
  const [rear,flip]=useState(false);
  const [zoom,magnify]=useState(false);
  const [open,lift]=useState(false);
  const [mics,show]=useState(true);
  const [mixer,levels]=useState(true);
  const [clean,inspect]=useState(false);
  const [help,guide]=useState(false);
  const [error,failed]=useState(false);
  const helpButton=useRef<HTMLButtonElement>(null);
  const tool=(name:keyof typeof icons)=>() => {
    switch(name){
      case 'power':
        requestedBypass.current=!requestedBypass.current;
        send('bypass',{instance:slot.instance,value:requestedBypass.current,generation:'preview'});
        break;
      case 'grille':lift(v=>!v);break;
      case 'mic':if(clean){inspect(false);show(true);}else show(v=>!v);break;
      case 'mixer':if(clean){inspect(false);levels(true);}else levels(v=>!v);break;
      case 'zoom':magnify(v=>!v);break;
      case 'help':guide(v=>!v);break;
    }
  };
  const tools:Tool[]=[
    ['B','power',slot.bypassed?'Включить кабинет':'Отключить кабинет',!slot.bypassed,tool('power')],
    ['G','grille',open?'Вернуть решётку':'Снять решётку',!open,tool('grille')],
    ['M','mic','Микрофоны и кабели',mics&&!clean,tool('mic')],
    ['L','mixer','Громкость микрофонов',mixer&&!clean,tool('mixer')],
    ['Z',zoom?'fit':'zoom',zoom?'Уместить целиком':'Увеличить',zoom,tool('zoom')],
    ['H','help','Управление',help,tool('help')]
  ];
  const changeSide=(next:boolean)=>{if(next!==rear){flip(next);magnify(false);guide(false);}};
  // Keep the keyboard in sync with the toolbar even before the next paint.
  useLayoutEffect(()=>{
    const key=(e:KeyboardEvent)=>{
      if(e.altKey||e.ctrlKey||e.metaKey||e.defaultPrevented||e.repeat||
        document.querySelector('[role=menu],input:focus,select:focus,[data-dragging=true],[data-moving],.equipment-viewport:active'))return;
      if(e.code==='Escape'){
        if(help){guide(false);helpButton.current?.focus();}
        else if(zoom)magnify(false);
        else if(clean)inspect(false);
        else flip(false);
        return;
      }
      if(e.code==='KeyR')changeSide(true);
      if(e.code==='KeyC'||e.code==='KeyF')changeSide(false);
      if(e.code==='Digit1')inspect(true);
      if(e.code==='Digit2')inspect(false);
      for(const [code,,,,invoke] of tools){
        if(e.code==='Key'+code && !(rear&&'GML'.includes(code)))invoke();
      }
    };
    window.addEventListener('keydown',key);
    return ()=>window.removeEventListener('keydown',key);
  });
  return <main className="proof cabinet-preview" data-id={model.slug} data-view={rear?'rear':'mics'}
    data-reference={clean} data-mics={!rear&&mics&&!clean} data-open={!rear&&open} data-bypassed={slot.bypassed}>
    <header className="proofbar">
      <div className="proof-title">
        <img src={mark} alt="ToneCoil"/>
        <div><h1 title={model.title}>{model.title}</h1><p>{model.brand} <em>·</em> {model.speaker}</p></div>
      </div>
      <div className="compare" role="group" aria-label="Ракурс">
        <button aria-pressed={!rear} title="Спереди · C" onClick={()=>changeSide(false)}>Спереди</button>
        <button aria-pressed={rear} title="Сзади · R" onClick={()=>changeSide(true)}>Сзади</button>
      </div>
      <label className="cab-profile" title={model.profiles[profile.index]}>
        <select value={profile.index} disabled={rear} aria-label="Профиль для проверки"
          onChange={event=>{choose({index:Number(event.target.value),bypassed:requestedBypass.current});event.target.blur();}}>
          {model.profiles.map((name,i)=><option value={i} key={i} title={name}>
            {shortNames?compactNames[i]:name}
          </option>)}
        </select>
      </label>
      <div className="proof-tools">{tools.map(([code,icon,title,on,action])=>
        <button type="button" ref={code==='H'?helpButton:undefined} key={code} title={title+' · '+code}
            data-tool={code} aria-label={title} aria-pressed={on} disabled={rear&&'GML'.includes(code)} onClick={action}>
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="1.7" strokeLinejoin="round"
            strokeLinecap="round" aria-hidden="true"><path d={icons[icon]}/></svg>
        </button>)}</div>
    </header>
    <div className="proof-stage" style={mixerTextures()} onPointerDown={()=>guide(false)}>
      {rear ? <EquipmentViewport ratio={face.ratio} rear fitOnResize magnified={zoom} name={tr('equipment.pan')}>
        <section className="equipment-body" data-side="rear" data-baffle={model.slug}
          aria-label={model.title+' · '+model.subtitle} style={{'--art-ratio':face.ratio} as CSSProperties}>
          <CabinetSurface face={face} side="rear" fail={()=>failed(true)}/>
        </section>
      </EquipmentViewport> :
      <EquipmentPanel slot={slot} equipment={slot.panel!.equipment!} tr={tr} generation="preview" speaker
        magnified={zoom} levelsHidden={clean||!mixer}/>}
      {error&&<p role="alert">Не удалось загрузить вид сзади.</p>}
    </div>
    {help&&<aside className="proof-help" aria-label="Управление">
      <button aria-label="Закрыть" onClick={()=>{guide(false);helpButton.current?.focus();}}>×</button>
      <h2>{model.title}</h2><small>{model.subtitle} · {model.speaker}</small>
      <p>Тяните микрофон за корпус. Щелчок открывает выбор модели, двойной щелчок возвращает капсюль в точку записи.</p>
      <p>Выберите профиль вверху, чтобы загрузить его позиции и уровни. Дважды щёлкните по фейдеру, чтобы вернуть уровень профиля.</p>
      <p><kbd>C</kbd> Спереди · <kbd>R</kbd> Сзади<br/>
        <kbd>G</kbd> Решётка · <kbd>M</kbd> Микрофоны<br/>
        <kbd>L</kbd> Микшер · <kbd>B</kbd> Байпас<br/>
        <kbd>Z</kbd> Масштаб, затем тяните за корпус<br/>
        <kbd>1</kbd> Только кабинет · <kbd>2</kbd> Рабочий вид</p>
      <small>Локальный просмотр без звука. Изменения остаются в этом окне.</small>
    </aside>}
  </main>;
}
createRoot(document.getElementById('root')!).render(<Proof/>);
