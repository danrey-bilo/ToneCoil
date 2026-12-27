// node hardware/renderer/check-vh4.cjs out/Diezel-VH4/Diezel-VH4.html ../QA/VhControls1
// Exercise the offline Diezel VH4 only. Use actual input and the browser clock,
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
const fixture=require('../fixtures/vh4.json');
const names=require('../controls.json')['vh4/front'];
const channels=['Ch1','Ch2','Ch3','Ch4'];
const tone=['Gain','Volume','Treble','Mid','Bass'];
const knobs=[...channels.flatMap(ch=>tone.map(t=>ch+t)),'Volume','Presence','Deep'];
const levers=channels.map(ch=>ch+'Bright');
const field=name=>(channels.includes(name)?'ChannelSwitch':name)+'_Diezel';
const initialChannel=fixture.fields.find(f=>f.key===field('Ch1')).value;
const near=(a,b,tol,why)=>assert(Math.abs(a-b)<=tol,why+' '+a+' vs '+b);
fs.mkdirSync(out,{recursive:true});

// Independent drawing coordinates. The signed 0.9.4 panel has a different layout.
const width=1600,height=760;
const anchors={Volume:[1252,483,41.5],Presence:[1146,555,41.5],Deep:[1040,627,41.5],POWER:[1410,484,57,46]};
channels.forEach((ch,n)=>{
  anchors[ch]=[452+181*n,450,27];
  anchors[ch+'Bright']=[352+181*n,449,31,42];
  tone.forEach((t,j)=>{anchors[ch+t]=[402+181*n-51*j,483+36*j,41.5];});
});
const hardware={dial:'vh-dial',lever:'v3-toggle',channel:'key-glass',rocker:'v3-power'};
const choice=(name,value)=>({action:'choice',key:field(name),value});
const write=(name,value)=>({action:'control',key:field(name),value});

function observe(){
  const qa=window.vh4Probe={commands:[],paints:0,cells:new WeakMap(),ids:new WeakMap()};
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
  const qa=window.vh4Probe,id=qa.ids.get(button),canvas=button.querySelector('canvas');
  const root=button.closest('.hp-body'),dial=button.querySelector('.hp-dial');
  const b=canvas.getBoundingClientRect(),toggle=button.querySelector('.hp-toggle');
  return {
    x:b.x+b.width/2,y:b.y+b.height/2,pose:+canvas.dataset.pose,cells:qa.cells.get(canvas),
    angle:dial?parseFloat(canvas.parentNode.style.transform.slice(7)):undefined,
    offset:Number(dial?.dataset.lightOffset??0),
    source:button.dataset.state===undefined?undefined:+button.dataset.state,position:+(button.dataset.position??button.getAttribute('aria-valuenow')),
    held:button.classList.contains('held'),depressed:button.classList.contains('depressed'),
    captured:id!==undefined&&button.hasPointerCapture(id),edits:qa.commands.length,
    contact:canvas.parentNode.dataset.contact,live:root.dataset.on==='true',
    moving:toggle?toggle.dataset.moving==='true':button.dataset.gripped==='true',focus:document.activeElement===button
  };
}

function checkPart(name,point,anchor,pose){
  near(point.x,anchor.x,.08,name+' pivot X');
  near(point.y,anchor.y,.08,name+' pivot Y');
  near(point.pose,pose,.00001,name+' travel');
  // Check what drawImage submitted, independently of the reported pose.
  const [a,b]=point.cells;
  assert.equal(a.mode,'source-over',name);
  if(name==='POWER'||levers.includes(name)){
    assert.equal(point.cells.length,1);
    assert.equal(a.cell,Math.round(pose*24),name+' switch frame');
    assert.equal(a.alpha,1);
    return;
  }
  const dial=knobs.includes(name);
  const target=dial?(pose+point.offset/360+1)%1*64:pose*8;
  assert(point.cells.length<=2&&a.alpha>=0&&a.alpha<=1);
  if(b)assert(b.mode==='lighter'&&b.cell===(a.cell+1)%(dial?64:9)&&b.alpha>0,name+' adjacent lights');
  near(a.alpha+(b?.alpha??0),1,.00001,name+' weights');
  const error=Math.abs(a.cell+(b?.alpha??0)-target);
  assert((dial?Math.min(error,Math.abs(error-64)):error)<.00008,name+' light frame '+target);
}

