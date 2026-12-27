// Common material coordinates for the two Marshall cabinet sizes.
const assert=require('node:assert/strict');
const sharp=require('sharp');
const tau=2*Math.PI;
const {abs,sin,cos,min,max,sqrt,round,imul}=Math;
const sat=x=>max(0,min(1,x));
const smooth=x=>x*x*(3-2*x);
const ramp=(x,a,b)=>smooth(sat((x-a)/(b-a)));
function seed(x,y,k=0){
  let a=imul(x,1515717923)^imul(y,742796159)^k;
  a=imul(a^(a>>>13),2014449815);
  a=imul((a>>>12)^a,1028472157);
  return ((a^(a>>>15))>>>0)/2147483648-1;
}
function noise(x,y,tag){
  const i=Math.floor(x), j=Math.floor(y);
  const u=smooth(x-i),v=smooth(y-j);
  return (seed(i,j,tag)*(1-u)+seed(i+1,j,tag)*u)*(1-v)
        +(seed(i,j+1,tag)*(1-u)+seed(i+1,j+1,tag)*u)*v;
}
const sq=v=>v*v;
const peak=(x,w)=>1/sq(1+sq(x/w));
const byte=z=>max(0,min(255,round(z)));
async function script(src,output,period=false){
 const {data:mask,info}=await sharp(src).ensureAlpha().extractChannel(3).raw().toBuffer({resolveWithObject:true});
 const w=info.width,h=info.height;
 assert(w===2868&&h===1002&&info.channels===1);
 const alpha={raw:{width:w,height:h,channels:1}};
 if(period){
   // The small sixties capitals use a thinner mould. Erode the vector
   // before calculating wall height, shadows and the radius of the bevel.
   const blur=await sharp(mask,alpha).greyscale().blur(7.84).raw().toBuffer();
   for(let q=0;q<mask.length;q++)mask[q]=byte((blur[q]-170)*15.9+127.5);
 }
 const smooth=async r=>sharp(mask,alpha).greyscale().blur(r*6).raw().toBuffer();
 const rim=await smooth(period?1.06:.922),slope=await smooth(1.86),touch=await smooth(period?2:1.44),ambient=await smooth(period?6.45:4.79);
 const p=Buffer.alloc(w*h*4),shade=Buffer.alloc(w*h*4);
 const combined=(a,b)=>a+(1-a)*b;
 for(let j=40;j<h-40;j++)for(let i=32;i<w-32;i++){
   const k=i+w*j,x=i/6,y=j/6;
   const band=mask[k]/255,base=mask[k-w*(period?13:8)-2]/255,wall=mask[k-w*(period?24:14)-(period?5:3)]/255;
   const under=combined(base,wall);
   const expanded=combined(band,under);
   const hook=k-7*w-7,distant=k-(period?39:31)*w-(period?25:19);
   const light=combined(.76*touch[hook]/255,.77*ambient[distant]/255);
   const m=4*k;
   shade[m]=7;shade[m+1]=6;shade[m+2]=6;shade[m+3]=byte(light*255);
   if(!expanded)continue;
   const gx=(rim[k+3]-rim[k-3])/255;
   const gy=(rim[k+3*w]-rim[k-3*w])/255;
   const fall=(slope[k+4*w]-slope[k-4*w])/255;
   const nx=gx*1.83,ny=gy*1.83+.47*fall;
   const key=nx*.32+ny*.78;
   const level=1-rim[k]/255;
   const rough=noise(x*1.14,y*1.23,39)*1.3+seed(i,j,192)*3.1;
   const stripe=.86+y+(.141+.025*sin(x*.016))*x;
   const tone=(period?232.95:238.1)+10.3*sin(stripe*.057+1.02)+3.6*sin(.041*x+.024*y)+rough
       +5.1*peak(stripe-137,21);
   const rimlight=14.1*peak(key-.235,.14)-43*max(0,-key)-12.9*level;
   const face=tone+rimlight+max(0,key)*26.4;
   const edge=139.4+fall*97+53.3*gx+.68*rough-36*level;
   const t=band/expanded;
   const c=face*t+edge*(1-t);
   p[m]=byte(c*1.018);p[m+1]=byte(c*1.009);p[m+2]=byte(c*((period?.937:.971)+.011*sin(stripe*.056)));
   p[m+3]=byte(255*expanded);
 }
 for(const [name,bytes] of [['script',p],['script-shadow',shade]]){
  const out=await sharp(bytes,{raw:{width:w,height:h,channels:4}}).resize(period?824:w/2,period?288:h/2,{kernel:'mitchell'})
    .webp({lossless:true,effort:5}).toFile(output(name));
  console.log(name,out.size);
 }
}

module.exports={script,seed,noise,peak,sq,sat,smooth,ramp,byte,tau};
