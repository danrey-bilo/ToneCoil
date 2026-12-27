// node hardware/renderer/check-v3m-stroke.cjs out/Carvin-V3M/Carvin-V3M.html ../QA/CvStroke1
// Exercise the standalone controls. No production code, clock, pose or
// artwork is replaced. Keep snapshots of real gestures, never a video.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const {createHash}=require('node:crypto');
const {pathToFileURL}=require('node:url');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const source=path.resolve(process.argv[2]),out=path.resolve(process.argv[3]);
const hash=()=>createHash('sha256').update(fs.readFileSync(source)).digest('hex');
const report={source,sha256:hash(),views:[],errors:[],warnings:[]};
const close=(a,b,epsilon,message)=>assert(Math.abs(a-b)<=epsilon,message+' '+a+' vs '+b);
fs.mkdirSync(out,{recursive:true});

// Observe the atlas cells actually submitted to the 2D context. Reading
// data-angle alone would not reveal a jump in light at cell 63 -> 0.
function observe(){
  const qa=window.cvProbe={commands:[],paints:0,draws:new WeakMap(),ids:new WeakMap()};
  window.addEventListener('studio-edit',e=>{
    const {action,key,value}=e.detail;
    if(['control','choice','bypass'].includes(action))qa.commands.push({action,key,value});
  });
  document.addEventListener('pointerdown',e=>{
    const b=e.target.closest('button.hp-control');
    if(b)qa.ids.set(b,e.pointerId);
  },true);
  const ctx=CanvasRenderingContext2D.prototype,clear=ctx.clearRect,draw=ctx.drawImage;
  ctx.clearRect=function(...args){
    if(this.canvas.dataset.hardware){qa.paints++;qa.draws.set(this.canvas,[]);}
    return clear.apply(this,args);
  };
  ctx.drawImage=function(...args){
    const [,x,y,w,h]=args;
    if(this.canvas.dataset.hardware==='bar'&&args.length===9){
      qa.draws.get(this.canvas)?.push({cell:x/w+8*y/h,weight:this.globalAlpha,mode:this.globalCompositeOperation});
    }
    return draw.apply(this,args);
  };
}

function read(button){
  const c=button.querySelector('canvas'),guide=button.querySelector('span.hp-slide');
  const visible=c||guide.querySelector('[data-layer=keycap]');
  const b=visible.getBoundingClientRect(),outer=button.getBoundingClientRect();
  const body=button.closest('.hp-body'),qa=window.cvProbe;
  const id=qa.ids.get(button);
  return {
    x:b.x+b.width/2,y:b.y+b.height/2,baseY:outer.y+outer.height/2,
    pose:c?Number(c.dataset.pose):+guide.style.getPropertyValue('--hp-slide'),
    angle:c?.dataset.hardware==='bar'?parseFloat(c.parentNode.style.transform.slice(7)):undefined,
    cells:qa.draws.get(c),held:button.classList.contains('held'),gripped:button.dataset.gripped==='true',
    captured:id!==undefined&&button.hasPointerCapture(id),
    position:+(button.dataset.position??button.getAttribute('aria-valuenow')),state:+button.dataset.state,
    live:body.dataset.on==='true',contact:c?.parentNode.dataset.contact,edits:qa.commands.length
  };
}

