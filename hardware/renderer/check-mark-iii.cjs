// The same signed 0.9.4 slot and all three views, without network access.
// This measures mechanics and captures visual evidence. It does not award
// a score for realism, which requires an independent side-by-side review.
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const {chromium}=require('playwright-core');
const {pathToFileURL}=require('node:url');
const file=path.resolve(process.argv[2]||path.join(__dirname,'../../out/Mark-III/Mark-III.html'));
const dir=path.resolve(process.argv[3]||path.join(__dirname,'../../out/atelier-checks/Mark-III'));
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
   async function piece(n,where=frame,extra=12){
     await wait(135);
     const b=await where.boundingBox();
     const x=Math.max(0,Math.floor(b.x-extra)), y=Math.max(0,Math.floor(b.y-extra));
     const w=Math.min(p.viewportSize().width-x,Math.ceil(b.width+2*extra));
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
   assert.equal(await el('.hp-combo[data-model=mark-iii]').count(),1);
   assert.equal(await el('.hp-lead').count(),2);
   assert.equal(await el('.hp-baffle [data-cone]').count(),1);
   const combined=await slots();
   assert.equal(combined.length,21);
   const basket=await el('.hp-baffle [data-cone]').boundingBox();
   assert(Math.abs(basket.width-basket.height)<.3);
   await press('m');await shot('02-Case');
   await press('g');await shot('03-Basket');
   assert.equal(await el('.hp-cover').isVisible(),false);
   assert.equal(await el('[data-layer=eyelets]').isVisible(),false);
   const bolts=el('[data-layer=speaker-mount] [data-fastener]');
   assert.equal(await bolts.count(),8);
   const radius=basket.width*(320/384)*147/310;
   for(let i=0;i<8;i++){
     // A nested SVG reports the entire (clipped) four-cell atlas as
     // its bounding box. Map the visible cell centre to CSS pixels.
     const b=await bolts.nth(i).evaluate(node=>{
       const v=node.viewBox.baseVal;
       const p=new DOMPoint(v.x+v.width/2,v.y+v.height/2).matrixTransform(node.getScreenCTM());
       return {x:p.x,y:p.y};
     });
     const angle=i*Math.PI/4;
     assert(Math.abs(b.x-basket.x-basket.width/2-Math.sin(angle)*radius)<.2,'bolt x '+i);
     assert(Math.abs(b.y-basket.y-basket.height/2-Math.cos(angle)*radius)<.2,'bolt y '+i);
   }
   await press('g');await press('m');await press('1');
   await shot('04-Grille-094');
   await el('.equipment-frame img').first().waitFor();
   await press('2');await press('f');await settled();
   assert.deepEqual(await slots(),combined);
   await piece('05-Plate');
   await press('1');await piece('06-Plate-094');
   await press('r');await piece('07-Back-094');
   assert.equal(await frame.getAttribute('data-side'),'rear');
   await press('2');await settled();await piece('08-Back');
   await shot('08-Back-full');
   // Subtract a hidden-lead exposure. Every row below the chassis must
   // contain the lead, even on a tall display beyond the first SVG tile.
   const sharp=require('sharp');
   const tails=[];
   async function cordProof(w,h,z,leftEdge=false){
     await dim(w,h);
     if(z)await press('z');
     const viewport=el('.equipment-viewport');
     if(leftEdge)await viewport.evaluate(v=>{v.scrollLeft=0});
     await p.mouse.move(0,0);
     await wait(135);
     const area=await viewport.evaluate(v=>({
       client:v.clientHeight,scroll:v.scrollHeight,top:v.getBoundingClientRect().top,
       left:v.getBoundingClientRect().left,right:v.getBoundingClientRect().left+v.clientWidth
     }));
     const box=await frame.boundingBox();
     const first=Math.ceil(box.y+box.height)+2;
     const last=z?Math.min(h,Math.floor(area.top+area.client)):h;
     const tag='cord-'+w+'x'+h+(z?'-zoom':'')+(leftEdge?'-left':'');
     if(z)assert(area.scroll<=Math.max(area.client,box.height)+36,'oversized pan area '+tag+' '+JSON.stringify(area));
     const snap=await p.screenshot({path:path.join(dir,tag+'.png')});
     const hide=await p.addStyleTag({content:'.hp-hanging{visibility:hidden!important}'});
     const off=await p.screenshot();
     await hide.evaluate(n=>n.remove());
     const pixels=bytes=>sharp(bytes).removeAlpha().raw().toBuffer();
     const [a,b]=await Promise.all([pixels(snap),pixels(off)]);
     for(const [lead,l,r] of [['mains',70,160],['speaker',606,764]]){
       const left=Math.max(0,Math.floor(box.x+box.width*l/1448));
       const right=Math.min(w,Math.ceil(box.x+box.width*r/1448));
       if(z&&(right-left<box.width*(r-l)/1448-1||left<area.left||right>area.right))continue;
       if(first>=last)continue;
       let dull=255,weakest=-1,empty=0;
       for(let y=first;y<last;y++){
         let peak=0;
         for(let x=left;x<right;x++){
           const i=3*(y*w+x)+1;
           peak=Math.max(peak,Math.abs(a[i]-b[i]));
         }
         if(peak<dull){dull=peak;weakest=y}
         if(peak<8)empty++;
       }
       tails.push({tag,lead,first,last:last-1,empty,dull,weakest});
     }
     if(z)await press('z');
   }
   for(const [w,h] of [[320,960],[390,840],[750,405],[1512,1040],[1903,820]]){
     await cordProof(w,h,false);
     if(w===390||w===1512){await cordProof(w,h,true);await cordProof(w,h,true,true)}
   }
   fs.writeFileSync(path.join(dir,'rear-reach.json'),JSON.stringify(tails,null,2));
   assert(tails.filter(t=>!t.tag.includes('zoom')).length===10);
   for(const lead of ['speaker','mains'])assert(tails.filter(t=>t.lead===lead&&t.tag.includes('zoom')).length>=2,'zoomed '+lead);
   assert.deepEqual(tails.filter(t=>t.empty),[],'a hanging cable disappears near '+JSON.stringify(tails.filter(t=>t.empty)));
   const back=await slots();
   assert.equal(back.length,3);
   assert.equal(new Set([...combined,...back]).size,24);
   for(const side of ['front','rear']){
     await dim(2930,1020);
     await press(side==='front'?'f':'r');await settled();
     await piece('large-'+side);
     for(const sel of ['skirted','mark-toggle','mark-power']){
       const count=await el('canvas[data-hardware='+sel+']').count();
       assert.equal(count,side==='front'?(sel==='skirted'?7:1):(sel==='skirted'?2:sel==='mark-toggle'?1:0));
     }
     await piece('knob-'+side,el('.hp-dial').first(),102);
     await piece('toggle-'+side,el('.hp-lever').first(),121);
   }
   if(quick){console.log('Mark III • all three sides • 24 controls • original artwork • 2 scales • offline');return;}
   // Record the actual gestures. Compare each observed mechanical stop
   // against the binding, not against another image of the same sprite.
   const pose=button=>button.locator('canvas[data-painted]').evaluate(c=>Number(c.dataset.pose));
   const bpos=async button=>button.evaluate(node=>{
     const b=node.getBoundingClientRect();return [Math.round(b.x+b.width/2),Math.round(b.y+b.height/2)];
   });
   const number=(node,attr)=>node.getAttribute(attr).then(Number);
   async function sweep(button,index,side){
     const key=await button.getAttribute('data-parameter');
     const slider=(await button.getAttribute('data-motion'))==='fader';
     const lo=await number(button,'aria-valuemin'),hi=await number(button,'aria-valuemax');
     const rect=await button.boundingBox();
     const steps=slider?rect.height*.8:250;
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
       let visual;
       if(slider) {
         visual=await button.evaluate(b=>Number(b.querySelector('.cap').style.getPropertyValue('--hp-throw')));
         const f=await button.locator('.cap').boundingBox(),body=await frame.boundingBox();
         const scale=body.width/1448;
         assert(Math.abs(f.y+f.height/2-body.y-(244-76*visual)*scale)<.6,key+' alignment');
         assert(f.y>body.y+152*scale && f.y+f.height<body.y+259*scale,key+' EQ cap hits the edge');
       }
       else {
         visual=((await pose(button))-.5)*360/270+.5;
         const err=await button.evaluate(b=>{
           const c=b.querySelector('canvas'),s=b.querySelector('.hp-skirt');
           const box=o=>{const r=o.getBoundingClientRect();return [r.x+r.width/2,r.y+r.height/2]};
           const [cx,cy]=box(c),[sx,sy]=box(s);
           const matrix=s.getScreenCTM();
           const theta=Math.atan2(matrix.b,matrix.a)*180/Math.PI;
           return [Math.hypot(sx-cx,sy-cy),Math.abs(theta-(Number(c.dataset.pose)-.5)*360)];
         });
         assert(err[0]<.14&&err[1]<.04,key+' moving skirt '+err);
       }
       assert(Math.abs(visual-amount)<.003,key+' '+visual+' vs '+amount);
       positions.push({value,visual});
       prev=amount;
       await piece('throw-'+side+'-'+index+'-'+ratio,button,24);
       if(!index || slider&&key.startsWith('Band750'))await piece(side+(slider?'-eq-':'-dial-')+ratio,button,58);
     }
     await p.mouse.up();await wait(260);
     assert.equal(await number(button,'aria-valuenow'),hi);
     await button.dblclick();await wait(255);
     units.push({key,positions});
   }
   if(!process.argv.includes('--windows')) for(const side of ['front','rear']){
     await press(side==='front'?'f':'r');await settled();
     const sliders=el('.hp-control[role=slider]');
     for(let i=0;i<await sliders.count();i++)await sweep(sliders.nth(i),i,side);
     const buttons=el('.hp-push');
     assert.equal(await buttons.count(),side==='front'?7:0);
     assert.equal(await el('[data-raised],.hp-pull').count(),0);
     assert.equal(await el('.hp-face').getByText(/PULL/).count(),0);
     const dials=el('.hp-dial');
     const geometry=()=>dials.evaluateAll(nodes=>nodes.map(n=>{
       const {x,y,width,height}=n.getBoundingClientRect();
       return [x,y,width,height,n.dataset.angle,n.closest('button').getAttribute('aria-valuenow')];
     }));
     const toggles=()=>buttons.evaluateAll(list=>list.map(b=>b.getAttribute('aria-pressed')));
     for(let i=0;i<await buttons.count();i++){
       const b=buttons.nth(i),single=dials.nth(i);
       const key=await b.getAttribute('data-parameter');
       const initial=await toggles();
       const untouched=await geometry();
       const r=await b.boundingBox(),knob=await single.boundingBox();
       assert(knob.y>r.y+r.height,'button overlaps knob');
       const lamp=b.locator('.hp-lens');
       const lit=()=>lamp.getAttribute('data-on');
       const start=await pose(b);
       const pressed=(await b.getAttribute('aria-pressed'))==='true';
       assert.equal(await lit(),String(pressed));
       const saveState=async label=>piece('button-'+i+'-'+label,single,100);
       await p.mouse.move(0,0);await saveState(pressed?'on':'off');
       const cap=b.locator('.hp-push-shell');
       const [x,y]=await bpos(cap);
       await p.mouse.move(x,y);await p.mouse.down();await wait(126);
       assert(await b.evaluate(n=>n.classList.contains('depressed')));
       assert.deepEqual(await toggles(),initial);
       assert.equal(await pose(b),1);
       assert.deepEqual(await geometry(),untouched);
       await saveState('held');
       await p.mouse.up();await p.mouse.move(0,0);await wait(242);
       const after=await toggles(),expected=initial.slice();
       expected[i]=String(!pressed);
       assert.deepEqual(after,expected);
       assert.equal(await lit(),expected[i]);
       assert.notEqual(await pose(b),start);
       assert.deepEqual(await geometry(),untouched);
       await saveState(pressed?'off':'on');
       // The name is also a target and can be clicked without turning a knob.
       await p.mouse.click(r.x+.66*r.width,r.y+r.height*.5);await wait(232);
       assert.deepEqual(await toggles(),initial);
       assert.deepEqual(await geometry(),untouched);
       assert.equal(await pose(b),start);
       await b.press('Space');await wait(235);
       assert.deepEqual(await toggles(),expected);
       await b.press('Enter');await wait(235);
       if(i===5)await piece('key-focus',single,102);
       assert.deepEqual(await toggles(),initial);
       assert.deepEqual(await geometry(),untouched);
       await b.evaluate(n=>n.blur());
       units.push({key,initial:initial[i],switched:after[i],restored:true,stationary:true});
     }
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
           function step(t){
             list.push([+(t-start).toFixed(2),+part.querySelector('canvas').dataset.pose,part.dataset.contact==='true',
               +Number(getComputedStyle(lamp).opacity).toFixed(3)]);
             if(t-start<190)requestAnimationFrame(step);
           }
           requestAnimationFrame(step);
         });
       };
       const inspect=async(on)=>{
         if(!isPower)return;
         const phases=await p.evaluate(()=>window.powerSequence);
         fs.writeFileSync(path.join(dir,'pilot-'+(on?'on':'off')+'.json'),JSON.stringify(phases,null,2));
         for(const [,v,lit] of phases)assert.equal(lit,v>=.5,'pilot changed on wrong side of switch');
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
         await piece(side+'-toggle-'+i+'-'+n,b,67);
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
     assert.equal(units.length,24);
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
   const choices=el('.equipment-mic-menu button');assert.equal(await choices.count(),3);
   for(const sound of ['Dynamic 57','Condenser 87'])assert.equal(await choices.filter({hasText:sound}).count(),1);
   await choices.filter({hasText:'Condenser 87'}).first().click();await wait();
   assert.equal(await mic.getAttribute('data-capsule'),'condenser-87');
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
     await press('z');
   }
   assert.deepEqual(errors,[]);
   console.log('2 designs •',units.length,'gestures • 2 microphones • 10 window sizes • offline');
 }finally{await browser.close()}
})().catch(err=>{console.error(err.stack?.slice(0,760));process.exitCode=1;});
