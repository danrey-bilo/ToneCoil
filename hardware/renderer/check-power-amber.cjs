// Compare the unpowered amber cap with the adjacent black cap, frame by
// frame. Neither the live filament nor the I/O legend is baked here.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const profiles=require('./finishes.json');
const dir=path.resolve(__dirname,'../../out/hardware');
const output=path.resolve(process.argv[2]||dir);
const amber='power-amber',black='v3-power';

async function sheet(id,role) {
  const {side:n,columns}=profiles[id];
  const filename=role?path.join(dir,'passes',id,role+'.webp'):
    path.join(__dirname,'../art/parts',id+'.webp');
  const {data,info}=await sharp(filename).ensureAlpha().raw().toBuffer({resolveWithObject:true});
  assert.equal(columns,5);
  assert.equal(info.height,5*n);
  assert.equal(info.width,5*n);
  return {data,n};
}

function frame({n,data},f,channel=3){
  const offset=4*(n*(f%5)+n*n*5*Math.floor(f/5))+channel;
  return (x,y)=>data[offset+4*(x+y*5*n)];
}

function bounds(sheet,f){
  const {n}=sheet;
  const alpha=frame(sheet,f);
  const box=[n,n,-1,-1];
  for(let y=0;y<n;y++)for(let x=0;x<n;x++){
    if(alpha(x,y)<128)continue;
    box[0]=Math.min(box[0],x);
    box[1]=Math.min(box[1],y);
    box[2]=Math.max(box[2],x+1);
    box[3]=Math.max(box[3],y+1);
  }
  return box.map(x=>(x/n-.5)*384);
}

function inspect(f,{cap,reference,ink,gloss,atlas}){
  const {n}=cap;
  const lens=bounds(cap,f),rocker=bounds(reference,f);
  const delta=Math.max(...rocker.map((x,i)=>Math.abs(x-lens[i])));
  assert(delta<2.1,'Paddle outline diverges from black switch at '+f);
  const mark=frame(ink,f),pixel=frame(atlas,f),reflection=frame(gloss,f,2);
  const red=frame(cap,f,0),green=frame(cap,f,1),blue=frame(cap,f,2);
  let sum=0,moment=0,margin=n;
  const texture=[];
  for(let y=0;y<n;y++)for(let x=0;x<n;x++) {
    assert(!mark(x,y),'Duplicate legend at '+f);
    if(pixel(x,y))margin=Math.min(margin,x,y,n-x-1,n-y-1);
    const u=((x+.5)/n-.5)*384,v=((y+.5)/n-.5)*384;
    if(Math.abs(u)<34&&Math.abs(v)<109) {
      const weight=(reflection(x,y)/255)**4;
      sum+=weight;moment+=weight*v;
    }
    if(y===n/2 && Math.abs(u)<48) {
      assert(red(x,y)>green(x,y)*1.5&&green(x,y)>blue(x,y)*2,'Lost amber at '+f);
      texture.push(green(x,y));
    }
  }
  // The lens has eleven to twelve full prisms across this sample strip.
  const count=texture.filter((v,i)=>v>texture[i-1]&&v>=texture[i+1]&&v>texture[i-2]+3).length;
  assert(count>=9&&count<=13,'Prisms missing at '+f);
  assert(margin>=2&&sum>0,'Missing reflection or clipped shadow at '+f);
  return {frame:f,lens,rocker,delta,highlight:moment/sum,margin,count};
}

(async()=>{
  const [cap,reference,ink,gloss,atlas]=await Promise.all([
    sheet(amber,'body'),sheet(black,'body'),sheet(amber,'index'),sheet(amber,'specular'),sheet(amber)]);
  const poses=Array.from({length:25},(_,f)=>inspect(f,{cap,reference,ink,gloss,atlas}));
  const steps=poses.slice(1).map((p,i)=>poses[i].highlight-p.highlight);
  assert(steps.every(d=>d>0&&d<14),'Reflection moved abruptly or reversed '+steps);
  assert(poses[0].highlight>80&&poses[24].highlight< -80,'Reflection missed the stops');
  fs.mkdirSync(output,{recursive:true});
  fs.writeFileSync(path.join(output,amber+'-stroke.json'),JSON.stringify({poses,steps},null,2)+'\n');
  const {n}=atlas;
  await sharp(atlas.data,{raw:{width:5*n,height:5*n,channels:4}}).flatten({background:'#161518'})
    .png().toFile(path.join(output,amber+'-stroke.png'));
  console.log(poses.length,'poses, peak outline error',Math.max(...poses.map(x=>x.delta)),
    'model units, min margin',Math.min(...poses.map(x=>x.margin)),'pixels');
})().catch(err=>{console.error(err);process.exitCode=1;});
