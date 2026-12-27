// Sample every physical pixel in the 360° annulus around each cut-out.
// A pale cork gasket leaking through a dark opening creates a warm arc.
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const sharp=require('sharp');
const {chromium}=require('playwright-core');
const {pathToFileURL}=require('node:url');
async function annuli(bytes,holes,scale=1){
 const {data,info}=await sharp(bytes).removeAlpha().raw().toBuffer({resolveWithObject:true});
 const cones=[];
 for (const [index,h] of holes.entries()){
   const x0=h.x*scale,y0=h.y*scale,rx=h.w*scale/2,ry=h.h*scale/2;
   let count=0,warm=0,peak=-Infinity,at;
   const sectors=new Set();
   for(let j=Math.floor(y0-1.026*ry);j<=y0+1.026*ry;j++){
     for(let i=Math.floor(x0-1.026*rx);i<=x0+1.026*rx;i++){
       const x=(i+.5-x0)/rx,y=(j+.5-y0)/ry,r2=x*x+y*y;
       if(r2<.901*.901||r2>1.024*1.024)continue;
       assert(i>=0&&i<info.width&&j>=0&&j<info.height);
       count++;
       sectors.add(Math.floor(90+90/Math.PI*Math.atan2(y,x))%180);
       const k=(j*info.width+i)*info.channels;
       const red=data[k],green=data[k+1],blue=data[k+2];
       const tint=Math.min(red-blue,2*(red-green)+3);
       if(tint>peak){peak=tint;at=[i,j,red,green,blue]}
       if(tint>=13&&red>34)warm++;
     }
   }
   assert.equal(sectors.size,180);
   cones.push({index,count,peak,at,warm});
 }
 return cones;
}
const source=path.resolve(process.argv[2]||path.join(__dirname,'../../out/Satch-Green/Satch-Green.html'));
const dir=path.resolve(process.argv[3]||path.join(__dirname,'../../out/atelier-checks/Green-rims'));
fs.mkdirSync(dir,{recursive:true});
(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
 const logs=[];
 try{
   for(const density of [1,1.25,1.5,2]){
     const p=await browser.newPage({viewport:{width:1512,height:1040},deviceScaleFactor:density});
     await p.route(/^https?:/,r=>r.abort());
     await p.goto(pathToFileURL(source).href);
     await p.locator('.hp-baffle .hp-cover').waitFor();
     await p.keyboard.press('m');await p.keyboard.press('g');await p.mouse.move(1,1);
     await p.locator('.hp-cover').waitFor({state:'hidden',timeout:3300});
     await p.waitForTimeout(456);
     assert.equal(await p.locator('.hp-rig:visible,.hp-satch-signs:visible,.hp-se-signs:visible,.hp-recto-signs:visible,[data-layer=cloth-shadow]:visible').count(),0);
     for(const [width,height] of [[1512,1040],[1903,820],[738,525],[396,890],[320,960],[1043,600],[1920,1820]]){
       await p.setViewportSize({width,height});await p.waitForTimeout(235);
       const holes=await p.locator('[data-layer=aperture]>g>ellipse:first-child').evaluateAll(nodes=>nodes.map(n=>{
         const b=n.getBoundingClientRect();return {x:b.x+b.width/2,y:b.y+b.height/2,w:b.width,h:b.height};
       }));
       assert.equal(holes.length,4);
       const tag=width+'x'+height+'-x'+density;
       const bytes=await p.screenshot({path:path.join(dir,tag+'.png')});
       const cones=await annuli(bytes,holes,density);
       const warm=cones.reduce((count,n)=>count+n.warm,0);
       console.log(tag,Math.max(...cones.map(c=>c.peak)),warm);
       logs.push({width,height,density,holes,cones,warm});
     }
     await p.close();
   }
   fs.writeFileSync(path.join(dir,'rings.json'),JSON.stringify(logs,null,2));
   const hits=logs.reduce((count,r)=>count+r.warm,0);
   console.log(logs.length,'frames',logs.reduce((s,n)=>s+n.cones.reduce((s,c)=>s+c.count,0),0),'rim pixels',hits,'leaks');
   assert.equal(hits,0,'warm gasket exposed');
 }finally{await browser.close()}
})().catch(err=>{console.error(err.stack?.slice(0,760));process.exitCode=1;});
