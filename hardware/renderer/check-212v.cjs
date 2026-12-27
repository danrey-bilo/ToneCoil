// Use a clean Chrome profile and block all network requests. Inspect the single-file build.
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const {chromium}=require('playwright-core');
const {pathToFileURL}=require('node:url');
const file=path.resolve(process.argv[2]||path.join(__dirname,'../../out/Carvin-212V/Carvin-212V.html'));
const dir=path.resolve(process.argv[3]||path.join(__dirname,'../../out/atelier-checks/Carvin-212V'));
fs.mkdirSync(dir,{recursive:true});
(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
 try{
   const p=await browser.newPage({viewport:{width:1360,height:824},locale:'ru-RU'});
   p.setDefaultTimeout(4900);
   const errors=[];
   p.on('pageerror',e=>{errors.push(e.message);console.log(String(e).slice(0,170))});
   p.on('requestfailed',q=>errors.push(q.url().slice(0,110)));
   await p.route(/^https?:/,r=>r.abort());
   const el=s=>p.locator(s);
   const wait=ms=>p.waitForTimeout(ms??265);
   const shot=async n=>{await p.mouse.move(0,0);await wait();await p.screenshot({path:path.join(dir,n+'.png')})};
   await p.goto(pathToFileURL(file).href);
   await wait(420);await shot('new');
   await el('svg.hp-212v').waitFor();
   assert.equal(await el('.hp-lead').count(),2);
   const body=el('.equipment-body');
   async function verifyTails(w,h){
     const tails=await el('.hp-lead [data-layer=sheath]').evaluateAll(list=>list.map(canvas=>{
       const b=canvas.getBoundingClientRect();
       const row=Math.min(canvas.height-1,Math.floor((window.innerHeight-1-b.y)*canvas.height/b.height));
       if(b.bottom<window.innerHeight-1||row<0)return null;
       const data=canvas.getContext('2d').getImageData(0,row,canvas.width,1).data;
       const at=Array.from(data).findIndex((a,k)=>k%4===3&&a>170);
       const x=b.x+(at-3)/4*b.width/canvas.width;
       return at<0?null:[x,b.bottom];
     }));
     console.log(w,h,JSON.stringify(tails));
     assert(tails.length===2&&tails.every(t=>t&&t[0]>2&&t[0]<w-2),'a disconnected tail at '+w);
   }
   const start=await body.boundingBox();
   await el('.compare button').first().click();await shot('094');
   await el('.equipment-frame img').first().waitFor();
   const old=await body.boundingBox();
   assert.ok(Math.abs(start.width-old.width)<.2&&Math.abs(start.height-old.height)<1.9);
   await p.keyboard.press('2');await wait();
   await el('[aria-label="Решётка"]').click();await wait();await p.keyboard.press('m');
   await shot('open');
   assert.equal(await el('.hp-cover').isVisible(),false);
   assert.equal(await el('.hp-rig').first().isVisible(),false);
   await p.keyboard.press('g');await p.keyboard.press('m');await wait();
   const mic=el('.hp-rig[data-mic=A]'),target=await mic.boundingBox();
   assert(target);
   const before=await mic.getAttribute('data-x');
   await p.mouse.move(target.x+target.width/2,target.y+target.height/2);
   await p.mouse.down();await p.mouse.move(target.x+target.width/2+72,target.y+target.height/2-47,{steps:10});
   await p.mouse.up();await wait(520);
   const after=await mic.getAttribute('data-x');
   assert.notEqual(before,after);
   await p.keyboard.press('1');await wait(110);
   await p.keyboard.press('2');await wait();
   assert.equal(await mic.getAttribute('data-x'),after);
   await mic.click();await wait(310);
   const choices=el('.equipment-mic-menu button');assert.equal(await choices.count(),3);
   await choices.nth(1).click();await wait();
   assert.equal(await mic.getAttribute('data-capsule'),'condenser-87');
   await p.keyboard.press('z');await wait();
   assert((await body.boundingBox()).width>1.5*start.width);
   await shot('zoom');
   await p.keyboard.press('z');await wait();
   for(const [w,h] of [[1903,820],[913,601],[750,405],[615,500],[390,840],[320,550],[1360,824]]){
     await p.setViewportSize({width:w,height:h});await wait(160);
     const bounds=await body.boundingBox();
     const bars=await el('.proofbar').evaluate(el=>({width:el.scrollWidth,top:el.getBoundingClientRect().bottom}));
     assert(bounds.x>=-.2&&bounds.y>=bars.top-.2&&bounds.x+bounds.width<w+.1&&bounds.y+bounds.height<h+.1,w+' size '+JSON.stringify(bounds));
     assert(bars.width<=w,w+' toolbar '+bars.width);
     await verifyTails(w,h);
     if(w===390||w===750||w===320)await shot('narrow'+w);
   }
   // Exercise the bottom of both travel circles in tall and wide windows.
   await p.reload();await wait(400);
   for(const [w,h] of [[390,840],[750,405],[1400,800],[320,960]]){
     await p.setViewportSize({width:w,height:h});
     await wait(240);
     for(const letter of ['A','B']){
       const mic=el('.hp-rig[data-mic='+letter+']'),box=await mic.boundingBox();
       const at=await mic.evaluate(el=>{const b=el.querySelector('.hp-contact').getBoundingClientRect();return [b.x+b.width/2,b.y+b.height/2]});
       const b=await body.boundingBox();
       await p.mouse.move(box.x+box.width/2,box.y+box.height/2);
       await p.mouse.down();
       await p.mouse.move(box.x+box.width/2+(letter==='A'?b.width*.285:b.width*.712)+b.x-at[0],box.y+box.height/2+b.height*.82+b.y-at[1],{steps:6});await p.mouse.up();
     }
     await wait(550);await shot('lower'+w);
     await verifyTails(w,h);
     await el('[aria-label=Увеличение]').click();await wait(390);await shot('zoomed'+w);
     const visible=await el('.equipment-viewport').boundingBox();
     assert(visible.y+visible.height>=h-2,'zoom pane ends before the window');
     console.log('zoomed',w,await el('.equipment-viewport').evaluate(e=>[e.clientWidth,e.clientHeight,e.scrollWidth,e.scrollHeight,e.scrollLeft,e.scrollTop]));
     await el('[aria-label=Увеличение]').click();await wait(180);
   }

   assert.deepEqual(errors,[]);
   console.log('2 views · matching sizes · grille · both mics · drag · shared position · menu · zoom · 10 viewport sizes, including zoom · zero network or JS errors');
 }finally{await browser.close()}
})().catch(err=>{console.error(err.stack?.slice(0,760));process.exitCode=1;});
