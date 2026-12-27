import { SurfaceLayer } from './SurfaceLayer';
import type { Box } from './design';
import { Housing } from './Housing';
import './peavey.css';

// One perforated sheet spans the badges. The light, the two stencils and
// their fasteners must remain separately accessible in source drawings.
const meshHole='M63 131Q63 112 83 112H1516Q1539 112 1539 132V390Q1538 408 1528 408H72Q62 407 63 388Z';
const valvePositions=[[609,178],[733,176],[854,175],[975,173]];
const line=20.19;
const col=line*Math.sqrt(.75);
const holes=[[0,0],[82,0],[0,11],[82,11],[36,5],[48,5],[63,10],[75,10]];
const five='M10 1H90V24H30L27 45Q37 39 51 39C77 39 94 54 94 80C94 108 75 125 46 125Q4 125 0 89H28Q30 103 47 103C60 103 66 94 66 82C66 69 59 61 46 61Q33 61 27 70H2Z';
const one='M104 27Q138 27 143 1H163V123H134V46H104Z';
const zero='M328 0C359 0 377 22 377 62C377 102 359 125 328 125C297 125 279 102 279 62C279 22 297 0 328 0ZM328 23C316 23 308 34 308 62C308 90 316 102 328 102C341 102 348 90 348 62C348 34 341 23 328 23Z';
// Letter outlines for the low badge. This stencil is not baked into the grid.
const brand=[
  'M0 49L35 0H82Q90 2 84 11L73 27Q70 31 64 31H27L14 49ZM35 20H65L72 11H41Z',
  'M60 49L96 0H148L140 11H103L97 20H126L118 30H90L84 38H125L117 49Z',
  'M122 49L157 0H171L181 49ZM143 38H165L161 15Z',
  'M175 0H188L196 35L221 0H236L201 49H185Z',
  'M208 49L243 0H286L278 11H250L244 20H268L260 30H236L230 38H278L270 49Z',
  'M279 49L295 27L288 0H300L305 18L327 0H345L308 30L294 49Z'
].join('');

