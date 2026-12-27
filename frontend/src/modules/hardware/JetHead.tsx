import { FittingLayer } from './FittingLayer';
import { SurfaceLayer } from './SurfaceLayer';
import './jet.css';

// Each arc is set by optical advance. The angles and the slightly
// asymmetric relief of the numerals are part of the blue 333 casting.
function Arc({top=false}:{top?:boolean}){
  const label=top?'JET★CITY':'AMPLIFICATION';
  const widths=top?[15,16,17,25,18,8,17,18]:[15,18,13,12,6,12,6,14,15,12,6,15,15];
  const span=top?1.32:1.97;
  const total=widths.reduce((sum,w)=>sum+w,0);
  let u=0;
  return <g aria-label={label} className="hp-heavy">
    {[...label].map((c,i)=>{
      const w=widths[i],a=((u+w*.5)/total-.5)*span*180/Math.PI;
      u+=w;
      return <g key={i} transform={'rotate('+(top?a:-a)+') translate(0 '+(top?-112:112)+')'}>
        {c==='★'?<path d="M0-12 3-4 12-4 5 1 7 10 0 5-7 10-5 1-12-4-3-4Z"/>:
          <text y={top?8:7.8} fontSize={top?27:23.6} textLength={w*(top?1.035:1.214)}
            lengthAdjust="spacingAndGlyphs">{c}</text>}
      </g>;
    })}
  </g>;
}

function Stamp({prefix}:{prefix:string}){
  // Ink and the short return under the numeral share a contour. The three
  // strokes are intentionally unequal on the original pressed roundel.
  const strokes=[
    'M-34-50Q-14-63 7-63C51-63 56-23 20-7C47 2 28 56-50 52L-49 30C-19 33 0 23 0 11C0 3-10 2-27 4L-22-20C-2-17 9-26 8-32C7-41-8-43-25-32Z',
    'M-96-34C-65-51-39-43-38-25C-37-15-44-7-55-3C-31 6-53 49-108 43L-108 27C-84 29-72 23-72 13Q-72 6-91 8L-87-9C-75-7-63-11-63-17Q-63-27-89-17Z',
    'M47-33C77-49 103-44 103-24Q103-9 85-3C106 5 88 48 34 44L35 26C55 29 69 22 69 14Q69 6 49 9L53-9C65-7 78-11 78-17Q78-27 54-17Z'
  ];
  return <g strokeLinejoin="round">
    {strokes.map((d,i)=><g key={i}>
      <path d={d} transform={i?'translate(3 5.2)':'translate(2 10.1)'} fill={'url(#'+prefix+'return)'} stroke="#101013" strokeWidth="2.7"/>
      <path d={d} fill="#f3f1e8" stroke="#111113" strokeWidth={i?2.45:3.1}/>
    </g>)}
  </g>;
}

function Screw({x,y,cell,d}:{x:number;y:number;cell:number;d:number}){
  const edge=d*1.77;
  return <svg x={x-edge/2} y={y-edge/2} width={edge} height={edge}
    viewBox={cell%2+' '+Math.floor(cell/2)+' 1 1'} overflow="hidden">
    <image href="/factory/hardware/parts/phillips.webp" width="2" height="2"/>
  </svg>;
}

