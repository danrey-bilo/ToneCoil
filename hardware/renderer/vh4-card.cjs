// Collect the VH4's nine switches from the real panel. The four
// momentary channel keys display one shared selection.
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const sharp=require('sharp');

const parts=require('../controls.json')['vh4/front'].map(spec=>{
  const [type,key,option]=spec.split(' ');
  const name=option!==undefined?'Channel'+(Number(option)+1):key==='@power'?'Power':key.replace(/_Diezel$/,'');
  const selector=key==='@power'?'[data-power]':'[data-parameter="'+key+'"]';
  return {type,name,option:Number(option??0),selector:selector+(option!==undefined?'[data-option="'+option+'"]':'')};
});
const switches=parts.filter(part=>part.type==='switch');

// Use a single crop for both poses. Include the shadows at the two
// extremes of lever travel and the full halo of a selected channel.
async function bakePair(key,item,frames,tiles) {
  assert.equal(frames.length,2,key+' end stops');
  const [x,y]=item.point.map(Math.round);
  let radius=0;
  for(const frame of frames){
    const {info:{width},data}=await sharp(frame).extractChannel('alpha').raw().toBuffer({resolveWithObject:true});
    for(let i=0;i<data.length;i++) if(data[i]>1)
      radius=Math.max(radius,Math.abs(i%width+.5-x),Math.abs(Math.floor(i/width)+.5-y));
  }
  assert(radius>0,'Missing VH4 part '+key);
  const half=Math.ceil(radius)+2;
  const size=item.size=2*half;
  const crop={left:x-half,top:y-half,width:size,height:size};
  const pair=[];
  for(const [pose,frame] of frames.entries()){
    const input=await sharp(frame).extract(crop).resize(64,64).png().toBuffer();
    const alpha=(await sharp(input).stats()).channels[3];
    assert(alpha.min===0 && alpha.max>240,'Incomplete VH4 part '+key);
    pair.push(input);
    const i=item.frame+pose;
    tiles.push({input,left:(i%8)*64,top:512+Math.floor(i/8)*64});
  }
  assert(!pair[0].equals(pair[1]),'Unchanged VH4 part '+key);
}

async function vh4({page,device,dir,raw},{extract,tile}){
  const {width,height}=await sharp(raw).metadata();
  assert.deepEqual([width,height],[1600,760]);
  const controls=await device.locator('.hp-control').evaluateAll(nodes=>{
    const box=document.querySelector('.mat .hp-body').getBoundingClientRect();
    const round=n=>+n.toFixed(4);
    return Object.fromEntries(nodes.map(el=>{
      const {x,y,width,height}=el.getBoundingClientRect();
      const {parameter,power,option}=el.dataset;
      const key=power?'Power':option!==undefined?'Channel'+(Number(option)+1):parameter.replace(/_Diezel$/,'');
      const item={point:[round(x+width/2-box.x),round(y+height/2-box.y)]};
      const dial=el.querySelector('.hp-dial');
      if(dial) {
        item.size=round(parseFloat(getComputedStyle(dial.querySelector('.hp-part')).width));
        item.lightOffset=Number(dial.dataset.lightOffset??0);
      }
      return [key,item];
    }));
  });
  assert.deepEqual(Object.keys(controls).sort(),parts.map(item=>item.name).sort());
  const dials=device.locator('.hp-dial');
  assert.deepEqual(await dials.evaluateAll(nodes=>nodes.map(el=>el.dataset.dial)),Array(23).fill('vh-dial'));
  assert.equal(switches.length,9);
  const frames=Object.fromEntries(switches.map(({name},i)=>{
    controls[name].frame=2*i;
    return [name,[]];
  }));
  const snap=async rule=>{
    const mask=await page.addStyleTag({content:'#root .hp-body > '+rule+'{opacity:0!important}'});
    try {return await device.screenshot({omitBackground:true,animations:'disabled'});}
    finally {await mask.evaluate(el=>el.remove());}
  };
  const base=await snap('.hp-control');
  const angles=[];
  // Capture the dark channel keys in bypass and light each one through
  // the workshop bridge. Bright and Power need just their two end stops.
  for(const mode of [-1,0,1,2,3]){
    await page.evaluate(mode=>{
      const {instance,fields}=window.ToneCoilArt.slots.vh4;
      const send=edit=>window.dispatchEvent(new CustomEvent('studio-edit',{detail:{instance,...edit}}));
      send({action:'bypass',value:mode<0});
      for(const field of fields){
        const key=field.key;
        const value=field.kind==='control'?mode<0?field.min:field.max:
          key==='ChannelSwitch_Diezel'?Math.max(0,mode):Number(mode>=0);
        send({action:field.kind,key,value});
      }
    },mode);
    await page.waitForFunction(mode=>{
      const body=document.querySelector('.mat .hp-body');
      return body.dataset.on===String(mode>=0) &&
        [...body.querySelectorAll('.hp-lever,[data-power]')].every(el=>Number(el.dataset.position)===Number(mode>=0)) &&
        [...body.querySelectorAll('.hp-dial-hit')].every(el=>Number(el.getAttribute('aria-valuenow'))===(mode<0?0:10)) &&
        [...body.querySelectorAll('.hp-channel')].every(el=>
          el.querySelector('.hp-lens').dataset.on===String(Number(el.dataset.option)===mode));
    },mode);
    if(mode<=0) angles.push(await dials.evaluateAll(nodes=>Object.fromEntries(nodes.map(el=>[
      el.closest('button').dataset.parameter.replace(/_Diezel$/,''),Number(el.dataset.angle)
    ]))));
    for(const {name,selector,option} of switches)
      if(mode<0 || mode===option) frames[name].push(await snap(':not('+selector+')'));
  }
  for(const [key,low] of Object.entries(angles[0])){
    const high=angles[1][key];
    assert.equal(high-low,270,key+' sweep');
    controls[key].arc=high-low;
    controls[key].datum=+((high+low)/2).toFixed(4);
  }
  const tiles=[];
  for(let i=0;i<16;i++) tiles.push(tile(await extract('vh-dial',4*i,128),i));
  for(const {name} of switches) await bakePair(name,controls[name],frames[name],tiles);
  const sheetHeight=512+Math.ceil(switches.length*2/8)*64;
  const webp={quality:98,alphaQuality:100,smartSubsample:true,effort:5};
  await sharp({create:{width:512,height:sheetHeight,channels:4,background:'#0000'}})
    .composite(tiles).webp(webp).toFile(path.join(dir,'vh4-sheet.webp'));
  // Keep the 40:19 aspect ratio exact so the base aligns with the SVG.
  await sharp(base).resize(960).webp({...webp,quality:96}).toFile(path.join(dir,'vh4-base.webp'));
  const config=path.resolve(__dirname,'../../frontend/src/modules/hardware/vh4Card.json');
  fs.writeFileSync(config,JSON.stringify({width,height,sheetHeight,controls},null,2)+'\n');
  console.log('Diezel VH4 card',Object.keys(controls).length,'parts',tiles.length,'tiles');
}
module.exports={vh4};
