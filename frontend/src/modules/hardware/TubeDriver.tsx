import { FittingLayer } from './FittingLayer';
import { SurfaceLayer } from './SurfaceLayer';
import type { Control, Label, Page } from './design';
import './tube-driver.css';

// Original contours for the squared stencil on the beige four-pot pedal.
// Glyph widths are optical, in units of the 100-unit capital height.
const outline:Record<string,string>={
  '0':'M25 0H75Q100 0 100 25V75Q100 100 75 100H25Q0 100 0 75V25Q0 0 25 0ZM30 22Q22 22 22 30V70Q22 78 30 78H70Q78 78 78 70V30Q78 22 70 22Z',
  '1':'M0 24L28 0H50V100H26V33L8 45Z',
  '5':'M4 0H97V21H25V39Q30 34 44 34H71Q100 34 100 58V76Q100 100 75 100H24Q0 100 0 79V69H22Q22 79 32 79H68Q77 79 77 70V63Q77 55 68 55H36Q24 55 23 60H2Z',
  '.':'M0 75H24V100H0Z',
  A:'M0 100L44 0H78L121 100H94L86 81H35L27 100ZM44 60H77L60.5 20Z',
  B:'M0 0H70Q98 0 98 21V32Q98 46 85 48Q103 51 103 66V78Q103 100 77 100H0ZM23 20V39H66Q75 39 75 30Q75 20 66 20ZM23 59V79H69Q79 79 79 69Q79 59 69 59Z',
  D:'M0 0H70Q104 0 104 31V69Q104 100 70 100H0ZM23 22V78H63Q80 78 80 62V38Q80 22 63 22Z',
  E:'M0 0H94V21H23V39H90V59H23V79H95V100H0Z',
  H:'M0 0H23V37H79V0H102V100H79V59H23V100H0Z',
  I:'M0 0H23V100H0Z',
  L:'M0 0H23V78H87V100H0Z',
  M:'M0 0H35L64 68L93 0H128V100H105V28L75 100H53L23 28V100H0Z',
  N:'M0 0H34L88 73V0H111V100H77L23 27V100H0Z',
  O:'M33 0H76Q108 0 108 31V69Q108 100 76 100H33Q0 100 0 69V31Q0 0 33 0ZM39 22Q24 22 24 37V63Q24 78 39 78H69Q84 78 84 63V37Q84 22 69 22Z',
  P:'M0 0H73Q101 0 101 27V43Q101 70 73 70H23V100H0ZM23 22V48H66Q77 48 77 38V32Q77 22 66 22Z',
  Q:'M33 0H76Q108 0 108 31V69Q108 74 105 81L115 89L104 103L93 95Q86 100 76 100H33Q0 100 0 69V31Q0 0 33 0ZM39 22Q24 22 24 37V63Q24 78 39 78H70L56 66L67 53L84 66V37Q84 22 69 22Z',
  R:'M0 0H74Q101 0 101 26V43Q101 59 86 63Q100 65 100 80V100H76V86Q76 74 64 74H23V100H0ZM23 22V52H66Q77 52 77 41V33Q77 22 66 22Z',
  S:'M25 0H74Q101 0 101 23V31H77Q77 20 65 20H34Q24 20 24 29Q24 37 34 38L76 40Q103 41 103 64V77Q103 100 74 100H28Q0 100 0 77V68H24Q24 79 36 79H69Q79 79 79 70Q79 61 68 61L28 59Q1 58 1 36V23Q1 0 25 0Z',
  T:'M0 0H98V22H61V100H37V22H0Z',
  U:'M0 0H24V61Q24 78 40 78H64Q80 78 80 61V0H104V68Q104 100 70 100H34Q0 100 0 68Z',
  V:'M0 0H27L59 78L91 0H118L74 100H44Z',
  W:'M0 0H25L44 74L67 0H93L116 74L135 0H160L130 100H101L80 34L59 100H30Z',
};
const width:Record<string,number>={
 '1':50,'.':24,A:121,B:103,D:104,E:95,H:102,I:23,L:87,M:128,N:111,O:108,P:101,Q:115,R:101,S:103,T:98,U:104,V:118,W:160,' ':43
};
const block:Record<string,string>={
 T:'M0 0H98V25H61V100H37V25H0Z',
 U:'M0 0H22V56Q22 77 41 77H63Q82 77 82 56V0H104V57Q104 100 68 100H36Q0 100 0 57Z',
 B:'M0 0H75Q99 0 99 23V31Q99 45 87 48Q103 52 103 68V77Q103 100 78 100H0ZM23 21V39H67Q77 39 77 30Q77 21 67 21ZM23 59V79H71Q81 79 81 69Q81 59 71 59Z',
 R:'M0 0H72Q101 0 101 32V38Q101 57 86 61Q101 65 101 83V100H78V87Q78 71 66 71H23V100H0ZM23 22V50H67Q78 50 78 36Q78 22 67 22Z'
};
function word(text:string,large:boolean) {
  const gap=large?8.7:(text==='10'?15:21);
  let length=0;
  const paths:{x:number;glyph:string}[]=[];
  for(const c of text) {
    const glyph=large&&block[c]||outline[c];
    if(glyph) {
      // Only the individual path's origin moves. Never stretch the
      // inter-letter spaces into strokes by adding a contour stroke width.
      paths.push({x:length,glyph});
    }
    length+=(width[c]??100)+gap;
  }
  return {length:length-gap,paths};
}
function Word({label}:{label:Label}) {
  const {x,y,text,size,width:w,style,color}=label;
  const left=x-(w||0)/2,top=y-size/2;
  const transform=(width:number,height=100)=>
    'translate('+left+' '+top+') scale('+(w||width)/width+' '+size/height+')';
  if(w && (style==='block'||style==='wide') && [...text].every(c=>outline[c]||c===' ')) {
    const {paths,length}=word(text,style==='block');
    return <g transform={transform(length)} fill={color} fillRule="evenodd" data-legend={text}>
      {paths.map(({x,glyph},i)=><path key={i} d={glyph} transform={'translate('+x+' 0)'}/>)}
    </g>;
  }
  if(style==='seal'&&(text==='®'||text==='©'))return <g transform={transform(100)} fill={color} data-legend={text}>
    <circle cx="50" cy="50" r="44.6" stroke={color||'currentColor'} strokeWidth="10.8" fill="none"/>
    {text==='®'?<path transform="translate(30 24) scale(.43 .52)" fillRule="evenodd" d={outline.R}/>:
     <path d="M66 39C62 24 31 22 31 50C31 78 62 76 66 61" fill="none" stroke={color||'currentColor'} strokeWidth="12"/>}
  </g>;
  if(style==='copperplate' && text==='B. K. Butler')return <Byline transform={transform(159,23)} color={color}/>;
  return <text x={x} y={y+size*.339} fontSize={size} className={style==='heavy'?'hp-heavy':'driver-credit'} fill={color}
    textLength={w} lengthAdjust={style==='city'?'spacing':'spacingAndGlyphs'}>{text}</text>;
}

