import { useLayoutEffect,useRef } from 'react';
import { Plate, Plunger, stock, type SurfaceControl, type ErrorAction } from './BenchParts';
import { usePedalAngle } from './PedalAngle';
import { preparePitch, paintPitch } from './pitchOptics';
import { pitchWord, pitchCoil } from './pitchWord';

// Engraving measured from the user image. The circular stroke is on the enamel,
// behind the moving pointer. The lower title follows the small archive icon.
function Title(){
 const glyphs:Record<string,string>={
  P:'M9 85V8H41Q67 8 67 31T40 54H10',
  i:'M8 32V85M8 7V11',
  t:'M20 14V69Q20 85 40 85H45M4 32H41',
  c:'M55 39Q50 32 37 32H27Q7 32 7 58T27 85H39Q51 85 55 78',
  h:'M8 6V85M8 51Q12 32 35 32Q56 32 56 52V85',
  S:'M67 17Q63 8 47 8H28Q7 8 7 27T28 46H48Q69 46 69 65T48 85H27Q11 85 6 76',
  f:'M18 85V24Q18 7 38 7H45M3 32H43',
  e:'M9 57H55V50Q55 32 32 32Q7 32 7 58Q7 85 31 85H40Q49 85 54 80',
  r:'M8 32V85M8 56Q11 32 37 32H40'
 };
 const xs=[0,82,111,168,240,349,435,511,543,607,666,742];
 return <g transform="translate(194 874) scale(.793 .833) skewX(-7)" fill="none" stroke="#1b1009" strokeWidth="15.45" strokeLinecap="square" strokeLinejoin="round" data-layer="name">
  {[...'PitchShifter'].map((l,i)=><path key={i} d={glyphs[l]} transform={'translate('+xs[i]+' 0)'}/>)}
 </g>;
}
// One print pass on the painted enclosure. The gaps in the coil and the
// waveform expose the orange finish. Neither the name nor the mark is a button.
function ToneCoilMark(){
 const diameter=67, height=48, gap=21;
 const scale=height/pitchWord.height;
 const edge=(pitchWord.width*scale+diameter+gap)/2;
 return <g data-layer="maker" transform="translate(502 1008)" fill="#1b1009" pointerEvents="none" aria-label="ToneCoil">
   <path data-print="rules" stroke="#1b1009" strokeWidth="3.2" d={`M-319 0H${-edge-30}M${edge+30} 0H319`}/>
   <path data-print="coil" fillRule="evenodd" transform={`translate(${-edge+diameter/2} 0) scale(${diameter/206.4})`} d={pitchCoil}/>
   <path data-print="word" transform={`translate(${-edge+diameter+gap} ${-height/2}) scale(${scale})`} d={pitchWord.d}/>
 </g>;
}

function Ink(){
 return <g data-layer="printing">
  <g data-layer="graduations" fill="none" stroke="#190f07" strokeWidth="7.75" strokeLinecap="butt">
   {[[310,238],[694,238],[502,629]].map(([x,y])=><path key={x} transform={'translate('+x+' '+y+')'} d="M-108.9 108.9A154 154 0 1 1 108.9 108.9"/>)}
  </g>
  <g data-layer="labels" className="ps-ink">
   <text x="310" y="436" textLength="220" lengthAdjust="spacingAndGlyphs">COARSE</text>
   <text x="694" y="436" textLength="119" lengthAdjust="spacingAndGlyphs">FINE</text>
   <text x="502" y="827" textLength="159" lengthAdjust="spacingAndGlyphs">LEVEL</text>
  </g>
  <Title/>
  <ToneCoilMark/>
 </g>;
}

export function PitchCase({fail}:{fail:ErrorAction}){
 const pass=(id:string,x:number,y:number,w:number,h:number,layer=id)=><Plate id={'ps-'+id} {...{x,y,w,h,fail,layer}}/>;
 return <>
  {pass('ports',0,821,1000,232,'sockets')}
  {pass('cast',91,6,818,1597,'case')}
  <Ink/>
  {pass('contact',91,6,818,1597,'contact-shadow')}
  <g data-layer="knob">{pass('contact-dials',91,6,818,1597,'shadow')}</g>
  {pass('posts',199,114,608,626,'ferrule')}
  {pass('bezel',450,1060,104,104)}
  {pass('seat',374,1200,256,268,'foot-nut')}
 </>;
}

