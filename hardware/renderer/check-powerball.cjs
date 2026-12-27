// node hardware/renderer/check-powerball.cjs out/ENGL-Powerball-E645/ENGL-Powerball-E645.html ../QA/Powerball
// Exercise the offline ENGL Powerball E645 only. Use actual input and the browser clock,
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
const knobs=['Ch1Gain','Ch1Bass','Ch1Middle','Ch1TrebleClean','Ch1TrebleCrunch','Ch1CleanVolume',
  'Ch1CrunchVolume','Presence','DepthPunch','Ch2Gain','Ch2Bass','Ch2MidOpen','Ch2MidFocused',
  'Ch2Treble','Ch2LoLedVolume','Ch2HiLedVolume','Master'];
const pushes=['Bright','Bottom','LoLeadBottom','HiLeadBottom','OpenFocused','Channel','LoHiGain'];
const channels=['clean','crunch','lo-lead','hi-lead'];
const field=name=>name+'_GermanGain';
const fixture=require('../fixtures/powerball.json');
const near=(a,b,tol,why)=>assert(Math.abs(a-b)<=tol,why+' '+a+' vs '+b);
fs.mkdirSync(out,{recursive:true});

function observe(){
  const qa=window.powerballProbe={commands:[],paints:0,cells:new WeakMap(),ids:new WeakMap()};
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
  const qa=window.powerballProbe,id=qa.ids.get(button),canvas=button.querySelector('canvas');
  const root=button.closest('.hp-body'),dial=button.querySelector('.hp-dial');
  const b=canvas.getBoundingClientRect(),toggle=button.querySelector('.hp-toggle');
  return {
    x:b.x+b.width/2,y:b.y+b.height/2,pose:+canvas.dataset.pose,cells:qa.cells.get(canvas),
    angle:dial?parseFloat(canvas.parentNode.style.transform.slice(7)):undefined,
    offset:Number(dial?.dataset.lightOffset??0),
    position:+(button.dataset.position??button.getAttribute('aria-valuenow')),
    held:button.classList.contains('held'),depressed:button.classList.contains('depressed'),
    captured:id!==undefined&&button.hasPointerCapture(id),edits:qa.commands.length,
    contact:canvas.parentNode.dataset.contact,live:root.dataset.on==='true',
    moving:toggle?.dataset.moving,focus:document.activeElement===button
  };
}

function checkPart(name,point,anchor,pose){
  near(point.x,anchor.x,.08,name+' pivot X');
  near(point.y,anchor.y,.08,name+' pivot Y');
  near(point.pose,pose,.00001,name+' travel');
  // Check what drawImage submitted, independently of the reported pose.
  const [a,b]=point.cells;
  assert.equal(a.mode,'source-over',name);
  if(name==='POWER'){
    assert.equal(point.cells.length,1);
    assert.equal(a.cell,Math.round(pose*24),name+' rocker frame');
    assert.equal(a.alpha,1);
    return;
  }
  const dial=knobs.includes(name);
  const target=dial?(pose+point.offset/360+1)%1*64:pose*8;
  assert(point.cells.length<=2&&a.alpha>=0&&a.alpha<=1);
  if(b)assert(b.mode==='lighter'&&b.cell===(a.cell+1)%(dial?64:9)&&b.alpha>0,name+' adjacent lights');
  near(a.alpha+(b?.alpha??0),1,.00001,name+' weights');
  near(a.cell+(b?.alpha??0),target,.00005,name+' light frame');
}

// The white patch lies at 128–148 source units from the pivot on a 384-unit
// square. Measure its bearing in the screen capture, clear of the fixed scale.
async function mark(image,box,clip,angle,label){
  const {data,info}=await sharp(image).removeAlpha().raw().toBuffer({resolveWithObject:true});
  const rad=angle*Math.PI/180;
  let sx=0,sy=0,weight=0;
  for(let y=0;y<info.height;y++)for(let x=0;x<info.width;x++){
    const dx=x+.5+clip.x-box.x,dy=y+.5+clip.y-box.y;
    const along=(dx*Math.sin(rad)-dy*Math.cos(rad))*384/box.span;
    const across=(dx*Math.cos(rad)+dy*Math.sin(rad))*384/box.span;
    if(along<125||along>149||Math.abs(across)>12)continue;
    const i=3*(y*info.width+x);
    const w=Math.max(0,Math.min(data[i],data[i+1],data[i+2])-98);
    sx+=dx*w;sy+=dy*w;weight+=w;
  }
  assert(weight>35,label+' missing painted index at '+angle);
  const observed=Math.atan2(sx,-sy)*180/Math.PI;
  near(observed,angle,Math.max(1.9,245/box.span),label+' visible index');
  return {angle,observed,weight};
}

