import { observePixelDensity } from './pixelDensity';
import { FittingLayer } from './FittingLayer';
import { SurfaceLayer } from './SurfaceLayer';
import { memo, useId, useLayoutEffect, useRef, type CSSProperties } from 'react';
import { driverForeshortening, driverRect, type Baffle } from './baffles';
import './satch-60.css';

// Each rear-mounted Vintage 30 has its own paper, leads and perspective.
const drivers=[
  '/factory/hardware/parts/mesa-v30-nw.webp','/factory/hardware/parts/mesa-v30-se.webp',
  '/factory/hardware/parts/mesa-v30-ne.webp','/factory/hardware/parts/mesa-v30-sw.webp'
];
const faceArea={x:64,y:57,width:872,height:876,preserveAspectRatio:'none'};
const physical={width:1000,height:1000,preserveAspectRatio:'none'};
const swatches=['/factory/hardware/stock/recto-weave-mini.webp',
  '/factory/hardware/stock/recto-weave-small.webp','/factory/hardware/stock/recto-weave-mid.webp',
  '/factory/hardware/stock/recto-weave.webp'];

export const Rectifier=memo(function Rectifier({face,fail}:{face:Baffle;fail():void}){
  const prefix='recto'+useId().replace(/[^a-zA-Z0-9]/g,'')+'-';
  const ref=(key:string)=>'url(#'+prefix+key+')';
  const surface=useRef<SVGImageElement>(null);
  useLayoutEffect(()=>{
    const fabric=surface.current;
    const panel=fabric?.ownerSVGElement;
    if(!fabric||!panel)return;
    const setPitch=()=>{
      const width=panel.getBoundingClientRect().width*devicePixelRatio*.872;
      const href=swatches[width<453?0:width<781?1:width<1400?2:3];
      if(fabric.getAttribute('href')!==href)fabric.setAttribute('href',href);
    };
    setPitch();
    const observer=new ResizeObserver(setPitch);
    observer.observe(panel);
    const stop = observePixelDensity(setPitch);
    return ()=>{observer.disconnect();stop();};
  },[]);
  const holes=face.drivers.map(([cx,cy,r],i)=>({cx,cy,rx:r*283/309,ry:r*283/309*face.ratio*driverForeshortening(face,i)}));
  return <svg className="hp-baffle hp-recto" data-fabric="black-bronco" data-voice={face.voice}
    data-inches={face.inches} viewBox="0 0 1000 1000" preserveAspectRatio="none" aria-hidden="true"
    style={{'--cone-opacity':face.opacity} as CSSProperties}>
    <defs>
      <clipPath id={prefix+'sheet'}><rect x="65" y="58" width="870" height="874" rx="8"/></clipPath>
      <clipPath id={prefix+'holes'}>{holes.map((hole,i)=><ellipse {...hole} key={i}/>)}</clipPath>
      <radialGradient id={prefix+'lip'} cx=".494" cy=".522" r=".515">
        <stop offset=".72" stopColor="#0d0804" stopOpacity="0"/>
        <stop offset=".915" stopColor="#0b0706" stopOpacity=".33"/>
        <stop offset=".978" stopColor="#080606" stopOpacity=".88"/>
        <stop offset="1" stopColor="#050405"/>
      </radialGradient>
      <linearGradient id={prefix+'edge'} x1=".23" y1=".03" x2=".71" y2=".91">
        <stop stopColor="#080607"/><stop offset=".50" stopColor="#121011"/><stop offset="1" stopColor="#393533"/>
      </linearGradient>
      <radialGradient id={prefix+'transmission'}>
        <stop stopColor="#110f11" stopOpacity=".232"/>
        <stop offset=".24" stopColor="#110f11" stopOpacity=".176"/>
        <stop offset=".68" stopColor="#0b0b0c" stopOpacity=".15"/>
        <stop offset=".845" stopColor="#121012" stopOpacity=".203"/>
        <stop offset=".91" stopColor="#141215" stopOpacity=".11"/>
        <stop offset="1" stopColor="#141215" stopOpacity="0"/>
      </radialGradient>
    </defs>
    <g className="hp-aperture" clipPath={ref('sheet')}>
      <g data-layer="baffle-grain">
        <SurfaceLayer {...faceArea} href="/factory/hardware/stock/recto-board.webp" onError={fail}/>
        {holes.map((hole,i)=><ellipse key={i} {...hole} fill="#090809"/>)}
      </g>
      <g clipPath={ref('holes')}>
        <g className="hp-speakers" data-layer="cones">
          {face.drivers.map((speaker,i)=><SurfaceLayer key={i} data-cone={i} {...driverRect(face,speaker)}
            preserveAspectRatio="none" href={drivers[i]} onError={fail}/>)}
        </g>
        <g data-layer="aperture">
          {holes.map((hole,i)=><g key={i}>
            <ellipse {...hole} fill={ref('lip')}/>
            <ellipse {...hole} cy={hole.cy+(i===0||i===2?4.25:0)} fill="none" stroke="#080709" strokeWidth="10.8"/>
            <ellipse {...hole} fill="none" stroke={ref('edge')} strokeWidth="4.3"/>
          </g>)}
        </g>
      </g>
      <image ref={surface} {...faceArea} data-layer="weave" className="hp-cover" onError={fail}/>
      <g data-layer="cloth-shadow">
        {holes.map(({cx,cy,rx,ry},i)=><ellipse cx={cx} cy={cy} rx={rx*1.126} ry={ry*1.126} key={i} fill={ref('transmission')}/>)}
      </g>
    </g>
    <FittingLayer {...physical} data-layer="feet" source="recto-boots" onError={fail}/>
    <SurfaceLayer {...physical} data-layer="enclosure" href="/factory/hardware/stock/recto-shell.webp" onError={fail}/>
    <SurfaceLayer {...physical} data-layer="recess" href="/factory/hardware/stock/recto-shade.webp" onError={fail}/>
    <SurfaceLayer {...physical} data-layer="piping" href="/factory/hardware/stock/recto-cord.webp" onError={fail}/>
    <FittingLayer {...physical} data-layer="corners" source="recto-caps" onError={fail}/>
    <FittingLayer {...physical} data-layer="fasteners" source="recto-rivets" onError={fail}/>
    <Plate prefix={prefix}/>
  </svg>;
});

