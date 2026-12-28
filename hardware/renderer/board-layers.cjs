// Bake small board surfaces independently from the full-size instruments.
// Only an instance on the signal chain uses this sheet. Library cards remain
// static. All instances share the same texture and require no canvas or clock.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const profiles=require('./finishes.json');
const states=path.resolve(__dirname,'../art/views');
const cell=128;

async function extract(part,i,n){
  const profile=profiles[part],width=profile.side,columns=profile.columns||8;
  const file=path.resolve(__dirname,'../art/parts',part+'.webp');
  const input=await sharp(file)
    .extract({left:(i%columns)*width,top:Math.floor(i/columns)*width,width,height:width})
    .resize(n,n).png().toBuffer();
  return input;
}
function tile(input,i){
  return {input,left:(i%4)*cell,top:Math.floor(i/4)*cell};
}
async function octave({page,device,info,dir}){
  assert.equal(info.width,600);assert.equal(info.height,338);
  const keys=['Level','Tone','Dist'];
  const controls=await device.locator('.hp-dial-hit, .hp-lever, .hp-lens').evaluateAll(nodes=>{
    const box=document.querySelector('.mat .hp-body').getBoundingClientRect();
    const relative=(x,y)=>[+(x*600/box.width).toFixed(3),+(y*338/box.height).toFixed(3)];
    return Object.fromEntries(nodes.map(el=>{
      const r=el.getBoundingClientRect(),part=el.querySelector('.hp-part');
      // Measure the untransformed square, independent of the current dial angle.
      const size=part?Number.parseFloat(getComputedStyle(part).width):0;
      const key=el.dataset.parameter||el.dataset.color;
      return [key,{point:relative(r.x+r.width/2-box.x,r.y+r.height/2-box.y),size:relative(size,size)[0]}];
    }));
  });
  assert.deepEqual(Object.keys(controls).sort(),[...keys,'Fat','amber','red'].sort());
  assert.equal(await device.locator('.hp-lamps [data-on=true]').count(),2);

  const tiles=[];
  for(let i=0;i<16;i++)tiles.push(tile(await extract('octave-bar',4*i,cell),i));
  // Last row contains three pairs of small transparent images. Never
  // duplicate a patch of housing or lettering behind a lamp.
  const small=(input,i)=>tiles.push({input,left:64*i,top:4*cell});
  for(const [i,pose] of [0,24].entries())small(await extract('octave-voice',pose,64),i);
  const mask=await page.addStyleTag({content:'#root .hp-body > :not(.hp-lamps){opacity:0!important}'});
  for(const on of [true,false]){
    if(!on){
      await device.locator('.hp-foot[data-power=true]').click();
      await page.mouse.move(1650,1430);
      await page.waitForTimeout(460);
    }
    assert.equal(await device.locator('.hp-lamps [data-on='+on+']').count(),2);
    const lamps=await device.screenshot({omitBackground:true,animations:'disabled'});
    const {width,height}=await sharp(lamps).metadata();
    for(const [i,key] of ['amber','red'].entries()){
      const item=controls[key],size=80;
      const edge=Math.round(size*width/600);
      const left=Math.round(item.point[0]*width/600-edge/2),top=Math.round(item.point[1]*height/338-edge/2);
      const input=await sharp(lamps).extract({left,top,width:edge,height:edge}).resize(64,64).png().toBuffer();
      const stats=await sharp(input).stats();
      assert.equal(stats.channels[3].min,0);
      assert.equal(stats.channels[3].max,255);
      item.size=size;
      small(input,2+2*i+Number(on));
    }
  }
  await mask.evaluate(el=>el.remove());
  await sharp({create:{width:4*cell,height:5*cell,channels:4,background:'#0000'}})
    .composite(tiles).webp({quality:98,alphaQuality:100,effort:5}).toFile(path.join(dir,'ultimate-octave-sheet.webp'));
  const hide=await page.addStyleTag({content:'#root .hp-dial-hit,#root .hp-lever,#root .hp-lamps{visibility:hidden!important}'});
  const base=await device.screenshot({omitBackground:true,animations:'disabled'});
  await hide.evaluate(el=>el.remove());
  await sharp(base).resize(600,338,{fit:'fill'}).webp({quality:95,alphaQuality:99,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'ultimate-octave-base.webp'));
  const config=path.resolve(__dirname,'../../frontend/src/modules/hardware/octaveCard.json');
  fs.writeFileSync(config,JSON.stringify(controls,null,2)+'\n');
  console.log('Board card',JSON.stringify(controls));
}

