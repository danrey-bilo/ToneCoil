// Offline Rectifier Standard Slant audit. The package has 47 profile pairs
// on two diagonal recording zones. Only the upper pair of cones is tilted.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const {createHash}=require('node:crypto');
const {pathToFileURL}=require('node:url');
const {chromium}=require('playwright-core');
const file=path.resolve(process.argv[2]||path.join(__dirname,'../../out/Mesa-Rectifier-Standard-Slant/Mesa-Rectifier-Standard-Slant.html'));
const dir=path.resolve(process.argv[3]||path.join(__dirname,'../../out/atelier-checks/Rectifier'));
fs.mkdirSync(dir,{recursive:true});
const hash=()=>createHash('sha256').update(fs.readFileSync(file)).digest('hex');
const report={sha256:hash(),drivers:[],rigs:[],gestures:[],windows:[],errors:[]};
const fixture=require('../fixtures/mesa-cab.json');
const pairs=['A','B'];
const profile=fixture.fields.find(f=>f.key==='cab.profile');
const captures=fixture.panel.equipment.profileMics;
const field=letter=>'mic.'+letter.toLowerCase();
const kinds=['Dynamic 57','Condenser 414','Condenser 87','Ribbon 121','Dynamic 421','Studio Mic 2'];
const centers=[[290,275],[710,720],[710,275],[290,720]];
const ratio=1202/1308,radius=154.5*942/765.175,throwRadius=.87*radius;
const slope=Math.cos(12*Math.PI/180);
function close(a,b,t=.25){assert(Math.abs(a-b)<t,a+' should be within '+t+' of '+b)}
async function main(){
 const browser=await chromium.launch({channel:process.env.TC_BROWSER??'chrome',headless:true,
   args:['--disable-background-networking']});
 const p=await browser.newPage({viewport:{width:1512,height:1040},locale:'ru-RU'});
 p.setDefaultTimeout(5000);
 const el=s=>p.locator(s),wait=ms=>p.waitForTimeout(ms);
 const face=el('.proof[data-id=mesa-cab] [data-baffle=mesa-cab] .hp-baffle.hp-recto');
 const mic=l=>el('.hp-rig[data-mic='+l+']');
 const menu=el('.equipment-mic-menu'),choices=menu.locator('button');
 const pressed=async key=>{await p.keyboard.press(key);await wait(250)};
 const reset=async()=>{await p.mouse.move(9,9);await p.evaluate(()=>document.activeElement?.blur());await wait(240)};
 const picture=async(name,item=face,pad=10)=>{
   const {x,y,width,height}=await item.boundingBox();
   const left=Math.max(0,Math.floor(x-pad)),top=Math.max(0,Math.floor(y-pad));
   const w=Math.min(p.viewportSize().width-left,Math.ceil(width+2*pad));
   const h=Math.min(p.viewportSize().height-top,Math.ceil(height+2*pad));
   await p.screenshot({path:path.join(dir,name+'.png'),clip:{x:left,y:top,width:w,height:h}});
 };
 const shot=name=>p.screenshot({path:path.join(dir,name+'.png')});
 const moveTo=async item=>{
   const b=await item.boundingBox();
   const point={x:b.x+b.width/2,y:b.y+b.height/2};
   assert(await item.evaluate((n,{x,y})=>document.elementFromPoint(x,y)?.closest('.hp-rig')===n,point),'grip missing');
   await p.mouse.move(point.x,point.y);
   return point;
 };
 const position=button=>button.evaluate(n=>[+n.dataset.x,+n.dataset.y]);
 const commands=()=>p.evaluate(()=>window.rectifierAudit.edits.splice(0));
 const settle=async()=>{
   await face.waitFor();
   await p.evaluate(()=>document.fonts.ready);
   await wait(380);
   assert.deepEqual(report.errors,[]);
   assert.equal(await el('[data-failed=true],.equipment-retry').count(),0);
   assert.equal(await el('.hp-lead canvas').count(),4);
   assert.equal(await el('.hp-rig').count(),2);
   assert.equal(await el('.hp-control,.equipment-mic-fallback,.hp-add,svg.hp-cable,.hp-clamp,.hp-xl').count(),0);
   assert.equal(await el('.hp-rig[data-axial=true]').count(),2);
 };
 async function pick(letter,name){
   if(!await menu.count())await mic(letter).press('Enter');
   await menu.waitFor();
   assert.equal(await menu.count(),1);
   const labels=(await choices.allTextContents()).map(s=>s.replace('✓','').trim());
   assert.deepEqual(labels,[...kinds,'Выключить']);
   assert.equal(await menu.locator('button[aria-checked=true]').count(),1);
   assert.equal(await menu.locator('img,.equipment-sprite').count(),kinds.length);
   await choices.filter({hasText:name}).click();
   await menu.waitFor({state:'detached'});
   await wait(110);
 }
 async function tails(){
   const out=await el('.hp-lead [data-layer=sheath]').evaluateAll(list=>list.map(canvas=>{
     const b=canvas.getBoundingClientRect();
     const row=Math.min(canvas.height-1,Math.floor((window.innerHeight-1-b.y)*canvas.height/b.height));
     if(b.bottom<window.innerHeight-1||row<0)return null;
     const a=canvas.getContext('2d').getImageData(0,row,canvas.width,1).data;
     const pixels=[];
     for(let i=3;i<a.length;i+=4)if(a[i]>165)pixels.push(b.x+(i-3)*b.width/(4*canvas.width));
     return [pixels[0],pixels.at(-1),b.bottom];
   }));
   assert(out.length===2&&out.every(t=>t&&t[0]>1&&t[1]<p.viewportSize().width-1),'clipped cable '+JSON.stringify(out));
   return out;
 }
 async function profiles(){
   assert.equal(fixture.id,'b679a441-726c-5dcb-b839-a02b2ccf9b21');
   assert.equal(profile.value,24);
   assert.equal(profile.items.length,47);
   assert.deepEqual(captures[profile.value],[50,51]);
   const packaged=await p.evaluate(()=>{
     const {id,fields,panel,version}=window.ToneCoilArt.slots['mesa-cab'];
     return {id,fields,panel,version};
   });
   // Rust Belt Crunch selects 10605 A instead of the default 10572 A.
   // Their coordinates coincide, but their recording IDs must stay distinct.
   report.startProfile=packaged.fields.find(f=>f.key==='cab.profile').value;
   assert([24,27].includes(report.startProfile),'Unexpected initial profile');
   assert.deepEqual(captures[27],[56,57]);
   const expected=structuredClone(fixture);
   expected.fields.find(f=>f.key==='cab.profile').value=report.startProfile;
   for(const [key,value] of Object.entries(packaged))assert.deepEqual(value,expected[key],key+' changed in preview');
   // Exercise the standalone fixture echo only. There is no profile picker on the baffle.
   report.profiles=await p.evaluate(async initial=>{
     const {instance,fields}=window.ToneCoilArt.slots['mesa-cab'];
     const items=['mic.a','mic.b'].map(key=>fields.find(f=>f.key===key).items);
     const observed=[];
     for(let i=0;i<47;i++){
       const value=(i+initial+1)%47;
       window.dispatchEvent(new CustomEvent('studio-edit',{detail:{instance,action:'choice',key:'cab.profile',value}}));
       await new Promise(resolve=>requestAnimationFrame(()=>requestAnimationFrame(resolve)));
       observed[value]=['A','B'].map((letter,i)=>{
         const button=document.querySelector('[data-mic='+letter+']');
         const lead=document.querySelector('.hp-lead[data-lead='+letter+']');
         if(button.classList.contains('hp-add')&&!lead)return 1;
         if(!lead||!button.querySelector('.hp-connector'))throw Error('Missing plug on profile '+value+' '+letter);
         const index=Number(button.dataset.position);
         const [,name,x,y]=items[i][index].match(/^(.+?) · X (\S+) Y (\S+) D /);
         const slug=name.toLowerCase().replaceAll(' ','-');
         const center=i===0 ? .25 : .75;
         const dx=(1+Number(x))/2-center,dy=(1-Number(y))/2-center;
         const limit=Math.max(1,Math.hypot(dx,dy)/.2);
         const error=Math.hypot(+button.dataset.x-center-dx/limit,+button.dataset.y-center-dy/limit);
         if(button.dataset.capsule!==slug||!(error<1e-6))throw Error('Wrong capture on profile '+value+' '+letter);
         return index;
       });
     }
     return observed;
   },report.startProfile);
   assert.deepEqual(report.profiles,captures);
   await settle();
 }
 async function geometry(){
   const panel=await face.boundingBox();
   close(panel.width,panel.height*ratio,.4);
   assert.equal(await face.getAttribute('data-inches'),'12');
   const required=['baffle-grain','cones','aperture','weave','cloth-shadow','enclosure'];
   report.layers=await face.locator('[data-layer]').evaluateAll(nodes=>[...new Set(nodes.map(n=>n.dataset.layer))]);
   for(const name of required)assert(report.layers.includes(name),'Missing '+name+' layer');
   const cover=await face.locator('.hp-cover[data-layer=weave]').boundingBox();
   close(cover.width/panel.width,.872,.001);
   await face.locator('image').evaluateAll(async nodes=>{
     const images=new Set(nodes.map(n=>n.getAttribute('href')));
     for(const href of images){
       if(!href?.startsWith('data:image/'))throw Error('Missing inline artwork');
       const image=new Image();
       image.src=href;
       await image.decode();
     }
   });
   const stock=face.locator('.hp-speakers [data-cone]');
   assert.equal(await stock.count(),4);
   const unique=await stock.evaluateAll(nodes=>new Set(nodes.map(n=>n.getAttribute('href'))).size);
   assert.equal(unique,4,'each driver has its own texture');
   const holes=face.locator('[data-layer=aperture]>g>ellipse:first-child');
   assert.equal(await holes.count(),4);
   for(const [i,[cx,cy]] of centers.entries()){
     const b=await stock.nth(i).boundingBox();
     const x=1000*(b.x+b.width/2-panel.x)/panel.width,y=1000*(b.y+b.height/2-panel.y)/panel.height;
     const r=b.width*500/ panel.width*320/384;
     close(x,cx);close(y,cy);close(r,radius);close(b.width,b.height);
     const mask=await holes.nth(i).boundingBox();
     const aperture=mask.width/b.width*384/320*309;
     const tilt=mask.height/mask.width;
     close(mask.x+mask.width/2,b.x+b.width/2);close(mask.y+mask.height/2,b.y+b.height/2);
     close(tilt,i===0||i===2?slope:1,.001);
     close(aperture,283);
     report.drivers.push({i,x,y,r,aperture,tilt});
   }
   for(const letter of pairs){
     const n=mic(letter),before=await position(n),index=await n.getAttribute('data-position');
     const model=await n.getAttribute('data-capsule');
     assert.equal(+index,captures[report.startProfile][pairs.indexOf(letter)]);
     assert.equal(model,letter==='A'?'dynamic-57':'condenser-87');
     await n.press('Home');await wait(130);
     const [x,y]=centers[letter==='A'?0:1];
     const c=await n.locator('.hp-contact').boundingBox();
     close((c.x+c.width/2-panel.x)*1000/panel.width,x,1.2);
     close((c.y+c.height/2-panel.y)*1000/panel.height,y,1.2);
     // The picker chooses the closest capture to the manual offset. Move
     // back to the original x/y before checking the tie-breaking rule.
     await n.press('End');await wait(120);
     await n.press('Shift+ArrowUp');await wait(110);
     await pick(letter,'Ribbon 121');
     await pick(letter,kinds.find(s=>s.toLowerCase().replaceAll(' ','-')===model));
     await n.press('End');await wait(120);
     assert.deepEqual(await position(n),before);
     assert.equal(await n.getAttribute('data-position'),index,letter+' lost factory position');
   }
 }
 async function switchQuickly(first,last){
   for(const letter of [first,last]){
     const grip=await moveTo(mic(letter));
     await p.mouse.click(grip.x,grip.y);
   }
   await wait(320);
   assert.equal(await menu.count(),1);
   assert.equal(await mic(first).getAttribute('aria-expanded'),'false');
   assert.equal(await mic(last).getAttribute('aria-expanded'),'true');
   await pressed('Escape');
   assert.equal(await menu.count(),0);
 }
 async function gestures(letter){
   const b=mic(letter);
   const other=mic(letter==='A'?'B':'A');
   const initial=await position(b),neighbour=await position(other);
   await commands();
   await switchQuickly(letter,letter==='A'?'B':'A');
   await moveTo(b);await p.mouse.down();await wait(540);
   try{
     assert.equal(await menu.count(),1,'long press did not open chooser');
     assert.equal(await b.getAttribute('aria-expanded'),'true');
     await shot('hold-'+letter);
   }finally{await p.mouse.up()}
   await pressed('Escape');
   assert.equal(await menu.count(),0);
   assert.deepEqual(await position(b),initial);
   assert.deepEqual(await commands(),[],'chooser changed a capture');
   const target=await moveTo(b);await p.mouse.down();
   await p.mouse.move(target.x-55,target.y+33,{steps:6});await wait(76);
   assert.equal(await b.getAttribute('data-dragging'),'true');
   await p.keyboard.press('Escape');await p.mouse.up();await wait(245);
   const cancel=await commands();
   assert(cancel.some(e=>e.action==='previewControlPair'));
   assert(cancel.some(e=>e.action==='endControlPreview'));
   assert(!cancel.some(e=>e.action==='controlPair'));
   assert.deepEqual(await position(b),initial);
   await moveTo(b);await p.mouse.down();
   await p.mouse.move(target.x+52,target.y-21,{steps:9});await p.mouse.up();await wait(215);
   const commit=await commands();
   const writes=commit.filter(e=>e.action==='controlPair');
   assert.equal(writes.length,1);
   assert.deepEqual(writes[0].value,await position(b));
   for(const edit of [...cancel,...commit]){
     assert.equal(edit.key,field(letter)+'.x');
     assert.equal(edit.secondKey,field(letter)+'.y');
     assert.equal(edit.instance,fixture.instance);
   }
   assert.notDeepEqual(await position(b),initial);
   const saved=await position(b);
   await pressed('1');await pressed('2');await settle();
   assert.deepEqual(await position(b),saved,'A/B comparison changed a manual edit');
   const back=await moveTo(b);await p.mouse.dblclick(back.x,back.y);
   await wait(350);
   assert.equal(await menu.count(),0);
   assert.deepEqual(await position(b),initial);
   assert.deepEqual(await position(other),neighbour);
   const restored=(await commands()).filter(e=>e.action==='controlPair');
   assert.equal(restored.length,1);
   assert.deepEqual(restored[0].value,[-1,-1]);
   report.gestures.push({letter,cancel,commit});
 }
 async function rig(letter,kind){
   const b=mic(letter),before=await position(b);
   await pick(letter,kind);
   const id=kind.toLowerCase().replaceAll(' ','-');
   assert.equal(await b.getAttribute('data-capsule'),id);
   assert.deepEqual(await position(b),before);
   assert.equal(await b.locator('.hp-connector,.hp-id-tape,.hp-capsule[data-layer=microphone]').count(),3);
   assert.equal(await el('.hp-lead[data-lead='+letter+'] [data-layer=sheath]').count(),1);
   assert.equal(await el('svg.hp-cable,.hp-clamp,.hp-xl,.equipment-mic-fallback').count(),0);
   await b.evaluate(async n=>{
     let photo=n.querySelector('img.hp-capsule');
     if(!photo){
       const url=getComputedStyle(n.querySelector('.hp-sheet-body')).backgroundImage;
       if(!url.startsWith('url("data:image/'))throw Error('Missing Studio Mic 2 sprite sheet');
       photo=new Image();photo.src=url.slice(5,-2);
     }
     await photo.decode();
     if(!photo.naturalWidth)throw Error('Missing microphone image');
     for(const canvas of n.querySelectorAll('canvas')){
       const rgba=canvas.getContext('2d').getImageData(0,0,canvas.width,canvas.height).data;
       if(!rgba.some((v,i)=>i%4===3&&v>127))throw Error('Blank '+canvas.dataset.layer);
     }
     if(['dynamic-57','dynamic-421','studio-mic-2'].includes(n.dataset.capsule)){
       const key='/factory/hardware/stock/axial-'+(n.dataset.capsule==='studio-mic-2'?'condenser-84':n.dataset.capsule)+'.webp';
       if(photo.src!==window.proofAssets[key])throw Error('Expected axial view of '+n.dataset.capsule);
     }
   });
   await reset();
   await picture('rig-'+letter+'-'+id,b,58);
   const panel=await face.boundingBox();
   await pressed('z');
   const pane=await el('.equipment-viewport').boundingBox(),zoom=await face.boundingBox();
   assert(zoom.width>1.5*panel.width);
   const dot=await b.locator('.hp-contact').boundingBox();
   const mx=dot.x+dot.width/2,my=dot.y+dot.height/2;
   assert(mx>pane.x&&mx<pane.x+pane.width&&my>pane.y&&my<pane.y+pane.height,'zoom lost '+letter);
   await picture('zoom-'+letter+'-'+id,b,48);
   const grip=await moveTo(b);
   await p.mouse.down();await p.mouse.move(grip.x+12,grip.y-9,{steps:5});await p.mouse.up();
   await wait(160);assert.notDeepEqual(await position(b),before);
   await b.press('Home');await wait(190);
   await pressed('z');
   const [cx,cy]=centers[letter==='A'?0:1];
   const edge=[],scaleY=letter==='A'?slope:1;
   for(const [x,y] of [[-1,0],[0,-1],[1,0],[0,1],[.6,.8]]){
     await b.press('Home');await wait(49);
     const anchor=await moveTo(b);
     const d=panel.width*.201;
     await p.mouse.down();
     try{
       await p.mouse.move(anchor.x+x*d,anchor.y+y*d*scaleY,{steps:5});await wait(90);
       const m=await b.locator('.hp-contact').boundingBox();
       const u=(m.x+m.width/2-panel.x)*1000/panel.width-cx;
       // Both displacements use cabinet width as the unit. Remove only
       // the upper baffle's foreshortening before checking the circular stop.
       const v=(m.y+m.height/2-panel.y-panel.height*cy/1000)*1000/panel.width;
       close(Math.hypot(u,v/scaleY),throwRadius,1.3);
       close(u,throwRadius*x,1.5);close(v,throwRadius*y*scaleY,1.5);
       const center=letter==='A' ? .25 : .75;
       const [px,py]=await position(b);
       close(px,center+x*.2,.002);close(py,center+y*.2,.002);
       assert.equal(await b.getAttribute('data-dragging'),'true');
       const cord=await tails();
       edge.push({u,v,cord});
       if(x>0&&y>0&&letter==='B')await picture('edge-'+id,b,48);
     }finally{await p.mouse.up();}
   }
   await b.press('Home');await wait(108);
   report.rigs.push({letter,kind,before,edge});
 }
 async function size(w,h){
   await p.setViewportSize({width:w,height:h});await settle();
   const r=await face.boundingBox(),bar=await el('.proofbar').evaluate(el=>({width:el.scrollWidth,top:el.getBoundingClientRect().bottom}));
   assert(r.x>-.2&&r.x+r.width<w+.2&&r.y>=bar.top-.2&&r.y+r.height<h+.2&&bar.width<=w,'overflow '+w+' x '+h);
   const buttonEdge=await el('.proofbar button').evaluateAll(bs=>Math.max(...bs.map(b=>b.getBoundingClientRect().bottom)));
   assert(buttonEdge<=bar.top+.5,'header controls extend below rail '+w);
   const exits=await tails();
   const folded=Math.round(r.width)<540;
   for(const letter of pairs){
     const n=mic(letter),tag=n.locator('.hp-id-tape');
     assert.equal(await tag.getAttribute('data-folded'),folded?'true':null);
     if(!folded)continue;
     const pt=await tag.evaluate(t=>{
       const style=t.closest('.hp-rig').style;
       const a=-parseFloat(style.getPropertyValue('--hp-tilt'))*Math.PI/180;
       const y=8.35*Number(style.getPropertyValue('--hp-up'));
       const b=t.getBoundingClientRect();
       const x=b.x+b.width/2-y*Math.sin(a),z=b.y+b.height/2+y*Math.cos(a);
       if(document.elementFromPoint(x,z)!==t)throw Error('Folded tape is not interactive');
       return [x,z];
     });
     const last=await position(n);
     await p.mouse.click(...pt);await wait(305);
     assert.equal(await n.getAttribute('aria-expanded'),'true');
     await pressed('Escape');
     assert.deepEqual(await position(n),last);
     await p.mouse.move(...pt);await p.mouse.down();
     await p.mouse.move(pt[0]+(letter==='A'?18:-18),pt[1]-11,{steps:5});
     await p.mouse.up();await wait(164);
     assert.notDeepEqual(await position(n),last);
     await n.press('End');await wait(87);
     assert.deepEqual(await position(n),last);
   }
   await reset();
   if(w<800)await shot('fit-'+w+'x'+h);
   await pressed('z');
   const pane=await el('.equipment-viewport').boundingBox(),zoom=await face.boundingBox();
   assert(zoom.width>r.width*1.5,'no magnification');
   assert(pane.y+pane.height>h-2,'lead clipped at zoom');
   report.windows.push({w,h,r,folded,exits,pane,zoom});
   await pressed('z');
 }
 try{
   p.on('pageerror',e=>report.errors.push(e.message));
   p.on('requestfailed',q=>report.errors.push(q.url().slice(0,102)));
   await p.route(/^https?:/,r=>r.abort());
   await p.addInitScript(()=>{
     const q=window.rectifierAudit={edits:[],paint:0};
     document.defaultView.addEventListener('studio-edit',e=>q.edits.push(e.detail));
     const draw=CanvasRenderingContext2D.prototype.putImageData;
     CanvasRenderingContext2D.prototype.putImageData=function(...args){
       if(this.canvas.closest('.hp-lead,.hp-rig'))q.paint++;
       return draw.apply(this,args);
     };
   });
   await p.goto(pathToFileURL(file).href);
   await settle();await shot('01-Front');await profiles();await geometry();
   await reset();await pressed('m');await shot('02-Case');
   assert.equal(await el('.hp-lead:visible,.hp-rig:visible').count(),0);
   assert(await face.locator('.hp-recto-signs').isVisible());
   await pressed('g');await shot('03-Baffle');
   assert.equal(await face.locator('[data-layer=cloth-shadow]:visible').count(),0);
   assert.equal(await face.locator('[data-cone]:visible').count(),4);
   assert(!await el('.hp-cover').isVisible());
   assert(!await el('.hp-recto-signs').isVisible());
   await pressed('m');await shot('04-OnAxis');
   await pressed('g');assert(await el('.hp-recto-signs').isVisible());
   await pressed('1');await shot('05-Stock');
   assert(await el('.equipment-frame > img').evaluate(image=>image.complete&&image.naturalWidth>0));
   assert.equal(await el('.equipment-mic').count(),2);
   assert.equal(await face.count(),0);
   await pressed('2');await settle();
   for(const letter of pairs)await gestures(letter);
   await p.setViewportSize({width:2384,height:1640});await settle();
   for(const letter of pairs){
     const n=mic(letter);
     await n.press('Home');await wait(86);
     for(const kind of kinds)await rig(letter,kind);
     await pick(letter,'Выключить');
     assert.equal(await el('.hp-lead[data-lead='+letter+']').count(),0);
     assert.equal(await el('.hp-rig').count(),1);
     const add=el('.hp-add[data-mic='+letter+']');
     await add.press('Enter');await pick(letter,'Dynamic 57');
     await settle();
   }
   await p.reload();await settle();
   await p.emulateMedia({reducedMotion:'reduce'});
   for(const [w,h] of [[1903,820],[913,601],[750,405],[615,500],[390,840],[320,550],[1360,824],[320,960],[420,690],[1025,618]])await size(w,h);
   await wait(400);
   const count=()=>p.evaluate(()=>window.rectifierAudit.paint);
   const idle=await count();await wait(610);
   report.idle=await count()-idle;
   assert.equal(report.idle,0,'unexpected redraw at rest');
   assert.equal(report.rigs.length,kinds.length*pairs.length);
   assert.equal(hash(),report.sha256);
   assert.deepEqual(report.errors,[]);
   console.log('Rectifier',report.profiles.length,'profiles',report.drivers.length,'drivers',report.rigs.length,'assemblies',report.rigs.flatMap(a=>a.edge).length,'edge poses',report.windows.length,'sizes, zero idle paints');
 }catch(e){await shot('failure');throw e}
 finally{await browser.close()}
}
main().catch(e=>{report.failure=e.stack;console.error(e.stack?.slice(0,850));process.exitCode=1;}).finally(()=>{
 fs.writeFileSync(path.join(dir,'rectifier.json'),JSON.stringify(report,null,2));
});