// The shaft is at (192,192), the projected face centre at (192,169.68).
// Sample the flat part of the 11.6-unit insert, clear of its wrapped edge.
async function measureIndex(image,box,clip,target,name){
  const {data,info}=await sharp(image).removeAlpha().raw().toBuffer({resolveWithObject:true});
  const scale=box.span/384,theta=target*Math.PI/180;
  const cos=Math.cos(theta),sin=Math.sin(theta);
  const offset=box.offset*Math.PI/180;
  const originX=box.x-22.32*scale*Math.sin(offset),originY=box.y-22.32*scale*Math.cos(offset);
  let u=0,v=0,mass=0,peak=0;
  for(let y=0;y<info.height;y++)for(let x=0;x<info.width;x++){
    const dx=(clip.x+x+.5-originX)/scale,dy=(clip.y+y+.5-originY)/scale;
    const r=Math.hypot(dx,dy);
    if(r<66||r>82||dx*sin-dy*cos<0||Math.abs(dx*cos+dy*sin)>16)continue;
    const i=3*(y*info.width+x);
    const value=Math.min(data[i],data[i+1],data[i+2]);
    peak=Math.max(peak,value);
    const weight=Math.max(0,value-72)**2;
    u+=weight*dx;v+=weight*dy;mass+=weight;
  }
  assert(peak>88&&mass>0,name+' missing white index at '+target+'° (peak '+peak+')');
  const observed=Math.atan2(u,-v)*180/Math.PI;
  near(observed,target,Math.max(3,325/box.span),name+' visible index');
  return {target,observed,peak};
}

// Measure changes after restoring a view in the same viewport and scroll
// position. Keep the affected rectangle so a displaced legend can be found.
async function compareCrop(reference,current){
  const a=await sharp(reference).removeAlpha().raw().toBuffer({resolveWithObject:true});
  const b=await sharp(current).removeAlpha().raw().toBuffer({resolveWithObject:true});
  const {width:w,height:h}=a.info;
  assert.equal(w,b.info.width);
  assert.equal(h,b.info.height);
  let changed=0,peak=0,left=w,top=h,right=0,bottom=0;
  for(let y=0;y<h;y++)for(let x=0;x<w;x++){
    const k=3*(y*w+x);
    const delta=Math.max(Math.abs(a.data[k]-b.data[k]),Math.abs(a.data[k+1]-b.data[k+1]),Math.abs(a.data[k+2]-b.data[k+2]));
    peak=Math.max(peak,delta);
    if(delta<=8)continue;
    changed++;
    left=Math.min(left,x);top=Math.min(top,y);right=Math.max(right,x);bottom=Math.max(bottom,y);
  }
  return {changed,peak,bounds:changed?[left,top,right,bottom]:null,fraction:changed/(w*h)};
}

