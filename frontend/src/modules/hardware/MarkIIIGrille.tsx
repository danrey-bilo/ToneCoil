import { memo, useId, type CSSProperties } from 'react';
import { Housing } from './Housing';
import { driverRect, type Baffle } from './baffles';
import './mark-iii.css';

// Individual hardware of the black Simul-Class short chassis. The stock
// cabinet photograph is the unsplit lower fragment from the 0.9.4 package.
const W=1448,H=1008;
const physical='scale('+1000/W+' '+1000/H+')';
const opening='M122 -1H1319V834Q1319 850 1301 850H140Q122 850 122 833Z';
function Ferrule({id,x,y}:{id:string;x:number;y:number}){
  return <g transform={'translate('+x+' '+y+')'}>
    <ellipse cx="1" cy="3" rx="21.4" ry="21" fill={'url(#'+id+'shade)'}/>
    <circle r="16.5" fill="#171410" stroke="#1b1916" strokeWidth="1.75"/>
    <circle r="15.4" fill={'url(#'+id+'nickel)'}/>
    <circle r="12.6" fill={'url(#'+id+'seat)'} stroke="#49423b" strokeWidth=".8"/>
    <circle r="9.7" fill="#0c0b09"/>
    <svg x="-14" y="-14" width="28" height="28" opacity=".54"
      viewBox={(x>700?'1 ':'0 ')+(y>500?'1':'0')+' 1 1'} overflow="hidden">
      <image href="/factory/hardware/parts/phillips.webp" width="2" height="2"/>
    </svg>
    <path d="M-14 3A14 14 0 0 1 4-13" stroke="#fff9ef" fill="none" strokeWidth="1.25" opacity=".86"/>
    <path d="M-11 11A15.5 15.5 0 0 0 13 8" stroke="#eee9e298" fill="none"/>
  </g>;
}

// Individual type, plaque and screws can be edited without touching the
// fabric. Each span uses a fixed advance so fallback fonts cannot reflow it.
function Shield({id}:{id:string}){
  return <g data-layer="badge" transform="translate(185 22)">
    <rect x="3" y="6" width="526" height="103" rx="6" fill="#050401" opacity=".8" filter={'url(#'+id+'soft)'}/>
    <rect x="-.5" y=".7" width="527" height="103" rx="3.1" fill="#0b0a09" stroke="#040302" strokeWidth="1.8"/>
    <rect x=".5" y=".5" width="524" height="99" rx="3" fill={'url(#'+id+'shield)'} stroke="#736e61" strokeWidth="1.5"/>
    <rect x="2" y="2" width="521" height="96" fill={'url(#'+id+'grain)'} opacity=".165"/>
    <g fontFamily="'Times New Roman',serif" fontStyle="italic" fontWeight="bold" textAnchor="start"
      fill={'url(#'+id+'cream)'}>
      <text x="20" y="84" fontSize="100" textLength="85" lengthAdjust="spacingAndGlyphs">M</text>
      <text x="110" y="74" fontSize="67" textLength="104" lengthAdjust="spacingAndGlyphs">ESA</text>
      <text x="220" y="73" fontSize="65" textLength="25" lengthAdjust="spacingAndGlyphs">/</text>
      <text x="243" y="85" fontSize="104" textLength="67" lengthAdjust="spacingAndGlyphs">B</text>
      <text x="314" y="74" fontSize="68" textLength="182" lengthAdjust="spacingAndGlyphs">OOGIE</text>
      <path d="M86 80H222L219 85H83ZM304 80H495L491 85H301Z"/>
      <circle cx="501" cy="82" r="3.5" stroke="#d3c7ac" strokeWidth="1" fill="none"/>
    </g>
    {[14,510].map(x=><svg key={x} x={x-13} y="35" width="27" height="27" viewBox={(x<50?'0 0':'1 1')+' 1 1'} overflow="hidden">
      <image href="/factory/hardware/parts/phillips.webp" width="2" height="2"/>
    </svg>)}
  </g>;
}

// The audio model addresses the nominal 12-inch diaphragm. The casting
// dimensions and holes come from the EVM12L installation drawing in mm.
// Slot orientations change independently, leaving the room lights fixed.
function SpeakerMount({face}:{face:Baffle}) {
  const [x,y,r]=face.drivers[0];
  const mm=r*W/1000/155;
  const shaft=147*mm;
  const span=12.4*mm*384/220;
  return <g transform={physical} className="hp-speakers" data-layer="speaker-mount">
    {[0,2,1,3,1,0,3,2].map((frame,i)=>{
      const a=i*Math.PI/4;
      return <svg key={i} data-fastener={i}
        x={x*W/1000+shaft*Math.sin(a)-span/2} y={y*H/1000+shaft*Math.cos(a)-span/2}
        width={span} height={span} overflow="hidden"
        viewBox={(frame%2)+' '+(frame>>1)+' 1 1'}>
        <image href="/factory/hardware/parts/phillips.webp" width="2" height="2"/>
      </svg>;
    })}
  </g>;
}