// Match the knob positions, lens centres and viewBox to the actual same
// surface drawn in the host, including subpixel rounding of the CSS layout.
async function shimmer({page,device,dir,info:{width,height}}){
  const keys=['Decay','Size','Shift','Modulation','ModRate','Mix'];
  const controls=await device.locator('.hp-dial-hit, .hp-lens').evaluateAll((nodes,[w,h])=>{
    const box=document.querySelector('.mat .hp-body').getBoundingClientRect();
    const relative=(x,y)=>[+(x*w/box.width).toFixed(3),+(y*h/box.height).toFixed(3)];
    return Object.fromEntries(nodes.map(el=>{
      const r=el.getBoundingClientRect(),part=el.querySelector('.hp-part');
      const key=el.dataset.parameter||(el.dataset.color==='amber'?'amber':'mode');
      const size=part?relative(parseFloat(getComputedStyle(part).width),0)[0]:48;
      return [key,{point:relative(r.x+r.width/2-box.x,r.y+r.height/2-box.y),size}];
    }));
  },[width,height]);
  assert.deepEqual(Object.keys(controls).sort(),[...keys,'mode','amber'].sort());
  assert.equal(await device.locator('.hp-lamps [data-on=true]').count(),2);
  const tiles=[];
  for(let i=0;i<16;i++)tiles.push(tile(await extract('shimmer-knob',4*i,cell),i));
  const mask=await page.addStyleTag({content:'#root .hp-body > :not(.hp-lamps){opacity:0!important}'});
  for(const first of [true,false]){
    if(!first){
      await device.locator('.hp-foot[data-parameter=Mode]').click();
      await device.locator('.hp-foot[data-power=true]').click();
      await page.mouse.move(1650,1430);
      await page.waitForTimeout(425);
    }
    const led=await device.locator('.hp-lamps [data-layer=glass]').evaluateAll(list=>
       list.map(l=>[l.dataset.color,l.dataset.on]));
    assert.deepEqual(led,[[first?'green':'violet','true'],['amber',String(first)]]);
    const lamps=await device.screenshot({omitBackground:true,animations:'disabled'});
    const source=await sharp(lamps).metadata();
    for(const [i,key] of ['mode','amber'].entries()){
      const {point:[x,y],size}=controls[key];
      const edge=Math.round(size*source.width/width);
      const left=Math.round(x*source.width/width-edge/2),top=Math.round(y*source.height/height-edge/2);
      const input=await sharp(lamps).extract({left,top,width:edge,height:edge}).resize(64,64).png().toBuffer();
      const stats=await sharp(input).stats();
      assert.equal(stats.channels[3].min,0);
      assert.equal(stats.channels[3].max,255);
      tiles.push({input,left:64*(2*i+Number(!first)),top:cell*4});
    }
  }
  await mask.evaluate(el=>el.remove());
  await sharp({create:{width:4*cell,height:5*cell,channels:4,background:'#0000'}})
    .composite(tiles).webp({quality:98,alphaQuality:100,effort:5}).toFile(path.join(dir,'shimmer-sheet.webp'));
  const hide=await page.addStyleTag({content:'#root .hp-dial-hit,#root .hp-lamps{visibility:hidden!important}'});
  const base=await device.screenshot({omitBackground:true,animations:'disabled'});
  await hide.evaluate(el=>el.remove());
  await sharp(base).resize(width,height,{fit:'fill'}).webp({quality:95,alphaQuality:99,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'shimmer-base.webp'));
  const file=path.resolve(__dirname,'../../frontend/src/modules/hardware/shimmerCard.json');
  fs.writeFileSync(file,JSON.stringify({width,height,controls},null,2)+'\n');
  console.log('Board card',JSON.stringify(controls));
}

