// Compare exported rubber and hardware with the same camera's assembled pass.
// Fail if the shadow reaches the silhouette of the cabinet or the deck edge,
// a staple misses the moulded slot, or a head disappears under its own foot.
const assert=require('node:assert/strict');
const path=require('node:path');
const fs=require('node:fs');
const sharp=require('sharp');
const source=path.resolve(process.argv[2]||path.resolve(__dirname,'../../out/sonic'));
const art=path.resolve(__dirname,'../art/stock');
sharp.concurrency(1);
(async()=>{
 const grab=file=>sharp(file).ensureAlpha().raw().toBuffer({resolveWithObject:true});
 const {data:ref,info:{width:w,height:h}}=await grab(path.join(source,'assembly.png'));
 const k=w/400, sprites={};
 assert(k>=2 && Number.isInteger(k) && h===k*68);
 const px=(x,y)=>(Math.floor(y*k)*w+Math.floor(x*k))*4;
 for(const tag of ['strap','buckle','heads','contact']){
    const {info,data}=await grab(path.join(art,'sonic-'+tag+'.webp'));
    assert.equal(info.height,h);assert.equal(info.width,w);
    sprites[tag]=data;
 }
 const aa=(part,x,y)=>sprites[part][px(x,y)+3];
 const rows=(part,x)=>Array.from({length:h},(_,j)=>j)
   .filter(j=>aa(part,x,(j+.5)/k)>=128).reduce((out,j)=>{
     if(!out.length || j!==out.at(-1)[1])out.push([j,j+1]);
     else out.at(-1)[1]++;
     return out;
   },[]).map(span=>span.map(t=>t/k));
 let alphaError=0,large=0,worst=0,total=0,count=0,visible=0;
 const edges={min:Infinity,max:-Infinity};
 for(let j=0;j<h;j++)for(let i=0;i<w;i++){
   const off=(j*w+i)*4;
   if(sprites.contact[off+3])assert(j/k+13.45>=39&&i>0&&i<w-1&&j<h-1);
   if(sprites.strap[off+3]>=128){
     edges.min=Math.min(i/k,edges.min);edges.max=Math.max((i+1)/k,edges.max);
   }
   if(!ref[off+3]&&!sprites.strap[off+3]&&!sprites.buckle[off+3]&&!sprites.heads[off+3])continue;
   visible++;
   for(let c=0;c<4;c++){
      let color=0;
      for(const src of [sprites.strap,sprites.buckle,sprites.heads]){
        const a=src[off+3]/255;
        color=color*(1-a)+a*(c===3?255:src[off+c]);
      }
      const err=Math.abs((c===3?255:ref[off+c])*ref[off+3]/255-color);
      total+=err;count++;
      if(err>24)large++;
      worst=Math.max(worst,err);
      if(c===3)alphaError+=err;
   }
 }
 const ink={span:edges.max-edges.min,center:(edges.max+edges.min)/2,coverage:(edges.max-edges.min)/1234};
 assert(Math.abs(ink.coverage-.284)<.005 && Math.abs(ink.center-200)<.5);
 const fit=[];
 for(const x of [54,346]){
   const rubber=rows('strap',x),staple=rows('buckle',x),head=rows('heads',x);
   assert.equal(rubber.length,2);assert.equal(staple.length,1);assert.equal(head.length,1);
   assert(rubber[0][1]+13.45>=39 && rubber[1][0]-rubber[0][1]>=6);
   assert(Math.abs(rubber[0][1]-staple[0][0])<1.6);
   assert(staple[0][1]>rubber[1][1] && staple[0][1]+13.45<74.5);
   assert(head[0][0]>rubber[1][0] && head[0][1]<staple[0][1]);
   assert(aa('contact',x,staple[0][1]-.5)>125);
   for(const dx of [-11,11]){
      assert(aa('strap',x+dx,38)<2 && aa('buckle',x+dx,38)<2);
   }
   fit.push({x,rubber,staple,head});
 }
 const arch=rows('strap',200);
 assert.equal(arch.length,1);
 const free=fit[0].rubber[1][1]-arch[0][1];
 assert(free>16&&free<23&&aa('contact',200,53)>85);
 const depth=fit.map(({staple})=>(staple[0][1]+13.45-39)/(85-39));
 assert(depth.every(x=>x>=.695&&x<=.752));
 const stats={scale:k,depth,ink,fit,free,visible,average:total/count,large:large/count,worst,alphaError:alphaError/visible};
 console.log(JSON.stringify(stats));
 fs.writeFileSync(path.join(source,'assembly.json'),JSON.stringify(stats,null,2));
 assert(stats.average<1.65 && stats.large<.006 && stats.alphaError<.8);
})().catch(err=>{console.error(err.stack);process.exitCode=1;});
