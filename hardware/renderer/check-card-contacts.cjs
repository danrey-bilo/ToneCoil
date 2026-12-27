// Verify the last visible L/R pixels at both ends of a 156 x 156 card.
// Input: the physical-pixel snapshots of two copies, centred in a 200 x 191
// CSS-pixel crop with numbering temporarily hidden. Use every display scale.
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const img=require('sharp');
const folder=process.argv[2];
if(!folder)throw Error('Usage: node check-card-contacts.cjs <capture directory>');
(async()=>{
const result=[];
for(const ratio of [1,1.25,1.5,2,3])for(const copy of [0,1]){
 const src=ratio+'-'+copy+'-clear.png';
 const {data,info}=await img(path.join(folder,src)).removeAlpha().raw().toBuffer({resolveWithObject:true});
 assert.equal(info.width,200*ratio);
 assert(Math.abs(info.height-191*ratio)<1.001);
 const rgb=(x,y)=>Array.from(data.subarray((y*info.width+x)*3,(y*info.width+x)*3+3));
 for(const side of ['in','out'])for(const lane of ['L','R']){
   const dir=side==='in'?-1:1;
   let y0=0,best=0;
   const contact=([r,g,b])=>lane==='R'?g-r:r-b;
   const bright=lane==='R'?15:12;
   for(let j=Math.floor((lane==='R'?130:66)*ratio);j<Math.ceil((lane==='R'?136:72)*ratio);j++){
     let score=0;
     for(let i=3;i<22*ratio;i++)score+=Math.max(0,contact(rgb(dir<0?i:info.width-i,j)));
     if(score>best){y0=j;best=score}
   }
   assert(best>0);
   let pos=Math.round((side==='in'?31:169)*ratio);
   const casing=([r,g,b])=>Math.max(r,g,b)-Math.min(r,g,b)<15&&g>41;
   while(casing(rgb(pos,y0))&&Math.abs(pos/ratio-100)<91)pos+=dir;
   let dark=0;
   const recorded=[];
   for(let k=0;k<8*ratio;k++){
    const c=rgb(pos+dir*k,y0);
    recorded.push(c);
    if(contact(c)>=bright && Math.max(...c)>=81)break;
    dark++;
   }
   result.push({ratio,copy,side,lane,x:pos,y:y0,dark,recorded});
 }
}
console.table(result.filter(item=>item.dark).map(({recorded,...r})=>r));
console.log('contacts',result.length,'total gap',result.reduce((a,r)=>a+r.dark,0));
fs.writeFileSync(path.resolve(folder,'..','contacts.json'),JSON.stringify(result,null,2));
assert.equal(result.length,40);
assert(!result.some(r=>r.dark),'Gap between a painted dash and the case');
})().catch(err=>{console.error(err.stack?.slice(0,600));process.exitCode=1;});
