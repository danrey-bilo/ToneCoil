// Check the self-contained Jazz 120 comparison in real Chrome. No video.
const {chromium}=require('playwright-core'),fs=require('node:fs'),path=require('node:path');
const assert=require('node:assert/strict'),{pathToFileURL}=require('node:url');
const sharp=require('sharp');
const [file,out]=process.argv.slice(2);
const digest=()=>require('node:crypto').createHash('sha256').update(fs.readFileSync(file)).digest('hex');
const dir=path.resolve(out);
const report={sha256:digest(),views:[],errors:[],warnings:[]};
fs.mkdirSync(dir,{recursive:true});
const run=async(browser,zoom)=>{
 const tag=zoom?'zoom':'fit',log={tag,tests:{},traces:{}};
 report.views.push(log);
 const page=await browser.newPage({viewport:{width:1440,height:926},deviceScaleFactor:1});
 try{
  const el=s=>page.locator(s),hold=n=>page.waitForTimeout(n),key=page.keyboard,mouse=page.mouse;
  page.setDefaultTimeout(5800);
  page.on('pageerror',e=>report.errors.push(e.message));page.on('requestfailed',q=>report.errors.push(q.url().slice(0,90)));
  await page.route(/^https?:/,r=>r.abort());
  await page.addInitScript(()=>{
    window.paints=0;const clear=CanvasRenderingContext2D.prototype.clearRect;
    CanvasRenderingContext2D.prototype.clearRect=function(...args){
      if(this.canvas.closest('.hp-combo, .hp-body'))window.paints++;
      return clear.apply(this,args);
    };
  });
  await page.goto(pathToFileURL(path.resolve(file)).href);
  const primary=el('.hp-body[data-hardware-id=jazz-combo]'),sliders=primary.locator('.hp-dial-hit');
  const power=el('.hp-control[data-power]'),hit=k=>el('[data-parameter="'+k+'_Roland120"]');
  const led=el('.hp-lamps [data-layer=filament]');
  const names=['Volume','Treble','Mid','Bass','Distortion','Reverb','Speed','Depth'];
  const fileFor=s=>path.join(dir,tag+'-'+s+'.png');
  const shot=async label=>{await mouse.move(3,3);await hold(158);await page.screenshot({path:fileFor(label)})};
  const idle=async name=>{
   await hold(370);
   const count=await page.evaluate(()=>window.paints);await hold(380);
   const redraw=await page.evaluate(()=>window.paints)-count;log.tests['idle-'+name]=redraw;
   assert.equal(redraw,0,'unexpected repaint when resting '+name);
  };
  const ready=async()=>{
    await page.waitForFunction(()=>document.querySelectorAll('.hp-body canvas[data-painted=true]').length===11);
    await page.evaluate(()=>document.fonts.ready);await hold(360);
    assert.equal(await el('[data-failed=true]').count(),0);
    assert.equal(await el('.hp-control').count(),11);assert.equal(await sliders.count(),9);
    assert.equal(await el('.hp-dial[data-dial=jc-dial]').count(),9);
    assert.equal(await el('.hp-control.hp-rocker').count(),1);
    assert.equal(await el('.hp-control.hp-lever canvas[data-hardware=v3-toggle]').count(),1);
  };
  const to=async k=>{await key.press(k);await hold(391)};
  const center=async b=>{const box=await b.boundingBox();return [box.x+box.width/2,box.y+box.height/2]};
  await ready();await shot('combo');
  const drivers=await el('.hp-speakers [data-cone]').evaluateAll(ls=>ls.map(n=>{
    const f=n.closest('.hp-combo').getBoundingClientRect(),r=n.getBoundingClientRect();
    return [(r.x+.5*r.width-f.x)/f.width*1600,(r.y+.5*r.height-f.y)/f.height*1328,r.width/r.height];
  }));
  log.drivers=drivers;
  assert.equal(drivers.length,2);
  for(const [i,[x,y,r]] of drivers.entries()){
    assert(Math.abs(x-[456,1144][i])<.2 && Math.abs(y-689)<.2 && Math.abs(1-r)<.001,'driver geometry');
  }
  await idle('on');
  await to('m');await shot('cloth');await to('g');await shot('open');
  assert.equal(await el('.hp-jazz-sign').isVisible(),false);
  await to('g');await to('m');await to('f');await ready();
  if(zoom)await to('z');
  await shot('panel');log.front=await primary.boundingBox();
  if(zoom)assert(log.front.width>report.views[0].front.width*1.35);
  // Real elapsed rAF observations, including the electrical contact.
  const trace=async (b,name,go)=>{
    await b.evaluate(node=>{
      const c=node.querySelector('canvas'),s=node.querySelector('[data-layer=keycap]');
      const lamp=document.querySelector('.hp-lamps [data-layer=filament]');
      const steps=window.samples=[];
      function observe(t){
        const pose=c?Number(c.dataset.pose):s.getBoundingClientRect().y;
        const val=[pose,+getComputedStyle(lamp).opacity];
        if(!steps.length||steps.at(-1)[1]!==pose||steps.at(-1)[2]!==val[1])steps.push([t,...val]);
        window.raf=requestAnimationFrame(observe)
      }
      observe(performance.now());
    });
    await go();await hold(300);
    const steps=await page.evaluate(()=>{cancelAnimationFrame(window.raf);return window.samples});
    log.traces[name]=steps;return steps;
  };
  const moves=async(b,name,action)=>{
    const rows=await trace(b,name,action);
    assert(rows.length>=3&&rows[0][1]!==rows.at(-1)[1],name+' stroke '+JSON.stringify(rows));
    return rows;
  };
  const goTo=async b=>{await b.focus();await hold(228);await b.scrollIntoViewIfNeeded();await hold(200)};
  for(const k of names){
    const b=hit(k),canvas=b.locator('canvas');
    await goTo(b);await b.press('Home');await hold(208);
    const [x,y]=await center(b),values=[];
    const width=(await b.boundingBox()).width;
    await mouse.move(x,y);await mouse.down();
    const images=[];
    try{
      for(let n=0;n<=20;++n){
        await mouse.move(x,y-12.5*n);await hold(21);
        const t=await canvas.evaluate(c=>{
          const box=c.getBoundingClientRect();
          return {pose:+c.dataset.pose,x:box.x+box.width/2,y:box.y+box.height/2,
           angle:+c.closest('.hp-dial').dataset.angle,value:+c.closest('button').getAttribute('aria-valuenow')};
        });
        assert(Math.abs(t.value-n/2)<.002 && Math.abs(t.angle+135-13.5*n)<.03,k+' shaft '+JSON.stringify(t));
        assert(Math.hypot(x-t.x,y-t.y)<.08 && Math.abs((t.pose-.5)*360-t.angle)<.03,k+' drift');
        values.push(t);
        if(n%5===0){
          const half=Math.ceil(width*.74);
          const clip={x:Math.round(x-half),y:Math.round(y-half),width:half*2,height:half*2};
          const frame=await page.screenshot({clip});images.push({input:frame,left:images.length*clip.width,top:0});
        }
      }
    }finally{await mouse.up()}
    const m=await sharp(images[0].input).metadata();
    await sharp({create:{width:m.width*5,height:m.height,channels:3,background:'#080808'}}).composite(images).png().toFile(fileFor(k));
    log.tests[k]=values;
    await moves(b,k+'-back',()=>b.press('Home'));
    await b.dblclick();await hold(215);
  }
  const sel=hit('VibChr');await goTo(sel);await sel.press('Home');await hold(239);
  for(const [code,angle,name] of [['ArrowRight',0,'off'],['End',52,'chorus'],['Home',-52,'vibrato']]){
    const steps=await moves(sel,name,()=>sel.press(code));
    assert(Math.abs((steps.at(-1)[1]-.5)*360-angle)<.001);
    await shot(name);
  }
  const slide=hit('Bright');await goTo(slide);
  for(const [b,name] of [[slide,'bright'],[power,'power']]){
    await goTo(b);
    for(const state of [0,1]){
      const stroke=await moves(b,name+state,()=>b.click());
      assert.equal(await b.getAttribute('aria-pressed'),String(!!state));
      if(b===power)for(const [,pose,glow] of stroke)assert.equal(glow,Number(pose>=.5),'wrong contact');
      await shot(name+state);
    }
    const [x,y]=await center(b),h=(await b.boundingBox()).height;
    await mouse.move(x,y);await mouse.down();await mouse.move(x,y+h*.94,{steps:10});await hold(120);
    assert.equal(await b.getAttribute('aria-pressed'),'true');
    await mouse.up();await hold(263);assert.equal(await b.getAttribute('aria-pressed'),'false');
    await b.click();await hold(255);
  }
  await idle('restored');
  await page.emulateMedia({reducedMotion:'reduce'});
  for(const b of [power,slide,hit('Volume'),sel]){
    const name=await b.getAttribute('data-parameter')||'Power';
    const frames=await trace(b,'reduced-'+name,()=>b===power||b===slide?b.click():b.press('End'));
    assert.equal(frames.length,2,name+' reduced motion');
  }
  await idle('reduced');await to('Escape');await to('c');await ready();
  assert.equal(await power.getAttribute('aria-pressed'),'false');assert.equal(await led.evaluate(n=>getComputedStyle(n).opacity),'0');
  await power.click();await hold(215);
  await shot('return');
  await to('1');await shot('legacy');await to('2');await ready();
  assert.equal(await hit('Volume').getAttribute('aria-valuenow'),'10');
  assert.equal(await el('.hp-rig').count(),2);
 } catch(e){await page.screenshot({path:path.join(dir,'failure.png')});throw e} finally{await page.close()}
};
(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
 try{for(const zoom of [false,true])await run(browser,zoom)}finally{await browser.close()}
 assert.equal(digest(),report.sha256);
 assert.deepEqual(report.errors,[]);
 console.log('Jazz Combo views, contacts, sweeps and idle passed',report.sha256);
})().catch(err=>{report.failure=err.stack;console.error(err);process.exitCode=1}).finally(()=>fs.writeFileSync(path.join(dir,'stroke.json'),JSON.stringify(report,null,2)));
