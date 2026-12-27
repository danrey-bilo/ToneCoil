// node hardware/renderer/check-peavey.cjs out/Peavey-5150/Peavey-5150.html ../QA/SjAudit1
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const {pathToFileURL}=require('node:url');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const checkInk=require('./check-peavey-print.cjs');
const [, ,source,directory]=process.argv;
const out=path.resolve(directory);
const url=pathToFileURL(path.resolve(source)).href;
fs.mkdirSync(out,{recursive:true});
const suffix='_Peavey5150Satriani';
const strip=[65,403,1471,125];

// Native scale, original zoom and the two stereo rails must all land on
// opaque metal. Transparent edge antialiasing lives outside the contact.
async function assertSolidEnds(input) {
  const {data:a,info:{width:w,height:h}}=await sharp(input).ensureAlpha().extractChannel('alpha').raw().toBuffer({resolveWithObject:true});
  for(const ratio of [.15,.50,.85])for(const side of [-1,1]){
    const row=Math.floor(ratio*h);
    for(let y=row-2;y<=row+2;y++)for(let dx=Math.ceil(w*.014);dx<=Math.ceil(w*.035);dx++){
      const x=side<0?dx:w-1-dx;
      assert.equal(a[y*w+x],255,'Translucent metal on '+w+'px card at '+x+','+y);
    }
  }
}

