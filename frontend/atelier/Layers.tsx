import { useLayoutEffect, useRef, useState, type RefObject } from 'react';
import { baffleFor } from '../src/modules/hardware/baffles';
import { library, type Side } from './bridge';

const groups:Record<string,string>={
  'pb-spill':'Отсвет ламп на решётке',
  'handle-shadow':'Тень ручки переноса','handle-screws':'Винты ручки',buckle:'Скобы ручки',
  'chassis-straps':'Крепления шасси',enclosure:'Корпус',case:'Основа корпуса',corners:'Защитные уголки',vent:'Вентиляционная панель',
  cloth:'Панель над ручками',shield:'Поле логотипа',feet:'Опоры',wheels:'Колёса','top-rail':'Верхний кант',
  'heat-sink':'Радиатор',fuse:'Предохранитель','mains-lead':'Ввод кабеля',thumbscrew:'Винт крышки',finish:'Эмаль и обивка',handle:'Ручка переноса',metal:'Лицевая панель',
  texture:'Фактура металла',edge:'Кромка',marks:'Деколи',rules:'Линии',print:'Надписи',scales:'Шкалы',
  fasteners:'Крепёж и разъёмы',screws:'Винты',din:'Гнездо контроллера',iec:'Питание IEC',
  guide:'Прорезь',grip:'Насечка переключателя',knob:'Ручки',skirt:'Оцифровка юбки',switch:'Переключатели',fader:'Ползунки',
  bezel:'Обоймы кнопок',rocker:'Рамки клавиш',keycap:'Клавиши',keyprint:'Печать на клавишах',
  'joint-contact':'Тень под шарниром',apron:'Торец крышки',bushing:'Направляющая винта',raking:'Отражение при наклоне','screw-shadow':'Тень винта','cap-cast':'Тень головки под педалью',
  emboss:'Тиснение резины',seat:'Посадочное место крышки',hinge:'Шарнир',pedal:'Крышка',rubber:'Резина',indicators:'Лампы',valves:'Подсветка ламп','valve-bay':'Лампы и трансформаторы','mesh-cast':'Тень перфорации',
  glass:'Линзы',glow:'Ореол',filament:'Нить накала',reflection:'Отражения',
  readout:'Дисплей',script:'Фирменная надпись',model:'Название модели',socket:'Входные гнёзда',sockets:'Разъёмы',plug:'Штекер',badge:'Шильдик',grille:'Панель динамиков',
  'power-cord':'Сетевой кабель','speaker-lead':'Витая пара динамика','speaker-plug':'Угловой штекер',
  'speaker-mount':'Винты динамика','baffle-grain':'Фактура щита',
  piping:'Белый кант','badge-shadow':'Тень таблички','badge-ink':'Печать таблички',
  eyelets:'Крепления решётки','lower-guards':'Нижние накладки',cones:'Динамики',weave:'Защитная ткань','cloth-shadow':'Просветы над динамиками',fold:'Изгиб решётки',recess:'Внутренняя тень',
  cable:'Кабели',sheath:'Оболочки проводов','cable-shadow':'Тени кабелей',microphone:'Микрофоны',connector:'Разъёмы XLR',
  collar:'Крепления',axis:'Оси микрофонов'
};

