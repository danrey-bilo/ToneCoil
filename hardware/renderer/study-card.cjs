// Bake each distinct part once. The signal chain uses SVG transforms of
// the miniature, without live controls or a repaint during silence.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const frontend=path.resolve(__dirname,'../../frontend');
const hardware=path.join(frontend,'src/modules/hardware');
const esbuild=require(path.join(frontend,'node_modules/esbuild'));

function loadDrawing(name) {
  const file=path.join(hardware,'panels',name+'.ts');
  const js=esbuild.buildSync({entryPoints:[file],platform:'node',bundle:true,format:'cjs',write:false});
  const mod=new (require('node:module'))(file);
  mod._compile(js.outputFiles[0].text,file);
  return mod.exports.default;
}

async function studyCard({name,page,device,dir,raw},{extract,tile}) {
  const {width,height}=await sharp(raw).metadata();
  const drawing=loadDrawing(name);
  const slot=require('../fixtures/'+name+'.json');
  const fields=Object.fromEntries(slot.fields.map(f=>[f.key,f]));
  const front=drawing.pages[0];
  const baseScale=width/drawing.width;
  const scope='#root .mat .hp-body';
  const capture=async (visible,css='')=>{
    const mask=await page.addStyleTag({content:
      scope+' > :not('+visible+'){opacity:0!important}'+css});
    try {
      return await device.screenshot({omitBackground:true,animations:'disabled'});
    } finally {await mask.evaluate(el=>el.remove());}
  };
  async function pose(changes) {
    await page.evaluate(({name,changes})=>{
      const {instance,fields}=window.ToneCoilArt.slots[name];
      for(const [key,value] of Object.entries(changes)) {
        const action=key==='@power'?'bypass':fields.find(f=>f.key===key).kind;
        window.dispatchEvent(new CustomEvent('studio-edit',{detail:{instance,key,action,value}}));
      }
    },{name,changes});
    await page.waitForTimeout(162);
  }
  // A sprung tread has no latched position. Its indicator on the fixed
  // casting alone carries the state on the signal chain.
  const pad=front.controls.find(c=>c.filmedTread);
  const omitPilot=scope+' .hp-face image:is([data-layer="ts-diode"],[data-warm]){visibility:hidden!important}';
  const base=await capture('.hp-face',pad?omitPilot:'');
  const tiles=[];
  const controls={};
  const memo=new Map();
  const dials=[...new Set(front.controls.filter(c=>c.type==='dial').map(c=>c.dial))];
  const rounded=n=>+n.toFixed(5);
  const stepCount=item=>item.key==='@power'?2:fields[item.key].items.length;
  const square=(x,y,s)=>({point:[rounded(x*baseScale),rounded(y*baseScale)],size:Math.ceil(s*baseScale/2)*2});
  // A 512 px block holds sixteen 128 px light samples. Switches use
  // the following rows of smaller 64 px cells.
  assert(dials.length);
  let next=64*(dials.length-1);
  async function crop(label,part,source) {
    const {size,point:[x,y]}=part;
    const rect={left:Math.round(x)-size/2,top:Math.round(y)-size/2,width:size,height:size};
    const input=await sharp(source).extract(rect).resize(64,64).png().toBuffer();
    const alpha=(await sharp(input).stats()).channels[3];
    assert(alpha.min===0 && alpha.max>180,'Empty board part '+label);
    tiles.push({input,top:512+Math.floor(next/8)*64,left:(next%8)*64});
    next++;
    return input;
  }
  for(const item of front.controls) {
    const {x,y,w,h,key,type,lightOffset=0}=item;
    const field=fields[key];
    const power=key==='@power';
    const selector=power?'[data-power]':'[data-parameter="'+key+'"]';
    assert.equal(await device.locator(selector).count(),1,key);
    const range={initial:field?.value??1,min:field?.min??0,max:field?.max??((field?.items.length??2)-1)};
    if(type==='dial'){
      const frame=16*dials.indexOf(item.dial);
      const size=await device.locator(selector+' .hp-part').evaluate(el=>parseFloat(getComputedStyle(el).width));
      controls[key]={...square(x,y,w),...range,size:rounded(size),angle:item.arc??270,datum:item.datum??0,lightOffset,frame:frame||undefined};
      continue;
    }
    if(item.filmedTread) {
      assert.equal(name,'ibanez-ts9');
      const pilot=square(640,187,326);
      controls[key]={...pilot,...range,frame:next,count:2};
      const blank=scope+' .hp-face image:not([data-layer="ts-diode"],[data-warm]){visibility:hidden!important}';
      let previous;
      for(const on of [false,true]) {
        await pose({[key]:!on});
        const cell=await crop(key,pilot,await capture('.hp-face',blank));
        assert(!previous||!previous.equals(cell),'No visible change in the pilot');
        previous=cell;
      }
      continue;
    }
    const slider=type==='slider';
    const count=slider?1:stepCount(item);
    const share=[type,item.lever,item.flip,item.horizontal,item.fader,w,h,count].join('/');
    const part=square(x,y,slider?w*1.95:w*1.9);
    if(!memo.has(share)){
      memo.set(share,next);
      let previous;
      for(let i=0;i<count;i++){
        await pose({[key]:slider?(range.min+range.max)/2:power?!i:i});
        const cell=await crop(key,part,await capture(selector));
        assert(!previous||!previous.equals(cell),'Repeated pose '+key);
        previous=cell;
      }
    }
    controls[key]={...part,...range,frame:memo.get(share),count,
      travel:slider?rounded(h*.8*baseScale):undefined};
  }
  for(const [i,lamp] of front.lamps.entries()){
    const key='lamp-'+i;
    const part=square(lamp.x,lamp.y,lamp.d*4.25);
    controls[key]={...part,frame:next,when:lamp.when};
    let unlit;
    for(const on of [false,true]) {
      await pose({'@power':!on,...lamp.when});
      assert.equal(await device.locator('.hp-lamps .hp-lens').nth(i).getAttribute('data-on'),String(on));
      const layer=await capture('.hp-lamps',scope+' .hp-lamps > :not(:nth-child('+(i+1)+')){visibility:hidden!important}');
      // Catch a disconnected supply even if the control model reports ON.
      const image=await crop(key,part,layer);
      const rgb=await sharp(image).flatten({background:'#101010'}).raw().toBuffer();
      if(!on) unlit=rgb;
      else assert(rgb.some((value,j)=>value-unlit[j]>48),key+' does not light up on the card');
    }
  }
  for(const [bank,knob] of dials.entries())
    for(let i=0;i<16;++i)tiles.push(tile(await extract(knob,i*4,128),bank*16+i));
  const sheetHeight=512+Math.ceil(next/8)*64;
  await sharp({create:{width:512,height:sheetHeight,channels:4,background:'#0000'}})
    .composite(tiles).webp({quality:97,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,name+'-sheet.webp'));
  await sharp(base).resize(600,500,{fit:'inside'}).webp({quality:96,alphaQuality:100,smartSubsample:true,effort:5})
    .toFile(path.join(dir,name+'-base.webp'));
  const file=path.join(hardware,'studyCards.json');
  const registry=fs.existsSync(file)?JSON.parse(fs.readFileSync(file,'utf8')):{};
  registry[name]={width,height,sheetHeight,controls};
  fs.writeFileSync(file,JSON.stringify(registry,null,2)+'\n');
  console.log(name,Object.keys(controls).length,'card elements,',tiles.length,'texture cells');
}
module.exports={studyCard};
