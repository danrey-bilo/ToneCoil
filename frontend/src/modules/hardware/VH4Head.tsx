import { FittingLayer } from './FittingLayer';
import { SurfaceLayer } from './SurfaceLayer';
import './vh4.css';

// A fixed rear cavity, cut edges, folded front and raised nickel badge.
// The two dark screws pass through recesses in the script.
export function VH4Head({fail}:{fail():void}){
  return <>
    <FittingLayer data-layer="feet" x="70" y="699" width="1460" height="59" source="vh-feet" onError={fail}/>
    <SurfaceLayer data-layer="valve-bay" x="70" y="116" width="1460" height="284" href="/factory/hardware/stock/vh-tubes.webp" onError={fail}/>
    <SurfaceLayer data-layer="mesh-cast" x="70" y="116" width="1460" height="284" href="/factory/hardware/stock/vh-return.webp" onError={fail}/>
    <image data-layer="vent" x="70" y="116" width="1460" height="284" href="/factory/hardware/stock/vh-vent.webp" onError={fail}/>
    <image data-layer="badge-shadow" x="482" y="117" width="636" height="208" href="/factory/hardware/stock/vh-mount.webp" onError={fail}/>
    <image data-layer="badge" x="482" y="117" width="636" height="208" href="/factory/hardware/stock/vh-badge.webp" onError={fail}/>
    <SurfaceLayer data-layer="metal" x="70" y="400" width="1460" height="268" href="/factory/hardware/stock/vh-metal.webp" onError={fail}/>
    <SurfaceLayer data-layer="recess" x="70" y="116" width="1460" height="552" href="/factory/hardware/stock/vh-shade.webp" onError={fail}/>
    <SurfaceLayer data-layer="enclosure" x="0" y="48" width="1600" height="675" href="/factory/hardware/stock/vh-frame.webp" onError={fail}/>
    <FittingLayer data-layer="corners" x="0" y="46" width="1600" height="680" source="vh-corners" onError={fail}/>
    <image data-layer="handle-shadow" x="464" y="50" width="672" height="25" href="/factory/hardware/stock/vh-seat.webp" onError={fail}/>
    <image data-layer="handle" x="575" y="0" width="450" height="69" href="/factory/hardware/stock/vh-strap.webp" onError={fail}/>
    <image data-layer="buckle" x="466" y="22" width="668" height="38" href="/factory/hardware/stock/vh-shoes.webp" onError={fail}/>
    <g data-layer="screws">
      {[621,908].map((x,i)=><svg key={x} x={x-9} y="218" width="18" height="18"
        viewBox={i+' 1 1 1'} overflow="hidden">
        <image href="/factory/hardware/parts/phillips.webp" width="2" height="2" onError={fail}/>
      </svg>)}
    </g>
    <text className="vh-trademark" data-layer="badge-ink" x="1098" y="264" fontSize="16" fill="#e1e2e4">®</text>
    <g data-layer="model" transform="translate(1342 606) skewX(-12)" fill="none" stroke="#28282a"
      strokeWidth="4.3" strokeLinecap="round" strokeLinejoin="round">
      <path d="M1 12Q8 5 13 4Q10 19 14 35Q24 19 47 0M51 3Q40 18 35 33M72 2Q59 20 57 34M32 21Q54 15 73 17M98 3L79 22L113 20M108 4Q98 18 97 35"/>
      <path d="M76 22L99 19M39 16L61 15M10 6Q14 2 17 2" strokeWidth="1.45"/>
    </g>
  </>;
}
