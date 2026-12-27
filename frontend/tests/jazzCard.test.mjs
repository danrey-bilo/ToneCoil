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
    "export { baffleFor } from './modules/hardware/baffles';",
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
const {DeviceImage,drawingFor,baffleFor,tileFaces,arrange,cardInset,cardStopsDash,makeRoom,indexCables,cableId}=
  await import('data:text/javascript;base64,'+Buffer.from(js.outputFiles[0].contents).toString('base64'));
const read=file=>readFileSync(new URL(file,import.meta.url),'utf8');
const amp=JSON.parse(read('../../hardware/fixtures/jazz-combo.json'));
const view=JSON.parse(read('../src/modules/hardware/jazzCard.json'));
const {width,height,controls}=view;
const contacts=JSON.parse(read('../src/modules/hardware/cardContacts.json'))[amp.id];
const panel=drawingFor(amp).pages[0];
const xml=read('../../collections/velvet-room/presets/Stereo Jazz Clean 1.tonecoilpreset');
const params=xml.split('<Effect id="'+amp.id+'"')[1].split('</Effect>')[0];
const project=fields=>Object.fromEntries(fields.filter(([key])=>key.endsWith('_Roland120')));
const preset=project(Array.from(params.matchAll(/key="([\w.]+)" (?:index|value)="([^"]+)"/g),
  ([,key,value])=>[key,Number(value)]));
const defaults=project(amp.fields.map(({key,value})=>[key,value]));
const slots=[preset,defaults].map((boardValues,i)=>({...amp,iconUrl:'amp.webp',instance:String(i+1),boardValues}));
const render=source=>renderToStaticMarkup(createElement(DeviceImage,{...source,src:'fallback.webp'}));
const cells=markup=>Object.fromEntries(Array.from(markup.matchAll(/data-card-part="(\w+)" data-frame="(\d+)"/g),
  ([,key,value])=>[key,Number(value)]));

test('Jazz Combo keeps the library static and loads Stereo Jazz Clean 1 next to a factory copy',()=>{
  assert.deepEqual(Object.keys(preset).sort(),Object.keys(amp.panel.equipment.amp.anchors).sort());
  assert.deepEqual(Object.keys(defaults).sort(),Object.keys(preset).sort());
  assert.equal(preset.Volume_Roland120,4.14063);
  assert.equal(defaults.Volume_Roland120,2.2);
  const library=render({id:amp.id});
  assert.match(library,/cards\/jazz-combo\.webp/);
  assert.doesNotMatch(library,/board-card|\/views\//);
  const faces=tileFaces(slots);
  assert.deepEqual(faces.map(slot=>slot.ordinal),[1,2]);
  for(const [i,face] of faces.entries()){
    const markup=render(face);
    assert.equal(markup,render(slots[i]));
    assert.match(markup,/jazz-board-card/);
    assert.match(markup,/views\/jazz-combo-base\.webp/);
    assert.doesNotMatch(markup,/<canvas|<button|NaN|\/parts\/|\/stock\/|hp-rig|microphone/);
    assert.equal(markup.match(/views\/jazz-combo-sheet\.webp/g).length,12);
    assert.equal(Object.keys(cells(markup)).length,12);
  }
  const [a,b]=faces.map(face=>cells(render(face)));
  assert.deepEqual(Object.keys(a).filter(key=>a[key]!==b[key]),['Volume']);
});

test('Jazz Combo keeps nine shaft axes, the rocker, the toggle and the pilot on the inset faceplate',()=>{
  const baffle=baffleFor(amp.id);
  assert.equal(baffle.mount,'inset');
  assert.equal(width/height,baffle.ratio);
  assert.deepEqual(view.panel,panel.crop);
  assert.equal(panel.controls.length,11);
  const near=({x,y},{point:[cx,cy]})=>Math.abs(cx-x)<.1 && Math.abs(cy-y)<.1;
  for(const control of panel.controls){
    const key=control.key==='@power'?'Power':control.key.replace(/_Roland120$/,'');
    assert(near(control,controls[key]),key+' axis');
  }
  assert.equal(panel.lamps.length,1);
  assert(near(panel.lamps[0],controls.Pilot));
  assert.equal(panel.lamps[0].color,'red');
  assert.equal(panel.lamps[0].mounting,'pilot');
});

test('Jazz Combo follows eight 270 degree pots and all three inverted Chorus, Off and Vibrato stops',()=>{
  const knobs=panel.controls.filter(item=>item.type==='dial');
  const selector=knobs.find(item=>item.key==='VibChr_Roland120');
  assert.equal(knobs.length,9);
  assert.equal(selector.flip,true);
  assert.equal(selector.arc,104);
  const poses=[0,1.31,2.5,5,7.5,8.94,10];
  for(const [i] of poses.entries()){
    const boardValues={...preset};
    for(const [j,item] of knobs.entries()) boardValues[item.key]=item===selector?i%3:poses[(i+j)%poses.length];
    const markup=render({...slots[0],boardValues});
    assert.equal(markup.match(/rotate\(/g).length,9);
    for(const {key,datum=0,lightOffset=0} of knobs){
      const name=key.replace(/_Roland120$/,'');
      const angle=datum+(name==='VibChr'?[52,0,-52][i%3]:(boardValues[key]/10-.5)*270);
      const frame=Math.round((.5+(angle+lightOffset)/360)*16)%16;
      assert(markup.includes('data-card-part="'+name+'" data-frame="'+frame+'" transform="rotate('+angle+' '),name);
    }
  }
});

test('Jazz Combo power and red pilot share the slot bypass while Bright, effect and mic choices stay independent',()=>{
  for(const Bright_Roland120 of [0,1]) for(const VibChr_Roland120 of [0,1,2]){
    const boardValues={...preset,Bright_Roland120,VibChr_Roland120};
    for(const bypassed of [true,false]){
      const source={...slots[0],bypassed,boardValues};
      const markup=render(source);
      const state=cells(markup);
      assert.equal(state.Bright,controls.Bright.frame+Bright_Roland120);
      assert.equal(state.Power,controls.Power.frame+Number(!bypassed));
      assert.equal(state.Pilot,controls.Pilot.frame+Number(!bypassed));
      assert.equal(markup,render({...source,boardValues:{...boardValues,Bypass:1,'cab.profile':3,
        'mic.a':2,'mic.b':1,'mic.a.x':.1,'mic.b.y':.5,'load.model':1}}));
    }
  }
});

test('Jazz Combo mono and stereo cables meet the calibrated casing on the board and during insertion',()=>{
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