async function exercise(page,zoom){
  const tag=zoom?'zoom':'fit',log={tag,tests:{},lights:{}};
  report.views.push(log);
  const {mouse,keyboard:key}=page;
  const wait=ms=>page.waitForTimeout(ms);
  const face=page.locator('.proof-stage .hp-body[data-hardware-id="vh4"]');
  const buttons=face.locator('button.hp-control');
  const pane=page.locator('.equipment-viewport');
  const control=name=>face.locator(name==='POWER'?'button[data-power]':
    'button[data-parameter="'+field(name)+'"]'+(channels.includes(name)?'[data-option="'+channels.indexOf(name)+'"]':''));
  const commands=()=>page.evaluate(()=>window.vh4Probe.commands.length);
  const state=b=>b.evaluate(read);
  const edits=from=>page.evaluate(n=>window.vh4Probe.commands.slice(n),from);
  const step=name=>{log.step=name;console.log(tag,name);};
  const file=label=>path.join(out,tag+'-'+label+'.png');
  const scroll=b=>b.evaluate(e=>e.scrollIntoView({behavior:'instant',block:'center',inline:'center'}));
  async function center(b){
    await scroll(b);
    const {x,y,width:w,height:h}=await b.boundingBox();
    const box={x:x+w/2,y:y+h/2,w,h};
    const obstruction=await b.evaluate((e,{x,y,w,h})=>{
      const offsets=Array.from({length:24},(_,i)=>i*Math.PI/12);
      for(const r of [0,.28,.435])for(const a of offsets){
        const px=x+w*r*Math.cos(a),py=y+h*r*Math.sin(a);
        const hit=document.elementFromPoint(px,py)?.closest('button');
        if(hit!==e)return {px,py,hit:hit?.getAttribute('aria-label')};
      }
    },box);
    assert(!obstruction,'Hit area obstructed on '+await b.getAttribute('aria-label')+' '+JSON.stringify(obstruction));
    return box;
  }
  function sheet(name,box,factor){
    const side=Math.round(Math.max(box.w,box.h)*factor);
    const clip={x:Math.floor(box.x-side/2),y:Math.floor(box.y-side/2),width:side,height:side};
    const cells=[];
    return {
      async add(angle){
        const input=await page.screenshot({clip});
        if(angle!==undefined){
          try{(log.tests[name+'-index']??=[]).push(await measureIndex(input,box,clip,angle,name));}
          catch(error){fs.writeFileSync(file(name+'-index-failure'),input);throw error;}
        }
        cells.push({input,left:(side+3)*cells.length,top:0});
      },
      async save(){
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
    box.offset=original.offset;
    box.span=await b.locator('canvas').evaluate(c=>parseFloat(getComputedStyle(c).width));
    const photos=sheet(name,box,2);
    const initial=await state(b),samples=log.tests[name]=[];
    assert.equal(initial.position,0);
    assert(initial.focus,name+' keyboard focus missing');
    // Compare the raw texture in the shaft's own coordinates. Fixed highlights
    // baked into a spinning image would give identical pixels at these poses.
    const texture=()=>b.locator('canvas').evaluate(c=>c.toDataURL());
    const raw=await texture();
    const stops=[-135,-90,-67.5,-45,0,45,67.5,90,135];
    // Walk both sides of the horizontal mark, the complete arc at most half a light cell per step,
    // and reverse without releasing the pointer at either mechanical stop.
    const extra=name==='Volume'?Array.from({length:97},(_,i)=>-135+i*270/96):[];
    const sides=name==='Volume'?[-90,0,90].map(a=>({
      angles:[-2,-1,0,1,2].map(n=>n+a),photos:sheet(name+(a===90?'-3h':a===0?'-12h':'-9h'),box,2)
    })):[];
    const up=[...new Set([...stops,...extra,...sides.flatMap(s=>s.angles)])].sort((a,b)=>a-b);
    await mouse.move(x,y);await mouse.down();
    for(const [i,target] of [...up,...up.slice(0,-1).reverse()].entries()){
      const fraction=(target+135)/270;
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
        if(target===0||target===135)assert(raw!==await texture(),name+' unchanging light');
        for(const strip of sides)if(strip.angles.includes(target))await strip.photos.add(target);
      }
    }
    await photos.add(-135);await mouse.up();await photos.save();
    for(const strip of sides)await strip.photos.save();
    const last=await state(b);
    assert(!last.held&&!last.captured,name+' mouse release');
    const actions=await edits(initial.edits);
    assert(actions.length&&actions.every(c=>c.action==='control'&&c.key===field(name)),name+' affected another control');
    near(last.position,0,.001,name+' stop');
    near(actions.at(-1).value,0,.001,name+' last command');
    near(Math.max(...actions.map(a=>a.value)),10,.001,name+' maximum command');
    if(name==='Volume'){
      // Capture loss stops a continuous edit at its last live value.
      await mouse.move(x,y);await mouse.down();await mouse.move(x,y-50);
      assert((await state(b)).captured);
      await b.evaluate(e=>e.releasePointerCapture(window.vh4Probe.ids.get(e)));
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
      const mid=await state(b);near(mid.angle,-45,.06,'Circular drag');
      await mouse.move(x,y);await polar(45);near((await state(b)).angle,mid.angle,.06,'Centre jump');
      await key.down('Shift');for(const a of [15,-15,-45])await polar(a);
      await key.up('Shift');await mouse.up();await key.up('Control');await wait(190);
      const fine=await state(b);near(fine.angle,mid.angle-13.5,.07,'Fine rotation');
      await key.press('ArrowRight');await wait(135);
      near((await state(b)).angle,fine.angle+2.7,.02,'Keyboard step');
      await mouse.wheel(0,100);await wait(145);
      near((await state(b)).angle,fine.angle,.02,'Wheel step');
      await key.press('PageUp');await wait(165);
      near((await state(b)).angle,fine.angle+13.5,.02,'Page up step');
      await key.press('PageDown');await wait(165);
      near((await state(b)).angle,fine.angle,.02,'Page down step');
      log.tests.circular={mid,fine};
      for(const code of ['Enter','Space']){
        await b.press('Home');await wait(195);
        await b.press('Shift+ArrowUp');await wait(95);
        near((await state(b)).position,.01,.0001,name+' keyboard fine step');
        const from=await commands();
        await b.press(code);await wait(190);
        assert.deepEqual(await edits(from),[write(name,null)],name+' '+code+' reset');
        near((await state(b)).position,original.position,.00001,name+' '+code+' reset value');
      }
      await reverse(name,b);
    }
    // Take the edge of this knob, move over its neighbour, then release.
    // Only the original shaft must turn, even directly over a second axis.
    const [cx,cy]=anchors[name];
    const distance=k=>Math.hypot(anchors[k][0]-cx,anchors[k][1]-cy);
    const nearest=knobs.filter(k=>anchors[k][1]!==cy).sort((a,b)=>distance(a)-distance(b))[0];
    const neighbour=control(nearest),adjacent=await state(neighbour);
    const direction=Math.sign(adjacent.x-x);
    const dy=adjacent.y-y;
    await b.press(dy>0?'End':'Home');await wait(190);
    const from=(await state(b)).edits;
    await mouse.move(x+direction*box.w*.38,y);await mouse.down();
    await mouse.move(adjacent.x,adjacent.y,{steps:4});
    const overlap=await state(b);
    assert(overlap.captured&&overlap.held,name+' lost edge capture');
    await mouse.up();await wait(80);
    near(overlap.position,(dy>0?10:0)-dy/25,.001,name+' edge drag');
    near((await state(neighbour)).position,adjacent.position,.00001,name+' moved neighbouring shaft');
    const edge=await edits(from);
    assert(edge.length&&edge.every(c=>c.action==='control'&&c.key===field(name)),name+' leaked at edge');
    log.tests[name+'-edge']={nearest,overlap,edge};
    const resetFrom=await commands();
    await b.dblclick();await wait(190);
    const reset=await state(b);
    assert.deepEqual(await edits(resetFrom),[write(name,null)],name+' double click reset');
    near(reset.position,original.position,.00001,name+' default value');
    near(reset.angle,original.angle,.002,name+' default angle');
  }

  const lamps=face.locator('.hp-channel .hp-lens');
  async function lights(label,channel,on=true){
    const lenses=await lamps.evaluateAll(list=>list.map(e=>{
      const b=e.closest('button');
      return {id:+b.dataset.option,source:+b.dataset.state,position:+b.dataset.position,
        selected:b.getAttribute('aria-pressed')==='true',active:e.dataset.on==='true',color:e.dataset.color,
        glow:+getComputedStyle(e.querySelector('.hp-bloom')).opacity,
        core:+getComputedStyle(e.querySelector('[data-layer=filament]')).opacity};
    }).sort((a,b)=>a.id-b.id));
    log.lights[label]=lenses;
    assert.equal(await face.getAttribute('data-on'),String(on),label);
    assert.deepEqual(lenses.map(t=>t.id),[0,1,2,3],label);
    for(const l of lenses){
      const selected=l.id===channel,lit=on&&selected;
      assert.equal(l.source,channel,label+' channel binding');
      assert.equal(l.position,+selected,label+' position');
      assert.equal(l.selected,selected,label+' selection');
      assert.equal(l.color,'red',label+' lens colour');
      assert.equal(l.active,lit,label+' indicator '+l.id);
      near(l.glow,+lit,.001,label+' bloom '+l.id);
      near(l.core,+lit,.001,label+' filament '+l.id);
    }
  }
  // Sample the centre of the moving lens in the final, composited image.
  // Read before and after each press at the same scroll position.
  async function lensRGB(b){
    const {x,y,width:w,height:h}=await b.locator('.hp-lens').boundingBox();
    const side=Math.max(2,Math.round(Math.min(w,h)*.42));
    const clip={x:Math.round(x+w/2-side/2),y:Math.round(y+h/2-side/2),width:side,height:side};
    const image=await page.screenshot({clip});
    return (await sharp(image).removeAlpha().stats()).channels.map(c=>Math.round(c.mean));
  }

  async function channelButton(name){
    const option=channels.indexOf(name);
    step(name+' momentary switch and channel lamp');
    const b=control(name),box=await center(b),{x,y}=box;
    const initial=await state(b),photos=sheet(name,box,3.3),trail=log.tests[name]=[];
    assert.equal(initial.position,0,name+' expected inactive channel');
    const dark=await lensRGB(b);
    await mouse.move(x,y);await mouse.down();await wait(100);
    await mouse.move(x+box.w*1.1,y);await mouse.up();
    await b.locator('canvas[data-pose="0.0000000"]').waitFor({state:'attached',timeout:1100});
    const cancelled=await state(b);
    assert(!cancelled.depressed&&cancelled.edits===initial.edits,name+' latched on leave');
    checkPart(name,cancelled,initial,0);
    await photos.add();
    for(const repeat of [false,true]){
      const before=await state(b);
      await start(b);await mouse.move(x,y);await mouse.down();await b.locator('canvas[data-pose="1.0000000"]').waitFor({state:'attached',timeout:1100});
      const down=await state(b);
      assert(down.depressed&&down.edits===before.edits&&down.position===before.position,name+' premature commit');
      checkPart(name,down,before,1);
      const inward=await finish(b);
      assert(inward.some(p=>p.pose>before.pose&&p.pose<1),name+' missing downstroke');
      await lights(name+'-held-'+trail.length,before.source);
      await photos.add();
      await start(b);await mouse.up();
      await b.locator('canvas[data-pose="0.0000000"]').waitFor({state:'attached',timeout:1100});
      await wait(75);
      const outward=await finish(b),after=await state(b);
      assert(!after.depressed&&after.position===1,name+' state after release');
      checkPart(name,after,before,0);
      assert(outward.some(p=>p.pose>after.pose&&p.pose<1),name+' missing release');
      const sent=repeat?[]:[choice(name,option)];
      assert.deepEqual(await edits(before.edits),sent,name+' click');
      await lights(name+'-released-'+trail.length,option);
      trail.push({before,down,after,inward,outward});
      await photos.add();
    }
    await photos.save();
    const lit=await lensRGB(b),[r,g,blue]=lit;
    log.tests[name+'-pixels']={dark,lit};
    assert(r>dark[0]+25&&r>g+15&&r>blue+25,name+' missing red lamp '+dark+' → '+lit);
    await page.screenshot({path:file(name+'-selected')});
  }

  async function modes(){
    for(const ch of channels)await channelButton(ch);
    for(const code of ['Space','Enter'])for(const [i,name] of channels.entries()){
      const b=control(name),from=await commands();
      await b.press(code);await wait(115);
      await b.locator('canvas[data-pose="0.0000000"]').waitFor({state:'attached',timeout:1100});
      assert.deepEqual(await edits(from),[choice(name,i)],name+' '+code);
      const after=await state(b);
      assert(after.focus&&!after.depressed&&after.pose===0,name+' momentary return');
      await lights(name+'-'+code,i);
    }
    await control(channels[initialChannel]).click();await wait(220);
    await lights('restore-channel',initialChannel);
    assert.deepEqual(await inventory(),log.initial,'Other controls changed on channel selection');
  }

  // Four independent Bright levers and one power rocker. All use the same
  // vertical throw, but only the rocker can send a bypass command.
  async function toggle(name){
    step(name+' drag, cancellation and commit');
    const b=control(name),power=name==='POWER',original=(await state(b)).position;
    const commit=on=>power?{action:'bypass',value:!on}:choice(name,+on);
    if(!original){await b.press('Home');await wait(190);}
    const attempts=log.tests[name+'-preview']=[];
    for(const cancel of ['Escape','pointercancel','lostpointercapture']){
      const box=await center(b),{x,y}=box,span=Math.max(14,Math.min(29,box.h*.46));
      const photos=sheet(name,box,power?1.8:2.8),before=await state(b),trail=[];
      assert.equal(before.position,1);
      await mouse.move(x,y);await mouse.down();
      const poses=cancel==='Escape'?Array.from({length:25},(_,i)=>(24-i)/24):[.5,0];
      // Enter the drag before sampling the small physical displacements.
      await mouse.move(x,y+span*.5);
      for(const pose of poses){
        await mouse.move(x,y+(1-pose)*span);await wait(20);
        const point=await state(b);
        assert(point.captured&&point.moving,name+' lost preview');
        assert.equal(point.position,1,name+' changed before release');
        assert.equal(point.edits,before.edits,name+' wrote during preview');
        if(power)assert.equal(point.contact,before.contact,'POWER changed contact during preview');
        checkPart(name,point,before,pose);trail.push(point);
        if(cancel==='Escape'&&Number.isInteger(4*pose))await photos.add();
      }
      await lights(name+'-preview-'+cancel,initialChannel);
      if(cancel==='Escape'){
        await photos.save();await key.press('Escape');
      }else{
        await b.evaluate((button,cancel)=>{
          const pointerId=window.vh4Probe.ids.get(button);
          if(cancel==='lostpointercapture')button.releasePointerCapture(pointerId);
          else button.dispatchEvent(new PointerEvent('pointercancel',{pointerId,bubbles:true,isPrimary:true}));
        },cancel);
        await mouse.move(x,y+span*1.35);
      }
      await mouse.up();await wait(210);
      const after=await state(b);
      assert(!after.captured&&!after.moving&&after.position===1,name+' stuck on '+cancel);
      checkPart(name,after,before,1);
      assert.equal(after.edits,before.edits,name+' '+cancel+' sent a command');
      assert.equal(await pane.getAttribute('data-magnified'),String(zoom));
      attempts.push({cancel,trail,after});
    }

    for(const mode of ['click','keyboard','drag'])for(const on of [false,true]){
      const label=name+'-'+mode+(on?'-on':'-off');
      const box=await center(b),{x,y}=box,before=await state(b);
      await start(b);
      if(mode==='click')await b.click();
      if(mode==='keyboard')await b.press(on?'ArrowUp':'ArrowDown');
      if(mode==='drag'){
        await mouse.move(x,y);await mouse.down();
        await mouse.move(x,y+(on?-1:1)*box.h*.86,{steps:7});
        assert.equal((await state(b)).edits,before.edits);
        await mouse.up();
      }
      await wait(230);
      const rows=log.tests[label]=await finish(b);
      assert(rows.some(p=>p.pose>0&&p.pose<1),label+' missing intermediate stroke');
      const maxMs=Math.max(...rows.slice(1).map((p,i)=>p.ms-rows[i].ms));
      if(mode!=='drag'&&maxMs>50)report.warnings.push({tag,label,maxMs});
      const after=await state(b);
      assert.equal(after.position,+on,label+' state');
      assert(!after.captured&&!after.moving,label+' stuck on release');
      if(power){
        assert.equal(after.contact,String(on),label+' contact');
        if(mode!=='drag')for(const point of rows)
          assert.equal(point.contact,String(point.pose>=.5),label+' contact away from midpoint');
      }
      checkPart(name,after,before,+on);
      assert.deepEqual(await edits(before.edits),[commit(on)],label+' duplicate or missing commit');
      await lights(label,initialChannel,!power||on);
      if(power&&mode==='click'){
        await page.screenshot({path:file(on?'on':'off')});
        const ch=control(channels[initialChannel]);
        await scroll(ch);
        log.lights[on?'hotRGB':'coldRGB']=await lensRGB(ch);
        await page.screenshot({path:file(on?'lamps-on':'lamps-off')});
      }
    }
    if(power)assert(log.lights.hotRGB[0]>log.lights.coldRGB[0]+25,'Missing bypass change at channel lamp');
    await reverse(name,b);
    if(!original){await b.press('End');await wait(190);}
    await lights(name+'-reversed',initialChannel);
    assert.deepEqual(await inventory(),log.initial,name+' affected another control');
  }

  async function idle(label){
    const changes=await page.evaluate(async()=>{
      const paints=window.vh4Probe.paints;
      await new Promise(resolve=>setTimeout(resolve,350));
      return window.vh4Probe.paints-paints;
    });
    log.tests['idle-'+label]=changes;
    assert.equal(changes,0,'Continuous canvas repaints at rest '+label);
  }

  // Reproject unrounded browser positions into drawing units, including
  // controls outside the currently visible part of a magnified panel.
  async function geometry(){
    const items=await face.evaluate((panel,{width,height})=>{
      const p=panel.getBoundingClientRect();
      function box(element){
        const {x,y,width:w,height:h}=element.getBoundingClientRect();
        return {x:(x+w/2-p.x)*width/p.width,y:(y+h/2-p.y)*height/p.height,w:w*width/p.width,h:h*height/p.height};
      }
      const text=[...panel.querySelectorAll('.hp-face [data-layer=print] text')].map(e=>({label:e.textContent,...box(e)}));
      const controls=[...panel.querySelectorAll('button.hp-control')].map(b=>{
        const {parameter,option,power}=b.dataset;
        const name=power?'POWER':option===undefined?parameter.replace(/_Diezel$/,''):'Ch'+(+option+1);
        return {name,...box(b),pivot:box(b.querySelector('canvas'))};
      });
      return {text,controls};
    },{width,height});
    log.geometry=items;
    const gap=(a,b)=>Math.max(Math.abs(a.x-b.x)-(a.w+b.w)/2,Math.abs(a.y-b.y)-(a.h+b.h)/2);
    for(const [i,t] of items.controls.entries()){
      const [x,y,w,h=w]=anchors[t.name];
      for(const [axis,value] of Object.entries({x,y,w,h}))near(t[axis],value,.08,t.name+' hitbox '+axis);
      near(t.pivot.x,x,.12,t.name+' shaft X');
      near(t.pivot.y,y,.12,t.name+' shaft Y');
      for(const other of items.controls.slice(0,i))
        assert(gap(t,other)>=0,t.name+' and '+other.name+' hit areas overlap');
      // Font boxes include ascenders and descenders. Log tight labels for
      // review alongside the seam crops, and reject ink over the centre.
      const close=items.text.filter(label=>gap(t,label)<1);
      t.close=close.map(l=>({label:l.label,gap:gap(t,l)}));
      for(const label of close)assert(gap({...t,w:0,h:0},label)>0,t.name+' under '+label.label);
    }
  }

  // Compare a fresh instance separately from returning its controls to rest.
  // Remounting rebuilds all canvases and can change Chrome's subpixel sampling.
  async function seams(suffix='',baseline=''){
    // Same physical edges at both zoom levels, including the join above the
    // controls and the foot below. Do not hide artwork or replace its layers.
    const crops=[[0,345,480,415],[400,345,490,360],[815,345,460,360],[1190,345,410,415]];
    await mouse.move(4,4);
    for(const [i,[x,y,w,h]] of crops.entries()){
      const clip=await face.evaluate((panel,{x,y,w,h,width})=>{
        const viewport=panel.closest('.equipment-viewport'),v=viewport.getBoundingClientRect();
        const p=panel.getBoundingClientRect(),s=p.width/width;
        if(viewport.dataset.magnified==='true')viewport.scrollBy({
          left:p.x+(x+w/2)*s-v.x-viewport.clientWidth/2,
          top:p.y+(y+h/2)*s-v.y-viewport.clientHeight/2,behavior:'instant'
        });
        const updated=panel.getBoundingClientRect();
        return {x:Math.ceil(updated.x+x*s),y:Math.ceil(updated.y+y*s),
          width:Math.floor(w*s)-1,height:Math.floor(h*s)-1};
      },{x,y,w,h,width});
      const label='seam-'+(i+1);
      const frame=await page.screenshot({clip,path:file(label+suffix)});
      if(suffix){
        const diff=log.tests[label+suffix]=await compareCrop(file(label+baseline),frame);
        if(suffix==='-remount')assert(diff.peak<48 && diff.fraction<.002,label+' remount pixel drift '+JSON.stringify(diff));
        else if(diff.changed)report.warnings.push({tag,label,...diff});
        assert(diff.fraction<.005,label+' differs after restoring the controls '+JSON.stringify(diff));
      }
    }
  }

  async function reduced(){
    step('Reduced motion and idle');
    await page.emulateMedia({reducedMotion:'reduce'});
    for(const name of [...knobs,...levers,'POWER']){
      const b=control(name);
      await b.press('Home');await wait(60);
      await start(b);await b.press('End');await wait(65);
      const trace=log.tests[name+'-reduced']=await finish(b);
      assert.equal(trace.length,2,name+' animated with reduced motion');
      near(trace.at(-1).pose,knobs.includes(name)?.5+135/360:0,.00001,name+' reduced motion');
    }
    for(const channel of [3,2,1,0]){
      const b=control(channels[channel]);
      await b.focus();await start(b);await key.down('Space');await wait(35);await key.up('Space');await wait(55);
      const rows=log.tests[channels[channel]+'-reduced']=await finish(b);
      assert.deepEqual(rows.map(p=>p.pose),[0,1,0],channels[channel]+' reduced motion');
      await lights('reduced-'+channel,channel,false);
    }
    const durations=await face.locator('.hp-bloom,[data-layer=filament]').evaluateAll(nodes=>
      nodes.map(e=>getComputedStyle(e).transitionDuration));
    assert(durations.every(t=>t.split(',').every(v=>parseFloat(v)===0)),'Reduced motion lamp '+durations);
    await idle('reduced');
  }

  page.setDefaultTimeout(7500);
  page.on('pageerror',e=>report.errors.push(e.message));
  page.on('requestfailed',q=>report.errors.push(q.url().slice(0,90)));
  await page.route(/^https?:/,r=>r.abort());
  await page.addInitScript(observe);
  await page.goto(pathToFileURL(source).href);
  await face.waitFor();
  if(zoom)await key.press('z');
  async function ready(enlarged=zoom){
    await face.waitFor();
    await page.waitForFunction(()=>document.querySelectorAll('.hp-body canvas[data-painted=true]').length===32);
    await page.evaluate(()=>document.fonts.ready);await wait(475);
    assert.equal(await face.locator('[data-failed=true]').count(),0);
    assert.equal(await face.getAttribute('data-side'),'front');
    assert.equal(await pane.getAttribute('data-magnified'),String(enlarged));
  }
  await ready();
  log.front=await face.boundingBox();
  if(zoom)assert(log.front.width>report.views[0].front.width*1.5,'Zoom did not enlarge the artwork');
  assert.equal(await face.locator('.hp-face').getAttribute('viewBox'),'0 0 '+width+' '+height);
  assert.equal(await buttons.count(),32);
  assert.equal(await face.locator('.hp-dial[data-dial=vh-dial]').count(),23);
  assert.equal(await face.locator('.hp-lever').count(),4);
  assert.equal(await face.locator('.hp-channel').count(),4);
  assert.equal(await face.locator('.hp-rocker[data-power]').count(),1);
  assert.equal(await face.locator('.hp-lens').count(),4);

  const inventory=()=>buttons.evaluateAll(list=>list.map(b=>({
    key:b.dataset.parameter||'@power',option:b.dataset.option,
    value:+(b.dataset.position??b.getAttribute('aria-valuenow')),
    label:b.getAttribute('aria-label'),disabled:b.disabled,
    type:b.matches('.hp-dial-hit')?'dial':b.matches('.hp-lever')?'lever':b.matches('.hp-channel')?'channel':'rocker',
    part:b.querySelector('canvas').dataset.hardware,
    x:b.offsetLeft+b.offsetWidth/2,y:b.offsetTop+b.offsetHeight/2
  })));
  log.initial=await inventory();
  const signature=log.initial.map(t=>[t.type==='dial'?'dial':'switch',t.key,t.option].filter(Boolean).join(' '));
  assert.deepEqual(signature.sort(),names.slice().sort(),'VH4 production controls');
  for(const item of log.initial){
    assert(item.label&&!item.disabled,item.key+' label or availability');
    assert.equal(item.part,hardware[item.type],item.key+' atlas');
    if(item.key==='@power'){
      assert.equal(item.value,+!fixture.bypassed,'Initial power');
      continue;
    }
    const source=fixture.fields.find(f=>f.key===item.key);
    assert.equal(source.kind,item.type==='dial'?'control':'choice',item.key);
    near(item.value,item.option===undefined?source.value:+(source.value===+item.option),.00001,item.key+' default');
  }
  await geometry();
  await page.screenshot({path:file('front')});
  await lights('initial',initialChannel);
  await idle('on');
  await seams();
  if(zoom){
    const viewport=await pane.boundingBox();
    const before=await pane.evaluate(e=>e.scrollLeft);
    await mouse.move(viewport.x+viewport.width*.51,viewport.y+viewport.height*.24);
    await mouse.down();
    await mouse.move(viewport.x+viewport.width*.60,viewport.y+viewport.height*.24,{steps:6});
    await mouse.up();
    const after=await pane.evaluate(e=>e.scrollLeft);
    log.pan={before,after};
    assert(after<before-50,'Dragging the enclosure did not pan');
    await key.press('Escape');await ready(false);
    await key.press('z');await ready();
  }
  await key.press('f');await key.press('1');await face.waitFor({state:'detached'});await wait(290);
  await page.screenshot({path:file('legacy-front')});
  await key.press('2');await ready();
  assert.deepEqual(await inventory(),log.initial,'Initial controls changed on artwork switch');
  assert.deepEqual(await edits(0),[],'Unexpected commands before interaction');

  await seams('-remount');
  await modes();
  for(const name of [...levers,'POWER'])await toggle(name);
  for(const name of knobs)await dial(name);
  assert.deepEqual(await inventory(),log.initial,'Controls did not return to their starting positions');
  await idle('restored');
  await seams('-restored','-remount');
  step('Keyboard traversal');
  await buttons.first().focus();
  for(const sign of [1,-1])for(let i=1;i<32;i++){
    await key.press(sign>0?'Tab':'Shift+Tab');await wait(27);
    const pos=sign>0?i:31-i;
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
  if(report.warnings.length)console.warn('Callback gaps over 50 ms or changed seam pixels',report.warnings);
  console.log('Diezel VH4 stroke checks passed',report.sha256);
}
main().catch(e=>{report.failure=e.stack;console.error(e);process.exitCode=1;}).finally(()=>{
  fs.writeFileSync(path.join(out,'stroke.json'),JSON.stringify(report,null,2));
});
