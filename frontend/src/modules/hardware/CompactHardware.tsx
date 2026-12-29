import { Fragment, useId, type ReactNode } from 'react';
import type { Page } from './design';
import { SurfaceLayer } from './SurfaceLayer';
import { HMSeat, HeavyMetalName } from './HeavyMetalCase';
import './compact.css';

const chassis = {
  'boss-hm2': HeavyMetalName,
  'ds-1': DistortionName,
  'od-1': OverdriveName,
  'metal-zone': MetalZoneName
};
type CompactSlug = keyof typeof chassis;
type Props = { page: Page; slug: CompactSlug; fail(): void };

export function hasCompactCasting(slug: string): slug is CompactSlug {
  return Object.prototype.hasOwnProperty.call(chassis,slug);
}

function casting(name: string) {
  return '/factory/hardware/stock/'+name+'.webp';
}

// The screw, washer and socket need their own contact shadows. Each
// side keeps its original lighting regardless of the tread's angle.
export function CompactCasting({ page, slug, fail }: Props) {
  const mt=slug==='metal-zone';
  return <>
    {['left','right'].map((side,i)=>
      <image key={side} data-layer="sockets" href={casting(slug+'-'+side)}
        x={i?940:0} y={600} width={140} height={270} onError={fail}/>)}
    <SurfaceLayer data-layer="case" href={casting(slug+'-base')} width={936} height={1764} x={72} y={12} onError={fail}/>
    {slug==='boss-hm2' && <HMSeat fail={fail}/>}
    {mt && <image data-layer="metal" href={casting('metal-zone-board')} x={115} y={40} width={850} height={536} onError={fail}/>}
    {mt && page.controls.filter(c=>c.type==='dial' && c.concentric!=='center').map((c,i)=>{
      // The retaining nuts on the EQ concentric pots are recessed.
      // Only their corners catch the light beyond the lower skirt.
      const diameter=(c.concentric==='rim'?1.176:1.209)*c.w;
      return <image key={c.key} data-layer="ferrule" href={casting('metal-zone-nut-'+i)}
        x={c.x-diameter*.5} y={c.y+c.w*(c.concentric==='rim'?.149:.163)-diameter*.5} width={diameter} height={diameter} onError={fail}/>;
    })}
    {['left','right'].map((side,i)=>
      <Fragment key={side}>
        <image data-layer="hinge" href={casting(slug+'-'+side+'-axis')}
          x={i?940:0} y={600} width={140} height={270} onError={fail}/>
        <image data-layer="joint-contact" href={casting(slug+'-'+side+'-joint')}
          x={i?995:43} y={625} width={42} height={225} onError={fail}/>
      </Fragment>)}
  </>;
}

// Open-ended D, rounded lower-case lettering, and the lighter second line
// of the orange DS-1 plate. Keep the two lines independently editable.
function DistortionName() {
  return <>
    <g data-layer="script" transform="translate(178 897) scale(2)" fill="none" stroke="currentColor"
      strokeWidth="7.1" strokeLinejoin="round">
      <path d="M3.55 43V14Q3.55 4 14 4H28A17.8 17.8 0 0 1 28 39.6H10"/>
      <path d="M58 12V43M104 15H76.2a6.1 6.1 0 0 0 0 12.2H96a6.1 6.1 0 0 1 0 12.2H67"/>
      <circle cx="58" cy="3" r="4.3" stroke="none" fill="currentColor"/>
      <path d="M117 0V28Q117 39.4 129 39.4H143M107 15H141"/>
      <rect x="149" y="15" width="36" height="24.4" rx="12.2"/>
      <path d="M195 43V28Q195 15 209 15H222M235 0V28Q235 39.4 247 39.4H259M225 15H259M268 12V43"/>
      <circle cx="268" cy="3" r="4.3" stroke="none" fill="currentColor"/>
      <rect x="280.5" y="15" width="36" height="24.4" rx="12.2"/>
      <path d="M328 43V29Q328 15 342 15H347Q362 15 362 29V43"/>
    </g>
    <g data-layer="model" transform="translate(724 996) scale(2)" fill="none" stroke="currentColor"
      strokeWidth="4.3" strokeLinejoin="round">
      <path d="M2.2 29V10Q2.2 4 9 4H17A11.5 11.5 0 0 1 17 27H6M62 4H43A5.75 5.75 0 0 0 43 15.5H55.4A5.75 5.75 0 0 1 55.4 27H34M65 15H77M81 8L90 3V29"/>
    </g>
  </>;
}