export function PitchSwitch(){
 // Both hit surfaces belong to one switch. Touch adjustment can target the
 // lens when a finger actually lands on the lettering directly above it.
 const lens=useRef<HTMLSpanElement>(null);
 useLayoutEffect(()=>{
   const surface=lens.current!,button=surface.closest('button')!;
   const listeners=new AbortController();
   const options={capture:true,signal:listeners.signal};
   let ignoreTap=false;
   const check=(e:PointerEvent)=>{
     if(!e.isPrimary||e.button!==0)return;
     const starting=e.type==='pointerdown';
     if(starting)ignoreTap=false;
     if(e.target!==surface||e.pointerType!=='touch')return;
     if(surface.ownerDocument.elementFromPoint(e.clientX,e.clientY)===surface)return;
     ignoreTap=true;
     // Suppress an accidental stroke. Always let a held plunger release.
     if(starting){e.preventDefault();e.stopImmediatePropagation();}
   };
   button.addEventListener('pointerdown',check,options);
   button.addEventListener('pointerup',check,options);
   button.addEventListener('click',e=>{
     if(ignoreTap&&e.detail>0){e.preventDefault();e.stopImmediatePropagation();}
     ignoreTap=false;
   },options);
   return ()=>listeners.abort();
 },[]);
 return <><Plunger id="ps-switch"/><span ref={lens} className="ps-lens-hit" aria-hidden="true"/></>;
}

// Map the stripe over the sloping crown and onto the leading tip. The height term
// is a fixed camera offset. It never rotates with the plan view of the grip.
function Inlay({angle}:{angle:number}){
 const k=angle*Math.PI/180,cs=Math.cos(k),sn=Math.sin(k);
 const p=(x:number,y:number,z:number)=>{
  const X=(x*cs+y*sn)*13.2;
  const Y=12+13.2*(.9949685*(x*sn-y*cs)-.1001881*z);
  return X.toFixed(3)+' '+Y.toFixed(3);
 };
 const arc=(w:number,y:number,z:number)=>p(-w,y,z)+' L'+p(w,y,z);
 const positions=[[-.29,4.545,14.01],[-.345,4.665,13.988],[-.334,8.44,13.18],[-.269,11.874,12.266],[-.211,11.956,12.245],
  [.211,11.956,12.245],[.269,11.874,12.266],[.334,8.44,13.18],[.345,4.665,13.988],[.29,4.545,14.01]];
 return <svg className="ps-plane" data-layer="index" viewBox="-184 -184 368 368" overflow="visible">
  {cs<0&&<path d={'M'+arc(.251,11.95,12.245)+' L'+p(.251,11.955,8.71)+' L'+p(-.251,11.955,8.71)+'Z'} fill="#b89564"/>}
  <path d={'M'+positions.map(a=>p(a[0],a[1],a[2])).join(' L')+'Z'} stroke="#735e44" strokeOpacity=".36" strokeWidth=".65" fill="#efe5d2"/>
  <path d={'M'+p(-.236,4.65,14.01)+' L'+p(-.224,8.44,13.18)+' L'+p(-.17,11.75,12.296)}
   stroke="#fff9ee" strokeWidth="1.25" opacity=".8" fill="none"/>
 </svg>;
}

export function PitchDial({spec,amount,dragging}:SurfaceControl){
 const id=spec.visual!;
 const angle=usePedalAngle((amount-.5)*270,dragging);
 const root=useRef<HTMLSpanElement>(null);
 const optics=useRef<ReturnType<typeof preparePitch>|null>(null);
 useLayoutEffect(()=>{
  const live=preparePitch(root.current!);
  optics.current=live;
  return ()=>{optics.current=null};
 },[id]);
 const refresh=()=>{if(optics.current)paintPitch(optics.current,angle)};
 useLayoutEffect(refresh,[angle,id]);
 return <span ref={root} className="hp-dial ps-dial" data-layer="knob" data-dial={id} data-angle={angle.toFixed(5)} aria-hidden="true">
  <img src={stock(id+'-wing')} data-atlas="wing" alt="" onLoad={refresh} hidden/>
  <img src={stock(id+'-shine')} data-atlas="shine" alt="" onLoad={refresh} hidden/>
  <img src={stock(id+'-occlusion')} data-atlas="occlusion" alt="" onLoad={refresh} hidden/>
  <img className="ps-plane" alt="" data-layer="ps-skirt" src={stock(id+'-skirt')}/>
  <span className="ps-grip" data-layer="body">
   <canvas className="ps-ao ps-plane" data-layer="wing-shade" width={256} height={256}/>
   <span className="ps-crown" style={{transform:'translate(-50%,-50%) rotate('+angle+'deg)'}}>
    <canvas className="ps-mould" data-layer="mould" width={170} height={460}/>
    <canvas className="ps-glint" data-layer="specular" width={170} height={460}/>
   </span>
   <Inlay angle={angle}/>
  </span>
 </span>;
}
