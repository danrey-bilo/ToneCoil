// Offline SE4123 check. The package uses two diagonal recording zones even
// though there are four cones. Both rigs must keep a 3D plug and lead through
// all microphone changes, including Studio Mic 1 on the factory sprite sheet.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const {createHash}=require('node:crypto');
const {pathToFileURL}=require('node:url');
const {chromium}=require('playwright-core');
const file=path.resolve(process.argv[2]||path.join(__dirname,'../../out/Hiwatt-SE4123/Hiwatt-SE4123.html'));
const dir=path.resolve(process.argv[3]||path.join(__dirname,'../../out/atelier-checks/SE4123'));
fs.mkdirSync(dir,{recursive:true});
const hash=()=>createHash('sha256').update(fs.readFileSync(file)).digest('hex');
const report={sha256:hash(),drivers:[],rigs:[],gestures:[],windows:[],errors:[]};
const pairs=['A','B'];
const kinds=['Dynamic 57','Vintage Dynamic 20','Condenser 87','Studio Mic 1'];
const centers=[[288,302],[712,726],[712,302],[288,726]];
const radius=154.5*960/762,throwRadius=.87*radius;
function close(a,b,t=.25){assert(Math.abs(a-b)<t,a+' should be within '+t+' of '+b)}
async function main(){
 const browser=await chromium.launch({channel:process.env.TC_BROWSER??'chrome',headless:true,
   args:['--disable-background-networking']});
 const p=await browser.newPage({viewport:{width:1512,height:1040},locale:'ru-RU'});
 p.setDefaultTimeout(5000);
 const el=s=>p.locator(s),wait=ms=>p.waitForTimeout(ms);
 const face=el('.hp-baffle.hp-se4123');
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
 const commands=()=>p.evaluate(()=>window.seAudit.edits.splice(0));
 const settle=async()=>{
   await face.waitFor();
   await p.evaluate(()=>document.fonts.ready);
   await wait(380);
   assert.deepEqual(report.errors,[]);
   assert.equal(await el('[data-failed=true],.equipment-retry').count(),0);
   assert.equal(await el('.hp-lead canvas').count(),4);
   assert.equal(await el('.hp-rig').count(),2);
   assert.equal(await el('.hp-control').count(),0);
 };
 async function pick(letter,name){
   if(!await menu.count())await mic(letter).press('Enter');
   await menu.waitFor();
   assert.equal(await menu.count(),1);
   const labels=(await choices.allTextContents()).map(s=>s.replace('✓','').trim());
   assert.deepEqual(labels,[...kinds,'Выключить']);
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
 async function geometry(){
   const panel=await face.boundingBox();
   close(panel.width,panel.height,.4);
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
     const aperture=mask.width*762/(panel.width*.96);
     close(mask.x+mask.width/2,b.x+b.width/2);close(mask.y+mask.height/2,b.y+b.height/2);
     close(mask.width,mask.height);close(aperture,283);
     report.drivers.push({i,x,y,r,aperture});
   }
   for(const letter of pairs){
     const n=mic(letter),before=await position(n),index=await n.getAttribute('data-position');
     const model=await n.getAttribute('data-capsule');
     await n.press('Home');await wait(130);
     const [x,y]=centers[letter==='A'?0:1];
     const c=await n.locator('.hp-contact').boundingBox();
     close((c.x+c.width/2-panel.x)*1000/panel.width,x,1.2);
     close((c.y+c.height/2-panel.y)*1000/panel.height,y,1.2);
     // The picker chooses the closest capture to the manual offset. Move
     // back to the original x/y before checking the tie-breaking rule.
     await n.press('End');await wait(120);
     await n.press('Shift+ArrowUp');await wait(110);
     await pick(letter,'Vintage Dynamic 20');
     await pick(letter,kinds.find(s=>s.toLowerCase().replaceAll(' ','-')===model));
     await n.press('End');await wait(120);
     assert.deepEqual(await position(n),before);
     assert.equal(await n.getAttribute('data-position'),index,letter+' lost factory position');
   }
 }
 async function gestures(letter){
   const b=mic(letter);
   const other=mic(letter==='A'?'B':'A');
   const initial=await position(b),neighbour=await position(other);
   await commands();
   await moveTo(b);await p.mouse.down();await wait(540);
   try{
     assert.equal(await menu.count(),1,'long press did not open chooser');
     assert.equal(await b.getAttribute('aria-expanded'),'true');
     await shot('hold-'+letter);
   }finally{await p.mouse.up()}
   await pressed('Escape');
   assert.equal(await menu.count(),0);
   assert.deepEqual(await position(b),initial);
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
   assert.equal(commit.filter(e=>e.action==='controlPair').length,1);
   assert.notDeepEqual(await position(b),initial);
   const back=await moveTo(b);await p.mouse.dblclick(back.x,back.y);
   await wait(350);
   assert.equal(await menu.count(),0);
   assert.deepEqual(await position(b),initial);
   assert.deepEqual(await position(other),neighbour);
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
       if(!url.startsWith('url("data:image/'))throw Error('Missing Studio Mic 1 sprite sheet');
       photo=new Image();photo.src=url.slice(5,-2);
     }
     await photo.decode();
     if(!photo.naturalWidth)throw Error('Missing microphone image');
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
   const edge=[];
   for(const [x,y] of [[-1,0],[0,-1],[1,0],[0,1],[.616,.788]]){
     await b.press('Home');await wait(49);
     const anchor=await moveTo(b);
     const d=panel.width*.201;
     await p.mouse.down();
     try{
       await p.mouse.move(anchor.x+x*d,anchor.y+y*d,{steps:5});await wait(90);
       const m=await b.locator('.hp-contact').boundingBox();
       const u=(m.x+m.width/2-panel.x)*1000/panel.width-cx;
       const v=(m.y+m.height/2-panel.y)*1000/panel.height-cy;
       close(Math.hypot(u,v),throwRadius,1.3);
       close(u,throwRadius*x,1.5);close(v,throwRadius*y,1.5);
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
   const exits=await tails();
   const folded=r.width<540;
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
     const q=window.seAudit={edits:[],paint:0};
     document.defaultView.addEventListener('studio-edit',e=>q.edits.push(e.detail));
     const draw=CanvasRenderingContext2D.prototype.putImageData;
     CanvasRenderingContext2D.prototype.putImageData=function(...args){
       if(this.canvas.closest('.hp-lead,.hp-rig'))q.paint++;
       return draw.apply(this,args);
     };
   });
   await p.goto(pathToFileURL(file).href);
   await settle();await shot('01-Front');await geometry();
   await reset();await pressed('m');await shot('02-Case');
   await pressed('g');await shot('03-Baffle');
   assert(!await el('.hp-cover').isVisible());
   assert(!await el('.hp-se-signs').isVisible());
   await pressed('m');await shot('04-OnAxis');
   await pressed('g');assert(await el('.hp-se-signs').isVisible());
   await pressed('1');await shot('05-Stock');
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
   const count=()=>p.evaluate(()=>window.seAudit.paint);
   const idle=await count();await wait(610);
   report.idle=await count()-idle;
   assert.equal(report.idle,0,'unexpected redraw at rest');
   assert.equal(hash(),report.sha256);
   assert.deepEqual(report.errors,[]);
   console.log('SE4123',report.drivers.length,'drivers',report.rigs.length,'assemblies',report.rigs.flatMap(a=>a.edge).length,'edge poses',report.windows.length,'sizes, zero idle paints');
 }catch(e){await shot('failure');throw e}
 finally{await browser.close()}
}
main().catch(e=>{report.failure=e.stack;console.error(e.stack?.slice(0,850));process.exitCode=1;}).finally(()=>{
 fs.writeFileSync(path.join(dir,'se4123.json'),JSON.stringify(report,null,2));
});
