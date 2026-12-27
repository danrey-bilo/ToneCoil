import { SurfaceLayer } from './SurfaceLayer';
import { JazzTrim } from './JazzGrille';
import './jazz-head.css';

// Keep the enamel, its screened colour fields, the inlaid stripe and
// the edge shadow independent of the printing and of the moving parts.
export function JazzHead({fail,embedded}:{fail():void;embedded?:boolean}) {
  const panel={x:60,y:74,width:1480,height:168,onError:fail};
  return <>
    {!embedded&&<JazzTrim fail={fail}/>}
    <SurfaceLayer {...panel} data-layer="metal" href="/factory/hardware/stock/jz-face-metal.webp"/>
    <SurfaceLayer {...panel} data-layer="enamel" href="/factory/hardware/stock/jz-face-ink.webp"/>
    <path data-layer="pinstripe" d="M899 110V210 M1298 145H1519" stroke="#e5e8ed" strokeWidth="2.2"/>
    <g data-layer="badge" transform="translate(1309 163)" fill="#f3f5f8">
      <path transform="scale(.061 .058)" fill="none" stroke="#f3f5f8" strokeWidth="27"
        d="M14 354V14H589A102 102 0 0 1 589 218H201V278H702 M84 354V84H597V145H209A99 99 0 0 0 209 343H702"/>
      <text x="21" y="33.1" fontFamily="Arial,sans-serif" fontSize="12" fontWeight="600" textLength="44" lengthAdjust="spacingAndGlyphs">Roland</text>
    </g>
    <SurfaceLayer {...panel} data-layer="recess" href="/factory/hardware/stock/jz-face-shade.webp"/>
  </>;
}
