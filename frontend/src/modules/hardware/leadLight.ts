import type { LeadPose, Section } from './lead';
import { layLead } from './lead';
import { clamp } from '../../shared/clamp';

const unit=(t:number)=>Math.max(0,Math.min(1,t));
const mix=(a:number,b:number,q:number)=>a+(b-a)*q;
const gauss=Float32Array.from({length:2048},(_,i)=>Math.exp(-i*i/(512*512)));
const lobe=(t:number)=>{const index=(Math.abs(t)*512+.5)|0;return index<2048?gauss[index]:0;};
function soften(t:number){const a=unit(t);return a*a*(3-2*a);}
function fleck(x:number,y:number) {
  let bits=Math.imul(x,91657211)^Math.imul(y,1604813);
  bits=Math.imul(bits^(bits>>>16),0x45d9f3b);
  return ((bits^(bits>>>14))&1023)/1023-.5;
}

type Span = {x:number;y:number;width:number;height:number;density:number};
export function leadBounds(path:Section[],density:number,last=path[path.length-1].y):Span{
  let left=Infinity,right=-Infinity;
  for(const p of path){if(p.y>last)break;left=Math.min(left,p.x);right=Math.max(right,p.x);}
  const x=Math.floor((left-26)*density),y=Math.floor(path[0].y*density);
  // Snap the buffer size, not the connector. Keep allocation stable while
  // the user drags a few pixels. Never allocate a cabinet-size canvas.
  const width=Math.ceil(((right+49)*density-x)/48)*48;
  const height=Math.ceil((last*density-y+4)/48)*48;
  return {x,y,width,height,density};
}

const buffers=new WeakMap<HTMLCanvasElement,ImageData>();
function raster(canvas:HTMLCanvasElement,box:Span,depth:number) {
  const {width:w,height:h,x,y,density}=box;
  if(canvas.width!==w)canvas.width=w;
  if(canvas.height!==h)canvas.height=h;
  const k=.1/density;
  const css=canvas.style;
  css.width=(w*k)+'%';
  css.height='auto';
  css.left=(x*k)+'%';
  css.top=(y*k*1000/depth)+'%';
  const ctx=canvas.getContext('2d')!;
  let frame=buffers.get(canvas);
  if(!frame||frame.width!==w||frame.height!==h){
    frame=ctx.createImageData(w,h);
    buffers.set(canvas,frame);
  } else frame.data.fill(0);
  return {ctx,frame};
}

// The shadow is deliberately low frequency. Its own small surface follows
// the projected centreline and needs no supersampling, even at full zoom.
function shadeLead(shadow:HTMLCanvasElement,path:Section[],pose:LeadPose,density:number,lift:number){
  const area=leadBounds(path,clamp(density*.414,.53,.98),pose.depth+2);
  const {ctx,frame}=raster(shadow,area,pose.depth);
  const {x,y,width,height}=area;
  const inv=1/area.density;
  let segment=0;
  let prev=path[0].y+11*(1+lift*.43);
  const penumbra=(p:Section)=>1+lift*.43+soften(p.distance/170)*.32;
  let next=path[1].y+11*penumbra(path[1]);
  for(let row=0;row<height;row++){
    const py=(row+y+.5)*inv;
    if(py<prev)continue;
    if(py>pose.depth-4)break;
    while(next<py && segment+2<path.length){
      prev=next;
      segment++;
      const step=path[segment+1];
      next=step.y+11*penumbra(step);
    }
    const p0=path[segment],p1=path[segment+1],f=unit((py-prev)/(next-prev));
    const dist=mix(p0.distance,p1.distance,f);
    const standOff=1+lift*.43+soften(dist/170)*.32;
    const origin=mix(p0.y,p1.y,f);
    const falloff=(1-soften((origin-pose.depth+43)/28))*soften((dist+5)/12)/standOff;
    if(falloff<.001)continue;
    const castX=(mix(p0.x,p1.x,f)+7*standOff)*area.density-x-.5;
    const k=Math.cos(mix(p0.heading,p1.heading,f))*inv/(7.6*standOff);
    const half=2.35/k;
    const start=Math.max(0,Math.floor(castX-half)),end=Math.min(width,Math.ceil(castX+half));
    for(let i=start;i<end;i++){
      const u=(i-castX)*k;
      const a=falloff*(.54*lobe(.932*u)+.13*lobe(1.78*u));
      const off=4*(row*width+i);
      frame.data[off]=5;frame.data[off+1]=3;frame.data[off+2]=2;frame.data[off+3]=255*a;
    }
  }
  ctx.putImageData(frame,0,0);
}

