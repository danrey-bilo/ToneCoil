import { memo, useLayoutEffect, useRef } from 'react';
import { Plate, Strip, stock, type SurfaceControl, type ErrorAction } from './BenchParts';
import { pressTravel } from './lighting';

export function CryBabyCase({fail}:{fail:ErrorAction}){
 return <g>
  <Plate id="gcb95-base" layer="case" x={0} y={0} w={1100} h={2730} fail={fail}/>
  <Plate id="gcb95-jacks" layer="sockets" x={0} y={936} w={1100} h={680} fail={fail}/>
 </g>;
}

const rad=Math.PI/180;
const tilt=21*rad, lowView=Math.atan2(6.5,730);
const pivot=1220+10*(56*Math.cos(tilt)+Math.sin(tilt));
const neutral=12.4, normal=9.2, over=.75;
const degree=(v:number)=>neutral-normal*Math.min(v,1)-over*Math.max(0,(v-1)*10);
const ratio=(x:number)=>x*100+'%';
const place=(x:number,y:number,w:number,h:number,sx=1160,sy=sx)=>({
 left:ratio(x/sx),top:ratio(y/sy),width:ratio(w/sx),height:ratio(h/sy)
});
type Box={name:string;layer:string;box:[number,number,number,number];z?:number};
const stack:Box[]=[
 {name:'occlusion',layer:'contact-shadow',box:[0,0,1100,2730]},
 {name:'cast',layer:'treadle',box:[116,28,868,2360],z:13.35},
 {name:'pad',layer:'pad-relief',box:[154,75,792,2180],z:17.65},
 {name:'letters',layer:'lettering',box:[194,796,712,806],z:17.41}
];
function Poses({tile,side=2}:{tile:Box;side?:number}){
 const {name,box:[x,y,w,h],layer}=tile;
 return <span data-layer={layer} className="gcb-poses" style={side===4?place(x,y,w,h):place(x,y,w,h,1100,2730)}>
  <Strip id={'gcb95-'+name} layer="light-a" nx={side} ny={side}/>
  <Strip id={'gcb95-'+name} layer="light-b" nx={side} ny={side} frame={1}/>
 </span>;
}
const Rocker=memo(function Rocker(){
 return <>
  <Poses tile={stack[0]}/>
  <Poses tile={stack[1]}/>
  <span data-layer="rubber"><Poses tile={stack[2]}/><Poses tile={stack[3]}/></span>
 </>;
});