function Byline({transform,color}:{transform:string;color?:string}){
  // Engraver's capitals for the production credit. The thin upstrokes
  // and a wide diagonal cut on K keep the two initials distinct.
  const bowl='M4 13C-6 7 19-4 22 4C24 7 18 11 11 11C24 9 20 21 9 21C4 21 8 15 11 16M2 10C0 16 8 13 8 9';
  const stem='M1.5 21C8.7 24 11.6 3.2 19 2C14 3.4 12.1 22.8 3 22C-.4 22 0 17 2 17C3.9 17 3.4 20 1.5 21Z';
  return <g transform={transform} data-legend="B. K. Butler" stroke={color||'currentColor'} fill={color}
    strokeLinecap="round" strokeLinejoin="round" strokeWidth=".73">
    {[0,68].map(a=><g key={a} transform={'translate('+a+' 0)'}>
      <path d={bowl} fill="none"/><path d={stem}/>
      <path d="M19 2.4C23 5 17 10 13.5 11C20 11 15 19 11 21C18 20 24 11 15 11C23 10 25 3 19 2.4Z"/>
    </g>)}
    <circle cx="23.5" cy="20.7" r="1.24"/><circle cx="59" cy="20.7" r="1.24"/>
    <path d={stem} transform="translate(32 0)"/>
    <path d="M36 13C26 12 38 1 50 2M42 12C51 11 55 2 58 2.1M55 5.2C57 4 56 1.9 58 2.1C61 2.7 58 6.4 56 6M44 11Q49 11 48 17C47 24 54 21 55 17"
      strokeWidth=".99" fill="none"/>
    <path d="M44 11C51 10 51 18 50 21C46 20 50 15 44 11ZM44 12C51 10 52 4 58 2C54 6 50 11 44 12Z"/>
    <g transform="translate(96 0) skewX(-26)">
      <path d="M.2 14Q4.8 6.4 6 11.6V19Q6 21 11 16.4V11L13 10V19Q14 23 20 15V6L22 5V19Q24 23 31 15V10Q31 3 34 2Q40 1 35 11L33 13V19Q35 23 42 17C42 5 54 9 48 14L44 16Q44 24 55 13.4Q55 9 53 11Q52 13 57.4 11Q62 8 61 12Q61 15 64 12M56 12Q56 17 55 20M16 10H26" fill="none" strokeWidth="1.08"/>
      <path d="M4 13V19Q4 22 7 21Q5 20 6 12Z M11 11V19Q11 22 15 21Q12 21 13 11Z M20 6V19Q20 22 24 21Q22 21 22 5Z M31 10V19Q31 22 35 21Q33 20 33 6Z M44 11Q39 19 44 21Q43 17 46 10Z M55 12L53 21H56L58 11Z"/>
    </g>
  </g>;
}

