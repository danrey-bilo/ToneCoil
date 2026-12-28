// Author once in Chromium. A board with 20 units should still display just
// ordinary images and shared textures, never a hidden editor or live canvas.
const {boardLayers}=require('./board-layers.cjs');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const path=require('node:path');
const fs=require('node:fs');
const {pathToFileURL}=require('node:url');
const assert=require('node:assert/strict');

const root=path.resolve(__dirname,'../..');
const output=path.join(root,'hardware/art/cards');
const workshop=path.join(root,'out/Atelier');
const src=path.join(root,'hardware/fixtures');
const json=filename=>JSON.parse(fs.readFileSync(filename,'utf8'));
const choose=process.argv.slice(2);
const models=fs.readdirSync(src).filter(f=>f.endsWith('.json')).sort().map(f=>[path.basename(f,'.json'),json(path.join(src,f))]);
const registry=Object.fromEntries(models.map(([slug,model])=>[model.id,slug]));
assert.equal(Object.keys(registry).length,models.length,'Two models have the same ID');
for(const id of choose)assert(models.some(([name])=>name===id),'Unknown module '+id);
fs.mkdirSync(output,{recursive:true});

const studioCSS=`#root,html,body,#root .atelier,#root .work-area,#root .stage,#root .mat{
  background:transparent!important;display:block!important;position:static!important;
  margin:0!important;padding:0!important;overflow:visible!important;
}
#root .main-head,#root .sub-head,#root .shelf,#root .properties,
#root .desk-tools,#root .note,#root .equipment-mic-area,#root .hp-hint,#root .tw-readout {display:none!important;}
#root .mat > .mic-stage {display:block!important;}
#root .mat > .mic-stage > :not(.equipment-viewport) {display:none!important;}
#root .mat > .mic-stage > .equipment-viewport > .equipment-body,
#root .mat > .equipment-viewport > .equipment-body {--magnified-width:min(1600px,calc(1360px * var(--art-ratio)))!important;}
#root .mat .tw-panel {--tw-size:min(1600px,calc(1360px * var(--tw-ratio)))!important;width:var(--tw-size);}
#root .hp-face,#root .hp-baffle,#root .hp-combo,#root .tw-hardware,#root .equipment-body {filter:none!important;}
`.replace(/^\s+|\s+$/g,'');

// Store only the visible side clearance of individually checked cards.
// Reading pixels belongs in the asset build, never in the React graph.
async function measureCard(data){
  const {data:rgba,info:{width,height}}=await sharp(data).ensureAlpha().raw().toBuffer({resolveWithObject:true});
  let margin=0;
  const solid=(x,y)=>rgba[(y*width+x)*4+3]>=245;
  // Include mono, both stereo lanes and their antialias neighbours.
  for(let y=Math.floor(height*.20);y<=height*.80;y++){
    let left=0,right=width-1;
    while(left<width&&!solid(left,y))left++;
    while(right>=0&&!solid(right,y))right--;
    assert(left<=right,'No solid body at row '+y);
    margin=Math.max(margin,left,width-1-right);
  }
  assert(margin<.30*width);
  return {width,height,margin};
}