// Early OD-1 two-line lettering. The small gap at the base of each
// capital D and the long dash are part of the transfer.
function OverdriveName(){
  const ink='pad'+useId().replace(/[^a-zA-Z0-9]/g,'');
  const transfer='url(#'+ink+')';
  return <>
    <defs>
      <pattern id={ink} width="272" height="272" patternUnits="userSpaceOnUse">
        <rect width="272" height="272" fill="currentColor"/>
        <image href={casting('paint')} width="272" height="272" opacity=".27"/>
      </pattern>
    </defs>
    <g data-layer="script" transform="translate(178 897) scale(1.532 1.536)"
      fill="none" stroke={transfer} strokeLinejoin="round" strokeWidth="7.9">
      <path d="M25.8 4H39.5C68.9 4 68.9 49.5 39.5 49.5H25.8C-3.1 49.5-3.1 4 25.8 4Z"/>
      <path d="M71 17L92.6 49.6 114.2 17M158.5 42.6Q154.1 49.7 145.4 49.7H134.8A15.7 15.7 0 0 1 134.8 18.3H146.2A15.7 15.7 0 0 1 161.9 34H127.8M173.5 53V34Q173.5 18.3 190 18.3H214"/>
      <path d="M243 53.1V17.2Q243 4 257 4H274A22.75 22.75 0 0 1 274 49.5H254M312 53V34Q312 18.3 329 18.3H353M365.3 18V53"/>
      <ellipse cx="365.3" cy="5.9" rx="4.3" ry="4.1" fill={transfer} stroke="none"/>
      <path d="M377 17L398.6 49.6 420.2 17M465 42.6Q460.6 49.7 451.9 49.7H441.3A15.7 15.7 0 0 1 441.3 18.3H452.7A15.7 15.7 0 0 1 468.4 34H434.3"/>
    </g>
    <g data-layer="model" transform="translate(650 1001) scale(1.55)"
      fill="none" stroke={transfer} strokeWidth="5.75" strokeLinejoin="round">
      <path d="M16.8 3H25C44.1 3 44.1 32.5 25 32.5H16.8C-1.6 32.5-1.6 3 16.8 3ZM52 35V12Q52 3 61 3H73A14.75 14.75 0 0 1 73 32.5H59M101 17H134M144 10Q152 10 156 3H159V35"/>
    </g>
  </>;
}

// The stencil on the graphite compact. The open tail on the 'a', square
// ended 'Z', and low rounded 'M' repeat on the smaller model line.
function MetalZoneName(){
  const ink='pad'+useId().replace(/[^a-zA-Z0-9]/g,'');
  const transfer='url(#'+ink+')';
  return <>
    <defs>
      <pattern id={ink} width="272" height="272" patternUnits="userSpaceOnUse">
        <rect width="272" height="272" fill="currentColor"/>
        <image href={casting('paint')} width="272" height="272" opacity=".39"/>
      </pattern>
    </defs>
    <g data-layer="script" transform="translate(174 893) scale(1.71)" fill="none"
       stroke={transfer} strokeWidth="9" strokeLinejoin="round">
      <path d="M4.6 48V17.1a12.45 12.45 0 0 1 24.9 0V48M29.5 17.1a12.45 12.45 0 0 1 24.9 0V48"/>
      <path d="M99.4 37.5Q96 44 87.6 44H79A12.6 12.6 0 1 1 79 18.8H88A12.5 12.5 0 0 1 100.5 31.3H68"/>
      <path d="M118 0V32Q118 43.8 130 43.8H143M107 18H143M178 44H164A12.8 12.8 0 1 1 164 18.4H185V48M201 0V48"/>
      <path d="M239 5H281L244 43.6H284"/>
      <rect x="292.5" y="18.5" width="38.4" height="25.2" rx="12.6"/>
      <path d="M342.7 48V32Q342.7 18.6 357 18.6H365Q379.5 18.6 379.5 32V48"/>
      <path d="M423.3 37.5Q419.8 44 411.5 44H403A12.6 12.6 0 1 1 403 18.8H412A12.5 12.5 0 0 1 424.5 31.3H392"/>
    </g>
    <g data-layer="model" transform="translate(672 1003) scale(1.698)" fill="none"
       stroke={transfer} strokeWidth="7.4" strokeLinejoin="round">
      <path d="M3.9 35V13a9 9 0 0 1 18 0V35M21.9 13a9 9 0 0 1 18 0V35"/>
      <path d="M47 4H82M64 4V35M87.4 17.6H103.5M114.5 14Q114.5 4 124 4C132 4 137 11.5 130 19L116 31.5H136"/>
    </g>
  </>;
}