// Under an orthographic camera a plane perpendicular to local Z projects to
// pivot - 10*(Y*cos(tilt-a) + Z*sin(tilt-a)). Register the two adjacent
// light passes on the rotating surface before blending their illumination.
function lightPair(surface:Element,n:number){
 const parts=Array.from(surface.children) as HTMLElement[];
 const end=n*n-1;
 return (amount:number,matrix:(a:number)=>string)=>{
  const phase=Math.min(end,Math.max(0,amount/1.1*end));
  const first=Math.min(end-1,Math.floor(phase));
  for(let i=0;i<2;i++){
   const k=first+i,el=parts[i];
   if(el.dataset.phase!==String(k)){
    el.dataset.phase=String(k);
    el.style.backgroundPosition=ratio((k%n)/(n-1))+' '+ratio(Math.floor(k/n)/(n-1));
   }
   el.style.transform=matrix(degree(k/end*1.1)*rad);
   el.style.opacity=String(i?phase-first:1-(phase-first));
  }
 };
}
function project(root:HTMLElement){
 const passes=Array.from(root.querySelectorAll('.gcb-poses')).map((layer,i)=>{
  const mix=lightPair(layer,2),{box:[,y,,h],z}=stack[i];
  return (q:number,a:number)=>mix(q,sample=>{
   if(z===undefined)return 'none';
   const scale=Math.cos(tilt-a)/Math.cos(tilt-sample);
   const shift=(pivot-y)*(1-scale)-10*z*(Math.sin(tilt-a)-Math.sin(tilt-sample)*scale);
   return 'translateY('+ratio(shift/h)+') scaleY('+scale+')';
  });
 });
 const dialog=root.closest<HTMLElement>('.equipment-dialog');
 return (q:number)=>{
  root.dataset.angle=degree(q).toFixed(5);
  for(const draw of passes)draw(q,degree(q)*rad);
  if(dialog){
   dialog.dataset.wah=String(q);
   dialog.dispatchEvent(new CustomEvent('gcb-pose',{detail:q}));
  }
 };
}
function connect(root:HTMLElement,start:number){
 const paint=project(root);
 const button=root.closest('.hp-body')!.querySelector<HTMLButtonElement>('.equipment-power')!;
 const reduced=window.matchMedia('(prefers-reduced-motion: reduce)');
 let target=start,q=start,frame=0,down=false,returning=false,catchUp=false;
 paint(start);
 const mat=root.querySelector<HTMLElement>('[data-layer=pad-relief]')!;
 const levels=[82,146,224,350,506,740];
 let selected=740,serial=0;
 function chooseTexture(){
  const requested=mat.getBoundingClientRect().width*window.devicePixelRatio;
  if(!requested)return;
  const level=levels.reduce((a,b)=>Math.abs(Math.log(requested/a))<=Math.abs(Math.log(requested/b))?a:b);
  if(level===selected)return;
  selected=level;
  const ticket=++serial;
  const img=new Image();
  img.src=stock('gcb95-pad'+(level===740?'':'-'+level));
  img.decode().then(()=>{
   if(ticket!==serial)return;
   for(const node of Array.from(mat.children)) (node as HTMLElement).style.backgroundImage='url("'+img.src+'")';
   mat.dataset.texture=String(level);
  }).catch(()=>{selected=-1;});
 }
 const resize=new ResizeObserver(chooseTexture);
 resize.observe(mat);
 window.addEventListener('resize',chooseTexture);chooseTexture();
 const pose=(value:number)=>{q=value;paint(value);};
 function glide(to:number,milliseconds:number,after?:()=>void){
  cancelAnimationFrame(frame);
  if(reduced.matches||q===to||!milliseconds){pose(to);after?.();return;}
  const time=performance.now(),from=q;
  function tick(now:number){
   const f=Math.min(1,Math.max(0,(now-time)/milliseconds));
   const u=f*f*(3-2*f);
   pose(f===1?to:from+(to-from)*u);
   if(f<1)frame=requestAnimationFrame(tick);
   else after?.();
  }
  frame=requestAnimationFrame(tick);
 }
 function engage(isDown:boolean){
  if(isDown){
   down=true;
   returning=false;
   catchUp=false;
   glide(1.1,100,()=>{if(catchUp)frame=requestAnimationFrame(()=>engage(false));});
  }else if(down){
   // A click can fall entirely between paints. Complete the physical stroke once.
   if(q<1.1&&!reduced.matches){catchUp=true;return;}
   catchUp=false;down=false;returning=true;
   glide(target,122,()=>{returning=false;});
  }
 }
 // A short touch just beyond the toe can still generate a native click:
 // touch input holds implicit pointer capture until the finger is lifted.
 const events=new AbortController();
 const {signal}=events;
 let held=false,blocked=false;
 const arm=()=>{held=true;blocked=false;};
 const cancel=()=>{
  held=false;blocked=true;
  button.classList.remove('depressed');
  down=false;catchUp=false;returning=false;glide(target,86);
 };
 button.addEventListener('pointerdown',e=>{
  if(e.isPrimary&&e.button===0)arm();
 },{signal});
 button.addEventListener('pointerup',e=>{
  if(!e.isPrimary||e.button!==0)return;
  if(held&&!button.contains(document.elementFromPoint(e.clientX,e.clientY)))cancel();
  held=false;
 },{signal});
 button.addEventListener('keydown',e=>{
  if(!e.repeat&&(e.key===' '||e.key==='Enter'))arm();
  if(e.key==='Escape'&&held){
   e.preventDefault();e.stopPropagation();
   cancel();
  }
 },{signal});
 button.addEventListener('keyup',e=>{
  if(e.key===' '||e.key==='Enter')held=false;
 },{signal});
 button.addEventListener('click',e=>{
  held=false;
  if(blocked){e.preventDefault();e.stopImmediatePropagation();blocked=false;}
 },{capture:true,signal});
 button.addEventListener('pointercancel',cancel,{signal});
 button.addEventListener('blur',()=>{if(held)cancel();},{signal});
 window.addEventListener('blur',cancel,{signal});
 const stop=pressTravel(button,engage);
 return {
  change(v:number,held:boolean){
   if(target===v)return;
   target=v;
   if(down)return;
   const ms=held?0:returning?86:106*Math.sqrt(Math.abs(q-v));
   returning=false;
   glide(v,ms);
  },
  stop(){
   cancelAnimationFrame(frame);stop();resize.disconnect();serial++;window.removeEventListener('resize',chooseTexture);
   events.abort();
  }
 };
}
function Wah({amount,dragging,spec}:SurfaceControl){
 const layer=useRef<HTMLSpanElement>(null);
 const rig=useRef<ReturnType<typeof connect>|null>(null);
 useLayoutEffect(()=>{
  rig.current=connect(layer.current!,amount);
  return ()=>rig.current?.stop();
 },[]);
 useLayoutEffect(()=>rig.current?.change(amount,dragging),[amount,dragging]);
 return <span className="gcb-tread" data-layer="tread" aria-hidden="true" ref={layer}
   style={place(spec.w/2-spec.x,spec.h/2-spec.y,1100,2730,spec.w,spec.h)}>
   <Rocker/>
 </span>;
}
export function CryPedal(props:SurfaceControl){
 const {spec,amount}=props;
 if(spec.visual==='gcb95-wah')return <Wah {...props}/>;
 if(spec.visual==='gcb95-mode')return <span className="gcb-mode" aria-hidden="true" data-layer="software" data-auto={amount===1}>
  <b>{props.label}</b><span data-mode-index="0">On</span><span data-mode-index="1">Auto</span>
 </span>;
 return <span aria-hidden="true" className="gcb-toe-hit"/>;
}
const front:Box={name:'toe',layer:'moving-toe',box:[133,72,894,640]};
// Separate camera at the casting's toe. The spring contact is fixed to the
// lower shell and disappears behind the lip of the moving treadle.
export function CryToe({label}:{label:string}){
 const ref=useRef<HTMLDivElement>(null);
 useLayoutEffect(()=>{
  const el=ref.current!,dialog=el.closest<HTMLElement>('.equipment-dialog')!;
  const mix=lightPair(el.querySelector('.gcb-poses')!,4);
  const clip=el.querySelector<HTMLElement>('.gcb-contact')!;
  const post=clip.querySelector<HTMLElement>('[data-layer=plunger]')!;
  function paint(){
   const q=Number(dialog.dataset.wah||0),a=degree(q)*rad;
   const height=(angle:number,y:number,z:number)=>580-10*(
    -7*Math.cos(lowView)+56*Math.sin(lowView)+y*Math.sin(angle-lowView)+z*Math.cos(angle-lowView));
   mix(q,sample=>'translateY('+ratio((height(a,163,10)-height(sample,163,10))/640)+')');
   const lip=height(a,166,3.326);
   clip.style.clipPath='inset('+ratio(lip/1160)+' 0 0 0)';
   const compression=Math.max(0,2.417+14.53+1-147*Math.sin(a)-9.99*Math.cos(a));
   post.style.transform='translateY('+ratio(10*compression/220)+')';
   el.dataset.angle=degree(q).toFixed(5);
  }
  paint();dialog.addEventListener('gcb-pose',paint);
  return ()=>dialog.removeEventListener('gcb-pose',paint);
 },[]);
 return <div ref={ref} className="gcb-inspect" role="img" aria-label={label}>
   <Poses tile={front} side={4}/>
   <span className="gcb-contact">
    <Strip id="gcb95-stem" layer="plunger" nx={1} ny={1} style={place(506,405,148,220)}/>
    <Strip id="gcb95-post" layer="thread" nx={1} ny={1} style={place(476,405,208,272)}/>
   </span>
   <Strip id="gcb95-face" layer="front-wall" nx={1} ny={1} style={place(0,565,1160,595)}/>
   <Strip id="gcb95-silk" layer="logo" nx={1} ny={1} style={place(278,669,604,323)}/>
 </div>;
}
