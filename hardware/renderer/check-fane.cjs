// Hiwatt SE4123. Inspect the rim as well as the four dust caps. A single
// exposed strip of bare steel in the coated roll can make a broken arc
// around the speaker in the open-baffle view.
const sharp=require('sharp'),fs=require('fs'),assert=require('node:assert/strict'),path=require('node:path');
const root=path.resolve(__dirname,'../..');
const out=path.resolve(process.argv[2]||path.join(root,'out/hardware/fane12'));
fs.mkdirSync(out,{recursive:true});
sharp.concurrency(1);
const slices=['nw','se','ne','sw'],width=1152,m=width/2,unit=width/384;
const mean=a=>a.reduce((s,x)=>s+x,0)/a.length;
const rad=(r,angle)=>4*(Math.floor(m+unit*r*Math.sin(angle))+width*Math.floor(m-unit*r*Math.cos(angle)));
const angles=Array.from({length:2048},(_,i)=>(i+.5)*Math.PI*2/2048);
const round=k=>+k.toFixed(3);
const centre={nw:135,ne:225,se:315,sw:45};
const checks=[],plates=[];
(async()=>{
 for(const id of slices){
   const part='fane12-'+id,folder=path.join(root,'out/hardware/passes',part);
   const item=path.join(root,'hardware/art/parts',part+'.webp');
   const pigment=await sharp(path.join(folder,'body.webp')).ensureAlpha().raw().toBuffer();
   const data=await sharp(item).ensureAlpha().raw().toBuffer();
   assert.equal(data.length,width*width*4);
   const grey=j=>data[j]*.2126+data[j+1]*.7152+data[j+2]*.0722;
   let gap=0,bleed=0,hot=0;
   for(let y=0;y<width;y++)for(let x=0;x<width;x++){
      const radius=Math.hypot(y+.5-m,x+.5-m)/unit, i=4*(y*width+x);
      if(radius<159.4&&pigment[i+3]!==255)gap++;
      if(radius>160.6&&pigment[i+3]!==0)bleed++;
      if(radius<145&&grey(i)>138)hot++;
   }
   // Sample at the physical radii used in fane.h. Count the independently
   // illuminated crests on the paper and the adhesive on either lead-out.
   const levels=Array.from({length:160},(_,i)=>round(mean(angles.map(t=>grey(rad(i+.5,t))))));
   const rings=levels.map((a,i)=>i).filter(i=>i>67&&i<115&&levels[i]>=levels[i-1]&&levels[i]>levels[i+1]);
   const leadTrace=angles.map(t=>mean(Array.from({length:7},(_,i)=>grey(rad(42+i,t)))));
   const median=leadTrace.slice().sort((a,b)=>a-b)[1024];
   const leadPairs=[-1,1].map(side=>{
     const angle=centre[id]+side*32;
     const arc=leadTrace.map((lum,i)=>({lum,deg:angles[i]*180/Math.PI})).filter(s=>Math.abs(s.deg-angle)<8);
     const low=arc.reduce((a,b)=>a.lum<b.lum?a:b);
     return {angle:round(low.deg),contrast:round(median-low.lum)};
   });
   const row={part,gap,bleed,hot,cap:round(mean(levels.slice(2,34))),paper:round(mean(levels.slice(51,67))),rings,leadPairs,bytes:fs.statSync(item).size,levels};
   const {levels:unused,...summary}=row;
   console.log(summary);
   checks.push(row);
   const offset={nw:[0,0],ne:[1,0],sw:[0,1],se:[1,1]}[id];
   const tile=await sharp(item).resize(580).flatten({background:'#282623'}).png().toBuffer();
   plates.push({input:tile,left:offset[0]*580,top:offset[1]*580});
 }
 fs.writeFileSync(path.join(out,'SE-Fane.json'),JSON.stringify(checks,null,2));
 await sharp({create:{width:1160,height:1160,channels:3,background:'#282623'}}).composite(plates).png().toFile(path.join(out,'SE-Fane.png'));
 assert(checks.every(s=>s.gap===0&&s.bleed===0&&s.hot===0&&s.rings.length===8&&s.paper>s.cap&&s.leadPairs.every(v=>v.contrast>8)));
})().catch(err=>{console.error(err);process.exitCode=1;});