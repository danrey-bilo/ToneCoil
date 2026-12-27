import { FittingLayer } from './FittingLayer';
import { SurfaceLayer } from './SurfaceLayer';
import type { Box } from './design';
import './v3m.css';

const stock={
  cold:'/factory/hardware/stock/v3-cold.webp',
  heat:'/factory/hardware/stock/v3-heat.webp',
  blue:'/factory/hardware/stock/v3-blue.webp',
  red:'/factory/hardware/stock/v3-red.webp'
} as const;

// Back-panel valve positions, read from the V1...V8 markings. Reverse
// perspective only, never the light, screen printing or reflection.
const stations=[211,400,596,789,1009,859,715,569];
const punches=Array.from({length:7},(_,i)=>[97.2+80.14*i,1502.8-80.14*i]).flat();
const v='M683.5 198.3l44.7 10.1 39.4 109.9 28.7-94.4 32.7 7.3-40.8 138.9h-41.7Z';
const three='M834.8 232.9l66.7 15.1v22.4l-23.9 22.1c18.8 5 29.7 19.9 29.7 39.3 '+
 '0 27.1-20.2 42.1-45.5 42.1-12.1 0-23.2-3-31.3-7.9v-29.1c7.7 6.8 17.1 10.6 27.1 10.6 '+
 '11.6 0 19.3-5.8 19.3-16.2 0-11.9-10.4-17.3-22.9-17.3h-5.9v-24.8l19.6-19.8-32.9-8.1Z';

function slot(x:number) {
  return 'M'+(x-13.53)+' 202.55a13.53 13.53 0 0 1 27.06 0v156.34a13.53 13.53 0 0 1-27.06 0Z';
}
const openings=punches.map(slot).join('');

// Each valve has its own vitreous envelope. V1 and V2 sit to the side of
// the last output pair. V8 partly screens V3 when viewed from behind.
function Valve({ index, rear, fail }: { index:number; rear:boolean; fail():void }) {
  const close=rear===(index>=4);
  const x=rear?stations[index]:1600-stations[index];
  const size=close?1.008:.952;
  const bottom=close?406:394;
  return <g transform={'translate('+x+' '+bottom+') scale('+size+')'} data-valve={'V'+(index+1)}>
    <rect x="-47.6" y="-13" width="95.2" height="19.1" rx="3.3" fill="#171414"/>
    <svg x="-56" y="-320" width="112" height="320" viewBox={index*224+' 0 224 640'} overflow="hidden">
      {Object.entries(stock).map(([name,url])=><image key={name}
        href={url} data-pass={name} width="1792" height="640" onError={fail}/>)}
    </svg>
  </g>;
}

function Badge({x,y,w,h,model=false}:{x:number;y:number;w:number;h:number;model?:boolean}) {
  if(model) return <svg x={x} y={y} width={w} height={h} viewBox="-1 -1 129 45" preserveAspectRatio="none">
    <path d="M0 0h18.6L32 27.6 43.8 0h12.7L36.2 43H21.7ZM55 5l25.5 4.65v4.22L72.1 20C82.9 20.5 85 43 63 43H48v-9.2h13.6c9.1 0 8.5-9.1-.6-9.1H57V21l8-7-13-1.6ZM86.3 11.25l12.4 2.26 6.3 13 6.9-10.61 10.3 1.88 4.1 25.22h-12.8l-1.6-14.9L103.1 43H97L90 28l-2.9 15h-9.5Z"/>
  </svg>;
  return <svg x={x} y={y} width={w} height={h} viewBox="-3 -1 221 49" preserveAspectRatio="none">
    <g fillRule="evenodd" transform="translate(6 0) skewX(-11)">
      <path d="M37 1.8v10h-3.5L32 6.9Q30 5.2 25.9 5.2C15.9 5.2 11.6 14 11.6 24.9c0 11.2 4.8 16.3 13.7 16.3 4.5 0 7.6-1.7 11.1-4.1l1.5 3.4C33.8 44 28.8 46 22.1 46 8.3 46 .75 37.5.75 25.25.75 10.4 11.1.5 26 .5c4.4 0 8 .55 11 1.3Z"/>
      <path d="M38.8 45v-2.65l3.3-.89L57 9.1h4.8l13.6 32.4 3.3.8V45H63v-2.7l3.3-.83-3.55-8.55H50.3L46.7 41l4.4 1.2V45ZM52 29.1h9L56.8 19Z"/>
      <path transform="translate(2.6)" d="M78 9.1h16.3c8.8 0 13.2 3.1 13.2 9.2 0 4.8-3.2 7.7-8.5 9.2l8.4 11.9 4.5 2.8V45h-9.2c-2.3 0-3.6-1.7-5-3.7l-7.6-12.1V41l4.1 1.2V45H78v-2.8l3.8-1V12.8l-3.8-1ZM90 12.5v13c5.8 0 8.6-2.2 8.6-7.1 0-4.2-1.9-5.9-6.2-5.9Z"/>
      <path transform="translate(5)" d="M107.5 9.1h16.4v2.6l-3.8.91 9.3 22.76 8.8-22.57-4.49-1V9.1h12.79v2.6l-3.2.9L129 45.7h-5.3l-13.1-32.9-3.1-1.1Z"/>
      <path transform="translate(7.5)" d="M146 9.1h16v2.7l-3.81 1V41l3.81 1.2V45h-16v-2.8l3.8-1.2V12.8l-3.8-1ZM166 9.1h11.3l17.8 24.21V12.8l-4.74-1V9.1H203v2.7l-3.62 1.02v32.8h-5.8l-19.4-26.25V41l4.61 1.2V45H166v-2.8l3.8-1.2V12.91L166 11.8Z"/>
    </g>
  </svg>;
}