function Trim({id}:{id:string}){
  const u=(n:string)=>'url(#'+id+n+')';
  const stamped='M65 840Q65 834 72 834L104 833Q111 833 113 841L117 856Q120 867 131 867Q138 867 138 874V928Q138 933 133 933H97Q76 931 70 910Q64 891 65 840Z';
  return <g data-layer="lower-guards">
    {[0,1].map(side=><g key={side} transform={side?'translate(1448 0) scale(-1 1)':undefined}>
      <path d={stamped} fill={u('guard')} stroke="#110f0b" strokeWidth="1.7"/>
      <path d={stamped} fill={u(side?'glossRight':'gloss')}/>
      <path d={stamped} fill={u('grain')} opacity=".18"/>
      <path d="M67 839Q69 836 74 836L105 835Q110 835 111 840L115 856Q118 869 131 869Q135 869 136 872"
        fill="none" stroke="#fcf6e8" strokeWidth="1.9" opacity=".82"/>
      <path d="M69 841Q67 875 71 896Q74 914 89 923Q101 930 135 929M134 872V923"
        fill="none" stroke="#fef9eb" strokeWidth="1.2" opacity=".66"/>
      <path d="M74 908Q80 933 122 931H132" fill="none" stroke="#241c16" strokeWidth="2" opacity=".61"/>
      <circle cx="105" cy="859" r="13.8" fill={u('seat')} opacity=".82"/>
      <svg x="87" y="841" width="36" height="36" viewBox={side?'0 1 1 1':'1 0 1 1'} overflow="hidden">
        <image href="/factory/hardware/parts/phillips.webp" width="2" height="2"/>
      </svg>
    </g>)}
  </g>;
}
export const MarkIIIGrille=memo(function MarkIIIGrille({face,art,fail}:{
  face:Baffle;art:string;fail():void;
}){
  const id='m3-'+useId().replace(/[^a-zA-Z0-9]/g,'');
  const u=(n:string)=>'url(#'+id+n+')';
  const base='#'+id+'source';
  return <svg className="hp-baffle hp-mark" viewBox="0 0 1000 1000" preserveAspectRatio="none" aria-hidden="true"
    data-fabric="shadow" data-voice={face.voice} data-inches={face.inches}
    style={{'--cone-opacity':face.opacity} as CSSProperties}>
    <defs>
      <image id={id+'source'} width={W} height={H} preserveAspectRatio="none" href={art} onError={fail}/>
      <clipPath id={id+'shell'}><path clipRule="evenodd" d={'M0 0H1448V1008H0Z'+opening}/></clipPath>
      <clipPath id={id+'cloth'}><path d={opening}/></clipPath>
      <pattern id={id+'grain'} width="345" height="345" patternUnits="userSpaceOnUse">
        <image width="345" height="345" href="/factory/hardware/stock/paint.webp"/>
      </pattern>
      <filter id={id+'soft'} x="-12%" y="-30%" width="124%" height="160%">
        <feGaussianBlur stdDeviation="3.7"/>
      </filter>
      <filter id={id+'loom'} x="0%" y="0%" width="100%" height="100%" colorInterpolationFilters="sRGB">
        {/* Dense warp threads carry the key. Transmission is confined to
            their dark interstices, so the diaphragm stays behind the cloth. */}
        <feColorMatrix type="matrix" values=".414 .412 .066 0 -.013  .17 .61 .105 0 -.011  .143 .419 .307 0 -.012   .86 2.71 .38 0 .315"/>
      </filter>
      <linearGradient id={id+'shadow'} x1="0" x2="0" y1="0" y2="1">
        <stop stopColor="#000" stopOpacity=".93"/><stop offset=".045" stopColor="#0d0a07" stopOpacity=".12"/>
        <stop offset=".24" stopColor="#000" stopOpacity="0"/><stop offset=".86" stopColor="#000" stopOpacity=".05"/>
        <stop offset=".965" stopColor="#000" stopOpacity=".24"/><stop offset="1" stopColor="#000" stopOpacity=".63"/>
      </linearGradient>
      <linearGradient id={id+'inner'}>
        <stop stopColor="#000" stopOpacity=".87"/><stop offset=".038" stopColor="#000" stopOpacity=".13"/>
        <stop offset=".136" stopColor="#000" stopOpacity="0"/><stop offset=".91" stopColor="#000" stopOpacity=".04"/>
        <stop offset=".972" stopColor="#000" stopOpacity=".26"/><stop offset="1" stopColor="#000" stopOpacity=".88"/>
      </linearGradient>
      <linearGradient id={id+'guard'}>
        <stop stopColor="#262420"/><stop offset=".075" stopColor="#e6e5e0"/>
        <stop offset=".19" stopColor="#90908d"/><stop offset=".47" stopColor="#7c766e"/>
        <stop offset=".86" stopColor="#d6d3ce"/><stop offset="1" stopColor="#584e42"/>
      </linearGradient>
      <linearGradient id={id+'gloss'} x1=".1" x2=".28" y1="0" y2="1">
        <stop stopColor="#fefefa" stopOpacity=".81"/><stop offset=".168" stopColor="#1c1710" stopOpacity=".54"/>
        <stop offset=".39" stopColor="#5f5d5c" stopOpacity=".55"/><stop offset=".65" stopColor="#efece6" stopOpacity=".62"/>
        <stop offset=".784" stopColor="#e4e6e7" stopOpacity=".78"/><stop offset=".84" stopColor="#44413f" stopOpacity=".52"/>
        <stop offset=".934" stopColor="#1c1a19" stopOpacity=".7"/><stop offset="1" stopColor="#aea99f" stopOpacity=".72"/>
      </linearGradient>
      <linearGradient id={id+'glossRight'} href={'#'+id+'gloss'} x1=".7" x2=".49" y1="0" y2="1"/>
      <radialGradient id={id+'shade'}><stop offset=".63" stopColor="#070504" stopOpacity=".86"/>
        <stop offset="1" stopColor="#060303" stopOpacity="0"/></radialGradient>
      <linearGradient id={id+'nickel'} x1=".3" y1="0" x2=".65" y2="1">
        <stop stopColor="#f5f2ea"/><stop offset=".26" stopColor="#8c8a83"/><stop offset=".46" stopColor="#f2eee6"/>
        <stop offset=".6" stopColor="#56514b"/><stop offset=".85" stopColor="#b3b0a7"/><stop offset="1" stopColor="#423b36"/>
      </linearGradient>
      <linearGradient id={id+'seat'} x1="0" y1="0" x2=".33" y2="1">
        <stop stopColor="#1b110d"/><stop offset=".34" stopColor="#433e3b"/><stop offset=".85" stopColor="#877f76"/>
        <stop offset="1" stopColor="#d8d1c8"/>
      </linearGradient>
      <linearGradient id={id+'shield'} x1="0" y1=".1" x2=".4" y2="1">
        <stop stopColor="#393633"/><stop offset=".43" stopColor="#1d1b19"/><stop offset="1" stopColor="#0e0d0d"/>
      </linearGradient>
      <linearGradient id={id+'cream'} x1=".05" y1="0" x2=".31" y2="1">
        <stop stopColor="#e9ddc0"/><stop offset=".36" stopColor="#f5ecd0"/><stop offset="1" stopColor="#d7ccad"/>
      </linearGradient>
    </defs>
    <g className="hp-aperture">
      <g transform={physical}>
        <path className="hp-base" display="none" d={opening} fill="#12110f"/>
        <path data-layer="grille" d={opening} fill="#0e0e0e"/>
        <path data-layer="baffle-grain" d={opening} fill={u('grain')} opacity=".094"/>
      </g>
      <g data-layer="cones" className="hp-speakers">
        {face.drivers.map((d,i)=><image key={i} {...driverRect(face,d)} data-cone={i} preserveAspectRatio="none"
          href="/factory/hardware/parts/shadow12.webp" onError={fail}/>)}
      </g>
      <SpeakerMount face={face}/>
      <g transform={physical} clipPath={u('cloth')}>
        <g data-layer="weave" className="hp-cover" filter={u('loom')}>
          <use href={base}/>
          {/* Remove the old undersized label even when the new plaque
              is hidden. Match the pitch at a clear section of this cloth. */}
          <svg x="146" y="34" width="211" height="79" viewBox="561 34 211 79" overflow="hidden"><use href={base}/></svg>
        </g>
        <g data-layer="recess">
          <rect x="121" width="1200" height="851" fill={u('shadow')}/>
          <rect x="121" width="1200" height="851" fill={u('inner')}/>
        </g>
      </g>
    </g>
    <g transform={physical}>
      <g data-layer="enclosure">
        <Housing id={id+'housing'} slug={face.slug} crop={[0,0,W,H]} cabinet>
          <g clipPath={u('shell')}><use href={base}/></g>
        </Housing>
      </g>
      <Trim id={id}/>
      <g data-layer="eyelets">
        <Ferrule id={id} x={194} y={153}/><Ferrule id={id} x={1251} y={153}/>
        <Ferrule id={id} x={194} y={734}/><Ferrule id={id} x={1251} y={734}/>
      </g>
      <Shield id={id}/>
    </g>
  </svg>;
});
