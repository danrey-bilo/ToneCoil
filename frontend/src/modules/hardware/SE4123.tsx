import { observePixelDensity } from './pixelDensity';
import { SurfaceLayer } from './SurfaceLayer';
import { memo, useId, useLayoutEffect, useRef, type CSSProperties } from 'react';
import { driverRect, type Baffle } from './baffles';
import { HiBadge } from './HiHead';
import { Housing } from './Housing';
import './satch-60.css';

// A straight, rear-loaded enclosure. Keep the order of the two recordings
// before the unrecorded upper right and lower left speakers.
const drivers=[
  '/factory/hardware/parts/fane12-nw.webp','/factory/hardware/parts/fane12-se.webp',
  '/factory/hardware/parts/fane12-ne.webp','/factory/hardware/parts/fane12-sw.webp'
];
const faceArea={x:62,y:80,width:876,height:868,preserveAspectRatio:'none'};
const physical={width:1000,height:1000,preserveAspectRatio:'none'};
const swatches=['/factory/hardware/stock/se-weave-mini.webp',
  '/factory/hardware/stock/se-weave-small.webp','/factory/hardware/stock/se-weave-mid.webp',
  '/factory/hardware/stock/se-weave.webp'];

export const SE4123=memo(function SE4123({face,fail}:{face:Baffle;fail():void}){
  const prefix='se'+useId().replace(/[^a-zA-Z0-9]/g,'')+'-';
  const ref=(key:string)=>'url(#'+prefix+key+')';
  const surface=useRef<SVGImageElement>(null);
  useLayoutEffect(()=>{
    const fabric=surface.current;
    const panel=fabric?.ownerSVGElement;
    if(!fabric||!panel)return;
    const setPitch=()=>{
      const width=panel.getBoundingClientRect().width*devicePixelRatio*.876;
      const href=swatches[width<453?0:width<781?1:width<1400?2:3];
      if(fabric.getAttribute('href')!==href)fabric.setAttribute('href',href);
    };
    setPitch();
    const observer=new ResizeObserver(setPitch);
    observer.observe(panel);
    const stop = observePixelDensity(setPitch);
    return ()=>{observer.disconnect();stop();};
  },[]);
  const holes=face.drivers.map(([cx,cy,r])=>({cx,cy,rx:r*283/309,ry:r*283/309}));
  return <svg className="hp-baffle hp-se4123" data-fabric="salt-pepper" data-voice={face.voice}
    data-inches={face.inches} viewBox="0 0 1000 1000" preserveAspectRatio="none" aria-hidden="true"
    style={{'--cone-opacity':face.opacity} as CSSProperties}>
    <defs>
      <clipPath id={prefix+'sheet'}><rect x="64" y="82" width="872" height="864" rx="8"/></clipPath>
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
        <stop stopColor="#241f19" stopOpacity=".232"/>
        <stop offset=".24" stopColor="#241f19" stopOpacity=".176"/>
        <stop offset=".68" stopColor="#211c17" stopOpacity=".15"/>
        <stop offset=".845" stopColor="#1f1b18" stopOpacity=".203"/>
        <stop offset=".91" stopColor="#211c19" stopOpacity=".11"/>
        <stop offset="1" stopColor="#211c19" stopOpacity="0"/>
      </radialGradient>
    </defs>
    <g className="hp-aperture" clipPath={ref('sheet')}>
      <g data-layer="baffle-grain">
        <SurfaceLayer {...faceArea} href="/factory/hardware/stock/se-board.webp" onError={fail}/>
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
            <ellipse {...hole} cy={hole.cy+3.1} fill="none" stroke="#080709" strokeWidth="8.6"/>
            <ellipse {...hole} fill="none" stroke={ref('edge')} strokeWidth="4.3"/>
          </g>)}
        </g>
      </g>
      <image ref={surface} {...faceArea} data-layer="weave" className="hp-cover" onError={fail}/>
      <g data-layer="cloth-shadow">
        {holes.map(({cx,cy,rx},i)=><circle cx={cx} cy={cy} r={rx*1.126} key={i} fill={ref('transmission')}/>)}
      </g>
    </g>
    <g data-layer="enclosure">
      <Housing id={prefix+'zones'} cabinet slug={face.slug} crop={[0,0,1000,1000]}>
        <SurfaceLayer {...physical} href="/factory/hardware/stock/se-shell.webp" onError={fail}/>
      </Housing>
    </g>
    <SurfaceLayer {...physical} data-layer="recess" href="/factory/hardware/stock/se-shade.webp" onError={fail}/>
    <SurfaceLayer {...physical} data-layer="piping" href="/factory/hardware/stock/se-cord.webp" onError={fail}/>
    <g className="hp-se-signs" transform="translate(500 514) scale(.447) translate(-800 -217.5)">
      <HiBadge prefix={prefix} teeGap={4}/>
    </g>
  </svg>;
});
