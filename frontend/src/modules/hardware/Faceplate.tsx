import { memo, useId, type ReactNode } from 'react';
import { type Control, type Design, type Page, type Hinge } from './design';
import { Housing } from './Housing';
import { hasPedalCase, PedalCase } from './MetalPedals';
import { CompactCasting, CompactTread, hasCompactCasting } from './CompactHardware';
import { TubeDriver } from './TubeDriver';
import { JVMHead } from './JVMHead';
import { JazzHead } from './JazzHead';
import { hasStudy, StudyHead } from './StudyHead';
import { MarkIICHead } from './MarkIICHead';
import { VH4Head } from './VH4Head';
import { PowerballHead } from './PowerballHead';
import { JetHead } from './JetHead';
import { HiHead, HiInk, HiSocket } from './HiHead';
import { V3MHead } from './V3MHead';
import { PeaveyHead } from './PeaveyHead';
import { Shimmer } from './Shimmer';
import { UltimateOctave } from './UltimateOctave';
import { SonicHead } from './SonicHead';
import { SonicScript } from './SonicBadges';
import { finishes } from './materials';

function Definitions({ page, prefix }: { page: Page; prefix: string }) {
  const metals = new Set(page.plates.map(p => p.metal));
  return <defs>
    {Array.from(metals, metal => <linearGradient key={metal} id={prefix + metal} x1="0%" x2="100%" y1="0" y2="4%">
      {finishes[metal].colors.map((color,i) => <stop key={i} offset={[0,.041,.217,.59,.79,1][i]} stopColor={color}/>)}
    </linearGradient>)}
    {(['brush','paint'] as const).map(stock => <pattern key={stock} id={prefix + stock} patternUnits="userSpaceOnUse"
      width={stock === 'brush' ? 350 : 396} height={stock === 'brush' ? 290 : 396}
      viewBox="0 0 512 512" preserveAspectRatio="none">
      <image href={'/factory/hardware/stock/' + stock + '.webp'} width="512" height="512"/>
    </pattern>)}
    <linearGradient id={prefix+'lip'} x1="0" y1="0" x2="0" y2="1">
      <stop stopColor="#000" stopOpacity=".73"/><stop offset=".022" stopColor="#000" stopOpacity=".31"/>
      <stop offset=".071" stopColor="#000" stopOpacity=".11"/><stop offset=".19" stopColor="#fff" stopOpacity=".014"/>
      <stop offset=".58" stopColor="#fff" stopOpacity=".003"/><stop offset=".94" stopColor="#000" stopOpacity=".095"/>
      <stop offset=".985" stopColor="#000" stopOpacity=".22"/><stop offset="1" stopColor="#fff8d9" stopOpacity=".3"/>
    </linearGradient>
    <linearGradient id={prefix+'edge'} x1="0" y1="0" x2=".28" y2="1">
      <stop stopColor="#020203"/><stop offset=".19" stopColor="#19181a"/><stop offset=".54" stopColor="#847b70"/>
      <stop offset=".57" stopColor="#332d29"/><stop offset=".94" stopColor="#0d0b09"/><stop offset="1" stopColor="#a19a91"/>
    </linearGradient>
    <radialGradient id={prefix+'bolt'} cx=".26" cy=".21" r=".82">
      <stop stopColor="#fff"/><stop offset=".13" stopColor="#e9ddc9"/><stop offset=".41" stopColor="#988978"/>
      <stop offset=".74" stopColor="#4a423b"/><stop offset=".86" stopColor="#2b2626"/><stop offset=".93" stopColor="#ada499"/>
      <stop offset="1" stopColor="#383127"/>
    </radialGradient>
    <radialGradient id={prefix+'contact'}>
      <stop offset=".47" stopColor="#080502" stopOpacity=".91"/>
      <stop offset=".72" stopColor="#080502" stopOpacity=".52"/>
      <stop offset="1" stopColor="#080502" stopOpacity="0"/>
    </radialGradient>
    {page.lines.some(line=>line.color==='pinstripe') &&
      <linearGradient id={prefix+'pinstripe'} x1=".071" y1="0" x2=".222" y2="1">
        <stop stopColor="#5a4f3e"/><stop offset=".057" stopColor="#9b896f"/>
        <stop offset=".189" stopColor="#e9dcc0"/><stop offset=".382" stopColor="#cdbda0"/>
        <stop offset=".505" stopColor="#9e8a6e"/><stop offset=".574" stopColor="#d7c19a"/>
        <stop offset=".758" stopColor="#dfcfac"/><stop offset=".933" stopColor="#e1ceb0"/>
        <stop offset="1" stopColor="#bbac92"/>
      </linearGradient>}
    <filter id={prefix+'light-mark'} colorInterpolationFilters="sRGB" x="0%" y="0%" width="100%" height="100%">
      <feColorMatrix type="matrix" values="0 0 0 0 .99 0 0 0 0 .96 0 0 0 0 .9 .36 1.37 .17 0 -.63"/>
    </filter>
    <filter id={prefix+'dark-mark'} colorInterpolationFilters="sRGB" x="0%" y="0%" width="100%" height="100%">
      <feColorMatrix type="matrix" values="0 0 0 0 .09 0 0 0 0 .066 0 0 0 0 .042 -.51 -1.53 -.22 0 1.46"/>
    </filter>
    <filter id={prefix+'etched-mark'} colorInterpolationFilters="sRGB" x="0%" y="0%" width="100%" height="100%">
      <feColorMatrix type="matrix" values="0 0 0 0 .09 0 0 0 0 .066 0 0 0 0 .042 -.81 -2.54 -.35 0 1.76"/>
    </filter>
    <filter id={prefix+'carbon-mark'} colorInterpolationFilters="sRGB" x="0%" y="0%" width="100%" height="100%">
      <feColorMatrix type="matrix" values="0 0 0 0 .038 0 0 0 0 .032 0 0 0 0 .028 -1.64 0 0 0 1.26"/>
    </filter>
    <filter id={prefix+'orange-mark'} colorInterpolationFilters="sRGB" x="0%" y="0%" width="100%" height="100%">
      <feColorMatrix type="matrix" values="0 0 0 0 1 0 0 0 0 .52 0 0 0 0 .123 1.77 0 0 0 -.49"/>
    </filter>
    <filter id={prefix+'yellow-mark'} colorInterpolationFilters="sRGB" x="0%" y="0%" width="100%" height="100%">
      <feColorMatrix type="matrix" values="0 0 0 0 1 0 0 0 0 .8 0 0 0 0 .03 1.53 0 0 0 -.37"/>
    </filter>
  </defs>;
}