// An amplifier head. Keep a single rotary atlas and six small cells in
// memory for every occurrence on the signal chain. Measure points from
// the real DOM so future changes to the panel do not move the pointers.
async function jvm({page,device,dir,info:{width,height}}){
  const controls=await device.locator('.hp-control').evaluateAll((buttons,[w,h])=>{
    const box=document.querySelector('.mat .hp-body').getBoundingClientRect();
    const relative=(x,y)=>[+(x*w/box.width).toFixed(4),+(y*h/box.height).toFixed(4)];
    return Object.fromEntries(buttons.map(b=>{
      const r=b.getBoundingClientRect();
      const knob=b.querySelector('.hp-dial');
      const key=b.dataset.parameter?.replace(/_MarshallJVMSatriani$/,'');
      const x=r.x+r.width/2-box.x,y=r.y+r.height/2-box.y;
      const size=knob?relative(parseFloat(getComputedStyle(knob.querySelector('.hp-part')).width),0)[0]
        :+(w*(b.dataset.power?100:64)/1600).toFixed(4);
      const id=knob?key:b.dataset.power?'Power':b.dataset.option!==undefined?'Mode'+b.dataset.option
        :key.endsWith('_MasterType')?'Master2':key.endsWith('_MidShift')?'MidShift':'GateOn';
      return [id,{point:relative(x,y),size}];
    }));
  },[width,height]);
  assert.equal(Object.keys(controls).length,36);
  const tiles=[];
  for(let i=0;i<16;i++)tiles.push(tile(await extract('crown',i*4,cell),i));
  const mask=await page.addStyleTag({content:'#root .hp-body > :not(.hp-control),#root .hp-body .hp-control:not([data-option="2"]):not([data-power]){opacity:0!important}'});
  const mode=device.locator('.hp-channel[data-option="2"]');
  const power=device.locator('.hp-control[data-power]');
  const draw=async (key,i)=>{
    const preview=await device.screenshot({omitBackground:true,animations:'disabled'});
    const {width:w,height:h}=await sharp(preview).metadata();
    const {size,point:[x,y]}=controls[key];
    const edge=Math.round(size*w/width);
    const left=Math.round(x*w/width-edge/2),top=Math.round(y*h/height-edge/2);
    const input=await sharp(preview).extract({left,top,width:edge,height:edge}).resize(64,64).png().toBuffer();
    const stats=await sharp(input).stats();
    assert.equal(stats.channels[3].min,0);
    assert.equal(stats.channels[3].max,255);
    tiles.push({input,left:64*i,top:cell*4});
  };
  await draw('Mode2',0);
  await draw('Power',4);
  for(const [i,tone] of ['green','amber','red'].entries()){
    await mode.click();await page.mouse.move(1650,1430);await page.waitForTimeout(213);
    const lens=mode.locator('.hp-lens');
    assert.equal(await lens.getAttribute('data-on'),'true');
    assert.equal(await lens.getAttribute('data-color'),tone);
    await draw('Mode2',i+1);
  }
  await power.click();await page.mouse.move(1650,1430);await page.waitForTimeout(263);
  assert.equal(await power.getAttribute('data-position'),'0');
  await draw('Power',5);
  await mask.evaluate(t=>t.remove());
  await sharp({create:{width:4*cell,height:5*cell,channels:4,background:'#0000'}})
    .composite(tiles).webp({quality:98,alphaQuality:100,effort:5}).toFile(path.join(dir,'jvm410hjs-sheet.webp'));
  const hide=await page.addStyleTag({content:'#root .hp-control{visibility:hidden!important}'});
  const base=await device.screenshot({omitBackground:true,animations:'disabled'});
  await hide.evaluate(t=>t.remove());
  // Two rows of print on a 750 mm head. A 900 px base covers a 3x
  // monitor without expanding the shared control sheet or hit areas.
  await sharp(base).resize(Math.round(width*1.5),Math.round(height*1.5),{fit:'fill'})
    .webp({quality:96,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'jvm410hjs-base.webp'));
  const file=path.resolve(__dirname,'../../frontend/src/modules/hardware/jvmCard.json');
  fs.writeFileSync(file,JSON.stringify({width,height,controls},null,2)+'\n');
  console.log('Board card',Object.keys(controls).length,'controls',tiles.length,'tiles');
}

