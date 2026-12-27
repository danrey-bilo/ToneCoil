import { FittingLayer } from './FittingLayer';
import { SurfaceLayer } from './SurfaceLayer';
import './powerball.css';

// The mesh is opaque in front of the glass. Only the two light passes
// change when the rocker crosses neutral. Never brighten the entire grille.
export function PowerballHead({lit,fail}:{lit:boolean;fail():void}){
  return <>
    <FittingLayer data-layer="feet" x="70" y="598" width="1460" height="38" source="pb-feet" onError={fail}/>
    <SurfaceLayer data-layer="valve-bay" x="70" y="96" width="1460" height="222" href="/factory/hardware/stock/pb-valves.webp" onError={fail}/>
    <SurfaceLayer data-layer="valves" className="hp-powerball-glass" data-lit={lit} x="70" y="96" width="1460" height="222" href="/factory/hardware/stock/pb-heaters.webp" onError={fail}/>
    <image data-layer="vent" x="70" y="96" width="1460" height="222" href="/factory/hardware/stock/pb-wire.webp" onError={fail}/>
    <image data-layer="pb-spill" className="hp-powerball-spill" data-lit={lit} x="370" y="118" width="860" height="197" href="/factory/hardware/stock/pb-spill.webp" onError={fail}/>
    <image data-layer="badge-shadow" x="549" y="104" width="502" height="211" href="/factory/hardware/stock/pb-mount.webp" onError={fail}/>
    <image data-layer="badge" x="549" y="104" width="502" height="211" href="/factory/hardware/stock/pb-badge.webp" onError={fail}/>
    <SurfaceLayer data-layer="metal" x="70" y="318" width="1460" height="242" href="/factory/hardware/stock/pb-metal.webp" onError={fail}/>
    <SurfaceLayer data-layer="recess" x="70" y="96" width="1460" height="464" href="/factory/hardware/stock/pb-shade.webp" onError={fail}/>
    <SurfaceLayer data-layer="enclosure" x="0" y="43" width="1600" height="568" href="/factory/hardware/stock/pb-frame.webp" onError={fail}/>
    <FittingLayer data-layer="corners" x="0" y="39" width="1600" height="576" source="pb-corners" onError={fail}/>
    <image data-layer="handle-shadow" x="464" y="43" width="672" height="21" href="/factory/hardware/stock/pb-seat.webp" onError={fail}/>
    <image data-layer="handle" x="575" y="0" width="450" height="58" href="/factory/hardware/stock/pb-strap.webp" onError={fail}/>
    <image data-layer="buckle" x="466" y="24" width="668" height="31" href="/factory/hardware/stock/pb-shoes.webp" onError={fail}/>
    <g data-layer="handle-screws">
      {[530,1070].map((x,i)=><svg key={x} x={x-16} y="32.3" width="32" height="19"
        viewBox={i+' 1 1 1'} preserveAspectRatio="none" overflow="hidden">
        <image href="/factory/hardware/parts/phillips.webp" width="2" height="2" onError={fail}/>
      </svg>)}
    </g>
    <g data-layer="marks" stroke="currentColor" fill="none">
      <g transform="translate(144 391)" strokeWidth="1.45">
        <circle r="23"/><path d="M0-33V-21M0 21V32M-15-11H15M-15 11H15M-10-11V-16H10V-11M-8 11V16H8V11"/>
      </g>
      <g transform="translate(1335 436)" strokeWidth="1.38">
        <path d="M-25-49V24Q-25 34-18 40V58H18V40Q25 34 25 24V-49Z"/>
        <path d="M-25-49V-56Q-25-69 0-69T25-56V-49ZM-18 38H18V58H-18Z" fill="currentColor"/>
        <path d="M-13 58V70H-10V58M-5 58V74H-2V58M3 58V74H6V58M11 58V70H14V58"/>
      </g>
    </g>
  </>;
}