const point = (angle:number,r:number) => {
  const a=angle*Math.PI/180;
  return [r*Math.sin(a),-r*Math.cos(a)];
};

function Scale({ control: { x, y, arc = 270, datum = 0, scale } }: { control: Control }) {
  if (!scale) return null;
  const { radius: r, steps, from = 0, size, every = 1, ends, bold, arcOnly } = scale;
  const parts: ReactNode[] = [];
  if (arcOnly) {
    parts.push(<path key="ring" d={'M'+point(datum-arc/2,r)+'A'+r+' '+r+' 0 '+(arc>180?'1':'0')+' 1 '+point(datum+arc/2,r)}
      fill="none" stroke="currentColor" strokeWidth={scale.length ?? Math.max(1.3, r*.029)} strokeLinecap="round"/>);
  }
  for (let i=0; steps>0 && i<=steps; i++) {
    const angle=datum+(i/steps-.5)*arc;
    const major=i===0||i===steps||i*2===steps;
    const digit=ends ? i===0 ? ends[0] : i===steps ? ends[1] : undefined : String(from+i);
    const length=arcOnly?0:scale.length ?? r*(major?.13:.085);
    if (length>0 && !(scale.omitEnds && (i===0||i===steps))) {
      const [x1,y1]=point(angle,r);
      const [x2,y2]=point(angle,r+length*(major?1.09:1));
      parts.push(<line key={'t'+i} x1={x1} x2={x2} y1={y1} y2={y2}
        stroke="currentColor" strokeWidth={Math.max(1.05,r*(major?.04:.032))}/>);
    }
    if (size && digit !== undefined && (i%every===0 || i===steps)) {
      const [tx,ty]=point(angle,r+length+size*(length?1.01:.64));
      parts.push(<text key={'n'+i} x={tx} y={ty+size*.338} fontSize={size}
        className={bold?'hp-heavy':undefined}>{digit}</text>);
    }
  }
  return <g transform={'translate('+x+' '+y+')'} data-scale="fixed">{parts}</g>;
}

