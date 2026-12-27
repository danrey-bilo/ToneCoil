// Play the actual manual functions in a self-contained amplifier preview.
// node hardware/renderer/check-jvm.cjs out/JVM410HJS/JVM410HJS.html ../QA/JvAudit
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const {pathToFileURL}=require('node:url');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const [, ,source,directory]=process.argv;
const out=path.resolve(directory);
const url=pathToFileURL(path.resolve(source)).href;
fs.mkdirSync(out,{recursive:true});
const suffix='_MarshallJVMSatriani';
const channels=['Clean','Crunch','OD1','OD2'];
const colours=['Green','Orange','Red'];
const tones=['green','amber','red'];
async function inspect(p) {
 const errors=[];
 p.setDefaultTimeout(5800);
 p.on('pageerror',err=>errors.push(err.message));
 p.on('requestfailed',q=>errors.push(q.url().slice(0,84)));
 await p.route(/^https?:/,r=>r.abort());
 const el=s=>p.locator(s), hold=ms=>p.waitForTimeout(ms);
 const face=el('.proof-stage .equipment-body[data-hardware-id=jvm410hjs]');
 const sw=key=>el('.hp-control[data-parameter="'+key+suffix+'"]');
 const power=el('.hp-control[data-power]');
 const mode=id=>el('.hp-channel[data-option="'+id+'"]');
 const state=async loc=>Number(await loc.getAttribute('data-position'));
 const active=async loc=>(await loc.locator('.hp-lens').getAttribute('data-on'))==='true';
 const snapshot=async(label,region,hover=false)=>{
   if(!hover){await p.mouse.move(8,8);await hold(175);}
   const {x,y,width,height}=await face.boundingBox();
   const r=width/1600;
   const box=region||[0,0,1600,662];
   const clip={x:x+box[0]*r,y:y+box[1]*r,width:box[2]*r,height:box[3]*r};
   const data=await p.screenshot({clip,path:path.join(out,label+'.png')});
   return data;
 };
 await p.goto(url);
 await p.waitForFunction(()=>document.querySelectorAll('.hp-body canvas[data-painted=true]').length===36);
 await p.evaluate(()=>document.fonts.ready);
 await hold(463);
 assert.equal(await face.count(),1);
 assert.equal(await el('.hp-control').count(),36);
 assert.equal(await el('.hp-channel').count(),4);
 assert.equal(await el('.hp-push').count(),3);
 assert.equal(await el('.hp-control[role=slider]').count(),28);
 const graphic=await face.locator('[data-scale=fixed]').evaluateAll(scales=>scales.map(g=>{
   const lines=[...g.querySelectorAll('line')];
   return lines.map(line=>+(Math.atan2(line.x1.baseVal.value,-line.y1.baseVal.value)*180/Math.PI).toFixed(3));
 }));
 assert.equal(graphic.length,28);
 for(const g of graphic)assert.deepEqual(g,Array.from({length:11},(_,i)=>-150+i*30));
 const origin=await snapshot('01-Amplifier');
 const blank=await p.addStyleTag({content:'.hp-control{visibility:hidden!important}'});
 await snapshot('02-Face');
 const removeInk=await p.addStyleTag({content:'.hp-face [data-layer=print],.hp-face [data-layer=rules],.hp-face [data-layer=marks],.hp-face [data-layer=scales],.hp-face [data-layer=fasteners]{visibility:hidden!important}'});
 await snapshot('03-Bare');
 await removeInk.evaluate(t=>t.remove());await blank.evaluate(t=>t.remove());
 const geometry=await face.evaluate(node=>{
   const B=node.getBoundingClientRect();
   const area=e=>{
     const {x,y,width,height}=e.getBoundingClientRect();
     return [x-B.x,y-B.y,x-B.x+width,y-B.y+height].map(t=>t*1600/B.width);
   };
   const text=[...node.querySelectorAll('.hp-face text')].map(e=>[e.textContent,area(e)]);
   const buttons=[...node.querySelectorAll('.hp-push-shell,.hp-toggle')].map(e=>{
     const box=area(e);
     const gaps=text.map(([name,t])=>({name,gap:Math.max(box[0]-t[2],t[0]-box[2],box[1]-t[3],t[1]-box[3])}));
     return {label:e.closest('button').title,box,nearest:gaps.sort((a,b)=>a.gap-b.gap).slice(0,3)};
   });
   return {buttons,textCount:text.length};
 });
 fs.writeFileSync(path.join(out,'details.json'),JSON.stringify(geometry,null,2));
 // Glyph bounds include ascent and descent. Keep the ink clear even at
 // the maximum projection, when buttons are one millimetre above the face.
 const dialChecks=[];
 const strip=[426,390,977,191];
 const exercise=async(index)=>{
   const keys=await el('.hp-control[role=slider]').evaluateAll(knobs=>knobs.map(e=>e.dataset.parameter));
   const snapshotScale=()=>face.locator('[data-scale=fixed]').evaluateAll(g=>g.map(e=>[e.getAttribute('transform'),e.innerHTML]));
   const before=await snapshotScale();
   for(const action of ['Home','End']){
     const goal=action==='Home'?0:10;
     for(const key of keys){
       const knob=sw(key.slice(0,-suffix.length));
       await knob.press(action);
       await p.waitForFunction(([param,v])=>Number(document.querySelector('[data-parameter="'+param+'"]').getAttribute('aria-valuenow'))===v,[key,goal]);
     }
     await p.evaluate(()=>document.activeElement?.blur());await hold(265);
     await snapshot('Dials-'+index+'-'+action,strip);
     const poses=await el('.hp-control[role=slider]').evaluateAll(a=>a.map(e=>[e.dataset.parameter,+e.getAttribute('aria-valuenow'),Number(e.querySelector('.hp-dial').dataset.angle)]));
     for(const [key,value,angle] of poses){
       assert.equal(goal,value,key);assert.equal(angle,goal?150:-150,key);
       dialChecks.push({key,value,angle});
     }
     assert.deepEqual(await snapshotScale(),before,'scale turned with cap');
   }
 };

 const settings=[];
 // Four selectors retain separate colour, gate and master memories.
 for(const [i,name] of channels.entries()){
   const key=mode(i);
   if(!await state(key))await key.click();
   for(let j=0;j<3;j++){
     await hold(177);
     assert.equal(await state(key),1);assert(await active(key));
     assert.equal(await el('.hp-channel [data-on=true]').count(),1);
     const tone=await key.locator('.hp-lens').getAttribute('data-color');
     const colour=colours[tones.indexOf(tone)];
     assert(colour);
     const gate=sw(name+'_'+colour+'_GateOn');
     const toggle=async loc=>{
       const before=await state(loc);assert.equal(Number(await active(loc)),before);
       await loc.click(); await hold(116);
       assert.equal(await state(loc),1-before);assert.equal(Number(await active(loc)),1-before);
       return 1-before;
     };
     const val=await toggle(gate);
     const master=sw(name+'_MasterType');
     const hasShift=i>1;
     const shift=el('[data-parameter*="_MidShift_"]');assert.equal(await shift.count(),1);
     assert.equal(await shift.isEnabled(),hasShift);
     if(j===0){
       if(hasShift){
         assert.equal(await shift.getAttribute('data-parameter'),name+'_MidShift'+suffix);
         await toggle(shift);await toggle(shift);
       }
       for(let k=0;k<2;k++){
         const id=1+await toggle(master);
         for(const label of ['Reso','Presence'])assert.equal(await sw('Master'+id+'_'+label).count(),1);
       }
     }
     await snapshot('Mode-'+name+'-'+colour,strip);
     settings.push({name,colour,gate:val,midShiftEnabled:hasShift,midShiftOn:await active(shift)});
     await toggle(gate);
     if(j===0){
       await key.focus();await p.keyboard.down('Enter');await p.keyboard.down('Enter');await p.keyboard.up('Enter');
     }else if(j===1)await key.press('Space');else await key.click();
     await hold(175);
     assert.equal(await key.locator('.hp-lens').getAttribute('data-color'),tones[(tones.indexOf(tone)+1)%3]);
   }
 }
 assert.equal(new Set(settings.map(s=>s.name+s.colour)).size,12);
 const frame=el('[data-part=jvm-power]');
 const lamp=frame.locator('.hp-lightpipe');
 for(const stage of [0,1]){
    await power.click();await hold(339);
    assert.equal(await state(power),stage);
    assert.equal(await frame.getAttribute('data-contact'),String(!stage));
    assert.equal(await el('.hp-channel [data-on=true]').count(),stage);
    const alpha=await lamp.evaluate(n=>Number(getComputedStyle(n).opacity));
    assert.equal(alpha>.4,!!stage);
    await snapshot('Power-'+(stage?'on':'off'),[93,394,344,185]);
 }
 await exercise(1);
 const master=el('[data-parameter*="_MasterType_"]');
 await master.click();await hold(173);
 await exercise(2);
 assert.equal(new Set(dialChecks.map(s=>s.key)).size,30);
 assert.deepEqual(errors,[]);
 const {width,height}=await sharp(origin).metadata();
 fs.writeFileSync(path.join(out,'result.json'),JSON.stringify({width,height,graphic,dialChecks,settings,errors},null,2));
 console.log('Clear',width,height,settings.length,'modes',dialChecks.length,'angles',graphic.flat().length,'ticks');
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
  try {await inspect(await browser.newPage({viewport:{width:2130,height:1080},deviceScaleFactor:2,locale:'ru-RU'}));}
  finally{await browser.close();}
})().catch(err=>{console.error(err);process.exitCode=1;});
