// Check the cached optical travel, in addition to the logical click tests.
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const sharp=require('sharp');
const root=path.resolve(__dirname,'../..');
const output=path.resolve(process.argv[2]||path.join(root,'out/atelier-checks'));
const file=path.join(root,'hardware/art/parts/driver-foot.webp');
const S=require('./finishes.json')['driver-foot'].side;
async function main(){
 const {data,info}=await sharp(file).ensureAlpha().raw().toBuffer({resolveWithObject:true});
 assert.equal(info.width,S*3);assert.equal(info.height,S*3);
 const at=(f,x,y)=>4*((y+Math.floor(f/3)*S)*info.width+(f%3)*S+x);
 let margin=S;
 const rows=[],thumbs=[];
 for(let f=0;f<9;f++){
   let xsum=0,ysum=0,weight=0;
   for(let y=0;y<S;y++)for(let x=0;x<S;x++){
     const a=data[at(f,x,y)+3];
     if(!a)continue;
     margin=Math.min(margin,x,y,S-1-x,S-1-y);
     if(a<249)continue;
     xsum+=x;ysum+=y;weight++;
   }
   const centre=[xsum/weight,ysum/weight];
   // The dark lower bevel follows the plunger. Measure the first falling
   // edge in a narrow central strip, ignoring specular points on the ring.
   const scan=y=>{
     let sum=0;
     for(let x=-9;x<=9;x++)sum+=data[at(f,S/2+x,y)+1];
     return sum/19;
   };
   let edge=NaN;
   for(let y=Math.round(.573*S);y<Math.round(.659*S);y++){
     const a=scan(y),b=scan(y+1);
     if(a>=92&&b<92){edge=y+(a-92)/(a-b);break;}
   }
   assert(Number.isFinite(edge));
   if(f){
     const delta=Math.hypot(...centre.map((v,k)=>v-rows[0].centre[k]));
     assert(delta<.04,'outer ring moved '+delta);
     assert(edge-rows[f-1].edge>1 && edge-rows[f-1].edge<2.1,'stalled or doubled stroke '+f);
   }
   rows.push({f,centre,edge});
   const thumb=await sharp(data,{raw:info}).extract({left:f%3*S,top:Math.floor(f/3)*S,width:S,height:S})
      .resize(328).flatten({background:'#ead8b9'}).png().toBuffer();
   thumbs.push({input:thumb,left:328*(f%3),top:328*Math.floor(f/3)});
 }
 const travel=rows.at(-1).edge-rows[0].edge;
 assert(Math.abs(travel-65*.186*S/384)<.75,'wrong height '+travel);
 assert(margin>=2,'sheet bleed');
 const report={side:S,margin,travel,rows};
 fs.mkdirSync(output,{recursive:true});
 fs.writeFileSync(path.join(output,'stroke.json'),JSON.stringify(report,null,2)+'\n');
 await sharp({create:{width:984,height:984,channels:3,background:'#ead8b9'}})
   .composite(thumbs).png().toFile(path.join(output,'stroke.png'));
 console.log('Plunger: nine frames, clear margin',margin,'px, travel',travel.toFixed(3),'px.');
}
main().catch(e=>{console.error(e);process.exitCode=1;});