function Fixture({ fixture: { type, x, y, d }, prefix, carvin }: { fixture: Page['fittings'][number]; prefix: string; carvin?:number }) {
  const url = (key:string) => 'url(#'+prefix+key+')';
  if (carvin!==undefined && type==='jack') {
    // Change the nut angle, never the light direction or its cast shadow.
    const cell=y<764?1:[4,0,7,2,6,5][carvin]??8;
    const size=d*384/228;
    return <svg x={x-size/2} y={y-size/2} width={size} height={size} data-layer="sockets"
      viewBox={cell%3+' '+Math.floor(cell/3)+' 1 1'} overflow="hidden">
      <image href="/factory/hardware/parts/v3-socket.webp" width="3" height="3"/>
    </svg>;
  }
  if (type==='jack' || type==='iec' || type==='din') {
    const size = d * (type==='jack' ? 1.68 : type==='iec' ? 1.92 : 384/232);
    const file = type==='jack' ? '/factory/tweed-custom/hardware/jack.webp'
      : '/factory/hardware/parts/'+(type==='iec'?'mains':'din5')+'.webp';
    return <image x={x-size/2} y={y-size/2} width={size} height={size}
      data-layer={type==='jack'?'sockets':type} href={file}/>;
  }
  if (type==='screw') {
    // Readdress a cast on the sheet rather than rotating a baked reflection.
    const cell=carvin===undefined?Math.abs(Math.round(x*13+y*7))%4:(x<1176?1:3);
    const size=d*384/220;
    return <svg x={x-size/2} y={y-size/2} width={size} height={size} data-layer="screws"
      viewBox={cell%2+' '+Math.floor(cell/2)+' 1 1'} overflow="hidden">
      <image href={carvin===undefined?'/factory/hardware/parts/phillips.webp':'/factory/hardware/parts/pv-screw.webp'} width="2" height="2"/>
    </svg>;
  }
  return <g transform={'translate('+x+' '+y+') scale('+d/100+')'}>
    <ellipse cx="9" cy="12" rx="72" ry="76" fill={url('contact')}/>
    <circle r="50" fill={url('edge')} stroke="#100f10" strokeWidth="3"/>
    <circle r="45" fill={url('bolt')}/>
    {type==='nut' && <circle r="24" fill="#141214" stroke="#eee1c5" strokeWidth="2"/>}
  </g>;
}

type FaceProps = { valveSet?:number; embedded?:boolean; powered?:boolean; design: Design; page: Page; art: string; fail(): void };

