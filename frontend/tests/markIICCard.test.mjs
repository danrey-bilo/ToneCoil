import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { createElement } from 'react';
import { renderToStaticMarkup } from 'react-dom/server';

const js=await build({
  stdin:{contents:[
    "export { DeviceImage } from './modules/DeviceImage';",
    "export { drawingFor } from './modules/hardware/registry';",
    "export { tileFaces } from './board/tiles';",
    "export { arrange, cardInset, cardStopsDash, makeRoom } from './board/boardLayout';",
    "export { indexCables, cableId } from './board/routing';"
  ].join('\n'),resolveDir:fileURLToPath(new URL('../src',import.meta.url))},
  bundle:true,write:false,format:'esm',platform:'node',loader:{'.css':'empty'},
  define:{'window.__JUCE__':'undefined'},
  plugins:[{name:'shared-react',setup(builder){
    builder.onResolve({filter:/^react(-dom)?(\/|$)/},({path})=>({path:import.meta.resolve(path),external:true}));
  }}]
});
const {DeviceImage,drawingFor,tileFaces,arrange,cardInset,cardStopsDash,makeRoom,indexCables,cableId}=
  await import('data:text/javascript;base64,'+Buffer.from(js.outputFiles[0].contents).toString('base64'));
const read=file=>readFileSync(new URL(file,import.meta.url),'utf8');
const amp=JSON.parse(read('../../hardware/fixtures/mark-iic-plus.json'));
const {width,height,controls}=JSON.parse(read('../src/modules/hardware/markIICCard.json'));
const contacts=JSON.parse(read('../src/modules/hardware/cardContacts.json'))[amp.id];
const panel=drawingFor(amp).pages[0];
const xml=read('../../collections/california-drive/presets/Mark 2 Crunch.tonecoilpreset');
const params=xml.split('<Effect id="'+amp.id+'"')[1].split('</Effect>')[0];
const preset=Object.fromEntries(Array.from(params.matchAll(/key="(\w+)" (?:index|value)="([^"]+)"/g),
  ([,key,value])=>[key,Number(value)]));
assert.deepEqual(Object.keys(preset).sort(),amp.fields.map(f=>f.key).sort());
const defaults=Object.fromEntries(amp.fields.map(({key,value})=>[key,value]));
const slots=[preset,defaults].map((boardValues,i)=>({...amp,iconUrl:'amp.webp',instance:String(i+1),boardValues}));
const render=source=>renderToStaticMarkup(createElement(DeviceImage,{...source,src:'fallback.webp'}));
const cells=markup=>Object.fromEntries(Array.from(markup.matchAll(/data-card-part="(\w+)" data-frame="(\d+)"/g),
  ([,key,value])=>[key,Number(value)]));
test('Mark IIC+ keeps both board instances independent from each other and the library',()=>{
  const library=render({id:amp.id});
  assert.match(library,/cards\/mark-iic-plus\.webp/);
  assert.doesNotMatch(library,/board-card|\/views\//);
  const faces=tileFaces(slots);
  assert.deepEqual(faces.map(slot=>slot.ordinal),[1,2]);
  for (const [i,face] of faces.entries()){
    const markup=render(face);
    assert.equal(markup,render(slots[i]));
    assert.match(markup,/mark-iic-board-card/);
    assert.match(markup,/views\/mark-iic-plus-base\.webp/);
    assert.doesNotMatch(markup,/<canvas|<button|NaN|\/parts\/|\/stock\//);
    const lit=cells(markup),off=cells(render({...face,bypassed:true}));
    assert.equal(Object.keys(lit).length,21);
    assert.equal(Object.keys(off).length,20);
    assert.equal(lit.Jewel,controls.Jewel.frame);
    assert.equal(lit.Power,off.Power+1);
    assert.equal(off.Jewel,undefined);
    assert.equal(lit.Eq,off.Eq);
    for(const key of ['Bright1','TrebleShift','BassShift','Deep','Lead','Bright2']){
      assert.equal(off[key],0);
      assert.equal(lit[key],slots[i].boardValues[key+'_MesaMarkIICPlus']);
    }
  }
  assert.notEqual(render(faces[0]),render(faces[1]));
  assert.equal(library,render({id:amp.id}));
});

test('Mark IIC+ board image uses the front drawing, including all five faders and each button offset',()=>{
  const ratio=width/panel.crop[2];
  assert.ok(Math.abs(height-ratio*panel.crop[3])<=1);
  assert.equal(panel.controls.length,20);
  for(const {key,type,x,y,w,lightOffset} of panel.controls){
    const name=key==='@power'?'Power':key.split('_')[0];
    const [cx,cy]=controls[name].point;
    if(type==='dial') assert.equal(controls[name].lightOffset,lightOffset);
    const axis=x+(type==='push' ? (.038+.256/2-.5)*w : 0);
    assert(Math.abs(cx-axis*ratio)<.12 && Math.abs(cy-y*ratio)<.12,name+' axis');
  }
  for(const n of [0,2.5,5,7.5,10]){
    const boardValues={...preset};
    for (const {key,kind} of amp.fields) if (kind==='control') boardValues[key]=n;
    const card=render({...slots[0],boardValues});
    const angle=(n/10-.5)*276;
    assert.equal(card.split('rotate('+angle+' ').length-1,7);
    const caps=Array.from(card.matchAll(/translate\(0 ([\d.\-]+)\)/g),m=>Number(m[1]));
    assert.equal(caps.length,5);
    for(const offset of caps) assert.ok(Math.abs(offset-(.5-n/10)*124*.8*ratio)<.01);
  }
});

test('Mark IIC+ mono and stereo cables meet the calibrated casing on the board and during insertion',()=>{
  const unit=slots[0],{width,height}=unit.tile;
  const scale=Math.min(width/contacts.width,height/contacts.height);
  assert.equal(cardStopsDash(unit),true);
  const inset=(width-contacts.width*scale)/2+contacts.margin*scale+6;
  assert.equal(cardInset(unit,unit.tile),inset);
  for(const lanes of [[0],[1,2]]){
    const cables=['in','1'].flatMap(from=>lanes.map((lane,n)=>({
      from,to:from==='in'?'1':'out',outlet:n,inlet:n,lane
    })));
    const layout=arrange([unit],cables,indexCables(cables),116);
    for(const cable of cables){
      const id=cableId(cable),route=layout.routes.get(id);
      assert.equal(cable.from==='1'?route.sourceInset:route.targetInset,inset);
      assert.equal(route.dashLanding,cable.lane===2 && cable.to==='1');
      assert.equal(cardInset(unit,makeRoom(layout,id,unit,lanes.length===2).size),inset);
    }
  }
});
