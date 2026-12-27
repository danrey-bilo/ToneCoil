import { SurfaceLayer } from './SurfaceLayer';
import type { Label } from './design';
import './hiwatt.css';

// Rounded, extended single-stroke lettering from the four-input faceplate.
// The glyph widths include neither the inter-character gaps nor the line.
const oval='M3.3 0H9.7Q13 0 13 3.2V6.8Q13 10 9.7 10H3.3Q0 10 0 6.8V3.2Q0 0 3.3 0Z';
const ink:Record<string,[number,string]>={
  '0':[13,oval],'1':[4.3,'M0 3.8L4.3 0V10'],
  A:[13,'M0 10L6 0H7L13 10M2.4 6.6H10.6'],
  B:[11.5,'M0 0H8.6Q11 0 11 2.45Q11 4.9 8.6 4.9H0M0 0V10H8.9Q11.5 10 11.5 7.5Q11.5 4.9 8.6 4.9'],
  C:[12,'M12 2.9Q12 0 9 0H3Q0 0 0 3.3V6.7Q0 10 3 10H9Q12 10 12 7.2'],
  D:[12,'M0 0H8Q12 0 12 3.85V6.15Q12 10 8 10H0Z'],
  E:[10.8,'M10.8 0H0V10H10.8M0 4.85H10'],
  G:[12.3,'M12.1 2.8Q12.1 0 9 0H3.2Q0 0 0 3.3V6.7Q0 10 3.2 10H9.1Q12.3 10 12.3 6.9V5.3H6.7'],
  H:[12,'M0 0V10M12 0V10M0 4.95H12'],
  I:[.1,'M0 0V10'],
  L:[10,'M0 0V10H10'],
  M:[15,'M0 10V0H1.2L7.5 9.45L13.8 0H15V10'],
  N:[12.3,'M0 10V0H1.3L11 10H12.3V0'],
  O:[13,oval],P:[11.6,'M0 10V0H8.6Q11.6 0 11.6 3.1Q11.6 6.2 8.6 6.2H0'],
  R:[11.6,'M0 10V0H8.6Q11.6 0 11.6 2.9Q11.6 5.8 8.6 5.8H0M8.6 5.8Q11.6 5.8 11.6 8.65V10'],
  S:[11.6,'M11.3 2.45Q11.3 0 8.4 0H3Q0 0 0 2.5Q0 4.8 2.8 4.8L8.7 5Q11.6 5 11.6 7.4Q11.6 10 8.55 10H3Q0 10 0 7.57'],
  T:[11.8,'M0 0H11.8M5.9 0V10'],
  U:[12,'M0 0V6.9Q0 10 3.3 10H8.7Q12 10 12 6.9V0'],
  V:[13,'M0 0L6 10H7L13 0'],
  W:[19,'M0 0L4.8 10H5.4L9.5 0L13.8 10H14.4L19 0'],
  ' ':[6.5,'']
};
export function HiInk({label}:{label:Label}) {
  const {x,y,text,size,width,style}=label;
  const title=style==='hi-title';
  const gap=title?4.75:3.58,weight=title?1.53:1.68;
  let advance=-gap;
  const letters=[...text].map((letter,i)=>{
    const [span,path]=ink[letter];
    advance+=gap+span;
    return path&&<path key={i} d={path} transform={'translate('+(advance-span)+' 0)'}/>;
  });
  const w=(width??advance)/(advance+weight);
  const h=size/(10+weight);
  return <g transform={'translate('+(x-advance*w/2)+' '+(y-h*5)+') scale('+w+' '+h+')'}
    data-legend={text} stroke="currentColor" fill="none" strokeLinecap="round" strokeLinejoin="round" strokeWidth={weight}>
    {letters}
  </g>;
}

// One photographic exposure convention for the nickel fasteners. Only the
// clocking of the individual nut varies between the four seats.
export function HiSocket({x,y,d,cell}:{x:number;y:number;d:number;cell:number}){
  const size=d*384/228;
  return <svg x={x-size/2} y={y-size/2} width={size} height={size}
    viewBox={cell%3+' '+Math.floor(cell/3)+' 1 1'} overflow="hidden">
    <image href="/factory/hardware/parts/v3-socket.webp" width="3" height="3"/>
  </svg>;
}

export function HiHead({prefix,fail}:{prefix:string;fail():void}) {
  return <>
    <image data-layer="feet" x="92" y="631" width="1416" height="36" href="/factory/hardware/stock/hi-feet.webp" onError={fail}/>
    <image data-layer="metal" x="199" y="423" width="1202" height="177" href="/factory/hardware/stock/hi-panel.webp" onError={fail}/>
    <SurfaceLayer data-layer="enclosure" x="0" y="31" width="1600" height="614" href="/factory/hardware/stock/hi-frame.webp" onError={fail}/>
    <image data-layer="aperture" x="186" y="414" width="1228" height="188" href="/factory/hardware/stock/hi-return.webp" onError={fail}/>
    <SurfaceLayer data-layer="finish" x="42" y="99" width="1516" height="504" href="/factory/hardware/stock/hi-vinyl.webp" onError={fail}/>
    <SurfaceLayer data-layer="piping" x="32" y="32" width="1536" height="613" href="/factory/hardware/stock/hi-cord.webp" onError={fail}/>
    <image data-layer="handle-shadow" x="437" y="31" width="726" height="54" href="/factory/hardware/stock/hi-seat.webp" onError={fail}/>
    <image data-layer="handle" x="563" y="1" width="474" height="62" href="/factory/hardware/stock/hi-strap.webp" onError={fail}/>
    <image data-layer="buckle" x="461" y="17" width="678" height="44" href="/factory/hardware/stock/hi-cleats.webp" onError={fail}/>
    <HiBadge prefix={prefix}/>
  </>;
}

