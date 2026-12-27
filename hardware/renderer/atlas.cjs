// Production is baked offline. Authoring passes are lossless and stay editable.
// node atlas.cjs crown [--draft | --from-layers]   or   node atlas.cjs --all
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const {execFileSync}=require('node:child_process');
const sharp=require('sharp');
const profiles=require('./finishes.json');
const root=path.resolve(__dirname,'../..');
const output=path.join(root,'out/hardware');
const art=path.join(root,'hardware/art/parts');
const classic=path.join(root,'collections/tweed-custom/art/hardware');
const source=path.join(output,'passes');
const flags=new Set(process.argv.slice(2));
const draft=flags.has('--draft');
const recompose=flags.has('--from-layers');
const program=path.join(output,process.platform==='win32'?'render.exe':'render');
const names=['shadow','body','index','specular'];
const {compose}=require('./compose.cjs');
const proof=[-118.125,-50.625,0,45,123.75];
const lights=Array.from({length:64},(_,i)=>i*360/64-180);
const raw=(width,height=width)=>({width,height,channels:4});
function pack(source,side,cols,rows,pass) {
  const plane=side*side*4;
  const result=Buffer.alloc(plane*cols*rows);
  for(let i=0;i<rows*cols;i++){
    const start=plane*(4*i+pass);
    for(let row=0;row<side;row++){
      const left=((Math.floor(i/cols)*side+row)*cols+i%cols)*side*4;
      source.copy(result,left,start+row*side*4,start+(row+1)*side*4);
    }
  }
  return result;
}

async function make(id) {
  const profile=profiles[id];
  assert(profile,'Unknown part '+id);
  const side=draft?256:profile.side;
  const folder=path.join(source,id);
  const rotary=!profile.columns;
  const columns=rotary?(draft?proof.length:8):profile.columns;
  // Fast physical sample at five evenly spaced stops for switch review.
  const count=draft && !rotary && columns===5 && flags.has('--stops') ? columns : columns*columns;
  const angles=rotary?(draft?proof:lights):
    Array.from({length:count},(_,i)=>count===1?.5:i/(count-1));
  const rows=angles.length/columns;
  const size=raw(side*columns,side*rows);
  let layers=[];
  if(recompose){
    assert(!draft);
    for(const name of names) {
      const link=path.join(folder,name+'.webp');
      const {data,info}=await sharp(link).ensureAlpha().raw().toBuffer({resolveWithObject:true});
      assert(info.width===size.width&&info.height===size.height,name+' format mismatch');
      layers.push(data);
    }
  } else {
    const filename=path.join(output,id+(draft?'-draft':'')+'.rgba');
    execFileSync(program,[id,filename,side,angles.length,draft||side>640?2:3,
      draft?8:profile.samples??28,draft?12:28,...angles],{stdio:'inherit'});
    const bytes=fs.readFileSync(filename);
    assert.equal(bytes.length,side*side*angles.length*16);
    fs.unlinkSync(filename);
    if(!draft)fs.mkdirSync(folder,{recursive:true});
    for(const [i,name] of names.entries()){
      const data=pack(bytes,side,columns,rows,i);
      if(!draft)await sharp(data,{raw:size}).webp({lossless:true,effort:3}).toFile(path.join(folder,name+'.webp'));
      layers.push(data);
    }
  }
  const pixels=Buffer.from(compose(layers,profile).buffer);
  if(!draft) {
    const target=profile.tweed?classic:art;
    fs.mkdirSync(target,{recursive:true});
    const buffer=await sharp(pixels,{raw:size}).webp({quality:96,alphaQuality:99,effort:5,smartSubsample:true}).toBuffer();
    fs.writeFileSync(path.join(target,id+'.webp'),buffer);
    console.log(id,buffer.length,'bytes');
  }
  // Proofs turn the solid and its reflected environment together into panel space.
  const cards=[];
  for(const [i,deg] of proof.entries()){
    const n=rotary?angles.indexOf(deg):Math.round(i*(count-1)/(proof.length-1));
    const square=await sharp(pixels,{raw:size}).extract({left:n%columns*side,top:Math.floor(n/columns)*side,width:side,height:side}).png().toBuffer();
    const {data,info}=await sharp(square).rotate(rotary?deg:0,{background:'#00000000'}).raw().toBuffer({resolveWithObject:true});
    const input=await sharp(data,{raw:info})
      .extract({left:Math.floor((info.width-side)/2),top:Math.floor((info.height-side)/2),width:side,height:side})
      .resize(256).flatten({background:i%2?'#494444':'#aba49f'}).png().toBuffer();
    cards.push({input,top:0,left:i*256});
  }
  await sharp({create:{width:256*proof.length,height:256,channels:3,background:'#121212'}})
    .composite(cards).png().toFile(path.join(output,id+(draft?'-draft':'')+'.png'));
}
async function run(){
  const ids=flags.has('--all')?Object.keys(profiles):[...flags].filter(k=>!k.startsWith('--'));
  assert(ids.length>0,'Choose one or more part names or --all');
  for(const id of ids)await make(id);
}
run().catch(e=>{console.error(e);process.exitCode=1;});
