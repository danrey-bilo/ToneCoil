import { observePixelDensity } from './pixelDensity';
import { useLayoutEffect, useRef, useState, type CSSProperties } from 'react';
import { clamp } from '../../shared/clamp';
import { axialSin, type LeadPose } from './lead';
import { lightLead } from './leadLight';
import { lightPlug } from './plugLight';
import './lead.css';

type CableState={
  pose:LeadPose;
  lag:number; lift:number; target:number;
  density:number; extension:number; last:number; frame:number;
  render?:()=>void;
};

export function StudioLead({pose,letter,frame,moving}:{
  pose:LeadPose;letter:string;frame:CSSProperties;moving:boolean;
}){
  const host=useRef<HTMLSpanElement>(null);
  const jacket=useRef<HTMLCanvasElement>(null);
  const shade=useRef<HTMLCanvasElement>(null);
  const state=useRef<CableState>({pose,lag:0,lift:0,target:0,density:1,extension:113,last:0,frame:0});
  useLayoutEffect(()=>{
    const root=host.current!,cable=jacket.current!,shadow=shade.current!;
    const reduce=matchMedia('(prefers-reduced-motion: reduce)');
    const v=state.current;
    const settle=()=>paint(true);
    function paint(timer=false){
      if(v.frame)cancelAnimationFrame(v.frame);
      v.frame=0;
      const now=performance.now(),dt=now-v.last;
      // Pointer changes draw immediately. Skip a second inertia update
      // when a browser animation tick follows in the very same frame.
      if(timer&&dt<8){v.frame=requestAnimationFrame(settle);return;}
      v.last=now;
      const snap=dt>185||reduce.matches;
      v.lag*=snap?0:Math.exp(-dt/92);
      if(Math.abs(v.lag)<.25)v.lag=0;
      v.lift=v.target+(v.lift-v.target)*(snap?0:Math.exp(-dt/49));
      if(Math.abs(v.lift-v.target)<.035)v.lift=v.target;
      lightLead(cable,shadow,v.pose,v.density,v.lag,v.lift,v.extension);
      if(v.lag||v.lift!==v.target)v.frame=requestAnimationFrame(settle);
    }
    const study=root.closest<HTMLElement>('.cabinet-preview .equipment-viewport');
    function measure(){
      const {width,height,bottom}=root.getBoundingClientRect();
      if(!width)return;
      // In a narrow window the enlarged cabinet may still fit vertically.
      // Let the cord fill the gap without adding an empty pan range.
      const pane=root.closest<HTMLElement>('.equipment-dialog .equipment-viewport[data-magnified=true]');
      if(study){
        const space=Math.max(0,(study.getBoundingClientRect().height-height)/2);
        root.style.setProperty('--under-cabinet',space+'px');
      }
      if(pane&&root.closest('[data-baffle=satch-60],[data-baffle=satch-green],[data-baffle=hiwatt-cab],[data-baffle=mesa-cab]')){
        // Preserve subpixels through the final compositing step at fractional DPI.
        const space=Math.max(0,(pane.getBoundingClientRect().height-height)/2);
        root.style.setProperty('--under-cabinet',space+'px');
      }
      root.style.setProperty('--free-lead',Math.max(32,window.innerHeight-bottom+18)+'px');
      const extension=clamp(48+Math.ceil((window.innerHeight-bottom)*1000/width),113,2800);
      const density=clamp(Math.round(width*devicePixelRatio*.00122*10)/10,.82,2.65);
      if(v.density===density && v.extension===extension && v.last)return;
      v.density=density;
      v.extension=extension;
      paint();
    }
    v.render=paint;
    measure();
    const observer=new ResizeObserver(measure);
    const stop = observePixelDensity(measure);
    window.addEventListener('resize',measure);
    observer.observe(root);
    if(study)observer.observe(study);
    return ()=>{
      v.render=undefined;
      v.last=0;
      observer.disconnect();
      stop();
      window.removeEventListener('resize',measure);
      if(v.frame)cancelAnimationFrame(v.frame);
    };
  },[]);
  const {x,y,angle}=pose;
  useLayoutEffect(()=>{
    const v=state.current;
    if(v.last && v.pose.x===x && v.pose.y===y && v.pose.angle===angle && v.target===Number(moving))return;
    if(moving)v.lag=clamp(v.lag+(v.pose.x-x)*.47+(v.pose.y-y)*.08*pose.sign,-22,22);
    else if(!v.target)v.lag=0;
    v.pose=pose;
    v.target=Number(moving);
    v.render?.();
  },[x,y,angle,moving]);
  return <span ref={host} aria-hidden="true" className="hp-cable hp-lead" data-layer="cable" data-lead={letter} style={frame}>
    <canvas data-layer="cable-shadow" ref={shade}/>
    <canvas data-layer="sheath" ref={jacket}/>
  </span>;
}

export function StudioPlug({pose,letter}:{pose:LeadPose;letter:string}){
  const metal=useRef<HTMLCanvasElement>(null);
  const tape=useRef<HTMLCanvasElement>(null);
  const {length,width,barrel,collar,sign,angle,unit}=pose;
  const w=7000*unit/width;
  const setback=66-length/unit;
  const pad=pose.axial?Math.ceil(axialSin*pose.tape/2+1):0;
  const ratio=100*unit/(width*140/348);
  const scale=width/348/unit;
  const [folded,setFolded]=useState(false);
  useLayoutEffect(()=>{
    const body=tape.current?.closest('.equipment-body');
    if(!pose.flag||!body)return;
    const measure=()=>setFolded(body.clientWidth<540);
    measure();
    const observer=new ResizeObserver(measure);
    observer.observe(body);
    return ()=>observer.disconnect();
  },[pose.flag]);
  const tag=folded&&pose.flag;
  useLayoutEffect(()=>{lightPlug(metal.current!,tape.current!,pose,letter,tag);},[letter,sign,angle,pose.tape,pose.taper,pose.axial,pose.bore,tag]);
  return <>
    <canvas ref={metal} data-layer="connector" className="hp-connector"
      style={{left:(barrel-setback/scale)/3.48+'%',width:w+'%',height:ratio*29+'%'}}/>
    <canvas ref={tape} data-layer="collar" className="hp-id-tape"
      data-folded={tag||undefined}
      style={tag?{left:'calc('+((collar-(pose.axial?pad*.57:0)/scale)/3.48)+'% - 8px)',width:16,height:40}
        :{left:(collar-(10.5+pad)/scale)/3.48+'%',width:(21+pad)*100*unit/width+'%',height:ratio*(pose.tape+3)+'%'}}/>
  </>;
}
