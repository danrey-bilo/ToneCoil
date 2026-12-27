// Bake the JCA100H front in the workshop. Its two toggles point in
// opposite directions at value 1, so capture the panel's own end stops.
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const sharp=require('sharp');
const pieces=[
  ['OverdriveNormal','.hp-lever[data-parameter="OverdriveNormal_JCA100"]'],
  ['Power','.hp-lever[data-power]'],
  ['Pilot','.hp-lamps']
];

// Use one square for both poses to keep the collar and lamp glass fixed.
// Measure the transparent margin after rendering the moving shadow or glow.
async function bakePair(plates,control,tiles,index) {
  const [x,y]=control.point.map(Math.round);
  let edge=0;
  for(const image of plates) {
    const {info:{width},data}=await sharp(image).extractChannel('alpha').raw().toBuffer({resolveWithObject:true});
    for(let i=0;i<data.length;i++) if(data[i]>1)
      edge=Math.max(edge,Math.abs(i%width+.5-x),Math.abs(Math.floor(i/width)+.5-y));
  }
  assert(edge>0,'Missing JCA100H component');
  const half=Math.ceil(edge)+2;
  const size=control.size=2*half;
  const crop={left:x-half,top:y-half,width:size,height:size};
  const shots=[];
  for(const [pose,image] of plates.entries()) {
    const input=await sharp(image).extract(crop).resize(64,64).png().toBuffer();
    const alpha=(await sharp(input).stats()).channels[3];
    assert(alpha.min===0 && alpha.max>240,'Incomplete JCA100H component');
    shots.push(input);
    tiles.push({input,left:(index*2+pose)*64,top:512});
  }
  assert(!shots[0].equals(shots[1]),'JCA100H component did not change');
}

async function jet({page,device,dir,raw},{extract,tile}) {
  const {width,height}=await sharp(raw).metadata();
  const controls=await device.locator('.hp-control,.hp-lamps .hp-lens').evaluateAll(nodes=>{
    const box=document.querySelector('.mat .hp-body').getBoundingClientRect();
    const round=n=>+n.toFixed(4);
    return Object.fromEntries(nodes.map(el=>{
      const r=el.getBoundingClientRect(),dial=el.querySelector('.hp-dial');
      const key=el.dataset.power?'Power':el.classList.contains('hp-lens')?'Pilot':
        el.dataset.parameter.replace(/_JCA100$/,'');
      const item={point:[round(r.x+r.width/2-box.x),round(r.y+r.height/2-box.y)]};
      if(dial) {
        item.size=round(parseFloat(getComputedStyle(dial.querySelector('.hp-part')).width));
        item.lightOffset=Number(dial.dataset.lightOffset??0);
      }
      return [key,item];
    }));
  });
  const expected=require('../controls.json')['jca100h/front'].map(spec=>{
    const key=spec.split(' ')[1];
    return key==='@power'?'Power':key.replace(/_JCA100$/,'');
  });
  assert.deepEqual(Object.keys(controls).sort(),[...expected,'Pilot'].sort());
  const dials=device.locator('.hp-dial');
  assert.deepEqual(await dials.evaluateAll(nodes=>nodes.map(el=>el.dataset.dial)),Array(8).fill('jet'));
  const tiles=[];
  for(let i=0;i<16;i++) tiles.push(tile(await extract('jet',i*4,128),i));

  const snap=async rule=>{
    const mask=await page.addStyleTag({content:'#root .hp-body '+rule+'{opacity:0!important}'});
    try {return await device.screenshot({omitBackground:true,animations:'disabled'})}
    finally {await mask.evaluate(el=>el.remove())}
  };
  const mask=await page.addStyleTag({content:'#root .hp-body *{transition:none!important}'});
  const base=await snap('> :is(.hp-control,.hp-lamps)');
  const pairs=pieces.map(()=>[]),angles=[];
  for(const pose of [0,1]) {
    await page.evaluate(pose=>{
      const {instance,fields}=window.ToneCoilArt.slots.jca100h;
      const send=edit=>window.dispatchEvent(new CustomEvent('studio-edit',{detail:{instance,...edit}}));
      send({action:'bypass',value:!pose});
      for(const field of fields) {
        const value=field.kind==='control'?pose?field.max:field.min:pose;
        send({action:field.kind,key:field.key,value});
      }
    },pose);
    await page.waitForFunction(pose=>{
      const body=document.querySelector('.mat .hp-body');
      return body.dataset.on===String(!!pose) &&
        body.querySelector('.hp-lamps .hp-lens').dataset.on===String(!!pose) &&
        [...body.querySelectorAll('.hp-lever')].every(el=>el.dataset.position===String(pose) &&
          Number(el.querySelector('canvas').dataset.pose)===(el.dataset.power?pose:1-pose)) &&
        [...body.querySelectorAll('.hp-dial-hit')].every(el=>Number(el.getAttribute('aria-valuenow'))===pose*9);
    },pose);
    angles.push(await dials.evaluateAll(nodes=>Object.fromEntries(nodes.map(d=>[
      d.closest('button').dataset.parameter.replace(/_JCA100$/,''),Number(d.dataset.angle)
    ]))));
    for(const [i,[,selector]] of pieces.entries())pairs[i].push(await snap('> :not('+selector+')'));
  }
  await mask.evaluate(el=>el.remove());
  for(const [key,low] of Object.entries(angles[0])) {
    const high=angles[1][key];
    assert(high>low,key+' did not turn');
    controls[key].arc=+(high-low).toFixed(4);
    controls[key].datum=+((high+low)/2).toFixed(4);
  }
  for(const [i,[key]] of pieces.entries()) await bakePair(pairs[i],controls[key],tiles,i);
  const sheetHeight=576;
  await sharp({create:{width:512,height:sheetHeight,channels:4,background:'#0000'}})
    .composite(tiles).webp({quality:98,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'jca100h-sheet.webp'));
  await sharp(base).resize(900).webp({quality:96,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'jca100h-base.webp'));
  const config=path.resolve(__dirname,'../../frontend/src/modules/hardware/jetCard.json');
  fs.writeFileSync(config,JSON.stringify({width,height,sheetHeight,controls},null,2)+'\n');
  console.log('JCA100H card',Object.keys(controls).length,'parts',tiles.length,'tiles');
}
module.exports={jet};
