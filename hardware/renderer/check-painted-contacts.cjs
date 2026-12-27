// Compare the visible stereo pair with two actual captures of the same
// board, one with the line solid and one with no line. At each end of the
// case a real cable must occupy all the pixels visible with a solid stroke.
// Usage: node check-painted-contacts.cjs folder 242 91
// Capture <ratio>-<copy>-{clear,solid,absent}.png. Hide labels and leave
// 22 CSS px at either edge, 22 above, 12 below. Both copies use stereo.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const folder=process.argv[2];
const w=Number(process.argv[3]),h=Number(process.argv[4]);
const factors=[1,1.25,1.5,2,3];
const width=w+44,height=h+34;
assert(folder&&w>=48&&h>=70);
const results=[];
async function check(ratio,copy){
 const load=name=>sharp(path.join(folder,ratio+'-'+copy+'-'+name+'.png'))
    .removeAlpha().raw().toBuffer({resolveWithObject:true});
 const [{data:normal,info},{data:solid},{data:absent}]=await Promise.all(['clear','solid','absent'].map(load));
 assert(Math.abs(info.width-width*ratio)<1.001 && Math.abs(info.height-height*ratio)<1.001);
 assert(normal.length===solid.length&&absent.length===solid.length);
 const cx=info.width*.5;
 const delta=(frame,x,y)=>{
   const p=(Math.floor(x)+info.width*Math.floor(y))*3;
   return Math.max(Math.abs(frame[p]-absent[p]),Math.abs(frame[p+1]-absent[p+1]),Math.abs(frame[p+2]-absent[p+2]));
 };
 for(const side of ['in','out'])for(const lane of ['L','R']){
   const dir=side==='in'?-1:1;
   const expected=(22+h/2+(lane==='R'?32:-32))*ratio;
   const edge=dir<0?0:info.width-1;
   let y=0,score=0;
   for(let j=Math.floor(expected-3.5*ratio);j<=expected+3.5*ratio;j++){
     let sum=0;
     for(let q=1;q<=19*ratio;q++)sum+=delta(solid,edge-dir*q,j);
     if(sum>score){y=j;score=sum}
   }
   assert(score>600*ratio,JSON.stringify({ratio,copy,side,lane,y,score}));
   let x=Math.floor(cx);
   while(x>0&&x<info.width-1&&delta(solid,x,y)<23)x+=dir;
   assert(Math.abs(x-edge)>=18*ratio&&Math.abs(x-edge)<(22+w*.26)*ratio,'Could not locate physical edge');
   // The first two CSS pixels outside the actual photo must be filled.
   // Tiny subpixel differences at a translucent antialias fringe are fine.
   const pixels=[];
   for(let q=0;q<Math.max(1,Math.floor(ratio*2));q++){
     const px=x+dir*q;
     const painted=delta(normal,px,y),reference=delta(solid,px,y);
     pixels.push({painted,reference,exposed:painted+4<reference*.92});
   }
   const missing=pixels.filter(q=>q.exposed).length;
   results.push({ratio,copy,side,lane,x,y,missing,pixels});
 }
}
(async()=>{
 for(const r of factors)for(const which of [0,1])await check(r,which);
 const defects=results.filter(a=>a.missing);
 console.table(defects.map(({pixels,...p})=>p));
 console.log('Stereo contacts',results.length,'missing',defects.length,'measured pixels',results.reduce((n,x)=>n+x.pixels.length,0));
 fs.writeFileSync(path.resolve(folder,'..','painted.json'),JSON.stringify(results,null,2));
 assert.equal(results.length,40);
 assert.equal(defects.length,0,'Dash does not meet the case');
})().catch(err=>{console.error(err.stack?.slice(0,600));process.exitCode=1;});
