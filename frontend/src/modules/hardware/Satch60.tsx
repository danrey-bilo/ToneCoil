import { memo, useId, type CSSProperties } from 'react';
import { driverForeshortening, driverRect, type Baffle } from './baffles';
import { Housing } from './Housing';
import { SurfaceLayer } from './SurfaceLayer';
import './satch-60.css';

// Both 4×12 cabinets share the same speaker order, contact shadow,
// opening diameter and lamp direction. Only the 1960A has a slant,
// a narrow script and the historic two-tone basketweave.
const full={x:0,y:0,width:1000,height:1000,preserveAspectRatio:'none'};
const lens=1000/1254;
const straight=[
  '/factory/hardware/parts/ceramic12.webp','/factory/hardware/parts/ceramic12-se.webp',
  '/factory/hardware/parts/ceramic12-ne.webp','/factory/hardware/parts/ceramic12-sw.webp'
];
const green=[
  '/factory/hardware/parts/green12-nw.webp','/factory/hardware/parts/green12-se.webp',
  '/factory/hardware/parts/green12-ne.webp','/factory/hardware/parts/green12-sw.webp'
];
const frame=(x:number,y:number,width:number,height:number)=>({
  x:x*lens,y:y*lens,width:width*lens,height:height*lens,preserveAspectRatio:'none'
});
const inset='M114 100H1139 Q1149 100 1149.2 112 L1158.6 612 L1154.7 1133 '+
  'Q1154 1144 1143 1144H106 Q96 1144 97 1133 L93.5 612 L103.6 112 Q104 100 114 100Z';