async function exercise(page,zoom){
  const tag=zoom?'zoom':'fit',log={tag,tests:{},lights:{}};
  report.views.push(log);
  const {mouse,keyboard:key}=page;
  const wait=ms=>page.waitForTimeout(ms);
  const face=page.locator('.proof-stage .hp-body[data-hardware-id="powerball"]');
  const control=name=>face.locator(name==='POWER'?'button[data-power]':'button[data-parameter="'+field(name)+'"]');
  const state=b=>b.evaluate(read);
  const edits=from=>page.evaluate(n=>window.powerballProbe.commands.slice(n),from);
  const step=name=>{log.step=name;console.log(tag,name);};
  const file=label=>path.join(out,tag+'-'+label+'.png');
  const scroll=b=>b.evaluate(e=>e.scrollIntoView({behavior:'instant',block:'center',inline:'center'}));
  async function center(b){
    await scroll(b);
    const {x,y,width:w,height:h}=await b.boundingBox();
    const box={x:x+w/2,y:y+h/2,w,h};
    const clear=await b.evaluate((e,{x,y,w,h})=>[[0,0],[.4,0],[-.4,0],[0,.4],[0,-.4]]
      .every(([u,v])=>document.elementFromPoint(x+w*u,y+h*v)?.closest('button')===e),box);
    assert(clear,'Hit area obstructed on '+await b.getAttribute('aria-label'));
    return box;
  }
  function sheet(name,box,factor){
    const side=Math.round(Math.max(box.w,box.h)*factor);
    const clip={x:Math.floor(box.x-side/2),y:Math.floor(box.y-side/2),width:side,height:side};
    const cells=[],marks=[];
    return {
      async add(angle){
        const input=await page.screenshot({clip});
        if(angle!==undefined)marks.push(await mark(input,box,clip,angle,name));
        cells.push({input,left:(side+3)*cells.length,top:0});
      },
      async save(){
        if(marks.length)log.tests[name+'-index']=marks;
        await sharp({create:{width:(side+3)*cells.length-3,height:side,channels:3,background:'#131619'}})
          .composite(cells).png().toFile(file(name));
      }
    };
  }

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
    const b=control(name);
    const original=await state(b);
    await b.press('Home');await wait(190);
    const box=await center(b),{x,y}=box;
    box.span=await b.locator('canvas').evaluate(c=>c.offsetWidth);
    const photos=sheet(name,box,2);
    const initial=await state(b),samples=log.tests[name]=[];
    assert.equal(initial.position,0);
    assert(initial.focus,name+' keyboard focus missing');
    const stops=[-146,-90,-45,0,45,90,146];
    // Walk both sides of the horizontal mark, the complete arc at most half a light cell per step,
    // and reverse without releasing the pointer at either mechanical stop.
    const extra=name==='Master'?Array.from({length:105},(_,i)=>-146+i*292/104):[];
    const sides=name==='Master'?[-90,90].map(a=>({
      angles:[-2,-1,0,1,2].map(n=>n+a),photos:sheet(name+(a===90?'-3h':'-9h'),box,2)
    })):[];
    const up=[...new Set([...stops,...extra,...sides.flatMap(s=>s.angles)])].sort((a,b)=>a-b);
    await mouse.move(x,y);await mouse.down();
    for(const [i,target] of [...up,...up.slice(0,-1).reverse()].entries()){
      const fraction=(target+146)/292;
      await mouse.move(x,y-250*fraction);await wait(18);
      const current=await state(b);
      samples.push(current);
      assert(current.captured&&current.held,name+' pointer capture');
      near(current.position,10*fraction,.001,name+' value');
      near(current.angle,target,.01,name+' shaft');
      near((current.pose-.5)*360,target,.01,name+' illumination');
      checkPart(name,current,initial,.5+target/360);
      if(i<up.length){
        if(stops.includes(target))await photos.add(target);
        for(const strip of sides)if(strip.angles.includes(target))await strip.photos.add(target);
      }
    }
    await mouse.up();await photos.save();
    for(const strip of sides)await strip.photos.save();
    const last=await state(b);
    assert(!last.held&&!last.captured,name+' mouse release');
    const actions=await edits(initial.edits);
    assert(actions.length&&actions.every(c=>c.action==='control'&&c.key===field(name)),name+' affected another control');
    near(last.position,0,.001,name+' stop');
    if(name==='Master'){
      // Capture loss stops a continuous edit at its last live value.
      await mouse.move(x,y);await mouse.down();await mouse.move(x,y-50);
      assert((await state(b)).captured);
      await b.evaluate(e=>e.releasePointerCapture(window.powerballProbe.ids.get(e)));
      await mouse.move(x,y-95);await mouse.up();await wait(185);
      const lost=log.tests.interrupted=await state(b);
      assert(!lost.captured&&!lost.held);
      near(lost.position,2,.001,'Edit after capture loss');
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
    const ix=knobs.indexOf(name),direction=ix===8||ix===16?-1:1;
    const neighbour=control(knobs[ix+direction]),adjacent=await state(neighbour);
    const from=(await state(b)).edits;
    await mouse.move(x+direction*box.w*.38,y);await mouse.down();
    await mouse.move(adjacent.x,y-25,{steps:4});
    const overlap=await state(b);
    assert(overlap.captured&&overlap.held,name+' lost edge capture');
    await mouse.up();await wait(80);
    near(overlap.position,1,.001,name+' edge drag');
    near((await state(neighbour)).position,adjacent.position,.00001,name+' moved neighbouring shaft');
    const edge=await edits(from);
    assert(edge.length&&edge.every(c=>c.action==='control'&&c.key===field(name)),name+' leaked at edge');
    log.tests[name+'-edge']={overlap,edge};
    await b.dblclick();await wait(190);
    const reset=await state(b);
    near(reset.position,original.position,.00001,name+' default value');
    near(reset.angle,original.angle,.002,name+' default angle');
  }

  async function push(name){
    step(name+' pressure and both latches');
    const b=control(name),box=await center(b),{x,y}=box;
    const initial=await state(b),photos=sheet(name,box,3.3);
    const trail=log.tests[name]=[];
    await mouse.move(x,y);await mouse.down();await wait(100);
    await mouse.move(x+box.w*1.1,y);await mouse.up();await wait(180);
    const cancelled=await state(b);
    assert(!cancelled.depressed&&cancelled.edits===initial.edits,name+' latched on leave');
    checkPart(name,cancelled,initial,.75*initial.position);
    await photos.add();
    for(const to of [1-initial.position,initial.position]){
      const before=await state(b);
      await start(b);await mouse.move(x,y);await mouse.down();await wait(135);
      const down=await state(b);
      assert(down.depressed&&down.edits===before.edits&&down.position===1-to,name+' premature commit');
      checkPart(name,down,before,1);
      const inward=await finish(b);
      assert(inward.some(p=>p.pose>before.pose&&p.pose<1),name+' missing downstroke');
      await photos.add();
      await start(b);await mouse.up();await wait(195);
      const outward=await finish(b),after=await state(b);
      assert(!after.depressed&&after.position===to,name+' latch');
      checkPart(name,after,before,.75*to);
      assert(outward.some(p=>p.pose>after.pose&&p.pose<1),name+' missing release');
      assert.deepEqual(await edits(before.edits),[{action:'choice',key:field(name),value:to}],name+' click');
      trail.push({before,down,after,inward,outward});
      await photos.add();
    }
    await photos.save();
    for(const [code,value] of [['Space',1-initial.position],['Enter',initial.position]]){
      const before=await state(b);
      await b.press(code);await wait(215);
      const after=await state(b);
      assert(after.focus&&after.position===value,name+' '+code);
      checkPart(name,after,before,value*.75);
      assert.deepEqual(await edits(before.edits),[{action:'choice',key:field(name),value}],name+' '+code);
    }
  }

  const lenses=face.locator('.hp-lamps > .hp-lens');
  const glass=face.locator('.hp-powerball-glass,.hp-powerball-spill');
  async function lights(label,channel,on){
    const lamps=await lenses.evaluateAll(nodes=>nodes.map(e=>({
      active:e.dataset.on==='true',color:e.dataset.color,
      glow:+getComputedStyle(e.querySelector('.hp-bloom')).opacity,
      core:+getComputedStyle(e.querySelector('[data-layer=filament]')).opacity
    })));
    const windows=await glass.evaluateAll(nodes=>nodes.map(e=>+getComputedStyle(e).opacity));
    const pipe=await face.locator('.hp-lightpipe').evaluate(e=>+getComputedStyle(e).opacity);
    log.lights[label]={lamps,windows,pipe};
    assert.equal(await face.getAttribute('data-on'),String(on),label);
    assert.deepEqual(lamps.slice(0,4).map(l=>l.color),['green','amber','red','red']);
    assert.equal(lamps.length,8,label+' four channel and four fault indicators');
    for(const [i,lamp] of lamps.entries()){
      const lit=on&&i===channel;
      assert.equal(lamp.active,lit,label+' indicator '+i);
      near(lamp.glow,+lit,.001,label+' bloom '+i);
      near(lamp.core,+lit,.001,label+' filament '+i);
    }
    assert(windows.length===2&&windows.every(v=>v===+on),label+' valve illumination');
    assert(on?pipe>.6:pipe<.01,label+' power lamp');
  }

  async function channelsTest(){
    step('Channel lamps and V1–V4');
    const ch=control('Channel'),gain=control('LoHiGain');
    const readings=[];
    for(const [i,label] of channels.entries()){
      await ch.press(i>=2?'Home':'End');
      await gain.press(i%2?'Home':'End');await wait(250);
      assert.equal((await state(ch)).position,i>>1);
      assert.equal((await state(gain)).position,i%2);
      await lights(label,i,true);
      await scroll(lenses.first());
      const rects=await lenses.evaluateAll(nodes=>nodes.map(e=>{
        const {x,y,width,height}=e.getBoundingClientRect();
        const cx=x+width/2,cy=y+height/2;
        return {x:cx,y:cy,r:width*.18,blocked:!!document.elementFromPoint(cx,cy)?.closest('button.hp-control')};
      }));
      assert(rects.every(r=>!r.blocked),label+' indicator on a control');
      // Check the visible lenses, including their compositing over the plate.
      const photo=await page.screenshot({path:file(label)});
      const pixels=await sharp(photo).removeAlpha().raw().toBuffer({resolveWithObject:true});
      const {width,height}=pixels.info;
      readings.push(rects.slice(0,4).map(({x,y,r})=>{
        assert(x-r>0&&x+r<width&&y-r>0&&y+r<height);
        const rgb=[0,0,0];let n=0;
        for(let v=Math.ceil(y-r);v<y+r;v++)for(let u=Math.ceil(x-r);u<x+r;u++){
          for(let c=0;c<3;c++)rgb[c]+=pixels.data[3*(width*v+u)+c];
          n++;
        }
        return rgb.map(c=>c/n);
      }));
    }
    log.rgb=readings;
    for(let i=0;i<4;i++){
      const [r,g,b]=readings[i][i],component=i===0?1:0;
      const dark=Math.max(...readings.filter((_,k)=>i!==k).map(row=>row[i][component]));
      assert(readings[i][i][component]>dark+25,channels[i]+' missing visible channel light');
      const correct=i===0?g>r+15&&g>b+15:i===1?Math.min(r,g)>b+25&&Math.abs(r-g)<60:r>g+25&&r>b+25;
      assert(correct,channels[i]+' lens colour '+[r,g,b]);
    }
  }

  async function power(){
    step('Power drag, cancellation and bypass');
    const b=control('POWER');
    const attempts=log.tests.powerPreview=[];
    for(const cancel of ['Escape','pointercancel','lostpointercapture']){
      const box=await center(b),{x,y}=box,span=Math.max(14,Math.min(29,box.h*.46));
      const photos=sheet('POWER',box,1.8),before=await state(b),trail=[];
      assert.equal(before.position,1);
      await mouse.move(x,y);await mouse.down();
      const poses=cancel==='Escape'?Array.from({length:25},(_,i)=>(24-i)/24):[.5,0];
      // Enter the drag before sampling the small physical displacements.
      await mouse.move(x,y+span*.5);
      for(const pose of poses){
        await mouse.move(x,y+(1-pose)*span);await wait(22);
        const point=await state(b);
        assert(point.captured&&point.moving==='true','POWER lost preview');
        assert.equal(point.position,1,'POWER changed before release');
        assert.equal(point.edits,before.edits,'POWER wrote during preview');
        assert.equal(point.contact,before.contact,'POWER changed contact during preview');
        checkPart('POWER',point,before,pose);trail.push(point);
        if(cancel==='Escape'&&Number.isInteger(4*pose))await photos.add();
      }
      await lights('preview-'+cancel,3,true);
      if(cancel==='Escape'){
        await photos.save();await key.press('Escape');
      }else{
        await b.evaluate((button,cancel)=>{
          const pointerId=window.powerballProbe.ids.get(button);
          if(cancel==='lostpointercapture')button.releasePointerCapture(pointerId);
          else button.dispatchEvent(new PointerEvent('pointercancel',{pointerId,bubbles:true,isPrimary:true}));
        },cancel);
        await mouse.move(x,y+span*1.35);
      }
      await mouse.up();await wait(220);
      const after=await state(b);
      assert(!after.captured&&after.moving==='false'&&after.position===1,'POWER stuck on '+cancel);
      checkPart('POWER',after,before,1);
      assert.equal(after.edits,before.edits,'POWER '+cancel+' sent a command');
      assert.equal(await page.locator('.equipment-viewport').getAttribute('data-magnified'),String(zoom));
      attempts.push({cancel,trail,after});
    }

    const crops=[];
    for(const mode of ['click','keyboard','drag'])for(const on of [false,true]){
      const label=mode+(on?'-on':'-off');
      const box=await center(b),{x,y}=box,before=await state(b);
      await start(b);
      if(mode==='click')await b.click();
      if(mode==='keyboard')await b.press(on?'ArrowUp':'ArrowDown');
      if(mode==='drag'){
        await mouse.move(x,y);await mouse.down();
        await mouse.move(x,y+(on?-1:1)*box.h*.75,{steps:6});
        assert.equal((await state(b)).edits,before.edits);
        await mouse.up();
      }
      await wait(565);
      const rows=log.tests[label]=await finish(b);
      assert(rows.some(p=>p.pose>0&&p.pose<1),label+' missing intermediate stroke');
      const maxMs=Math.max(...rows.slice(1).map((p,i)=>p.ms-rows[i].ms));
      if(mode!=='drag'&&maxMs>50)report.warnings.push({tag,label,maxMs});
      const after=await state(b);
      assert.equal(after.position,+on,label+' state');
      assert.equal(after.contact,String(on),label+' contact');
      if(mode!=='drag')for(const point of rows)
        assert.equal(point.contact,String(point.pose>=.5),label+' contact away from midpoint');
      checkPart('POWER',after,before,+on);
      assert.deepEqual(await edits(before.edits),[{action:'bypass',value:!on}],label+' duplicate or missing commit');
      await lights(label,3,on);
      if(mode==='click'){
        const suffix=on?'on':'off';
        await page.screenshot({path:file(suffix)});
        await scroll(glass.first());
        const panel=await face.boundingBox(),viewport=await page.locator('.equipment-viewport').boundingBox();
        const width=Math.floor(Math.min(panel.width*.86,viewport.width-16));
        const height=Math.floor(panel.height*.42);
        const clip={x:Math.floor(viewport.x+viewport.width/2-width/2),
          y:Math.floor(Math.max(viewport.y,panel.y+panel.height*.09)),width,height};
        const shot=await page.screenshot({clip,path:file('grille-'+suffix)});
        crops.push(await sharp(shot).removeAlpha().raw().toBuffer());
      }
    }
    const [cold,hot]=crops;
    let brighter=0;
    for(let i=0;i<hot.length;i+=3)if(hot[i]>cold[i]+10)brighter++;
    log.grillePixels=brighter;
    assert(brighter>50,'No visible valve light through the grille');
    await reverse('POWER',b);await wait(460);
    await lights('reversed',3,true);
  }

  async function reduced(){
    step('Reduced motion and idle');
    await page.emulateMedia({reducedMotion:'reduce'});
    for(const name of [...knobs,...pushes,'POWER']){
      const b=control(name);
      await b.press('Home');await wait(60);
      await start(b);await b.press('End');await wait(65);
      const trace=log.tests[name+'-reduced']=await finish(b);
      assert.equal(trace.length,2,name+' animated with reduced motion');
      near(trace.at(-1).pose,knobs.includes(name)?.5+146/360:0,.00001,name+' reduced motion');
    }
    const durations=await face.locator('.hp-bloom,[data-layer=filament],.hp-powerball-glass').evaluateAll(nodes=>
      nodes.map(e=>getComputedStyle(e).transitionDuration));
    assert(durations.every(t=>t.split(',').every(v=>parseFloat(v)===0)),'Reduced motion lamp '+durations);
    await lights('reduced',0,false);
    log.idle=await page.evaluate(async()=>{
      const paints=window.powerballProbe.paints;
      await new Promise(resolve=>setTimeout(resolve,300));
      return window.powerballProbe.paints-paints;
    });
    assert.equal(log.idle,0,'Continuous canvas repaints at rest');
  }

  page.setDefaultTimeout(7500);
  page.on('pageerror',e=>report.errors.push(e.message));
  page.on('requestfailed',q=>report.errors.push(q.url().slice(0,90)));
  await page.route(/^https?:/,r=>r.abort());
  await page.addInitScript(observe);
  await page.goto(pathToFileURL(source).href);
  await face.waitFor();
  if(zoom)await key.press('z');
  const buttons=face.locator('button.hp-control');
  async function ready(){
    await face.waitFor();
    await page.waitForFunction(()=>document.querySelectorAll('.hp-body canvas[data-painted=true]').length===25);
    await page.evaluate(()=>document.fonts.ready);await wait(475);
    assert.equal(await face.locator('[data-failed=true]').count(),0);
    assert.equal(await face.getAttribute('data-side'),'front');
    assert.equal(await page.locator('.equipment-viewport').getAttribute('data-magnified'),String(zoom));
  }
  await ready();
  assert.equal(await buttons.count(),25);
  assert.equal(await face.locator('.hp-dial[data-dial=power-spear] canvas[data-hardware=power-spear]').count(),17);
  assert.equal(await face.locator('button.hp-push').count(),7);
  assert.equal(await face.locator('button.hp-rocker[data-power]').count(),1);
  log.front=await face.boundingBox();
  if(zoom)assert(log.front.width>report.views[0].front.width*1.5,'Zoom did not enlarge the artwork');
  const inventory=()=>buttons.evaluateAll(list=>list.map(b=>({
    key:b.dataset.parameter||'POWER',value:+(b.dataset.position??b.getAttribute('aria-valuenow')),
    label:b.getAttribute('aria-label'),x:b.offsetLeft+b.offsetWidth/2,y:b.offsetTop+b.offsetHeight/2,
    type:b.matches('.hp-push')?'choice':b.matches('.hp-dial-hit')?'control':'power',disabled:b.disabled
  })));
  log.initial=await inventory();
  assert.deepEqual(log.initial.map(t=>t.key).sort(),[...knobs.map(field),...pushes.map(field),'POWER'].sort());
  for(const item of log.initial){
    assert(item.label&&!item.disabled,item.key+' label or availability');
    if(item.key==='POWER')continue;
    const source=fixture.fields.find(f=>f.key===item.key);
    assert.equal(item.type,source.kind,item.key);
    near(item.value,source.value,.00001,item.key+' default');
  }
  await page.screenshot({path:file('front')});
  await lights('initial',3,true);
  if(!zoom){
    await key.press('1');await face.waitFor({state:'detached'});await wait(290);
    await page.screenshot({path:file('legacy-front')});
    await key.press('2');await ready();
  }
  await channelsTest();
  await power();
  for(const name of pushes)await push(name);
  for(const name of knobs)await dial(name);
  assert.deepEqual(await inventory(),log.initial,'Controls did not return to their starting positions');
  step('Keyboard traversal');
  await buttons.first().focus();
  for(const sign of [1,-1])for(let i=1;i<25;i++){
    await key.press(sign>0?'Tab':'Shift+Tab');await wait(27);
    const pos=sign>0?i:24-i;
    assert(await buttons.nth(pos).evaluate(e=>{
      const r=e.getBoundingClientRect();
      return document.activeElement===e&&document.elementFromPoint(r.x+r.width/2,r.y+r.height/2)?.closest('button')===e;
    }),'Focus out of view on '+log.initial[pos].key);
  }
  await reduced();
  log.commands=await edits(0);
  // A remount must preserve edited channel, gain, bypass and every shaft.
  const modified=await inventory();
  await key.press('1');await face.waitFor({state:'detached'});
  await wait(270);await page.screenshot({path:file('legacy')});
  await key.press('2');await ready();
  assert.deepEqual(await inventory(),modified,'Edits lost switching artwork');
  await lights('return',0,false);
  assert.deepEqual(await edits(log.commands.length),[],'Unexpected edits on remount');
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
  if(report.warnings.length)console.warn('Callback gaps over 50 ms',report.warnings);
  console.log('ENGL Powerball E645 stroke checks passed',report.sha256);
}
main().catch(e=>{report.failure=e.stack;console.error(e);process.exitCode=1;}).finally(()=>{
  fs.writeFileSync(path.join(out,'stroke.json'),JSON.stringify(report,null,2));
});
