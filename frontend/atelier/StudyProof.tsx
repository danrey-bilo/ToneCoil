import { useEffect, useMemo, useState } from 'react';
import { createRoot } from 'react-dom/client';
import '../src/app.css';
import { send } from '../src/api';
import { translator } from '../src/i18n';
import { EquipmentPanel } from '../src/modules/EquipmentPanel';
import { PanelFeedback, PanelReadout } from '../src/modules/hardware/Readout';
import { drawingFor } from '../src/modules/hardware/registry';
import type { Box } from '../src/modules/hardware/design';
import { library, useSlot } from './bridge';
import mark from '../../Config/ToneCoilIcon.png';
type Preview = {
  slug:string; brand:string; title:string; voice:string; detail:Box[]; help:string[];
  presets:{number?:string;label:string;values:number[]}[];
};
const preview = (window as unknown as { proofModel:Preview }).proofModel;
const {slug, presets}=preview;
import './MarkIICProof.css';
import './StudyProof.css';

const tr = translator('ru');
const factory = library[slug];
const pedal = slug==='ibanez-ts9';
const settings = pedal?'Настройки педали':'Настройки усилителя';
const entire = pedal?'Вся педаль':'Весь усилитель';
const drawing = drawingFor(factory)!;
const detail = {
  ...drawing,
  pages: drawing.pages.map((page, i) => ({
    ...page,
    controls: pedal?page.controls.filter(c=>c.type==='dial'):page.controls,
    crop: preview.detail[i]
  }))
};
const paths = {
  loupe: 'M10 17A7.2 7.2 0 1 1 10 2.6a7.2 7.2 0 0 1 0 14.4Zm5.3-2 6.1 6.1M7 9.8h6M10 6.8v6',
  fit: 'M4 9V4h5m6 0h5v5M4 15v5h5m6 0h5v-5',
  panel: 'M3 5.5h18v13H3zm0 7h18M6 9h.4m3 0h.4m3 0h.4m3 0h1.7',
  help: 'M12 21.3a9.3 9.3 0 1 1 0-18.6 9.3 9.3 0 1 1 0 18.6ZM12 10.8v5.6M12 7.3v.2',
  cross: 'm6 6 12 12M18 6 6 18',
  arrow: 'm6 9 6 6 6-6',
  preset: 'M4 5h16M4 12h16M4 19h16M9 3v4m7 3v4m-9 3v4',
};

function Icon({name}: {name: keyof typeof paths}) {
  return <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="1.7"
    strokeLinecap="round" strokeLinejoin="round" aria-hidden="true"><path d={paths[name]}/></svg>;
}

type Face = 'front' | 'rear';

