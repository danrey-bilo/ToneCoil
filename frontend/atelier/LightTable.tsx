import { useLayoutEffect, useMemo, useRef, useState } from 'react';
import { layers, paint, pixels, settings, usePlate, type Light, type Settings } from './optics';
import { download, saveJson } from './bridge';

const headings:Record<Light,string>={shadow:'Тень',body:'Корпус',index:'Метка',specular:'Блик'};
export const partNames:Record<string,string>={
  'power-key':'E645 · Кнопка','jc-dial':'JC-120 · алюминиевый диск','vh-dial':'VH4 · шестигранная ручка','power-spear':'E645 · EPK-5','power-amber':'E645 · POWER',
  'ctw-knob':'California Tweed · ручка 408660',
  'ts-drive':'TS9 · DRIVE, большой регулятор слева',
  'ts-level':'TS9 · LEVEL, большой регулятор справа',
  'ts-tone':'TS9 · TONE, малый регулятор по центру',
  'tc-knob':'Triple Crown · ручка 408640','tc-power':'Triple Crown · питание',
  'mv-dial':'Mark V · ручка с риской','mv-selector':'Mark V · селектор канала',
  crown:'Золотая корона',rail:'5150 · рукоятка со стрелкой',paddle:'Лопатка',spear:'Стрелка',hearth:'Тёмная насечка',
  jazz:'Jazz',jet:'Jet City',dielectric:'Чёрный полимер',ribbed:'Рифлёная',speed:'Скос',
  ocean:'Морская',cream:'Слоновая кость',band:'Внешнее кольцо',inner:'Соосная ручка',
  vintage:'Tweed',alloy:'Сплав',ebony:'Эбонит',precision:'Сатин',bronze:'Бронза',honey:'Мёд',
  'pv-key':'5150 · кнопка канала','pv-power':'5150 · POWER','key-metal':'Металлическая кнопка','key-ivory':'Светлая кнопка','key-mode':'Режим канала','key-glass':'Кнопка с линзой',
  din5:'Пятиконтактное гнездо DIN',mains:'Гнездо питания IEC',phillips:'Крестовой винт','pv-screw':'5150 · винт с чёрной эмалью',
  rocker:'Сетевая клавиша','jvm-power':'JVM · POWER',ruby:'Рубиновая клавиша',
  lever:'Тумблер',mini:'Микротумблер',foot:'Педальный выключатель',jack:'Гнездо',fader:'Ползунок',
  speaker:'Динамик',weber8:'Динамик 8″',legend15:'Динамик 15″',silver12:'Серебристый 12″',
  vintage30:'Vintage 30 · 12″',british12:'Британский 12″',heavy12:'Усиленный 12″',shadow12:'Литая корзина EVM 12″',alnico12:'Alnico 12″',ceramic12:'Керамика 12″',
  'shimmer-mode':'Shimmer · Mode',
  'shimmer-bypass':'Shimmer · Bypass',
  'shimmer-knob':'Shimmer · K15P',
  'octave-bar':'Fulltone · белая ручка',
  'octave-voice':'Fulltone · Fat / Bright',
  'octave-bypass':'Fulltone · On / Off',
  'octave-up':'Fulltone · Octave-Up',
  'driver-cap':'Chandler · жёлтая вставка',
  'driver-foot':'Chandler · круглая кнопка',
  'compact-mt':'Графит · LEVEL',
  'compact-dist':'Графит · DIST',
  'compact-od':'Жёлтая эмаль · LEVEL / OVER DRIVE',
  'compact-grip':'Семь выемок · TONE / DIST','compact-level':'Ребристый цилиндр · LEVEL',
  radio:'Кремовая риска',skirted:'Юбка со шкалой',cross:'Поперечный тумблер',bar:'V3M · чёрная ручка с гранью',
  'jet-toggle':'Jet City · POWER','jet-input':'Jet City · канал',
  'hi-toggle':'Hiwatt · MAINS','hi-input':'Hiwatt · вход',
  'v3-power':'V3M · POWER','v3-toggle':'V3M · тумблер','v3-slide':'V3M · ползунок мощности','v3-socket':'V3M · гнездо'
};

export const projection=(id:string)=>window.ToneCoilArt.finishes[id];
export function catalogParts() {
  const values=Object.keys(window.ToneCoilArt.finishes);
  const fixed=new Set(['jack','din5','mains','phillips','pv-screw','v3-socket']);
  return [
    {name:'Ручки',items:values.filter(id=>!projection(id).columns)},
    {name:'Механика',items:values.filter(id=>!fixed.has(id)&&((projection(id).columns??0)>1||id==='fader'||id==='v3-slide'))},
    {name:'Крепёж и разъёмы',items:values.filter(id=>fixed.has(id))},
    {name:'Динамики',items:values.filter(id=>projection(id).columns===1&&!fixed.has(id)&&id!=='fader'&&id!=='v3-slide')}
  ];
}

