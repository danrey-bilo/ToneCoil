// Build the 5150 grille in its own object space. Pixel samples belong to
// the SAME continuous sheet even across the two signs and the lit valves.
// node hardware/renderer/peavey-stock.cjs
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const source=path.resolve(__dirname,'../sources/sj50');
const stock=path.resolve(__dirname,'../art/stock');
sharp.concurrency(1);
const limit=x=>Math.min(1,Math.max(0,x));
const ramp=(a,b,x)=>{const v=limit((x-a)/(b-a));return v*v*(3-2*v)};
const bell=x=>Math.exp(-x*x);
const raw=(width,height)=>({width,height,channels:4});
function jitter(x,y){
 let id=(Math.imul(x,11927)^Math.imul(y,55169))|0;
 id=Math.imul(id^(id>>>14),0x5c36a98f);
 id=Math.imul(id^(id>>>9),0x1bced655);
 return (id^(id>>>17))/2147483648;
}

// Flat top punch. Alternate half columns share an edge. A small radius
// where the cutters meet catches a narrow strip of light along each side.
const pitch=20.19,cs=Math.sqrt(.75),stride=pitch*cs,origin=800-41*stride;
const inner=pitch*.4202,fillet=1.68;
function sample(x,y) {
 const n=Math.round((x-origin)/stride);
 const row=(y-150)/pitch-(n&1)*.5;
 const col=(x-origin)/stride;
 let u=x-origin-n*stride,v=(row-Math.round(row))*pitch;
 if(Math.abs(u)*cs+Math.abs(v)*.5>pitch*.5) {
    u-=Math.sign(u)*stride;
    v-=(v>0?1:-1)*pitch*.5;
 }
 const a=Math.abs(u),b=Math.abs(v),e=inner-fillet;
 const dx=Math.max(0,a-e/(2*cs)),dy=b-e;
 const t=Math.max(0,a-e/cs),h=Math.max(0,b);
 let d,gx,gy;
 if(dx>0 && dy*cs>dx*.5){
    d=Math.sqrt(dx*dx+dy*dy);
    gx=dx/d;gy=dy/d;d-=fillet;
 } else if(t>0 && h<t*.5/cs) {
    d=Math.sqrt(t*t+h*h);
    gx=t/d;gy=h/d;d-=fillet;
 } else if(b*.5>=a*cs) {d=b-inner;gx=0;gy=1;}
 else{ d=a*cs+b*.5-inner;gx=cs;gy=.5; }
 return [d,gx*Math.sign(u),gy*Math.sign(v),col,row];
}
async function sheet(){
 const factor=2.5;
 const width=1480*factor,height=300*factor;
 const bytes=Buffer.alloc(width*height*4);
 for(let j=0;j<height;j++)for(let i=0;i<width;i++){
   const x=(i+.5)/factor+60,y=(j+.5)/factor+109;
   const [d,nx,ny,col,row]=sample(x,y);
   if(d<-.24)continue;
   const alpha=ramp(-.24,.24,d);
   const upper=.875+.125*Math.sin(x*.0061+y*.0018);
   const cast=.63+.37*ramp(114,158,y);
   const bevel=ramp(-.03,.65,d);
   const fibre=1+.096*jitter(i,j)+.047*jitter(i>>2,j>>1);
   const window=bell((y-217-.057*(x-849))/116);
   const reflection=bell((x-347)/198)+.7*bell((x-1099)/284);
   const ambient=(.82+.13*window+.21*reflection)*upper*cast;
   const facet=Math.max(0,.37*nx+.927*ny);
   const key=facet*facet;
   const rim=Math.max(0,.88*nx+.473*ny);
   const roll=bell((d-.866)/.407);
   const tilt=.569+.431*window;
   const luma=((6+18*bevel)+(15.3*facet+6.6*rim)*bevel+
        roll*(14*rim+61*key)*tilt+bevel*2.7*jitter(Math.round(col),Math.round(row)))*ambient*fibre;
   const off=4*(i+j*width);
   bytes[off]=Math.round(luma*.97);bytes[off+1]=Math.round(luma*.997);bytes[off+2]=Math.round(luma*1.07);
   bytes[off+3]=Math.round(alpha*255);
 }
 return sharp(bytes,{raw:raw(width,height)});
}
async function backing(){
 // Set the painted type a little behind the punched steel. The front
 // lip is one physical sheet, the softer projected shadow is separate.
 const factor=2;
 const [left,top]=[60,109],width=1480*factor,height=300*factor;
 const bytes=Buffer.alloc(width*height*4);
 for(let j=0;j<height;j++)for(let i=0;i<width;i++){
   const x=(i+.5)/factor+left,y=(j+.5)/factor+top;
   // A shadow cannot end at the edge of a cropped sticker. Model falloff
   // from the two mounting planes to the recessed return, for every cell.
   const main=ramp(533,602,x)*ramp(1038,961,x)*ramp(153,196,y)*ramp(346,303,y);
   const name=ramp(1080,1151,x)*ramp(1514,1441,x)*ramp(287,330,y)*ramp(401,370,y);
   const [key]=sample(x-1.08,y-1.67);
   const [ao]=sample(x,y);
   const value=(.148+.8*main+.318*name)*(.23*ramp(-4.05,-.09,ao)+.316*ramp(-3.17,.37,key));
   const off=4*(i+j*width);
   bytes[off+3]=Math.round(255*value);
 }
 return sharp(bytes,{raw:raw(width,height)});
}

// The matte provided with the bare vinyl has a nearly transparent mist
// in the air (A~3) and almost-opaque steel (A~252). Calibrate coverage
// before scaling so an outgoing patch wire cannot tint black end guards.
// Do not change the colour or the position of the antialiased edge.
async function caseMatte(input) {
 const {data,info:{width,height}}=await input.ensureAlpha().raw().toBuffer({resolveWithObject:true});
 for(let i=3;i<data.length;i+=4){
   const a=data[i];
   data[i]=a<128?Math.round(128*limit((a-7)/121)):Math.round(128+127*limit((a-128)/109));
 }
 return sharp(data,{raw:raw(width,height)});
}
async function make(){
 const layers=[
   ['pv-shell','head-mint.png',2039,771],
   ['pv-jack','input-jack.png',1254,1254,282],
   ['pv-tubes','valves.png',2172,724,1632],
   ['pv-script','signature.svg',938,426,670]
 ];
 for(const [name,file,w,h,side] of layers){
    let src=sharp(path.join(source,file),{density:72});
    const m=await src.metadata();
    assert.equal(m.width,w);assert.equal(m.height,h);
    if(name==='pv-shell')src=await caseMatte(src);
    if(side)src.resize(side);
    const target=path.join(stock,name+'.webp');
    const info=await src.webp(name==='pv-jack'||name==='pv-script'
      ?{lossless:true,effort:5}
      :{quality:96,alphaQuality:99,smartSubsample:true,effort:5}).toFile(target);
    console.log(name,info.width,info.height,info.size);
 }
 const shadow=await backing();
 console.log('pv-depth',(await shadow.webp({lossless:true,effort:5}).toFile(path.join(stock,'pv-depth.webp'))).size);
 const mesh=await sheet();
 const info=await mesh.webp({quality:96,alphaQuality:100,effort:5}).toFile(path.join(stock,'pv-mesh.webp'));
 console.log('pv-mesh',info.width,info.height,info.size);
}
if(require.main===module)make().catch(e=>{console.error(e);process.exitCode=1});
module.exports={sample,origin,stride,pitch};