export function V3MHead({prefix,crop,fail}:{prefix:string;crop:Box;fail():void}) {
  const side=crop[1]>0;
  const layer='translate(0 '+crop[1]+')';
  const id=(key:string)=>prefix+'v3m-'+key;
  const paint=(key:string)=>'url(#'+id(key)+')';
  const cut=openings+(side?'':v+three);
  const banks=side?[0,1,2,3,4,5,6,7]:[4,5,6,7,0,1,2,3];
  return <>
    <defs>
      <linearGradient id={id('mounts')} gradientUnits="userSpaceOnUse" x1="483" x2="1116">
        <stop stopColor="white"/><stop offset=".038" stopColor="black"/>
        <stop offset=".962" stopColor="black"/><stop offset="1" stopColor="white"/>
      </linearGradient>
      <mask id={id('brackets')} maskUnits="userSpaceOnUse" x="265" y="0" width="1073" height="67">
        <rect x="265" y="0" width="1073" height="67" fill={paint('mounts')}/>
      </mask>
      <clipPath id={id('cover')}><path clipRule="evenodd" d={'M0 0H1600V424H0Z'+cut}/></clipPath>
      <linearGradient id={id('winding')}>
        <stop stopColor="#0d0e0f"/><stop offset=".23" stopColor="#242326"/>
        <stop offset=".6" stopColor="#19181a"/><stop offset=".97" stopColor="#0b0b0e"/>
      </linearGradient>
      <linearGradient id={id('wire')} x2="0" y2="1">
        <stop stopColor="#161614"/><stop offset=".21" stopColor="#6c6561"/>
        <stop offset=".47" stopColor="#393633"/><stop offset=".8" stopColor="#0e0c0a"/>
      </linearGradient>
      <pattern id={id('plates')} patternUnits="userSpaceOnUse" width="9.19" height="3.18">
        <rect width="9.19" height="3.18" fill="#17171a"/>
        <rect width="9.19" height=".87" fill="#373336"/>
        <rect y="2.3" width="9.19" height=".88" fill="#0b0b0d"/>
      </pattern>
      <linearGradient id={id('return')} x1="0" y1="0" x2="0" y2="1">
        <stop stopColor="#09090b" stopOpacity=".84"/><stop offset=".23" stopColor="#181516" stopOpacity=".26"/>
        <stop offset=".77" stopColor="#181416" stopOpacity=".06"/><stop offset="1" stopColor="#070607" stopOpacity=".45"/>
      </linearGradient>
      {(['blue','red'] as const).map(col=><radialGradient id={id(col)} key={col}>
        <stop stopColor={col==='blue'?'#3458ff':'#ff2a0a'} stopOpacity=".91"/>
        <stop offset=".39" stopColor={col==='blue'?'#153bff':'#ff1601'} stopOpacity=".61"/>
        <stop offset="1" stopColor={col==='blue'?'#1912e9':'#f60c00'} stopOpacity="0"/>
      </radialGradient>)}
      {(['blue','red'] as const).map(col=><radialGradient id={id(col+'-edge')} key={col}
        gradientUnits="userSpaceOnUse" cx="825" cy="292" r="584" gradientTransform="translate(0 196) scale(1 .33)">
        <stop stopColor={col==='blue'?'#819cff':'#ff6953'} stopOpacity=".87"/>
        <stop offset=".58" stopColor={col==='blue'?'#405fe5':'#e73113'} stopOpacity=".56"/>
        <stop offset="1" stopColor={col==='blue'?'#315aff':'#f51a08'} stopOpacity="0"/>
      </radialGradient>)}
      <linearGradient id={id('burr')} x2="0" y2="1">
        <stop stopColor="#343132"/><stop offset=".167" stopColor="#4a4747"/>
        <stop offset=".59" stopColor="#a4a0a1"/><stop offset=".96" stopColor="#edeef1"/>
      </linearGradient>
    </defs>
    <FittingLayer data-layer="feet" transform={layer} y="714" width="1600" height="40" onError={fail}
      source="v3-feet"/>
    <SurfaceLayer data-layer="metal" transform={layer} y="404" width="1600" height="318" onError={fail}
      href="/factory/hardware/stock/v3-panel.webp"/>
    <g transform={layer} data-layer="valve-bay">
      <rect x="58" y="100" width="1484" height="309" fill="#09080b"/>
      <path d="M92 299Q265 285 430 301T830 302L1470 270" stroke="#1c1a19" strokeWidth="9" fill="none"/>
      <path d="M92 297Q265 283 430 299T830 300L1470 268" stroke="#484641" strokeWidth="1.8" opacity=".53" fill="none"/>
      <g transform={side?'translate(1600) scale(-1 1)':undefined}>
        <rect x="60" y="154" width="375" height="259" rx="12" fill={paint('winding')}/>
        <rect x="172" y="169" width="147" height="223" rx="6" fill={paint('plates')}/>
        <path d="M65 193H172V388H65Z M316 193H435V388H316Z" fill="#060608" opacity=".54"/>
        <rect x="60" y="259" width="243" height="9.5" fill={paint('wire')}/>
        <rect x="467" y="203" width="116" height="209" rx="8" fill={paint('winding')}/>
        <path d="M365 372C328 263 445 208 487 194M374 372C334 262 451 216 490 201"
          fill="none" stroke="#211d1b" strokeWidth="5"/>
        <path d="M367 373C332 263 447 208 489 195" stroke="#474143" strokeWidth="1" fill="none"/>
        <rect x="1406" y="198" width="134" height="207" rx="15" fill={paint('winding')}/>
      </g>
      {(['red','blue'] as const).map(col=><g key={col} data-pass={col}>
        {[559,820,1103].map(x=><ellipse key={x} cx={x} cy="301" rx="395" ry="143" fill={paint(col)} opacity=".36"/>)}
      </g>)}
    </g>
    <g data-layer="valves" transform={layer}>
      {banks.map(index=><Valve key={index} index={index} rear={side} fail={fail}/>)}
    </g>
    <g data-layer="recess" transform={layer}>
      <rect x="59" y="136" width="1482" height="256" fill={paint('return')}/>
      <path d={cut} fill="none" stroke="#010102" strokeWidth="5.46" opacity=".66" transform="translate(.41 1.54)"/>
      <path d={cut} fill="none" stroke={paint('burr')} strokeWidth="2.32" transform="translate(.25 .65)"/>
      {(['red','blue'] as const).map(col=><g key={col} data-pass={col}>
        <path d={cut} fill="none" stroke={paint(col+'-edge')} strokeWidth="2.67" transform="translate(.44 1.18)" opacity=".74"/>
      </g>)}
    </g>
    <g data-layer="vent" transform={layer}>
      <SurfaceLayer y="20" width="1600" height="396" clipPath={paint('cover')}
        href="/factory/hardware/stock/v3-cover.webp" onError={fail}/>
      <path d={cut} fill="none" stroke="#fcfcfc" strokeWidth="1.39" opacity=".44" transform="translate(-.27 .56)"/>
      <path d={cut} fill="none" stroke="#2b2c2e" strokeWidth="1.09" opacity=".38" transform="translate(.24 -.51)"/>
    </g>
    <image transform={layer} data-layer="handle-shadow" x="250" y="21" width="1100" height="65"
      href="/factory/hardware/stock/v3-contact.webp" onError={fail}/>
    <g transform={layer} data-layer="handle">
      <image data-layer="rubber" x="477" width="646" height="60"
        href="/factory/hardware/stock/v3-grip.webp" onError={fail}/>
      <image data-layer="buckle" x="285.6" y="-121.48" width="1028.8" height="290"
        mask={paint('brackets')} preserveAspectRatio="none" href="/factory/hardware/stock/v3-strap.webp" onError={fail}/>
    </g>
    <g transform={layer} data-layer="marks" fill="#ebe9e6">
      <Badge x={side?1018:1363} y={side?446:535} w={side?180:196} h={side?42:42}/>
      <Badge x={side?1207:1396} y={side?446:654} w={side?129:131} h={side?42:46} model/>
    </g>
  </>;
}
