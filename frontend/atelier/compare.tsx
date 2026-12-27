import { useEffect, useLayoutEffect, useState } from 'react';
import { createRoot } from 'react-dom/client';
import '../src/app.css';
import { EquipmentPanel } from '../src/modules/EquipmentPanel';
import { translator } from '../src/i18n';
import { library, useSlot, sides, type Side } from './bridge';
import mark from '../../Config/ToneCoilIcon.png';
import { mixerTextures } from './embeddedHardware';
import './compare.css';

const tr=translator('ru');
declare global {
  interface Window { proofModel:{folder:string;brand:string;title:string;voice:string} }
}
const meta=window.proofModel;
const slug=Object.keys(window.ToneCoilArt.slots)[0];
const model=library[slug];
const available=sides(slug);
const combo=model.panel?.equipment?.kind==='combo';
const captions={front:'Панель',rear:'Сзади',mics:'Динамик'};
const shortcuts={front:'F',rear:'R',mics:'C'};
const items={
  zoom:'M9.8 17.4a7.6 7.6 0 1 1 0-15.2 7.6 7.6 0 0 1 0 15.2Zm5.6-2 6.2 6.2M6.5 9.8h6.6M9.8 6.5v6.6',
  fit:'M8 3H3v5m13-5h5v5M3 16v5h5m8 0h5v-5M8 8h8v8H8z',
  mic:'M9.5 4.8a3.5 3.5 0 0 1 7 0V12a3.5 3.5 0 0 1-7 0ZM6 10v2a7 7 0 0 0 14 0v-2m-7 9v3m-4 0h8',
  grille:'M4 3h16q1 0 1 1v16q0 1-1 1H4q-1 0-1-1V4q0-1 1-1ZM9 4v16m6-16v16M4 9h16M4 15h16',
  info:'M12 22A10 10 0 1 0 12 2a10 10 0 0 0 0 20ZM12 10v7m0-11v1'
};