const contactPath=path.join(root,'frontend/src/modules/hardware/cardContacts.json');
const contacts=json(contactPath);
async function generate(){
  const browser=await chromium.launch({channel:process.env.TC_BROWSER??'chrome',headless:true,
    args:['--disable-background-networking']});
  try{
    const page=await browser.newPage({viewport:{width:1680,height:1440},reducedMotion:'reduce'});
    const errors=[];
    page.on('pageerror',e=>errors.push(e.message));
    page.on('console',e=>{if(e.type()==='error')errors.push(e.text().slice(0,200));});
    await page.route(/https?:\/\//,route=>route.abort());
    page.setDefaultTimeout(30000);
    for(const [name,slot] of models) {
      if(choose.length && !choose.includes(name))continue;
      const eq=slot.panel.equipment;
      const cabinet=eq.kind==='combo'||eq.kind==='cabinet';
      const url=pathToFileURL(path.join(workshop,'index.html')).href+'#'+name+'/'+(cabinet?'mics':'front');
      // Navigating to a new fragment alone does not remount React.
      await page.goto('about:blank');
      await page.goto(url);
      await page.addStyleTag({content:studioCSS});
      const device=page.locator('.mat>.equipment-viewport>.equipment-body,.mat>.mic-stage>.equipment-viewport>.equipment-body,.mat>.tw-panel');
      await device.waitFor();
      assert.equal(await page.locator('.shelf [aria-current=true]').getAttribute('data-entry'),name);
      if(cabinet)assert.equal(await page.locator('.hp-baffle').count(),1,name);
      await page.evaluate(async()=>{
        await document.fonts.ready;
        await Promise.all(Array.from(document.images).filter(i=>i.complete).map(i=>i.decode().catch(()=>{})));
      });
      // Allow the detached, shared atlas image and SVG resources to finish.
      try { await page.waitForFunction(()=>{
        const host=document.querySelector('.tw-hardware')?.shadowRoot??document.querySelector('.mat');
        return [...host.querySelectorAll('canvas[data-hardware]')].every(c=>{
          if(c.dataset.painted!=='true'||c.dataset.failed) return false;
          const ctx=c.getContext('2d');
          try{
            const bytes=ctx.getImageData(0,0,c.width,c.height).data;
            return bytes.some((v,i)=>i%4===3&&v>128);
          }catch{return c.width>0;} // file:// can make the canvas write-only.
        });
      }); } catch(error) {
        const status=await page.evaluate(()=>{
          const host=document.querySelector('.tw-hardware')?.shadowRoot??document.querySelector('.mat');
          return [...host.querySelectorAll('canvas[data-hardware]')].map(c=>[
            c.width,c.offsetWidth,c.dataset.hardware,c.dataset.painted,c.dataset.failed,c.dataset.pose
          ]);
        });
        console.error('Atlas readiness',name,JSON.stringify(status),errors);
        throw error;
      }
      await page.waitForTimeout(330);
      const rect=await device.boundingBox();
      assert(rect&&Math.max(rect.width,rect.height)>1200,name+' was not captured at full zoom');
      const raw=await device.screenshot({omitBackground:true,animations:'disabled'});
      const {data,info}=await sharp(raw).resize(600,500,{fit:'inside',withoutEnlargement:true})
        .webp({quality:95,alphaQuality:99,smartSubsample:true,effort:5}).toBuffer({resolveWithObject:true});
      const stats=await sharp(data).stats();
      assert.equal(stats.channels.length,4,name+' needs transparency');
      assert(stats.channels[3].min<30 && stats.channels[3].max===255 && stats.channels[3].mean>80,
        name+' empty or opaque capture');
      assert.deepEqual(errors,[]);
      await boardLayers(name,{page,device,raw,info});
      assert.deepEqual(errors,[]);
      if(Object.hasOwn(contacts,slot.id))Object.assign(contacts[slot.id],await measureCard(data));
      fs.writeFileSync(path.join(output,name+'.webp'),data);
      fs.copyFileSync(path.join(output,name+'.webp'),path.join(workshop,'assets/hardware/cards',name+'.webp'));
      console.log(name,info.width+'×'+info.height,info.size);
    }
    fs.writeFileSync(contactPath,JSON.stringify(contacts,null,2)+'\n');
    if(models.every(([slug])=>fs.existsSync(path.join(output,slug+'.webp')))) {
      const ids=path.join(root,'frontend/src/modules/hardware/cards.json');
      fs.writeFileSync(ids,JSON.stringify(registry,null,2)+'\n');
    }
  } finally {await browser.close();}
}
fs.mkdirSync(path.join(workshop,'assets/hardware/cards'),{recursive:true});
generate().catch(e=>{console.error(e);process.exitCode=1;});
