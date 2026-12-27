import { SurfaceLayer } from './SurfaceLayer';
import type { Box } from './design';
import { Housing } from './Housing';
import './jvm.css';

// The Photo edition has a clean 4000×1756 housing, before logos or print.
// Only the unmarked strip between the two rails changes height. The end
// caps, grain above the panel, handle and feet remain close to the source scale.
export function JVMHead({prefix, crop, fail}:{prefix:string;crop:Box;fail():void}) {
  const id=prefix+'shell-jvm';
  const strip=(y:number,h:number,start:number,extent=h)=>
    <svg x="0" y={y} width="1600" height={h} viewBox={'0 '+start+' 1600 '+extent}
      overflow="hidden" preserveAspectRatio="none"><use href={'#'+id}/></svg>;
  return <>
    <defs>
      <SurfaceLayer fitViewport id={id} width="1600" height="702" preserveAspectRatio="none"
        href="/factory/hardware/stock/jvm-shell.webp" onError={fail}/>
      <linearGradient id={prefix+'glaze'} x1="0" y1="0" x2="1" y2=".047">
        <stop stopColor="#2b1704" stopOpacity=".23"/>
        <stop offset=".103" stopColor="#542806" stopOpacity=".091"/>
        <stop offset=".45" stopColor="#fbe8c7" stopOpacity=".048"/>
        <stop offset=".737" stopColor="#ffedb4" stopOpacity=".165"/>
        <stop offset=".978" stopColor="#eed19c" stopOpacity=".053"/>
        <stop offset="1" stopColor="#311703" stopOpacity=".29"/>
      </linearGradient>
    </defs>
    <g data-layer="enclosure">
      <Housing id={prefix+'areas'} slug="jvm410hjs" crop={crop}>
        {strip(0,413,0,411)}
        {strip(411,143,409,181)}
        {strip(552,110,588,114)}
      </Housing>
    </g>
    <rect data-layer="reflection" x="80" y="397.95" width="1440" height="176.96"
      fill={'url(#'+prefix+'glaze)'}/>
    <g data-layer="marks">
      <image data-layer="shield" width="566" height="197.78" x="517" y="155"
        href="/factory/hardware/stock/jvm-script.webp" onError={fail}/>
      <image data-layer="signature" width="152" height="80.47" x="254" y="441.765"
        href="/factory/hardware/stock/jvm-badge.webp" onError={fail}/>
    </g>
    <g data-layer="fasteners">
      <image data-layer="jack" x="1406.5" y="456.25" width="57" height="57"
        href="/factory/hardware/stock/jvm-input.webp" onError={fail}/>
    </g>
  </>;
}
