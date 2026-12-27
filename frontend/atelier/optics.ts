import { useEffect, useState } from 'react';
import { compose } from '../../hardware/renderer/compose.cjs';
export const layers=['shadow','body','index','specular'] as const;
export type Light=typeof layers[number];
export type Finish = {side:number;columns?:number;index:number;shadow:number;highlight:number;tint:number[]};
export type Settings=Pick<Finish,'shadow'|'highlight'|'index'|'tint'>;
export function settings({shadow,index,highlight,tint}:Finish):Settings{
  return {shadow,index,highlight,tint:[...tint]};
}
export type Plate = {id:string; images:HTMLImageElement[]};
type EventPacket = {id:string;images:Record<Light,string>};

export function usePlate(id:string) {
  const [plate,setPlate]=useState<Plate>();
  const [failed,setFailed]=useState(false);
  useEffect(()=>{
    if(!Object.hasOwn(window.ToneCoilArt.finishes,id)||!/^[a-z0-9-]+$/.test(id))return;
    setFailed(false);
    setPlate(undefined);
    let valid=true;
    async function read(event:Event){
      const packet=(event as CustomEvent<EventPacket>).detail;
      if(packet.id!==id)return;
      try{
        const images=await Promise.all(layers.map(async name=>{
          const image=new Image();
          image.src=packet.images[name];
          await image.decode();
          return image;
        }));
        if(valid)setPlate({id,images});
      }catch{if(valid)setFailed(true);}
    }
    const script=document.createElement('script');
    window.addEventListener('tc-part',read);
    script.src='plates/'+id+'.js';
    script.onerror=()=>{if(valid)setFailed(true);};
    document.head.appendChild(script);
    return ()=>{
      valid=false;
      window.removeEventListener('tc-part',read);
      script.remove();
    };
  },[id]);
  return {failed,plate:plate?.id===id?plate:undefined};
}

export function pixels(plate:Plate,frame:number,source:Finish){
  const {side,columns=8}=source;
  const left=frame%columns*side,top=Math.floor(frame/columns)*side;
  const cell=document.createElement('canvas');
  cell.width=side;
  cell.height=side;
  const ctx=cell.getContext('2d',{willReadFrequently:true})!;
  return plate.images.map(img=>{
    ctx.clearRect(0,0,side,side);
    ctx.drawImage(img,left,top,side,side,0,0,side,side);
    return ctx.getImageData(0,0,side,side).data;
  });
}
export function paint(target:HTMLCanvasElement,passes:ReturnType<typeof pixels>,
    source:Finish,frame:number,settings:Settings,solo?:Light) {
  const {side,columns}=source;
  const bitmap=solo?passes[layers.indexOf(solo)]:compose(passes,settings);
  const buffer=document.createElement('canvas');
  buffer.width=buffer.height=side;
  buffer.getContext('2d')!.putImageData(new ImageData(bitmap,side,side),0,0);
  target.width=target.height=side;
  const output=target.getContext('2d')!;
  output.translate(side/2,side/2);
  if(!columns)output.rotate((frame/32-1)*Math.PI);
  output.drawImage(buffer,-side/2,-side/2);
}
export function decodeFinish(packet:unknown) {
  if(typeof packet!=='object' || !packet || !('format' in packet) || packet.format!=='tonecoil-finish/1' ||
     !('id' in packet) || typeof packet.id!=='string' || !Object.hasOwn(window.ToneCoilArt.finishes,packet.id) ||
     !('finish' in packet) || !packet.finish || typeof packet.finish!=='object')throw new Error('Нужен файл освещения ToneCoil');
  const {shadow,highlight,index,tint}=packet.finish as Settings;
  const scaled=(n:number)=>Number.isFinite(n) && n>=0 && n<=2;
  if(![shadow,highlight,index].every(scaled) || !Array.isArray(tint)||tint.length!==3 || !tint.every(scaled))
    throw new Error('Коэффициент материала вне диапазона');
  return {id:packet.id,finish:{shadow,highlight,index,tint}};
}