function ThumbShadow() {
  const id=useId();
  return <g data-layer="cap-cast">
    <defs>
      <radialGradient id={id}>
        <stop stopColor="#100906" stopOpacity=".53"/>
        <stop offset=".58" stopColor="#100906" stopOpacity=".35"/>
        <stop offset=".82" stopColor="#100906" stopOpacity=".13"/>
        <stop offset="1" stopColor="#100906" stopOpacity="0"/>
      </radialGradient>
    </defs>
    <ellipse cx="545" cy="1814" rx="101" ry="37" fill={'url(#'+id+')'}/>
  </g>;
}

export function CompactTread({ page, slug, children, fail }: Props & {children: ReactNode}) {
  const ModelName=chassis[slug];
  const plane={viewBox:'40 552 1000 1230',preserveAspectRatio:'none',color:page.ink,className:'hp-face'};
  const separate=slug==='boss-hm2';
  // The moving lower edge is behind the textured pad. An independent SVG
  // lets the compositor keep the face rasterized throughout the first press.
  const underside=<>
    <SurfaceLayer data-layer="seat" href={casting(slug+'-seat')} width={1000} height={1200} x={40} y={560} onError={fail}/>
    <image data-layer="apron" href={casting(slug+'-apron')} x={60} y={1660} width={960} height={110} onError={fail}/>
    <image data-layer="bushing" href={casting(slug+'-bush')} x={442} y={slug==='od-1'?1702:1700} width={196} height={150} onError={fail}/>
  </>;
  return <div className="hp-projection" data-hinged="true" aria-hidden="true">
    <div className="hp-leaf" data-layer="pedal">
      {separate&&<svg {...plane}>{underside}</svg>}
      <svg {...plane} data-drawing={slug}>
        {!separate&&underside}
        <SurfaceLayer data-layer="finish" href={casting(slug+'-leaf')} width={960} height={1162} x={60} y={574} onError={fail}/>
        {children}
        <ModelName/>
        <SurfaceLayer data-layer="rubber" href={casting(slug==='boss-hm2'?'boss-hm2-rubber':'compact-rubber')} width={896} height={602} x={96} y={1076} onError={fail}/>
        <image data-layer="emboss" href={casting(slug==='boss-hm2'?'boss-hm2-badge':'compact-badge')} width={704} height={178} x={196} y={1156} onError={fail}/>
        <SurfaceLayer data-layer="raking" href={casting(slug+'-glint')} x={60} y={574} width={960} height={1162} onError={fail}/>
      </svg>
    </div>
    <svg viewBox="405 1694 270 158" preserveAspectRatio="none" className="hp-face hp-keeper">
      {slug==='ds-1' && <ThumbShadow/>}
      <image data-layer="screw-shadow" href={casting(slug+'-shade')} x={405} y={1694} width={270} height={78} onError={fail}/>
      <image data-layer="thumbscrew" href={casting(slug+'-thumb')} x={442} y={1702} width={196} height={150} onError={fail}/>
    </svg>
  </div>;
}