type Props={area:RefObject<HTMLDivElement|null>;slug:string;side:Side;openPart(id:string):void};
export function Layers({area,slug,side,openPart}:Props) {
  const [open,setOpen]=useState(false);
  useLayoutEffect(()=>{
    const root=area.current!;
    if(open)root.dataset.openFace='true';
    return ()=>{delete root.dataset.openFace;};
  },[open,area]);
  const [present,setPresent]=useState<string[]>([]);
  const [hidden,setHidden]=useState<string[]>([]);
  const signature=useRef('');
  const baffle=side==='mics'&&baffleFor(library[slug].id);
  useLayoutEffect(()=>{
    const root=area.current!;
    const shadow=root.querySelector('.tw-hardware')?.shadowRoot;
    const sheets=shadow?[root,shadow]:[root];
    function refresh(){
      const layers=new Set(sheets.flatMap(s=>Array.from(s.querySelectorAll('[data-layer]'),
        el=>el.getAttribute('data-layer'))));
      const known=Object.keys(groups).filter(name=>layers.has(name));
      if(signature.current!==known.join(',')){
        signature.current=known.join(',');
        setPresent(known);
      }
    }
    refresh();
    const observer=new MutationObserver(refresh);
    for(const sheet of sheets)observer.observe(sheet,{subtree:true,childList:true});
    return ()=>observer.disconnect();
  },[area,slug,side]);
  useLayoutEffect(()=>{
    const root=area.current!;
    const shadow=root.querySelector('.tw-hardware')?.shadowRoot;
    const rules=hidden.map(name=>'[data-layer="'+name+'"]{display:none!important}').join('\n');
    const style=document.createElement('style');
    style.textContent=rules;
    shadow?.appendChild(style);
    const outer=document.createElement('style');
    outer.textContent=hidden.map(name=>'.stage [data-layer="'+name+'"]{display:none!important}').join('\n');
    document.head.appendChild(outer);
    return ()=>{outer.remove();style.remove();};
  },[area,hidden,slug,side]);
  function toggle(name:string){
    setHidden(current=>current.includes(name)?current.filter(n=>n!==name):[...current,name]);
  }
  return <section className="layers">
    <div className="more"><h2>Слои <small>{present.length}</small></h2>
      <button className="plain" disabled={!hidden.length&&!open} onClick={()=>{setHidden([]);setOpen(false);}}>Показать все</button></div>
    {baffle && <div className="geometry">
      <div className="more"><strong>{baffle.drivers.length} × {baffle.inches}″</strong>
        {baffle.voice==='gt12'?<span>Carvin GT12</span>:<button className="plain" onClick={()=>openPart(baffle.voice)}>Динамик ↗</button>}</div>
      <small>Центры от левого верхнего угла</small>
      {baffle.drivers.map(([x,y],i)=><div className="coords" key={i}>
        <span>№ {i+1}</span><span>X {x/10}%</span><span>Y {y/10}%</span>
      </div>)}
      <button className="tool full" aria-pressed={open}
        onClick={()=>{setOpen(!open);if(!open)setHidden(current=>current.filter(layer=>layer!=='cones'));}}>{open?'Вернуть решётку':'Снять решётку'}</button>
    </div>}
    {open && <p className="subtle">Разрез корпуса показывает весь обод, включая часть, закрытую краями проёма.</p>}
    <div className="layer-list">{present.map(name=>{
      const covered=(slug==='sj50' && name==='mesh-cast' && hidden.includes('cloth')) || open && (['weave','grille','fold','eyelets','cloth-shadow'].includes(name) || (name==='badge'&&baffle&&!baffle.photo)
        || (slug==='mesa-cab' && name==='texture')
        || ((slug==='hiwatt-cab'||slug==='mesa-cab') && ['shield','screws','badge-shadow','badge-ink'].includes(name))
        || ((slug==='satch-60'||slug==='satch-green') && ['script','badge-shadow','badge-ink'].includes(name)));
      const visible=!hidden.includes(name) && !covered;
      return <button key={name} data-toggle={name} aria-pressed={visible} disabled={!!covered} onClick={()=>toggle(name)}>
        <svg width="16" height="16" viewBox="0 0 24 24" stroke="currentColor" fill="none" strokeWidth="1.7" aria-hidden>
          <path d="M1 12Q12 -3 23 12Q12 27 1 12Z"/>{visible?<circle cx="12" cy="12" r="3.3"/>:<path d="M2 3L22 21"/>}
        </svg><span>{slug==='sj50'&&name==='cloth'?'Защитная решётка':slug==='sj50'&&name==='cloth-shadow'?'Затенение кромок проёма':groups[name]}</span>
      </button>;
    })}</div>
    <p className="subtle">Видимость действует только в мастерской. Скрытие родительского слоя убирает и вложенные детали.</p>
  </section>;
}
