import { cabinetStudies } from '../src/modules/hardware/cabinetStudies';
import { useLayoutEffect, useRef, useState, type RefObject } from 'react';
import { baffleFor } from '../src/modules/hardware/baffles';
import { library, type Side } from './bridge';

const groups:Record<string,string>={
  name:'Название прибора',printing:'Шелкография',graduations:'Шкалы регуляторов',labels:'Подписи регуляторов',
  shadow:'Тень регулятора',body:'Подвижная часть',index:'Указатель',specular:'Отражения на ручке',
  'wing-shade':'Тень и подсветка от рукоятки',mould:'Матовый пластик','ps-skirt':'Купол и основание ручки',
  'contact-shadow':'Тени на корпусе',ferrule:'Гайки и оси','foot-nut':'Гайка ножной кнопки',plunger:'Шток и пята кнопки',
  'ts-in':'Вход с шайбой','ts-out':'Выход с шайбой','dc-socket':'Гнездо питания',
  'ts-diode':'Прозрачный светодиод','ts-light':'Красный индикатор','led-spill':'Отсвет диода',
  'shoulder-return':'Отражение на скосе','key-well':'Посадочное место клавиши',
  'pedal-trim':'Литая рамка','io-print':'Маркировка IN и OUT','model-ink':'Название педали',
  fulcrum:'Ось и боковые пазы','zinc-pad':'Металлическая клавиша','pad-treads':'Рёбра клавиши',
  'well-return':'Отражение клавиши в корпусе',
  'caster-contact':'Тень под корпусом', 'caster-forks':'Поворотные вилки', 'wheel-treads':'Ролики и шины',
  'top-basket':'Верхняя корзина', 'lower-basket':'Нижняя корзина',
  'top-magnet':'Верхний магнит', 'lower-magnet':'Нижний магнит',
  'top-print':'Маркировка сверху', 'lower-print':'Маркировка снизу',
  'caster-rails':'Крепления колёс','jack-legend':'Надписи у гнёзд','jack-plate':'Разъёмы и винты',
  'rear-interior':'Каркас и перегородки',basket:'Корзина динамика',magnet:'Магнит',
  manufacturer:'Маркировка динамика','speaker-wires':'Провода динамика','rear-panel':'Задняя стенка',
  'rear-screws':'Саморезы задней стенки','jack-cup':'Чашка разъёмов',
  'driver-1':'Динамик № 1','driver-2':'Динамик № 2','driver-3':'Динамик № 3','driver-4':'Динамик № 4',
  'badge-fasteners':'Крепление шильдика', 'grille-shadow':'Отражение от решётки',
  insets:'Углубления каналов', 'panel-screws':'Винты панели', straps:'Стяжки шасси',
  guard:'Экран выходных ламп','occlusion':'Контактные тени и отражения',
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
  collar:'Крепления',axis:'Оси микрофонов',
  scrim:'Подложка плетения','woven-cane':'Плетёный ротанг','grille-screws':'Винты ротанга',
  'gold-cord':'Золотой кант', jute:'Джутовое плетение', relief:'Углубление панели',
  'screen-ink':'Шелкография', mounts:'Крепления корпуса', 'amber-lens':'Янтарная линза', 'lamp-socket':'Оправа лампы',
  enamel:'Эмаль шасси','equalizer-slots':'Панель эквалайзера',jewel:'Синяя линза',
  walnut:'Деревянный корпус',strap:'Ручка переноса','input-lead':'Входной кабель',
  studs:'Винты таблички',deck:'Верхняя вставка',band:'Обрамление панели',
  'spring-pan':'Блок пружинного ревербератора','tube-wires':'Проводка шасси','coil-ink':'Маркировка трансформаторов',
  connections:'Гнёзда задней панели',trim:'Крепление шасси','wood-bolts':'Винты обрамления',
  bay:'Отсек шасси',transformer:'Трансформатор',fan:'Вентилятор',
  'driver-valve':'Фазоинвертор','output-valves':'Выходные лампы','rectifier-valve':'Лампа выпрямителя',heaters:'Накал',
  'tube-ink':'Маркировка ламп',chassis:'Задняя панель','fuse-ink':'Надпись на предохранителе',
  heatsink:'Радиатор','speaker-pair':'Кабель динамика','factory-mark':'Метка ревизии'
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
  const cabinet=cabinetStudies[slug];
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
    outer.textContent=hidden.map(name=>{
      const selectors=['.stage [data-layer="'+name+'"]'];
      if(cabinet){
        selectors.push('.stage [data-caster="'+name+'"]','.stage [data-receiver="'+name+'"]');
      }
      return selectors.join(',')+'{display:none!important}';
    }).join('\n');
    document.head.appendChild(outer);
    return ()=>{outer.remove();style.remove();};
  },[area,hidden,slug,side,cabinet]);
  function toggle(name:string){
    setHidden(current=>current.includes(name)?current.filter(n=>n!==name):[...current,name]);
  }
  return <section className="layers">
    <div className="more"><h2>Слои <small>{present.length}</small></h2>
      <button className="plain" disabled={!hidden.length&&!open} onClick={()=>{setHidden([]);setOpen(false);}}>Показать все</button></div>
    {baffle && <div className="geometry">
      <div className="more"><strong>{baffle.drivers.length} × {baffle.inches}″</strong>
        {cabinet?<span>{cabinet.speaker}</span>:baffle.voice==='gt12'?<span>Carvin GT12</span>:<button className="plain" onClick={()=>openPart(baffle.voice)}>Динамик ↗</button>}</div>
      <small>Центры от левого верхнего угла</small>
      {baffle.drivers.map(([x,y],i)=><div className="coords" key={i}>
        <span>№ {i+1}</span><span>X {x/10}%</span><span>Y {y/10}%</span>
      </div>)}
      <button className="tool full" aria-pressed={open}
        onClick={()=>{setOpen(!open);if(!open)setHidden(current=>current.filter(layer=>layer!=='cones'&&!layer.startsWith('driver-')));}}>{open?'Вернуть решётку':'Снять решётку'}</button>
    </div>}
    {open && cabinet && <p className="subtle">Щит показан в сборе. У переднего края виден проём и крепёж динамика.</p>}
    {open && !cabinet && <p className="subtle">Разрез корпуса показывает весь обод, включая часть, закрытую краями проёма.</p>}
    <div className="layer-list">{present.map(name=>{
      const covered=(name.startsWith('driver-') && hidden.includes('cones')) || (slug==='sj50' && name==='mesh-cast' && hidden.includes('cloth')) || open && (['weave','grille','fold','eyelets','cloth-shadow'].includes(name) || (name==='badge'&&baffle&&!baffle.photo)
        || (cabinet && ['piping','badge-shadow','badge-fasteners','badge-ink','grille-shadow'].includes(name))
        || (slug==='mesa-cab' && name==='texture')
        || ((slug==='hiwatt-cab'||slug==='mesa-cab') && ['shield','screws','badge-shadow','badge-ink'].includes(name))
        || ((slug==='satch-60'||slug==='satch-green') && ['script','badge-shadow','badge-ink'].includes(name)));
      const visible=!hidden.includes(name) && !covered;
      return <button key={name} data-toggle={name} aria-pressed={visible} disabled={!!covered} onClick={()=>toggle(name)}>
        <svg width="16" height="16" viewBox="0 0 24 24" stroke="currentColor" fill="none" strokeWidth="1.7" aria-hidden>
          <path d="M1 12Q12 -3 23 12Q12 27 1 12Z"/>{visible?<circle cx="12" cy="12" r="3.3"/>:<path d="M2 3L22 21"/>}
        </svg><span>{cabinet&&name==='piping'?'Окантовка':slug==='sj50'&&name==='cloth'?'Защитная решётка':slug==='sj50'&&name==='cloth-shadow'?'Затенение кромок проёма':groups[name]}</span>
      </button>;
    })}</div>
    <p className="subtle">Видимость действует только в мастерской. Скрытие родительского слоя убирает и вложенные детали.</p>
  </section>;
}