type Props={
  id:string; mix:Settings; update(value:Settings):void; zoom:number;
};
export function LightTable({id,mix,update,zoom}:Props){
  const source=projection(id);
  const {plate,failed}=usePlate(id);
  const [solo,setSolo]=useState<Light>();
  const [frame,setFrame]=useState(source.columns?0:32);
  const [back,setBack]=useState(0);
  const canvas=useRef<HTMLCanvasElement>(null);
  const steps=(source.columns??8)**2;
  const passes=useMemo(()=>plate && pixels(plate,frame,source),[plate,frame,source]);
  useLayoutEffect(()=>{
    if(canvas.current && passes)paint(canvas.current,passes,source,frame,mix,solo);
  },[passes,frame,source,mix,solo]);
  function saveFrame(){
    if(!canvas.current || !passes)return;
    download(canvas.current.toDataURL(),[id,solo??'all',frame].join('-')+'.png');
  }
  function range(title:string,value:number,set:(n:number)=>void){
    return <label className="level" key={title}>
      <span>{title}</span><output>{Math.round(value*100)}%</output>
      <input type="range" min="0" max="200" value={Math.round(value*100)}
        onChange={e=>set(+e.currentTarget.value/100)}/>
    </label>;
  }
  return <>
    <div className="work-area light-table">
      <div className="desk-tools"><div className="tabs">
        <button aria-pressed={solo===undefined} onClick={()=>setSolo(undefined)}>Сборка</button>
        {layers.map(l=><button key={l} aria-pressed={solo===l} onClick={()=>setSolo(l)}>{headings[l]}</button>)}
      </div>
      <div className="substrate">{['#958c80','#252623','#c4b498'].map((color,i)=>
        <button key={color} style={{backgroundColor:color}} onClick={()=>setBack(i)} aria-pressed={i===back}
          title={['Нейтральный фон','Тёмный фон','Светлый фон'][i]}/>)}</div></div>
      <div className="stage" data-backing={back}>
        <div className="mat">
          {failed?<p role="alert">Слой не открылся. Проверьте папку plates.</p>:!passes?<p>Загружаем слои…</p>:
            <canvas ref={canvas} aria-label={partNames[id]} style={{width:Math.min(89*zoom,190)+'cqmin'}}/>}
        </div>
      </div>
      <div className="scrubber">
        {steps>1 ? <>
          <span>{id==='v3-socket'?'Гайка':id==='phillips'?'Шлиц':source.columns?'Ход':'Угол'}</span>
          <button title="Предыдущий кадр" onClick={()=>setFrame((frame+steps-1)%steps)}>−</button>
          <input type="range" min="0" max={steps-1} aria-label="Кадр" value={frame} onChange={e=>setFrame(+e.currentTarget.value)}/>
          <button title="Следующий кадр" onClick={()=>setFrame((frame+1)%steps)}>+</button>
          <output>{id==='v3-socket'?(180/Math.PI*(.044+.919*frame/(steps-1))).toFixed(1)+'°':id==='phillips'?(8+frame*67/(steps-1)).toFixed(1)+'°':source.columns?Math.round(frame/(steps-1)*100)+'%':+(frame*360/64-180).toFixed(3)+'°'}</output></>
        :<small>Один ракурс · {source.side} × {source.side} px</small>}
        <button className="tool" disabled={!passes} onClick={saveFrame}>Кадр PNG</button>
      </div>
    </div>
    <aside className="properties">
      <div className="more"><h2>Освещение</h2><button className="plain" onClick={()=>update(settings(source))}>Исходное</button></div>
      <p className="subtle">{steps} × {source.side} px · {id}</p>
      <div className="stack">
        {range('Тень',mix.shadow,n=>update({...mix,shadow:n}))}
        {range('Блик',mix.highlight,n=>update({...mix,highlight:n}))}
        {!source.columns && range('Метка',mix.index,n=>update({...mix,index:n}))}
      </div>
      <h3>Материал</h3>
      <div className="stack">
        {['Красный','Зелёный','Синий'].map((c,i)=>range(c,mix.tint[i],n=>
          update({...mix,tint:mix.tint.map((v,k)=>k===i?n:v)})))}
      </div>
      <p className="subtle">{solo?'Одиночный слой показывает исходные пиксели. Включите «Сборка», чтобы увидеть настройки.':
        'Поправки меняют только свет и цвет этой детали. Для переноса в приложение сохраните JSON.'}</p>
      <button className="primary full" onClick={()=>saveJson({format:'tonecoil-finish/1',id,finish:mix},'tonecoil-'+id)}>Сохранить материал</button>
    </aside>
  </>;
}