export const Faceplate = memo(function Faceplate({ valveSet, embedded, design, page, art, powered, fail }: FaceProps) {
  const prefix='hp'+useId().replace(/[^a-zA-Z0-9]/g,'')+'-';
  const url=(key:string) => 'url(#'+prefix+key+')';
  const { width, height }=design;
  const { crop, plates, ink, hinge, cleanRail, shellWidth=width }=page;
  const [baseX,baseY,baseW,baseH]=page.shellBounds??[0,0,shellWidth,height];
  const still = hinge?partition(page,hinge,false):page;
  const moving = hinge?partition(page,hinge,true):undefined;
  // Cut out the old controls *under* the faceplate. Hiding a print or light in
  // the source inspector can never reveal the old, photographed moving part.
  const outside=plates.filter(({bounds:[x,y,w,h]},i)=>!plates.some(({bounds:[l,t,a,b]},j)=>
    i!==j && l<=x && t<=y && l+a>=x+w && t+b>=y+h && (a>w||b>h)));
  const tailEnd=design.slug==='mark-iii' && crop[1]>0 ? 'M73 615H139V652H73Z' : '';
  const cutouts=tailEnd+outside.map(({bounds:[x,y,w,h],radius})=>{
    const r=Math.max(0,Math.min(w/2-1,h/2-1,radius));
    return 'M'+(x+r+1)+' '+(y+1)+'h'+(w-r*2-2)+'q'+r+' 0 '+r+' '+r+'v'+(h-r*2-2)+
      'q0 '+r+' '+(-r)+' '+r+'h'+(2+r*2-w)+'q'+(-r)+' 0 '+(-r)+' '+(-r)+'v'+(2+2*r-h)+'q0 '+(-r)+' '+r+' '+(-r)+'Z';
  }).join('');
  return <><svg className="hp-face" viewBox={crop.join(' ')} aria-hidden="true" color={ink} data-drawing={design.slug}>
    <Definitions page={page} prefix={prefix}/>
    <clipPath id={prefix+'shell'}><path clipRule="evenodd" d={'M0 0H'+width+'V'+height+'H0Z'+cutouts}/></clipPath>
    {page.shellStrip && <defs>
      <clipPath id={prefix+'outside'}><path clipRule="evenodd"
        d={'M0 0H'+width+'V'+height+'H0Z'+page.shellStrip.shape}/></clipPath>
      <clipPath id={prefix+'inside'}><path d={page.shellStrip.shape}/></clipPath>
    </defs>}
    {hasPedalCase(design.slug) ? <PedalCase slug={design.slug} fail={fail}/> :
     design.slug==='tube-driver' ? <TubeDriver page={page} prefix={prefix} fail={fail}/> :
     design.slug==='jazz-combo' ? <JazzHead embedded={embedded} fail={fail}/> :
     hasStudy(design.slug) ? <StudyHead slug={design.slug} valveSet={valveSet} offset={design.pages.length>1 && crop[1]>=height/2 ? height/2 : 0} powered={!!powered} fail={fail}/> :
     design.slug==='mark-iic-plus' ? <MarkIICHead rear={crop[1]>=960} powered={!!powered} fail={fail}/> :
     design.slug==='vh4' ? <VH4Head fail={fail}/> :
     design.slug==='powerball' ? <PowerballHead lit={!!powered} fail={fail}/> :
     design.slug==='jca100h' ? <JetHead prefix={prefix} fail={fail}/> :
     design.slug==='hiamp' ? <HiHead prefix={prefix} fail={fail}/> :
     design.slug==='v3m' ? <V3MHead prefix={prefix} crop={crop} fail={fail}/> :
     design.slug==='sj50' ? <PeaveyHead prefix={prefix} crop={crop} fail={fail}/> :
     design.slug==='jvm410hjs' ? <JVMHead prefix={prefix} crop={crop} fail={fail}/> :
     design.slug==='shimmer' ? <Shimmer page={page} prefix={prefix} fail={fail}/> :
     design.slug==='ultimate-octave' ? <UltimateOctave page={page} prefix={prefix} fail={fail}/> :
     hasCompactCasting(design.slug) ? <CompactCasting slug={design.slug} page={page} fail={fail}/> :
     design.slug==='super-sonic' ? <SonicHead prefix={prefix} crop={crop} art={art} fail={fail}/> :
    <g data-layer="enclosure" clipPath={url('shell')}>
      <Housing id={prefix+'areas'} slug={design.slug+(crop[1]?'-rear':'')} crop={crop}>
        <image href={art} x={baseX} y={baseY} width={baseW} height={baseH} preserveAspectRatio="none"
          clipPath={page.shellStrip?url('outside'):undefined} onError={fail}/>
        {page.shellStrip && <image href={art} x={baseX+page.shellStrip.offset} y={baseY} width={baseW}
          height={baseH} preserveAspectRatio="none" clipPath={url('inside')}/>}
      </Housing>
      {cleanRail && <g>
        <defs>
          <filter id={prefix+'falloff'} x="-50%" y="-50%" width="200%" height="200%">
            <feGaussianBlur stdDeviation={cleanRail.feather}/>
          </filter>
          <mask id={prefix+'rail'}>
            <rect x={cleanRail.target[0]+5} y={cleanRail.target[1]+6}
              width={cleanRail.target[2]-10} height={cleanRail.target[3]-10} rx="8"
              fill="white" filter={url('falloff')}/>
          </mask>
        </defs>
        <g mask={url('rail')}>
          <svg x={cleanRail.target[0]} y={cleanRail.target[1]} width={cleanRail.target[2]} height={cleanRail.target[3]}
            viewBox={cleanRail.source.join(' ')} overflow="hidden" preserveAspectRatio="none">
            <image href={art} width={width} height={height} style={{filter:'brightness('+cleanRail.exposure+')'}}/>
          </svg>
        </g>
      </g>}
    </g>}
    {design.slug!=='tube-driver' && design.slug!=='ultimate-octave' && design.slug!=='shimmer' && <Artwork prefix={prefix} page={still} design={design} art={art}/>}
    {design.slug==='super-sonic' && <SonicScript/>}
    {hasStudy(design.slug) && <StudyHead slug={design.slug} valveSet={valveSet} offset={design.pages.length>1 && crop[1]>=height/2 ? height/2 : 0} top powered={!!powered} fail={fail}/>}
    {design.slug==='mark-iic-plus' && <MarkIICHead rear={crop[1]>=960} leads powered={!!powered} fail={fail}/>}
  </svg>
  {design.slug==='mark-iii' && crop[1]>0 && <MarkOutput prefix={prefix} art={art}/>}
  {moving && hasCompactCasting(design.slug) &&
    <CompactTread slug={design.slug} page={moving} fail={fail}>
      <Artwork prefix={prefix} page={moving} design={design} art={art}/>
    </CompactTread>}
  </>;
});

