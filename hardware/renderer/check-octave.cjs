// Check the cached optical travel, in addition to the logical click tests.
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const sharp=require('sharp');
const root=path.resolve(__dirname,'../..');
const output=path.resolve(process.argv[2]||path.join(root,'out/atelier-checks'));
const profiles=require('./finishes.json');
const {plunger}=require('./test-plunger.cjs');
async function lever(){
 const id='octave-voice',S=profiles[id].side;
 const {data,info}=await sharp(path.join(root,'hardware/art/parts/'+id+'.webp')).ensureAlpha().raw().toBuffer({resolveWithObject:true});
 assert.equal(info.width,S*5);assert.equal(info.height,S*5);
 const at=(f,x,y)=>4*((y+Math.floor(f/5)*S)*info.width+(f%5)*S+x);
 const outlines=[],frames=[];
 let margin=S;
 for(let f=0;f<25;f++){
   let l=S,r=0,top=S,bottom=0;
   for(let y=0;y<S;y++)for(let x=0;x<S;x++){
     const a=data[at(f,x,y)+3];
     if(!a)continue;
     margin=Math.min(margin,x,y,S-1-x,S-1-y);
     if(a<249)continue;
     l=Math.min(l,x);r=Math.max(r,x);top=Math.min(top,y);bottom=Math.max(bottom,y);
   }
   const theta=(f/12-1)*.615;
   // The projected right or left end is the union of the collar and bat.
   const projected=(205*Math.abs(Math.sin(theta))+32*Math.cos(theta))*S/384;
   const refX=S/2+(theta>0?1:-1)*projected;
   if(f<4||f>20)assert(Math.abs(refX-(f<4?l:r))<4,'tip projection '+[f,l,r,refX]);
   if(f){
    assert(Math.abs(top-outlines[0].top)<2 && Math.abs(bottom-outlines[0].bottom)<2,'nut shifted');
    assert(l>=outlines.at(-1).l-1 && r>=outlines.at(-1).r-1,'backwards sweep');
   }
   outlines.push({f,l,r,top,bottom,tip:Math.round(refX)});
   const input=await sharp(data,{raw:info}).extract({left:f%5*S,top:Math.floor(f/5)*S,width:S,height:S})
      .resize(206).flatten({background:'#201f20'}).png().toBuffer();
   frames.push({input,left:206*(f%5),top:206*Math.floor(f/5)});
 }
 assert(margin>=2,'sheet bleed');
 fs.writeFileSync(path.join(output,id+'.json'),JSON.stringify({side:S,margin,outlines},null,2)+'\n');
 await sharp({create:{width:1030,height:1030,channels:3,background:'#201f20'}})
    .composite(frames).png().toFile(path.join(output,id+'.png'));
 console.log('Toggle',outlines.length,'frames, margin',margin);
}
async function main(){
 fs.mkdirSync(output,{recursive:true});
 await lever();
 const stroke={from:.562,to:.645,threshold:178,travelPixels:64*.201,tolerance:.469};
 await plunger('octave-bypass',output,stroke);
 await plunger('octave-up',output,stroke);
}
main().catch(e=>{console.error(e);process.exitCode=1;});
