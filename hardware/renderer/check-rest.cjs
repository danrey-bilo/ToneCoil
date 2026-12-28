// Check each newly rebuilt instrument offline, in standard and enlarged
// views, and prove that leaving the view releases its canvas backing stores.
// node check-rest.cjs out/OD-1/OD-1.html out/atelier-checks/od-rest
const path=require('node:path');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const {pathToFileURL}=require('node:url');
const {chromium}=require('playwright-core');
const [, ,source,directory]=process.argv;
const out=path.resolve(directory);
const url=pathToFileURL(path.resolve(source)).href;
fs.mkdirSync(out,{recursive:true});
async function check(p,ratio){
  const handles='.proof-stage .hp-body .hp-control canvas[data-painted=true]';
  const face=p.locator('.proof-stage .hp-body');
  const enter=async()=>{
    await face.waitFor();
    await p.locator(handles).first().waitFor();
    await p.evaluate(()=>document.fonts.ready);
    await p.waitForTimeout(510);
  };
  const faults=[];
  p.on('pageerror',err=>faults.push(err.message));
  p.on('requestfailed',q=>faults.push(q.url().slice(0,84)));
  await p.route(/^https?:/,r=>r.abort());
  await p.goto(url);await enter();
  const views=[];
  for(const zoom of [false,true]){
    if(zoom){await p.keyboard.press('z');await enter();}
    const canvases=p.locator(handles);
    const count=await canvases.count();
    assert(count>0);
    const dial=face.locator('.hp-dial-hit').first();
    const instrument=await face.getAttribute('data-hardware-id');
    const capture=await p.evaluateHandle(selector=>{
      const all=[...document.querySelectorAll(selector)];
      const counts=all.map(()=>0);
      all.forEach((canvas,i)=>{
        const ctx=canvas.getContext('2d'),clear=ctx.clearRect;
        ctx.clearRect=function(...args){counts[i]++;return clear.apply(this,args)};
      });
      return {counts,all};
    },handles);
    const stop=async()=>{
      await capture.evaluate(c=>c.counts.fill(0));
      await p.waitForTimeout(548);
      const counts=await capture.evaluate(c=>c.counts.slice());
      assert(counts.every(n=>n===0),instrument+' idle repaints '+counts);
      return counts;
    };
    const limits=await canvases.evaluateAll(nodes=>nodes.map(c=>[c.width,c.height]));
    const idle=await stop();
    let moved=[];
    if(await dial.count()){
      const key=Number(await dial.getAttribute('aria-valuenow'))===Number(await dial.getAttribute('aria-valuemin'))?'End':'Home';
      await dial.press(key);await p.waitForTimeout(382);
      moved=await capture.evaluate(c=>c.counts.slice());
      assert(moved.some(n=>n>0),'pointer did not move');
      if(['od-1','ds-1','metal-zone','tube-driver','ultimate-octave','shimmer','jvm410hjs','sj50','v3m','california-tweed','mark-iic-plus','mark-v','triple-crown'].includes(instrument))assert.equal(moved.filter(n=>n>0).length,1,'idle neighbour repainted');
      await stop();await dial.evaluate(e=>e.blur());
    }
    const pad=face.locator('.hp-pad,.hp-foot[data-power=true]');
    if(await pad.count()&&!zoom){
      await pad.click();await p.waitForTimeout(359);
      await stop();await pad.evaluate(e=>e.blur());
    }
    // The short head has no legacy skin. Leaving the front for its
    // real rear control panel disposes the complete set of front surfaces.
    const flip=['mark-iic-plus','mark-v','triple-crown'].includes(instrument);
    await p.keyboard.press(flip?'r':'1');await p.waitForTimeout(315);
    if(flip)assert.equal(await face.getAttribute('data-side'),'rear');
    const released=await capture.evaluate(c=>c.all.every(e=>!e.isConnected&&e.width===0&&e.height===0));
    assert(released,'Canvas resources retained after switching');
    await capture.dispose();
    views.push({instrument,ratio,zoom,idle,limits,moved,released});
    console.log(JSON.stringify(views.at(-1)));
    await p.keyboard.press(flip?'f':'2');await enter();
    if(flip)assert.equal(await face.getAttribute('data-side'),'front');
    assert.equal(await canvases.count(),count,'missing surfaces after remount');
    assert.equal(await face.locator('canvas[data-failed=true]').count(),0);
  }
  assert.deepEqual(faults,[]);
  return views;
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
  const data=[];
  try{
    for(const ratio of [1,1.25,1.5,2]){
      const p=await browser.newPage({viewport:{width:1380,height:871},deviceScaleFactor:ratio,locale:'ru-RU'});
      p.setDefaultTimeout(6100);
      data.push(...await check(p,ratio));
      await p.close();
    }
  }finally{await browser.close();}
  fs.writeFileSync(path.join(out,'idle.json'),JSON.stringify(data,null,2)+'\n');
})().catch(err=>{console.error(err.stack?.slice(0,1050));process.exitCode=1;});