async function inspect(p) {
 const errors=[];
 p.setDefaultTimeout(7500);
 p.on('pageerror',err=>errors.push(err.message));
 p.on('requestfailed',q=>errors.push(q.url().slice(0,84)));
 await p.route(/^https?:/,r=>r.abort());
 const el=s=>p.locator(s), hold=ms=>p.waitForTimeout(ms);
 const face=el('.proof-stage .equipment-body[data-hardware-id=sj50]');
 const sw=key=>el('.hp-control[data-parameter="'+key+suffix+'"]');
 const power=el('.hp-control[data-power]');
 const state=async loc=>Number(await loc.getAttribute('data-position'));
 const snapshot=async(label,region,hover=false)=>{
   if(!hover){await p.mouse.move(8,8);await hold(154);}
   const {x,y,width}=await face.boundingBox();
   const r=width/1600;
   const box=region||[0,0,1600,604];
   const clip={x:x+box[0]*r,y:y+box[1]*r,width:box[2]*r,height:box[3]*r};
   return p.screenshot({clip,path:path.join(out,label+'.png')});
 };
 await p.goto(url);
 const ready=async()=>{
  await p.waitForFunction(()=>document.querySelectorAll('.hp-body canvas[data-painted=true]').length===13);
  await p.evaluate(()=>document.fonts.ready);await hold(447);
 };
 await ready();
 assert.equal(await face.count(),1);
 assert.equal(await el('.hp-control').count(),13);
 assert.equal(await el('.hp-push').count(),3);
 assert.equal(await el('.hp-rocker').count(),1);
 assert.equal(await el('.hp-control[role=slider]').count(),9);
 const origin=await snapshot('01-Amplifier');
 await snapshot('02-Console',strip);
 const geometry=await face.evaluate(node=>{
   const B=node.getBoundingClientRect();
   const local=e=>{
     const {x,y,width,height}=e.getBoundingClientRect();
     return [x-B.x,y-B.y,width,height].map(t=>t*1600/B.width);
   };
   const graphics=[...node.querySelectorAll('[data-scale=fixed]')].map(e=>{
     const paths=[...e.querySelectorAll('text')];
     return paths.map(v=>[+v.textContent,+v.getAttribute('x'),+v.getAttribute('y')-.338*v.getAttribute('font-size')]);
   });
   const buttons=[...node.querySelectorAll('.hp-push-shell,.hp-toggle')].map(e=>[e.closest('button').title,local(e)]);
   const buttonsText=[...node.querySelectorAll('[data-layer=print] text')].filter(e=>['CHANNEL','BRIGHT','CRUNCH'].includes(e.textContent)).map(e=>{
      const b=e.getBoundingClientRect(),x=b.x+.5*b.width,y=b.y+.5*b.height;
      return [e.textContent,document.elementFromPoint(x,y)?.closest('button')?.dataset.parameter];
   });
   const centres=[...node.querySelectorAll('.hp-dial-hit')].map(e=>{const [x,y,w,h]=local(e);return [x+w/2,y+h/2]});
   const span=parseFloat(getComputedStyle(node.querySelector('.hp-dial .hp-part')).width)*1600/B.width;
   return {buttons,buttonsText,centres,span,graphics};
 });
 fs.writeFileSync(path.join(out,'geometry.json'),JSON.stringify(geometry,null,2));
 for(const [label,k] of geometry.buttonsText)assert(k?.toUpperCase().includes(label),'Caption missed '+label);
 assert.equal(geometry.buttonsText.length,3);
 assert.equal(geometry.graphics.length,9);
 for(const face of geometry.graphics){
    assert.equal(face.length,11);
    for(const [i,x,y] of face)assert(Math.abs(Math.atan2(x,-y)*180/Math.PI-(-140+i*28))<.003);
 }
 const blank=await p.addStyleTag({content:'.hp-control{visibility:hidden!important}'});
 await snapshot('03-Face');
 const removeInk=await p.addStyleTag({content:'.hp-face [data-layer=print],.hp-face [data-layer=rules],.hp-face [data-layer=signature],.hp-face [data-layer=scales],.hp-face [data-layer=fasteners],.hp-lamps{visibility:hidden!important}'});
 await snapshot('04-Bare');
 // True layer dependency: removing the steel also removes its cast, with no
 // residual pattern in glass, open air or the ends of the transformer shelf.
 const detach=await p.addStyleTag({content:'.hp-body,.hp-face{filter:none!important;transition:none!important}.hp-face [data-layer=cloth],.hp-face [data-layer=shield],.hp-face [data-layer=model]{display:none!important}'});
 assert.equal(await face.locator('[data-layer=cloth] > [data-layer=mesh-cast]').count(),1);
 assert.equal(await face.locator('[data-layer=mesh-cast]').isVisible(),false);
 await hold(430);
 const interior=await snapshot('05-Interior');
 const removeCast=await p.addStyleTag({content:'.hp-face [data-layer=mesh-cast]{display:none!important}'});
 const clearInterior=await snapshot('05-NoCast',[0,0,1600,604]);
 // Tile boundaries can round neighbouring levels of a gradient by 1.
 // Check decoded pixels, both within the aperture and across the full head.
 const [a,b]=await Promise.all([interior,clearInterior].map(d=>sharp(d).removeAlpha().raw().toBuffer()));
 const {width:vw,height:vh}=await sharp(interior).metadata();
 assert.equal(a.length,b.length);
 const diff={width:vw,height:vh,changed:0,aperture:0,max:0};
 for(let i=0;i<a.length;i+=3){
   const delta=Math.max(Math.abs(a[i]-b[i]),Math.abs(a[i+1]-b[i+1]),Math.abs(a[i+2]-b[i+2]));
   if(!delta)continue;
   diff.changed++;
   diff.max=Math.max(diff.max,delta);
   const x=(i/3%vw)*1600/vw,y=Math.floor(i/3/vw)*604/vh;
   if(x>=60&&x<1540&&y>=109&&y<409)diff.aperture++;
 }
 fs.writeFileSync(path.join(out,'detached.json'),JSON.stringify(diff,null,2));
 assert(diff.max<=1&&diff.aperture<vw*vh*.001,'Shadow remained on disconnected parts '+JSON.stringify(diff));
 await removeCast.evaluate(t=>t.remove());
 // Positive control. Display just the cast in the same aperture, keeping
 // the perforated metal hidden. A broken or empty layer cannot pass by
 // producing two blank images.
 const revealCast=await p.addStyleTag({content:'.hp-face [data-layer=cloth]{display:inline!important}.hp-face [data-layer=perforation]{display:none!important}'});
 assert.equal(await face.locator('[data-layer=mesh-cast]').isVisible(),true);
 assert.equal(await face.locator('[data-layer=perforation]').isVisible(),false);
 const castOnly=await snapshot('05-CastOnly');
 const shadow=await sharp(castOnly).removeAlpha().raw().toBuffer();
 assert.equal(shadow.length,b.length);
 const probe={changed:0,brightened:0,darkened:0,outside:0,max:0};
 for(let i=0;i<b.length;i+=3){
   const delta=b[i+1]-shadow[i+1];
   if(Math.abs(delta)<4)continue;
   const x=(i/3%vw)*1600/vw,y=Math.floor(i/3/vw)*604/vh;
   if(x<58||x>1542||y<107||y>411)probe.outside++;
   probe.changed++;probe.max=Math.max(probe.max,Math.abs(delta));
   if(delta>0)probe.darkened++;else probe.brightened++;
 }
 fs.writeFileSync(path.join(out,'shadow.json'),JSON.stringify(probe,null,2));
 assert.equal(probe.outside,0);
 assert(probe.darkened>vw*vh*.001&&probe.brightened<probe.darkened*.01,'Cast missing, leaked or reversed '+JSON.stringify(probe));
 await revealCast.evaluate(t=>t.remove());
 await detach.evaluate(t=>t.remove());
 const detached=await p.addStyleTag({content:'.hp-face [data-layer=cloth]{display:none!important}'});
 await snapshot('05-Stencils');
 await detached.evaluate(t=>t.remove());
 await removeInk.evaluate(t=>t.remove());
 const mask=await p.addStyleTag({content:'.hp-body{background:#000!important}.hp-face{filter:none!important}.hp-face > *:not([data-layer=scales]):not([data-layer=print]):not([data-layer=rules]),.hp-lamps{visibility:hidden!important}.hp-face text{fill:white!important;opacity:1!important}.hp-face [data-layer=rules] path{stroke:white!important}'});
 await snapshot('ink',strip);
 await mask.evaluate(t=>t.remove());
 await blank.evaluate(t=>t.remove());
 await checkInk(out,{...geometry,clip:strip,width:strip[2]});

 // Tab must frame each physical part without touching screen print. This
 // uses the same rasterized ink as the 281-angle mechanical clearance test.
 const ink=await sharp(path.join(out,'ink.png')).greyscale().raw().toBuffer();
 const normal=await sharp(await snapshot('Focus-clear',strip)).removeAlpha().raw().toBuffer();
 assert.equal(ink.length*3,normal.length);
 const focus=[],targets=face.locator('.hp-control');
 await targets.first().focus();
 await p.keyboard.press('Shift+Tab');
 for(let i=0;i<13;i++){
   await p.keyboard.press('Tab');
   const target=targets.nth(i);
   assert(await target.evaluate(n=>n.matches(':focus-visible')));
   const id=(await target.getAttribute('data-parameter'))?.split('_Peavey')[0]||'POWER';
   const image=await sharp(await snapshot('Focus-'+id,strip)).removeAlpha().raw().toBuffer();
   assert.equal(normal.length,image.length);
   const item={id,changed:0,ink:0};
   for(let j=0;j<ink.length;j++){
     const a=j*3;
     if(Math.max(Math.abs(normal[a]-image[a]),Math.abs(normal[a+1]-image[a+1]),
       Math.abs(normal[a+2]-image[a+2]))<=16)continue;
     item.changed++;
     if(ink[j]>=64)item.ink++;
   }
   focus.push(item);
 }
 await targets.last().blur();
 fs.writeFileSync(path.join(out,'focus.json'),JSON.stringify(focus,null,2));
 assert.deepEqual(focus.filter(a=>a.changed<125||a.ink>0),[],'Missing focus or overprinted ink. See focus.json.');

 const geometryBefore=JSON.stringify(geometry.graphics);
 const lamps=()=>el('.hp-lamps [data-mount=slot]').evaluateAll(ls=>ls.map(l=>Number(l.dataset.on==='true')));
 const faceHeater=()=>el('[data-layer=valves]').evaluate(g=>Number(getComputedStyle(g).opacity));
 const channel=sw('Channel'),bright=sw('Ch1_Bright'),crunch=sw('Ch1_Crunch');
 const eqCh=n=>'Ch'+(1+n);
 const mode=async n=>{
   assert.equal(await state(channel),n);
   assert.deepEqual(await lamps(),[1-n,n,1,1]);
   assert.equal(await faceHeater(),1);
   const fields=await el('.hp-control[role=slider]').evaluateAll(list=>list.map(e=>e.dataset.parameter.split('_Peavey')[0]));
   const labels=await el('.hp-control[role=slider]').evaluateAll(list=>list.map(e=>e.getAttribute('aria-label')));
   const group=n?'LEAD':'RHYTHM';
   assert.deepEqual(labels.slice(2,5),['LOW','MID','HIGH'].map(x=>group+' · '+x));
   const q=eqCh(n);
   assert.deepEqual(fields,['Ch1_PreGain','Ch2_PreGain',q+'_Low',q+'_Mid',q+'_High','Ch1_PostGain','Ch2_PostGain','Resonance','Presence']);
 };
 const poses=()=>el('.hp-control[role=slider]').evaluateAll(a=>a.map(e=>[e.dataset.parameter,+e.getAttribute('aria-valuenow'),Number(e.querySelector('.hp-dial').dataset.angle)]));
 const modes=[],keys=[],dials=[];
 const boundary=[86,407,470,119],pilots=[1235,403,303,125];
 await mode(1);
 const first=await poses();
 await snapshot('05-Lead',boundary);
 for(const [key,ctrl] of [['Channel',channel],['Bright',bright],['Crunch',crunch]]){
   const initial=await state(ctrl);
   for(const input of ['mouse-held','caption','Space','Enter']){
     const before=await state(ctrl);
     const area=await ctrl.boundingBox();
     if(input==='mouse-held'){
       await p.mouse.move(area.x+area.width/2,area.y+area.height/2);
       await p.mouse.down();await hold(154);assert.equal(await state(ctrl),before);
       await snapshot('Held-'+key,boundary,true);
       await p.mouse.up();
     }else if(input==='caption'){
       const hw=await face.locator('[data-layer=print] text').filter({hasText:new RegExp('^'+key.toUpperCase()+'$')}).boundingBox();
       await p.mouse.click(hw.x+hw.width/2,hw.y+hw.height/2);
     }else{
       await ctrl.focus();await p.keyboard.down(input);await hold(118);
       await p.keyboard.down(input);await p.keyboard.up(input);
     }
     await p.evaluate(()=>document.activeElement?.blur());await hold(335);
     const after=await state(ctrl);
     assert.equal(after,1-before,key+' '+input);
     await mode(await state(channel));
     if(input==='mouse-held'||input==='caption')await snapshot(key+'-'+after,boundary);
     keys.push({key,input,before,after,indicators:await lamps()});
   }
   assert.equal(await state(ctrl),initial);
 }
 await channel.click();await hold(335);await mode(0);
 await snapshot('06-Rhythm');
 await power.click();await hold(564);
 assert.equal(await state(power),0);
 assert.equal(await faceHeater(),0);
 assert.deepEqual(await lamps(),[0,0,0,0]);
 await snapshot('07-Off');
 await snapshot('Power-off',pilots);
 await power.click();await hold(569);await mode(0);
 await snapshot('Power-on',pilots);
 const getStatic=()=>face.locator('[data-scale=fixed]').evaluateAll(g=>g.map(e=>[e.getAttribute('transform'),e.innerHTML]));
 const degrees=await getStatic();
 const track=async(channelIndex,action)=>{
   const list=await poses();
   const goal=action==='Home'?0:10;
   await mode(channelIndex);
   for(const [field] of list){
     const ctrl=sw(field.slice(0,-suffix.length));
     await ctrl.press(action);
     await p.waitForFunction(([param,v])=>Number(document.querySelector('[data-parameter="'+param+'"]').getAttribute('aria-valuenow'))===v,[field,goal]);
   }
   await p.evaluate(()=>document.activeElement?.blur());await hold(364);
   const readings=await poses();
   for(const [field,value,angle] of readings) {
      assert.equal(value,goal,field);
      assert.equal(angle,goal?140:-140,field);
      dials.push({channel:channelIndex,field,value,angle});
   }
   assert.deepEqual(await getStatic(),degrees);
   await snapshot('Dials-'+channelIndex+'-'+action,strip);
 };
 const eqFields=async()=>(await poses()).slice(2,5).map(f=>f[1]);
 const captureMode=async n=>{
   await mode(n);
   const eq=await eqFields();modes.push({channel:n,eq});
   return eq;
 };
 await track(0,'Home');await track(0,'End');
 await channel.click();await hold(330);assert.deepEqual(await captureMode(1),first.slice(2,5).map(f=>f[1]));
 await track(1,'End');await track(1,'Home');
 await channel.click();await hold(362);assert.deepEqual(await captureMode(0),[10,10,10]);
 await channel.click();await hold(362);assert.deepEqual(await captureMode(1),[0,0,0]);
 assert.deepEqual(await getStatic(),degrees);
 assert.equal(new Set(dials.map(d=>d.field)).size,12);
 const numbering=await face.locator('[data-scale=fixed]').evaluateAll(nodes=>nodes.map(e=>[...e.querySelectorAll('text')].map(v=>[+v.textContent,+v.getAttribute('x'),+v.getAttribute('y')-.338*v.getAttribute('font-size')])));
 assert.equal(JSON.stringify(numbering),geometryBefore);
 assert.equal(await el('[data-layer=jack]').count(),2);
 assert.equal(await el('[data-layer=screws]').count(),8);
 assert.equal(await el('[data-layer=cloth]').count(),1);
 const {width,height}=await sharp(origin).metadata();
 fs.writeFileSync(path.join(out,'result.json'),JSON.stringify({width,height,modes,keys,dials,errors},null,2));
 console.log('Clear',width,height,keys.length,'presses',dials.length,'angles',modes);
 assert.deepEqual(errors,[]);
 console.log('13 inputs, labels, 9 fixed rings');
  await p.setViewportSize({width:390,height:824});await hold(210);
 await el('button[aria-label="Увеличение"]').click();await p.mouse.move(8,8);await hold(458);
 const controls=face.locator('.hp-control');const pane=el('.equipment-viewport');
 const rows=[];
 await pane.evaluate(v=>{v.scrollLeft=0;v.scrollTop=0;});
 for(const [w,h] of [[390,824],[763,390],[677,412]]){
  await p.setViewportSize({width:w,height:h}); await hold(216);
  await controls.first().focus();
  await p.keyboard.press('Shift+Tab');
  for (let k=0;k<25;k++){
    const i=k>12?24-k:k;
    await p.keyboard.press(k>12?'Shift+Tab':'Tab');await hold(19);
    const v=await controls.nth(i).evaluate(e=>{
     const a=e.getBoundingClientRect(),b=e.closest('.equipment-viewport'),r=b.getBoundingClientRect();
     let x=a.left+a.width/2,y=a.top+a.height/2;
     return {key:e.dataset.parameter?.split('_Peavey')[0]||'POWER',active:e===document.activeElement,
      label:e.getAttribute('aria-label'),shown:e.matches(':focus-visible'),visible:e.contains(document.elementFromPoint(x,y)),
      overflow:Math.max(r.left-a.left,a.right-r.left-b.clientWidth,r.top-a.top,a.bottom-r.top-b.clientHeight),
      scroll:[b.scrollLeft,b.scrollTop]};
    });
    if(v.key.startsWith('Ch2_'))assert(v.label?.startsWith('LEAD · '),v.label);
    if(v.key.startsWith('Ch1_')&&!v.key.includes('Bright')&&!v.key.includes('Crunch'))assert(v.label?.startsWith('RHYTHM · '),v.label);
    rows.push({k,w,...v}); if(!v.active||!v.shown||!v.visible||v.overflow>.5)console.log('Fail',k,w,v);
    if([1,4,9,12,22].includes(k))await p.screenshot({path:path.join(out,'Key-'+w+'-'+k+'.png')});
  }
 }
 fs.writeFileSync(path.join(out,'tab.json'),JSON.stringify(rows,null,2));console.log('keys',rows.length);
 assert.deepEqual(rows.filter(v=>!v.active||!v.shown||!v.visible||v.overflow>.5),[]);
 // No automatic recentering while a knob or a button is held near the edge.
 await p.setViewportSize({width:390,height:824});await hold(154);
 const record=[];
 for(const i of [1,3,7,12]){
  const t=controls.nth(i);
  const point=await t.evaluate((e,i)=>{
    const pane=e.closest('.equipment-viewport');
    const box=pane.getBoundingClientRect(),at=e.getBoundingClientRect();
    const x=at.x+at.width/2-box.x;
    pane.scrollLeft+=x-(i<7?19:pane.clientWidth-19);
    const v=e.getBoundingClientRect();
    return [v.x+v.width/2,v.y+v.height/2];
  },i);
  const before=await pane.evaluate(v=>[v.scrollLeft,v.scrollTop]);
  await p.mouse.move(...point);
  assert(await t.evaluate((n,xy)=>n.contains(document.elementFromPoint(xy[0],xy[1])),point));
  await p.mouse.down();await hold(101);
  const after=await pane.evaluate(v=>[v.scrollLeft,v.scrollTop]);
  await p.mouse.up();await hold(135);
  assert.deepEqual(before,after,'Key moved during pointer capture '+i);
  record.push({i,before,after,point});
 }
 fs.writeFileSync(path.join(out,'pointer.json'),JSON.stringify(record,null,2));
 assert.deepEqual(errors,[]);
}
(async()=>{
  for(const file of ['views/sj50-base.webp','cards/sj50.webp'])
    await assertSolidEnds(path.join(__dirname,'../art',file));
  const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking','--disable-gpu-rasterization']});
  try {await inspect(await browser.newPage({viewport:{width:2130,height:1080},deviceScaleFactor:2.5,locale:'ru-RU'}));}
  finally{await browser.close();}
})().catch(err=>{console.error(err);process.exitCode=1;});
