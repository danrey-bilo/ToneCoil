import { observePixelDensity } from './pixelDensity';
import { FittingLayer } from './FittingLayer';
import { SurfaceLayer } from './SurfaceLayer';
import { memo, useId, useLayoutEffect, useRef, type CSSProperties } from 'react';
import { driverRect, type Baffle } from './baffles';
import './jazz-grille.css';

const W=1600,H=1328;
const weave=[
  '/factory/hardware/stock/jz-weave-mini.webp','/factory/hardware/stock/jz-weave-small.webp',
  '/factory/hardware/stock/jz-weave-mid.webp','/factory/hardware/stock/jz-weave.webp'
];
const caps=['/factory/hardware/stock/jz-cap-a.webp','/factory/hardware/stock/jz-cap-b.webp'];
const corners=[[28,84],[70,42],[1529,42],[1571,84],[1571,1123],[1532,1162],[65,1161],[28,1123]];
const cloth={x:59,y:264,width:1482,height:842};
const stamp='M14 354V14H589A102 102 0 0 1 589 218H201V278H702 M84 354V84H597V145H209A99 99 0 0 0 209 343H702';
// Outlines in a local coordinate system keep the small counters open and
// the logotype independent of the installed fonts.
const text=[
  'M0 563V424H91C136 424 149 482 112 499C132 505 124 548 135 563H107C96 537 110 508 82 508H24V563ZM24 441V489H83C112 489 112 441 83 441Z',
  'M137 513A66 54 0 1 1 269 513A66 54 0 1 1 137 513ZM162 513A41 37 0 1 1 244 513A41 37 0 1 1 162 513Z',
  'M282 424H307V563H282Z',
  'M324 492C330 450 426 442 432 493V563H411L407 554C369 581 307 563 320 528C329 502 366 505 406 504C404 471 359 472 349 492ZM406 520C382 521 342 516 343 537C343 562 411 551 406 520Z',
  'M449 563V461H472V474C509 444 562 461 562 496V563H537V497C537 471 474 468 474 510V563Z',
  'M673 424H698V563H674V554C636 582 572 565 572 513C572 467 630 442 673 473ZM597 513A38 37 0 1 1 673 513A38 37 0 1 1 597 513Z'
].join('');

function Screw({x,y,i,size=13}:{x:number;y:number;i:number;size?:number}){
  const w=size*1.72;
  return <g transform={'translate('+x+' '+y+')'}>
    <circle r={size*.59} cy=".6" fill="#121216" stroke="#48494e" strokeWidth=".78"/>
    <svg x={-w/2} y={-w/2} width={w} height={w} overflow="hidden" opacity=".36" viewBox={(i%2)+' '+(i>>1)%2+' 1 1'}>
      <image width="2" height="2" href="/factory/hardware/parts/phillips.webp"/>
    </svg>
    <path d="M-4 -.35Q-4 -1 -3 -2M2.6 -2.05L3.8 -.8" fill="none" stroke="#f8faff" strokeWidth="1.3"
      strokeLinecap="round" opacity=".84" transform={'scale('+size/13+')'}/>
  </g>;
}

function Plaque({id}:{id:string}){
  const ref=(key:string)=>'url(#'+id+key+')';
  return <g className="hp-jazz-sign" transform="translate(125 277)">
    <defs>
      <filter id={id+'cast'} x="-.24" y="-.25" width="1.5" height="1.55">
        <feGaussianBlur stdDeviation="3.3"/>
      </filter>
      <linearGradient id={id+'sign'} x2=".92" y2=".84">
        <stop stopColor="#3b3e46"/><stop offset="1" stopColor="#2b2e35"/>
      </linearGradient>
      <linearGradient id={id+'emboss'} x2=".08" y2="1">
        <stop stopColor="#fdffff"/><stop offset=".29" stopColor="#dfe9f8"/>
        <stop offset=".55" stopColor="#f8fcff"/><stop offset="1" stopColor="#e9eef8"/>
      </linearGradient>
      <g id={id+'mark'}>
        <path d={stamp} fill="none" stroke="currentColor" strokeWidth="26" strokeLinejoin="round"/>
        <path d={text} fillRule="evenodd" fill="currentColor"/>
      </g>
    </defs>
    <rect data-layer="badge-shadow" x="1" y="4.3" width="159" height="133" rx="3" fill="#030305" opacity=".91" filter={ref('cast')}/>
    <g data-layer="badge">
      <rect x="-.4" y="1" width="157.2" height="131" rx="3" fill="#060608" stroke="#070708" strokeWidth="1.7"/>
      <rect width="156.6" height="128.4" rx="2.3" fill={ref('sign')} stroke="#626773" strokeWidth=".9"/>
      <rect x="1" y="1" width="155" height="127" rx="2" fill={ref('grain')} opacity=".146"/>
    </g>
    <g data-layer="badge-ink" transform="translate(5 4) scale(.209)">
      <use href={'#'+id+'mark'} y="12" x="4" color="#050507" stroke="#050507" strokeWidth="9"/>
      <use href={'#'+id+'mark'} y="5" x="1" color="#8d939d"/>
      <use href={'#'+id+'mark'} color="#eff5ff"/>
      <path d={stamp} fill="none" stroke={ref('emboss')} strokeWidth="20" strokeLinejoin="round"/>
      <path d={text} fillRule="evenodd" fill={ref('emboss')}/>
    </g>
    <g data-layer="screws">
      <Screw x={38.5} y={92} size={8.6} i={1}/><Screw x={119.3} y={92} size={8.6} i={2}/>
    </g>
  </g>;
}

