import { Plate, Strip, stock, type SurfaceControl, type ErrorAction } from './BenchParts';
import { slots } from './panels/mxr-m108';
import { MxrMark } from './MxrMark';
const ivory='#f3f0e5';
const names=["VOLUME","31.25Hz","62.5Hz","125Hz","250Hz","500Hz","1KHz","2KHz","4KHz","8KHz","16KHz"];
const scale=[12,6,0,-6,-12];
function M108Print(){
 return <g data-layer="printing" fill={ivory} textAnchor="middle" fontFamily="Arial, Helvetica, sans-serif" fontWeight="bold">
   <g data-layer="border" stroke={ivory} strokeWidth="4.65" fill="none">
    <path d="M209 84H96Q69 84 69 110V978Q69 1004 96 1004H1344Q1371 1004 1371 978V110Q1371 84 1344 84H1214M1090 84H791M650 84H363"/>
   </g>
   <g data-layer="labels">
    {[[286,134,'OUTPUT'],[720,120,'POWER'],[1149,106,'INPUT']].map(([x,width,t])=>
     <text key={t} x={x} y="97" fontSize="33" letterSpacing=".3" textLength={width} lengthAdjust="spacingAndGlyphs">{t}</text>)}
    {slots.map((x,i)=><text key={x} transform={'translate('+(x+43)+' 277) rotate(-45)'} fontSize="31.5" letterSpacing=".9"
       textLength={[129,138,122,105,105,105,92,92,92,92,110][i]} lengthAdjust="spacingAndGlyphs">{names[i]}</text>)}
   </g>
   <g data-layer="graduations">
    {scale.map(db=><g key={db} transform={'translate(0 '+(532-db*356/30)+')'}>
     {[177,757,1333].map(x=><text x={x} y="10.9" key={x} fontSize="30.6" textLength={db===0?19:Math.abs(db)>9?54:36} lengthAdjust="spacingAndGlyphs">{db>0?'+'+db:db}</text>)}
     {[302,412,522,632,882,992,1102,1212].map(x=><path key={x} d={'M'+(x-22.8)+' -1.88h45.6v3.76h-45.6Z'}/>)}
    </g>)}
   </g>
   <MxrMark x={172} y={791} w={356} ink={ivory}/>
   <g data-layer="name">
    <text x="1092" y="807" fontSize="36" letterSpacing="12.4" fontWeight="900" textLength="440" lengthAdjust="spacingAndGlyphs">TEN BAND</text>
    <path d="M936 829H1062V854H975V870H1053V892H975V911H1064V936H936Z"/>
    <path fillRule="evenodd" d="M1162 826C1213 826 1244 846 1244 882Q1244 902 1232 913Q1240 923 1253 923V939Q1220 939 1206 932Q1187 938 1162 938C1108 938 1081 918 1081 882C1081 846 1108 826 1162 826ZM1162 851C1137 851 1123 862 1123 882C1123 902 1138 913 1162 913Q1173 913 1180 910Q1166 906 1164 882H1195L1202 892Q1204 887 1204 882Q1204 851 1162 851Z"/>
   </g>
 </g>;
}
export function M108Case({fail}:{fail:ErrorAction}){
 return <>
  <Plate id="m108-cast" layer="case" x={0} y={0} w={1440} h={1128} fail={fail}/>
  <Plate id="m108-led-contact" layer="contact-shadow" x={660} y={94} w={120} h={120} fail={fail}/>
  <Plate id="m108-bezel" layer="bezel" x={660} y={94} w={120} h={120} fail={fail}/>
  <M108Print/>
  <Plate id="m108-contact" layer="contact-shadow" x={0} y={0} w={1440} h={1128} fail={fail}/>
  <Plate id="m108-base" layer="foot-nut" x={602} y={751} w={236} h={255} fail={fail}/>
 </>;
}
export function M108Fader({spec,amount,dragging}:SurfaceControl){
 const frame=Number(spec.visual!.substring(4));
 return <span className="tc-part m108-rail" data-moving={dragging} aria-hidden="true">
   <span className="cap" style={{top:(.1+.8*(1-amount))*100+'%'}} data-layer="fader">
     <Strip id="m108-shade" layer="shadow" frame={frame} nx={4} ny={3}/>
     <span data-layer="cap" className="tc-strip" data-phase={frame} style={{
       backgroundImage:'url("'+stock('m108-graphite')+'")',backgroundSize:'400% 300%',
       backgroundPosition:(frame%4*100/3)+'% '+(Math.floor(frame/4)*50)+'%'}}>
       <Strip id="m108-ivory" layer="index" frame={frame} nx={4} ny={3}/>
     </span>
   </span>
 </span>;
}
