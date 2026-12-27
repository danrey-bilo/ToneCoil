// Single-device audit for the 60 W combo. Run against the same self-contained
// file that the player receives. Screens include every available shaft position
// sampled below, both states of the lever and the cone without its grille.
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const {chromium}=require('playwright-core');
const {pathToFileURL}=require('node:url');
const file=path.resolve(process.argv[2]||path.join(__dirname,'../../out/Super-Sonic/Super-Sonic.html'));
const dir=path.resolve(process.argv[3]||path.join(__dirname,'../../out/atelier-checks/Super-Sonic'));
const quick=process.argv.includes('--quick');
fs.mkdirSync(dir,{recursive:true});
(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
 try{
   const p=await browser.newPage({viewport:{width:1512,height:1040},locale:'ru-RU'});
   p.setDefaultTimeout(4400);
   const errors=[],units=[];
   p.on('pageerror',e=>{errors.push(e.message);console.log(String(e).slice(0,170))});
   p.on('requestfailed',q=>errors.push(q.url().slice(0,110)));
   await p.route(/^https?:/,r=>r.abort());
   const el=s=>p.locator(s);
   const wait=ms=>p.waitForTimeout(ms??245);
   const shot=async n=>{await p.mouse.move(0,0);await wait();await p.screenshot({path:path.join(dir,n+'.png')})};
   const press=async key=>{await p.keyboard.press(key);await wait(255)};
   const frame=el('.proof-stage>.equipment-viewport>.equipment-body');
   async function piece(n,where=frame,extra=12,edges=extra){
     await wait(135);
     const b=await where.boundingBox();
     const x=Math.max(0,Math.floor(b.x-edges)), y=Math.max(0,Math.floor(b.y-extra));
     const w=Math.min(p.viewportSize().width-x,Math.ceil(b.width+2*edges));
     const h=Math.min(p.viewportSize().height-y,Math.ceil(b.height+2*extra));
     await p.screenshot({path:path.join(dir,n+'.png'),clip:{x,y,width:w,height:h}});
   }
   async function settled(){
     await p.evaluate(()=>document.fonts.ready);
     await wait(430);
     assert.deepEqual(errors,[]);
     assert.equal(await el('[data-failed=true],.equipment-retry').count(),0);
     assert(await el('canvas[data-painted=true]').count()>=3);
   }
   const root=el('.proof-stage');
   const slots=async()=>el('.hp-control').evaluateAll(nodes=>nodes.map(b=>b.dataset.parameter||'@power'));
   const dim=async(width,height)=>{await p.setViewportSize({width,height});await wait(315)};
   await p.goto(pathToFileURL(file).href);
   await wait(550);await shot('01-Combo');
   await settled();
   assert.equal(await el('.hp-combo[data-model=super-sonic]').count(),1);
   assert.equal(await el('.hp-lead').count(),2);
   assert.equal(await el('.hp-baffle [data-cone]').count(),1);
   async function carry(view){
     const root=el('svg.hp-face[data-drawing=super-sonic]');
     const box=await root.boundingBox();
     const k=box.width/1254;
     const output={};
     for(const [kind,id,count] of [['handle-shadow','contact',1],['handle','strap',1],
         ['buckle','buckle',2],['handle-screws','heads',2]]){
       const layer=root.locator('[data-layer='+kind+']');
       const pictures=count===1?layer:layer.locator('image');
       assert.equal(await pictures.count(),count,kind);
       const asset=fs.readFileSync(path.resolve(__dirname,'../art/stock/sonic-'+id+'.webp'));
       for(const entry of await pictures.all()){
         const uri=await entry.getAttribute('href');
         assert(uri.startsWith('data:image/webp;base64,'));
         assert(Buffer.from(uri.split(',')[1],'base64').equals(asset),'Stale carry texture '+id);
         const b=await entry.boundingBox();
         const xywh=[(b.x-box.x)/k,(b.y-box.y)/k,b.width/k,b.height/k];
         assert(xywh.every((v,i)=>Math.abs(v-[427,13.45,400,68][i])<.09),kind+' '+xywh);
         output[kind]={bytes:asset.length,count,xywh};
       }
     }
     fs.writeFileSync(path.join(dir,'grip-'+view+'.json'),JSON.stringify(output,null,2));
   }
   await carry('combo');
   const combined=await slots();
   assert.equal(combined.length,8);
   const basket=await el('.hp-baffle [data-cone]').boundingBox();
   assert(Math.abs(basket.width-basket.height)<.3);
   await press('m');await shot('02-Case');
   await press('g');await shot('03-Basket');
   assert.equal(await el('.hp-cover').isVisible(),false);
   assert.deepEqual(combined,['Gain1','Gain2','Treble','Bass','Middle','Volume','Reverb'].map(k=>k+'_Supersonic').concat('@power'));
   const cone=el('.hp-baffle .hp-speakers > [data-cone]');
   const panel=el('.hp-stack-bottom');
   const [mouth,board,unit]=await Promise.all([el('[data-layer=aperture] circle').first().boundingBox(),panel.boundingBox(),frame.boundingBox()]);
   const width=board.width*1234/1254;
   const nearly=(a,b)=>assert(Math.abs(a-b)<.27,a+' differs from '+b);
   nearly(mouth.width,width*283/645);
   nearly(basket.width*320/384,width*309/645);
   nearly(basket.x+basket.width/2,unit.x+unit.width/2);
   nearly(mouth.x+mouth.width/2,unit.x+unit.width/2);
   nearly(basket.y+basket.height/2,board.y+board.height*.4391);
   nearly(mouth.y+mouth.height/2,basket.y+basket.height/2);
   assert.equal(await cone.count(),1);
   const measurements={outer:basket.width*320/384*645/width,cutout:mouth.width*645/width,aspect:width/(unit.height*844/936.492)};
   fs.writeFileSync(path.join(dir,'driver.json'),JSON.stringify(measurements,null,2));
   await press('g');await press('m');await press('1');
   await shot('04-Grille-094');
   await el('.equipment-frame img').first().waitFor();
   await press('2');await press('f');await settled();
   assert.deepEqual(await slots(),combined);
   await piece('05-Plate');
   await press('1');await piece('06-Plate-094');
   await press('2');await settled();
   assert.equal(await el('[data-side=rear]').count(),0);
   assert.equal(await el('[data-raised],.hp-pull').count(),0);
   await dim(2930,1020);
   await piece('large-front');
   await carry('panel');
   assert.equal(await el('canvas[data-hardware=radio]').count(),7);
   assert.equal(await el('canvas[data-hardware=mark-power]').count(),1);
   const scales=el('.hp-face [data-scale=fixed]');
   assert.equal(await scales.count(),7);
   const sep=async()=>await frame.evaluate(panel=>{
     const drawing=panel.querySelector('svg.hp-face');
     const bar=drawing.getBoundingClientRect();
     const k=1254/bar.width;
     const glyphs=[...drawing.querySelectorAll('[data-layer=print] text')].slice(-4,-1);
     const model=drawing.querySelector('[data-layer=script] g:nth-child(2) path').getBoundingClientRect();
     return {gap:(glyphs[0].getBoundingClientRect().left-model.right)*k,
        top:drawing.querySelector('[data-layer=script]').getBoundingClientRect().top-bar.top};
   });
   const info=await sep();
   console.log('Lower S clearance',info.gap);
   assert(info.gap>2&&info.top>0,'wordmark collision');
   if(quick){console.log('Super-Sonic • 2 views • 8 controls • 1 speaker • 2 scales • offline');return;}
   // Record the actual gestures. Compare each observed mechanical stop
   // against the binding, not against another image of the same sprite.
   const pose=button=>button.locator('canvas[data-painted]').evaluate(c=>Number(c.dataset.pose));
   const bpos=async button=>button.evaluate(node=>{
     const b=node.getBoundingClientRect();return [Math.round(b.x+b.width/2),Math.round(b.y+b.height/2)];
   });
   const number=(node,attr)=>node.getAttribute(attr).then(Number);
   async function sweep(button,index,side){
     const key=await button.getAttribute('data-parameter');
   const slider=false;
     const lo=await number(button,'aria-valuemin'),hi=await number(button,'aria-valuemax');
     const rect=await button.boundingBox();
     const steps=250;
     const stops=await scales.nth(index).locator('text').evaluateAll(nodes=>nodes.map(text=>{
       const b=text.getBoundingClientRect();return [text.textContent,b.x+b.width/2,b.y+b.height/2];
     }));
     assert.deepEqual(stops.map(row=>Number(row[0])),[1,2,3,4,5,6,7,8,9,10]);
     await button.press('Home');await wait(190);
     assert.equal(await number(button,'aria-valuenow'),lo);
     const [x,y]=await bpos(slider?button.locator('.cap'):button);
     await button.evaluate(b=>b.blur());
     await p.mouse.move(x,y);await p.mouse.down();
     let prev=-1;const positions=[];
     for(const ratio of [0,.25,.5,.75,1]){
       await p.mouse.move(x,y-Math.ceil(ratio*steps));await wait(52);
       const value=await number(button,'aria-valuenow'), amount=(value-lo)/(hi-lo);
       assert(amount>=prev&&Math.abs(amount-ratio)<.017,key+' '+amount+' vs '+ratio);
       const visual=((await pose(button))-.5)*360/269+.5;
       const measured=await button.locator('canvas').boundingBox();
       const error=Math.hypot(measured.x+measured.width/2-rect.x-rect.width/2,measured.y+measured.height/2-rect.y-rect.height/2);
       assert(error<.13,'axis shifted by '+error);
       const after=await scales.nth(index).locator('text').evaluateAll(nodes=>nodes.map(text=>{
         const b=text.getBoundingClientRect();return [text.textContent,b.x+b.width/2,b.y+b.height/2];
       }));
       assert.deepEqual(stops,after,'panel numerals turned with '+key);
       assert(Math.abs(visual-amount)<.003,key+' '+visual+' vs '+amount);
       positions.push({value,visual});
       prev=amount;
       await piece('throw-'+side+'-'+index+'-'+ratio,button,64,43);
       if(!index)await piece(side+'-dial-'+ratio,button,73);
     }
     await p.mouse.up();await wait(260);
     assert.equal(await number(button,'aria-valuenow'),hi);
     await button.dblclick();await wait(255);
     units.push({key,positions});
   }
   if(!process.argv.includes('--windows')) for(const side of ['front']){
     await settled();
     const sliders=el('.hp-control[role=slider]');
     for(let i=0;i<await sliders.count();i++)await sweep(sliders.nth(i),i,side);
     const levers=el('.hp-lever');
     for(let i=0;i<await levers.count();i++){
       const b=levers.nth(i),initial=await pose(b);
       const key=await b.getAttribute('data-parameter')||'@power';
       const [x,y]=await bpos(b);
       const from=await b.getAttribute('aria-pressed');
       const isPower=key==='@power';
       const mechanical=()=>b.locator('[data-part=mark-power]').getAttribute('data-contact');
       const trace=async()=>{
         if(!isPower)return;
         await b.evaluate(n=>{
           const part=n.querySelector('[data-part=mark-power]');
           const lamp=n.closest('.hp-body').querySelector('.hp-lamps [data-layer=filament]');
           const list=window.powerSequence=[];
           const start=performance.now();
           const target=part.dataset.contact!=='true';
           window.powerSettled=false;
           let stable=0;
           function step(t){
             list.push([+(t-start).toFixed(2),+part.querySelector('canvas').dataset.pose,part.dataset.contact==='true',
               +Number(getComputedStyle(lamp).opacity).toFixed(3)]);
             // A delayed animation frame may be the first after the
             // click. End only after contact, lever and filament settle.
             const [,pose,contact,opacity]=list.at(-1);
             stable=pose===+target&&contact===target&&opacity===+target?stable+1:0;
             if(stable>=3){window.powerSettled=true;return;}
             if(t-start<2500)requestAnimationFrame(step);
           }
           requestAnimationFrame(step);
         });
       };
       const inspect=async(on)=>{
         if(!isPower)return;
         await p.waitForFunction(()=>window.powerSettled,null,{timeout:2800});
         const phases=await p.evaluate(()=>window.powerSequence);
         fs.writeFileSync(path.join(dir,'pilot-'+(on?'on':'off')+'.json'),JSON.stringify(phases,null,2));
         for(const [,v,lit] of phases)assert.equal(lit,v>=.5,'pilot changed on wrong side of switch');
         assert.equal(phases.filter((v,i)=>i&&phases[i-1][2]!==v[2]).length,1,'contact must switch once');
         assert.equal(await mechanical(),String(on));
         assert.equal(phases.at(-1)[3],Number(on));
       };
       const faces=[];
       await p.mouse.move(x,y);await p.mouse.down();
       for(const n of [0,7,14,22,29]){
         await p.mouse.move(x,y+(initial===1?n:-n));await wait(65);
         faces.push(await pose(b));
         if(isPower)assert.equal(await mechanical(),from,'preview cannot switch the pilot');
         assert.equal(await b.getAttribute('aria-pressed'),from);
         assert(Math.abs(Math.abs(await pose(b)-initial)-n/29)<.012);
         await piece(side+'-toggle-'+i+'-'+n,b,109);
       }
       await p.keyboard.press('Escape');await p.mouse.up();await wait(221);
       assert.equal(await pose(b),initial);
       if(isPower)assert.equal(await mechanical(),from,'Escape cannot switch the pilot');
       await trace();await b.click();await wait(290);await inspect(!initial);
       assert.equal(await pose(b),1-initial);
       assert.notEqual(await b.getAttribute('aria-pressed'),from);
       if(key==='@power')await piece('power-off');
       await trace();await b.click();await wait(290);await inspect(!!initial);
       assert.equal(await pose(b),initial);
       units.push({key,faces});
     }
     console.log(side,units.length, 'controls checked');
   }
   if(!process.argv.includes('--windows')){
     assert.equal(units.length,8);
     fs.writeFileSync(path.join(dir,'actions.json'),JSON.stringify(units,null,2));
   }
   await p.reload();await settled();
   await dim(1512,1040);
   const body=frame;
   const start=await frame.boundingBox();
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
   const mic=el('.hp-rig[data-mic=A]'),target=await mic.boundingBox();
   assert(target);
   const menus=el('.equipment-mic-menu');
   const micB=el('.hp-rig[data-mic=B]');
   const tapLetter=async key=>{
     const n=key==='A'?mic:micB;
     const b=await n.boundingBox();
     await p.mouse.click(b.x+b.width*.5,b.y+b.height*.5);
   };
   for(const pair of ['AB','BA']){
     await tapLetter(pair[0]);await tapLetter(pair[1]);await wait(365);
     assert.equal(await menus.count(),1,pair+' opens a single microphone menu');
     assert.equal(await el('.hp-rig[aria-expanded=true]').getAttribute('data-mic'),pair[1]);
     await shot('menu-'+pair);
     await press('z');assert.equal(await menus.count(),0,'zoom must close the microphone menu');
     await press('z');
   }
   await tapLetter('A');await p.mouse.click(10,150);await wait(325);
   assert.equal(await menus.count(),0,'out-of-target click cancels the pending menu');
   await tapLetter('A');await p.keyboard.press('z');await wait(355);
   assert.equal(await menus.count(),0,'zoom cancels a menu that has not opened yet');
   await press('z');
   await mic.dblclick();await wait(315);
   assert.equal(await menus.count(),0,'reset must not open the chooser');
   await micB.press('Enter');await wait(120);
   assert.equal(await menus.count(),1);
   await mic.press('Enter');await wait(120);
   assert.equal(await menus.count(),1);
   assert.equal(await mic.getAttribute('aria-expanded'),'true');
   await press('Escape');assert.equal(await menus.count(),0);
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
   const choices=el('.equipment-mic-menu button');
   const names=await choices.allTextContents();
   console.log('Mics',JSON.stringify(names));
   // Each selectable capsule must use the 3D connector, wrap and continuous
   // lead on both channels. A UI fallback that only works for the default
   // character of the preset is not allowed.
   const kinds=['Condenser 414','Condenser 87','Dynamic 57','Velo-8','Dynamic 421','Condenser 84','Dynamic 441'];
   assert.deepEqual(names.map(k=>k.replace('✓','').trim()),[...kinds,'Выключить']);
   await press('Escape');
   await dim(2540,1780);
   const audit=[];
   for (const [letter,button] of [['A',mic],['B',micB]]){
     // Without an override the mic follows the recorded capsule, so a change
     // may move it. Nudge each one to test persistence of manual positioning.
     const previous=await button.getAttribute('data-x');
     const [gx,gy]=await bpos(button);
     await p.mouse.move(gx,gy);await p.mouse.down();
     await p.mouse.move(gx+(letter==='B'?-78:-105),gy+(letter==='B'?49:62),{steps:6});await p.mouse.up();await wait(203);
     assert.notEqual(await button.getAttribute('data-x'),previous);
     const x=await button.getAttribute('data-x'),y=await button.getAttribute('data-y');
     for(const kind of kinds){
       await button.press('Enter');await wait(128);
       const choice=choices.filter({hasText:kind});
       assert.equal(await choice.count(),1,kind);
       await choice.click();await wait(180);
       assert.equal(await button.getAttribute('data-capsule'),kind.toLowerCase().replace(' ','-'));
       assert.equal(await button.locator('.hp-connector,.hp-id-tape').count(),2,kind);
       assert.equal(await button.getAttribute('data-x'),x);
       assert.equal(await button.getAttribute('data-y'),y);
       assert.equal(await el('.hp-lead[data-lead='+letter+'] [data-layer=sheath]').count(),1,kind);
       assert.equal(await el('.hp-clamp,svg.hp-cable,.hp-xl,.equipment-mic-fallback').count(),0,kind);
       await p.mouse.move(8,50);
       const coords=await button.evaluate(n=>{
         const photo=n.querySelector('img');
         if(!photo?.complete||!photo?.naturalWidth)throw Error('Missing microphone photo');
         const centre=b=>[b.x+b.width/2,b.y+b.height/2];
         const z=centre(n.querySelector('.hp-contact').getBoundingClientRect());
         const s=centre(n.querySelector('.hp-connector').getBoundingClientRect());
         const b=n.querySelector('.hp-id-tape').getBoundingClientRect();
         return {axis:z,plug:s,tape:centre(b)};
       });
       audit.push({letter,kind,x,y,...coords});
       await piece('rig-'+letter+'-'+kind.replace(' ','-'),button,79);
     }
     await button.press('Enter');await wait(105);
     await choices.filter({hasText:'Condenser 87'}).click();await wait(183);
     assert.equal(await button.getAttribute('data-capsule'),'condenser-87');
   }
   assert.equal(audit.length,14);
   fs.writeFileSync(path.join(dir,'microphones.json'),JSON.stringify(audit,null,2));
   await dim(1512,1040);
   await micB.press('End');await wait(220);
   assert.notEqual(await micB.getAttribute('data-x'),audit.at(-1).x);
   await p.keyboard.press('z');await wait();
   assert((await body.boundingBox()).width>1.5*start.width);
   await shot('zoom');
   await p.keyboard.press('z');await wait();
   for(const [w,h] of [[1903,820],[913,601],[750,405],[615,500],[390,840],[320,550],[1360,824],[320,960],[420,690],[1025,618]]){
     await p.setViewportSize({width:w,height:h});await wait(160);
     const bounds=await body.boundingBox();
     const bars=await el('.proofbar').evaluate(el=>({width:el.scrollWidth,top:el.getBoundingClientRect().bottom}));
     assert(bounds.x>=-.2&&bounds.y>=bars.top-.2&&bounds.x+bounds.width<w+.1&&bounds.y+bounds.height<h+.1,w+' size '+JSON.stringify(bounds));
     assert(bars.width<=w,w+' toolbar '+bars.width);
     await verifyTails(w,h);
     if(w===390||w===750||w===320)await shot('narrow'+w);
   }
   await p.reload();await settled();
   for(const [w,h] of [[390,840],[750,405],[1400,800],[320,960]]){
     await dim(w,h);await p.reload();await settled();
     for(const letter of ['A','B']){
       const mic=el('.hp-rig[data-mic='+letter+']'),box=await mic.boundingBox();
       const at=await mic.evaluate(el=>{const b=el.querySelector('.hp-contact').getBoundingClientRect();return [b.x+b.width/2,b.y+b.height/2]});
       const b=await el('.hp-stack-bottom').boundingBox();
       await p.mouse.move(box.x+box.width/2,box.y+box.height/2);
       await p.mouse.down();
       await p.mouse.move(box.x+box.width/2+(letter==='A'?b.width*.446:b.width*.554)+b.x-at[0],box.y+box.height/2+b.height*.776+b.y-at[1],{steps:6});await p.mouse.up();
     }
     await wait(550);assert.equal(await menus.count(),0);await shot('lower'+w);
     await verifyTails(w,h);
     await press('z');await wait(180);await shot('zoomed'+w);
     const visible=await el('.equipment-viewport').boundingBox();
     assert(visible.y+visible.height>=h-2,'zoom pane ends before the window');
     const chosen=await el('.hp-rig[data-mic=B] .hp-contact').boundingBox();
     const cx=chosen.x+chosen.width/2,cy=chosen.y+chosen.height/2;
     assert(cx>=visible.x&&cx<=visible.x+visible.width&&cy>=visible.y&&cy<=visible.y+visible.height,
        'last moved capsule missing after zoom '+JSON.stringify({w,h,cx,cy,visible}));
     await press('z');
   }
   // With the close recorded pair the outlines can overlap. A foreground
   // microphone must stay grabbable through the neighbour's transparent
   // gutters before and after the approach of the pointer.
   await dim(1920,1080);await p.reload();await settled();
   await micB.press('Enter');await wait(162);
   await choices.filter({hasText:'Dynamic 57'}).click();await wait(260);
   const centre=async locator=>{
     const box=await locator.boundingBox();return [box.x+box.width/2,box.y+box.height/2];
   };
   const reach=async(letter,dx,dy,name)=>{
     const active=letter==='B'?micB:mic, quiet=letter==='B'?mic:micB;
     const before=await centre(quiet.locator('.hp-contact'));
     const mark=active.locator('.hp-contact'),pos=await centre(mark);
     const [a,b]=await centre(active);
     const disk=await el('[data-cone="0"]').boundingBox();
     const x=disk.x+disk.width*(.5+.422*dx),y=disk.y+disk.height*(.5+.422*dy);
     await p.mouse.move(a,b);await wait(54);
     const owner=await p.evaluate(([x,y])=>document.elementFromPoint(x,y)?.closest('[data-mic]')?.dataset.mic,[a,b]);
     assert.equal(owner,letter,name+' grip taken by '+owner);
     const scroll=()=>el('.equipment-viewport').evaluate(pane=>[pane.scrollLeft,pane.scrollTop]);
     const drag=async()=>{
       await p.mouse.down();
       await p.mouse.move(a+x-pos[0],b+y-pos[1],{steps:10});await wait(95);
     };
     const fixed=await scroll();
     if(name==='zoomed-independent'){
       const getPair=()=>el('.hp-rig').evaluateAll(nodes=>nodes.map(n=>[n.dataset.x,n.dataset.y]));
       const start=await getPair();
       await drag();
       assert.notDeepEqual(await getPair(),start);
       await p.keyboard.press('Escape');
       await p.mouse.up();await wait(135);
       assert.deepEqual(await getPair(),start,'cancelled microphone must return to the original position');
       assert.deepEqual(await scroll(),fixed,'a cancelled gesture scrolled the viewport');
       await p.mouse.move(a,b);await wait(55);
     }
     try{
       await drag();
       assert.deepEqual(await scroll(),fixed,'do not pan while dragging');
       assert.equal(await active.getAttribute('data-dragging'),'true');
       const at=await centre(mark);
       assert(Math.hypot(at[0]-x,at[1]-y)<2.1,name+' missed target');
       assert.deepEqual(await centre(quiet.locator('.hp-contact')),before);
     }finally{await p.mouse.up();}
     await p.mouse.move(7,11);await wait(464);await shot(name);
     const cut=await el('.equipment-viewport').boundingBox();
     const spot=await mark.boundingBox();
     assert(spot.x>=cut.x&&spot.x+spot.width<=cut.x+cut.width&&spot.y>=cut.y&&spot.y+spot.height<=cut.y+cut.height,
        'capsule not revealed in '+name+' '+JSON.stringify([spot,cut]));
   };
   await reach('A',-.35,.49,'crossing');
   await reach('B',.37,-.58,'independent');
   await reach('B',-.64,-.14,'split-left');
   await reach('A',.48,.35,'split-both');
   await dim(1903,820);await press('z');await wait(405);
   await reach('A',-.35,.49,'zoomed-crossing');
   await reach('B',.37,-.58,'zoomed-independent');
   await press('z');
   assert.deepEqual(errors,[]);
   console.log('2 designs •',units.length,'gestures • 2 microphones • 10 window sizes • offline');
 }finally{await browser.close()}
})().catch(err=>{console.error(err.stack?.slice(0,760));process.exitCode=1;});
