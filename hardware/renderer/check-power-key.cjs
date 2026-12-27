// E645 cream pushbuttons. The resting latch is pose 6, the bottom of a
// momentary press is pose 8. Check both against the released plunger.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const id='power-key';
const {side:n,columns}=require('./finishes.json')[id];
const dir=path.resolve(__dirname,'../../out/hardware');
const out=path.resolve(process.argv[2]||dir);

async function sheet(role) {
  const file=role?path.join(dir,'passes',id,role+'.webp'):
    path.join(__dirname,'../art/parts',id+'.webp');
  const {data,info}=await sharp(file).ensureAlpha().raw().toBuffer({resolveWithObject:true});
  assert.equal(columns,3);
  assert.equal(info.height,n*3);
  assert.equal(info.width,n*3);
  return data;
}

function inspect(f,[body,ink,gloss,shadow,runtime]){
  let area=0,cast=0,highlight=0,margin=n;
  const center=[0,0,0];
  let samples=0;
  for(let y=0;y<n;y++)for(let x=0;x<n;x++){
    const p=4*(n*(f%3)+x+(Math.floor(f/3)*n+y)*3*n);
    const weight=body[p+3]/255;
    area+=weight;
    cast+=shadow[p+3]*(1-weight);
    highlight+=gloss[p+1]*weight;
    assert(!ink[p+3],'Unexpected paint on plunger '+f);
    if(runtime[p+3])margin=Math.min(margin,x,y,n-x-1,n-y-1);
    if(Math.hypot(x+.5-n/2,y+.5-n/2)<.16*n) {
      samples++;
      for(let i=0;i<3;i++)center[i]+=runtime[p+i];
    }
  }
  const rgb=center.map(c=>c/samples);
  const [red,green,blue]=rgb;
  const radius=Math.sqrt(area/Math.PI)*384/n;
  const expected=106*(1-.127*f/8);
  // The exposed wall also contributes to the projected area.
  assert(Math.abs(radius-expected)<3.1,'Wrong aperture at '+f);
  assert(red>green&&green>blue+8&&green>179,'Cap went grey or dark at '+f);
  assert(margin>=2&&highlight>0&&cast>0,'Missing pass or clipping at '+f);
  return {frame:f,radius,rgb,highlight,cast,margin};
}

async function preview(runtime,d){
  // Normal .hp-button-travel insets leave a dark ring around the cap.
  const side=Math.round(d*1.48);
  const shell=Buffer.from(`<svg xmlns="http://www.w3.org/2000/svg" width="${side}" height="${side}">
    <rect width="100%" height="100%" fill="#aea79b"/>
    <circle cx="50%" cy="50%" r="${d/2}" fill="#615b54"/>
    <circle cx="50%" cy="50%" r="${d*.46}" fill="#0b0908"/></svg>`);
  const tiles=[],images=[];
  for(let f=0;f<9;f++){
    const crop=await sharp(runtime,{raw:{width:n*3,height:n*3,channels:4}})
      .extract({left:f%3*n,top:Math.floor(f/3)*n,width:n,height:n})
      .resize(side).png().toBuffer();
    const input=await sharp(shell).composite([{input:crop}]).png().toBuffer();
    tiles.push({left:side*f,top:0,input});
    images.push(await sharp(input).removeAlpha().raw().toBuffer());
  }
  const compare=f=>images[f].reduce((sum,c,i)=>sum+Math.abs(c-images[0][i]),0)/(3*d*d);
  const latched=compare(6),held=compare(8);
  assert(latched>16&&held>latched,'Indistinct press at '+d+' px');
  const input=await sharp({create:{width:side*9,height:side,channels:3,background:'#aea79b'}})
    .composite(tiles).png().toBuffer();
  return {input,side,stats:{diameter:d,latched,held}};
}

(async()=>{
  const data=await Promise.all(['body','index','specular','shadow',null].map(sheet));
  const poses=Array.from({length:9},(_,i)=>inspect(i,data));
  for(const [i,p] of poses.slice(1).entries()){
    assert(p.radius<poses[i].radius&&p.cast<poses[i].cast,'Reverse travel at '+p.frame);
  }
  assert(poses[0].rgb[1]-poses[6].rgb[1]>23,'Weak latching shadow');
  const views=await Promise.all([126,23,12].map(d=>preview(data[4],d)));
  const width=views[0].side*9;
  let height=0;
  const rows=views.map(({input,side})=>{
    const top=height;
    height+=side;
    return {input,top,left:Math.floor((width-side*9)/2)};
  });
  fs.mkdirSync(out,{recursive:true});
  await sharp({create:{width,height,channels:3,background:'#aea79b'}})
    .composite(rows).png().toFile(path.join(out,id+'-stroke.png'));
  const sizes=views.map(v=>v.stats);
  fs.writeFileSync(path.join(out,id+'-stroke.json'),JSON.stringify({poses,sizes},null,2)+'\n');
  console.log(poses.length,'poses, release to latch and full-press differences',sizes);
})().catch(err=>{console.error(err);process.exitCode=1;});
