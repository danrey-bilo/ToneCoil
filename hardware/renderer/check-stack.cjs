// Exercise each of the two MT-2 shafts in the local interactive proof.
// Check pointer routing and actual white marks in the final composite,
// including the lowest supported view rather than just the source atlas.
// node hardware/renderer/check-stack.cjs out/MT-2/MT-2.html ../QA/MtStacks
'use strict';
const fs=require('node:fs'),path=require('node:path');
const assert=require('node:assert/strict');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const {pathToFileURL}=require('node:url');
const [file,dest]=process.argv.slice(2);
fs.mkdirSync(dest,{recursive:true});
const save=(name,data)=>fs.writeFileSync(path.join(dest,name),data);
const report={measurements:[],gestures:[]};
const viewport={width:1512,height:1450};
const ids=['Bass','Treble','Frequency','Mid'];
const hit=async b=>{
  const r=await b.boundingBox(),lower=await b.evaluate(el=>el.classList.contains('hp-rim'));
  const point={x:r.x+r.width*(lower?.09:.5),y:r.y+r.height*.5};
  assert(await b.evaluate((b,{x,y})=>b.contains(document.elementFromPoint(x,y)),point));
  return point;
};
const controls=p=>p.locator('.hp-dial-hit');
const part=(p,key)=>p.locator('.hp-dial-hit[data-parameter="'+key+'"]');
const readings=p=>controls(p).evaluateAll(rows=>Object.fromEntries(rows.map(b=>[b.dataset.parameter,
  (+b.getAttribute('aria-valuenow')-+b.getAttribute('aria-valuemin'))/
  (+b.getAttribute('aria-valuemax')-+b.getAttribute('aria-valuemin'))])));
async function settle(p,ms=184) {
  await p.waitForTimeout(ms);
  assert.equal(await p.locator('canvas[data-painted=true]').count(),6);
}
async function photograph(p,stop) {
  const box=await p.locator('.hp-body').boundingBox();
  const clip={x:Math.floor(box.x),y:Math.floor(box.y),width:Math.ceil(box.width),height:Math.ceil(box.height*.326)};
  const shot=await p.screenshot({clip});
  const w=p.viewportSize().width;
  save(w+'-'+stop+'.png',shot);
  const {data,info}=await sharp(shot).removeAlpha().raw().toBuffer({resolveWithObject:true});
  const lum=(x,y)=>data[(y*info.width+x)*3+1];
  const a=(stop/250-.5)*(300*Math.PI/180);
  const points=[];
  for(const key of ids){
    const b=part(p,key),r=await b.boundingBox();
    const rim=await b.evaluate(n=>n.classList.contains('hp-rim'));
    // Project the cap and the collar independently with the same slight
    // tilt used on the workbench, anchored at the upper face.
    const k=2.08*r.width/384,rad=k*(rim?78.1:53.2);
    const x=r.x-clip.x+.5*r.width+Math.sin(a)*rad;
    const y=r.y-clip.y+.5*r.height-Math.cos(a)*rad+(rim?14.12*k:0);
    const reach=Math.max(1.46,k*(rim?6.6:10.4));
    let peak=0,luminous=0;
    for(let i=Math.floor(x-reach);i<x+reach;i++)for(let j=Math.floor(y-reach);j<y+reach;j++){
      if(Math.hypot(i+.5-x,j+.5-y)>reach)continue;
      const v=lum(i,j);peak=Math.max(v,peak);
      if(v>128)luminous++;
    }
    const row={key,w,stop,peak,luminous};
    report.measurements.push(row);points.push({x,y,peak});
    assert(peak>=160 && luminous>=2,'disappearing marker '+JSON.stringify(row));
  }
  for(const i of [0,2]){
    const a=points[i],b=points[i+1];
    let dip=255;
    const length=Math.ceil(Math.hypot(a.x-b.x,a.y-b.y));
    for(let t=0;t<=length;t++){
      dip=Math.min(dip,lum(Math.floor(a.x+(b.x-a.x)*t/length),Math.floor(a.y+(b.y-a.y)*t/length)));
    }
    assert(Math.min(a.peak,b.peak)-dip>100,'merged marks '+JSON.stringify({w,stop,a,b,dip}));
    report.measurements[report.measurements.length-4+i].gap=dip;
  }
}
async function run(){
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
 try{
   const p=await browser.newPage({viewport,locale:'ru-RU',hasTouch:true});
   const errors=[];
   p.on('pageerror',e=>errors.push(String(e)));
   await p.route(/^https?:/,r=>r.abort());
   await p.goto(pathToFileURL(path.resolve(file)).href);
   await p.locator('.hp-rim').first().waitFor();await settle(p,811);
   const screen=await p.context().newCDPSession(p);
   const touch=(type,...touchPoints)=>screen.send('Input.dispatchTouchEvent',{type,touchPoints});
   for(const [width,height] of [[1512,1450],[720,425],[390,824]]){
     await p.setViewportSize({width,height});await settle(p,261);
     for(const name of ids){
       const b=part(p,name);
       await b.press('Home');await settle(p,157);
       const {x,y}=await hit(b),before=await readings(p);
       await touch('touchStart',{x,y,id:1});
       for(let i=1;i<=5;i++)await touch('touchMove',{x,y:y-8*i,id:1});
       await touch('touchEnd');await settle(p,192);
       const after=await readings(p);
       const travel=Math.max(145,Math.min(250,.4*height));
       assert(Math.abs(after[name]-40/travel)<.012,'touch '+JSON.stringify({name,width,before,after}));
       assert.deepEqual(after,{...before,[name]:after[name]},name+' changed a neighbour');
       assert.equal(await p.locator('.hp-control.held').count(),0);
       report.gestures.push({width,name,from:before[name],to:after[name]});
     }
   }
   for(const stop of [0,50,87,125,163,200,250]){
     await p.setViewportSize(viewport);await settle(p,202);
     for(const name of ids){
       const b=part(p,name);
       await b.press('Home');await b.evaluate(b=>b.blur());
       const {x,y}=await hit(b);
       if(stop>0){
         await p.mouse.move(x,y);await p.mouse.down();
         await p.mouse.move(x,y-stop,{steps:5});await p.mouse.up();
       }
     }
     await p.mouse.move(7,9);await controls(p).evaluateAll(e=>e.forEach(b=>b.blur()));
     await settle(p,274);
     const state=await readings(p);
     for(const k of ids)assert(Math.abs(state[k]-stop/250)<.011,k+' mismatched pose '+state[k]+' at '+stop);
     for(const [width,height] of [[1512,1450],[1903,820],[720,425],[320,550],[390,824]]){
       await p.setViewportSize({width,height});await settle(p,213);
       await photograph(p,stop);
     }
     console.log(stop,report.measurements.slice(-20).reduce((min,m)=>Math.min(min,m.peak),255));
   }
   assert.deepEqual(errors,[]);
   console.log(report.gestures.length,'touch drags',report.measurements.length,'markers');
 }finally{
   save('stack.json',JSON.stringify(report,null,2)+'\n');
   await browser.close();
 }
}
run().catch(e=>{console.error(e);process.exitCode=1;});
