// node hardware/renderer/check-jet-stroke.cjs out/Jet-City-JCA100H/Jet-City-JCA100H.html ../QA/JcStroke
// Exercise the offline JCA100H only. Use actual input and the browser clock,
// inspect submitted atlas frames and keep stills of the production rendering.
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const {pathToFileURL}=require('node:url');
const {createHash}=require('node:crypto');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const source=path.resolve(process.argv[2]),out=path.resolve(process.argv[3]);
const hash=()=>createHash('sha256').update(fs.readFileSync(source)).digest('hex');
const report={source,sha256:hash(),views:[],errors:[],warnings:[]};
const knobs=['PreNormal','PreOverdrive','Bass','Middle','Treble','MasterNormal','MasterOverdrive','Presence'];
const near=(a,b,tol,why)=>assert(Math.abs(a-b)<=tol,why+' '+a+' vs '+b);
fs.mkdirSync(out,{recursive:true});

function observe(){
  const qa=window.jetProbe={commands:[],paints:0,cells:new WeakMap(),ids:new WeakMap()};
  addEventListener('studio-edit',({detail:{action,key,value}})=>{
    qa.commands.push(key===undefined?{action,value}:{action,key,value});
  });
  document.addEventListener('pointerdown',event=>{
    const button=event.target.closest('button.hp-control');
    if(button)qa.ids.set(button,event.pointerId);
  },true);
  const ctx=CanvasRenderingContext2D.prototype,clear=ctx.clearRect,draw=ctx.drawImage;
  ctx.clearRect=function(...args){
    if(this.canvas.dataset.hardware){qa.paints++;qa.cells.set(this.canvas,[]);}
    return clear.apply(this,args);
  };
  ctx.drawImage=function(...args){
    const tiles=qa.cells.get(this.canvas);
    if(tiles&&args.length===9){
      const [image,x,y,w,h]=args;
      tiles.push({cell:x/w+y/h*(image.naturalWidth/w),alpha:this.globalAlpha,mode:this.globalCompositeOperation});
    }
    return draw.apply(this,args);
  };
}

function read(button){
  const qa=window.jetProbe,id=qa.ids.get(button),canvas=button.querySelector('canvas');
  const root=button.closest('.hp-body'),dial=button.querySelector('.hp-dial');
  const lamp=root.querySelector('.hp-lens');
  const b=canvas.getBoundingClientRect();
  const focus=getComputedStyle(button.querySelector('.hp-shaft')||button,'::before');
  return {
    x:b.x+b.width/2,y:b.y+b.height/2,pose:+canvas.dataset.pose,cells:qa.cells.get(canvas),
    angle:dial?parseFloat(canvas.parentNode.style.transform.slice(7)):undefined,
    position:+(button.dataset.position??button.getAttribute('aria-valuenow')),
    held:button.classList.contains('held'),gripped:button.dataset.gripped==='true',
    captured:id!==undefined&&button.hasPointerCapture(id),edits:qa.commands.length,
    contact:canvas.parentNode.dataset.contact,live:root.dataset.on==='true',
    glow:+getComputedStyle(lamp.querySelector('.hp-bloom')).opacity,
    filament:+getComputedStyle(lamp.querySelector('[data-layer=filament]')).opacity,
    focus:document.activeElement===button,ring:focus.content!=='none'&&focus.outlineStyle==='solid'&&
      parseFloat(focus.outlineWidth)>=1&&focus.outlineColor==='rgb(255, 198, 123)'
  };
}

