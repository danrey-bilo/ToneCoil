// Portable regression for a two-mic cabinet in the application viewport.
// Keep React and all painting code from the standalone proof. Replace only
// the gallery frame with the native dialog and the measured toolbar space.
// A second check in an actual WebView is still required before shipping.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const {pathToFileURL}=require('node:url');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const source=path.resolve(process.argv[2]||path.join(__dirname,'../../out/Satch-60/Satch-60.html'));
const dir=path.resolve(process.argv[3]||path.join(__dirname,'../../out/atelier-checks/Satch-60/dialog'));
const report=[];
const errors=[];
const fitted=[1360,820];
const turns=[[390,824],[320,960],[752,404],[992,664],[1360,820],[390,824]];
const browserOptions={channel:'chrome',headless:true,args:['--disable-background-networking']};
const settle=p=>p.evaluate(()=>new Promise(resolve=>requestAnimationFrame(()=>requestAnimationFrame(()=>resolve()))));
const position=p=>p.locator('.hp-rig').evaluateAll(nodes=>nodes.map(n=>[
  n.dataset.mic,n.dataset.capsule,n.dataset.position,n.dataset.x,n.dataset.y
]));
async function install(p){
  await p.route(/^https?:/,r=>r.abort());
  p.on('pageerror',err=>errors.push(err.message));
  p.on('requestfailed',q=>errors.push(q.url().slice(0,120)));
  p.setDefaultTimeout(6000);
  await p.goto(pathToFileURL(source).href);
  await p.locator('.proof-stage .hp-rig[data-mic=B]').waitFor();
  await p.evaluate(()=>{
    const stage=document.querySelector('.proof-stage');
    const pane=stage.querySelector('.equipment-viewport');
    const dialog=document.createElement('dialog');
    const head=document.createElement('div');
    dialog.className='equipment-dialog';
    head.className='inspector-actions';
    head.setAttribute('aria-hidden','true');
    const rules=document.createElement('style');
    rules.textContent='.equipment-dialog>.inspector-actions{height:51px;margin:0}'+
      '@media(max-width:500px){.equipment-dialog>.inspector-actions{height:86px}}';
    document.head.append(rules);
    stage.removeAttribute('class');
    stage.append(dialog);
    dialog.append(head,pane);
    dialog.showModal();
  });
  await settle(p);
}
async function inspect(p,letter){
  return p.locator('.equipment-viewport').evaluate((v,letter)=>{
    const box=v.getBoundingClientRect();
    const face=v.querySelector('.equipment-body').getBoundingClientRect();
    const mark=v.querySelector('.hp-rig[data-mic='+letter+'] .hp-contact').getBoundingClientRect();
    const cx=mark.left+mark.width/2,cy=mark.top+mark.height/2;
    const tips=[];
    for(const canvas of v.querySelectorAll('.hp-lead [data-layer=sheath]')){
      const b=canvas.getBoundingClientRect();
      const row=Math.floor((innerHeight-.5-b.y)*canvas.height/b.height);
      const rgba=canvas.getContext('2d').getImageData(0,row,canvas.width,1).data;
      const xs=[];
      for(let i=3;i<rgba.length;i+=4){
        if(rgba[i]<125)continue;
        const x=b.x+((i-3)/4+.5)*b.width/canvas.width;
        if(x>box.left&&x<box.right)xs.push(x/innerWidth);
      }
      if(xs.length)tips.push({id:canvas.parentNode.dataset.lead,lo:xs[0],hi:xs.at(-1)});
    }
    return {letter,w:innerWidth,h:innerHeight,dpr:devicePixelRatio,tips,
      zoom:v.dataset.magnified==='true',visible:cx>=box.left&&cx<box.right&&cy>=box.top&&cy<box.bottom,
      cx,cy,width:box.width,height:box.height,faceW:face.width,faceH:face.height,end:box.bottom,
      excess:v.scrollHeight-v.clientHeight};
  },letter);
}
async function edge(p,view){
  const read=async()=>sharp(await p.screenshot({
    // Eight CSS rows are an integral number of pixels at all test scales.
    clip:{x:0,y:view.h-8,width:view.w,height:8}
  })).removeAlpha().raw().toBuffer({resolveWithObject:true});
  // Compare the final composited image, not just the hidden canvas. A large
  // canvas still loses the last pixel when a parent rounds the clip down.
  const a=await read();
  const hide=await p.addStyleTag({content:'.equipment-dialog .hp-lead {visibility:hidden!important}'});
  let b;
  try {await settle(p);b=await read();}
  finally {await hide.evaluate(s=>s.remove());}
  assert.deepEqual(a.info,b.info);
  const {width:w,height:h}=a.info;
  for(const tip of view.tips){
    const from=Math.max(0,Math.floor(w*tip.lo)-2),to=Math.min(w,Math.ceil(w*tip.hi)+3);
    tip.contrast=[];
    for(let n=1;n<=4;n++){
      let maximum=0;
      for(let i=((h-n)*w+from)*3;i<((h-n)*w+to)*3;i++)
        maximum=Math.max(maximum,Math.abs(a.data[i]-b.data[i]));
      tip.contrast.push(maximum);
    }
    assert(tip.contrast[0]>=2,'Cut at the window edge '+JSON.stringify(view));
  }
}
async function check(p,letter,saved){
  await settle(p);
  const view=await inspect(p,letter);
  report.push(view);
  const info=JSON.stringify(view);
  assert(view.visible&&view.zoom,info);
  assert(Math.abs(view.end-view.h)<.81,info);
  if(view.faceW>view.w+1)assert(Math.abs(view.width-view.w)<.81,info);
  if(view.faceH<view.height-1)assert.equal(view.excess,0,info);
  if(view.w<500)assert(view.tips.some(t=>t.id===letter),info);
  assert.deepEqual(await position(p),saved);
  if(view.tips.length)await edge(p,view);
}
async function run(browser,deviceScaleFactor){
  const p=await browser.newPage({viewport:{width:fitted[0],height:fitted[1]},deviceScaleFactor,locale:'ru-RU'});
  try{
    await install(p);
    const saved=await position(p);
    assert.equal(saved.length,2);
    for(const mic of ['A','B']){
      await p.setViewportSize({width:fitted[0],height:fitted[1]});
      await p.locator('.hp-rig[data-mic='+mic+']').focus();
      await p.keyboard.press('z');
      await check(p,mic,saved);
      for(const [width,height] of turns){
        await p.setViewportSize({width,height});
        await check(p,mic,saved);
      }
      await p.keyboard.press('z');
      await settle(p);
    }
  }catch(err){
    await p.screenshot({path:path.join(dir,'failed-'+deviceScaleFactor+'.png')});
    throw err;
  }finally{await p.close();}
}
(async()=>{
  fs.mkdirSync(dir,{recursive:true});
  sharp.concurrency(1);
  const browser=await chromium.launch(browserOptions);
  try{
    for(const scale of [1,1.25,1.5,2])await run(browser,scale);
    assert.deepEqual(errors,[]);
    const rows=report.flatMap(v=>v.tips.map(t=>t.contrast[0]));
    assert(rows.length>=32);
    console.log(report.length,'views •',rows.length,'lead exits • minimum contrast',Math.min(...rows));
  }finally{
    await browser.close();
    fs.writeFileSync(path.join(dir,'edges.json'),JSON.stringify(report,null,2));
  }
})().catch(err=>{console.error(err.stack?.slice(0,1400));process.exitCode=1;});
