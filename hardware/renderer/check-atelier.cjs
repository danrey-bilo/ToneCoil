// Real, offline Chrome/Edge. Each editor is the React component from the app,
// fed a copy of the signed panel's UI state. No native bridge or audio service.
const {chromium}=require('playwright-core');
const path=require('node:path');
const fs=require('node:fs');
const {pathToFileURL}=require('node:url');
const assert=require('node:assert/strict');
const root=path.resolve(__dirname,'../..');
const base=process.argv[2]||path.join(root,'out/Atelier');
const out=process.env.TONECOIL_ART_QA ? path.resolve(process.env.TONECOIL_ART_QA,'atelier-checks') : path.join(root,'out/atelier-checks');
fs.mkdirSync(out,{recursive:true});
const expected=require('../controls.json');
const sharp=require('sharp');
const {validate}=require('./apply-finish.cjs');

async function run(){
 const browser=await chromium.launch({channel:process.env.TC_BROWSER??'chrome',headless:true,
   args:['--disable-background-networking']});
 const errors=[];
 try{
 const page=await browser.newPage({viewport:{width:1460,height:910},acceptDownloads:true});
 const el=selector=>page.locator(selector);
 const wait=async(ms=85)=>{await page.evaluate(()=>document.fonts.ready);await page.waitForTimeout(ms);};
 const save=async(name,button)=>{
   const task=page.waitForEvent('download');await button.click();
   const download=await task;const file=path.join(out,name);
   assert.equal(await download.failure(),null);await download.saveAs(file);return file;
 };
 const json=file=>JSON.parse(fs.readFileSync(file,'utf8'));
 const launch=async()=>{
   await page.goto('about:blank');
   await page.goto(pathToFileURL(path.resolve(base,'index.html')).href);
   await el('button[data-entry=v3m]').waitFor({state:'attached'});await wait();
 };
 const open=async id=>{await el('[data-entry="'+id+'"]').click();await wait(130);};
 const button=label=>page.getByRole('button',{name:label,exact:true});
 const snap=async name=>{await wait();await page.screenshot({path:path.join(out,name+'.png')});};
 page.setDefaultTimeout(7500);
 page.on('pageerror',e=>errors.push(String(e.message).slice(0,200)));
 page.on('console',e=>{if(e.type()==='error')errors.push(e.text().slice(0,210));});
 page.on('requestfailed',r=>{if(r.failure()?.errorText!=='net::ERR_ABORTED')errors.push(r.url().slice(0,135));});
 await page.route(/https?:\/\//,r=>{errors.push('Unexpected network request');r.abort();});
 await launch();
 const catalogue=await page.evaluate(()=>Object.fromEntries(Object.entries(ToneCoilArt.slots).map(([id,s])=>{
    const f=s.panel.equipment;return [id,{kind:f.kind,rear:Boolean((f.amp||f).flip)}];
 })));
 const seen={},drivers={};
 assert.equal(await el('[data-entry]').count(),Object.keys(catalogue).length+2);
 await snap('bench');
 for(const [id,{kind,rear}] of Object.entries(catalogue)){
   await open(id);
   if(kind!=='cabinet')for(const side of rear?['front','rear']:['front']){
     if(side==='rear'){await el('[data-side-tab=rear]').click();await wait();}
     const panel=el('.hp-body,.tw-hardware');
     assert.equal(await panel.count(),1,id);
     await page.waitForFunction(()=>[...(document.querySelector('.tw-hardware')?.shadowRoot??document)
       .querySelectorAll('canvas[data-hardware]')].every(c=>c.dataset.painted==='true'&&!c.dataset.failed));
     const controls=await el('.hp-body button,.tw-hardware button').evaluateAll(nodes=>
       nodes.filter(n=>!!n.offsetWidth&&!n.matches('.equipment-turn,[data-action]')).map(n=>{
         const tc=n.classList.contains('control');
         const kind=tc?n.classList[1]:n.getAttribute('role')==='slider'?(n.dataset.motion==='fader'?'fader':'dial'):'switch';
         const key=n.dataset.parameter||n.dataset.key||(n.classList.contains('equipment-power')?'@power':'??');
         const opt=n.dataset.option??(['override','select'].includes(n.dataset.lever)?n.dataset.lever:'');
         return [kind,key,opt].filter(Boolean).join(' ');
       }).sort());
     const name=id+'/'+side;
     assert.deepEqual(controls,expected[name],name);
     seen[name]=controls;
     const toggle=el('[data-toggle=print]');
     if(await toggle.count()){
       await toggle.click();
       assert.equal(await panel.locator('[data-layer=print]').first().isVisible(),false,name+' print did not hide');
       await toggle.click();
     }
     if(id==='jca100h'){
       const dials=panel.locator('.hp-dial-hit');
       assert.equal(await dials.count(),8);
       const labels=await panel.locator('[data-scale=fixed]').evaluateAll(scales=>
         scales.map(g=>[...g.querySelectorAll('text')].map(t=>t.textContent).join('')));
       assert.deepEqual(labels,Array(8).fill('0123456789'));
       for(const dial of await dials.all()){
         assert.equal(await dial.getAttribute('aria-valuemin'),'0');
         assert.equal(await dial.getAttribute('aria-valuemax'),'9');
         assert.doesNotMatch(await dial.getAttribute('title'),/Шкала|ToneCoil/);
       }
     }
     if(id==='super-sonic'){
       assert.match(await el('.hp-dial-hit').first().getAttribute('title'),/Шкала\u00a0[-\d,]+\u00a0· ToneCoil\u00a0[-\d,]+/);
     }
   }
   if(kind==='cabinet'||kind==='combo'){
     if(kind==='combo'){await el('[data-side-tab=mics]').click();await wait();}
     const panel=el('.hp-baffle');
     assert.equal(await panel.count(),1,id);
     // An SVG may already have a nonempty layout while the weave or a
     // rear driver is still missing. Decode the actual sources in place.
     await panel.locator('image').evaluateAll(nodes=>Promise.all(nodes.map(n=>n.decode())));
     const cones=panel.locator('.hp-speakers > [data-cone]');
     const dimensions=await cones.evaluateAll(list=>list.map(n=>{
       const {width,height}=n.getBoundingClientRect();return [width,height];
     }));
     if(['satch-60','satch-green','hiwatt-cab','mesa-cab'].includes(id)){
       const files=await cones.evaluateAll(list=>list.map(n=>n.getAttribute('href')));
       assert.equal(new Set(files).size,4,id+' individual speaker sources');
       assert(files.every(file=>file.includes('/hardware/display/parts/')),id+' desktop speaker resolution');
     }
     assert(dimensions.length>0&&dimensions.every(([w,h])=>Math.abs(w-h)<.08),id+' driver aspect');
     drivers[id]=dimensions.length;
     const base=await panel.evaluate(s=>parseFloat(s.style.getPropertyValue('--cone-opacity')));
     const exposures=()=>panel.locator('.hp-speakers').evaluateAll(nodes=>nodes.map(e=>+getComputedStyle(e).opacity));
     const current=await exposures();
     assert(current.length>0&&current.every(v=>Math.abs(base-v)<.001),id+' default speaker exposure');
     await button('Снять решётку').click();
     await wait(245);
     assert.deepEqual(await exposures(),current.map(()=>1),id+' exposed driver and fasteners');
     assert.equal(await panel.locator('.hp-cover').isVisible(),false,id+' cover stayed on');
     assert.equal(await panel.locator('.hp-aperture').evaluate(e=>getComputedStyle(e).clipPath),'none');
     if(id==='twin')await snap('twin-open');
     await button('Вернуть решётку').click();
     assert(await panel.locator('.hp-cover').isVisible());
   }
 }
 assert.deepEqual(Object.keys(seen).sort(),Object.keys(expected).sort());
 fs.writeFileSync(path.join(out,'controls.json'),JSON.stringify(seen,null,2)+'\n');
 console.log('Panels',Object.keys(seen).length,'controls',Object.values(seen).flat().length,
   'cabinets',Object.keys(drivers).length,'cones',Object.values(drivers).reduce((a,b)=>a+b,0));
 for(const id of ['nam','ir']){
   await open(id);
   const dial=el('.audio-panel [role=slider]');
   const start=await dial.getAttribute('aria-valuenow');
   await dial.press('ArrowDown');await wait();
   assert.notEqual(await dial.getAttribute('aria-valuenow'),start,id+' dial');
   const power=el('.audio-power');
   await power.click();await wait();assert.equal(await power.getAttribute('aria-pressed'),'true');
   await power.click();await wait();assert.equal(await power.getAttribute('aria-pressed'),'false');
   if(id==='nam'){
     await el('.nam-lever').click();await wait(168);
     assert.equal(await el('.nam-lever').getAttribute('aria-checked'),'true');
   }else{
     const wave=await el('.ir-panel .ir-preview svg').boundingBox();
     const text=await el('.ir-panel .ir-format').boundingBox();
     assert(wave.y+wave.height<text.y+2);
   }
   await snap(id);
 }
 // Authoring, no mutation of the baseline or of the executable.
 await open('v3m');
 const master=el('.hp-body .hp-dial-hit').first();
 await master.click({modifiers:['Alt']});
 assert.equal(await el('select[aria-label="Деталь"]').inputValue(),'1');
 const x=el('.details input[type=number]').first();
 const before=Number(await x.inputValue());
 const edited=String(before+3);
 await x.fill(edited);await x.press('Enter');
 assert(await el('.main-head .primary').isEnabled());
 const patch=await save('workshop.json',el('.main-head .primary'));
 const data=json(patch);
 assert.equal(data.format,'tonecoil-art/1');
 assert.equal(data.changes.length,1);
 assert.equal(data.changes[0].set.x,before+3);
 await el('.history button').first().click();assert.equal(await x.inputValue(),String(before));
 await el('.history button').last().click();assert.equal(await x.inputValue(),edited);
 await button('Вернуть деталь').click();assert.equal(await x.inputValue(),String(before));
 await el('input[type=file]').setInputFiles(patch);
 await wait();assert.equal(await x.inputValue(),edited);
 await x.fill('73');await x.press('Enter');assert(await el('.main-head .primary').isDisabled());
 await el('.history button').first().click();assert.equal(await x.inputValue(),edited);
 await el('input[type=file]').setInputFiles({name:'invalid.json',mimeType:'application/json',
    buffer:Buffer.from(JSON.stringify({...data,changes:[{...data.changes[0],set:{key:'Gain'}}]}))});
 await wait();assert.match(await el('.toast').innerText(),/оформлению/);
 assert.equal(await x.inputValue(),edited);
 await button('Свет и детали').click();
 const models=await page.evaluate(()=>Object.keys(ToneCoilArt.finishes));
 assert.equal(await el('button[data-entry]').count(),models.length);
 for(const id of models){
   await open(id);
   const canvas=el('.light-table canvas');
   await canvas.waitFor();
   const valid=await canvas.evaluate(c=>{
     const image=c.getContext('2d').getImageData(0,0,c.width,c.height);
     return image.data.some((v,i)=>i%4===3&&v>150);
   });
   assert.equal(valid,true,id+' bitmap');
 }
 console.log('Local models 2, all',models.length,'light plates decoded');
 await open('crown');
 const canvas=el('.light-table canvas');
 await canvas.waitFor();
 await snap('light');
 const images=[];
 for(const text of ['Сборка','Тень','Корпус','Метка','Блик']){
   await button(text).click();await wait();
   images.push(await canvas.evaluate(c=>c.toDataURL()));
 }
 assert.equal(new Set(images).size,5,'Missing light layer');
 await button('Сборка').click();
 await el('.scrubber input').press('ArrowRight');await wait();
 assert.notEqual(await canvas.evaluate(c=>c.toDataURL()),images[0]);
 const gain=el('.properties input[type=range]').first();
 const profile=require('./finishes.json').crown;
 const percent=Math.round(100*profile.shadow);
 assert.equal(await gain.inputValue(),String(percent));
 await gain.press('ArrowLeft');await wait();
 const material=await save('material.json',button('Сохранить материал'));
 assert.equal(validate(json(material),require('./finishes.json')).settings.shadow,(percent-1)/100);
 const png=await save('material.png',button('Кадр PNG'));
 assert.equal((await sharp(png).metadata()).width,profile.side);
 await button('Исходное').click();
 assert.equal(await gain.inputValue(),String(percent));
 await el('input[type=file]').setInputFiles(material);await wait();
 assert.equal(await gain.inputValue(),String(percent-1));
 await page.setViewportSize({width:860,height:620});await launch();
 assert.equal(await el('.shelf').isVisible(),false);
 await button('Библиотека').click();await open('metal-zone');
 assert.equal(await el('.shelf').isVisible(),false);
 assert(await el('.hp-rim').first().isVisible());
 await snap('compact');
 assert.deepEqual(errors,[]);
 console.log('Verified masks, views, light passes, controls, undo, redo, material, PNG and JSON round trip');
 }catch(e){if(errors.length)console.error(errors.slice(0,8));throw e;}
 finally{await browser.close();}
}
run().catch(e=>{console.error(e);process.exitCode=1;});