const plate=frame(113.8,1066.9,136,47.41);
export const SatchCabinet=memo(function SatchCabinet({face,fail}:{face:Baffle;fail():void}){
  const angled=face.slug==='satch-green';
  const opening=angled?frame(91,97,1070,1050):frame(111,114,1032,1003);
  const mark=angled?frame(489.5,541.4,272.6,92.9):frame(388,531,478,167);
  const stock=angled?green:straight;
  const prefix=(angled?'sg-':'s60-')+useId().replace(/[^a-zA-Z0-9]/g,'');
  const paint=(name:string)=>'url(#'+prefix+name+')';
  const holes=face.drivers.map(([cx,cy,r],i)=>({
    cx,cy,rx:r*283/309,ry:r*283/309*face.ratio*driverForeshortening(face,i)
  }));
  return <svg className={angled?"hp-baffle hp-sg":"hp-baffle hp-s60"} viewBox="0 0 1000 1000" preserveAspectRatio="none"
    data-fabric={angled?'basketweave':'onyx'} data-voice={face.voice} data-inches={face.inches} aria-hidden="true"
    style={{'--cone-opacity':face.opacity} as CSSProperties}>
    <defs>
      <clipPath id={prefix+'sheet'}>{angled
        ?<path d={inset} transform={'scale('+lens+')'}/>:<rect {...opening}/>}
      </clipPath>
      <clipPath id={prefix+'cuts'}>
        {holes.map((hole,i)=><ellipse {...hole} key={i}/>)}
      </clipPath>
      {/* The front opening and its rear lip are separate planes. Clip
          before the edge pass so a resampled cork gasket cannot bleed
          into the dark bevel, including with a fractional scale factor. */}
      {angled&&<clipPath id={prefix+'lip'}>
        {holes.map(({cx,cy,rx,ry},i)=><ellipse key={i} cx={cx}
          cy={cy+(i%2===0?5.4:0)} rx={rx-7.3} ry={ry-7.3}/>)}
      </clipPath>}
      <pattern id={prefix+'grain'} patternUnits="userSpaceOnUse" width="1000" height="1000" viewBox="0 0 1000 1000">
        <SurfaceLayer fitViewport href={angled?'/factory/hardware/stock/sg-board.webp':'/factory/hardware/stock/s60-board.webp'} width="1000" height="1000" onError={fail}/>
      </pattern>
      {/* Soft aerial shadow where the opening stops reflecting into the fabric. */}
      {angled&&<radialGradient id={prefix+'backing'}>
        <stop stopColor="#1c1712" stopOpacity=".148"/>
        <stop offset=".211" stopColor="#1c1712" stopOpacity=".108"/>
        <stop offset=".446" stopColor="#211b16" stopOpacity=".077"/>
        <stop offset=".753" stopColor="#1a1714" stopOpacity=".102"/>
        <stop offset=".854" stopColor="#191616" stopOpacity=".142"/>
        <stop offset=".892" stopColor="#191616" stopOpacity=".111"/>
        <stop offset=".941" stopColor="#171311" stopOpacity=".043"/>
        <stop offset="1" stopColor="#171311" stopOpacity="0"/>
      </radialGradient>}
      <radialGradient id={prefix+'depth'} cx=".5" cy=".514" r=".515">
        <stop offset=".797" stopColor="#0a0909" stopOpacity="0"/>
        <stop offset=".943" stopColor="#080606" stopOpacity=".17"/>
        <stop offset=".983" stopColor="#050404" stopOpacity=".64"/>
        <stop offset="1" stopColor="#020202" stopOpacity=".93"/>
      </radialGradient>
      <linearGradient id={prefix+'slope'} x1=".18" x2=".92" y1="0" y2=".97">
        <stop stopColor="#0a0909"/><stop offset=".43" stopColor="#100f0e"/>
        <stop offset=".72" stopColor="#343230"/><stop offset="1" stopColor="#1f1f1f"/>
      </linearGradient>
      <linearGradient id={prefix+'top'} x1="0" y1="0" x2="0" y2="1">
        <stop stopColor="#030203" stopOpacity=".91"/>
        <stop offset=".013" stopColor="#040303" stopOpacity=".75"/>
        <stop offset=".04" stopColor="#050404" stopOpacity=".52"/>
        <stop offset=".094" stopColor="#080807" stopOpacity=".123"/>
        <stop offset=".264" stopColor="#090907" stopOpacity="0"/>
        <stop offset=".84" stopColor="#060606" stopOpacity=".035"/>
        <stop offset=".986" stopColor="#080707" stopOpacity=".132"/>
        <stop offset="1" stopColor="#020202" stopOpacity=".63"/>
      </linearGradient>
      <linearGradient id={prefix+'sides'}>
        <stop stopColor="#070707" stopOpacity=".82"/>
        <stop offset=".009" stopColor="#060606" stopOpacity=".22"/>
        <stop offset=".071" stopColor="#060606" stopOpacity="0"/>
        <stop offset=".901" stopColor="#070605" stopOpacity="0"/>
        <stop offset=".986" stopColor="#060606" stopOpacity=".119"/>
        <stop offset="1" stopColor="#040403" stopOpacity=".67"/>
      </linearGradient>
    </defs>
    <g className="hp-aperture" clipPath={paint('sheet')}>
      <g data-layer="baffle-grain">
        <rect {...opening} fill="#191819"/>
        <rect {...opening} fill={paint('grain')}/>
        {holes.map((hole,i)=><ellipse key={i} {...hole} fill="#080808" stroke="#131212" strokeWidth="2"/>)}
      </g>
      <g clipPath={paint('cuts')}>
        <g className="hp-speakers" data-layer="cones" clipPath={angled?paint('lip'):undefined}>
          {face.drivers.map((speaker,i)=><SurfaceLayer key={i} data-cone={i} {...driverRect(face,speaker)}
            preserveAspectRatio="none" href={stock[i]} onError={fail}/>)}
        </g>
        <g data-layer="aperture">
          {holes.map((hole,i)=><g key={i}>
            <ellipse {...hole} fill={paint('depth')}/>
            <ellipse {...hole} cy={hole.cy+(angled&&i%2===0?4:3.1)} strokeWidth={angled&&i%2===0?13:9} stroke="#080707" fill="none"/>
            <ellipse {...hole} strokeWidth="4.3" stroke={paint('slope')} fill="none"/>
            <ellipse {...hole} strokeWidth="4.2" stroke={paint('grain')} opacity=".29" fill="none"/>
          </g>)}
        </g>
      </g>
      <SurfaceLayer {...opening} href={angled?'/factory/hardware/stock/sg-cloth.webp':'/factory/hardware/stock/s60-cloth.webp'} onError={fail}
        data-layer="weave" className="hp-cover"/>
      {angled&&<g data-layer="cloth-shadow">
        {holes.map((hole,i)=><ellipse {...hole} key={i} rx={hole.rx*1.12} ry={hole.ry*1.12} fill={paint('backing')}/>)}
      </g>}
      {angled?<image {...opening} data-layer="recess" href="/factory/hardware/stock/sg-recess.webp" onError={fail}/>
        :<g data-layer="recess">
        <rect {...opening} fill={paint('top')}/><rect {...opening} fill={paint('sides')}/>
      </g>}
    </g>
    {!angled&&<image {...frame(0,33,1254,16)} data-layer="caster-cups" href="/factory/hardware/stock/s60-cups.webp" onError={fail}/>}
    <g data-layer="enclosure">
      <Housing id={prefix+'areas'} cabinet slug={face.slug} crop={[0,0,1000,1000]}>
        <image {...full} href={angled?'/factory/hardware/stock/sg-shell.webp':'/factory/hardware/stock/s60-shell.webp'} onError={fail}/>
      </Housing>
    </g>
    {angled&&<image {...full} data-layer="piping" href="/factory/hardware/stock/sg-piping.webp" onError={fail}/>}
    <g className={angled?'hp-satch-signs hp-sg-signs':'hp-satch-signs hp-s60-signs'}>
      <image {...mark} data-layer="script-shadow"
        href={angled?'/factory/hardware/stock/sg-script-shadow.webp':'/factory/hardware/stock/s60-script-shadow.webp'} onError={fail}/>
      <image {...mark} data-layer="script"
        href={angled?'/factory/hardware/stock/sg-script.webp':'/factory/hardware/stock/s60-script.webp'} onError={fail}/>
      {!angled&&<><image {...frame(107.8,1062.9,148,61)} data-layer="badge-shadow"
        href="/factory/hardware/stock/s60-shade.webp" onError={fail}/>
      <image {...plate} data-layer="badge" href="/factory/hardware/stock/s60-plate.webp" onError={fail}/>
      <image {...plate} data-layer="badge-ink" href="/factory/hardware/stock/s60-print.webp" onError={fail}/></>}
    </g>
  </svg>;
});
