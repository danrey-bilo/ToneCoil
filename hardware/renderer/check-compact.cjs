// Compare one pedal to its archived package offline.
// Usage: node hardware/renderer/check-compact.cjs ds-1 out/DS-1/DS-1.html ../QA/DS
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const {chromium}=require('playwright-core');
const {pathToFileURL}=require('node:url');
const [slug,html,dest]=process.argv.slice(2);
const file=path.resolve(html),dir=path.resolve(dest);
const quick=process.argv.includes('--quick');
const model=JSON.parse(fs.readFileSync(path.join(__dirname,'../fixtures',slug+'.json'),'utf8'));
const expected=Object.keys(model.panel.equipment.anchors);
const json=(name,o)=>fs.writeFileSync(path.join(dir,name+'.json'),JSON.stringify(o,null,2)+'\n');
fs.mkdirSync(dir,{recursive:true});
(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
 try{
   const p=await browser.newPage({viewport:{width:1512,height:1450},locale:'ru-RU'});
   p.setDefaultTimeout(4400);
   const errors=[],units=[];
   p.on('pageerror',e=>{errors.push(e.message);console.log(String(e).slice(0,170))});
   p.on('requestfailed',q=>errors.push(q.url().slice(0,110)));
   await p.route(/^https?:/,r=>r.abort());
   const el=s=>p.locator(s),wait=ms=>p.waitForTimeout(ms??245);
   const octave=slug==='ultimate-octave';
   const shimmer=slug==='shimmer';
   const plunger=slug==='tube-driver'||octave||shimmer;
   const independent=slug==='tube-driver';
   const button=el(plunger?'.hp-foot[data-power=true]':'.hp-pad'),face=el('.proof-stage>.equipment-viewport>.equipment-body');
   const dials=el('.hp-body .hp-dial-hit'),lamp=el('.hp-lamps [data-layer=glass]'+(independent?'[data-color=red]':(octave||shimmer)?'[data-color=amber]':''));
   const plugged=el('.hp-lamps [data-color=green]');
   const pose=async node=>Number(await node.locator('canvas').getAttribute('data-pose'));
   const dim=async(width,height)=>{await p.setViewportSize({width,height});await wait(250)};
   const press=async key=>{await p.keyboard.press(key);await wait(275)};
   const mid=async l=>{const b=await l.boundingBox();return [b.x+b.width/2,b.y+b.height/2]};
   const shot=async n=>p.screenshot({path:path.join(dir,n+'.png')});
   async function piece(n,where=face,px=0,py=px,bottom=py){
     const b=await where.boundingBox(),v=p.viewportSize();
     const x=Math.max(0,Math.floor(b.x-px)),y=Math.max(0,Math.floor(b.y-py));
     const width=Math.min(v.width-x,Math.ceil(b.x+b.width+px)-x);
     const height=Math.min(v.height-y,Math.ceil(b.y+b.height+bottom)-y);
     await p.screenshot({path:path.join(dir,n+'.png'),clip:{x,y,width,height}});
   }
   const ready=async()=>{
     await p.evaluate(()=>document.fonts.ready);
     await face.waitFor({state:'visible'});await wait(505);
     const rect=await face.boundingBox(),v=p.viewportSize();
     assert(rect.x>=-1&&rect.y>=-1&&rect.x+rect.width<=v.width+1&&rect.y+rect.height<=v.height+1,
       'body cut at '+JSON.stringify([v,rect]));
     assert.equal(await el('[data-failed=true]').count(),0);
     assert.deepEqual(errors,[]);
   };
   await p.goto(pathToFileURL(file).href);
   await ready();
   const layout=await face.boundingBox();console.log(slug,layout);
   const keys=await dials.evaluateAll(nodes=>nodes.map(b=>b.dataset.parameter));
   console.log(keys);
   const actual=await face.locator('.hp-control[data-parameter]').evaluateAll(nodes=>nodes.map(b=>b.dataset.parameter));
   assert.deepEqual([...actual].sort(),[...expected].sort());
   const adjustable=model.fields.filter(f=>f.kind==='control').map(f=>f.key);
   assert.deepEqual([...keys].sort(),adjustable.sort());
   assert.equal(await button.count(),1);
   assert.equal(await el('.hp-control').count(),actual.length+1);
   assert.equal(await lamp.count(),1);
   const poses=()=>dials.evaluateAll(nodes=>nodes.map(b=>[b.dataset.parameter,b.getAttribute('aria-valuenow')]));
   if(independent||octave||shimmer){
     for(const layer of ['.hp-glass','[data-layer=filament]','[data-layer=reflection]']){
       const plates=await el('.hp-lamps '+layer).evaluateAll((list,height)=>Promise.all(list.map(async n=>{
         const url=getComputedStyle(n).backgroundImage.match(/^url\("([^"]+)"\)$/)?.[1];
         if(!url?.startsWith('data:image/webp'))return false;
         const img=new Image();img.src=url;await img.decode();
         return img.naturalWidth===672 && img.naturalHeight===height;
       })),shimmer?672:448);
       assert.deepEqual(plates,[true,true],'missing lens '+layer);
     }
   }
   const initial=await poses();
   const parts=async()=>await p.evaluate(()=>{
     const result={};
     for(const key of ['.hp-leaf','[data-layer=finish]','[data-layer=thumbscrew]','[data-layer=hinge]','[data-layer=sockets]','[data-layer=rubber]','[data-layer=script]','[data-layer=emboss]','[data-layer=glass]','.hp-dial-hit']){
       const node=document.querySelector(key);
       if(node){const b=node.getBoundingClientRect();result[key]=[b.x,b.y,b.width,b.height]}
     }
     return result;
   });
   const on=async()=>{
     const state=await button.getAttribute('aria-pressed');
     if(independent)assert.equal(await plugged.getAttribute('data-on'),'true','POWER followed bypass');
     assert.equal(state,await lamp.getAttribute('data-on'));
     assert.equal(state,await face.getAttribute('data-on'));
     return state==='true';
   };
   const base=await parts(),active=await on();
   await piece('01-Front');await shot('01-Program');
   await press('1');await ready();await piece('02-Stock');
   await press('2');await ready();
   assert.deepEqual(await poses(),initial);
   assert.equal(await on(),active);
   const [px,py]=await mid(button);
   if(plunger)assert.equal(await pose(button),0);
   await p.mouse.move(px,py);
   await p.mouse.down();await wait(171);
   assert.equal(await on(),active);
   const down=await parts();await piece('03-Down');
   if(plunger)assert.equal(await pose(button),1);
   await p.mouse.up();await p.mouse.move(7,11);await wait(350);
   assert.equal(await on(),!active);
   await piece('04-Returned');
   const up=await parts();
   await button.press('Space');await wait(292);assert.equal(await on(),active);
   await button.evaluate(b=>b.blur());
   assert.deepEqual(up,base);
   assert.deepEqual(await poses(),initial);
   for(const selector of ['[data-layer=sockets]','[data-layer=hinge]','[data-layer=thumbscrew]','[data-layer=glass]','.hp-dial-hit'])
     assert.deepEqual(down[selector],base[selector],selector+' moved on press');
   if(plunger){
     assert.equal(await pose(button),0);
     assert.deepEqual(down,base);
     json('pedal',{base,down,up,active,initial,positions:[0,1,0]});
   }else{
   const rise=(key)=>down[key][1]-base[key][1];
   const toe=rise('[data-layer=rubber]')+down['[data-layer=rubber]'][3]-base['[data-layer=rubber]'][3];
   const pivot=rise('[data-layer=finish]');
   console.log({toe,pivot});
   assert(toe>.006*layout.height && toe<.028*layout.height && Math.abs(pivot)<.004*layout.height,'bad leaf travel');
   assert(rise('[data-layer=emboss]')>rise('[data-layer=script]'));
   json('pedal',{base,down,up,active,initial,toe,pivot});
   }
   if(shimmer){
     const key=face.locator('.hp-foot[data-parameter=Mode]');
     const led=face.locator('.hp-lamps [data-layer=glass]').first();
     const expected=async(mode,power)=>{
       assert.equal(await on(),power);
       assert.equal(await key.getAttribute('aria-pressed'),String(mode));
       assert.equal(await key.getAttribute('aria-label'),'Mode · '+(mode?'2':'1'));
       assert.equal(await led.getAttribute('data-on'),'true');
       assert.equal(await led.getAttribute('data-color'),mode?'violet':'green');
       assert.deepEqual(await poses(),initial);
       assert.deepEqual(await parts(),base);
     };
     const mode=(await key.getAttribute('aria-pressed'))==='true';
     await expected(mode,active);
     const [kx,ky]=await mid(key);
     await p.mouse.move(kx,ky);await p.mouse.down();await wait(190);
     assert.equal(await pose(key),1);assert.equal(await pose(button),0);
     await expected(mode,active);
     await piece('mode-held');
     await p.mouse.move(7,11);await p.mouse.up();await wait(240);
     await expected(mode,active);assert.equal(await pose(key),0);
     await key.focus();await p.keyboard.down('Enter');await p.keyboard.down('Enter');
     await p.keyboard.up('Enter');await wait(231);
     await key.evaluate(node=>node.blur());await expected(!mode,active);
     await piece('mode-return');await button.click();await wait(220);
     await expected(!mode,!active);
     await button.evaluate(node=>node.blur());await piece('mode-off');
     await key.press('Space');await wait(225);await expected(mode,!active);
     await key.evaluate(node=>node.blur());await piece('first-off');
     await button.click();await wait(203);await expected(mode,active);
     // Keep the clean casting visible for a high-contrast inspection of the
     // six shaft seats, including areas normally hidden by the turned wall.
     const mask=await p.addStyleTag({content:'.hp-control,.hp-lamps{visibility:hidden!important}'});
     await piece('seats');
     const print=await p.addStyleTag({content:'.hp-face>[data-layer]:not([data-layer=case]){visibility:hidden!important}'});
     await piece('bare');await print.evaluate(s=>s.remove());await mask.evaluate(s=>s.remove());
     const ticks=await face.locator('g[data-pot]').evaluateAll(list=>list.map(g=>[
       g.dataset.pot,g.childElementCount,g.querySelectorAll('path[stroke-width="4.1"]').length]));
     assert.deepEqual(ticks,keys.map(k=>[k,21,5]));
     json('shimmer',{initial,mode,active,ticks,restored:true});
   }
   if(octave){
     const key=face.locator('.hp-foot[data-parameter=OctaveUp]');
     const lever=face.locator('.hp-lever[data-parameter=Fat]');
     const led=face.locator('.hp-lamps [data-color=red]');
     const expected=async(fat,oct,power)=>{
       assert.equal(await on(),power);
       assert.equal(await key.getAttribute('aria-pressed'),String(oct));
       assert.equal(await lever.getAttribute('aria-pressed'),String(fat));
       assert.equal(await led.getAttribute('data-on'),String(oct&&power));
       assert.equal(await lever.getAttribute('aria-label'),'Fat/Bright · '+(fat?'Fat':'Bright'));
       assert.deepEqual(await poses(),initial);
       assert.deepEqual(await parts(),base);
     };
     const fat=(await lever.getAttribute('aria-pressed'))==='true';
     const oct=(await key.getAttribute('aria-pressed'))==='true';
     await expected(fat,oct,active);
     const [kx,ky]=await mid(key);
     await p.mouse.move(kx,ky);await p.mouse.down();await wait(190);
     assert.equal(await pose(key),1);assert.equal(await pose(button),0);
     await expected(fat,oct,active);
     await piece('octave-held');
     await p.mouse.move(7,11);await p.mouse.up();await wait(250);
     await expected(fat,oct,active);
     assert.equal(await pose(key),0);
     await key.focus();await p.keyboard.down('Enter');await p.keyboard.down('Enter');
     await p.keyboard.up('Enter');await wait(233);
     await key.evaluate(node=>node.blur());
     await expected(fat,!oct,active); await piece('octave-return');
     await button.click();await wait(203);
     await expected(fat,!oct,!active);
     await key.press('Space');await wait(213);await expected(fat,oct,!active);
     await button.click();await wait(214);
     await expected(fat,oct,active);
     await lever.press('ArrowLeft');await wait(208);
     await expected(true,oct,active);assert.equal(await pose(lever),0);
     await lever.evaluate(b=>b.blur());
     await piece('voice-left');
     const [ax,ay]=await mid(lever);
     const b=await lever.boundingBox();
     await p.mouse.move(ax,ay);await p.mouse.down();
     const arc=[];
     for(let i=0;i<9;i++){
       await p.mouse.move(ax+Math.max(14,Math.min(29,.46*b.width))*i/8,ay);await wait(31);
       const position=await pose(lever);
       if(i)assert(position>=arc[i-1] && !isNaN(position));
       arc.push(position);
       await piece('voice-arc-'+i,lever,b.width*.53,b.width*.52);
       await expected(true,oct,active);
     }
     assert(arc.at(-1)>.75 && arc[4]>.15 && arc[4]<1);
     await p.keyboard.press('Escape');await p.mouse.up();await wait(227);
     await expected(true,oct,active);assert.equal(await pose(lever),0);
     await p.mouse.move(ax,ay);await p.mouse.down();await p.mouse.move(ax+b.width*.75,ay,{steps:10});
     await p.mouse.up();await p.mouse.move(7,11);await wait(274);
     await expected(false,oct,active);assert.equal(await pose(lever),1);
     await piece('voice-right');
     await lever.click();await wait(206);await expected(true,oct,active);
     await lever.press('ArrowRight');await wait(225);await expected(false,oct,active);
     if(fat)await lever.press('ArrowLeft');
     await lever.evaluate(b=>b.blur());await wait(220);await expected(fat,oct,active);
     json('octave',{initial,fat,oct,active,arc,restored:true});
   }
   await p.addStyleTag({content:'.proof-stage{background:#e8e4de!important}.proof-stage::before{display:none!important}'});
   await piece('05-Pale',face,45,11);
   await p.reload();await ready();
   if(quick){console.log('Quick view and pedal travel OK');return;}
   await p.evaluate(()=>{window.captured=[];
     window.addEventListener('studio-edit',e=>window.captured.push(e.detail));});
   const counts=()=>p.evaluate(()=>window.captured.filter(item=>item.action==='bypass').length);
   await button.focus();
   await p.keyboard.down('Enter');await wait(121);
   await p.keyboard.down('Enter');await p.keyboard.down('Enter');await wait(136);
   await p.keyboard.up('Enter');await wait(185);
   assert.equal(await counts(),1,'Enter');
   assert.equal(await on(),!active);
   await button.press('Space');await wait(211);assert.equal(await counts(),2,'Space');
   assert.equal(await on(),active);
   await p.mouse.move(px,py);await p.mouse.down();await wait(100);
   await p.mouse.move(8,78,{steps:9});await p.mouse.up();await wait(203);
   assert.equal(await counts(),2,'button released outside');
   assert.equal(await on(),active);assert.deepEqual(await parts(),base);
   for(let i=0;i<6;i++)await p.mouse.click(px,py,{delay:24});
   await wait(320);
   assert.equal(await counts(),8,'rapid switching');
   assert.equal(await on(),active);assert.deepEqual(await parts(),base);
   await p.mouse.move(9,12);
   await button.evaluate(b=>b.blur());
   const stationary=()=>face.locator('[data-layer=rules] path, [data-layer=print] > *, [data-scale=fixed] > *, [data-layer=scales] path').evaluateAll(nodes=>nodes.map(el=>{
     const b=el.getBoundingClientRect();
     return [b.x,b.y,b.width,b.height];
   }));
   const fixed=await stationary();
   const number=async(b,key)=>Number(await b.getAttribute(key));
   const presets=await poses();
   const sweep=['ds-1','od-1','metal-zone','tube-driver'].includes(slug)?300:shimmer?276:270;
   const values=[0,.125,.25,.375,.5,.625,.75,.875,1];
   const stateShot=async(n)=>{
     await p.mouse.move(9,11);
     await dials.evaluateAll(nodes=>nodes.forEach(node=>node.blur()));
     await wait(209);await piece(n);
   };
   for(const [i,name] of keys.entries()){
     const b=dials.nth(i),field=model.fields.find(f=>f.key===name);
     const lo=await number(b,'aria-valuemin'),hi=await number(b,'aria-valuemax');
     assert.equal(lo,field.min);assert.equal(hi,field.max);
     const [mx,y]=await mid(b);
     const size=await b.boundingBox();
     // Include the complete printed caption underneath the Shimmer shaft.
     const detail=n=>shimmer?piece(n,b,size.width*.31,size.width*.287,size.width*.52):
        piece(n,b,size.width*.31,size.width*.37);
     // A real drag of the low ring must start outside its upper cap.
     // Verify the axis against the shaft rather than the fingertip.
     const rim=await b.evaluate(el=>el.classList.contains('hp-rim'));
     const x=rim ? mx-.408*size.width : mx;
     assert(await b.evaluate((el,[x,y])=>el.contains(document.elementFromPoint(x,y)),[x,y]),name+' obscured');
     if(octave)assert.equal(await b.getAttribute('aria-label'),{Level:'Volume',Tone:'Tone',Dist:'Fuzz'}[name]);
     if(slug==='tube-driver'){
       const legends={Level:'OUT LEVEL',EqHi:'HI',EqLo:'LO',Drive:'TUBE DRIVE'};
       assert.equal(await b.getAttribute('aria-label'),legends[name]);
     }
     if(slug==='metal-zone'){
       const legends={Volume:'LEVEL',Gain:'DIST',Mid:'MIDDLE',Frequency:'MID FREQ',Bass:'LOW',Treble:'HIGH'};
       assert.equal(await b.getAttribute('aria-label'),legends[name]);
     }
     const before=await poses();
     const seq=[];
     await b.press('Home');await wait(230);
     assert.equal(await number(b,'aria-valuenow'),lo);
     await b.evaluate(t=>t.blur());
     await p.mouse.move(x,y);await p.mouse.down();
     try{
       for(const frac of values){
         await p.mouse.move(x,y-Math.round(250*frac),{steps:4});
         await wait(61);
         const value=await number(b,'aria-valuenow'),normalized=(value-lo)/(hi-lo);
         assert(Math.abs(normalized-frac)<.013,name+' travel: '+[value,frac]);
         const [cx,cy]=await mid(b.locator('canvas[data-painted]'));
         const miss=Math.hypot(mx-cx,y-cy);
         assert(miss<.15,name+' axis moved '+miss);
         const degrees=360*((await pose(b))-.5);
         const angle=shimmer?Math.round(250*frac)/250:normalized;
         assert(Math.abs(degrees-(angle-.5)*sweep)<(shimmer?.082:.54),name+' incorrect angle: '+[angle,degrees]);
         assert.deepEqual(await stationary(),fixed,name+' print moved');
         assert.deepEqual((await poses()).filter(t=>t[0]!==name),before.filter(t=>t[0]!==name));
         assert.equal(await on(),active);
         seq.push({value,degrees,miss});
         await detail('turn-'+name+'-'+Math.round(frac*1000));
       }
       // Inspect the land between face and skirt both at grazing incidence
       // and at sub-frame positions on either side of the silhouette.
       for(const side of [-1,1]) for(const step of [-20,-15,-10,-9,-5,-2,0,2,5,9,10,15,20]) {
         const offset=Math.round((.5+side*90/sweep)*250)+step;
         await p.mouse.move(x,y-offset,{steps:2});await wait(69);
         const detent=shimmer&&name==='Shift';
         // While held, a pot follows the hand. Its field sends only complete semitones.
         const target=offset*sweep/250-sweep/2;
         if(detent)assert.equal(await number(b,'aria-valuenow'),Math.round(offset*24/250)-12);
         const actual=360*((await pose(b))-.5);
         assert(Math.abs(actual-target)<1,name+' grazing angle '+[target,actual]);
         assert.deepEqual(await stationary(),fixed,name+' label moved at grazing angle');
         const group=side===-1?'left':'right';
         await detail('edge-'+name+'-'+group+'-'+(20+step));
       }
       await p.mouse.move(x,y-250,{steps:3});await wait(66);
     }finally{await p.mouse.up()}
     await wait(235);
     assert.equal(await number(b,'aria-valuenow'),hi);
     await b.press('Home');await wait(247);
     await p.mouse.move(x,y);await p.keyboard.down('Shift');await p.mouse.down();
     await p.mouse.move(x,y-140,{steps:8});await p.mouse.up();await p.keyboard.up('Shift');await wait(180);
     const fine=(await number(b,'aria-valuenow')-lo)/(hi-lo);
     assert(fine>.01&&fine<.18,name+' fine response '+fine);
     await b.press('Home');await wait(196);await b.evaluate(t=>t.blur());
     await p.mouse.move(x,y);await p.mouse.down();await p.mouse.move(x,y-125,{steps:8});
     await p.mouse.up();await wait(227);
     assert(Math.abs((await number(b,'aria-valuenow')-lo)/(hi-lo)-.5)<.013);
     if(shimmer&&name==='Shift'){
       const notes=[];
       // A 63px gesture ends at 25.2% of the continuous arc. The exact
       // semitone accepted by the host is -6, or 25%, after release.
       await b.press('Home');await wait(220);
       await p.mouse.move(x,y);await p.mouse.down();await p.mouse.move(x,y-63,{steps:7});await wait(106);
       assert.equal(await number(b,'aria-valuenow'),-6);
       assert(Math.abs(360*((await pose(b))-.5)+68.448)<.082);
       await p.mouse.up();await wait(281);
       assert.equal(await number(b,'aria-valuenow'),-6);
       assert(Math.abs(360*((await pose(b))-.5)+69)<.082);
       await b.press('Home');await wait(220);
       for(let v=-12;v<=12;v++){
         if(v!==-12)await b.press('ArrowUp');
         await wait(141);
         assert.equal(await number(b,'aria-valuenow'),v);
         const degrees=360*((await pose(b))-.5);
         assert(Math.abs(degrees-v*11.5)<.2,'Shift '+v+' '+degrees);
         assert.deepEqual(await stationary(),fixed);
         await b.evaluate(t=>t.blur());
         await detail('semitone-'+(v+12));
         notes.push([v,degrees]);
       }
       await b.press('ArrowUp');assert.equal(await number(b,'aria-valuenow'),12);
       json('pitch',notes);
       await p.mouse.move(x,y);await p.mouse.down();await p.mouse.move(x,y+125,{steps:8});
       await p.mouse.up();await wait(228);assert.equal(await number(b,'aria-valuenow'),0);
     }
     units.push({name,lo,hi,seq,fine});console.log(name,'9 stops, fine step',fine);
   }
   await stateShot('06-Centre');
   for(const [index,key] of ['Home','End'].entries()){
     for(const b of await dials.all())await b.press(key);
     await dials.last().evaluate(t=>t.blur());await wait(268);
     await stateShot(index?'08-End':'07-Home');
     const same=await poses();
     await press('1');await press('2');await ready();
     assert.deepEqual(await poses(),same);
   }
   json('throws',units);
   const sizes=[[1903,820],[1600,900],[980,850],[810,570],[720,425],[642,540],[530,762],[390,824],[320,550],[320,960],[2580,1580]];
   for(const [w,h] of sizes){
     await dim(w,h);await p.reload();await ready();
     const dims=await face.boundingBox();
     const count=await el('canvas[data-painted=true]').count();
     assert.equal(count,actual.length+Number(plunger));
     const area=await p.evaluate(()=>[document.documentElement.scrollWidth,document.documentElement.clientWidth]);
     assert(area[0]===area[1],w+' overflow '+area);
     for(const b of await face.locator('.hp-control').all()){
       const topmost=await b.evaluate(b=>{
         const r=b.getBoundingClientRect();
         const hit=(u,v)=>b.contains(document.elementFromPoint(r.x+r.width*u,r.y+r.height*v));
         if(b.classList.contains('hp-rim')){
           // Outer grip at the cardinal points and on the projected wall.
           // Its centre must belong exclusively to the upper grip.
           return !hit(.5,.5) && hit(.5,.105) && hit(.5,.943) &&
             hit(.098,.5) && hit(.908,.5) && hit(.5,1.076);
         }
         return hit(.5,.5) && (!b.classList.contains('hp-center')||hit(.5,1.042));
       });
       assert(topmost,'untouchable control '+w+' '+(await b.getAttribute('aria-label')));
     }
     if(w===1903||w===320||w===720||w===390)await shot('size-'+w+'-'+h);
     console.log(w,h,Math.round(dims.width),Math.round(dims.height));
     await press('z');
     const viewport=el('.equipment-viewport');
     assert.equal(await viewport.getAttribute('data-magnified'),'true');
     await viewport.evaluate(el=>el.scrollTop=0);await wait(198);
     if(w===1903||w===390)await shot('zoom-top-'+w);
     await viewport.evaluate(el=>el.scrollTop=el.scrollHeight);await wait(198);
     if(w===1903||w===390)await shot('zoom-toe-'+w);
     await press('Escape');
     await ready();
   }
   await p.emulateMedia({reducedMotion:'reduce'});await dim(1540,1080);await p.reload();await ready();
   const rest=await on();
   await button.click();await wait(232);assert.equal(await on(),!rest);
   await button.click();await wait(211);assert.equal(await on(),rest);
   assert.deepEqual(initial,presets);
   console.log(slug,units.length, 'controls, full throws, fine and quick presses,', sizes.length, 'viewports, offline');

   assert.deepEqual(errors,[]);
 }finally{await browser.close()}
})().catch(err=>{console.error(err.stack?.slice(0,820));process.exitCode=1;});
