const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const sharp = require('sharp');

// Solve for the least opaque source-over layer that turns cold steel
// into the lit view. The deep grille, slot lips and badge stay in the
// base image. No extra copy of the chassis is needed for any colour.
async function bayLight(frame,cold) {
  const lit = await bayPixels(frame);
  const rgba = Buffer.alloc(lit.length);
  let changed = 0;
  for (let i=0;i<lit.length;i+=4) {
    let opacity=0;
    for (let k=i;k<i+3;k++) {
      const d=lit[k]-cold[k];
      opacity=Math.max(opacity,d>0 ? d/(255-cold[k]) : d<0 ? -d/cold[k] : 0);
    }
    if (!opacity) continue;
    const alpha=rgba[i+3]=Math.ceil(255*opacity);
    for (let k=i;k<i+3;k++) rgba[k]=Math.round(cold[k]+255*(lit[k]-cold[k])/alpha);
    changed++;
  }
  assert(changed>0,'Missing V3M illumination');
  return sharp(rgba,{raw:{width:1600,height:400,channels:4}}).resize(512,128).png().toBuffer();
}

function bayPixels(frame) {
  return sharp(frame).extract({left:0,top:16,width:1600,height:400}).ensureAlpha().raw().toBuffer();
}

async function v3m({page,device,dir,raw}, {extract,tile}) {
  const {width,height}=await sharp(raw).metadata();
  assert.deepEqual([width,height],[1600,764]);
  const controls=await device.locator('.hp-control,.hp-lamps .hp-lens').evaluateAll(nodes=>{
    const box=document.querySelector('.mat .hp-body').getBoundingClientRect();
    const round=n=>+n.toFixed(4);
    const lenses={green:'BoostActive',amber:'Channel3',red:'Channel2',blue:'Channel1'};
    return Object.fromEntries(nodes.map(el=>{
      const r=el.getBoundingClientRect(),dial=el.querySelector('.hp-dial');
      const key=el.dataset.power?'Power':el.dataset.color?lenses[el.dataset.color]:
        el.dataset.lever==='override'?'Override':el.dataset.lever==='select'?'Select':
        el.dataset.parameter.replace(/_CarvinV3M$/,'');
      const point=[round(r.x+r.width/2-box.x),round(r.y+r.height/2-box.y)];
      const size=el.dataset.power?112:el.dataset.color?80:
        round(parseFloat(getComputedStyle(el.querySelector('.hp-part')).width));
      const item={point,size};
      if (dial) item.lightOffset=round(Number(dial.dataset.lightOffset));
      return [key,item];
    }));
  });
  const expected=require('../controls.json')['v3m/front'].map(spec=>{
    const [,key,mode]=spec.split(' ');
    if (mode) return mode==='override'?'Override':'Select';
    return key==='@power'?'Power':key.replace(/_CarvinV3M$/,'');
  });
  const lamps=['BoostActive','Channel3','Channel2','Channel1'];
  assert.deepEqual(Object.keys(controls).sort(),[...expected,...lamps].sort());
  assert.equal(Object.values(controls).filter(c=>Number.isFinite(c.lightOffset)).length,20);

  const tiles=[];
  for (let i=0;i<16;i++) tiles.push(tile(await extract('bar',4*i,128),i));
  const small=(input,i)=>tiles.push({input,left:(i%8)*64,top:512+Math.floor(i/8)*64});
  for (const [i,pose] of [0,12,24].entries()) small(await extract('v3-toggle',pose,64),i);
  const capture=async (frame,key,i)=>{
    const {size,point:[x,y]}=controls[key];
    const left=Math.round(x-size/2),top=Math.round(y-size/2);
    const input=await sharp(frame).extract({left,top,width:size,height:size}).resize(64,64).png().toBuffer();
    const alpha=(await sharp(input).stats()).channels[3];
    assert(alpha.min===0 && alpha.max>=250,'Empty or opaque '+key);
    small(input,i);
  };
  // Use the fixture bridge to change the real front and rear choices.
  // The workshop host echoes them to the same panel used in the client.
  const state=async (on,channel,light)=>{
    await page.evaluate(({on,channel,light})=>{
      const {instance}=window.ToneCoilArt.slots.v3m;
      const send=edit=>window.dispatchEvent(new CustomEvent('studio-edit',{detail:{instance,...edit}}));
      send({action:'bypass',value:!on});
      for (const [name,value] of Object.entries({Channel:channel,BoostActive:1,
          LedButton:Number(light!=='off'),LedColor:Number(light==='red')}))
        send({action:'choice',key:name+'_CarvinV3M',value});
    },{on,channel,light});
    await page.waitForFunction(({on,channel,light})=>{
      const body=document.querySelector('.mat .hp-body');
      return body.dataset.on===String(on) && body.dataset.illumination===light &&
        body.querySelector('.hp-override').dataset.state===String(channel) &&
        body.querySelector('[data-part=v3-power]').dataset.contact===String(on);
    },{on,channel,light});
    return device.screenshot({omitBackground:true,animations:'disabled'});
  };
  const mask=await page.addStyleTag({content:
    '#root .hp-body *{transition:none!important}'+
    '#root .hp-body > :not(.hp-lamps):not([data-power]){opacity:0!important}'});
  const dark=await state(false,0,'off');
  await capture(dark,'Power',3);
  for (const [i,key] of lamps.entries()) await capture(dark,key,5+i*2);
  for (const channel of [0,1,2]) {
    const lit=await state(true,channel,'blue');
    const active=await device.locator('.hp-lamps [data-on=true]').evaluateAll(els=>els.map(el=>el.dataset.color).sort());
    assert.deepEqual(active,['green',['blue','red','amber'][channel]].sort());
    if (!channel) { await capture(lit,'Power',4); await capture(lit,'BoostActive',6); }
    await capture(lit,'Channel'+(channel+1),12-2*channel);
  }
  await mask.evaluate(el=>el.remove());
  const hide=await page.addStyleTag({content:
    '#root .hp-body *{transition:none!important}'+
    '#root .hp-lamps,#root .hp-control{opacity:0!important}'});
  const base=await state(false,0,'off');
  const cold=await bayPixels(base);
  controls.Bay={point:[800,216],size:200,span:8,rows:2};
  for (const [i,colour] of ['off','blue','red'].entries()) {
    const input=await bayLight(await state(true,0,colour),cold);
    tiles.push({input,left:0,top:640+i*128});
  }
  await hide.evaluate(el=>el.remove());
  const sheetHeight=1024;
  await sharp({create:{width:512,height:sheetHeight,channels:4,background:'#0000'}})
    .composite(tiles).webp({quality:98,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'v3m-sheet.webp'));
  await sharp(base).resize(800,382).webp({quality:96,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'v3m-base.webp'));
  const file=path.resolve(__dirname,'../../frontend/src/modules/hardware/v3mCard.json');
  fs.writeFileSync(file,JSON.stringify({width,height,sheetHeight,controls},null,2)+'\n');
  console.log('V3M board card',Object.keys(controls).length,'parts',tiles.length,'tiles');
}
module.exports={v3m};
