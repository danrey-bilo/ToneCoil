// Check the cached optical travel, in addition to the logical click tests.
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const sharp=require('sharp');
const root=path.resolve(__dirname,'../..');
const profiles=require('./finishes.json');
async function plunger(id,output,{from,to,threshold,travelPixels,tolerance}){
 const file=path.join(root,'hardware/art/parts/'+id+'.webp');
 const S=profiles[id].side;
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
   // The brushed cap crosses 92/255 during its own highlight. Follow
   // the sharp return below the specular lip, never an internal grain.
   let peak=0;
   for(let y=Math.round(from*S);y<Math.round(to*S);y++){
     const a=scan(y),b=scan(y+1);
     peak=Math.max(peak,a);
     if(peak>threshold&&a>=74&&b<74){edge=y+(a-74)/(a-b);break;}
   }
   assert(Number.isFinite(edge));
   if(f){
     const delta=Math.hypot(...centre.map((v,k)=>v-rows[0].centre[k]));
     assert(delta<.04,'outer ring moved '+delta);
     assert(Math.abs(edge-rows[f-1].edge-travelPixels*S/384/8)<tolerance,'stalled or doubled stroke '+f);
   }
   rows.push({f,centre,edge});
   const thumb=await sharp(data,{raw:info}).extract({left:f%3*S,top:Math.floor(f/3)*S,width:S,height:S})
      .resize(328).flatten({background:'#201f20'}).png().toBuffer();
   thumbs.push({input:thumb,left:328*(f%3),top:328*Math.floor(f/3)});
 }
 const travel=rows.at(-1).edge-rows[0].edge;
 assert(Math.abs(travel-travelPixels*S/384)<.75,'wrong height '+travel);
 assert(margin>=2,'sheet bleed');
 const report={side:S,margin,travel,rows};
 fs.mkdirSync(output,{recursive:true});
 fs.writeFileSync(path.join(output,id+'.json'),JSON.stringify(report,null,2)+'\n');
 await sharp({create:{width:984,height:984,channels:3,background:'#201f20'}})
   .composite(thumbs).png().toFile(path.join(output,id+'.png'));
 console.log('Plunger: nine frames, clear margin',margin,'px, travel',travel.toFixed(3),'px.');
}

module.exports={plunger};