// The plate is die cast. Build its stepped border, raised letters and
// two fasteners separately so they can be inspected with the cloth off.
const legend={
 E:'M23 0H0V20H23M0 10H20',
 N:'M0 20V0H3L22 20H25V0',
 G:'M26 5Q26 0 21 0H5Q0 0 0 5V15Q0 20 5 20H22Q26 20 26 16V11H14',
 I:'M0 0L.035 20',
 R:'M0 20V0H19Q25 0 25 6Q25 12 20 12H0M20 12Q25 12 25 17V20'
};
const inscription=[['E',151],['N',181],['G',216],['I',252],['N',263],['E',299],
  ['E',332],['R',365],['I',400],['N',412],['G',448]] as const;
const mesa=[
  'M64 46H121L135 70L148 46H210L194 60V92L211 106H146L162 92V60L139 106H124L100 61V93L117 106H64L82 92V61Z',
  'M218 46H336V66L317 56H268V69H295L308 63V87L295 81H268V96H317L337 78V106H219L236 92V60Z',
  'M345 82Q367 97 400 97Q417 97 417 92Q417 88 393 87C354 86 341 77 341 65C341 45 369 37 416 49L430 44V66Q410 53 375 54Q362 54 362 58C362 63 384 62 404 64C432 66 443 74 443 86C443 106 415 114 360 102L345 109Z',
  'M437 107L452 96L475 57L463 46H531L519 57L546 95L562 107H498L514 96L511 92H473L471 97L483 107ZM482 82H502L492 67Z'
];
function Plate({prefix}:{prefix:string}){
  const paint=(id:string)=>'url(#'+prefix+id+')';
  const rim='M42 25H580Q606 25 606 51V146Q606 173 580 173H485Q477 195 453 195H168Q146 195 136 173H42Q16 173 16 147V51Q16 25 42 25Z';
  return <g className="hp-recto-signs" transform="translate(500 435) scale(.526 .48337) translate(-311 -110)">
    <defs>
      <linearGradient id={prefix+'rim'} x1=".09" y1="0" x2=".28" y2="1">
        <stop stopColor="#f4f1e7"/><stop offset=".24" stopColor="#bfbdba"/>
        <stop offset=".6" stopColor="#e0dfd6"/><stop offset="1" stopColor="#b6b5b0"/>
      </linearGradient>
      <linearGradient id={prefix+'field'} x1=".1" y1="0" x2=".5" y2="1">
        <stop stopColor="#48484b"/><stop offset=".53" stopColor="#404043"/><stop offset="1" stopColor="#333233"/>
      </linearGradient>
      <radialGradient id={prefix+'stud'} cx=".29" cy=".2" r=".78">
        <stop stopColor="#fffbed"/><stop offset=".23" stopColor="#bebbb3"/>
        <stop offset=".48" stopColor="#363334"/><stop offset=".78" stopColor="#141213"/>
        <stop offset=".93" stopColor="#635d56"/><stop offset="1" stopColor="#211f1f"/>
      </radialGradient>
      <clipPath id={prefix+'relief'}><path d={rim}/></clipPath>
      <g id={prefix+'type'}>
        {mesa.map((d,i)=><path d={d} fillRule="evenodd" key={i}/>)}
        <g transform="translate(14 0) scale(.955 1)" strokeWidth="5.83" fill="none" strokeLinecap="round" strokeLinejoin="round">
          {inscription.map(([glyph,x])=><path key={x} transform={'translate('+x+' 147)'} d={legend[glyph]}/>)}
        </g>
      </g>
    </defs>
    <g data-layer="badge-shadow">
      {[4,8,12,16,20,24].map((width,i)=><path key={i} d={rim} transform={'translate(3 '+(6+i*1.17)+')'}
        stroke="#060407" fill="#060407" opacity={.28-i*.039} strokeWidth={width}/>)}
    </g>
    <g data-layer="shield">
      <path d={rim} transform="translate(.6 4)" fill="#161519" stroke="#131212" strokeWidth="4"/>
      <path d={rim} fill={paint('rim')} stroke="#eeeae1" strokeWidth="1.36"/>
      <rect x="25" y="34" width="572" height="130" rx="18" stroke="#58575a" strokeWidth="1.5" fill={paint('field')}/>
      <rect x="133" y="119" width="355" height="76" rx="36" fill={paint('rim')}/>
      <rect x="141" y="127" width="339" height="60" rx="29" fill={paint('field')} stroke="#666362" strokeWidth="2"/>
    </g>
    <g data-layer="badge-ink">
      <use href={'#'+prefix+'type'} transform="translate(1.2 2.4)" fill="#19171a" stroke="#18181a"/>
      <use href={'#'+prefix+'type'} fill={paint('rim')} stroke={paint('rim')}/>
    </g>
    <image clipPath={paint('relief')} data-layer="texture" href="/factory/hardware/stock/recto-stipple.webp" x="14" y="23" width="594" height="174" opacity=".096" preserveAspectRatio="none"/>
    <g data-layer="screws">
      {[43,578].map((x,i)=><g transform={'translate('+x+' 98)'} key={x}>
        <circle cy="1" r="8.1" fill="#181615"/><circle r="7.5" fill={paint('stud')}/>
        <path transform={'rotate('+(i?-19:25)+')'} d="M-1 -5H1L1.45 -1.35L5 -1V1L1.32 1.28L1 5H-1L-1.42 1.39L-5 1V-1L-1.38 -1.45Z" fill="#110e0d"/>
      </g>)}
    </g>
  </g>;
}