// The amplifier close-up and full combo use the same head rail, strap,
// corner protectors and hardware. Clip each pass separately for PSD export.
export function JazzTrim({fail,full=false}:{fail():void;full?:boolean}){
  const id='trim-'+useId().replace(/[^a-zA-Z0-9]/g,'')+'-';
  const ref=(key:string)=>'url(#'+id+key+')';
  const crop=full?undefined:ref('head');
  // The head shows the first 244 design rows at two source pixels per row.
  const visibleRows = full ? undefined : 488;

  return <>
    <defs>
      <clipPath id={id+'head'}><rect width="1600" height="244"/></clipPath>
      <clipPath id={id+'outside'}>
        <path clipRule="evenodd" d="M0 0H1600V1192H0ZM7 19H1593V1182H7Z"/>
      </clipPath>
      <clipPath id={id+'front'}><rect x="18" y="31" width="1564" height="1140"/></clipPath>
      <pattern id={id+'grain'} width="280" height="280" patternUnits="userSpaceOnUse">
        <image width="280" height="280" href="/factory/hardware/stock/paint.webp" onError={fail}/>
      </pattern>
    </defs>
    <image data-layer="handle" x="480" width="640" height="24" href="/factory/hardware/stock/jz-strap.webp" onError={fail}/>
    <image data-layer="buckle" x="480" width="640" height="24" href="/factory/hardware/stock/jz-shoes.webp" onError={fail}/>
    <g data-layer={full?'fasteners':'screws'} clipPath={crop}>
      <FittingLayer clipPath={ref('outside')} width={1600} height={1192} source="jz-studs" visibleRows={visibleRows} onError={fail}/>
    </g>
    <g data-layer="enclosure" clipPath={crop}>
      <rect x="44" y="47" width="1512" height="1104" fill="#0b0b0e"/>
      <rect x="44" y="55" width="1512" height="240" fill={ref('grain')} opacity=".08"/>
      {full
        ? <SurfaceLayer width="1600" height="1186" href="/factory/hardware/stock/jz-shell.webp" onError={fail}/>
        : <image width="1600" height="248" href="/factory/hardware/display/stock/jz-shell-head.webp" onError={fail}/>}
    </g>
    <g data-layer={full?'fasteners':'screws'} clipPath={crop}>
      <FittingLayer clipPath={ref('front')} width={1600} height={1192} source="jz-studs" visibleRows={visibleRows} onError={fail}/>
    </g>
    <FittingLayer data-layer="corners" clipPath={crop} width={1600} height={1200} source="jz-corners" visibleRows={visibleRows} onError={fail}/>
    <g data-layer="screws" className="hp-jazz-screws">
      {corners.slice(0,full?8:4).map(([x,y],i)=><Screw x={x} y={y} key={i} i={i}/>)}
    </g>
  </>;
}

