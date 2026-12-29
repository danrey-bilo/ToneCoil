import { useId } from 'react';
import { Strip,phase,Plate,stock,type ErrorAction,type SurfaceControl } from './BenchParts';
import { usePedalAngle } from './PedalAngle';

export function HMSeat({fail}:{fail:ErrorAction}){
 return <>
  <Plate id="boss-hm2-contact" layer="contact-shadow" x={0} y={0} w={1080} h={554} fail={fail}/>
  <Plate id="boss-hm2-posts" layer="ferrule" x={0} y={0} w={1080} h={554} fail={fail}/>
 </>;
}

// Redrawn as strokes, including the open H crossbar and the tail of the y.
// The two separate transfers ride on the upper surface of the casting.
export function HeavyMetalName(){
 const key='hm'+useId().replace(/[^a-zA-Z0-9]/g,'');
 const line='url(#'+key+')';
 return <>
  <defs><pattern id={key} width="338" height="338" patternUnits="userSpaceOnUse">
    <rect width="338" height="338" fill="currentColor"/>
    <image href={stock('paint')} width="338" height="338" opacity=".34"/>
  </pattern></defs>
  <g data-layer="script" transform="translate(165 886) scale(1.115 1.104)" stroke={line}
    fill="none" strokeWidth="12.82" strokeLinejoin="round">
    <path d="M7 0V66M7 33H52M65 0V66"/>
    <path d="M128.5 52.3Q124 60.7 113 60.7H101A17.2 17.2 0 0 1 101 25.6H113A17.2 17.2 0 0 1 130.2 42.8H85"/>
    <path d="M186 60H164A17.2 17.2 0 0 1 164 25.6H196V52Q196 60 205 60"/>
    <path d="M216 20L243 60L270 20" strokeLinejoin="round"/>
    <path d="M287 20V43Q287 60 304 60H317Q334 60 334 43V20M334 43V61Q334 80 314 80H304Q292 80 288 71"/>
    <path d="M388 66V24A17.35 17.35 0 0 1 422.7 24V66M422.7 24A17.35 17.35 0 0 1 457.4 24V66"/>
    <path d="M521.5 52.3Q517.5 60.7 506 60.7H494A17.2 17.2 0 0 1 494 25.6H506A17.2 17.2 0 0 1 523.2 42.8H478"/>
    <path d="M551 0V42Q551 60 569 60H585M534 25.6H585"/>
    <path d="M634 60H612A17.2 17.2 0 0 1 612 25.6H644V52Q644 60 653 60M665 0V66"/>
  </g>
  <g data-layer="model" transform="translate(678 988) scale(1.101 1.127)" stroke={line}
    fill="none" strokeWidth="9.5" strokeLinejoin="round">
    <path d="M5 0V49M5 24.5H37M46 0V49M61 49V18A13.25 13.25 0 0 1 87.5 18V49M87.5 18A13.25 13.25 0 0 1 114 18V49M127 25H151"/>
    <path d="M166 18Q166 5 179 5C194 5 197.2 19.5 185.3 27L170 38Q166 41 166 44.25H197"/>
  </g>
 </>;
}

// Project the side paint on the real cylinder rather than rotating a flat
// decal. Once it crosses the tangent, the rear half is occluded by the barrel.
function SidePaint({deg}:{deg:number}){
 const half=.0703, a=deg*Math.PI/180;
 const u=a-Math.sign(a)*Math.PI;
 const p=Math.abs(deg)*Math.PI/180;
 if(p<=Math.PI*.5-half)return null;
 const dir=deg<0?-1:1;
 const start=Math.max(p-half,Math.PI*.5);
 const end=p+half;
 const rows=[[81,10.15],[80.6,15.2],[81.3,46.6],[83.2,51.9],[85.85,56.6]];
 const point=(r:number,h:number,t:number)=>[r*dir*Math.sin(t),h-r*.95757*Math.cos(t)].join(' ');
 const path=rows.map(([r,h])=>point(r,h,start)).concat([...rows].reverse().map(([r,h])=>point(r,h,end))).join('L');
 const wet=.56+.31*(-Math.cos(p))+.073*Math.sin(3*u);
 return <g data-layer="side-index" opacity={wet}>
   <path d={'M'+path+'Z'} fill="#da8221"/>
   <path d={'M'+rows.map(([r,h])=>point(r,h,start)).join('L')} fill="none" stroke="#ffd679" opacity={.8} strokeWidth={Math.min(1.32,(end-start)*6)}/>
 </g>;
}
export function HMDial({spec,amount,dragging}:SurfaceControl){
 const deg=usePedalAngle((amount-.5)*(spec.arc??300),dragging);
 const index=phase(deg,96,12);
 const n=[214,431,649,866].indexOf(spec.x);
 return <span className="tc-part hm2-cap" aria-hidden="true" data-layer="knob" data-dial={spec.visual} data-angle={deg.toFixed(3)}>
   <Strip id={'boss-hm2-rib-'+n} layer="body" frame={index} nx={4} ny={3}
     style={{left:'1.010101%',top:'3.030303%',width:'97.979798%',height:'125.757576%'}}/>
   <svg className="tc-index" viewBox="-99 -99 198 198">
    <SidePaint deg={deg}/>
    <g data-layer="index" transform={'scale(1 .95757) rotate('+deg+')'}>
     <path d="M-5.7 -72.4Q0 -73.3 5.7 -72.4V-18.2H-5.7Z" fill="#130f0a" opacity={.91}/>
     <path d="M-5.35 -72.25Q0 -73 5.35 -72.25V-67H-5.35Z" fill="#0a0808" opacity={.47}/>
     <path d="M-4.9 -66.5H5V-18.5H-4.9Z" fill="#575450" opacity={.32-.17*Math.sin(deg*Math.PI/180+.6)}/>
    </g>
   </svg>
 </span>;
}
