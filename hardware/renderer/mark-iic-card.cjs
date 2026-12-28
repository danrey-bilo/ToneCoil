// Make a miniature from the same workshop poses. Its base never contains
// a needle, numeral, moving cap, lever or lit bulb.
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const sharp=require('sharp');
const slug='mark-iic-plus';

async function markIIC({page,device,dir,raw},{extract,tile}) {
  const {width,height}=await sharp(raw).metadata();
  const geometry=await device.evaluate(body=>{
    const rect=body.getBoundingClientRect();
    const round=n=>+n.toFixed(5);
    function measure(node) {
      const r=node.getBoundingClientRect();
      return {point:[round(r.x+r.width/2-rect.x),round(r.y+r.height/2-rect.y)]};
    }
    const parts={};
    for (const el of body.querySelectorAll('.hp-control')) {
      const key=el.dataset.power?'Power':el.dataset.parameter.split('_')[0];
      const dial=el.querySelector('.hp-dial');
      const push=el.querySelector('.hp-push-shell');
      const item=measure(push||el);
      if(dial) {
        item.size=round(parseFloat(getComputedStyle(dial.querySelector('.hp-part')).width));
        item.lightOffset=Number(dial.dataset.lightOffset??0);
      }
      parts[key]=item;
    }
    parts.Jewel=measure(body.querySelector('.hp-lamps .hp-lens'));
    return {parts,ratio:rect.width/1800};
  });
  const {parts,ratio}=geometry;
  assert.equal(Object.keys(parts).length,21);
  const scope='#root .mat .hp-body';
  const capture=async (visible,css='')=>{
    const mask=await page.addStyleTag({content:
      scope+' > :not('+visible+'){opacity:0!important}'+css});
    try {
      return await device.screenshot({omitBackground:true,animations:'disabled'});
    } finally {await mask.evaluate(el=>el.remove());}
  };
  const base=await capture('.hp-face');
  const tiles=[];
  const setPose=async on=>{
    await page.evaluate(on=>{
      const {instance,fields}=window.ToneCoilArt.slots['mark-iic-plus'];
      const send=edit=>window.dispatchEvent(new CustomEvent('studio-edit',{detail:{instance,...edit}}));
      send({action:'bypass',value:!on});
      for (const field of fields) {
        const action=field.kind;
        send({key:field.key,action,value:action==='control'?5:Number(on)});
      }
    },on);
    await page.waitForTimeout(330);
  };
  function region(item,side){
    const size=Math.round(side*ratio/2)*2;
    const [x,y]=item.point.map(Math.round);
    return {width:size,height:size,left:x-size/2,top:y-size/2};
  }
  async function cell(selector,keys,index,side,on){
    const part=await capture(selector);
    const crop=region(parts[keys[0]],side);
    const input=await sharp(part).extract(crop).resize(64,64).png().toBuffer();
    const alpha=(await sharp(input).stats()).channels[3];
    assert(alpha.min===0 && alpha.max>180,'Empty card part '+selector);
    for(const key of keys) {
      parts[key].size=crop.width;
      parts[key].frame=index;
    }
    const k=index+Number(on);
    tiles.push({input,top:512+Math.floor(k/8)*64,left:(k%8)*64});
  }
  for(const on of [false,true]){
    await setPose(on);
    const state=await device.locator('.hp-lamps .hp-lens').getAttribute('data-on');
    assert.equal(state,String(on));
    await cell('[data-parameter^="Bright1_"]',
      ['Bright1','TrebleShift','BassShift','Deep','Lead','Bright2'],0,84,on);
    await cell('[data-parameter^="Eq_"]',['Eq'],2,112,on);
    await cell('[data-power]',['Power'],4,110,on);
    if(on) {
      await cell('[data-parameter^="Band80Hz_"]',
        [80,240,750,2200,6600].map(f=>'Band'+f+'Hz'),6,91,false);
      await cell('.hp-lamps',['Jewel'],7,129,false);
    }
  }
  for(const i of [0,2,4])assert(!tiles[i/2].input.equals(tiles[3+i/2].input),'Missing switch pose');
  const digits=await capture('[data-parameter^="Volume_"]',scope+' canvas{visibility:hidden!important}');
  const overlay=await sharp(digits).extract(region(parts.Volume,101*2.08)).resize(128,128).png().toBuffer();
  for(let i=0;i<16;++i){
    const knob=await extract('skirted',i*4,128);
    const input=await sharp(knob).composite([{input:overlay}]).png().toBuffer();
    tiles.push(tile(input,i));
  }
  const sheetHeight=576;
  await sharp({create:{width:512,height:sheetHeight,channels:4,background:'#0000'}})
    .composite(tiles).webp({quality:97,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,slug+'-sheet.webp'));
  await sharp(base).resize(600).webp({quality:96,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,slug+'-base.webp'));
  const file=path.resolve(__dirname,'../../frontend/src/modules/hardware/markIICCard.json');
  fs.writeFileSync(file,JSON.stringify({width,height,sheetHeight,throw:124*.8*ratio,controls:parts},null,2)+'\n');
}
module.exports={markIIC};
