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
const json=file=>JSON.parse(readFileSync(new URL(file,import.meta.url)));
const amp=json('../../hardware/fixtures/hiamp.json');
const view=json('../src/modules/hardware/hiampCard.json');
const contacts=json('../src/modules/hardware/cardContacts.json')[amp.id];
const defaults=Object.fromEntries(amp.fields.map(({key,value})=>[key,value]));
const slot=(instance,changes={})=>({...amp,instance,iconUrl:'amp.webp',boardValues:{...defaults,...changes}});
const render=source=>renderToStaticMarkup(createElement(DeviceImage,{...source,src:'fallback.webp'}));
const cells=markup=>Object.fromEntries(Array.from(markup.matchAll(/data-card-part="(\w+)" data-frame="(\d+)"/g),
  ([,key,value])=>[key,Number(value)]));

test('DR103 library uses a single image, while the chain shows all nine controls and the pilot',()=>{
  const library=render({id:amp.id});
  assert.match(library,/cards\/hiamp\.webp/);
  assert.doesNotMatch(library,/board-card|\/views\//);
  const html=render(tileFaces([slot('1')])[0]);
  assert.match(html,/hiamp-board-card/);
  assert.match(html,/views\/hiamp-base\.webp/);
  assert.equal(Object.keys(cells(html)).length,10);
  assert.equal((html.match(/views\/hiamp-sheet\.webp/g)??[]).length,10);
  assert.equal((html.match(/rotate\(/g)??[]).length,7);
  assert.doesNotMatch(html,/<canvas|<button|NaN|\/parts\/|\/stock\//);
});

test('All seven Hiwatt axes match the panel geometry, continuous sweeps and per-axis reflection',()=>{
  const panel=drawingFor(amp).pages[0];
  const knobs=panel.controls.filter(c=>c.type==='dial');
  assert.equal(knobs.length,7);
  for(const item of [...panel.controls,...panel.lamps]) {
    const name=item.key==='@power'?'Power':item.key?.replace(/_HiAmp$/,'')??'Pilot';
    const [x,y]=view.controls[name].point;
    assert(Math.abs(x-item.x)<.1 && Math.abs(y-item.y)<.1,name+' axis');
  }
  const poses=[0,1.3,2.5,5,7.5,8.9,10];
  for(let i=0;i<poses.length;i++) {
    const source=slot('2',Object.fromEntries(knobs.map(({key},j)=>[key,poses[(i+j)%poses.length]])));
    const markup=render(tileFaces([source])[0]);
    const frames=cells(markup);
    for(const {key,arc,datum=0,lightOffset=0} of knobs) {
      const part=key.replace(/_HiAmp$/,'');
      const angle=datum+(source.boardValues[key]/10-.5)*arc;
      const frame=Math.round((.5+(angle+lightOffset)/360)*16)%16;
      assert.equal(frames[part],frame,part);
      assert(markup.includes('data-card-part="'+part+'" data-frame="'+frame+'" transform="rotate('+angle+' '),part);
    }
  }
});

test('Two DR103 copies keep input selection and level through bypass, independent of the pilot',()=>{
  const [a,b]=tileFaces([
    slot('4',{Bright_HiAmp:1,Master_HiAmp:7.14}),
    slot('8',{Bright_HiAmp:0,Master_HiAmp:1.75})
  ]);
  assert.deepEqual([a.ordinal,b.ordinal],[1,2]);
  const active=cells(render(a)),muted=cells(render({...a,bypassed:true}));
  const second=cells(render(b));
  assert.deepEqual([active.Bright,active.Power,active.Pilot],[1,3,5]);
  assert.deepEqual([second.Bright,second.Power,second.Pilot],[0,3,5]);
  assert.deepEqual(muted,{...active,Power:2,Pilot:4});
  assert.notEqual(active.Master,second.Master);
  assert.deepEqual(cells(render({...b,bypassed:true})),{...second,Power:2,Pilot:4});
});

test('Hiwatt keeps mono and stereo wire ends below the shell in slots and drag previews',()=>{
  const ampSlot=slot('1'),{width,height}=amp.tile;
  const scale=Math.min(width/contacts.width,height/contacts.height);
  assert.equal(cardStopsDash(ampSlot),true);
  const inset=(width-contacts.width*scale)/2+contacts.margin*scale+6;
  assert.equal(cardInset(ampSlot,amp.tile),inset);
  for(const lanes of [[0],[1,2]]) {
    const cables=['in','1'].flatMap(from=>lanes.map((lane,n)=>({
      from,to:from==='in'?'1':'out',outlet:n,inlet:n,lane
    })));
    const layout=arrange([ampSlot],cables,indexCables(cables),116);
    for(const cable of cables) {
      const id=cableId(cable),route=layout.routes.get(id);
      assert.equal(cable.from==='1'?route.sourceInset:route.targetInset,inset);
      assert.equal(route.dashLanding,cable.lane===2 && cable.to==='1');
      assert.equal(cardInset(ampSlot,makeRoom(layout,id,ampSlot,lanes.length===2).size),inset);
    }
  }
});
