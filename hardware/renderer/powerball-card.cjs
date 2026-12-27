const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const sharp=require('sharp');

const lamps=['Clean','Crunch','LoLead','HiLead'];
const expected=require('../controls.json')['powerball/front'].map(item=>{
  const key=item.split(' ')[1];
  return key==='@power'?'Power':key.replace(/_GermanGain$/,'');
});

// Keep the perforations, badge and unpowered tubes on the chassis. Solve
// for the translucent light that remains after the grille has occluded it.
async function grille(base,lit,width,height) {
  const pixels=image=>sharp(image).ensureAlpha().raw().toBuffer();
  const cold=await pixels(base),warm=await pixels(lit),data=Buffer.alloc(cold.length);
  let count=0,lastRow=0;
  for(let i=0;i<cold.length;i+=4) {
    let opacity=0;
    for(let k=i;k<i+3;k++) {
      const d=warm[k]-cold[k];
      opacity=Math.max(opacity,d>0?d/(255-cold[k]):d<0?-d/cold[k]:0);
    }
    if(!opacity) continue;
    const alpha=data[i+3]=Math.ceil(255*opacity);
    for(let k=i;k<i+3;k++) data[k]=Math.round(cold[k]+255*(warm[k]-cold[k])/alpha);
    lastRow=Math.floor(i/(4*width));
    count++;
  }
  assert(count>0,'Missing Powerball valve illumination');
  const size=width/8,rows=Math.ceil((lastRow+1)/size);
  const input=await sharp(data,{raw:{width,height,channels:4}})
    .extract({left:0,top:0,width,height:size*rows}).resize(512,64*rows).png().toBuffer();
  return {input,layout:{point:[width/2,size*rows/2],size,span:8,rows}};
}

// Measure a common square for both poses. Isolating one part at a time
// prevents light from neighbouring LEDs or duplicates of adjacent bezels.
async function bakePair(key,control,frames,tiles) {
  const [x,y]=control.point.map(Math.round);
  let half=0;
  for(const frame of frames) {
    const {info:{width},data}=await sharp(frame).extractChannel('alpha').raw().toBuffer({resolveWithObject:true});
    for(let i=0;i<data.length;i++) if(data[i]>1)
      half=Math.max(half,Math.abs(i%width+.5-x),Math.abs(Math.floor(i/width)+.5-y));
  }
  assert(half>0,'Missing Powerball part '+key);
  half=Math.ceil(half)+2;
  const size=control.size=half*2;
  const crop={left:x-half,top:y-half,width:size,height:size};
  const pair=[];
  for(const [pose,frame] of frames.entries()) {
    const input=await sharp(frame).extract(crop).resize(64,64).png().toBuffer();
    const alpha=(await sharp(input).stats()).channels[3];
    assert(alpha.min===0 && alpha.max>240,'Incomplete Powerball part '+key);
    pair.push(input);
    const i=control.frame+pose;
    tiles.push({input,left:(i%8)*64,top:512+Math.floor(i/8)*64});
  }
  assert(!pair[0].equals(pair[1]),'Unchanged Powerball part '+key);
}