// A fixed-size sign, scaled as a unit for each cabinet.
export function HiBadge({prefix,teeGap=2}:{prefix:string;teeGap?:number}) {
  const ref=(key:string)=>'url(#'+prefix+key+')';
  return <>
    <defs>
      <linearGradient id={prefix+'fascia'} x2=".95" y2=".37">
        <stop stopColor="#0d0b0c"/><stop offset=".46" stopColor="#1c1a19"/>
        <stop offset=".79" stopColor="#0c0b0a"/><stop offset="1" stopColor="#11100f"/>
      </linearGradient>
      <linearGradient id={prefix+'bead'} x2=".12" y2="1">
        <stop stopColor="#fffcf6"/><stop offset=".18" stopColor="#e9e3db"/>
        <stop offset=".7" stopColor="#ece4d6"/><stop offset=".97" stopColor="#f4eee7"/><stop offset="1" stopColor="#eee8d7"/>
      </linearGradient>
      <linearGradient id={prefix+'painted'} x2=".74" y2=".88">
        <stop stopColor="#fffef9"/><stop offset=".45" stopColor="#fffaf2"/><stop offset="1" stopColor="#efe9e1"/>
      </linearGradient>
      <linearGradient id={prefix+'nickel'} x2=".22" y2=".94">
        <stop stopColor="#8b8181"/><stop offset=".23" stopColor="#e5e0dc"/>
        <stop offset=".48" stopColor="#544d46"/><stop offset=".76" stopColor="#272420"/><stop offset="1" stopColor="#a69785"/>
      </linearGradient>
    </defs>
    <g data-layer="badge-shadow" fill="#060302">
      <rect x="537" y="158" width="529" height="125" rx="3" opacity=".92"/>
      <rect x="539" y="162" width="528" height="126" rx="5" opacity=".52"/>
      <rect x="537" y="164" width="534" height="128" rx="6" opacity=".21"/>
    </g>
    <g data-layer="shield">
      <rect x="536" y="154" width="528" height="127" rx="1.35" strokeWidth="1.1" stroke="#84766c" fill={ref('bead')}/>
      <rect x="542" y="160" width="516" height="114.4" rx=".6" fill={ref('fascia')}/>
    </g>
    <g data-layer="badge-ink" transform="translate(618 194)" fill={ref('painted')}>
      <path d="M-5-2Q-5-5-2-5H2Q5-5 5-2V17H51V-2Q51-5 54-5H58Q61-5 61-2V48Q61 51 58 51H54Q51 51 51 48V27H5V48Q5 51 2 51H-2Q-5 51-5 48Z"/>
      <rect x="77" y="-5" width="10.4" height="56" rx="3"/>
      <path d="M97-1Q95.5-5 99.5-5H104Q106.5-5 107.4-2.4L122 40H124L135.5-1.6Q136.3-5 139.5-5H145Q148.2-5 149-1.6L160.5 40H162.4L177-2.4Q178-5 180.5-5H185Q189-5 187.4-1L169.4 48Q168.4 51 165 51H157Q153.5 51 152.5 47.8L142 14L132 47.8Q131.1 51 127.5 51H119Q116 51 115 48Z"/>
      <path fillRule="evenodd" d="M188.2 47L212.2-1.6Q213.7-5 217-5H224.3Q227.6-5 229.1-1.6L253 47Q255 51 251.2 51H245.6Q243.2 51 242 48.5L238.2 40H203L199 48.5Q197.8 51 195 51H190Q186.2 51 188.2 47ZM207.8 30.2H233.4L221.2 4H220Z"/>
      {[246,309+teeGap].map(x=><path key={x} transform={'translate('+x+' 0)'}
        d="M3-5H60Q63-5 63-2V2Q63 5 60 5H36.6V48Q36.6 51 33.6 51H29.4Q26.4 51 26.4 48V5H3Q0 5 0 2V-2Q0-5 3-5Z"/>)}
    </g>
    {[568,1032].map((x,i)=><g key={x} transform={'translate('+x+' 217.5)'} data-layer="screws">
      <circle r="9" cy="1.1" fill="#000b"/><circle r="8" fill={ref('nickel')}/>
      <svg x="-10.6" y="-10.6" width="21.2" height="21.2" viewBox={i?'1 1 1 1':'0 0 1 1'} overflow="hidden">
        <image href="/factory/hardware/parts/phillips.webp" width="2" height="2"/>
      </svg>
    </g>)}
  </>;
}
