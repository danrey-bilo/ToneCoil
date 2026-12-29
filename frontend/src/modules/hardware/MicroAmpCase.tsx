import { MxrMark } from './MxrMark';
import { Plate, Strip, phase, type ErrorAction, type SurfaceControl } from './BenchParts';
import { usePedalAngle } from './PedalAngle';
const ink='#27211c';
function MicroLettering(){
 // Squared, continuous counters like the printed lower-case face.
 const m='M0 0V-46 M0 -32Q0 -46 18 -46Q37 -46 37 -33V0 M37 -32Q37 -46 55 -46Q74 -46 74 -33V0';
 return <g transform="translate(201 1439) scale(1.161 1.109)" stroke={ink} strokeWidth="6.94" fill="none" strokeLinecap="square" strokeLinejoin="round" data-layer="name">
    <path d={m}/>
    <path d="M96 -46V0 M96 -63v3 M151 -33Q151 -46 138 -46H128Q114 -46 114 -32V-14Q114 0 128 0H138Q151 0 151 -11 M171 0V-46 M171 -33Q171 -46 185 -46H193Q204 -46 204 -36"/>
    <path d="M231 -46H243Q257 -46 257 -31V-15Q257 0 243 0H231Q217 0 217 -15V-31Q217 -46 231 -46Z"/>
    <path d="M317 -36Q317 -46 332 -46H344Q358 -46 358 -33V0 M358 -14Q358 0 342 0H329Q315 0 315 -12V-15Q315 -27 329 -27H343Q358 -27 358 -18"/>
    <path transform="translate(378)" d={m}/>
    <path d="M474 17V-46 M474 -32Q474 -46 488 -46H500Q514 -46 514 -32V-14Q514 0 500 0H488Q474 0 474 -13"/>
 </g>;
}
function Ink(){
 return <g data-layer="printing">
   <g data-layer="labels" fill={ink} textAnchor="middle" fontFamily="Arial,sans-serif" fontWeight="bold" letterSpacing=".4">
    <text x="500" y="601" fontSize="50" textLength="130" lengthAdjust="spacingAndGlyphs">GAIN</text>
    <text transform="translate(176 774) rotate(-90)" textLength="209" fontSize="49" lengthAdjust="spacingAndGlyphs">OUTPUT</text>
    <text transform="translate(823 779) rotate(90)" textLength="155" fontSize="49" lengthAdjust="spacingAndGlyphs">INPUT</text>
   </g>
   <MxrMark x={282} y={681} w={439} ink={ink}/>
   <MicroLettering/>
 </g>;
}
export function MicroAmpCase({fail}:{fail:ErrorAction}){
 return <>
  <Plate id="m133-ports" layer="sockets" x={20} y={641} w={960} h={389} fail={fail}/>
  <Plate id="m133-cast" layer="case" x={0} y={0} w={1000} h={1700} fail={fail}/>
  <Ink/>
  <Plate id="m133-contact" layer="contact-shadow" x={0} y={0} w={1000} h={1700} fail={fail}/>
  <Plate id="m133-post" layer="ferrule" x={380} y={208} w={240} h={240} fail={fail}/>
  <Plate id="m133-bezel" layer="bezel" x={428} y={883} w={144} h={144} fail={fail}/>
  <Plate id="m133-base" layer="foot-nut" x={345} y={1018} w={310} h={313} fail={fail}/>
 </>;
}
export function MicroGain({amount,spec,dragging}:SurfaceControl){
 const degrees=usePedalAngle((amount-.5)*(spec.arc??280),dragging);
 const i=phase(degrees,7,32),a=degrees*Math.PI/180;
 const ar=9.63-2.11*Math.cos(a);
 return <span className="tc-part m133-dial" data-angle={degrees.toFixed(3)} data-layer="knob" data-dial={spec.visual} aria-hidden="true">
   <Strip id="m133-control" nx={6} ny={6} frame={i} layer="body" style={{width:'100%',height:'102.60416667%',left:'0%',top:'3.645833333%'}}/>
   <svg className="tc-index" viewBox="-192 -192 384 384">
    <g data-layer="dot" transform={'translate(0 14.7) scale(1 .99725) rotate('+degrees+')'}>
       <ellipse cy={-169.1} rx={11.55} ry={ar+.88} fill="#090807"/>
       <ellipse cy={-169.8} rx={10.91} ry={ar} fill="#f3f0d8"/>
       <ellipse cy={-171} rx={9.1} ry={ar*.69} fill="#ffffec" opacity={.45}/>
    </g>
    <g data-layer="index" transform={'scale(1 .99725) rotate('+degrees+')'}>
     <rect x={-9.62} y={-131.8} width={19.24} height={128.8} rx={4.16} fill="#0b0b0b" opacity={.78}/>
     <rect x={-8.55} y={-132.6} width={17.1} height={127.5} rx={3.58} fill="#fcfadd"/>
     <path d="M-6.55 -128V-10" fill="none" stroke="#fffef0" strokeWidth="1.75" opacity=".8"/>
    </g>
   </svg>
 </span>;
}