// A row of four tubes sits behind the metal and ink. Save only the
// illumination term, in the spare 64 px row, to avoid a second large
// image or a rectangular insert over the grille when power changes.
async function transmittedLight(lit,unlit){
  const area={left:540,top:140,width:504,height:72};
  const crop=input=>sharp(input).extract(area).resize(448,64).ensureAlpha().raw().toBuffer();
  const a=await crop(lit),b=await crop(unlit),data=Buffer.alloc(a.length);
  let count=0;
  for(let i=0;i<a.length;i+=4){
    let alpha=0;
    for(let k=i;k<i+3;k++){
      const delta=a[k]-b[k];
      alpha=Math.max(alpha,delta>0?delta/(255-b[k]):delta<0?-delta/b[k]:0);
    }
    if(alpha<1/255)continue;
    const byte=Math.ceil(255*alpha);
    data[i+3]=byte;
    for(let k=i;k<i+3;k++)data[k]=Math.round(b[k]+255*(a[k]-b[k])/byte);
    count++;
  }
  assert(count>700 && count<12700,'Valve illumination mask '+count);
  return sharp(data,{raw:{width:448,height:64,channels:4}}).png().toBuffer();
}

async function peavey({page,device,dir,info:{width,height}}){
  const controls=await device.locator('.hp-control,.hp-lamps .hp-lens').evaluateAll((buttons,[w,h])=>{
    const box=document.querySelector('.mat .hp-body').getBoundingClientRect();
    const relative=(x,y)=>[+(x*w/box.width).toFixed(4),+(y*h/box.height).toFixed(4)];
    const sensors=['Rhythm','Lead','Active','Pilot'];
    return Object.fromEntries(buttons.map(b=>{
      const r=b.getBoundingClientRect(),knob=b.querySelector('.hp-dial');
      const id=b.dataset.parameter?.replace(/_Peavey5150Satriani$/,'').replace(/^Ch[12]_(Low|Mid|High)$/,'$1');
      const key=b.matches('.hp-lens')?sensors.shift():b.dataset.power?'Power':id;
      const x=r.x+r.width/2-box.x,y=r.y+r.height/2-box.y;
      const size=knob?relative(parseFloat(getComputedStyle(knob.querySelector('.hp-part')).width),0)[0]
        :+(w*(b.dataset.power?96:b.matches('.hp-lens')?82:43)/1600).toFixed(4);
      return [key,{point:relative(x,y),size}];
    }));
  },[width,height]);
  assert.equal(Object.keys(controls).length,17);
  const tiles=[];
  for(let i=0;i<16;i++)tiles.push(tile(await extract('rail',i*4,cell),i));
  const mask=async css=>page.addStyleTag({content:css});
  const remove=tag=>tag.evaluate(e=>e.remove());
  const snap=()=>device.screenshot({omitBackground:true,animations:'disabled'});
  const press=async btn=>{
    await btn.click();
    await page.mouse.move(1650,1430);
    await page.waitForTimeout(475);
  };
  const cellFrom=async (frame,key,i)=>{
    const {size,point:[x,y]}=controls[key];
    const edge=Math.round(size*1600/width),half=edge/2;
    const left=Math.round(x*1600/width-half),top=Math.round(y*604/height-half);
    const input=await sharp(frame).extract({left,top,width:edge,height:edge}).resize(64,64).png().toBuffer();
    const stats=await sharp(input).stats();
    assert.equal(stats.channels[3].min,0,key);
    assert(stats.channels[3].max>=250,key);
    tiles.push({input,left:64*i,top:cell*4});
  };
  const channel=device.locator('.hp-push[data-parameter^="Channel_"]');
  const power=device.locator('.hp-control[data-power]');
  const isolate=await mask('#root .hp-body > :not(.hp-control),#root .hp-control:not([data-power]):not([data-parameter^="Channel_"]){opacity:0!important}');
  assert.equal(await power.getAttribute('data-position'),'1');
  for(let i=0;i<2;i++){
    const pose=Number(await channel.getAttribute('data-position'));
    const frame=await snap();
    const info=await sharp(frame).metadata();
    assert.equal(info.width,1600);assert.equal(info.height,604);
    await cellFrom(frame,'Channel',pose);
    if(!i){await cellFrom(frame,'Power',2);await press(channel);}
  }
  await remove(isolate);
  const indicators=await mask('#root .hp-body > :not(.hp-lamps){opacity:0!important}');
  for(let i=0;i<2;i++){
    const eye=await mask('#root .hp-lamps > :not(:nth-child('+(3+i)+')){opacity:0!important}');
    await cellFrom(await snap(),i?'Pilot':'Active',5+2*i);
    await remove(eye);
  }
  await remove(indicators);
  const blank=await mask('#root .hp-lamps,#root .hp-control{opacity:0!important}');
  const warm=await snap();
  await press(power);
  assert.equal(await power.getAttribute('data-position'),'0');
  const base=await snap();
  await remove(blank);
  const both=await mask('#root .hp-body > :not(.hp-lamps):not([data-power]){opacity:0!important}');
  const dark=await snap();
  await cellFrom(dark,'Power',3);
  // Two neighbouring pilot lamps are closer than their halos. Sample
  // the two inactive lenses at either end of the preamp instead.
  await cellFrom(dark,'Rhythm',4);
  await cellFrom(dark,'Lead',6);
  await remove(both);
  const heaters=await transmittedLight(warm,base);
  controls.Heaters={point:[792*width/1600,176*height/604],size:72*width/1600,span:7};
  tiles.push({input:heaters,left:0,top:576});
  await sharp({create:{width:4*cell,height:5*cell,channels:4,background:'#0000'}})
    .composite(tiles).webp({quality:98,alphaQuality:100,effort:5}).toFile(path.join(dir,'sj50-sheet.webp'));
  await sharp(base).resize(Math.round(width*1.5),Math.round(height*1.5),{fit:'fill'})
    .webp({quality:96,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,'sj50-base.webp'));
  const file=path.resolve(__dirname,'../../frontend/src/modules/hardware/peaveyCard.json');
  fs.writeFileSync(file,JSON.stringify({width,height,controls},null,2)+'\n');
  console.log('Board card',Object.keys(controls).length,'parts',tiles.length,'tiles');
}

