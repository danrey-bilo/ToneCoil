// Silent fixture for evaluating the host's actual cabinet controls.
import { useEffect, useState } from 'react';
import { createRoot } from 'react-dom/client';
import '../src/app.css';
import { translator } from '../src/i18n';
import { EquipmentPanel } from '../src/modules/EquipmentPanel';
import { library, useSlot } from './bridge';
import mark from '../../Config/ToneCoilIcon.png';
import { mixerTextures } from './embeddedHardware';
import './compare.css';
import './micLevels.css';

const tr = translator('ru');
const jazz = library['jazz-combo'];
const symbols = {
  grille:'M4 3H20Q21 3 21 4V20Q21 21 20 21H4Q3 21 3 20V4Q3 3 4 3ZM9 4V20M15 4V20M4 9H20M4 15H20',
  zoom:'M9.8 17.4a7.6 7.6 0 1 1 0-15.2 7.6 7.6 0 0 1 0 15.2Zm5.6-2 6.2 6.2M6.5 9.8h6.6M9.8 6.5v6.6',
  fit:'M8 3H3v5m13-5h5v5M3 16v5h5m8 0h5v-5M8 8h8v8H8z',
  levels:'M6 3V8M6 13V21M18 3V12M18 17V21M3 8H9V13H3ZM15 12H21V17H15Z'
};

function Session(){
  const slot=useSlot(jazz);
  const [zoom,setZoom]=useState(false);
  const [open,setOpen]=useState(false);
  const [visible,show]=useState(true);
  useEffect(()=>{
    function key(e:KeyboardEvent){
      if(e.ctrlKey||e.altKey||e.metaKey||e.repeat||e.defaultPrevented||document.querySelector('[role=menu],input:focus'))return;
      if(e.code==='KeyZ')setZoom(z=>!z);
      if(e.code==='KeyG')setOpen(g=>!g);
      if(e.code==='KeyM')show(s=>!s);
      if(e.code==='Escape')setZoom(false);
    }
    window.addEventListener('keydown',key);
    return ()=>window.removeEventListener('keydown',key);
  },[]);
  const tools=[
    [open?'Показать решётку':'Снять решётку','grille',open,()=>setOpen(!open),'G'],
    ['Громкость микрофонов','levels',visible,()=>show(!visible),'M'],
    [zoom?'Уместить целиком':'Увеличить',zoom?'fit':'zoom',zoom,()=>setZoom(!zoom),'Z']
  ] as const;
  return <main className="proof mic-preview" data-open={open} data-mixer={visible}>
    <header className="proofbar">
      <div className="proof-title"><img src={mark} alt="ToneCoil"/>
        <div><h1>Jazz Amp 120 Combo</h1><p>VELVET ROOM <em>·</em> 2 × 12″</p></div>
      </div>
      <div className="proof-tools">{tools.map(([name,icon,checked,action,code])=>
        <button key={code} type="button" title={name+' · '+code} aria-label={name} onClick={action} aria-pressed={checked}>
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="1.7" strokeLinecap="round" strokeLinejoin="round" aria-hidden="true"><path d={symbols[icon]}/></svg>
          {code!=='Z'&&<span>{code==='G'?'Решётка':'Микрофоны'}</span>}
        </button>)}</div>
    </header>
    <div className="proof-stage" style={mixerTextures()}>
      <EquipmentPanel slot={slot} equipment={slot.panel!.equipment!} tr={tr} generation="preview" speaker magnified={zoom}
        levelsHidden={!visible}/>
    </div>
  </main>;
}
createRoot(document.getElementById('root')!).render(<Session/>);
