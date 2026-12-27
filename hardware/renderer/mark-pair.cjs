// Speaker pigtail of the short chassis. Two independently wound dielectric
// jackets modelled as swept tubes with self-shadowing and a satin key.
// Run node hardware/renderer/mark-pair.cjs to rebuild just this stock part.
'use strict';
const sharp = require('sharp');
const path = require('node:path');
const scale=3, width=158*scale, height=704*scale;
const raster=Buffer.alloc(width*height*4);
const depth=new Float32Array(width*height).fill(-1e4);
const bezier=(t,a,b,c,d)=>(1-t)**3*a+3*(1-t)**2*t*b+3*(1-t)*t*t*c+t**3*d;
function centre(t){
  if(t<=1)return [bezier(t,730,703,659,643),bezier(t,546,588,590,659)];
  // The strain relief and the hanging part have matching endpoint tangents.
  const y=659+573*(t-1);
  if(y<827)return [bezier((y-659)/168,643,630.01449,620,633),y];
  if(y<1036)return [bezier((y-827)/209,633,649.17262,677,677),y];
  return [677,y];
}
const sat=x=>Math.min(1,Math.max(0,x));
const band=x=>Math.exp(-x*x);
function strand(which){
  // Each wire is wound with a constant pitch along the curve's arclength.
  let [lastX,lastY]=centre(0), distance=0;
  for(let n=0;n<=8140;n++){
    const t=2*n/8140, [x,y]=centre(t), [x1,y1]=centre(t+.001);
    const dx=x1-x,dy=y1-y, k=1/Math.hypot(dx,dy);
    distance+=Math.hypot(x-lastX,y-lastY);lastX=x;lastY=y;
    const phase=distance*2*Math.PI/44+which*Math.PI+.66;
    const curl=Math.cos(phase)*3.58;
    const a=dy*k,b=-dx*k;
    const l=x+a*curl-606,v=y+b*curl-528;
    const level=3.58*Math.sin(phase), radius=which?3.48:3.72;
    const beginX=Math.floor((l-radius)*scale),endX=Math.ceil((l+radius)*scale);
    const beginY=Math.max(0,Math.floor((v-radius)*scale)),endY=Math.min(height,Math.ceil((v+radius)*scale));
    for(let i=beginY;i<endY;i++)for(let j=beginX;j<endX;j++){
      const index=i*width+j;
      const nx=((j+.5)/scale-l)/radius,ny=((i+.5)/scale-v)/radius;
      const d=nx*nx+ny*ny;
      if(d>=1)continue;
      const nz=Math.sqrt(1-d), z=level+radius*nz;
      if(z<=depth[index])continue;
      depth[index]=z;
      const lx=nx*(-.39)+ny*(-.61)+nz*.69;
      const spec=-.247*nx-.421*ny+.872*nz;
      const silk=Math.pow(sat(spec),20);
      const bounce=band((nx*.6+ny*.8-.61)/.177);
      const contact=Math.hypot(nx*radius+2*curl*a,ny*radius+2*curl*b);
      const shade=(.48+.52*sat((level+3.58)/7.16+.38))*(.58+.42*sat((contact-1.6)/4.7));
      const key=sat(.21+.74*Math.max(lx,0)+.16*nz);
      const grain=Math.sin((i+47*j)*318.03+Math.sin(j*.215)*813);
      // On the exposed return, the darker jacket also catches the soft
      // light above the cabinet. Keep the two jackets in contact shadow.
      const reflected=which ? 0 : (8.5+11.5*band((nz-.68)/.27))*shade*sat((level+1.4)/3.7);
      const glint=(silk*42+bounce*9)*shade+reflected;
      const pigment=(which?[233,217,177]:[41,35,32]);
      for(let c=0;c<3;c++)
        raster[index*4+c]=Math.min(255,Math.round(pigment[c]*key*shade+glint+2.7+grain*1.93));
      raster[index*4+3]=255;
    }
  }
}
strand(0);strand(1);

// Match the existing rubber gland and the last section of its moulded
// cable. The hanging section is lit from upper left with a broad return
// and very weak right edge. Arclength and transverse section are distinct.
function mains(){
  const span=90*scale,rows=652*scale;
  const pixels=Buffer.alloc(span*rows*4);
  function centreline(y){
    const t=y-627;
    const a=109.5-18*(1-Math.exp(-t/113))+14*(1-Math.cos(t/159))*Math.exp(-t/1550)+.026*t;
    const u=sat((y-888)/163);
    return a+(124-a)*u*u*(3-2*u);
  }
  for(let row=0;row<rows;row++){
    const y=580+(row+.5)/scale;
    const x=centreline(y),d=(centreline(y+1)-centreline(y-1))*.5;
    const k=1/Math.hypot(d,1);
    const fall=sat((y-592)/174);
    const hot=band((y-575)/27),rad=15.28;
    const wt=sat((y-581)/30),fade=wt*wt*(3-2*wt);
    for(let i=0;i<span;i++){
      const delta=(i+.5)/scale+70-x;
      const nx=delta*k/rad;
      if(Math.abs(nx)>=1)continue;
      const nz=Math.sqrt(1-nx*nx);
      const n=(row*span+i)*4;
      const noise=Math.sin(i*53.06+row*249.3+Math.sin(i*.65+row*.34)*314.8);
      const rough=1.8*noise+1.05*Math.sin(i*12.18+Math.sin(.051*row));
      const rim=band((nx-.905)/.076);
      const silk=band((nx+.23-.075*hot+.45*(d+.15))/.291);
      const roll=band((nx+.115)/.725);
      const light=13.2+18.2*nz+13.4*roll-13*nx+
        (22+41*hot)*silk+16*rim+rough;
      const g=light*(1-.305*fall+.027*Math.sin((y-618)*.017));
      pixels[n]=Math.round(g+4-2.8*fall);
      pixels[n+1]=Math.round(g);
      pixels[n+2]=Math.round(g-6+5*fall);
      pixels[n+3]=Math.round(255*fade*sat((1-Math.abs(nx))*scale*rad));
    }
  }
  return save(pixels,span,rows,'mark-mains');
}

async function save(data,w,h,name){
  const m=await sharp(data,{raw:{width:w,height:h,channels:4}}).webp({lossless:true,effort:6})
    .toFile(path.resolve(__dirname,'../art/stock/'+name+'.webp'));
  console.log(name,m.width,m.height,m.size);
}
async function run(){
  await save(raster,width,height,'mark-pair');
  await mains();
}
run().catch(e=>{console.error(e);process.exitCode=1;});