async function exercise(page,zoom){
  const tag=zoom?'zoom':'fit',log={tag,tests:{}};
  report.views.push(log);
  const mouse=page.mouse,key=page.keyboard;
  const wait=ms=>page.waitForTimeout(ms);
  const face=page.locator('.proof-stage .hp-body[data-hardware-id=v3m]');
  const control=name=>face.locator(name.startsWith('.')?name:'.hp-control[data-parameter="'+name+'_CarvinV3M"]');
  const step=name=>{log.step=name;console.log(tag,name);};
  const state=b=>b.evaluate(read);
  const commands=from=>page.evaluate(n=>window.cvProbe.commands.slice(n),from);
  const ready=async side=>{
    await page.waitForFunction(side=>{
      const e=document.querySelector('.proof-stage .hp-body[data-side='+side+']');
      return e&&e.querySelectorAll('canvas[data-painted=true]').length===(side==='front'?29:4);
    },side);
    await page.evaluate(()=>document.fonts.ready);
    await wait(480);
    assert.equal(await face.locator('canvas[data-failed=true]').count(),0);
    assert.equal(await face.locator('button.hp-control').count(),side==='front'?29:5);
    assert.equal(await page.locator('.equipment-viewport').getAttribute('data-magnified'),String(zoom));
    log[side]=await face.boundingBox();
  };
  const center=async b=>{
    await b.evaluate(e=>e.scrollIntoView({behavior:'instant',block:'center',inline:'center'}));
    const rect=await b.boundingBox();
    const x=rect.x+rect.width/2,y=rect.y+rect.height/2;
    assert(await b.evaluate((e,{x,y})=>document.elementFromPoint(x,y)?.closest('button')===e,{x,y}),'Button occluded at '+x+','+y);
    return {x,y,w:rect.width,h:rect.height};
  };
  const sheet=(label,{x,y,w,h},factor)=>{
    const side=Math.floor(Math.max(w,h)*factor);
    const clip={x:Math.floor(x-side/2),y:Math.floor(y-side/2),width:side,height:side};
    const images=[];
    return {
      async add(){images.push(await page.screenshot({clip}));},
      async save(){
        const cells=images.map((input,i)=>({input,left:(side+3)*i,top:0}));
        await sharp({create:{width:(side+3)*cells.length-3,height:side,channels:3,background:'#131619'}})
          .composite(cells).png().toFile(path.join(out,tag+'-'+label+'.png'));
      }
    };
  };
  const start=async (button,reverse=false)=>button.evaluate((b,reverse)=>{
    const c=b.querySelector('canvas'),start=performance.now();
    const sample=()=>({ms:+(performance.now()-start).toFixed(2),pose:+c.dataset.pose,contact:c.parentNode.dataset.contact});
    const samples=[sample()];
    const watcher=new MutationObserver(()=>{
      const next=sample();
      samples.push(next);
      if(!reverse)return;
      const target=c.dataset.hardware==='bar'?(.5+(b.querySelector('.hp-dial').dataset.datum?230:140)/360):0;
      const t=(next.pose-samples[0].pose)/(target-samples[0].pose);
      // Interrupt an actual in-flight pose. Dispatch the return keystroke
      // in this task so a slow machine cannot miss a 100 ms transition.
      if(t>=.18&&t<.96){
        next.reverse=true;reverse=false;
        b.dispatchEvent(new KeyboardEvent('keydown',{key:'Home',bubbles:true,cancelable:true}));
      }
    });
    watcher.observe(c,{attributes:true,attributeFilter:['data-pose']});
    b.stopProbe=()=>{watcher.disconnect();return samples;};
  },reverse);
  const finish=b=>b.evaluate(e=>{const trace=e.stopProbe();delete e.stopProbe;return trace;});
  const reverse=async (name,b)=>{
    await b.press('Home');await wait(230);
    await start(b,true);await b.press('End');await wait(390);
    const trace=log.tests[name+'-reverse']=await finish(b);
    const pivot=trace.findIndex(s=>s.reverse);
    assert(pivot>0&&pivot<trace.length-1,'No intermediate reversal '+name+' '+JSON.stringify(trace));
    close(trace.at(-1).pose,trace[0].pose,.00001,name+' did not return');
    const travel=trace[pivot].pose-trace[0].pose;
    assert(trace.every(v=>(v.pose-trace[0].pose)/travel>=-.00001&&(v.pose-trace[0].pose)/travel<=1.00001),name+' overshot on reverse');
    if(name!=='mode')for(let i=pivot+1;i<trace.length;i++)
      assert((trace[i].pose-trace[i-1].pose)*travel<=.000001,name+' recoil');
  };
  async function dial(name){
    step(name+' shaft and light');
    const b=control(name),rear=name==='Boost',datum=rear?90:0;
    const offset=Number(await b.locator('.hp-dial').getAttribute('data-light-offset'));
    if(rear)assert.equal(offset,-1.9);
    await b.press('Home');await wait(220);
    const box=await center(b),{x,y}=box,photos=sheet(name,box,rear?1.95:1.55);
    const initial=await state(b);
    const strokes=log.tests[name]=[];
    const seam=(180-offset-(datum-140))/280;
    const extra=rear?[seam-.007,seam-.002,seam+.002,seam+.007]:[];
    const travel=[0,.25,.5,.75,...extra,1];
    const sides=rear?[]:[-90,90].map(angle=>({
      t:[-2,-1,0,1,2].map(n=>(angle+n+140)/280),sheet:sheet('Master-'+(angle<0?'9h':'3h'),box,1.55)
    }));
    const pathUp=[...travel,...sides.flatMap(s=>s.t)].sort((a,b)=>a-b);
    await mouse.move(x,y);await mouse.down();
    for(const [i,t] of [...pathUp,...pathUp.slice(0,-1).reverse()].entries()){
      await mouse.move(x,y-250*t);await wait(18);
      const point=await state(b);
      strokes.push(point);
      const target=datum-140+280*t;
      assert(point.captured&&point.held,name+' lost capture');
      close(point.angle,target,.01,name+' rotation');
      close((point.pose-.5)*360,target,.01,name+' light pose');
      close(point.position,t*10,.001,name+' readout');
      close(point.x,initial.x,.08,name+' pivot X');close(point.y,initial.y,.08,name+' pivot Y');
      const u=((target+180+offset)/360%1+1)%1*64;
      const from=Math.floor(u),blend=u-from;
      const pair=point.cells;
      assert.equal(pair[0].cell,from,name+' first light sample');
      close(pair[0].weight,1-blend,.0001,name+' first light weight');
      assert.equal(pair[0].mode,'source-over');
      if(blend>.0001){
        assert.equal(pair[1].cell,(from+1)%64,name+' second light sample');
        assert.equal(pair[1].mode,'lighter');
        close(pair[1].weight,blend,.0001,name+' second light weight');
      }
      if(i<pathUp.length){
        if(travel.includes(t))await photos.add();
        for(const strip of sides)if(strip.t.includes(t))await strip.sheet.add();
      }
    }
    await mouse.up();await photos.save();
    for(const strip of sides)await strip.sheet.save();
    if(rear)for(const pair of [[63,0],[0,1]])
      assert(strokes.filter(s=>s.cells.map(c=>c.cell).join()===pair.join()).length>=4,'Missing seam pair '+pair);
    const last=await state(b);
    assert(!last.held&&!last.captured);
    const edits=await commands(initial.edits);
    assert(edits.length&&edits.every(c=>c.action==='control'&&c.key===name+'_CarvinV3M'));
    // Knobs edit continuously. Capture loss must end the live write even
    // if the mouse keeps moving before the OS sends its final pointerup.
    await mouse.move(x,y);await mouse.down();await mouse.move(x,y-50);
    assert((await state(b)).captured,name+' did not capture before interruption');
    await b.evaluate(e=>e.releasePointerCapture(window.cvProbe.ids.get(e)));
    await mouse.move(x,y-95);await mouse.up();await wait(190);
    const lost=log.tests[name+'-interrupted']=await state(b);
    assert(!lost.captured&&!lost.held,name+' stuck after capture loss');
    close(lost.position,2,.001,name+' continued changing after capture loss');
    await b.press('Home');await wait(200);
    // Rotation through the downwards bearing, dead centre, then Shift fine.
    const polar=async deg=>{
      const a=deg*Math.PI/180;
      await mouse.move(x+Math.sin(a)*box.w*.36,y-Math.cos(a)*box.w*.36);
    };
    await polar(135);await key.down('Control');await mouse.down();
    assert.equal(await b.getAttribute('data-circular'),'true');
    for(const a of [165,195,225])await polar(a);
    const midway=await state(b);close(midway.angle,datum-50,.05,name+' circular');
    await mouse.move(x,y);await polar(45);close((await state(b)).angle,midway.angle,.05,name+' centre jump');
    await key.down('Shift');for(const a of [15,-15,-45])await polar(a);
    await key.up('Shift');await mouse.up();await key.up('Control');await wait(190);
    const fine=await state(b);close(fine.angle,midway.angle-13.5,.06,name+' Shift');
    await key.press('ArrowRight');await wait(135);
    close((await state(b)).angle,fine.angle+2.8,.02,name+' keyboard');
    await mouse.wheel(0,100);await wait(145);
    close((await state(b)).angle,fine.angle,.02,name+' wheel');
    log.tests[name+'-circular']={midway,fine};
    await reverse(name,b);
  }

  async function lever(name,cancel='Escape',save=false){
    step(name+' capture, cancel and commit');
    const b=control(name),slide=name==='Power',mode=name.startsWith('MultiSwitch');
    const multi=slide||mode;
    await b.press('Home');await wait(190);
    const box=await center(b),{x}=box;
    const y=slide?(await state(b)).y:box.y;
    const span=slide?box.h*.64:Math.max(14,Math.min(29,box.h*.46));
    const photos=sheet(slide?'slide':mode?'mode':'rocker',slide?{...box,x:x+.35*box.h}:box,slide?1.8:1.7);
    const before=await state(b);
    assert.equal(before.pose,1);
    const trail=log.tests[name+'-preview']=[];
    await mouse.move(x,y);await mouse.down();
    for(const phase of [.23,.5,.75,1.2]){
      await mouse.move(x,y+span*phase);await wait(25);
      const current=await state(b);
      trail.push(current);
      assert(current.captured&&current.gripped,name+' lost preview');
      close(current.pose,Math.max(0,1-phase),.001,name+' direct preview');
      close(current.y,before.y+(slide?Math.min(1,phase)*span:0),.08,name+' vertical travel');
      close(current.x,before.x,.08,name+' horizontal drift');
      assert.equal(current.position,before.position,name+' changed before release');
      assert.equal(current.contact,before.contact,name+' switched contact while previewing');
      assert.equal(current.edits,before.edits,name+' sent a command during preview');
      if(save)await photos.add();
    }
    if(cancel==='Escape')await key.press('Escape');
    else {
      await b.evaluate((button,cancel)=>{
        const pointerId=window.cvProbe.ids.get(button);
        if(cancel==='lostpointercapture')button.releasePointerCapture(pointerId);
        else button.dispatchEvent(new PointerEvent('pointercancel',{pointerId,bubbles:true,isPrimary:true}));
      },cancel);
      await mouse.move(x,y+span*1.35);
    }
    await mouse.up();await wait(215);
    const cancelled=await state(b);
    assert(!cancelled.captured&&!cancelled.gripped);
    assert.equal(cancelled.position,before.position,name+' '+cancel+' latched');
    assert.equal(cancelled.pose,before.pose,name+' '+cancel+' failed to restore');
    assert.equal(cancelled.edits,before.edits,name+' '+cancel+' generated a command');
    if(save){await photos.add();await photos.save();}
    if(name==='.hp-rocker')return;
    const results=[];
    for(const sign of multi?[1,-1]:[1]){
      if(sign<0){await b.press('End');await wait(170);}
      const start=await state(b);
      const at=slide?start.y:y;
      await mouse.move(x,at);await mouse.down();
      await mouse.move(x,at+sign*span*(multi?.5:1.15),{steps:4});
      await mouse.up();await wait(165);
      const end=await state(b);
      const expected=multi?1:0;
      assert.equal(end.position,expected,name+' latched wrong stop');
      close(end.pose,multi?.5:0,.0001,name+' wrong angle after release');
      const edits=await commands(start.edits);
      const parameter=await b.getAttribute('data-parameter');
      assert.deepEqual(edits,[{action:'choice',key:parameter,value:expected}],name+' duplicate commit');
      results.push({sign,edits,end});
    }
    log.tests[name+'-commits']=results;
  }

  async function light(label,color,live=true){
    const snapshot=await face.evaluate(host=>{
      const passes={};
      for(const pass of ['cold','heat','blue','red']){
        const nodes=[...host.querySelectorAll('[data-valve] [data-pass='+pass+']')];
        passes[pass]=nodes.map(e=>Number(getComputedStyle(e).opacity));
      }
      const lamps=[...host.querySelectorAll('.hp-lamps > .hp-lens')].filter(e=>e.dataset.on==='true').map(e=>e.dataset.color);
      return {color:host.dataset.illumination,live:host.dataset.on==='true',passes,lamps};
    });
    log.tests[label]=snapshot;
    assert.equal(snapshot.live,live);
    if(live)assert.equal(snapshot.color,color);
    for(const [pass,values] of Object.entries(snapshot.passes)){
      const expected=Number(pass==='cold'||(live&&(pass==='heat'||pass===color)));
      assert.deepEqual(values,Array(8).fill(expected),label+' '+pass);
    }
    return snapshot;
  }

  async function channel(){
    step('CH 3 override and remembered SELECT');
    const override=control('.hp-override'),select=control('.hp-select');
    const verify=async (channel,armed,color)=>{
      await wait(155);
      const left=await state(override),right=await state(select);
      assert.equal(left.state,channel);assert.equal(right.state,channel);
      assert.equal(left.pose,Number(channel===2));assert.equal(right.pose,armed);
      const snapshot=await light('channel-'+channel+'-'+armed,'blue');
      assert.deepEqual(snapshot.lamps,['green',color]);
    };
    await override.press('End');await select.press('End');
    await verify(0,0,'blue');
    await override.press('Home');await verify(2,0,'amber');
    const first=(await state(select)).edits;
    await select.press('Home');await verify(2,1,'amber');
    assert.deepEqual(await commands(first),[],'Selector leaked through CH 3');
    await override.press('End');await verify(1,1,'red');
  }

  async function power(){
    step('Power contact and illumination');
    const b=control('.hp-rocker');
    log.powerIntervals=[];
    // Keep cold and repeated strokes separate. These intervals describe
    // the browser callbacks on this machine, not a physical refresh rate.
    for(let cycle=1;cycle<=3;cycle++)for(const on of [false,true]){
      const count=(await state(b)).edits;
      await start(b);await b.press(on?'Home':'End');await wait(620);
      const direction=on?'power-on':'power-off';
      const trace=log.tests[direction+'-'+cycle]=await finish(b);
      const maxMs=+Math.max(...trace.slice(1).map((v,i)=>v.ms-trace[i].ms)).toFixed(2);
      const timing={tag,direction,cycle,intervals:trace.length-1,maxMs};
      log.powerIntervals.push(timing);
      if(maxMs>50)report.warnings.push(timing);
      assert(trace.some(v=>v.pose>0&&v.pose<1),'Power skipped the stroke');
      for(const v of trace)assert.equal(v.contact,String(v.pose>=.5),'Contact changed away from midpoint');
      assert.deepEqual((await commands(count)).map(v=>[v.action,v.value]),[['bypass',!on]]);
      const snap=await light(on?'blue':'cold','blue',on);
      if(!on)assert.deepEqual(snap.lamps,[]);
      if(!zoom&&cycle===1)await page.screenshot({path:path.join(out,on?'front-blue.png':'front-off.png')});
    }
    console.log(tag,'longest power callback intervals (ms)',log.powerIntervals.map(t=>t.maxMs));
    await reverse('power',b);
    assert.equal((await state(b)).contact,'true','Interrupted rocker left power open');

    // Switching input devices while the same rocker is focused must not
    // leave the keyboard-only ring painted into the power switch.
    const hasRing=()=>b.evaluate(e=>getComputedStyle(e.querySelector('span'),'::after').content!=='none');
    await b.press('Home');await wait(180);
    assert(await hasRing(),'Keyboard user lost focus indication');
    for(const on of [false,true]){
      await b.click();await wait(495);
      assert.equal((await state(b)).contact,String(on));
      assert(!await hasRing(),'Power kept the keyboard ring after a pointer click');
    }
    await b.press('Home');await wait(100);
    assert(await hasRing(),'Power did not restore the keyboard ring');
  }

  async function push(name,initial,expected){
    step(name+' pressure and release');
    const b=control(name),box=await center(b),{x,y}=box;
    const before=await state(b);
    assert.equal(before.position,initial);
    const photos=sheet(name,{...box,x:x+.65*box.w},3.4);
    if(name==='BoostActive')await photos.add();
    await start(b);await mouse.move(x,y);await mouse.down();await wait(126);
    const bottom=await state(b);
    assert.equal(bottom.pose,1);assert.equal(bottom.edits,before.edits);
    assert.equal(bottom.position,initial);
    if(name==='BoostActive')await photos.add();
    await mouse.up();await wait(235);
    const after=await state(b);
    const trace=log.tests[name+'-press']=await finish(b);
    assert.equal(after.position,expected);
    assert.equal(after.pose,before.pose===0?.75:0);
    assert(trace.some(p=>p.pose>before.pose&&p.pose<1),name+' missed intermediate pressure');
    assert(trace.some(p=>p.pose>after.pose&&p.pose<1&&p.ms>100),name+' missed release');
    assert.deepEqual(await commands(before.edits),[{action:'choice',key:name+'_CarvinV3M',value:expected}]);
    if(name==='BoostActive'){await photos.add();await photos.save();}
  }

  async function reduced(){
    step('Reduced motion and idle');
    await page.emulateMedia({reducedMotion:'reduce'});
    const b=control('Boost');
    await b.press('Home');await wait(100);
    await start(b);await b.press('End');await wait(100);
    const trace=log.tests.reducedDial=await finish(b);
    assert.equal(trace.length,2,'Intermediate angle with reduced motion');
    close(trace.at(-1).pose,.5+230/360,.00001,'Boost reduced motion');
    const led=control('LedButton');
    await start(led);await led.press('End');await wait(120);
    const motion=log.tests.reducedButton=await finish(led);
    assert.equal(motion.length,2,'Reduced-motion key animation');
    const durations=await face.evaluate(e=>[...e.querySelectorAll('[data-pass=heat],[data-pass=blue],[data-pass=red],.hp-slide [data-layer=keycap]')]
      .map(e=>getComputedStyle(e).transitionDuration));
    log.tests.reducedTransition=[...new Set(durations)];
    if(durations.some(t=>parseFloat(t)!==0))report.errors.push(tag+' CSS transition under reduced motion '+log.tests.reducedTransition.join());
    await wait(440);await light('led-disabled','off');
    const idle=await page.evaluate(async()=>{
      const paints=window.cvProbe.paints;
      await new Promise(resolve=>setTimeout(resolve,240));
      return window.cvProbe.paints-paints;
    });
    log.tests.idle=idle;
    assert.equal(idle,0,'Continuous canvas repaints at rest');
    await page.emulateMedia({reducedMotion:'no-preference'});
  }

  page.setDefaultTimeout(7500);
  page.on('pageerror',e=>report.errors.push(e.message));
  page.on('requestfailed',q=>report.errors.push(q.url().slice(0,90)));
  await page.route(/^https?:/,r=>r.abort());
  await page.addInitScript(observe);
  await page.goto(pathToFileURL(source).href);
  await face.waitFor();
  if(zoom)await key.press('z');
  await ready('front');
  if(zoom)assert(log.front.width>report.views[0].front.width*1.55,'Zoom did not enlarge the artwork');
  await dial('Master');
  await lever('MultiSwitch3','Escape',true);
  await lever('MultiSwitch2','pointercancel');
  await lever('MultiSwitch1','lostpointercapture');
  await reverse('mode',control('MultiSwitch3'));
  for(const name of ['EqX1','EqX2','EqX3'])await lever(name);
  await lever('.hp-select','lostpointercapture');
  await lever('.hp-override');
  await channel();
  await lever('.hp-rocker','Escape',true);
  await power();
  await key.press('r');await ready('rear');
  await dial('Boost');
  await lever('Power','Escape',true);
  await push('LedColor',0,1);await light('red','red');
  if(!zoom)await page.screenshot({path:path.join(out,'rear-red.png')});
  await push('LedButton',1,0);await light('heat','off');
  await control('LedButton').press('Home');await wait(210);await light('red-again','red');
  await push('BoostActive',1,0);
  await reduced();
  await key.press('f');await ready('front');
  const front=await light('return-front','off');
  assert.deepEqual(front.lamps,['red'],'Boost or channel state lost on return');
  await key.press('r');await ready('rear');
  close((await state(control('Boost'))).angle,230,.001,'Boost lost on flip');
  assert.equal((await state(control('BoostActive'))).position,0);
  log.commands=await commands(0);
  step('done');
}

async function main(){
  const browser=await chromium.launch({channel:process.env.TC_BROWSER??'chrome',headless:true,
    args:['--disable-background-networking']});
  try{
    for(const zoom of [false,true]){
      const page=await browser.newPage({viewport:{width:1360,height:835},reducedMotion:'no-preference'});
      try{await exercise(page,zoom);}
      finally{await page.close();}
    }
  }finally{await browser.close();}
  assert.equal(hash(),report.sha256,'Preview changed during test');
  assert.deepEqual(report.errors,[]);
  if(report.warnings.length)console.warn('Power callback gaps over 50 ms',report.warnings);
  console.log('Carvin V3M stroke checks passed',report.sha256);
}
main().catch(e=>{report.failure=e.stack;console.error(e);process.exitCode=1;}).finally(()=>{
  fs.writeFileSync(path.join(out,'stroke.json'),JSON.stringify(report,null,2));
});
