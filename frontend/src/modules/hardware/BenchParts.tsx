import { useLayoutEffect, useRef, type CSSProperties } from 'react';
import { hardwareFile } from './hardwareFiles';
import { pressTravel } from './lighting';
import { strokeSample } from './motion';
import type { Control } from './design';

export const stock=(name:string)=>hardwareFile('stock/'+name);
export type ErrorAction=()=>void;
export function Plate({id,layer,x,y,w,h,fail}:{id:string;layer:string;x:number;y:number;w:number;h:number;fail:ErrorAction}){
 return <image href={stock(id)} data-layer={layer} x={x} y={y} width={w} height={h} preserveAspectRatio="none" onError={fail}/>;
}
export type SurfaceControl={spec:Control;amount:number;dragging:boolean;label?:string};
export const below=(v:number,n:number)=>(v%n+n)%n;
export const phase=(angle:number,teeth:number,n:number)=>below(Math.round(angle*teeth/360*n),n);
export function Strip({id,frame=0,nx=3,ny=3,layer='metal',style}:{id:string;frame?:number;nx?:number;ny?:number;layer?:string;style?:CSSProperties}){
 return <span data-layer={layer} className="tc-strip" data-phase={frame} style={{...style,
  backgroundImage:'url("'+stock(id)+'")',backgroundSize:(nx*100)+'% '+(ny*100)+'%',
  backgroundPosition:((frame%nx)*100/Math.max(1,nx-1))+'% '+(Math.floor(frame/nx)*100/Math.max(1,ny-1))+'%'}}/>;
}
export function Plunger({id,style}:{id:string;style?:CSSProperties}){
 const ref=useRef<HTMLSpanElement>(null);
 useLayoutEffect(()=>{
   const root=ref.current!,button=root.closest('button')!;
   const strip=root.querySelector('span')!;
   const motion=window.matchMedia('(prefers-reduced-motion: reduce)');
   let frame=0,t=0,advancing=false,returnPending=false;
   function paint(q:number){
     t=q;
     const i=Math.round(q*8);
     if(strip.dataset.phase===String(i))return;
     strip.style.backgroundPosition=(i%3)*50+'% '+Math.floor(i/3)*50+'%';
     strip.dataset.phase=String(i);
   }
   function actuate(down:boolean){
     // A short impulse can finish between two repaints. Complete the stroke
     // once before letting the spring climb, unless the gesture was cancelled.
     if(!down && advancing && t<1 && !motion.matches){returnPending=true;return}
     advancing=down;
     returnPending=false;
     cancelAnimationFrame(frame);
     const start=performance.now(),from=t,to=Number(down);
     if(motion.matches||from===to){paint(to);return}
     const duration=(down?73:98)*Math.sqrt(Math.abs(to-from));
     let f=0;
     function tick(now:number){
       f=strokeSample(down?'press':'return',(now-start)/duration,f);
       paint(from+(to-from)*f);
       if(f<1)frame=requestAnimationFrame(tick);
       else if(down && returnPending)frame=requestAnimationFrame(()=>actuate(false));
     }
     frame=requestAnimationFrame(tick);
   }
   const release=pressTravel(button,actuate);
   const abort=()=>{advancing=false;button.classList.remove('depressed');actuate(false)};
   window.addEventListener('blur',abort);
   button.addEventListener('pointercancel',abort);
   return ()=>{
     window.removeEventListener('blur',abort);
     button.removeEventListener('pointercancel',abort);
     release();cancelAnimationFrame(frame);
   };
 },[]);
 return <span className="tc-part" ref={ref} style={style} aria-hidden="true"><Strip id={id} layer="plunger"/></span>;
}
export function Thumb({amount,spec,dragging}:SurfaceControl){
 const degrees=(spec.datum||0)+(amount-.5)*(spec.arc??270);
 return <span className="hp-dial bench-cap" data-angle={degrees.toFixed(3)} data-layer="knob" data-dial={spec.visual} data-drag={dragging} aria-hidden="true">
   <Strip id={spec.visual!} nx={4} ny={2} frame={phase(degrees,56,8)} layer="body"
    style={{width:'107.75862%',height:'118.53448%',left:'-3.87931%',top:'-3.87931%'}}/>
   <svg viewBox="-116 -116 232 232" className="tc-index">
     <g transform="translate(0 .45) scale(1 .9919)">
       <g data-layer="index" className="tc-turn" style={{transform:'rotate('+degrees+'deg)'}}>
         <path d="M-5 -45L-4.1 -97L0 -107L4.1 -97L5 -45Q5 -41 0 -41Q-5 -41 -5 -45" fill="#141820" stroke="#131923" strokeWidth="1.7" opacity=".83" transform="translate(.55 .95)"/>
         <path d="M-4.5 -45L-3.9 -97L0 -107L3.9 -97L4.55 -45Q4.55 -41.7 0 -41.7Q-4.55 -41.7 -4.5 -45" fill="#e1e9ee"/>
         <path d="M-3.45 -45L-3 -97M0 -46L0 -98" fill="none" stroke="#fff" opacity=".4" strokeWidth=".83"/>
       </g>
     </g>
     <path data-layer="specular" d="M-87 -58A104 104 0 0 1 43 -95" fill="none" stroke="#d7dee2" opacity=".19" strokeWidth="1.6"/>
   </svg>
 </span>;
}
