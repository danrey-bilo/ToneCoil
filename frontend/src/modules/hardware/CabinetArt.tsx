import { isCabinetStudy } from './cabinetStudies';
import { CabinetSurface } from './CabinetSurface';
import { memo, useId, useLayoutEffect, type CSSProperties } from 'react';
import type { EquipmentRect } from '../../api';
import { SonicGrille } from './SonicGrille';
import { JazzGrille } from './JazzGrille';
import { MarkIIIGrille } from './MarkIIIGrille';
import { Rectifier } from './Rectifier';
import { SE4123 } from './SE4123';
import { SatchCabinet } from './Satch60';
import { Carvin212 } from './Carvin212';
import { Housing } from './Housing';
import { grilles } from './grilles';
import { driverRect, type Baffle } from './baffles';
import { loadHardwareFonts } from './fonts';
import './microphones.css';

function box([x,y,w,h]:EquipmentRect){
  return 'M'+x+' '+y+'h'+w+'v'+h+'h-'+w+'Z';
}

export const CabinetArt = memo(function CabinetArt({ face, art, fail }: {
  face:Baffle; art:string; fail():void;
}) {
  useLayoutEffect(loadHardwareFonts,[]);
  const id='cab-'+useId().replace(/[^a-zA-Z0-9]/g,'');
  if(isCabinetStudy(face.slug))return <CabinetSurface face={face} fail={fail}/>;
  if(face.slug==='super-sonic')return <SonicGrille face={face} art={art} fail={fail}/>;
  if(face.slug==='jazz-combo')return <JazzGrille face={face} fail={fail}/>;
  if(face.slug==='mark-iii')return <MarkIIIGrille face={face} art={art} fail={fail}/>;
  if(face.slug==='satch-60'||face.slug==='satch-green')return <SatchCabinet face={face} fail={fail}/>;
  if(face.slug==='mesa-cab')return <Rectifier face={face} fail={fail}/>;
  if(face.slug==='hiwatt-cab')return <SE4123 face={face} fail={fail}/>;
  if(face.slug==='v3m-212')return <Carvin212 face={face} fail={fail}/>;
  const link=(name:string)=>'url(#'+id+name+')';
  const [x,y,w,h]=face.cloth;
  const fabric=grilles[face.slug];
  const pitch=fabric?.pitch ?? 286;
  const fold=fabric?.fold;
  const driver=face.voice==='speaker'?'/factory/tweed-custom/hardware/speaker.webp':'/factory/hardware/parts/'+face.voice+'.webp';
  const original=<image href={face.photo??art} width={1000} height={1000} preserveAspectRatio="none" onError={fail}/>;
  const stencil=fabric?.nameplate;
  const lettering = stencil==='script';

  return <svg className="hp-baffle" data-fabric={fabric?.weave} data-voice={face.voice} data-inches={face.inches} viewBox="0 0 1000 1000" preserveAspectRatio="none" aria-hidden="true"
    style={{'--cone-opacity':face.opacity} as CSSProperties}>
    <defs>
      <clipPath id={id+'case'}><path clipRule="evenodd" d={'M0 0H1000V1000H0Z'+box(face.cloth)}/></clipPath>
      <clipPath id={id+'cloth'}><rect x={x-.4} y={y-.4} width={w+.8} height={h+.8}/></clipPath>
      {face.badges.map(([l,t,a,b],i)=><clipPath id={id+'sign'+i} key={i}>
        <rect x={l} y={t} width={a} height={b} rx={3}/>
      </clipPath>)}
      <filter id={id+'white'} colorInterpolationFilters="sRGB" x="0%" y="0%" width="100%" height="100%">
        <feColorMatrix type="matrix" values={lettering
          ? '0 0 0 0 .99 0 0 0 0 .96 0 0 0 0 .89 1.1 2.72 1.47 0 -3.64'
          : '1 0 0 0 .04 0 1 0 0 .035 0 0 1 0 .03 .62 1.4 .19 0 -.97'}/>
      </filter>
      <filter id={id+'chrome'} colorInterpolationFilters="sRGB">
        <feColorMatrix type="matrix" values="0 0 0 0 .85 0 0 0 0 .83 0 0 0 0 .77 0 0 0 1 0"/>
      </filter>
      <clipPath id={id+'caps'}>{face.drivers.map(([cx,cy,r],i)=>
        <ellipse key={i} cx={cx} cy={cy} rx={r*.268} ry={r*.268*face.ratio}/>)}</clipPath>
      {fold && <linearGradient id={id+'fold'} x1="0" x2="0" y1="0" y2="1">
        <stop stopColor="#fff4dd" stopOpacity=".057"/>
        <stop offset={fold-.044} stopColor="#fff4dd" stopOpacity=".03"/>
        <stop offset={fold-.008} stopColor="#fff4dd" stopOpacity=".107"/>
        <stop offset={fold+.008} stopColor="#110c04" stopOpacity=".21"/>
        <stop offset={fold+.085} stopColor="#110c04" stopOpacity=".023"/>
        <stop offset="1" stopColor="#110c04" stopOpacity=".08"/>
      </linearGradient>}
      <clipPath id={id+'base'}><path clipRule="evenodd"
        d={'M0 0H1000V1000H0Z'+face.badges.map(([l,t,w,h])=>box([l+.8,t+.8,w-1.6,h-1.6])).join('')}/></clipPath>
      <pattern id={id+'threads'} patternUnits="userSpaceOnUse" width={pitch} height={pitch*face.ratio}
        viewBox="0 0 512 512" preserveAspectRatio="none">
        <image href={'/factory/hardware/stock/'+(fabric?'fabric-'+fabric.weave:'weave')+'.webp'}
          width="512" height="512" onError={fail}/>
      </pattern>
      <radialGradient id={id+'recess'} cx=".48" cy=".5" r=".69">
        <stop stopColor="#ffcfa4" stopOpacity=".028"/>
        <stop offset=".58" stopColor="#1c1715" stopOpacity=".03"/>
        <stop offset=".91" stopColor="#100a05" stopOpacity=".24"/>
        <stop offset="1" stopColor="#100a05" stopOpacity=".48"/>
      </radialGradient>
      <linearGradient id={id+'shade'} x1="0" x2="0" y1="0" y2="1">
        <stop stopColor="#060404" stopOpacity=".62"/><stop offset=".037" stopColor="#060404" stopOpacity=".2"/>
        <stop offset=".1" stopColor="#000" stopOpacity="0"/><stop offset=".97" stopColor="#000" stopOpacity="0"/>
        <stop offset="1" stopColor="#000" stopOpacity=".25"/>
      </linearGradient>
    </defs>
    <g clipPath={fabric?undefined:link('base')}>
      <g data-layer="enclosure" clipPath={link('case')}>
        <Housing id={id+'areas'} slug={face.slug} crop={[0,0,1000,1000]} cabinet>{original}</Housing>
      </g>
      <g data-layer="grille" clipPath={link('cloth')}>
        {fabric?<rect width="1000" height="1000" fill={fabric.back}/>:original}
      </g>
    </g>
    <g className="hp-aperture" clipPath={link('cloth')}>
      <rect className="hp-base" display="none" x={x} y={y} width={w} height={h} fill={fabric?.back??'#12100e'}/>
      <g data-layer="cones" className="hp-speakers">
        {face.drivers.map((r,i)=><image {...driverRect(face,r)} key={i} data-cone={i}
          preserveAspectRatio="none" href={driver} onError={fail}/>)}
      </g>
      {face.voice==='silver12' && <g data-layer="cones" clipPath={link('caps')} opacity=".79">
        {face.drivers.map((r,i)=><image {...driverRect(face,r)} key={i} preserveAspectRatio="none" href={driver}/>)}
      </g>}
      <rect className="hp-cover" data-layer="weave" x={x-.4} y={y-.4} width={w+.8} height={h+.8}
        fill={link('threads')} opacity={fabric?.cover??.137}/>
      {fold && <rect data-layer="fold" x={x} y={y} width={w} height={h} fill={link('fold')}/>}
      <g data-layer="recess">
        <rect x={x} y={y} width={w} height={h} fill={link('recess')}/>
        <rect x={x} y={y} width={w} height={h} fill={link('shade')}/>
      </g>
    </g>
    <g data-layer="badge">
      {face.badges.map(([l,t,a,b],i)=>{
        if (stencil==='chrome') {
          return <g key={i} className="hp-emblem">
            <image x={l} y={t+3} width={a} height={b} href="/factory/tweed-custom/fender-script.svg"/>
            <image x={l} y={t} width={a} height={b} href="/factory/tweed-custom/fender-script.svg"
              filter={link('chrome')}/>
          </g>;
        }
        // Keep the filter bounded by the individual badge, not the whole case.
        return <g key={i} className={fabric?'hp-emblem':undefined}>
          <g clipPath={link('sign'+i)}>
            {i===0 && stencil?<svg x={l} y={t} width={a} height={b} viewBox={[l,t,a,b].join(' ')}
              overflow="hidden" style={{filter:link('white')}}>{original}</svg>:original}
          </g>
        </g>;
      })}
    </g>
  </svg>;
});
