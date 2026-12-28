import { memo, useLayoutEffect, useRef, type CSSProperties } from 'react';
import { type Baffle } from './baffles';
import { cabinetStudies } from './cabinetStudies';
import { neighborSample } from './weave';
import { hardwareFile } from './hardwareFiles';
import { observePixelDensity } from './pixelDensity';
import images from './cabinetLayers.json';
import './cabinet-surface.css';

type Side = 'front' | 'rear';
type Piece = {
  file:string; x:number; y:number; w:number; h:number; layer:string;
  caster?:string; receiver?:string; sizes?:number[]; oversample?:number; sampleCenters?:number[]; driver?:number;
};
const plates:Record<string,Record<Side,Piece[]>>=images;
const removable = new Set(['weave','cloth-shadow','badge','badge-ink','badge-fasteners','piping']);
const belongsToCover = (p:Piece) => removable.has(p.caster??p.layer);

// Resolve every layer from one observer per visible cabinet. The same
// calibrated rectangle is used at all densities, even during zoom.
function sourceURL(p:Piece,size?:number) {
  return hardwareFile('stock/'+p.file+(size?'-w'+size:''));
}
function assign(img:SVGImageElement,href:string) {
  if(href!==img.getAttribute('href'))img.setAttribute('href',href);
}
function adaptPiece(img:SVGImageElement,part:Piece,pixels:number) {
  const sizes=part.sizes;
  if(!sizes)return;
  const target=pixels*(part.oversample??.89);
  const index=sizes.findIndex(n=>n>=target);
  const source=sourceURL(part,sizes[index]);
  assign(img,source);
  if(!part.sampleCenters)return;
  const adjacent=img.nextElementSibling as SVGImageElement;
  const blend=neighborSample(part.sampleCenters,index,pixels);
  assign(adjacent,blend?sourceURL(part,sizes[blend.index]):source);
  // Only the two neighboring pitches are ever needed. The native
  // high-resolution view and the thumbnail use one visible sample.
  img.style.opacity=blend?String(1-blend.weight):'';
  adjacent.style.opacity=blend?String(blend.weight):'';
  adjacent.style.display=blend?'':'none';
}
export const CabinetSurface=memo(function CabinetSurface({face,side='front',fail}:{
  face:Baffle;side?:Side;fail():void;
}) {
  const ref=useRef<SVGSVGElement>(null);
  const parts=plates[face.slug][side];
  const width=2048, height=Math.round(width/face.ratio);
  useLayoutEffect(()=>{
    const panel=ref.current;
    if(!panel)return;
    const plates=Array.from(panel.querySelectorAll<SVGImageElement>('image[data-resolution]'));
    const adapt=()=>{
      const k=panel.getBoundingClientRect().width*window.devicePixelRatio/width;
      if(k<=0)return;
      for(const img of plates) {
        const part=parts[Number(img.dataset.resolution)];
        adaptPiece(img,part,k*part.w);
      }
    };
    adapt();
    const observer=new ResizeObserver(adapt);
    observer.observe(panel);
    const stop=observePixelDensity(adapt);
    return ()=>{stop();observer.disconnect();};
  },[parts]);
  function image(p:Piece,i:number) {
    return <image key={p.file} href={p.sizes?undefined:sourceURL(p)} x={p.x} y={p.y} width={p.w} height={p.h}
      data-resolution={p.sizes?i:undefined} data-cone={p.driver} data-pass={p.file}
      data-layer={p.driver!==undefined&&face.drivers.length>1?'driver-'+(p.driver+1):undefined}
      preserveAspectRatio="none" onError={fail}/>;
  }
  function plate(p:Piece,i:number) {
    return <g key={p.file} data-layer={p.layer} data-caster={p.caster} data-receiver={p.receiver}
        style={p.sampleCenters?{isolation:'isolate'}:undefined}>
      {image(p,i)}
      {p.sampleCenters&&<image data-weave-sample={p.file} x={p.x} y={p.y} width={p.w} height={p.h}
        preserveAspectRatio="none" style={{mixBlendMode:'plus-lighter'}} onError={fail}/>}
    </g>;
  }
  const backing=side==='front' ? cabinetStudies[face.slug]?.baffleBacking : undefined;
  const firstDriver=parts.findIndex(p=>p.driver!==undefined);
  const firstCloth=parts.findIndex(p=>p.layer==='weave');
  return <svg ref={ref} className="hp-baffle hp-cabinet-study" data-fabric={side==='front'?face.slug:undefined}
      data-voice={face.voice} data-inches={face.inches} viewBox={'0 0 '+width+' '+height} preserveAspectRatio="none"
      style={{'--cone-opacity':face.opacity} as CSSProperties} aria-hidden="true">
    {/* Separately sampled cone and cutout edges leave partial coverage.
        Their common backing is inside the box, never the desktop behind it. */}
    {backing&&<rect data-layer="cones" x={backing[0]} y={backing[1]} width={backing[2]}
      height={backing[3]} fill="#100f10"/>}
    {parts.map((p,i)=>{
      if(p.driver!==undefined)return i===firstDriver?<g className="hp-aperture" key="aperture">
        <g className="hp-speakers" data-layer="cones">
          {parts.map((speaker,n)=>speaker.driver!==undefined&&image(speaker,n))}
        </g>
      </g>:null;
      if(belongsToCover(p))return i===firstCloth?<g className="hp-cover" key="cover">
        {parts.map((part,n)=>belongsToCover(part)&&plate(part,n))}
      </g>:null;
      return plate(p,i);
    })}
  </svg>;
});
