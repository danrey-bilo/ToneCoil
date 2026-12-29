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
    "export { arrange, cardInset, cardStopsDash, socketY, makeRoom } from './board/boardLayout';",
    "export { indexCables, cableId } from './board/routing';"
  ].join('\n'),resolveDir:fileURLToPath(new URL('../src',import.meta.url))},
  bundle:true,write:false,format:'esm',platform:'node',loader:{'.css':'empty'},
  define:{'window.__JUCE__':'undefined'},
  plugins:[{name:'shared-react',setup(builder){
    builder.onResolve({filter:/^react(-dom)?(\/|$)/},({path})=>({path:import.meta.resolve(path),external:true}));
  }}]
});
const {DeviceImage,drawingFor,arrange,cardInset,cardStopsDash,socketY,makeRoom,indexCables,cableId}=
  await import('data:text/javascript;base64,'+Buffer.from(js.outputFiles[0].contents).toString('base64'));
const read=file=>readFileSync(new URL(file,import.meta.url),'utf8');
const contacts=JSON.parse(read('../src/modules/hardware/cardContacts.json'));
const preset=read('../../collections/metal-pedals/presets/Pedal Check.tonecoilpreset');
const models=['silencer','dunlop-gcb95','tonecoil-pitch-shifter','mxr-micro-amp','boss-hm2','mxr-m108'];
const pedal=slug=>({...JSON.parse(read('../../hardware/fixtures/'+slug+'.json')),instance:'1',iconUrl:'pedal.png'});
const render=props=>renderToStaticMarkup(createElement(DeviceImage,{...props,src:props.iconUrl}));
const frames=html=>Object.fromEntries(Array.from(html.matchAll(/data-card-part="([^"]+)" data-frame="(\d+)"/g),
  ([,key,value])=>[key,Number(value)]));

test('Pedal Check drives each card from its own slot, including bypass and all 23 moving parts',()=>{
  let total=0;
  for(const slug of models){
    const slot=pedal(slug), design=drawingFor(slot);
    assert.equal(design.slug,slug);
    const section=preset.split('<Effect id="'+slot.id+'"')[1].split('</Effect>')[0];
    const values=Object.fromEntries(Array.from(section.matchAll(/key="(\w+)" (?:index|value)="([^"]+)"/g),
      ([,key,value])=>[key,Number(value)]));
    assert.deepEqual(Object.keys(values).sort(),slot.fields.map(f=>f.key).sort());
    const bypassed=section.includes('bypass="1"');
    const original=render({...slot,boardValues:values,bypassed});
    const first=frames(original);
    const second=frames(render({...slot,instance:'2',bypassed:!bypassed,
      boardValues:Object.fromEntries(slot.fields.map(f=>[f.key,f.max??1]))}));
    for(const f of slot.fields.filter(f=>f.kind==='control')){
      assert.equal(first[f.key],Math.round(32*(values[f.key]-f.min)/(f.max-f.min)),slug+' '+f.key);
      assert.equal(second[f.key],32);
      ++total;
    }
    const led=slug!=='dunlop-gcb95';
    assert.equal(first['@power'],led?Number(!bypassed):undefined);
    assert.equal(second['@power'],led?Number(bypassed):undefined);
    assert.equal(render({...slot,boardValues:values,bypassed}),original);
    assert.ok(render(slot).includes('/factory/hardware/cards/'+slug+'.webp'));
    assert.ok(!render(slot).includes('data-card-part'));
  }
  assert.equal(total,23);
});

test('black M108 has a single switchable POWER lens and eleven unlit sliders',()=>{
  const slot=pedal('mxr-m108');
  const {pages:[face],width}=drawingFor(slot);
  assert.equal(face.controls.filter(f=>f.type==='slider').length,11);
  assert.equal(face.lamps.length,1);
  assert.equal(face.lamps[0].x,width/2);
  assert.ok(face.lamps[0].y<face.controls[0].y-face.controls[0].h/2);
  assert.equal(face.lamps[0].color,'red');
  const body=bypassed=>render({...slot,bypassed,boardValues:{Band1000:10,Level:-3}})
    .replace(/data-frame="[01]" href="([^"]+)-led-[01]\.webp"/,'LED');
  assert.equal(body(true),body(false));
});

// The outer metal edges on the actual 420 px board sprites, measured at
// the R jack. Both the first and the final 10-unit dash must reach the jack
// with room left for the 4-unit space between consecutive dashes.
test('stereo dashes meet both jack collars without hiding the first dash under a pedal',()=>{
  const collars={
    'silencer':[266,420,5,4], 'mxr-m108':[420,329,7,6], 'mxr-micro-amp':[247,420,17,17],
    'dunlop-gcb95':[169,420,14,15], 'boss-hm2':[245,420,9,8], 'tonecoil-pitch-shifter':[260,420,8,7]
  };
  for(const slug of models){
    const unit=pedal(slug), {width,height}=unit.tile;
    const [w,h,...margins]=collars[slug];
    const scale=Math.min(width/w,height/h);
    for(const margin of margins){
      const edge=(width-w*scale)/2+margin*scale;
      const under=cardInset(unit,unit.tile)-edge;
      assert.ok(under>=2 && under<=6,slug+' dash overlaps the collar by '+under);
    }
  }
});

test('pedal wiring and insertion previews land on the measured mono and stereo sockets',()=>{
  for(const slug of models){
    const unit=pedal(slug);
    const card=contacts[unit.id];
    assert.equal(cardStopsDash(unit),true);
    for(const lanes of [[0],[1,2]]){
      const cables=['in','1'].flatMap(from=>lanes.map((lane,n)=>({
        from,to:from==='in'?'1':'out',outlet:n,inlet:n,lane
      })));
      const layout=arrange([unit],cables,indexCables(cables),116);
      const box=layout.boxes.get('1');
      const height=Math.min(box.height,box.width*card.height/card.width);
      for(const wire of cables){
        const id=cableId(wire),route=layout.routes.get(id);
        const offset=(card.socketY[wire.lane]-.5)*height;
        const actual=wire.from==='1'?route.sourceY:route.targetY;
        assert.ok(Math.abs(actual-(box.y+box.height/2+offset))<1e-8,slug);
        assert.equal(route.dashLanding,wire.lane===2 && wire.to==='1');
        const gap=makeRoom(layout,id,unit,lanes.length===2);
        assert.equal(socketY(unit,gap.size,gap.y,wire.lane,NaN),gap.y+offset);
        assert.equal(wire.from==='1'?route.sourceInset:route.targetInset,cardInset(unit,gap.size));
      }
    }
  }
});
