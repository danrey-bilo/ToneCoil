// Portable Satch 60 / Green audit. Compare the two projections, the plywood cut-outs,
// every installed capsule, both live positions and the two cable exits.
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const {chromium}=require('playwright-core');
const {pathToFileURL}=require('node:url');
const file=path.resolve(process.argv[2]||path.join(__dirname,'../../out/Satch-60/Satch-60.html'));
const dir=path.resolve(process.argv[3]||path.join(__dirname,'../../out/atelier-checks/Satch-60'));
const angled=path.basename(file).toLowerCase().includes('green');
const inclination=14.375/Math.hypot(14.375,3.3125);
fs.mkdirSync(dir,{recursive:true});
(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
 try{
   const p=await browser.newPage({viewport:{width:1512,height:1040},locale:'ru-RU'});
   p.setDefaultTimeout(4400);
   const errors=[];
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
     assert.equal(await el('.hp-lead canvas').count(),4);
   }
   const dim=async(width,height)=>{await p.setViewportSize({width,height});await wait(315)};
   await p.goto(pathToFileURL(file).href);
   await wait(570);await shot('01-Front');await settled();
   const face=el(angled?'.hp-baffle.hp-sg':'.hp-baffle.hp-s60');
   assert.equal(await face.count(),1);
   assert.equal(await el('.hp-lead').count(),2);
   assert.equal(await el('.hp-control').count(),0);
   assert.equal(await el('.hp-rig').count(),2);
   const bpos=async loc=>{const b=await loc.boundingBox();return [b.x+b.width/2,b.y+b.height/2]};
   const rects=async select=>face.locator(select).evaluateAll(list=>list.map(n=>{
     const {x,y,width,height}=n.getBoundingClientRect();return {x:x+width/2,y:y+height/2,w:width,h:height};
   }));
   const cones=await rects('.hp-speakers [data-cone]');
   const holes=await rects('[data-layer=aperture]>g>ellipse:first-child');
   const front=await face.boundingBox();
   const sx=angled?29.75*25.4/(front.width*1177/1254):770/(front.width*1178/1254);
   const sy=angled?29.25*25.4/(front.height*1162/1254):755/(front.height*1161/1254);
   const close=(a,b,tol=.08)=>assert(Math.abs(a-b)<tol,'expected '+b+' got '+a);
   assert.equal(cones.length,4);assert.equal(holes.length,4);
   const stock=await face.locator('.hp-speakers [data-cone]').evaluateAll(nodes=>new Set(nodes.map(n=>n.getAttribute('href'))).size);
   assert.equal(stock,4,'each driver must use its own cloth and paper grain');
   assert.equal(await face.locator(angled?'[data-layer=script-shadow],[data-layer=piping]':'[data-layer=script-shadow],[data-layer=caster-cups]').count(),2);
   for(const [i,d] of cones.entries()){
     close(d.w*sx,d.h*sy);close(d.w*sx*320/384,309);
     close(holes[i].w*sx,283);close(holes[i].h*sy,283*(angled&&i%2===0?inclination:1));
     close(holes[i].x,d.x);close(holes[i].y,d.y);
   }
   for(const [a,b] of [[0,2],[3,1]]){close((cones[b].x-cones[a].x)*sx,angled?350:342);close(cones[a].y,cones[b].y)}
   for(const [a,b] of [[0,3],[2,1]]){close((cones[b].y-cones[a].y)*sy,angled?(877-357.45)*29.25*25.4/1162:330);close(cones[a].x,cones[b].x)}
   fs.writeFileSync(path.join(dir,'geometry.json'),JSON.stringify({front,sx,sy,cones,holes},null,2));
   await press('m');await shot('02-Case');
   await press('g');await shot('03-Baffle');
   assert.equal(await el('.hp-cover').isVisible(),false);
   assert.equal(await el('.hp-satch-signs').isVisible(),false);
   await press('m');await shot('04-OnAxis');
   await press('g');assert(await el('.hp-satch-signs').isVisible());
   await press('1');await shot('05-Stock');
   assert.equal(await face.count(),0);
   await press('2');await settled();
   // If the original capture has a twin at identical x/y, a round trip
   // through the picker must return the actual profile index.
   for(const letter of ['A','B']){
     const entry=el('.hp-rig[data-mic='+letter+']');
     const original=await entry.getAttribute('data-position');
     const model=await entry.getAttribute('data-capsule');
     const recorded=await entry.evaluate(n=>[n.dataset.x,n.dataset.y]);
     const pick=async label=>{
       await entry.press('Enter');await wait(108);
       await el('.equipment-mic-menu button').filter({hasText:label}).click();await wait(137);
     };
     await entry.press('Shift+ArrowUp');await wait(179);
     await pick('Dynamic 421');
     await pick(model==='dynamic-57'?'Dynamic 57':'Condenser 87');
     await entry.press('End');await wait(179);
     assert.equal(await entry.getAttribute('data-position'),original,letter+' lost profile capture');
     assert.deepEqual(await entry.evaluate(n=>[n.dataset.x,n.dataset.y]),recorded);
   }
   await p.reload();await settled();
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
   if(angled){
     // The folded tape replaces a stamp too small to read. A press on
     // the letter and a drag by the paper must hit the same capsule.
     for(const [w,h] of [[320,960],[390,840],[750,405],[935,826]]){
       await dim(w,h);
       const b=await frame.boundingBox();
       const compact=b.width<540;
       for(const [letter,button] of [['A',mic],['B',micB]]){
         const band=button.locator('.hp-id-tape');
         assert.equal(await band.getAttribute('data-folded'),compact?'true':null);
         if(!compact)continue;
         const stamp=await band.evaluate(band=>{
           const rig=band.closest('.hp-rig');
           const a=-parseFloat(rig.style.getPropertyValue('--hp-tilt'))*Math.PI/180;
           const y=8.35*Number(rig.style.getPropertyValue('--hp-up'));
           const x=.27;
           const b=band.getBoundingClientRect();
           const u=b.x+b.width/2+x*Math.cos(a)-y*Math.sin(a);
           const v=b.y+b.height/2+x*Math.sin(a)+y*Math.cos(a);
           return {u,v,hit:document.elementFromPoint(u,v)===band};
         });
         assert(stamp.hit,'folded label is unresponsive');
         const pt=async()=>button.evaluate(n=>[n.dataset.x,n.dataset.y]);
         const before=await pt();
         await p.mouse.click(stamp.u,stamp.v);await wait(331);
         assert.equal(await button.getAttribute('aria-expanded'),'true');
         await press('Escape');
         assert.deepEqual(await pt(),before);
         await p.mouse.move(stamp.u,stamp.v);await p.mouse.down();
         await p.mouse.move(stamp.u+(letter==='A'?21:-21),stamp.v-13,{steps:7});
         await p.mouse.up();await wait(298);
         assert.notDeepEqual(await pt(),before);
         assert.equal(await menus.count(),0);
         await button.press('End');await wait(214);
         assert.deepEqual(await pt(),before);
       }
       await p.evaluate(()=>document.activeElement?.blur());await shot('tag-'+w);
     }
   }
   await dim(1512,1040);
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
   const kinds=angled?['Dynamic 57','Dynamic 421','Condenser 87','Condenser 414']:['Condenser 414','Dynamic 57','Condenser 87','Dynamic 421'];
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
   assert.equal(audit.length,8);
   for(const [letter,button] of [['A',mic],['B',micB]]){
     const key='[data-mic='+letter+']';
     await button.press('Enter');await wait(121);
     await choices.filter({hasText:'Выключить'}).click();await wait(216);
     assert.equal(await el('.hp-lead[data-lead='+letter+']').count(),0);
     assert.equal(await el('.hp-rig').count(),1);
     const plus=el('.hp-add'+key);
     assert.equal(await plus.count(),1);
     await piece('removed-'+letter);
     await plus.press('Enter');await wait(124);
     await choices.filter({hasText:'Condenser 87'}).click();await wait(210);
     assert.equal(await button.getAttribute('data-capsule'),'condenser-87');
     assert.equal(await el('.hp-lead').count(),2);
     await button.press('Shift+ArrowLeft');await wait(180);
   }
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
     if(w===390||w===750||w===320)await shot('narrow'+w+'x'+h);
   }
   await p.reload();await settled();
   for(const [w,h] of [[390,840],[750,405],[1400,800],[320,960]]){
     await dim(w,h);await p.reload();await settled();
     for(const letter of ['A','B']){
       const mic=el('.hp-rig[data-mic='+letter+']'),box=await mic.boundingBox();
       const at=await mic.evaluate(el=>{const b=el.querySelector('.hp-contact').getBoundingClientRect();return [b.x+b.width/2,b.y+b.height/2]});
       const b=await face.boundingBox();
       await p.mouse.move(box.x+box.width/2,box.y+box.height/2);
       await p.mouse.down();
       await p.mouse.move(box.x+box.width/2+(letter==='A'?b.width*.202:b.width*.82)+b.x-at[0],box.y+box.height/2+b.height*(letter==='A'? .406 : .813)+b.y-at[1],{steps:6});await p.mouse.up();
     }
     await wait(550);assert.equal(await menus.count(),0);await shot('lower'+w);
     await verifyTails(w,h);
     await press('z');await wait(180);await shot('zoomed'+w);
     const visible=await el('.equipment-viewport').boundingBox();
     assert(visible.y+visible.height>=h-2,'zoom pane ends before the window');
     const cut=await frame.boundingBox();
     if(cut.width<visible.width+1){
       assert(cut.x>=visible.x-1&&cut.x+cut.width<=visible.x+visible.width+1,
         'cable canvas extended horizontal pan '+JSON.stringify({w,h,visible,cut}));
     }
     const chosen=await el('.hp-rig[data-mic=B] .hp-contact').boundingBox();
     const cx=chosen.x+chosen.width/2,cy=chosen.y+chosen.height/2;
     assert(cx>=visible.x&&cx<=visible.x+visible.width&&cy>=visible.y&&cy<=visible.y+visible.height,
        'last moved capsule missing after zoom '+JSON.stringify({w,h,cx,cy,visible}));
     await press('z');
   }
   assert.deepEqual(errors,[]);
   console.log('2 designs • 4 independent cones • 8 microphone assemblies • 10 window sizes • offline');
 }finally{await browser.close()}
})().catch(err=>{console.error(err.stack?.slice(0,760));process.exitCode=1;});
