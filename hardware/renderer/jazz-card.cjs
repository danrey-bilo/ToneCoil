// The amp is inset over the cabinet. Measure the controls in the full
// combo's coordinate space so the upper rail, pilots and dial axes agree.
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const sharp=require('sharp');

const expected=require('../controls.json')['jazz-combo/front'].map(spec=>{
  const key=spec.split(' ')[1];
  return key==='@power'?'Power':key.replace(/_Roland120$/,'');
});
const parts=[
  ['Bright','[data-parameter="Bright_Roland120"]'],
  ['Power','[data-power]'],
  ['Pilot','.hp-lamps']
];

// Crop both states about their shared axis, allowing for the full travel
// of the bat and for the light spill beyond the pilot's unlit bezel.
async function bakePair(key,item,frames,tiles){
  const [x,y]=item.point.map(Math.round);
  let edge=0;
  for(const frame of frames){
    const {info:{width},data}=await sharp(frame).extractChannel('alpha').raw().toBuffer({resolveWithObject:true});
    for(let i=0;i<data.length;i++) if(data[i]>1)
      edge=Math.max(edge,Math.abs(i%width+.5-x),Math.abs(Math.floor(i/width)+.5-y));
  }
  assert(edge>0,'Missing Jazz Combo part '+key);
  const half=Math.ceil(edge)+2;
  const size=item.size=2*half;
  const pair=[];
  for(const [pose,frame] of frames.entries()){
    const input=await sharp(frame).extract({left:x-half,top:y-half,width:size,height:size})
      .resize(64,64).png().toBuffer();
    const alpha=(await sharp(input).stats()).channels[3];
    assert(alpha.min===0 && alpha.max>240,'Incomplete Jazz Combo part '+key);
    pair.push(input);
    tiles.push({input,left:(item.frame+pose)*64,top:512});
  }
  assert(!pair[0].equals(pair[1]),'Unchanged Jazz Combo part '+key);
}

async function jazz({page,device,dir,raw},{extract,tile}){
  const {width,height}=await sharp(raw).metadata();
  assert.deepEqual([width,height],[1600,1328]);
  const {controls,panel}=await device.evaluate(combo=>{
    const box=combo.getBoundingClientRect();
    const top=combo.querySelector('.hp-stack-top .hp-body');
    const rect=top.getBoundingClientRect();
    const round=n=>+n.toFixed(4);
    const nodes=top.querySelectorAll('.hp-control,.hp-lamps .hp-lens');
    const controls=Object.fromEntries(Array.from(nodes,el=>{
      const {x,y,width,height}=el.getBoundingClientRect();
      const key=el.dataset.power?'Power':el.matches('.hp-lens')?'Pilot':
        el.dataset.parameter.replace(/_Roland120$/,'');
      const item={point:[round(x+width/2-box.x),round(y+height/2-box.y)]};
      const dial=el.querySelector('.hp-dial');
      if(dial){
        item.size=round(parseFloat(getComputedStyle(dial.querySelector('.hp-part')).width));
        item.lightOffset=Number(dial.dataset.lightOffset??0);
      }
      return [key,item];
    }));
    return {controls,panel:[rect.x-box.x,rect.y-box.y,rect.width,rect.height].map(round)};
  });
  assert.equal(await device.getAttribute('data-mount'),'inset');
  assert.equal(await device.locator('.equipment-mic-area:visible').count(),0);
  assert.deepEqual(Object.keys(controls).sort(),[...expected,'Pilot'].sort());
  const dials=device.locator('.hp-dial');
  assert.deepEqual(await dials.evaluateAll(nodes=>nodes.map(el=>el.dataset.dial)),Array(9).fill('jc-dial'));
  const snap=async rule=>{
    const mask=await page.addStyleTag({content:rule+'{opacity:0!important}'});
    try {return await device.screenshot({omitBackground:true,animations:'disabled'});}
    finally {await mask.evaluate(el=>el.remove());}
  };
  const base=await snap('#root .hp-body > :is(.hp-control,.hp-lamps)');
  const angles=[],frames=parts.map(()=>[]);
  for(const pose of [0,1]){
    await page.evaluate(pose=>{
      const {instance,fields}=window.ToneCoilArt.slots['jazz-combo'];
      const send=edit=>window.dispatchEvent(new CustomEvent('studio-edit',{detail:{instance,...edit}}));
      send({action:'bypass',value:!pose});
      for(const field of fields){
        const key=field.key;
        if(!key.endsWith('_Roland120'))continue;
        const value=field.kind==='control'?pose?field.max:field.min:pose*(field.items.length-1);
        send({action:field.kind,key,value});
      }
    },pose);
    await page.waitForFunction(pose=>{
      const body=document.querySelector('.mat .hp-combo .hp-body');
      return body.dataset.on===String(!!pose) &&
        body.querySelector('.hp-lamps .hp-lens').dataset.on===String(!!pose) &&
        [...body.querySelectorAll('.hp-control[data-position]')].every(el=>Number(el.dataset.position)===pose) &&
        [...body.querySelectorAll('.hp-dial-hit')].every(el=>Number(el.getAttribute('aria-valuenow'))===
          (el.dataset.parameter==='VibChr_Roland120'?2*(1-pose):pose*10));
    },pose);
    angles.push(await dials.evaluateAll(nodes=>Object.fromEntries(nodes.map(el=>[
      el.closest('button').dataset.parameter.replace(/_Roland120$/,''),Number(el.dataset.angle)
    ]))));
    for(const [i,[,selector]] of parts.entries())
      frames[i].push(await snap('#root .hp-stack-bottom,#root .hp-body > :not('+selector+')'));
  }
  for(const [key,low] of Object.entries(angles[0])){
    const high=angles[1][key];
    // The signed choice is Chorus, Off, Vibrato from right to left.
    // Keeping the signed sweep avoids reversing that mapping twice.
    assert.equal(high-low,key==='VibChr'?-104:270,key+' sweep');
    controls[key].arc=high-low;
    controls[key].datum=+((high+low)/2).toFixed(4);
  }
  const tiles=[];
  for(let i=0;i<16;i++)tiles.push(tile(await extract('jc-dial',4*i,128),i));
  for(const [i,[key]] of parts.entries()){
    controls[key].frame=2*i;
    await bakePair(key,controls[key],frames[i],tiles);
  }
  const sheetHeight=576;
  const webp={quality:98,alphaQuality:100,smartSubsample:true,effort:5};
  await sharp({create:{width:512,height:sheetHeight,channels:4,background:'#0000'}})
    .composite(tiles).webp(webp).toFile(path.join(dir,'jazz-combo-sheet.webp'));
  await sharp(base).resize(width/2).webp({...webp,quality:96}).toFile(path.join(dir,'jazz-combo-base.webp'));
  const config=path.resolve(__dirname,'../../frontend/src/modules/hardware/jazzCard.json');
  fs.writeFileSync(config,JSON.stringify({width,height,sheetHeight,panel,controls},null,2)+'\n');
  console.log('Jazz Amp 120 Combo card',Object.keys(controls).length,'parts',tiles.length,'tiles');
}
module.exports={jazz};