export function PeaveyHead({prefix,crop,fail}:{prefix:string;crop:Box;fail():void}) {
  const name=(key:string)=>prefix+'pv-'+key;
  const url=(key:string)=>'url(#'+name(key)+')';
  const face='#'+name('face');
  return <>
    <defs>
      <image id={name('face')} x="3" y="3" width="1594" height="598"
        preserveAspectRatio="none" href="/factory/hardware/stock/pv-shell.webp" onError={fail}/>
      <clipPath id={name('frame')}><path clipRule="evenodd"
        d="M0 0H1600V604H0ZM64 133Q64 113 83 113H1515Q1538 113 1538 132V395L1530 407V525H71V407L64 396Z"/></clipPath>
      <clipPath id={name('aperture')}><path d={meshHole}/></clipPath>
      <clipPath id={name('panel')}><path d="M69 405H1532V522Q1532 526 1526 526H75Q69 526 69 522Z"/></clipPath>
      <linearGradient id={name('lip')} x1="0%" y1="0%" x2="0%" y2="100%">
        <stop stopColor="#030303" stopOpacity=".98"/>
        <stop offset=".074" stopColor="#020203" stopOpacity=".42"/>
        <stop offset=".264" stopColor="#09090b" stopOpacity="0"/>
        <stop offset=".866" stopColor="#020203" stopOpacity="0"/>
        <stop offset="1" stopColor="#030203" stopOpacity=".86"/>
      </linearGradient>
      <linearGradient id={name('side')}>
        <stop stopColor="#070709" stopOpacity=".97"/>
        <stop offset=".025" stopColor="#020203" stopOpacity=".53"/>
        <stop offset=".122" stopColor="#070709" stopOpacity="0"/>
        <stop offset=".87" stopColor="#070709" stopOpacity="0"/>
        <stop offset=".977" stopColor="#020203" stopOpacity=".44"/>
        <stop offset="1" stopColor="#050406" stopOpacity=".99"/>
      </linearGradient>
      <linearGradient id={name('returns')}>
        <stop stopColor="#0d0a09"/>
        <stop offset=".04" stopColor="#0c0b0a"/>
        <stop offset=".153" stopColor="#070607"/>
        <stop offset=".224" stopColor="#040303"/>
        <stop offset=".825" stopColor="#040303"/>
        <stop offset="1" stopColor="#0b0909"/>
      </linearGradient>
      <linearGradient id={name('fade')}>
        <stop stopColor="black"/>
        <stop offset=".018" stopColor="#292929"/>
        <stop offset=".068" stopColor="#d6d6d6"/>
        <stop offset=".255" stopColor="white"/>
        <stop offset=".74" stopColor="white"/>
        <stop offset=".948" stopColor="#cccccc"/>
        <stop offset=".988" stopColor="#1c1c1c"/>
        <stop offset="1" stopColor="black"/>
      </linearGradient>
      <mask id={name('blend')} maskUnits="userSpaceOnUse" x="321" y="106" width="938" height="284">
        <rect x="321" y="106" width="938" height="284" fill={url('fade')}/>
      </mask>
      <linearGradient id={name('lip-metal')} x1="0%" y1="0%" x2="0%" y2="100%">
        <stop stopColor="#28272a"/>
        <stop offset=".103" stopColor="#141318"/>
        <stop offset=".29" stopColor="#131115"/>
        <stop offset="1" stopColor="#0d0b0c"/>
      </linearGradient>
      <linearGradient id={name('silk')} x1="0%" y1="0%" x2="1%" y2="100%">
        <stop stopColor="#b0b1ad"/>
        <stop offset=".54" stopColor="#bebfbb"/>
        <stop offset=".99" stopColor="#a09f9e"/>
      </linearGradient>
      <linearGradient id={name('metal')} x1="0%" y1="0%" x2="100%" y2="7%">
        <stop stopColor="#3c3540" stopOpacity=".19"/>
        <stop offset=".105" stopColor="#e9eef8" stopOpacity=".12"/>
        <stop offset=".361" stopColor="#342024" stopOpacity=".12"/>
        <stop offset=".541" stopColor="#411e0a" stopOpacity=".18"/>
        <stop offset=".814" stopColor="#fcf1d8" stopOpacity=".07"/>
        <stop offset=".939" stopColor="#14111b" stopOpacity=".17"/>
        <stop offset="1" stopColor="#394153" stopOpacity=".24"/>
      </linearGradient>
      <radialGradient id={name('heater')}>
        <stop stopColor="#ffdc8d"/>
        <stop offset=".11" stopColor="#ff982f" stopOpacity=".94"/>
        <stop offset=".3" stopColor="#ff5903" stopOpacity=".57"/>
        <stop offset=".63" stopColor="#ce3d03" stopOpacity=".237"/>
        <stop offset="1" stopColor="#d04100" stopOpacity="0"/>
      </radialGradient>
      <radialGradient id={name('shadow')}>
        <stop offset=".63" stopColor="#160d05" stopOpacity=".77"/>
        <stop offset=".9" stopColor="#170c03" stopOpacity=".194"/>
        <stop offset="1" stopColor="#170c03" stopOpacity="0"/>
      </radialGradient>
    </defs>
    <g data-layer="enclosure" clipPath={url('frame')}>
      <Housing id={prefix+'areas'} slug="sj50" crop={crop}><use href={face}/></Housing>
    </g>
    <g data-layer="recess" clipPath={url('aperture')}>
      <rect x="61" y="110" width="1480" height="300" fill={url('returns')}/>
      <path d="M63 362H1538V387.67H63Z" fill={url('lip-metal')} opacity=".79"/>
    </g>
    <g data-layer="valve-bay" clipPath={url('aperture')}>
      <image href="/factory/hardware/stock/pv-tubes.webp" onError={fail}
        x="321" y="75" width="938" height="312.667" opacity=".656" mask={url('blend')}/>
    </g>
    <g data-layer="valves" clipPath={url('aperture')} className="pv-heaters">
      {valvePositions.map(([x,y],i)=><g key={x} transform={'translate('+x+' '+y+')'}>
        <ellipse rx="47" ry="34" fill={url('heater')} opacity=".37"/>
        <ellipse cy="-13" rx="19" ry="4.25" fill={url('heater')} opacity=".31"/>
        <ellipse rx="18" ry="14" fill={url('heater')} opacity=".77"/>
        <ellipse rx="7.5" ry="4.8" fill={url('heater')}/>
        <ellipse cx={i%2===0?10:-10} cy="1" rx="4.6" ry="2.6" fill={url('heater')} opacity=".79"/>
      </g>)}
    </g>
    <g data-layer="model" transform="translate(596 188)">
      <path d="M4 -3H98L99 19H113L136 -3H274V19H286Q305 -6 327 -5C369 -5 383 19 383 62
               C383 102 369 131 328 131Q299 130 284 106H266Q253 131 218 131Q185 130 174 106L170 129H128V57
               H101C101 106 86 131 44 131Q-4 129 -5 83Z" fill="#09080b" opacity=".87"/>
      <g transform="translate(.71 1.72)" fill="#474748" fillRule="evenodd">
        <path d={five}/><path d={one}/><path d={five} transform="translate(174 0)"/><path d={zero}/>
      </g>
      <g fill={url('silk')} fillRule="evenodd">
        <path d={five}/><path d={one}/><path d={five} transform="translate(174 0)"/><path d={zero}/>
      </g>
    </g>
    <g data-layer="shield" transform="translate(1149 326) scale(.872 .978)">
      <path d={brand} fill={url('silk')} fillRule="evenodd"/>
    </g>
    <g data-layer="cloth" clipPath={url('aperture')}>
      <SurfaceLayer data-layer="mesh-cast" x="60" y="109" width="1480" height="300"
        href="/factory/hardware/stock/pv-depth.webp" onError={fail}/>
      <image data-layer="perforation" x="60" y="109" width="1480" height="300"
        href="/factory/hardware/stock/pv-mesh.webp" onError={fail}/>
    </g>
    <g data-layer="cloth-shadow">
      <path d={meshHole} fill={url('side')}/>
      <path d={meshHole} fill={url('lip')}/>
    </g>
    <g data-layer="fasteners">
      {holes.map(([i,j],k)=><svg key={k} x={800+(i-41)*col-16.5} y={150+(j+(i&1)*.5)*line-16.5}
        data-layer="screws" viewBox={(k%2)+' '+(k%4>1?1:0)+' 1 1'} overflow="hidden"
        opacity=".996" width="33" height="33">
        <image href="/factory/hardware/parts/pv-screw.webp" width="2" height="2" onError={fail}/>
      </svg>)}
    </g>
    <use data-layer="metal" href={face} clipPath={url('panel')}/>
    <rect data-layer="reflection" x="69" y="406" width="1463" height="119" fill={url('metal')}/>
    <image data-layer="signature" x="1257" y="451" width="110" height="50"
      href="/factory/hardware/stock/pv-script.webp" onError={fail}/>
    <g data-layer="fasteners">{[115,166].map((x,i)=><g key={x} data-layer="jack" transform={'translate('+x+' 463)'}>
      <ellipse cx="1.1" cy="3" rx="24.8" ry="23.2" fill={url('shadow')}/>
      <image href="/factory/hardware/stock/pv-jack.webp" onError={fail}
        transform={'rotate('+(i?-5:12)+')'} x="-22.47" y="-23.2" width="45.6" height="45.6"/>
    </g>)}</g>
  </>;
}
