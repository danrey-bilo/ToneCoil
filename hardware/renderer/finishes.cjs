// Authoring textures are generated in their own coordinate system. They are
// independent of stamping, part centres, faceplate gradients and package data.
const sharp=require('sharp');
const path=require('node:path');
const fs=require('node:fs');
const out=path.join(__dirname,'../art/stock');
fs.mkdirSync(out,{recursive:true});
let seed=37927;
const random=()=>((seed=Math.imul(seed,1664525)+1013904223>>>0)/4294967296)-.5;
const n=512;
const lattice=Float32Array.from({length:n*n},random);
function noise(x,y) {
  const offset=(Math.floor(x)&511)+n*(Math.floor(y)&511);
  return lattice[offset];
}
function sample(x,y,m=1) {
  const px=x/m,py=y/m, ax=px-Math.floor(px),ay=py-Math.floor(py);
  const a=noise(px,py)*(1-ax)+noise(px+1,py)*ax;
  const b=noise(px,py+1)*(1-ax)+noise(px+1,py+1)*ax;
  return a*(1-ay)+b*ay;
}
function brushed(x,y) {
  const fibre=(step)=>{
    const left=Math.floor(x/step);
    const index=x/step-left;
    return noise(left,y)*(1-index)+noise((left+1)%(n/step),y)*index;
  };
  return noise(x,y)*.22+fibre(256)*.24+fibre(64)*.32+fibre(16)*.36+fibre(8)*.16+sample(x,y,4)*.08;
}
function crinkle(x,y){
  const pos=(dx,dy)=>sample(x+dx,y+dy,2)*.34+sample(x+dx,y+dy,4)*.46+sample(x+dx,y+dy,8)*.18;
  return (pos(-1,-1)-pos(1,1))*.87+noise(x,y)*.23+sample(x,y,16)*.06;
}
function cloth(x,y){
  const a=2*Math.PI/8;
  const sign=((x>>3)+(y>>3))%2;
  const dent=sign?Math.sin(y*a):Math.sin(x*a);
  const warp=sign?Math.sin((x+1)*a):Math.sin((y+1)*a);
  return dent*.26+warp*.13+noise(x,y)*.17;
}
async function tile(name,field) {
  const buf=Buffer.alloc(n*n*4);
  for(let y=0;y<n;y++)for(let x=0;x<n;x++){
    const p=(y*n+x)*4;
    const value=field(x,y);
    buf[p]=buf[p+1]=buf[p+2]=value>0?255:0;
    buf[p+3]=Math.min(255,Math.round(188*Math.abs(value)));
  }
  await sharp(buf,{raw:{width:n,height:n,channels:4}}).webp({quality:86,alphaQuality:90})
    .toFile(path.join(out,name+'.webp'));
}
Promise.all([tile('brush',brushed),tile('paint',crinkle),tile('weave',cloth)]).catch(e=>{console.error(e);process.exitCode=1;});
