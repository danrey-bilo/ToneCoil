import { useLayoutEffect, useRef, useState } from 'react';
import { observePixelDensity } from './pixelDensity';
import { hardwareFile } from './hardwareFiles';
import plates from './studyLayers.json';
import './study-head.css';

type Pass = {
  layer: string; file: string;
  x: number; y: number; w: number; h: number;
  cells?: number; sizes?: number[];
  top?: boolean; variant?:number; warm?: boolean; caster?:string; receiver?:string;
};
type Views = { front: Pass[]; rear?: Pass[] };
type Props = { slug:string; offset:number; valveSet?:number; top?:boolean; powered:boolean; fail():void };

const heads:Record<string, Views> = plates;
export const hasStudy = (slug:string) => Object.prototype.hasOwnProperty.call(heads,slug);

// Both elevations use the same registration as the plate drawing. Render
// only the visible side. The plug lies above the screen print. Valve glow
// lies inside the head and is occluded by the punched safety cage.
export function StudyHead({slug, offset, valveSet=0, top=false, powered, fail}:Props) {
  const view = offset ? heads[slug].rear : heads[slug].front;
  const root=useRef<SVGGElement>(null);
  const [level,setLevel]=useState(2);
  useLayoutEffect(()=>{
    const face=root.current?.ownerSVGElement;
    if(!face || top || !view?.some(pass=>pass.sizes?.length))return;
    const measure=()=>{
      const scale=face.getScreenCTM()?.a;
      if(!scale)return;
      // A plate is decoded between half size and native resolution.
      // Keep at least 11% headroom without crossing decoder mip levels.
      const demand=scale*window.devicePixelRatio*1.11;
      setLevel(demand<=.25?0:demand<=.4375?1:demand<=.75?2:demand<=1.25?3:4);
    };
    measure();
    const observer=new ResizeObserver(measure);
    observer.observe(face);
    const stop=observePixelDensity(measure);
    return ()=>{observer.disconnect();stop();};
  },[top,view]);
  return <g ref={root} transform={offset?'translate(0 '+offset+')':undefined}>
    {view?.map(pass=>{
      if (!!pass.top!==top || (pass.variant!==undefined && pass.variant!==valveSet)) return null;
      const size=pass.sizes?.[level];
      const href=hardwareFile('stock/'+pass.file+(size?'-w'+size:''));
      if(pass.cells) {
        const {cells,x,y,w,h}=pass;
        return <g key={pass.file} data-layer="switch">
          <svg data-layer={pass.layer} data-tread={cells} data-frame="0" x={x} y={y} width={w} height={h}
            viewBox={'0 0 '+w+' '+h} overflow="hidden">
            <image width={cells*w} height={cells*h} href={href} preserveAspectRatio="none" onError={fail}/>
          </svg>
        </g>;
      }
      const image = <image key={pass.file} data-layer={pass.layer} data-variant={pass.variant} data-warm={pass.warm ? powered : undefined}
        x={pass.x} y={pass.y} width={pass.w} height={pass.h} preserveAspectRatio={size?'none':undefined} href={href}
        onError={fail}/>;
      if (!pass.caster) return image;
      return <g key={pass.file} data-layer={pass.receiver}>
        <g data-layer={pass.caster}>{image}</g>
      </g>;
    })}
  </g>;
}