// The speaker pigtail and strain relief pass in front of the metalwork.
// A short straight section repeats below the bend on very tall screens.
// Keep the socket and the stationary housing on independent layers.
function MarkOutput({art,prefix}:{art:string;prefix:string}) {
  const plug=prefix+'speaker';
  const hanging=(id:string,x:number,y:number,w:number)=>{
    const part=prefix+id;
    const label=id==='mark-pair'?'speaker-lead':'power-cord';
    return <g data-layer={label}>
      <defs>
        <image id={part} x={x} y={y} width={w} height={1232-y}
          href={'/factory/hardware/stock/'+id+'.webp'}/>
        <pattern id={part+'-drop'} patternUnits="userSpaceOnUse" x={x} y="1084"
          viewBox={x+' 1084 '+w+' 132'} width={w} height="132" preserveAspectRatio="none">
          <use href={'#'+part}/>
        </pattern>
      </defs>
      <rect x={x} width={w} y="1084" height="4900" fill={'url(#'+part+'-drop)'}/>
      <use href={'#'+part} style={id==='mark-pair'?{filter:'drop-shadow(5px 7px 3.2px #000b)'}:undefined}/>
    </g>;
  };
  return <div className="hp-hanging" aria-hidden="true">
    <svg viewBox="0 416 1448 211" preserveAspectRatio="none" overflow="visible">
      <defs>
        <clipPath id={plug}><path d="M473 521Q471 508 481 503C490 480 513 479 526 495C541 513 537 550 516 562L515 591L516 594V622L514 625V655L510 660H481L476 654V622H475V592H476V549Q471 544 473 521Z"/></clipPath>
      </defs>
      {hanging('mark-mains',70,580,90)}
      {hanging('mark-pair',606,528,158)}
      <g data-layer="speaker-plug" style={{filter:'drop-shadow(4px 5px 3.1px #000b)'}}>
        <image href={art} width="1448" height="720" clipPath={'url(#'+plug+')'}
          transform="translate(785 482) rotate(34) scale(.92 .689) translate(-505 -519)"/>
      </g>
    </svg>
  </div>;
}