export const JazzGrille=memo(function JazzGrille({face,fail}:{face:Baffle;fail():void}){
  const id='jz-'+useId().replace(/[^a-zA-Z0-9]/g,'')+'-';
  const ref=(key:string)=>'url(#'+id+key+')';
  const sheet=useRef<SVGImageElement>(null);
  useLayoutEffect(()=>{
    const fabric=sheet.current,frame=fabric?.ownerSVGElement;
    if(!frame||!fabric)return;
    const setPitch=()=>{
      const width=frame.getBoundingClientRect().width*devicePixelRatio*cloth.width/W;
      const href=weave[width<435?0:width<806?1:width<1512?2:3];
      if(fabric.getAttribute('href')!==href)fabric.setAttribute('href',href);
    };
    setPitch();
    const observer=new ResizeObserver(setPitch);
    observer.observe(frame);
    const stop = observePixelDensity(setPitch);
    return ()=>{observer.disconnect();stop();};
  },[]);
  // The cutout follows the outer edge of the visible suspension. Its cork
  // gasket and the frame fasteners remain behind the front-loaded board.
  const holes=face.drivers.map(([cx,cy,r])=>({cx:cx*W/1000,cy:cy*H/1000,r:r*W/1000*.87}));
  return <svg className="hp-baffle hp-jazz" viewBox="0 0 1600 1328" preserveAspectRatio="none" aria-hidden="true"
    data-fabric="jazz" data-voice={face.voice} data-inches={face.inches}
    style={{'--cone-opacity':face.opacity} as CSSProperties}>
    <defs>
      <clipPath id={id+'sheet'}><rect {...cloth}/></clipPath>
      <clipPath id={id+'holes'}>{holes.map((hole,i)=><circle key={i} {...hole}/>)}</clipPath>
      <pattern id={id+'grain'} width="280" height="280" patternUnits="userSpaceOnUse">
        <image width="280" height="280" href="/factory/hardware/stock/paint.webp" onError={fail}/>
      </pattern>
      <pattern id={id+'brush'} width="640" height="88" patternUnits="userSpaceOnUse">
        <image width="640" height="88" preserveAspectRatio="none" href="/factory/hardware/stock/brush.webp" onError={fail}/>
      </pattern>
      <radialGradient id={id+'well'} cy=".522" r=".511">
        <stop offset=".70" stopOpacity="0"/><stop offset=".94" stopOpacity=".33"/><stop offset="1" stopOpacity=".92"/>
      </radialGradient>
      <linearGradient id={id+'bevel'} x2=".19" y2="1">
        <stop stopColor="#08090a"/><stop offset=".57" stopColor="#19181a"/><stop offset="1" stopColor="#414244"/>
      </linearGradient>
      <linearGradient id={id+'edge'} x2="0" y2="1">
        <stop stopColor="#23242b"/><stop offset=".07" stopColor="#e2e8f4"/>
        <stop offset=".15" stopColor="#f9fafc"/><stop offset=".21" stopColor="#afb5c0"/>
        <stop offset=".3" stopColor="#d7dce5"/><stop offset=".64" stopColor="#f8fbff"/>
        <stop offset=".9" stopColor="#e8ecfa"/><stop offset=".96" stopColor="#ffffff"/><stop offset="1" stopColor="#717785"/>
      </linearGradient>
      <linearGradient id={id+'ends'}>
        <stop stopColor="#060609" stopOpacity=".92"/><stop offset=".006" stopColor="#121217" stopOpacity=".37"/>
        <stop offset=".021" stopColor="#060608" stopOpacity=".035"/><stop offset=".086" stopColor="#101013" stopOpacity="0"/>
        <stop offset=".9" stopColor="#141417" stopOpacity="0"/><stop offset=".977" stopColor="#05050a" stopOpacity=".025"/>
        <stop offset=".993" stopColor="#09090b" stopOpacity=".32"/><stop offset="1" stopColor="#0b0b0e" stopOpacity=".89"/>
      </linearGradient>
      <linearGradient id={id+'fall'} x2="0" y2="1">
        <stop stopOpacity=".68"/><stop offset=".008" stopOpacity=".21"/><stop offset=".034" stopOpacity="0"/>
        <stop offset=".93" stopOpacity=".015"/><stop offset=".99" stopOpacity=".18"/><stop offset="1" stopOpacity=".61"/>
      </linearGradient>
    </defs>
    <FittingLayer data-layer="wheels" y="1174" width="1600" height="154" source="jz-wheels" onError={fail}/>
    <JazzTrim fail={fail} full/>
    <g className="hp-aperture" clipPath={ref('sheet')}>
      <g data-layer="baffle-grain">
        <rect {...cloth} fill="#17181a"/>
        <rect {...cloth} fill={ref('grain')} opacity=".15"/>
        {holes.map((hole,i)=><circle key={i} {...hole} fill="#080809"/>)}
      </g>
      <g clipPath={ref('holes')}>
        <g transform={'scale('+W/1000+' '+H/1000+')'} className="hp-speakers" data-layer="cones">
          {face.drivers.map((speaker,i)=><image key={i} data-cone={i} {...driverRect(face,speaker)}
            preserveAspectRatio="none" href="/factory/hardware/parts/silver12.webp" onError={fail}/>)}
        </g>
        <g data-layer="cones">
          {holes.map(({cx,cy},i)=><image key={i} x={cx-90} y={cy-90} width="180" height="180" href={caps[i]} onError={fail}/>)}
        </g>
        <g data-layer="aperture">
          {holes.map((hole,i)=><g key={i}>
            <circle {...hole} fill={ref('well')}/>
            <circle {...hole} cy={hole.cy+4} fill="none" stroke="#050506" strokeWidth="10"/>
            <circle {...hole} fill="none" stroke={ref('bevel')} strokeWidth="6"/>
          </g>)}
        </g>
      </g>
      <image ref={sheet} className="hp-cover" data-layer="weave" {...cloth} preserveAspectRatio="none" onError={fail}/>
    </g>
    <g data-layer="edge">
      {[242,1106].map(y=><g key={y}>
        <rect x="58" y={y} width="1484" height="22" fill={ref('edge')}/>
        <rect x="58" y={y} width="1484" height="22" fill={ref('brush')} opacity=".084"/>
      </g>)}
    </g>
    <g data-layer="recess">
      <rect {...cloth} fill={ref('fall')}/>
      <rect x="58" y="242" width="1484" height="886" fill={ref('ends')}/>
    </g>
    <Plaque id={id}/>
  </svg>;
});