async function boardLayers(name,options){
  const study=path.resolve(__dirname,'../../frontend/atelier/studies',name+'.json');
  if(fs.existsSync(study) && !JSON.parse(fs.readFileSync(study,'utf8')).cabinet){
    fs.mkdirSync(states,{recursive:true});
    return require('./study-card.cjs').studyCard({...options,dir:states,name},{extract,tile});
  }
  if(name==='mark-iic-plus'){
    fs.mkdirSync(states,{recursive:true});
    return require('./mark-iic-card.cjs').markIIC({...options,dir:states},{extract,tile});
  }
  if(name==='jazz-combo'){
    fs.mkdirSync(states,{recursive:true});
    return require('./jazz-card.cjs').jazz({...options,dir:states},{extract,tile});
  }
  if(name==='vh4'){
    fs.mkdirSync(states,{recursive:true});
    return require('./vh4-card.cjs').vh4({...options,dir:states},{extract,tile});
  }
  if(name==='powerball'){
    fs.mkdirSync(states,{recursive:true});
    return require('./powerball-card.cjs').powerball({...options,dir:states},{extract,tile});
  }
  if(name==='jca100h'){
    fs.mkdirSync(states,{recursive:true});
    return require('./jet-card.cjs').jet({...options,dir:states},{extract,tile});
  }
  if(name==='hiamp'){
    fs.mkdirSync(states,{recursive:true});
    return require('./hiamp-card.cjs').hiamp({...options,dir:states},{extract,tile});
  }
  if(name==='v3m'){
    fs.mkdirSync(states,{recursive:true});
    return require('./v3m-card.cjs').v3m({...options,dir:states},{extract,tile});
  }
  const build=name==='ultimate-octave'?octave:name==='shimmer'?shimmer:name==='jvm410hjs'?jvm:name==='sj50'?peavey:null;
  if(!build)return;
  fs.mkdirSync(states,{recursive:true});
  await build({...options,dir:states});
}
module.exports={boardLayers};