function Scale({c}:{c:Control}){
  const gap=c.w*.224;
  const start=c.w*.572, end=c.w*.664;
  const y=c.y+c.w*.081;
  const figure=(text:string,x:number,cy:number,w:number)=>
    <Word label={{text,x,y:cy,width:w,size:c.w*.129,style:'wide'}}/>;
  return <g data-scale="fixed" data-axis={c.key} transform={'translate('+c.x+' '+y+')'}>
    {[-4,-3,-2,-1,1,2,3,4].map(t=>
      <path key={t} d={'M0 '+(-start)+'V'+(-end)} transform={'rotate('+(c.arc??300)*t/10+')'}
        stroke="currentColor" strokeWidth={c.w*.0278}/>)}
    {figure('5',0,-c.w*.672,c.w*.161)}
    {figure('0',-gap*1.52,c.w*.639,c.w*.16)}
    {figure('10',gap*1.52,c.w*.639,c.w*.309)}
  </g>;
}

export function TubeDriver({page,prefix,fail}:{page:Page;prefix:string;fail():void}) {
  const sheen=prefix+'roll';
  const print='url(#'+prefix+'ink)';
  return <>
    <defs>
      <pattern id={prefix+'ink'} patternUnits="userSpaceOnUse" width="396" height="396">
        <rect width="396" height="396" fill={page.ink}/>
        <rect width="396" height="396" fill={'url(#'+prefix+'paint)'} opacity=".057"/>
      </pattern>
      <linearGradient id={sheen} x1="0%" y1="0%" x2="0%" y2="100%">
        <stop stopColor="#f7e3c6" stopOpacity=".05"/>
        <stop offset=".018" stopColor="#fff8e9" stopOpacity=".47"/>
        <stop offset=".054" stopColor="#fff8e9" stopOpacity="0"/>
        <stop offset=".934" stopColor="#fff8e9" stopOpacity="0"/>
        <stop offset=".964" stopColor="#fff8e9" stopOpacity=".15"/>
        <stop offset=".999" stopColor="#fff8e9" stopOpacity="0"/>
      </linearGradient>
    </defs>
    <FittingLayer data-layer="case" source="driver-sides" width="1080" height="1860" onError={fail}/>
    <SurfaceLayer data-layer="finish" href="/factory/hardware/stock/driver-enamel.webp" width="1080" height="1860" onError={fail}/>
    <rect data-layer="reflection" x="23.3" y="12" width="1033.4" height="1835" fill={'url(#'+sheen+')'}/>
    <g data-layer="rules">{page.lines.map(({path,width,color,fill},i)=>
      <path key={i} d={path} fill={fill||'none'} stroke={color||page.ink} strokeWidth={width}/>)}</g>
    <g data-layer="scales" fill={page.ink}>{page.controls.filter(c=>c.type==='dial')
      .map(c=><Scale key={c.key} c={c}/>)}</g>
    <g data-layer="print" fill={print}>{page.print.map((label,i)=><Word key={i} label={label}/>)}</g>
  </>;
}