// A correctly reported angle is not enough. Find the real ivory stripe in
// the composited rendering, within the cap and clear of the fixed printing.
async function stripe(image,box,clip,angle,label){
  const {data,info}=await sharp(image).removeAlpha().raw().toBuffer({resolveWithObject:true});
  const rad=angle*Math.PI/180;
  let sx=0,sy=0,weight=0;
  for(let y=0;y<info.height;y++)for(let x=0;x<info.width;x++){
    const dx=x+.5+clip.x-box.x,dy=y+.5+clip.y-box.y;
    const r=Math.hypot(dx,dy)/box.w;
    if(r<.12||r>.40||dx*Math.sin(rad)-dy*Math.cos(rad)<.94*r*box.w)continue;
    const i=(y*info.width+x)*3;
    const w=Math.max(0,Math.min(data[i],data[i+1],data[i+2])-125);
    sx+=dx*w;sy+=dy*w;weight+=w;
  }
  assert(weight>60,label+' mark disappeared at '+angle);
  const observed=Math.atan2(sx,-sy)*180/Math.PI;
  near(observed,angle,Math.max(1.7,190/box.w),label+' visible index');
  return {angle,observed,weight};
}

async function exercise(page,zoom){
  const tag=zoom?'zoom':'fit',log={tag,tests:{},powerIntervals:[]};
  report.views.push(log);
  const {mouse,keyboard:key}=page;
  const wait=ms=>page.waitForTimeout(ms);
  const face=page.locator('.proof-stage .hp-body[data-hardware-id="jca100h"]');
  const control=name=>face.locator(name==='POWER'?'button[data-power]':'button[data-parameter="'+name+'_JCA100"]');
  const state=b=>b.evaluate(read);
  const edits=from=>page.evaluate(n=>window.jetProbe.commands.slice(n),from);
  const step=name=>{log.step=name;console.log(tag,name);};
  const center=async b=>{
    await b.evaluate(e=>e.scrollIntoView({behavior:'instant',block:'center',inline:'center'}));
    const {x,y,width:w,height:h}=await b.boundingBox();
    const box={x:x+w/2,y:y+h/2,w,h};
    // Test the centre and the usable approaches from all four sides.
    const clear=await b.evaluate((e,{x,y,w,h})=>[[0,0],[.4,0],[-.4,0],[0,.4],[0,-.4]]
      .every(([u,v])=>document.elementFromPoint(x+w*u,y+h*v)?.closest('button')===e),box);
    assert(clear,'Hit area obstructed on '+await b.getAttribute('aria-label'));
    return box;
  };
  const sheet=(label,box,lever=false)=>{
    const side=Math.round(Math.max(box.w,box.h)*(lever?1.15:1.62));
    // Include the legend beneath the skirt as well as the fixed scale.
    const height=lever?Math.round(box.h*1.66):side+Math.ceil(box.h*.26);
    const clip={x:Math.floor(box.x-side/2),y:Math.floor(box.y-(lever?height:side)/2),width:side,height};
    const cells=[],marks=[];
    return {
      async add(angle){
        const input=await page.screenshot({clip});
        if(angle!==undefined)marks.push(await stripe(input,box,clip,angle,label));
        cells.push({input,left:(side+3)*cells.length,top:0});
      },
      async save(){
        assert.equal(cells.length,5,label+' poses');
        if(marks.length)log.tests[label+'-index']=marks;
        await sharp({create:{width:(side+3)*5-3,height,channels:3,background:'#131619'}})
          .composite(cells).png().toFile(path.join(out,tag+'-'+label+'.png'));
      }
    };
  };

  // Observe the actual travel. To test a reversal, interrupt a real
  // intermediate pose before the next animation frame even on slow systems.
  const start=(b,reverse=false)=>b.evaluate((button,reverse)=>{
    const c=button.querySelector('canvas'),since=performance.now();
    const sample=()=>({ms:+(performance.now()-since).toFixed(2),pose:+c.dataset.pose,contact:c.parentNode.dataset.contact});
    const rows=[sample()];
    const watcher=new MutationObserver(()=>{
      const now=sample();rows.push(now);
      if(!reverse)return;
      const t=(now.pose-rows[0].pose)/(1-2*rows[0].pose);
      if(t>=.18&&t<.96){
        now.reverse=true;reverse=false;
        button.dispatchEvent(new KeyboardEvent('keydown',{key:'Home',bubbles:true,cancelable:true}));
      }
    });
    watcher.observe(c,{attributes:true,attributeFilter:['data-pose']});
    button.stopProbe=()=>{watcher.disconnect();return rows;};
  },reverse);
  const finish=b=>b.evaluate(e=>{const trace=e.stopProbe();delete e.stopProbe;return trace;});
  async function reverse(name,b){
    await b.press('Home');await wait(250);
    await start(b,true);await b.press('End');await wait(415);
    const rows=log.tests[name+'-reverse']=await finish(b);
    const pivot=rows.findIndex(s=>s.reverse);
    assert(pivot>0&&pivot<rows.length-1,'No intermediate reversal '+name);
    near(rows.at(-1).pose,rows[0].pose,.00001,name+' did not return');
    const travel=rows[pivot].pose-rows[0].pose;
    for(const point of rows){
      const t=(point.pose-rows[0].pose)/travel;
      assert(t>=-.00001&&t<=1.00001,name+' overshot on reverse');
    }
    if(knobs.includes(name))for(let i=pivot+1;i<rows.length;i++)
      assert((rows[i].pose-rows[i-1].pose)*travel<=.000001,name+' recoil');
  }

  async function dial(name){
    step(name+' indicator, axis and lighting');
    const b=control(name),offset=Number(await b.locator('.hp-dial').getAttribute('data-light-offset'));
    const original=await state(b);
    await b.press('Home');await wait(190);
    const box=await center(b),{x,y}=box,photos=sheet(name,box);
    const initial=await state(b),samples=log.tests[name]=[];
    assert.equal(initial.position,0);
    assert(initial.focus&&initial.ring,name+' keyboard focus missing');
    const stops=[-146,-73,0,73,146];
    // Walk both sides of the horizontal mark, the complete arc at most half a light cell per step,
    // and reverse without releasing the pointer at either mechanical stop.
    const extra=name==='MasterOverdrive'?Array.from({length:105},(_,i)=>-146+i*292/104):[];
    const sides=name==='MasterOverdrive'?[-90,90].map(a=>({
      angles:[-2,-1,0,1,2].map(n=>n+a),photos:sheet(name+(a===90?'-3h':'-9h'),box)
    })):[];
    const up=[...new Set([...stops,...extra,...sides.flatMap(s=>s.angles)])].sort((a,b)=>a-b);
    await mouse.move(x,y);await mouse.down();
    for(const [i,target] of [...up,...up.slice(0,-1).reverse()].entries()){
      const fraction=(target+146)/292;
      await mouse.move(x,y-250*fraction);await wait(18);
      const current=await state(b);
      samples.push(current);
      assert(current.captured&&current.held&&!current.ring,name+' pointer capture');
      near(current.position,9*fraction,.001,name+' value');
      near(current.angle,target,.01,name+' shaft');
      near((current.pose-.5)*360,target,.01,name+' illumination');
      near(current.x,initial.x,.08,name+' pivot X');near(current.y,initial.y,.08,name+' pivot Y');
      const u=(current.pose+offset/360)*64;
      // Either bracketing cell can round to an exact sample. Check the
      // weighted optical position and the interpolation mode independently.
      const [a,c]=current.cells;
      assert(a.mode==='source-over'&&a.alpha>=0&&a.alpha<=1);
      if(c)assert(c.mode==='lighter'&&c.cell===a.cell+1&&c.alpha>0);
      near(a.alpha+(c?.alpha??0),1,.00001,name+' light weights');
      near(a.cell+(c?.alpha??0),u,.00001,name+' wrong light samples');
      if(i<up.length){
        if(stops.includes(target))await photos.add(target);
        for(const strip of sides)if(strip.angles.includes(target))await strip.photos.add(target);
      }
    }
    await mouse.up();await photos.save();
    for(const strip of sides)await strip.photos.save();
    const last=await state(b);
    assert(!last.held&&!last.captured&&!last.ring,name+' mouse release');
    const actions=await edits(initial.edits);
    assert(actions.length&&actions.every(c=>c.action==='control'&&c.key===name+'_JCA100'),name+' affected another control');
    near(last.position,0,.001,name+' stop');
    if(name==='MasterOverdrive'){
      // Capture loss stops a continuous edit at its last live value.
      await mouse.move(x,y);await mouse.down();await mouse.move(x,y-50);
      assert((await state(b)).captured);
      await b.evaluate(e=>e.releasePointerCapture(window.jetProbe.ids.get(e)));
      await mouse.move(x,y-95);await mouse.up();await wait(185);
      const lost=log.tests.interrupted=await state(b);
      assert(!lost.captured&&!lost.held);
      near(lost.position,1.8,.001,'Edit after capture loss');
      await b.press('Home');await wait(190);
      const polar=async deg=>{
        const a=deg*Math.PI/180;
        await mouse.move(x+Math.sin(a)*box.w*.36,y-Math.cos(a)*box.w*.36);
      };
      await polar(135);await key.down('Control');await mouse.down();
      assert.equal(await b.getAttribute('data-circular'),'true');
      for(const a of [165,195,225])await polar(a);
      const mid=await state(b);near(mid.angle,-56,.06,'Circular drag');
      await mouse.move(x,y);await polar(45);near((await state(b)).angle,mid.angle,.06,'Centre jump');
      await key.down('Shift');for(const a of [15,-15,-45])await polar(a);
      await key.up('Shift');await mouse.up();await key.up('Control');await wait(190);
      const fine=await state(b);near(fine.angle,mid.angle-13.5,.07,'Fine rotation');
      await key.press('ArrowRight');await wait(135);
      near((await state(b)).angle,fine.angle+2.92,.02,'Keyboard step');
      await mouse.wheel(0,100);await wait(145);
      near((await state(b)).angle,fine.angle,.02,'Wheel step');
      await key.press('PageUp');await wait(165);
      near((await state(b)).angle,fine.angle+14.6,.02,'Page up step');
      await key.press('PageDown');await wait(165);
      near((await state(b)).angle,fine.angle,.02,'Page down step');
      log.tests.circular={mid,fine};
      await reverse(name,b);
    }
    // Take the edge of this knob, move over its neighbour, then release.
    // Only the original shaft must turn, even directly over a second axis.
    const ix=knobs.indexOf(name),direction=ix===knobs.length-1?-1:1;
    const neighbour=control(knobs[ix+direction]),adjacent=await state(neighbour);
    const from=(await state(b)).edits;
    await mouse.move(x+direction*box.w*.38,y);await mouse.down();
    await mouse.move(adjacent.x,y-25,{steps:4});
    const overlap=await state(b);
    assert(overlap.captured&&overlap.held,name+' lost edge capture');
    await mouse.up();await wait(80);
    near(overlap.position,.9,.001,name+' edge drag');
    near((await state(neighbour)).position,adjacent.position,.00001,name+' moved neighbouring shaft');
    const edge=await edits(from);
    assert(edge.length&&edge.every(c=>c.action==='control'&&c.key===name+'_JCA100'),name+' leaked at edge');
    log.tests[name+'-edge']={overlap,edge};
    await b.dblclick();await wait(190);
    const reset=await state(b);
    near(reset.position,original.position,.00001,name+' default value');
    near(reset.angle,original.angle,.002,name+' default angle');
    assert(!reset.ring,name+' pointer kept keyboard ring');
  }

  function lamp(point,on,why){
    assert.equal(point.live,on,why+' signal state');
    assert.equal(point.contact,String(on),why+' wrong contact');
    near(point.filament,Number(on),.001,why+' filament');
    near(point.glow,Number(on),.001,why+' glow');
  }
  async function power(){
    step('POWER contact, light and keyboard');
    const b=control('POWER');
    lamp(await state(b),true,'Initial');
    await center(b);
    const glass=face.locator('.hp-lens');
    const lens=await glass.boundingBox();
    assert(await glass.evaluate(e=>{
      const {x,y,width,height}=e.getBoundingClientRect();
      return !document.elementFromPoint(x+width/2,y+height/2)?.closest('button.hp-control');
    }),'Pilot overlaps a live button');
    const sample={x:Math.floor(lens.x+lens.width*.4),y:Math.floor(lens.y+lens.height*.4),
      width:Math.ceil(lens.width*.2),height:Math.ceil(lens.height*.2)};
    const pilot=log.tests.pilot=[];
    for(let cycle=1;cycle<=3;cycle++)for(const on of [false,true]){
      const before=await state(b);
      await start(b);await b.press(on?'Home':'End');await wait(495);
      const name='power-'+(on?'on':'off')+'-'+cycle;
      const trace=log.tests[name]=await finish(b);
      const gaps=trace.slice(1).map((v,i)=>+(v.ms-trace[i].ms).toFixed(2));
      const maxMs=Math.max(...gaps);
      // Separate time spent bringing the focused switch into view from a
      // stall while the light changes. Still flag the longest overall gap.
      const contact=trace.findIndex(v=>v.contact!==trace[0].contact);
      assert(contact>0,name+' did not change contact');
      const timing={tag,name,intervals:gaps.length,maxMs,firstMs:gaps[0],
        postContactMs:Math.max(0,...gaps.slice(contact))};
      log.powerIntervals.push(timing);
      if(maxMs>50)report.warnings.push(timing);
      assert(trace.some(v=>v.pose>0&&v.pose<1),name+' missed intermediate pose');
      for(const v of trace)assert.equal(v.contact,String(v.pose>=.5),name+' contact away from midpoint');
      const after=await state(b);
      lamp(after,on,name);
      assert.equal(after.position,Number(on));
      assert(after.focus&&after.ring,'Keyboard ring missing');
      assert.deepEqual(await edits(before.edits),[{action:'bypass',value:!on}]);
      if(cycle===1){
        const shot=await page.screenshot({path:path.join(out,tag+'-'+(on?'on':'off')+'.png')});
        const crop=await sharp(shot).extract({left:sample.x,top:sample.y,width:sample.width,height:sample.height})
          .removeAlpha().png().toBuffer();
        const {channels}=await sharp(crop).stats();
        pilot.push(channels.map(c=>c.mean));
      }
    }
    assert(pilot[0][2]>pilot[0][0]+10,'Cold pilot lost its blue glass');
    assert(pilot[1][2]>pilot[0][2]+60&&pilot[1][1]>pilot[0][1]+30,'No visible light through pilot');
    console.log(tag,'longest power callback intervals (ms)',log.powerIntervals.map(t=>t.maxMs));
  }

  async function lever(name){
    step(name+' pressure, capture loss and stops');
    const mains=name==='POWER',b=control(name),before=await state(b);
    const top=mains?1:0,spanOf=box=>Math.max(14,Math.min(29,box.h*.46));
    const actuate=async (action,to,byKey)=>{
      const start=await state(b);
      await action();await wait(mains?450:182);
      const end=await state(b);
      assert.equal(end.position,to,name+' wrong state');
      assert.equal(end.pose,mains?to:1-to,name+' shaft direction');
      if(mains)lamp(end,!!to,name);
      if(byKey!==undefined)assert(end.focus&&end.ring===byKey,name+' wrong focus ring');
      const command=mains?{action:'bypass',value:!to}:{action:'choice',key:'OverdriveNormal_JCA100',value:to};
      assert.deepEqual(await edits(start.edits),[command],name+' duplicate commit or neighbour changed');
      return end;
    };
    await b.press('Home');await wait(mains?450:182);
    const box=await center(b),{x,y}=box,span=spanOf(box);
    const photos=sheet(name,box,true);
    const attempts=log.tests[name+'-preview']=[];
    for(const cancel of ['Escape','pointercancel','lostpointercapture']){
      const point=await state(b);
      assert.equal(point.position,top);
      const trail=[];
      attempts.push({cancel,point,trail});
      await mouse.move(x,y);await mouse.down();
      if(cancel==='Escape')await photos.add();
      // Start well outside the drag dead zone, then traverse every atlas
      // cell on the way back while the captured pointer is still held.
      const phases=cancel==='Escape'?[.25,.5,.75,1,...Array.from({length:24},(_,i)=>(23-i)/24),1.2]:[.5,1.2];
      for(const [i,t] of phases.entries()){
        await mouse.move(x,y+span*t);await wait(18);
        const current=await state(b);
        trail.push(current);
        assert(current.captured&&current.gripped&&!current.ring,name+' lost preview');
        const pose=Math.max(0,1-t);
        near(current.pose,pose,.001,name+' direct preview');
        assert.equal(current.cells.length,1);
        assert.equal(current.cells[0].cell,Math.round(pose*24),name+' doubled or wrong lever image');
        near(current.x,point.x,.08,name+' shaft drift X');near(current.y,point.y,.08,name+' shaft drift Y');
        assert.equal(current.position,point.position,name+' changed before release');
        assert.equal(current.edits,point.edits,name+' edit while previewing');
        if(mains)lamp(current,!!top,name+' preview');
        if(cancel==='Escape'&&i<4)await photos.add();
      }
      if(cancel==='Escape'){
        await photos.save();
        await key.press('Escape');
      }else{
        await b.evaluate((button,cancel)=>{
          const pointerId=window.jetProbe.ids.get(button);
          if(cancel==='lostpointercapture')button.releasePointerCapture(pointerId);
          else button.dispatchEvent(new PointerEvent('pointercancel',{pointerId,bubbles:true,isPrimary:true}));
        },cancel);
        await mouse.move(x,y+span*1.35);
      }
      await mouse.up();await wait(195);
      const after=await state(b);
      assert(!after.captured&&!after.gripped,name+' stuck');
      assert.equal(after.position,point.position,name+' '+cancel+' latched');
      assert.equal(after.pose,point.pose,name+' '+cancel+' did not restore');
      assert.equal(after.edits,point.edits,name+' '+cancel+' sent a command');
      if(cancel==='Escape'){
        assert(after.ring&&after.focus,name+' focus lost on Escape');
        assert.equal(await page.locator('.equipment-viewport').getAttribute('data-magnified'),String(zoom));
        for(const to of [1-top,top])await actuate(()=>b.click(),to,false);
      }
    }
    const commits=log.tests[name+'-commits']=[];
    for(const sign of [1,-1]){
      const result=await actuate(async()=>{
        const prior=await state(b);
        await mouse.move(x,y);await mouse.down();
        await mouse.move(x,y+sign*span*1.2,{steps:5});
        assert.equal((await state(b)).edits,prior.edits,name+' leaked an early command');
        await mouse.up();
      },sign>0?1-top:top,false);
      commits.push(result);
    }
    for(const [code,to] of [['ArrowDown',1-top],['ArrowUp',top],['Space',1-top],['Enter',top]])
      await actuate(()=>b.press(code),to,true);
    await reverse(name,b);
    await b.press(before.position===top?'Home':'End');await wait(mains?450:165);
    const restored=await state(b);
    assert.equal(restored.position,before.position);
    if(mains)lamp(restored,!!before.position,'Restored power');
  }

  async function reduced(){
    step('Reduced motion and idle');
    await page.emulateMedia({reducedMotion:'reduce'});
    for(const name of [...knobs,'OverdriveNormal','POWER']){
      const b=control(name);
      await b.press('Home');await wait(80);
      await start(b);await b.press('End');await wait(80);
      const trace=log.tests[name+'-reduced']=await finish(b);
      assert.equal(trace.length,2,name+' animated with reduced motion');
      near(trace.at(-1).pose,knobs.includes(name)?.5+146/360:0,.00001,name+' reduced motion');
    }
    const durations=await face.locator('.hp-bloom,[data-layer=filament]').evaluateAll(nodes=>
      nodes.map(e=>getComputedStyle(e).transitionDuration));
    assert(durations.length>=2&&durations.every(t=>t.split(',').every(v=>parseFloat(v)===0)),'Reduced motion lamp '+durations);
    lamp(await state(control('POWER')),false,'Reduced motion');
    const idle=await page.evaluate(async()=>{
      const paints=window.jetProbe.paints;
      await new Promise(resolve=>setTimeout(resolve,300));
      return window.jetProbe.paints-paints;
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
  await page.waitForFunction(()=>document.querySelectorAll('.hp-body canvas[data-painted=true]').length===10);
  await page.evaluate(()=>document.fonts.ready);await wait(430);
  assert.equal(await face.locator('button.hp-control').count(),10);
  assert.equal(await face.locator('canvas[data-hardware=jet]').count(),8);
  assert.equal(await control('OverdriveNormal').locator('canvas[data-hardware=jet-input]').count(),1);
  assert.equal(await control('POWER').locator('canvas[data-hardware=jet-toggle]').count(),1);
  assert.equal(await face.locator('.hp-lens').count(),1);
  assert.equal(await face.locator('.hp-lens').getAttribute('data-color'),'blue');
  assert.equal(await face.locator('[data-failed=true]').count(),0);
  assert.equal(await face.getAttribute('data-side'),'front');
  assert.equal(await page.locator('.equipment-viewport').getAttribute('data-magnified'),String(zoom));
  log.front=await face.boundingBox();
  if(zoom)assert(log.front.width>report.views[0].front.width*1.5,'Zoom did not enlarge the artwork');
  const buttons=face.locator('button.hp-control');
  log.initial=await buttons.evaluateAll(list=>list.map(b=>({
    key:b.dataset.parameter||'POWER',value:+(b.dataset.position??b.getAttribute('aria-valuenow')),
    label:b.getAttribute('aria-label'),x:b.offsetLeft+b.offsetWidth/2,y:b.offsetTop+b.offsetHeight/2
  })));
  const order=log.initial.filter(t=>knobs.includes(t.key.split('_')[0])).sort((a,b)=>a.x-b.x);
  assert.deepEqual(order.map(t=>t.key),knobs.map(k=>k+'_JCA100'));
  await power();
  await lever('POWER');await lever('OverdriveNormal');
  for(const name of knobs)await dial(name);
  step('Keyboard traversal');
  await buttons.first().focus();
  for(const step of [1,-1])for(let i=1;i<10;i++){
    await key.press(step>0?'Tab':'Shift+Tab');await wait(32);
    const pos=step>0?i:9-i;
    const point=await state(buttons.nth(pos));
    assert(point.focus&&point.ring,'Keyboard traversal lost '+log.initial[pos].key);
    assert(await buttons.nth(pos).evaluate(e=>{
      const r=e.getBoundingClientRect();
      return document.elementFromPoint(r.x+r.width/2,r.y+r.height/2)?.closest('button')===e;
    }),'Focus out of view on '+log.initial[pos].key);
  }
  await reduced();
  log.commands=await edits(0);
  step('done');
}

async function main(){
  const browser=await chromium.launch({channel:process.env.TC_BROWSER??'chrome',headless:true,
    args:['--disable-background-networking']});
  try{
    for(const zoom of [false,true]){
      const page=await browser.newPage({viewport:{width:1360,height:835},reducedMotion:'no-preference'});
      try{await exercise(page,zoom);}
      catch(error){await page.screenshot({path:path.join(out,'failure.png')});throw error;}
      finally{await page.close();}
    }
  }finally{await browser.close();}
  assert.equal(hash(),report.sha256,'Preview changed during test');
  assert.deepEqual(report.errors,[]);
  if(report.warnings.length)console.warn('Power callback gaps over 50 ms',report.warnings);
  console.log('Jet City JCA100H stroke checks passed',report.sha256);
}
main().catch(e=>{report.failure=e.stack;console.error(e);process.exitCode=1;}).finally(()=>{
  fs.writeFileSync(path.join(out,'stroke.json'),JSON.stringify(report,null,2));
});
