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
const amp=JSON.parse(read('../../hardware/fixtures/powerball.json'));
const {controls}=JSON.parse(read('../src/modules/hardware/powerballCard.json'));
const contacts=JSON.parse(read('../src/modules/hardware/cardContacts.json'))[amp.id];
const panel=drawingFor(amp).pages[0];
const slots=['Mirror Clean','Razor Chug'].map((name,i)=>{
  const xml=read('../../collections/iron-horizon/presets/'+name+'.tonecoilpreset');
  const params=xml.split('<Effect id="'+amp.id+'"')[1].split('</Effect>')[0];
  const boardValues=Object.fromEntries(Array.from(params.matchAll(/key="(\w+)" (?:index|value)="([^"]+)"/g),
    ([,key,value])=>[key,Number(value)]));
  assert.deepEqual(Object.keys(boardValues).sort(),amp.fields.map(field=>field.key).sort());
  return {...amp,iconUrl:'amp.webp',instance:String(i+1),boardValues};
});
const render=source=>renderToStaticMarkup(createElement(DeviceImage,{...source,src:'fallback.webp'}));
const cells=markup=>Object.fromEntries(Array.from(markup.matchAll(/data-card-part="(\w+)" data-frame="(\d+)"/g),
  ([,key,value])=>[key,Number(value)]));
const lamps=['Clean','Crunch','LoLead','HiLead'];

test('Powerball library stays static and each chain or drag copy shows its own preset before opening the panel',()=>{
  const library=render({id:amp.id});
  assert.match(library,/cards\/powerball\.webp/);
  assert.doesNotMatch(library,/board-card|\/views\//);
  const faces=tileFaces(slots);
  assert.deepEqual(faces.map(slot=>slot.ordinal),[1,2]);
  for(const [i,face] of faces.entries()) {
    const markup=render(face);
    assert.equal(markup,render(slots[i]));
    assert.match(markup,/powerball-board-card/);
    assert.match(markup,/views\/powerball-base\.webp/);
    assert.doesNotMatch(markup,/<canvas|<button|NaN|\/parts\/|\/stock\//);
    assert.equal(markup.match(/views\/powerball-sheet\.webp/g).length,30);
    const state=cells(markup);
    assert.equal(Object.keys(state).length,30);
    assert.deepEqual(lamps.filter(key=>state[key]===controls[key].frame+1),[i?'HiLead':'Clean']);
  }
  assert.notEqual(cells(render(faces[0])).Presence,cells(render(faces[1])).Presence);
});

test('Powerball card tracks all 17 panel axes and light directions across the full sweep',()=>{
  const knobs=panel.controls.filter(item=>item.type==='dial');
  assert.equal(knobs.length,17);
  const poses=[0,1.31,2.5,5,7.5,8.94,10];
  for(const [i] of poses.entries()) {
    const boardValues={...slots[0].boardValues};
    for(const [j,{key}] of knobs.entries()) boardValues[key]=poses[(i+j)%poses.length];
    const markup=render({...slots[0],boardValues});
    assert.equal(markup.match(/rotate\(/g).length,17);
    for(const {key,x,y,arc,datum=0,lightOffset=0} of knobs) {
      const name=key.replace(/_GermanGain$/,'');
      const [cx,cy]=controls[name].point;
      assert(Math.abs(cx-x)<.1 && Math.abs(cy-y)<.1,name+' axis');
      const angle=datum+(boardValues[key]/10-.5)*arc;
      const frame=Math.round((.5+(angle+lightOffset)/360)*16)%16;
      assert(markup.includes('data-card-part="'+name+'" data-frame="'+frame+'" transform="rotate('+angle+' '),name);
    }
  }
});

test('Powerball latches retain their positions in bypass while the four channels, valves and power go dark',()=>{
  const keys=amp.fields.filter(f=>f.kind==='choice').map(f=>f.key);
  assert.equal(keys.length,7);
  for(let mode=0;mode<4;mode++) {
    const boardValues=Object.fromEntries(keys.map((key,i)=>[key,(mode+i)%2]));
    boardValues.Channel_GermanGain=mode>>1;
    boardValues.LoHiGain_GermanGain=mode%2;
    for(const bypassed of [true,false]) {
      const state=cells(render({...slots[0],bypassed,boardValues}));
      for(const key of keys) {
        const name=key.replace(/_GermanGain$/,'');
        assert.equal(state[name],controls[name].frame+boardValues[key],name);
      }
      for(const [i,name] of lamps.entries()) {
        const indicator=panel.lamps[i];
        const active=!bypassed && Object.entries(indicator.when).every(([key,v])=>boardValues[key]===v);
        assert.equal(active,!bypassed && mode===i);
        assert.equal(state[name],controls[name].frame+Number(active));
      }
      assert.equal(state.Valves,bypassed?undefined:controls.Valves.frame);
      assert.equal(state.Power,controls.Power.frame+Number(!bypassed));
    }
  }
});

test('Powerball mono and stereo cable ends overlap the measured casing during routing and insertion',()=>{
  const unit=slots[0],{width,height}=unit.tile;
  const scale=Math.min(width/contacts.width,height/contacts.height);
  assert.equal(cardStopsDash(unit),true);
  const inset=(width-contacts.width*scale)/2+contacts.margin*scale+6;
  assert.equal(cardInset(unit,unit.tile),inset);
  for(const lanes of [[0],[1,2]]) {
    const cables=['in','1'].flatMap(from=>lanes.map((lane,n)=>({
      from,to:from==='in'?'1':'out',outlet:n,inlet:n,lane
    })));
    const layout=arrange([unit],cables,indexCables(cables),116);
    for(const cable of cables) {
      const id=cableId(cable),route=layout.routes.get(id);
      assert.equal(cable.from==='1'?route.sourceInset:route.targetInset,inset);
      assert.equal(route.dashLanding,cable.lane===2 && cable.to==='1');
      assert.equal(cardInset(unit,makeRoom(layout,id,unit,lanes.length===2).size),inset);
    }
  }
});