// Sample an actual circular section, including the component of its normal
// along the optical axis. Keep the key and both low fill cards fixed in the
// studio. They do not follow the tangent of the lead.
export function lightLead(jacket:HTMLCanvasElement,shadow:HTMLCanvasElement,
  pose:LeadPose,density:number,lag:number,lift:number,extension=113){
  const path=layLead(pose,lag,extension);
  const box=leadBounds(path,density);
  const skin=raster(jacket,box,pose.depth);
  shadeLead(shadow,path,pose,density,lift);
  const {width,x,y}=box;
  const coat=skin.frame.data;
  const {depth,sign}=pose;
  const stop=pose.depth+extension;
  const inv=1/density;
  let segment=0;
  for(let row=0;row<box.height;row++){
    const py=(row+y+.5)*inv;
    if(py>stop)break;
    while(path[segment+1] && path[segment+1].y<py)segment++;
    const p0=path[segment],p1=path[segment+1];
    if(!p1)break;
    const t=unit((py-p0.y)/(p1.y-p0.y));
    const cx=mix(p0.x,p1.x,t);
    const heading=mix(p0.heading,p1.heading,t);
    const z=mix(p0.depthSlope,p1.depthSlope,t);
    const ny=Math.cos(heading),nx=Math.sin(heading);
    const dist=mix(p0.distance,p1.distance,t);
    const radius=mix(p0.radius,p1.radius,t);
    const contact=unit(dist/22);
    const low=soften((py-depth+67)/82);
    const fade=1-soften((py-stop+29)/24);
    const sheen=1-.28*low;
    const centre=cx*density-x-.5;
    const half=(radius*density+1)/ny;
    const first=Math.max(0,Math.floor(centre-half)),last=Math.min(width,Math.ceil(centre+half));
    const uz=Math.sqrt(1-z*z);
    for(let k=first;k<last;k++){
      const delta=(k-centre)*inv;
      const across=delta*ny;
      const opacity=unit(.5+density*(radius-Math.abs(across)))*fade;
      if(opacity<.001)continue;
      const u=clamp(across/radius,-1,1);
      const center=Math.sqrt(Math.max(0,1-u*u));
      const xx=u*ny-center*z*nx, yy=-u*nx-center*z*ny, zz=center*uz;
      const sv=dist+delta*nx;
      const q=(u+1)*16;
      const grain=fleck(Math.floor(sv*1.4),Math.floor(q));
      const roll=fleck(Math.floor(sv/15),Math.floor(q));
      const rubber=.79+.08*Math.sin(sv*.041+sign*2)+.18*roll+.13*grain;
      const ld=unit(.809*zz-.41*xx-.42*yy);
      const key=zz*.932-.327*xx-.157*yy;
      const top=lobe((key-1)/.037);
      const rim=lobe((xx-.837)/.12)*unit(.6-.29*yy);
      const facing=unit(.92*zz+.23*xx);
      const edge=1-center;
      const level=(10.7+17.9*ld+3*facing+rubber*(42*top+25*rim)+
        5.7*grain+2.45*roll+3.4*edge)*sheen*(.59+.41*contact);
      const offset=4*(row*width+k);
      coat[offset]=level*.983+.7;
      coat[offset+1]=level*.986;
      coat[offset+2]=level*1.017+.54;
      coat[offset+3]=opacity*255;
    }
  }
  skin.ctx.putImageData(skin.frame,0,0);
}
