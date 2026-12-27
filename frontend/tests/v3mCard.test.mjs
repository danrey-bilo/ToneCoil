import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { createElement } from 'react';
import { renderToStaticMarkup } from 'react-dom/server';

const js = await build({
  stdin: { contents: [
    "export { DeviceImage } from './modules/DeviceImage';",
    "export { BoardSelectors, SelectorContext } from './modules/hardware/V3MCard';",
    "export { drawingFor } from './modules/hardware/registry';",
    "export { tileFaces } from './board/tiles';",
    "export { cardInset, cardStopsDash } from './board/boardLayout';"
  ].join('\n'), resolveDir:fileURLToPath(new URL('../src',import.meta.url)) },
  bundle:true, write:false, format:'esm', platform:'node', loader:{'.css':'empty'},
  define:{'window.__JUCE__':'undefined'},
  plugins:[{name:'shared-react',setup(builder) {
    builder.onResolve({filter:/^react(-dom)?(\/|$)/},({path})=>({path:import.meta.resolve(path),external:true}));
  }}]
});
const {DeviceImage, BoardSelectors, SelectorContext, drawingFor, tileFaces, cardInset, cardStopsDash} =
  await import('data:text/javascript;base64,'+Buffer.from(js.outputFiles[0].contents).toString('base64'));
const json=file=>JSON.parse(readFileSync(new URL(file,import.meta.url)));
const amp=json('../../hardware/fixtures/v3m.json');
const view=json('../src/modules/hardware/v3mCard.json');
const defaults=Object.fromEntries(amp.fields.map(({key,value})=>[key,value]));
const {id,tile}=amp;
const slot=(instance,edits)=>({
  id, instance, tile, iconUrl:'fallback.webp', name:amp.name, family:amp.family, bypassed:false,
  boardValues:{...defaults,...Object.fromEntries(Object.entries(edits).map(([k,v])=>[k+'_CarvinV3M',v]))}
});
const render=(props,selectors=null)=>renderToStaticMarkup(createElement(SelectorContext.Provider,{value:selectors},
  createElement(DeviceImage,{...props,src:'fallback.webp'})));
const cells=markup=>Object.fromEntries(Array.from(markup.matchAll(/data-card-part="(\w+)" data-frame="(\d+)"/g),
  ([,key,value])=>[key,Number(value)]));

test('V3M board reads all twenty front axes before any panel opens and keeps the library static',()=>{
  const front=drawingFor(amp).pages[0];
  const knobs=front.controls.filter(c=>c.type==='dial');
  assert.equal(knobs.length,20);
  const poses=[0,2.5,5,7.5,10];
  const source=slot('21',{});
  for (const [i,c] of knobs.entries()) source.boardValues[c.key]=poses[i%5];
  const html=render(tileFaces([source])[0]);
  assert.match(html,/v3m-board-card/);
  assert.match(html,/views\/v3m-base\.webp/);
  assert.equal(Object.keys(cells(html)).length,34);
  assert.equal((html.match(/rotate\(/g)??[]).length,20);
  assert.doesNotMatch(html,/<canvas|<button|NaN|\/parts\/|\/stock\/|data-card-part="Boost"/);
  for (const [i,{key,x,y,arc,lightOffset}] of knobs.entries()) {
    const name=key.replace(/_CarvinV3M$/,'');
    const angle=(poses[i%5]/10-.5)*arc;
    const [cx,cy]=view.controls[name].point;
    assert.ok(Math.abs(cx-x)<.1 && Math.abs(cy-y)<.1,name);
    assert.ok(html.includes('data-card-part="'+name+'" data-frame="'+cells(html)[name]+'" transform="rotate('+angle+' '),name);
    assert.equal(cells(html)[name],Math.round((.5+(angle+lightOffset)/360)*16)%16);
  }
  assert.match(render({id}),/cards\/v3m\.webp/);
  assert.doesNotMatch(render({id}),/board-card|\/views\//);
});

test('V3M mode levers, reverse order of channel banks, physical power and four lens colours follow each slot',()=>{
  const [a,b]=tileFaces([
    slot('1',{Channel:0,MultiSwitch3:0,MultiSwitch2:1,MultiSwitch1:2,EqX3:1,EqX2:0,EqX1:1,
      BoostActive:1,LedButton:1,LedColor:0,Power:0}),
    slot('2',{Channel:1,MultiSwitch3:2,MultiSwitch2:0,MultiSwitch1:1,EqX3:0,EqX2:1,EqX1:0,
      BoostActive:0,LedButton:1,LedColor:1,Power:2})
  ]);
  const frames=props=>{
    const f=cells(render(props));
    return [f.MultiSwitch3,f.MultiSwitch2,f.MultiSwitch1, f.EqX3,f.EqX2,f.EqX1,
      f.Override,f.Select, f.Power,f.BoostActive,f.Channel3,f.Channel2,f.Channel1,f.Bay];
  };
  assert.deepEqual(frames(a),[2,1,0, 2,0,2, 0,0, 4,6,7,9,12,32]);
  assert.deepEqual(frames(b),[0,2,1, 0,2,0, 0,2, 4,5,7,10,11,48]);
  assert.deepEqual(frames({...a,bypassed:true}),[2,1,0, 2,0,2, 0,0, 3,5,7,9,11,undefined]);
  assert.deepEqual(frames(slot('3',{Channel:2,LedButton:0,BoostActive:1})).slice(-8),[2,0,4,6,8,9,11,16]);
  assert.equal(render(b),render({...b,boardValues:{...b.boardValues,Power_CarvinV3M:0,Boost_CarvinV3M:0}}));
});

test('CH 3 preserves the independent local SELECT latch for board and drag copies until the preset changes',()=>{
  const selectors=new BoardSelectors();
  const a=slot('1',{Channel:2}),b=slot('2',{Channel:2});
  const latch=(source,store=selectors)=>cells(render(source,store)).Select;
  let changes=0;
  const unsubscribe=selectors.subscribe(()=>changes++);
  selectors.set('1/Channel_CarvinV3M',1);
  selectors.set('1/Channel_CarvinV3M',1);
  assert.equal(changes,1);
  assert.equal(latch(tileFaces([a])[0]),2);
  assert.equal(latch(a),2);
  assert.equal(latch(b),0);
  assert.equal(latch(slot('1',{Channel:0})),0);
  assert.equal(latch(a,new BoardSelectors()),0);
  unsubscribe();
  selectors.set('1/Channel_CarvinV3M',0);
  assert.equal(changes,1);
  assert.equal(latch(a),0);
});

test('V3M dash and wire end seat under the measured steel edge',()=>{
  const card=json('../src/modules/hardware/cardContacts.json')[id];
  const source=slot('1',{});
  const scale=Math.min(tile.width/card.width,tile.height/card.height);
  assert.equal(cardStopsDash(source),true);
  assert.equal(cardInset(source,tile),(tile.width-card.width*scale)/2+card.margin*scale+6);
});