async function powerball({page,device,dir,raw},{extract,tile}) {
  const {width,height}=await sharp(raw).metadata();
  assert.equal(width,1600);
  const controls=await device.locator('.hp-control,.hp-lamps .hp-lens:nth-child(-n+4)').evaluateAll((nodes,lamps)=>{
    const box=document.querySelector('.mat .hp-body').getBoundingClientRect();
    const round=n=>+n.toFixed(4);
    return Object.fromEntries(nodes.map(el=>{
      const r=el.getBoundingClientRect(),dial=el.querySelector('.hp-dial');
      const key=el.dataset.power?'Power':el.matches('.hp-lens')?lamps.shift():
        el.dataset.parameter.replace(/_GermanGain$/,'');
      const item={point:[round(r.x+r.width/2-box.x),round(r.y+r.height/2-box.y)]};
      if(dial) {
        item.size=round(parseFloat(getComputedStyle(dial.querySelector('.hp-part')).width));
        item.lightOffset=Number(dial.dataset.lightOffset??0);
      }
      return [key,item];
    }));
  },lamps);
  assert.deepEqual(Object.keys(controls).sort(),[...expected,...lamps].sort());
  const dials=device.locator('.hp-dial');
  assert.deepEqual(await dials.evaluateAll(nodes=>nodes.map(el=>el.dataset.dial)),Array(17).fill('power-spear'));
  const switches=expected.filter(key=>!('lightOffset' in controls[key]));
  assert.equal(switches.length,8);
  const parts=[...switches,...lamps];
  const frames=Object.fromEntries(parts.map((key,i)=>{
    controls[key].frame=2*i;
    return [key,[]];
  }));
  const snap=async selectors=>{
    const css=selectors.map(s=>'#root .hp-body '+s).join(',')+'{opacity:0!important}';
    const mask=await page.addStyleTag({content:css});
    try {return await device.screenshot({omitBackground:true,animations:'disabled'});}
    finally {await mask.evaluate(el=>el.remove());}
  };
  const lampFrame=i=>snap(['> :not(.hp-lamps)','.hp-lamps > :not(:nth-child('+(i+1)+'))']);
  const angles=[],chassis=[];
  // Stage all four channels and the unpowered state through the workshop
  // bridge. Keep V1–V4 in the base as they have no fault input.
  for(const mode of [-1,3,0,1,2]) {
    await page.evaluate(mode=>{
      const {instance,fields}=window.ToneCoilArt.slots.powerball;
      const send=edit=>window.dispatchEvent(new CustomEvent('studio-edit',{detail:{instance,...edit}}));
      send({action:'bypass',value:mode<0});
      for(const field of fields) {
        const key=field.key;
        const value=field.kind==='control'?mode<0?field.min:field.max:
          key==='Channel_GermanGain'?Number(mode>=2):
          key==='LoHiGain_GermanGain'?Number(mode>=0 && mode%2===1):Number(mode>=0);
        send({action:field.kind,key,value});
      }
    },mode);
    await page.waitForFunction(mode=>{
      const body=document.querySelector('.mat .hp-body');
      return body.dataset.on===String(mode>=0) &&
        [...body.querySelectorAll('.hp-lamps .hp-lens')].every((el,i)=>el.dataset.on===String(i===mode));
    },mode);
    if(mode<0 || mode===3) {
      await page.waitForTimeout(500);
      const pose=Number(mode>=0);
      assert.deepEqual(await device.locator('.hp-control[data-position]').evaluateAll(nodes=>
        nodes.map(el=>Number(el.dataset.position))),Array(8).fill(pose));
      angles.push(await dials.evaluateAll(nodes=>Object.fromEntries(nodes.map(el=>[
        el.closest('button').dataset.parameter.replace(/_GermanGain$/,''),Number(el.dataset.angle)
      ]))));
      chassis.push(await snap(['> .hp-control','.hp-lamps > :nth-child(-n+4)']));
      for(const key of switches) {
        const selector=key==='Power'?'[data-power]':'[data-parameter="'+key+'_GermanGain"]';
        frames[key].push(await snap(['> :not('+selector+')']));
      }
    }
    for(const [i,key] of lamps.entries()) if(mode<0 || mode===i) frames[key].push(await lampFrame(i));
  }
  const tiles=[];
  for(let i=0;i<16;i++) tiles.push(tile(await extract('power-spear',4*i,128),i));
  for(const [key,low] of Object.entries(angles[0])) {
    const high=angles[1][key];
    assert(high>low,key+' did not turn');
    controls[key].arc=+(high-low).toFixed(4);
    controls[key].datum=+((high+low)/2).toFixed(4);
  }
  for(const key of parts) await bakePair(key,controls[key],frames[key],tiles);
  const {input,layout}=await grille(chassis[0],chassis[1],width,height);
  controls.Valves={...layout,frame:24};
  tiles.push({input,left:0,top:704});
  const sheetHeight=704+64*layout.rows;
  await sharp({create:{width:512,height:sheetHeight,channels:4,background:'#0000'}})
    .composite(tiles).webp({quality:98,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'powerball-sheet.webp'));
  await sharp(chassis[0]).resize(900).webp({quality:96,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'powerball-base.webp'));
  const config=path.resolve(__dirname,'../../frontend/src/modules/hardware/powerballCard.json');
  fs.writeFileSync(config,JSON.stringify({width,height,sheetHeight,controls},null,2)+'\n');
  console.log('Powerball E645 card',Object.keys(controls).length,'parts',tiles.length,'tiles');
}
module.exports={powerball};
