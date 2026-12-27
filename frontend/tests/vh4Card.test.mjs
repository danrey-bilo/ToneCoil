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
const amp=JSON.parse(read('../../hardware/fixtures/vh4.json'));
const {width,height,controls}=JSON.parse(read('../src/modules/hardware/vh4Card.json'));
const contacts=JSON.parse(read('../src/modules/hardware/cardContacts.json'))[amp.id];
const panel=drawingFor(amp).pages[0];
const xml=read('../../collections/iron-horizon/presets/Aurora Shimmer.tonecoilpreset');
const params=xml.split('<Effect id="'+amp.id+'"')[1].split('</Effect>')[0];
const preset=Object.fromEntries(Array.from(params.matchAll(/key="(\w+)" (?:index|value)="([^"]+)"/g),
  ([,key,value])=>[key,Number(value)]));
const defaults=Object.fromEntries(amp.fields.map(({key,value})=>[key,value]));
const slots=[preset,defaults].map((boardValues,i)=>({...amp,iconUrl:'amp.webp',instance:String(i+1),boardValues}));
const render=source=>renderToStaticMarkup(createElement(DeviceImage,{...source,src:'fallback.webp'}));
const cells=markup=>Object.fromEntries(Array.from(markup.matchAll(/data-card-part="(\w+)" data-frame="(\d+)"/g),
  ([,key,value])=>[key,Number(value)]));
const channels=['Channel1','Channel2','Channel3','Channel4'];

test('VH4 keeps the library static and shows Aurora Shimmer beside an untouched factory instance',()=>{
  assert.deepEqual(Object.keys(preset).sort(),Object.keys(defaults).sort());
  assert.equal(preset.ChannelSwitch_Diezel,0);
  assert.equal(defaults.ChannelSwitch_Diezel,2);
  const library=render({id:amp.id});
  assert.match(library,/cards\/vh4\.webp/);
  assert.doesNotMatch(library,/board-card|\/views\//);
  const faces=tileFaces(slots);
  assert.deepEqual(faces.map(slot=>slot.ordinal),[1,2]);
  for(const [i,face] of faces.entries()){
    const markup=render(face);
    assert.equal(markup,render(slots[i]));
    assert.match(markup,/vh4-board-card/);
    assert.match(markup,/views\/vh4-base\.webp/);
    assert.doesNotMatch(markup,/<canvas|<button|NaN|\/parts\/|\/stock\//);
    assert.equal(markup.match(/views\/vh4-sheet\.webp/g).length,32);
    const state=cells(markup);
    assert.equal(Object.keys(state).length,32);
    assert.deepEqual(channels.filter(key=>state[key]===controls[key].frame+1),[i?'Channel3':'Channel1']);
  }
  assert.notEqual(cells(render(faces[0])).Deep,cells(render(faces[1])).Deep);
});

test('VH4 centres all 32 controls on the real panel and follows each dial over 270 degrees',()=>{
  assert.deepEqual(panel.crop,[0,0,width,height]);
  assert.equal(panel.controls.length,32);
  for(const {key,option,x,y} of panel.controls){
    const name=option!==undefined?channels[option]:key==='@power'?'Power':key.replace(/_Diezel$/,'');
    const [cx,cy]=controls[name].point;
    assert(Math.abs(cx-x)<.1 && Math.abs(cy-y)<.1,name+' axis');
  }
  const knobs=panel.controls.filter(item=>item.type==='dial');
  assert.equal(knobs.length,23);
  const poses=[0,1.31,2.5,5,7.5,8.94,10];
  for(const [i] of poses.entries()){
    const boardValues={...preset};
    for(const [j,{key}] of knobs.entries()) boardValues[key]=poses[(i+j)%poses.length];
    const markup=render({...slots[0],boardValues});
    assert.equal(markup.match(/rotate\(/g).length,23);
    for(const {key,arc,datum=0,lightOffset=0} of knobs){
      assert.equal(arc,270);
      const name=key.replace(/_Diezel$/,'');
      const angle=datum+(boardValues[key]/10-.5)*arc;
      const frame=Math.round((.5+(angle+lightOffset)/360)*16)%16;
      assert(markup.includes('data-card-part="'+name+'" data-frame="'+frame+'" transform="rotate('+angle+' '),name);
    }
  }
});

test('VH4 lights only the selected channel and retains independent Bright lever positions in bypass',()=>{
  const bright=panel.controls.filter(c=>c.type==='lever').map(c=>c.key).sort();
  assert.deepEqual(bright,[1,2,3,4].map(n=>'Ch'+n+'Bright_Diezel'));
  const keys=panel.controls.filter(c=>c.type==='channel');
  assert.deepEqual(keys.map(c=>[c.key,c.option]),[0,1,2,3].map(i=>['ChannelSwitch_Diezel',i]));
  for(const mode of [0,1,2,3]) for(let mask=0;mask<16;mask++){
    const boardValues={...preset,ChannelSwitch_Diezel:mode};
    for(const [i,key] of bright.entries()) boardValues[key]=(mask>>i)&1;
    for(const bypassed of [true,false]){
      const state=cells(render({...slots[0],bypassed,boardValues}));
      for(const key of bright){
        const name=key.replace(/_Diezel$/,'');
        assert.equal(state[name],controls[name].frame+boardValues[key],name);
      }
      for(const [i,name] of channels.entries())
        assert.equal(state[name],controls[name].frame+Number(!bypassed && mode===i),name);
      assert.equal(state.Power,controls.Power.frame+Number(!bypassed));
    }
  }
});

test('VH4 mono and stereo cables meet the calibrated casing on the board and during insertion',()=>{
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