function Proof() {
  const [side, setSide] = useState<Face>('front');
  const [magnified, zoom] = useState(false);
  const [strip, isolate] = useState(false);
  const [help, explain] = useState(false);
  const [selection, choose] = useState({preset:0});
  const { preset } = selection;
  const initial = useMemo(() => ({
    ...factory,
    fields: factory.fields.map((field,i) => ({...field, value:presets[preset].values[i]}))
  }), [selection]);
  const slot = useSlot(initial);
  const oversample = pedal && slot.fields.find(f=>f.key==='Oversample' && f.kind==='choice');
  const changed = slot.bypassed || slot.fields.some((f,i)=>f.value!==initial.fields[i].value);

  function view(next:Face) {
    explain(false);
    setSide(next);
  }
  function focus(next:boolean) {
    explain(false);
    isolate(next);
    zoom(false);
  }
  useEffect(() => {
    function key(e:KeyboardEvent) {
      if(e.altKey || e.ctrlKey || e.metaKey || e.repeat || e.defaultPrevented) return;
      if(e.target instanceof HTMLSelectElement && e.code!=='Escape') return;
      if(e.code==='Escape') {
        explain(false);
        zoom(false);
      } else if (e.code==='KeyF') view('front');
      else if(e.code==='KeyR' && drawing.pages.length>1) view('rear');
      else if(e.code==='Digit1') focus(true);
      else if(e.code==='Digit2') focus(false);
      else if(e.code==='KeyZ') {
        explain(false);
        zoom(prev=>!prev);
      }
    }
    window.addEventListener('keydown',key);
    return ()=>window.removeEventListener('keydown',key);
  },[]);

  return <main className="proof" data-id={slug} data-view={side} data-reference={strip} data-zoom={magnified}>
    <header className="mi-bar">
      <div className="mi-title">
        <img src={mark} alt="ToneCoil"/>
        <div>
          <h1>{preview.brand} <strong>{preview.title}</strong></h1>
          <p>California Drive <span>·</span> {preview.voice}</p>
        </div>
      </div>
      {drawing.pages.length>1 && <div className="mi-sides" role="group" aria-label="Сторона усилителя">
        <button type="button" aria-pressed={side==='front'} onClick={()=>view('front')} title="Лицевая панель · F">Спереди</button>
        <button type="button" aria-pressed={side==='rear'} onClick={()=>view('rear')} title="Задняя панель · R">Сзади</button>
      </div>}
      <div className="mi-tools">
        <label className="mi-preset" title={settings+' · '+presets[preset].label}>
          <Icon name="preset"/>
          <span>{presets[preset].label}{changed && ' *'}</span><Icon name="arrow"/>
          <select aria-label={settings} value={changed ? 'changed' : preset}
            onChange={event=>{
              explain(false);
              choose({preset:Number(event.currentTarget.value)});
              event.currentTarget.blur();
            }}>
            {changed && <option value="changed" disabled>Изменено</option>}
            {presets.map((p,i)=><option key={i} value={i}>{p.number ? p.number+' · ' : ''}{p.label}</option>)}
          </select>
        </label>
        {oversample && <button className="ts-hq" aria-label="Oversample" aria-pressed={oversample.value===1}
          title={'Oversample · '+(oversample.value?'Вкл.':'Выкл.')} onClick={()=>{
            explain(false);
            send('choice',{instance:slot.instance,generation:'preview',key:oversample.key,value:1-oversample.value});
          }}>HQ</button>}
        <button aria-pressed={strip} aria-label="Только панель" title={strip?entire+' · 2':'Только панель · 1'}
          onClick={()=>focus(!strip)}><Icon name="panel"/></button>
        <button aria-pressed={magnified} aria-label="Увеличение" title="Увеличение · Z"
          onClick={()=>{explain(false);zoom(!magnified);}}><Icon name={magnified?'fit':'loupe'}/></button>
        <button aria-expanded={help} aria-label="Справка" title="Управление" onClick={()=>explain(old=>!old)}>
          <Icon name={help?'cross':'help'}/></button>
      </div>
    </header>
    <div className="proof-stage" data-panel-host onPointerDown={()=>explain(false)}>
      <EquipmentPanel slot={slot} key={preset+(strip?"/panel":"/full")} equipment={slot.panel!.equipment!} tr={tr} generation="preview"
        rear={side==='rear'} magnified={magnified} drawing={strip?detail:drawing}/>
      <PanelReadout/>
    </div>
    {help && <aside className="mi-help" aria-label="Управление">
      <h2>{preview.title}</h2>
      <p>Потяните ручку вверх или вниз. Для точной настройки зажмите <kbd>Shift</kbd>. Для кругового движения удерживайте <kbd>Ctrl</kbd>. Двойной щелчок по плавному регулятору возвращает значение пресета.</p>
      {preview.help.map(line=><p key={line}>{line}</p>)}
      <p>{drawing.pages.length>1 && <><kbd>F</kbd> Спереди <kbd>R</kbd> Сзади<br/></>}
        <kbd>1</kbd> Только панель <kbd>2</kbd> {entire}<br/>
        <kbd>Z</kbd> Увеличение. Перемещайте вид за корпус.</p>
      <small>Локальный просмотр без звука. Изменения остаются в этом окне до перезагрузки.</small>
    </aside>}
  </main>;
}

createRoot(document.getElementById('root')!).render(<PanelFeedback><Proof/></PanelFeedback>);