function partition(page:Page, {plate,print,lines,marks}:Hinge, moving:boolean):Page {
  const part=<T,>(items:T[],at:number)=>moving?items.slice(at):items.slice(0,at);
  return {...page, plates:part(page.plates,plate), print:part(page.print,print),
    lines:part(page.lines,lines), marks:part(page.marks,marks),
    controls:moving?[]:page.controls, fittings:moving?[]:page.fittings};
}

type ArtworkProps={design:Design; page:Page; prefix:string; art:string};

function Artwork({design,page,prefix,art}:ArtworkProps) {
  const { width,height }=design;
  const { plates,controls,ink }=page;
  const url=(key:string) => 'url(#'+prefix+key+')';
  return <>
    {plates.map(({ bounds:[x,y,w,h], metal, radius, edge, grain },i)=>{
      const shape={x,y,width:w,height:h,rx:radius};
      const { stock, relief }=finishes[metal];
      return <g key={i} data-material={metal}>
        <rect data-layer="metal" {...shape} fill={url(metal)}/>
        <rect data-layer="texture" {...shape} fill={url(stock)} opacity={grain*relief}/>
        {edge>0 && <rect data-layer="edge" {...shape} fill={url('lip')} stroke={url('edge')} strokeWidth={edge}/>}
      </g>;
    })}
    <g data-layer="marks">
      {page.marks.map(({ crop:source, place:[x,y,w,h],ink,outline },i)=>
        <svg key={i} x={x} y={y} width={w} height={h} viewBox={source.join(' ')} overflow="hidden"
          preserveAspectRatio="none" style={outline?{filter:'drop-shadow(3px 6px 6px #000b)'}:undefined}>
          {outline && <clipPath id={prefix+'mark-'+i}><path d={outline}/></clipPath>}
          <image href={art} width={width} height={height} clipPath={outline?url('mark-'+i):undefined}
            filter={ink==='raw'?undefined:url(ink+'-mark')}/>
        </svg>)}
    </g>
    <g data-layer="rules">{page.lines.map(({ path,width,color,fill },i)=>{
      if(color==='pinstripe')return <g key={i} fill="none" strokeWidth={width} strokeLinejoin="round">
        {/* The screen ink picks up the brushed and pebbled substrate.
            Pattern units stay in panel space, including on the corners. */}
        <path d={path} stroke={url('pinstripe')}/>
        <path d={path} stroke={url('paint')} opacity=".094"/>
        <path d={path} stroke={url('brush')} opacity=".079"/>
      </g>;
      return <path key={i} d={path} fill={fill||'none'} stroke={color||ink} strokeWidth={width} strokeLinejoin="round"/>;
    })}</g>
    <g data-layer="scales" fill={ink}>{controls.map((c,i)=>c.scale?<Scale control={c} key={i}/>:null)}</g>
    <g data-layer="print" fill={ink}>{design.slug==='hiamp' ? page.print.map((label,i)=><HiInk key={i} label={label}/>) : page.print.map(({ x,y,text,size,width,style,color },i)=>
      <text key={i} x={x} y={y+size*.339} fontSize={size} className={style?'hp-'+style:undefined}
        fill={color} textLength={width} lengthAdjust="spacingAndGlyphs">{text}</text>)}</g>
    <g data-layer="fasteners">{page.fittings.map((item,i)=>design.slug==='jazz-combo'?<HiSocket key={i} {...item} cell={i?5:1}/> : design.slug==='jca100h'||design.slug==='powerball'||design.slug==='vh4' ? <HiSocket key={i} {...item} cell={4}/> : design.slug==='hiamp' ?
      <HiSocket key={i} {...item} cell={[1,4,0,3][i]}/> : <Fixture key={i} fixture={item} prefix={prefix} carvin={design.slug==='v3m'?i:undefined}/>)}</g>
  </>;
}
