// Generate the DR103's passive board view from the live workshop panel.
// All copies share a static chassis and one sheet. Only the light samples
// are rounded. The seven pointer angles are continuous at display time.
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const sharp=require('sharp');

// Find a common crop for both states of a single isolated part. Include its
// cast shadow or bloom without clipping it against adjacent controls.
async function cropPair(frames,{point:[x,y]}) {
  let radius=0;
  for (const frame of frames) {
    const {info:{width},data}=await sharp(frame).extractChannel('alpha').raw().toBuffer({resolveWithObject:true});
    for (let i=0;i<data.length;i++) if (data[i]>1)
      radius=Math.max(radius,Math.abs(i%width+.5-x),Math.abs(Math.floor(i/width)+.5-y));
  }
  assert(radius>0,'Missing plate');
  const edge=Math.ceil(radius)+2, size=edge*2;
  const left=Math.round(x)-edge,top=Math.round(y)-edge;
  const images=[];
  for(const frame of frames) {
    const cut=await sharp(frame).extract({left,top,width:size,height:size}).resize(64,64).png().toBuffer();
    const alpha=(await sharp(cut).stats()).channels[3];
    assert(alpha.min===0 && alpha.max>240,'Missing transparent margin or body');
    images.push(cut);
  }
  assert(!images[0].equals(images[1]),'Mechanism has no visible state change');
  return {size,images};
}

async function hiamp({page,device,dir,raw},{extract,tile}) {
  const {width,height}=await sharp(raw).metadata();
  const expected=require('../controls.json')['hiamp/front'].map(spec=>{
    const key=spec.split(' ')[1];
    return key==='@power'?'Power':key.replace(/_HiAmp$/,'');
  });
  const controls=await device.locator('.hp-control,.hp-lamps .hp-lens').evaluateAll(nodes=>{
    const box=document.querySelector('.mat .hp-body').getBoundingClientRect();
    const round=n=>+n.toFixed(4);
    return Object.fromEntries(nodes.map(el=>{
      const r=el.getBoundingClientRect(),dial=el.querySelector('.hp-dial');
      const key=el.dataset.power?'Power':el.classList.contains('hp-lens')?'Pilot':
        el.dataset.parameter.replace(/_HiAmp$/,'');
      const item={point:[round(r.x+r.width/2-box.x),round(r.y+r.height/2-box.y)]};
      if(dial) {
        item.size=round(parseFloat(getComputedStyle(dial.querySelector('.hp-part')).width));
        item.lightOffset=Number(dial.dataset.lightOffset??0);
      }
      return [key,item];
    }));
  });
  assert.deepEqual(Object.keys(controls).sort(),[...expected,'Pilot'].sort());
  const dials=device.locator('.hp-dial');
  const models=await dials.evaluateAll(nodes=>nodes.map(el=>el.dataset.dial));
  assert.equal(models.length,7);
  assert.equal(new Set(models).size,1,'Expected one DR103 knob family');
  const tiles=[];
  for(let i=0;i<16;i++) tiles.push(tile(await extract(models[0],4*i,128),i));

  // Measure the real sweep instead of baking an assumed 270-degree scale.
  // Bright and Power are switched through the same instance as the lamp.
  const exposed=['[data-parameter="Bright_HiAmp"]','[data-power]','.hp-lamps'];
  const pairs=exposed.map(()=>[]), angles=[];
  const mask=await page.addStyleTag({content:'#root .hp-body *{transition:none!important}'});
  const snap=()=>device.screenshot({omitBackground:true,animations:'disabled'});
  for(const index of [0,1]) {
    await page.evaluate(index=>{
      const {instance,fields}=window.ToneCoilArt.slots.hiamp;
      const send=edit=>window.dispatchEvent(new CustomEvent('studio-edit',{detail:{instance,...edit}}));
      send({action:'bypass',value:!index});
      for(const field of fields) {
        const value=field.kind==='control'?index?field.max:field.min:index;
        send({action:field.kind,key:field.key,value});
      }
    },index);
    await page.waitForFunction(index=>{
      const body=document.querySelector('.mat .hp-body');
      return body.dataset.on===String(!!index) &&
        body.querySelector('.hp-lamps .hp-lens').dataset.on===String(!!index) &&
        [...body.querySelectorAll('.hp-lever')].every(b=>b.dataset.position===String(index)) &&
        [...body.querySelectorAll('.hp-dial-hit')].every(b=>Number(b.getAttribute('aria-valuenow'))===index*10);
    },index);
    angles.push(await dials.evaluateAll(nodes=>Object.fromEntries(nodes.map(d=>[
      d.closest('button').dataset.parameter.replace(/_HiAmp$/,''),Number(d.dataset.angle)
    ]))));
    for(const [i,selector] of exposed.entries()) {
      const isolate=await page.addStyleTag({content:'#root .hp-body > :not('+selector+'){opacity:0!important}'});
      pairs[i].push(await snap());
      await isolate.evaluate(el=>el.remove());
    }
  }
  for(const key of Object.keys(angles[0])) {
    const low=angles[0][key],high=angles[1][key];
    assert(high>low,key+' did not turn');
    controls[key].arc=+(high-low).toFixed(4);
    controls[key].datum=+((high+low)/2).toFixed(4);
  }
  for(const [i,key] of ['Bright','Power','Pilot'].entries()) {
    const {size,images}=await cropPair(pairs[i],controls[key]);
    controls[key].size=size;
    for(const [n,input] of images.entries()) tiles.push({input,left:(2*i+n)*64,top:512});
  }
  const hide=await page.addStyleTag({content:'#root .hp-control,#root .hp-lamps{opacity:0!important}'});
  const base=await snap();
  await hide.evaluate(el=>el.remove());
  await mask.evaluate(el=>el.remove());
  const sheetHeight=576;
  await sharp({create:{width:512,height:sheetHeight,channels:4,background:'#0000'}})
    .composite(tiles).webp({quality:98,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'hiamp-sheet.webp'));
  await sharp(base).resize(900).webp({quality:96,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'hiamp-base.webp'));
  const config=path.resolve(__dirname,'../../frontend/src/modules/hardware/hiampCard.json');
  fs.writeFileSync(config,JSON.stringify({width,height,sheetHeight,controls},null,2)+'\n');
  console.log('Hiwatt DR103 card',Object.keys(controls).length,'parts',tiles.length,'tiles');
}
module.exports={hiamp};
