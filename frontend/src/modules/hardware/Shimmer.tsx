import { SurfaceLayer } from './SurfaceLayer';
import type { Page } from './design';
import './shimmer.css';

const marks=Array.from({length:21},(_,i)=>({
  degrees:276*(i/20-.5), long:i%5===0
}));

export function Shimmer({page,prefix,fail}:{page:Page;prefix:string;fail():void}) {
  const ink='url(#'+prefix+'creamInk)';
  return <>
    <defs>
      <pattern id={prefix+'creamInk'} patternUnits="userSpaceOnUse" width="285" height="285">
        <rect width="285" height="285" fill={page.ink}/>
        <rect width="285" height="285" fill={'url(#'+prefix+'paint)'} opacity=".531"/>
      </pattern>
    </defs>
    <image data-layer="dc" href="/factory/hardware/stock/shimmer-dc.webp"
      x={481} width={120} height={25} onError={fail}/>
    <image data-layer="sockets" href="/factory/hardware/stock/shimmer-out.webp"
      y={1053} width={47} height={112} onError={fail}/>
    <image data-layer="sockets" href="/factory/hardware/stock/shimmer-in.webp"
      x={1035} y={1053} width={47} height={112} onError={fail}/>
    <SurfaceLayer data-layer="case" href="/factory/hardware/stock/shimmer-case.webp"
      width={1082} height={1453} onError={fail}/>
    <g data-layer="rules" stroke={ink}>
      {page.lines.map(({path,width},i)=><path key={i} d={path} strokeWidth={width}/>)}
    </g>
    <g data-layer="scales" stroke={ink} fill="none">
      {page.controls.filter(c=>c.type==='dial').map(({x,y,key})=>
        <g key={key} data-pot={key} transform={'translate('+x+' '+(y+12)+')'}>
          {marks.map(({degrees,long},i)=><path key={i} transform={'rotate('+degrees+')'}
            d={long?'M0 -139.5V-114.5':'M0 -131.5V-115'} strokeWidth={long?4.1:3.3}/>)}
        </g>)}
    </g>
    <g data-layer="print" fill={ink}>{page.print.map(({x,y,text,size,width,style,color},i)=>
      <text key={i} className={style} x={x} y={y+size*.35}
        fontSize={size} fill={color} textLength={width} lengthAdjust="spacingAndGlyphs">{text}</text>)}</g>
  </>;
}
