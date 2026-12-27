// Exercise the real controls and capture a strip of actual intermediate frames.
// Run after frontend/atelier/build.mjs. The same probe can be attached to a test host.
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const {pathToFileURL}=require('node:url');
const sharp=require('sharp');
const root=path.resolve(__dirname,'../..');
const reportPath=process.env.TONECOIL_ART_QA ? path.resolve(process.env.TONECOIL_ART_QA,'motion-checks') : path.join(root,'out/motion-checks');
async function traceMotion({page:p,open,folder=reportPath,engine}) {
  fs.mkdirSync(folder,{recursive:true});
  const summary={panels:[],rotation:[],levers:[],strokes:[],misc:[]};
  const known=new Set();
  const el=sel=>p.locator(sel).first();
  const wait=ms=>p.waitForTimeout(ms);
  const close=(x,y,note,tolerance=.00001)=>assert.ok(Math.abs(x-y)<=tolerance,note+' '+x+' vs '+y);
  const begin=async slug=>{
    await open(slug);
    await p.evaluate(()=>document.fonts.ready);
    await wait(180);
    assert.equal(await p.locator('canvas[data-failed=true]').count(),0,slug+' missing atlas');
    if (!known.has(slug)) { known.add(slug);summary.panels.push(slug); }
  };
  const middle=async node=>{
    const rect=await node.boundingBox();
    assert.ok(rect);
    return {x:Math.round(rect.x+rect.width/2),y:Math.round(rect.y+rect.height/2)};
  };
  const safe=async(btn,identity)=>{
    const selector=btn.locator('canvas[data-hardware]').first();
    await selector.waitFor({state:'attached'});
    const pose=async()=>selector.evaluate(c=>Number(c.dataset.pose));
    const observe=async()=>selector.evaluate(c=>{
      const trace=[Number(c.dataset.pose)];
      const watch=new MutationObserver(()=>trace.push(Number(c.dataset.pose)));
      watch.observe(c,{attributes:true,attributeFilter:['data-pose']});
      c.stopTrace=()=>{watch.disconnect();return trace;};
    });
    const trace=async()=>selector.evaluate(c=>{const values=c.stopTrace();delete c.stopTrace;return values;});
    const rest=async()=>{await wait(220);await observe();
      const quiet=await selector.evaluate(async c=>{
        const ctx=c.getContext('2d'),clear=ctx.clearRect;
        let repaints=0;
        ctx.clearRect=function(...args) { repaints++;return clear.apply(this,args); };
        try {await new Promise(r=>setTimeout(r,245));}finally{delete ctx.clearRect;}
        return repaints;
      });
      assert.equal((await trace()).length,1,identity+' changed pose at rest');
      assert.equal(quiet,0,identity+' kept repainting at rest');};
    assert.ok(await selector.getAttribute('data-painted'),identity+' was not painted');
    return {selector,pose,observe,trace,rest};
  };
  async function frames(button,factor=1.55){
    const b=await button.boundingBox();
    const cx=b.x+b.width/2,cy=b.y+b.height/2;
    const {w,h}=await p.evaluate(()=>({w:innerWidth,h:innerHeight}));
    const size=Math.floor(Math.min(2*cx,2*cy,2*(w-cx),2*(h-cy),Math.max(b.width,b.height)*factor));
    const clip={x:Math.floor(cx-size/2),y:Math.floor(cy-size/2),width:size,height:size};
    const cells=[];
    return {
      async add() {cells.push(await p.screenshot({clip,timeout:6000}));},
      async save(slug){
        const {width,height}=await sharp(cells[0]).metadata();
        const gap=3;
        const row=await sharp({create:{width:(width+gap)*cells.length-gap,height,channels:3,background:'#131619'}})
          .composite(cells.map((input,i)=>({input,left:(width+gap)*i,top:0}))).png().toBuffer();
        fs.writeFileSync(path.join(folder,slug+'.png'),row);
      }
    };
  }
  async function knob(slug,sel,sweep) {
    await begin(slug);
    const btn=el(sel);
    const {pose,rest,observe,trace,selector}=await safe(btn,slug);
    const axis=()=>selector.evaluate(node=>{
      const b=node.getBoundingClientRect();return [b.x+b.width/2,b.y+b.height/2];
    });
    await btn.focus();await p.keyboard.press('Home');await wait(250);
    const initial=await axis();
    const {x,y}=await middle(btn);
    const distance=await p.evaluate(()=>Math.min(250,Math.max(145,innerHeight*.4)));
    const photo=await frames(btn,1.66);
    const poses=[];
    const direction=y>distance+5?1:-1;
    if(direction<0){await p.keyboard.press('End');await wait(225);}
    await btn.evaluate(el=>el.blur());
    await p.mouse.move(x,y);await p.mouse.down();
    for(const ratio of [0,.16,.34,.5,.66,.84,1]) {
      const px=Math.ceil(distance*ratio);
      await p.mouse.move(x,y-direction*px);
      await wait(48);
      const point=await axis(),current=await pose();
      const degrees=(current-.5)*360;
      close(point[0],initial[0],slug+' X drift',.12);
      close(point[1],initial[1],slug+' Y drift',.12);
      close(degrees,(Math.min(px/distance,1)-.5)*sweep*direction,slug+' direct response',.3);
      poses.push(Number(degrees.toFixed(3)));
      await photo.add();
    }
    await p.mouse.up();
    await photo.save(slug+'-dial');
    await wait(185);
    await observe();
    await p.keyboard.press(direction>0?'Home':'End');
    await wait(250);
    const moves=await trace();
    assert.ok(moves.length>=3,slug+' no intermediate return frames '+moves);
    for(let i=1;i<moves.length;i++)assert.ok(direction*(moves[i-1]-moves[i])>=-1e-6,slug+' recoil in pot '+moves);
    close((await pose()-.5)*360,-direction*sweep/2,slug+' reset',.001);
    await rest();
    summary.rotation.push({slug,poses,returnFrames:moves.length-1,axis:initial});
    console.log(slug,'dial',poses.join(' / '),'return',moves.length-1);
  }
  await knob('ds-1','.hp-dial-hit',300);
  await knob('jvm410hjs','.hp-dial-hit',300);
  await knob('powerball','.hp-dial-hit',292);
  async function circle(slug,sel) {
    await begin(slug);
    const button=el(sel);
    const {pose,rest}=await safe(button,slug);
    const b=await button.boundingBox();
    const cx=b.x+b.width*.5,cy=b.y+b.height*.5;
    const r=Math.min(b.width,b.height)*.365;
    const polar=async degrees=>{
      const a=degrees*Math.PI/180;
      await p.mouse.move(cx+Math.sin(a)*r,cy-Math.cos(a)*r);
      await wait(29);
    };
    await button.focus();await p.keyboard.press('Home');await wait(245);
    const angle=async()=>360*(await pose()-.5);
    const start=await angle();
    await polar(135);await p.keyboard.down('Control');await p.mouse.down();
    assert.equal(await button.getAttribute('data-circular'),'true');
    close(await angle(),start,slug+' moved on grab');
    for(let d=150;d<=225;d+=15)await polar(d);
    const half=await angle();
    close(half-start,90,slug+' clockwise across seam',.52);
    await p.mouse.move(cx,cy);await polar(45);
    close(await angle(),half,slug+' shaft jump',.25);
    await p.keyboard.down('Shift');
    await polar(15);await polar(-15);await polar(-45);
    await p.keyboard.up('Shift');
    const fine=await angle();
    close(half-fine,13.5,slug+' counter-clockwise with Shift',.47);
    await p.mouse.up();await p.keyboard.up('Control');
    await rest();
    assert.equal(await button.getAttribute('data-circular'),null);
    close(await angle(),fine,slug+' circular release',.3);
    const outline=()=>button.evaluate(b=>getComputedStyle(b).outlineStyle);
    assert.equal(await outline(),'none',slug+' kept a keyboard outline after pointer release');
    assert.ok((await el('.panel-readout').textContent()).trim(),slug+' missing readout');
    await p.keyboard.press('ArrowRight');await wait(130);
    assert.notEqual(await outline(),'none',slug+' keyboard outline not restored');
    summary.misc.push({type:'circle',slug,start,half,fine});
    console.log(slug,'circular',start.toFixed(2),half.toFixed(2),fine.toFixed(2));
  }
  await circle('ds-1','.hp-dial-hit');
  await circle('jvm410hjs','.hp-dial-hit');
  await circle('deluxe','.tw-hardware .dial');
  async function lever(slug,sel,horizontal=false) {
    await begin(slug);
    const btn=el(sel);
    const {pose,rest,observe,trace}=await safe(btn,slug);
    const initial=await pose();
    assert.ok([0,1].includes(initial),slug+' bad starting position '+initial);
    const direction=initial===0?1:-1;
    const values=()=>btn.evaluate(b=>[b.dataset.position,b.getAttribute('aria-pressed')]);
    const original=await values();
    const engineBefore=engine?await engine():undefined;
    const {x,y}=await middle(btn);
    const box=await btn.boundingBox();
    const distance=Math.min(29,Math.max(14,.46*(horizontal?box.width:box.height)));
    const photo=await frames(btn,1.65);
    const poses=[];
    const move=async amount=>{
      const pixels=Math.round(distance*amount)*direction;
      await p.mouse.move(x+(horizontal?pixels:0),y-(horizontal?0:pixels));
      await wait(50);
    };
    await p.mouse.move(x,y);await p.mouse.down();
    for(const ratio of [0,.24,.5,.75,1.1]){
      await move(ratio);
      const current=await pose();
      const expected=initial+direction*Math.min(1,Math.round(distance*ratio)/distance);
      close(current,expected,slug+' preview',.025);
      assert.deepEqual(await values(),original,slug+' value changed while dragging');
      if(engine)assert.deepEqual(await engine(),engineBefore,slug+' sent a preview to the engine');
      poses.push(Number(current.toFixed(3)));
      await photo.add();
    }
    await photo.save(slug+'-lever');
    await p.keyboard.press('Escape');
    await p.mouse.up();await wait(255);
    close(await pose(),initial,slug+' cancel');
    assert.deepEqual(await values(),original,slug+' Escape toggled the switch');
    if(engine)assert.deepEqual(await engine(),engineBefore,slug+' bypassed during cancel');
    await p.mouse.move(x,y);await p.mouse.down();
    await move(1.13);
    await p.mouse.up();await wait(330);
    close(await pose(),1-initial,slug+' detent');
    assert.notDeepEqual(await values(),original,slug+' drag did not latch');
    if(engine)assert.notDeepEqual(await engine(),engineBefore,slug+' engine did not latch');
    await observe();
    await p.mouse.click(x,y);
    await wait(360);
    const moves=await trace();
    close(await pose(),initial,slug+' click');
    assert.deepEqual(await values(),original,slug+' click did not restore');
    if(engine)assert.deepEqual(await engine(),engineBefore,slug+' engine did not restore');
    await rest();
    summary.levers.push({slug,poses,click:moves});
    console.log(slug,'lever',poses.join(' / '),'click frames',moves.length-1);
  }
  await lever('jvm410hjs','.hp-rocker');
  await lever('v3m','.hp-rocker');
  await lever('jca100h','.hp-lever:not([data-power])');
  await lever('ultimate-octave','.hp-lever',true);
  await lever('deluxe','.tw-hardware [data-key=bridge]');
  // Three detents with a reversed front toggle and an upright linear
  // slide at the rear. Check the physical stops and the native value.
  await begin('v3m');
  async function threeWay(selector,linear,top) {
    const button=el(selector);
    const key=await button.getAttribute('data-parameter');
    const index=async()=>Number(await button.getAttribute('data-position'));
    const pose=async()=>linear ? button.locator('.hp-slide').evaluate(el=>+el.style.getPropertyValue('--hp-slide'))
      : button.locator('canvas[data-hardware]').evaluate(el=>+el.dataset.pose);
    const field=async()=>engine?(await engine()).fields.find(f=>f[0]===key)[1]:await index();
    const box=await button.boundingBox();
    const travel=linear?.64*box.height:Math.min(29,Math.max(14,.46*box.height));
    const base=await middle(button);
    const photos=await frames(button,1.56);
    const group=[];
    await button.focus();await p.keyboard.press('Home');await wait(250);
    const move=async(px,expected)=>{
      const before=await field();
      const knob=linear?await middle(button.locator('.hp-slide > span')):base;
      const shift=Math.round(px);
      await p.mouse.move(knob.x,knob.y);
      await p.mouse.down();
      await p.mouse.move(knob.x,knob.y-shift,{steps:5});await wait(64);
      const projected=Math.min(1,Math.max(0,(top?before/2:1-before/2)+shift/travel));
      close(await pose(),projected,key+' pose',.008);
      if(linear){
        const moved=await middle(button.locator('.hp-slide > span'));
        close((moved.y-base.y)/travel,.5-projected,key+' slip',1.5/travel);
      }
      assert.equal(await field(),before,key+' moved audio before release');
      await photos.add();
      await p.mouse.up();await wait(265);
      assert.equal(await index(),expected,key+' detent');
      assert.equal(await field(),expected,key+' wrong audio value');
      close(await pose(),top?expected/2:1-expected/2,key+' release');
      group.push({before,shift,projected,expected});
    };
    assert.equal(await field(),top);
    await move(6,top);
    await move(-travel/2,1);
    await move(-travel/2,2-top);
    await move(-6,2-top);
    await move(travel/2,1);
    await move(travel/2,top);
    await move(-travel,2-top);
    await move(travel,top);
    await photos.save('v3m-'+(linear?'linear':'threeway'));
    summary.misc.push({type:'three-way',key,linear,travel,group});
    console.log(key,'three-way',group.map(t=>t.expected).join(' / '));
  }
  await threeWay('[data-parameter^="MultiSwitch1_"]',false,0);
  await el(engine?'[data-action=show-rear]':'[data-side-tab=rear]').click();
  await wait(340);
  await threeWay('[data-parameter^="Power_"]',true,2);
  async function stamp(slug,sel){
    await begin(slug);
    const btn=el(sel);
    const {pose,rest,observe,trace}=await safe(btn,slug);
    const {x,y}=await middle(btn);
    const box=await btn.boundingBox();
    const init=await btn.getAttribute('aria-pressed');
    const before=engine?await engine():undefined;
    close(await pose(),0,slug+' plunger at rest');
    const shots=await frames(btn,1.24);
    await shots.add();
    await p.mouse.move(x,y);await observe();await p.mouse.down();
    await wait(145);
    close(await pose(),1,slug+' missing downstroke');
    assert.equal(await btn.getAttribute('aria-pressed'),init);
    if(engine)assert.deepEqual(await engine(),before);
    await shots.add();
    await p.mouse.up();await wait(320);
    close(await pose(),0,slug+' missing spring return');
    assert.notEqual(await btn.getAttribute('aria-pressed'),init);
    if(engine)assert.notDeepEqual(await engine(),before);
    await shots.add();await shots.save(slug+'-plunger');
    const stroke=await trace();
    assert.ok(stroke.includes(1) && stroke.at(-1)===0);
    await p.mouse.down();await p.mouse.move(box.x-10,y);await p.mouse.up();await wait(275);
    close(await pose(),0,slug+' left plunger down on leave');
    assert.notEqual(await btn.getAttribute('aria-pressed'),init);
    await rest();
    summary.strokes.push({slug,stroke});
    console.log(slug,'plunger',stroke.length-1,'frames');
  }
  await stamp('tube-driver','.hp-foot');
  await stamp('chorus','.tw-hardware .foot');
  for (const [slug,sel,latch] of [
    ['powerball','.hp-push:not([disabled])',true],
    ['sj50','.hp-push:not([disabled])',true],
    ['jvm410hjs','.hp-channel',false],['vh4','.hp-channel',false]
  ]){
    await begin(slug);
    const btn=el(sel);
    const {pose,rest,observe,trace}=await safe(btn,slug);
    const {x,y}=await middle(btn);
    const sheet=await frames(btn,2.1);
    const before=await pose();
    if(latch)assert.ok([0,.75].includes(before));
    else assert.equal(before,0);
    const previous=await btn.getAttribute('aria-pressed');
    await sheet.add();
    await p.mouse.move(x,y);await observe();await p.mouse.down();await wait(162);
    close(await pose(),1,slug+' missing button travel');
    assert.equal(await btn.getAttribute('aria-pressed'),previous,slug+' toggled before release');
    await sheet.add();
    await p.mouse.up();await wait(320);
    const after=await pose();
    close(after,latch ? .75-before : 0,slug+' button rest');
    await sheet.add();
    await sheet.save(slug+'-key');
    const samples=await trace();
    if(latch)assert.notEqual(previous,await btn.getAttribute('aria-pressed'));
    else assert.equal(await btn.getAttribute('aria-pressed'),'true');
    await rest();
    console.log(slug,'key',before,'=>',1,'=>',after);
    summary.strokes.push({slug,kind:'button',latch,samples});
  }
  await begin('jca100h');
  {
    const button=el('.hp-lever:not([data-power])');
    const {selector,pose,rest}=await safe(button,'redraw');
    const {x,y}=await middle(button);
    const start=await pose();
    await p.mouse.move(x,y);await p.mouse.down();
    const h=(await button.boundingBox()).height;
    const distance=Math.min(29,Math.max(14,.46*h));
    const direction=start>0?1:-1;
    await p.mouse.move(x,y+direction*distance*.35);
    await wait(95);
    await selector.evaluate(c=>{
      const ctx=c.getContext('2d'),clear=ctx.clearRect;
      let paints=0;
      ctx.clearRect=function(...args){paints++;return clear.apply(this,args)};
      c.finishCounts=()=>{delete ctx.clearRect;return paints;};
    });
    let changes=0,cellChanges=0;
    let last=await pose();
    for(let i=1;i<=16;i++){
      await p.mouse.move(x,y+direction*distance*(.35+.005*i));
      await wait(22);
      const n=await pose();
      if(last!==n)changes++;
      if(Math.round(last*24)!==Math.round(n*24))cellChanges++;
      last=n;
    }
    const paints=await selector.evaluate(c=>{const n=c.finishCounts();delete c.finishCounts;return n;});
    await p.keyboard.press('Escape');await p.mouse.up();await rest();
    assert.equal(paints,cellChanges,'redundant canvas paints');
    assert.ok(changes>paints && paints>0,'missing sub-frame data '+[changes,paints]);
    console.log('lever',changes,'poses in',paints,'paints, 0 at rest');
    summary.misc.push({type:'paints',moves:16,changes,cellChanges,paints,idlePaints:0});
  }
  await begin('mark-iii');
  {
    const button=el('.hp-push'),pot=el('.hp-dial-hit'),cap=pot.locator('.hp-dial');
    const before=await button.getAttribute('aria-pressed'),angle=await pot.getAttribute('aria-valuenow');
    const initial=await cap.boundingBox();
    const sheet=await frames(button,1.5);
    await sheet.add();
    const {x,y,width,height}=await button.boundingBox();
    await p.mouse.move(x+.195*width,y+.5*height);await p.mouse.down();await wait(96);
    assert.ok(await button.evaluate(b=>b.classList.contains('depressed')));
    await sheet.add();await p.mouse.up();await wait(240);
    const pressed=await button.getAttribute('aria-pressed');
    assert.notEqual(pressed,before);
    assert.equal(await pot.getAttribute('aria-valuenow'),angle);
    assert.deepEqual(await cap.boundingBox(),initial);
    await sheet.add();
    await button.click();await wait(240);
    assert.equal(await button.getAttribute('aria-pressed'),before);
    assert.deepEqual(await cap.boundingBox(),initial);
    await sheet.add();
    await sheet.save('mark-iii-buttons');
    summary.misc.push({type:'mode-button',before,pressed,angle});
  }
  await begin('jvm410hjs');
  {
    const channel=el('.hp-channel'),keycap=channel.locator('.hp-button-face');
    const get=async()=>keycap.evaluate(b=>getComputedStyle(b).transform);
    const initial=await get();
    const {x,y}=await middle(channel);
    await p.mouse.move(x,y);await p.mouse.down();await wait(95);
    const held=await get();
    assert.notEqual(held,initial);
    await p.mouse.up();await wait(275);
    assert.equal(await get(),initial);
    assert.equal(await channel.getAttribute('aria-pressed'),'true');
    summary.misc.push({type:'momentary',initial,held});
  }
  await begin('jazz-combo');
  {
    const dial=el('[data-parameter=VibChr_Roland120]');
    const {observe,trace,pose}=await safe(dial,'rotary selector');
    await dial.focus();await p.keyboard.press('Home');await wait(205);
    close((await pose()-.5)*360,-52,'negative stop',.003);
    await observe();
    await p.keyboard.press('ArrowUp');await wait(220);
    const positions=await trace();assert.ok(positions.length>2);
    close(await pose(),.5,'centre');
    await p.keyboard.press('ArrowRight');await wait(220);
    close((await pose()-.5)*360,52,'positive stop',.003);
    summary.misc.push({type:'selector',positions});
  }
  await p.emulateMedia({reducedMotion:'reduce'});
  try {
    await begin('ds-1');
    const btn=el('.hp-dial-hit'),{observe,trace}=await safe(btn,'reduced motion');
    await btn.focus();await p.keyboard.press('Home');await wait(180);
    await observe();await p.keyboard.press('End');await wait(200);
    const samples=await trace();
    assert.equal(samples.length,2,'unexpected intermediate frame with reduced motion '+samples);
    summary.misc.push({type:'reduced-motion',samples});
  } finally {await p.emulateMedia({reducedMotion:null});}
  fs.writeFileSync(path.join(folder,'motion.json'),JSON.stringify(summary,null,2)+'\n');
  console.log('Motion OK for '+summary.panels.join(', '));
  return summary;
}
module.exports={traceMotion};
if(require.main===module) (async()=>{
  const {chromium}=require('playwright-core');
  const browser=await chromium.launch({channel:process.env.CHROME_CHANNEL||'chrome',headless:true});
  try {
    const errors=[];
    const p=await browser.newPage({viewport:{width:1630,height:910},reducedMotion:'no-preference'});
    p.setDefaultTimeout(20000);
    p.on('pageerror',err=>errors.push(String(err)));
    const app=path.join(process.argv[2]||path.join(root,'out/Atelier'),'index.html');
    await p.goto(pathToFileURL(app).href+'#v3m/front');
    const open=async slug=>{
      await p.locator('[data-entry="'+slug+'"]').click();
      await p.evaluate(()=>document.fonts.ready);
      await p.waitForTimeout(225);
    };
    await traceMotion({page:p,open});
    assert.deepEqual(errors,[]);
  } finally {await browser.close();}
})().catch(err=>{console.error(err);process.exitCode=1;});