export function JetHead({prefix,fail}:{prefix:string;fail():void}){
  return <>
    <defs>
      <radialGradient id={prefix+'badge'} cx=".34" cy=".21" r=".82">
        <stop stopColor="#29292b"/><stop offset=".76" stopColor="#101013"/><stop offset="1" stopColor="#19181a"/>
      </radialGradient>
      <linearGradient id={prefix+'return'} x1=".15" y1=".59" x2=".962" y2=".775">
        <stop stopColor="#0d0e10"/><stop offset=".44" stopColor="#1f2021"/>
        <stop offset=".73" stopColor="#141416"/><stop offset="1" stopColor="#09090b"/>
      </linearGradient>
      <linearGradient id={prefix+'glaze'} x1=".16" y1=".23" x2=".77" y2=".93">
        <stop stopColor="#d7ddff" stopOpacity=".058"/><stop offset=".41" stopColor="#e9eaff" stopOpacity=".008"/>
        <stop offset=".64" stopColor="#101022" stopOpacity=".012"/><stop offset="1" stopColor="#181021" stopOpacity=".08"/>
      </linearGradient>
      <radialGradient id={prefix+'seat'}>
        <stop offset=".86" stopColor="#030207" stopOpacity=".94"/>
        <stop offset=".935" stopColor="#010205" stopOpacity=".66"/>
        <stop offset="1" stopColor="#010203" stopOpacity="0"/>
      </radialGradient>
    </defs>
    <image data-layer="feet" x="54" y="613" width="1492" height="27" href="/factory/hardware/stock/jc-feet.webp" onError={fail}/>
    <image data-layer="metal" x="54" y="418" width="1492" height="163" href="/factory/hardware/stock/jc-metal.webp" onError={fail}/>
    <SurfaceLayer data-layer="finish" x="54" y="95" width="1492" height="325" href="/factory/hardware/stock/jc-vinyl.webp" onError={fail}/>
    <image data-layer="piping" x="54" y="247" width="1492" height="25" href="/factory/hardware/stock/jc-cord.webp" onError={fail}/>
    <SurfaceLayer data-layer="recess" x="55" y="94" width="1490" height="486" href="/factory/hardware/stock/jc-shade.webp" onError={fail}/>
    <SurfaceLayer data-layer="enclosure" x="0" y="46" width="1600" height="578" href="/factory/hardware/stock/jc-frame.webp" onError={fail}/>
    <FittingLayer data-layer="corners" x="0" y="43" width="1600" height="584" source="jc-corners" onError={fail}/>
    <g data-layer="screws" className="jc-oxide">
      {[[45,88],[1555,88],[45,582],[1555,582]].map(([x,y],i)=><Screw key={i} x={x} y={y} cell={i} d={18.2}/>)}
    </g>
    <image data-layer="handle-shadow" x="465" y="47" width="670" height="31" href="/factory/hardware/stock/jc-seat.webp" onError={fail}/>
    <image data-layer="handle" x="584" y="0" width="432" height="55" href="/factory/hardware/stock/jc-strap.webp" onError={fail}/>
    <image data-layer="buckle" x="488" y="25" width="624" height="30" href="/factory/hardware/stock/jc-shoes.webp" onError={fail}/>
    <g data-layer="badge-shadow" transform="translate(802 261)">
      <circle r="144" fill={'url(#'+prefix+'seat)'}/>
      <circle r="134" cy="-2" fill="#060608"/>
    </g>
    <g data-layer="shield" transform="translate(800 255)">
      <circle r="133" fill={'url(#'+prefix+'badge)'} stroke="#0a0909" strokeWidth="2"/>
      <circle r="129.6" fill="none" stroke="#eae7df" strokeWidth="4.3"/>
      <circle r="98.2" fill="#e7e5df" stroke="#030304" strokeWidth="1.5"/>
      <circle r="93.8" fill="none" stroke="#0c0b0c" strokeWidth="3.5"/>
    </g>
    <g data-layer="badge-ink" transform="translate(800 255)" fill="#eeebe2">
      <Arc top/><Arc/><Stamp prefix={prefix}/>
      <circle r="130.4" fill={'url(#'+prefix+'glaze)'}/>
      <circle r="130.4" fill={'url(#'+prefix+'paint)'} opacity=".118"/>
      <circle r="130.4" fill={'url(#'+prefix+'brush)'} opacity=".043"/>
    </g>
    <g data-layer="screws" className="jc-oxide">
      <Screw x={693} y={223} cell={3} d={12.8}/><Screw x={907} y={287} cell={0} d={12.8}/>
    </g>
  </>;
}