function Shape({icon}:{icon:keyof typeof items}){
  return <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="1.7" strokeLinecap="round" strokeLinejoin="round" aria-hidden="true">
    <path d={items[icon]}/>
  </svg>;
}
function Proof(){
  const slot=useSlot(model);
  const [selectors]=useState(()=>new Map<string,number>());
  const [reference,setReference]=useState(false);
  const [magnified,zoom]=useState(false);
  const [closed,setClosed]=useState(true);
  const [microphones,show]=useState(true);
  const [help,setHelp]=useState(false);
  const [side,view]=useState<Side>(combo?'mics':available[0]);
  const speaker=side==='mics';
  const select=(next:Side)=>{if(!available.includes(next))return;view(next);setHelp(false);};
  // Legacy front and back use their original navigation buttons. Sync the
  // requested side both for keyboard shortcuts and for the proof toolbar.
  useLayoutEffect(()=>{
    if(reference && !speaker){
      const host=document.querySelector<HTMLElement>('.proof-stage .equipment-body[data-side]');
      if(host && host.dataset.side!==side)host.querySelector<HTMLButtonElement>('.equipment-turn')?.click();
    }
  },[reference,side,speaker]);
  useEffect(()=>{
    function key(e:KeyboardEvent){
      if(e.altKey||e.ctrlKey||e.metaKey||e.repeat)return;
      if(e.code==='Escape'){setHelp(false);zoom(false);}
      if(e.code==='Digit1')setReference(true);
      if(e.code==='Digit2')setReference(false);
      if(e.code==='KeyF')select('front');
      if(e.code==='KeyR')select('rear');
      if(e.code==='KeyC')select('mics');
      if(e.code==='KeyM'&&speaker)show(old=>!old);
      if(e.code==='KeyG'&&speaker&&!reference)setClosed(old=>!old);
      if(e.code==='KeyZ')zoom(old=>!old);
    }
    window.addEventListener('keydown',key);
    return ()=>window.removeEventListener('keydown',key);
  },[reference,speaker]);
  // Use the built-in descriptor renderer with the actual 0.9.4 sprites.
  // Its saved parameter values are shared with the new artwork.
  const displayed=reference?{...slot,id:'reference-art'}:slot;
  return <main className="proof" data-id={slug} data-view={side} data-tabs={available.length>1} data-reference={reference} data-open={!reference&&!closed} data-mics={microphones}>
    <header className="proofbar">
      <div className="proof-title"><img src={mark} alt="ToneCoil"/>
        <div><h1>{meta.brand} <b>{meta.title}</b></h1><p>{model.collection?.toUpperCase()} <em>·</em> {meta.voice}</p></div></div>
      <div className="compare" role="group" aria-label="Оформление">
        <button aria-pressed={reference} onClick={()=>setReference(true)} title="Пакет версии 0.9.4 · 1">0.9.4</button>
        <button aria-pressed={!reference} onClick={()=>setReference(false)} title="Обновлённое оформление · 2">Новый вариант</button>
      </div>
      <div className="proof-tools">
        {speaker&&<><button disabled={reference} aria-label="Решётка" title="Показать или снять решётку · G"
          aria-pressed={reference||closed} onClick={()=>setClosed(old=>!old)}><Shape icon="grille"/><span>Решётка</span></button>
        <button title="Показать или скрыть микрофоны · M" aria-label="Микрофоны" aria-pressed={microphones}
          onClick={()=>show(old=>!old)}><Shape icon="mic"/></button></>}
        <button title="Увеличение · Z" aria-label="Увеличение" aria-pressed={magnified}
          onClick={()=>zoom(old=>!old)}><Shape icon={magnified?'fit':'zoom'}/></button>
        <button aria-label="Справка" title="Как сравнивать" aria-expanded={help}
          onClick={()=>setHelp(prev=>!prev)}><Shape icon="info"/></button>
      </div>
      {available.length>1&&<div className="proof-views" role="group" aria-label="Ракурс">
        {available.map(opt=><button type="button" key={opt} onClick={()=>select(opt)}
          aria-pressed={side===opt} title={captions[opt]+' · '+shortcuts[opt]}>{captions[opt]}</button>)}
      </div>}
    </header>
    <div className="proof-stage" style={speaker ? mixerTextures() : undefined} onPointerDown={()=>setHelp(false)} onClickCapture={e=>{
      if(e.isTrusted && reference && (e.target as Element).closest('.equipment-turn'))view(side==='rear'?'front':'rear');
    }}>
      <EquipmentPanel selectors={selectors} slot={displayed} equipment={slot.panel!.equipment!} tr={tr} generation="preview" speaker={speaker} levelsHidden={reference} rear={side==='rear'} magnified={magnified}/>
    </div>
    {help&&<aside className="proof-help">
      <button onClick={()=>setHelp(false)} title="Закрыть" aria-label="Закрыть">×</button>
      <h2>{model.name}</h2>
      <p>Клавиши <kbd>1</kbd> и <kbd>2</kbd> переключают оформление. Обе версии используют настройки одного пресета. Для 0.9.4 загружается графика исходного пакета.</p>
      {slug==='vh4'&&<p>Нажмите красную кнопку CH 1–4, чтобы выбрать канал. Пять регуляторов каждого канала идут по диагонали от Gain до Bass. Для каждого канала у ToneCoil есть тумблер Bright. Справа находятся общие Volume, Presence и Deep. Power включает усилитель или переводит его в байпас.</p>}
      {slug==='powerball'&&<p>Ch I / II выбирает канал. Gain Lo / Hi переключает Clean и Crunch на первом канале, Lo Lead и Hi Lead на втором. Одна ручка Master задаёт общую громкость. Клавиша Power включает усилитель или переводит его в байпас.</p>}
      {slug==='jazz-combo'&&<p>Панель воспроизводит второй канал JC-120. У переключателя справа от DEPTH три положения — VIB, OFF и CHORUS. POWER выключает весь комбик. Гнёзда HIGH и LOW показывают расположение входов на оригинале. Подключение выполняется на схеме.</p>}
      {slug==='jca100h'&&<p>Левый тумблер выбирает канал NORMAL или OVERDRIVE. Правый включает усилитель или переводит его в байпас. На синей версии 333 ручки и параметры ToneCoil имеют одинаковую шкалу от 0 до 9.</p>}
      {slug==='hiamp'&&<p>Белая риска на узком конце ручки показывает положение. Правый тумблер MAINS включает усилитель в нижнем положении. Соседний выбирает вход BRIDGE или NORMAL.</p>}
      {slug==='v3m'&&<p><kbd>F</kbd> Лицевая панель <kbd>R</kbd> Задняя панель. Слева от входа CH 3 включает третий канал, в положении SELECT действует соседний переключатель CH 1 или CH 2. Сзади находятся подсветка, BOOST и POWER MODE.</p>}
      {combo&&<p><kbd>F</kbd> Передняя панель {available.includes('rear')&&<><kbd>R</kbd> Задняя </>}<kbd>C</kbd> Динамик. В виде «Динамик» новая версия показывает весь комбик, а 0.9.4 открывает нижнюю часть корпуса отдельно.</p>}
      {available.includes('front')&&<p>Потяните ручку вверх или вниз. Для точной настройки удерживайте Shift. Тумблер можно перетащить или переключить щелчком.{slug==='mark-iii'&&' Кнопки над ручками включают отдельные режимы. Нажмите на кнопку или её подпись. Янтарный свет показывает включённый режим.'}</p>}
      {available.includes('mics')&&<p>Перетащите микрофон за корпус. Щелчок открывает выбор модели, двойной щелчок возвращает исходную позицию.</p>}
      <p>{available.includes('mics')&&<><kbd>G</kbd> Решётка нового кабинета<br/><kbd>M</kbd> Микрофоны и кабели<br/></>}<kbd>Z</kbd> Масштаб и перемещение</p>
      <small>Это локальный просмотр без звука. Пресеты ToneCoil остаются без изменений.</small>
    </aside>}
  </main>;
}
createRoot(document.getElementById('root')!).render(<Proof/>);
