import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const js = await build({
  stdin: { contents: [
    'registry','lighting','baffles','weave','lead','detents','gesture','motion','graduation','../equipmentBindings',
    '../../../atelier/adjust'
  ].map(name => "export * from './" + name + "';").join('\n'),
    resolveDir: fileURLToPath(new URL('../src/modules/hardware/',import.meta.url)) },
  bundle:true, write:false, format:'esm', platform:'node'
});
const hardware = await import('data:text/javascript;base64,'+Buffer.from(js.outputFiles[0].contents).toString('base64'));
const read = name => JSON.parse(readFileSync(new URL('../../hardware/'+name+'.json',import.meta.url)));
const fixture = name => read('fixtures/'+name);
const near = (x,y) => assert.ok(Math.abs(x-y)<1e-8, x+' differs from '+y);
const baseline = read('controls');
const cards = JSON.parse(readFileSync(new URL('../src/modules/hardware/cards.json',import.meta.url)));
const finishes = read('renderer/finishes');

test('legacy front and rear controls still match the approved panels including bound channel controls',()=>{
  const studies = new Map([
    ['mark-iic-plus',[20,3]],
    ['mark-v',[45,10]],
    ['triple-crown',[28,6]],
    ['california-tweed',[8,1]],
    ['ibanez-ts9',[4]],
    ['silencer',[4]],
    ['mxr-m108',[12]],
    ['mxr-micro-amp',[2]],
    ['dunlop-gcb95',[3]],
    ['boss-hm2',[5]],
    ['tonecoil-pitch-shifter',[4]],
  ]);
  const published=[...hardware.instruments.values()].filter(panel=>!studies.has(panel.slug));
  const oldViews=Object.entries(baseline).filter(([name])=>!studies.has(name.split('/')[0]));
  let total=0, extra=0;
  assert.equal(published.length,16);
  assert.equal(hardware.instruments.size,16+studies.size);
  for (const [id,design] of hardware.instruments) {
    const {slug}=design;
    const slot=fixture(slug);
    assert.equal(slot.id,id);
    const panel=hardware.drawingFor(slot);
    assert.ok(panel,slug);
    if (studies.has(slug)) {
      assert.equal(cards[id],slug);
      assert.deepEqual(panel.pages.map(page=>page.controls.length),studies.get(slug));
    }
    const eq=slot.panel.equipment;
    const amp=eq.amp??eq;
    const {bound,fields}=hardware.equipmentBindings(slot,amp.sprites);
    for(const [side,page] of panel.pages.entries()){
      const name=slug+(side?'/rear':'/front');
      const actual=page.controls.map(({key,type,dial,option,x,y,w,h})=>{
        assert.ok(x>=w/2 && x+w/2<=panel.width && y>=h/2 && y+h/2<=panel.height,name+' '+key);
        if(dial) assert.ok(finishes[dial]&&!finishes[dial].columns,dial);
        const field=bound.get(key)??fields.get(key);
        assert.ok(key==='@power' || field,key);
        const kind=type==='slider'?'fader':type==='dial'?'dial':'switch';
        const extra=type==='override'||type==='select'?type:option;
        return [kind,field?.key??key,extra].filter(n=>n!==undefined).join(' ');
      });
      assert.deepEqual(actual.sort(),[...baseline[name]].sort(),name);
      if (studies.has(slug)) extra+=actual.length;
      else total+=actual.length;
    }
    const altered=structuredClone(slot);
    const e=altered.panel.equipment;
    (e.amp??e).anchors.unexpected=[0,0];
    assert.equal(hardware.drawingFor(altered),undefined);
  }
  assert.equal(total,235);
  assert.equal(oldViews.length,28);
  assert.equal(oldViews.flatMap(([,controls])=>controls).length,311);
  const sizes=[...studies.values()].flat();
  assert.equal(extra,sizes.reduce((a,b)=>a+b,0));
  assert.equal(Object.keys(baseline).length,28+sizes.length);
  assert.equal(Object.values(baseline).flat().length,311+extra);
});

test('TS9 keeps the three package ranges, separate host quality and a single sprung pedal',()=>{
  const slot = fixture('ibanez-ts9');
  assert.equal(slot.id,'fa1de2e2-102b-4edf-b3b5-23ceaeddedf0');
  assert.equal(slot.version,'1.0.2');
  const {pages} = hardware.drawingFor(slot);
  const controls=pages[0].controls;
  assert.deepEqual(controls.map(c=>[c.key,c.type]),[
    ['Drive','dial'],['Level','dial'],['Tone','dial'],['@power','pad']
  ]);
  assert.equal(pages[0].hinge,undefined);
  assert.equal(controls[3].filmedTread,true);
  const [drive,level,tone]=controls;
  assert.deepEqual([drive.dial,level.dial,tone.dial],['ts-drive','ts-level','ts-tone']);
  assert.equal(drive.w,level.w);
  assert(tone.w<drive.w);
  assert.equal(drive.y,level.y);
  assert.equal(drive.x+level.x,2*tone.x);
  for(const knob of [drive,level,tone]) {
    assert.equal(knob.arc,300);
    const field=slot.fields.find(f=>f.key===knob.key);
    assert.deepEqual([field.min,field.max,field.step],[0,10,.001]);
    assert.deepEqual(slot.panel.equipment.anchors[knob.key],[Math.round(knob.x/1.28),Math.round(knob.y/2.112)]);
  }
  assert.deepEqual(slot.fields.map(f=>[f.key,f.value]),[
    ['Drive',9.375],['Tone',10],['Level',6.328125],['Oversample',1]
  ]);
  assert.equal(slot.panel.equipment.anchors.Oversample,undefined);
  assert.deepEqual(slot.fields[3].items,['Off','On']);
});

test('California Tweed separates rear reverb from front master and keeps all five wattage stops',()=>{
  const slot = fixture('california-tweed');
  const {pages} = hardware.drawingFor(slot);
  assert.equal(pages.length,2);
  const names = ['Gain','Treble','Mid','Bass','Presence','Master'];
  const keys = [...names.map(n=>n+'_CaliforniaTweed'),'MultiWatt','@power'];
  const controls = [...pages[0].controls].sort((a,b)=>a.x-b.x);
  assert.deepEqual(controls.map(c=>c.key),keys);
  const [reverb] = pages[1].controls;
  assert.equal(pages[1].controls.length,1);
  assert.equal(reverb.key,'Reverb_CaliforniaTweed');
  assert.equal(reverb.dial,'ctw-knob');
  assert.equal(reverb.arc,270);
  assert.ok(reverb.y>=1024);
  assert.equal(controls[5].x,1338);
  assert.deepEqual(controls.slice(0,6).map(c=>c.arc),names.map(()=>270));
  assert.equal(slot.fields[7].key,controls[5].key);
  assert.equal(slot.fields[5].key,reverb.key);
  assert.deepEqual(slot.panel.sections.map(s=>s.controls),
    [keys.slice(0,-1),[reverb.key]]);
  const selector = controls[6];
  assert.equal(selector.arc,120);
  assert.equal(selector.dial,'ctw-knob');
  const field = slot.fields.find(f=>f.key===selector.key);
  assert.deepEqual(field.items,['2 W','10 W','20 W','30 W','40 W']);
  assert.equal(field.value,4);
  assert.equal(controls[7].lever,'mark-power');
  assert.equal(pages[0].lamps.length,1);
  assert.equal(pages[0].lamps[0].color,'amber');
});

test('Triple Crown reads the Clean to HI selector in reverse bank order and keeps the rear levels distinct',()=>{
  const slot=fixture('triple-crown');
  const [front,rear]=hardware.drawingFor(slot).pages;
  const row=(face,name)=>face.controls.filter(c=>c.key.endsWith('_'+name+'_MesaTripleCrown'))
    .sort((a,b)=>a.x-b.x).map(c=>c.key.slice(0,3));
  assert.deepEqual(row(front,'Gain'),['Ch1','Ch2','Ch3']);
  assert.deepEqual(row(rear,'Reverb'),['Ch3','Ch2','Ch1']);
  assert.deepEqual(front.lamps.slice(2).map(l=>l.when.Channel_MesaTripleCrown),[2,1,0]);
  assert.deepEqual(front.lamps.slice(0,2).map(l=>l.when),[{SoloOn_MesaTripleCrown:1},{ReverbOn_MesaTripleCrown:1}]);
  const soak=front.controls.filter(c=>c.key.includes('MultiSoak'));
  assert.equal(soak.length,3);
  for(const knob of soak){
    assert.equal(knob.arc,126.5625);
    assert.deepEqual(slot.fields.find(f=>f.key===knob.key).items,['3 W','7 W','20 W','50 W','100 W']);
  }
  const main=front.controls.find(c=>c.key==='@power');
  assert.deepEqual([main.lever,main.horizontal,main.flip],['tc-power',true,true]);
});

test('Mark V has three independent channel banks, bipolar EQ and a rear selector',()=>{
  const slot=fixture('mark-v');
  assert.equal(slot.id,'d31154a9-8b5f-4abf-b079-d2e728d2c564');
  const [front,rear]=hardware.drawingFor(slot).pages;
  const pots=page=>page.controls.filter(c=>c.type==='dial');
  assert.equal(pots(front).length,23);
  assert.equal(pots(rear).length,5);
  assert.deepEqual(pots(rear).filter(c=>c.dial==='mv-selector').map(c=>c.key),['Channel_MesaMarkV']);
  const bands=slot.fields.filter(f=>/^Eq\d+Hz_/.test(f.key));
  assert.equal(bands.length,5);
  for(const band of bands)assert.deepEqual([band.min,band.max],[-10,10]);
  assert.deepEqual(front.lamps.slice(0,3).map(l=>l.when.Channel_MesaMarkV),[0,1,2]);
  assert.equal(front.controls.filter(c=>c.key==='@power').length,1);
});

test('Mark V channel shortcuts cover each lens and CH legend without touching nearby tone labels',()=>{
  const [front,rear]=hardware.drawingFor(fixture('mark-v')).pages;
  const selector=rear.controls.find(c=>c.dial==='mv-selector');
  const buttons=front.lamps.filter(lamp=>lamp.choice);
  assert.equal(buttons.length,3);
  for(const [index,lamp] of buttons.entries()) {
    const {key,option,area:[left,top,w,h]}=lamp.choice;
    assert.equal(key,selector.key);
    assert.equal(option,index);
    assert.deepEqual(lamp.when,{[key]:index});
    const inside=(x,y,width,height)=>x-width/2>=left && x+width/2<=left+w &&
      y-height/2>=top && y+height/2<=top+h;
    assert.ok(inside(lamp.x,lamp.y,lamp.d,lamp.d));
    const nearby=front.print.filter(label=>Math.abs(label.x-lamp.x)<w/2);
    const legends=nearby.filter(label=>label.text==='CH'||label.text===String(index+1));
    assert.equal(legends.length,2);
    for(const label of legends) assert.ok(inside(label.x,label.y,label.width,label.size));
    const tone=nearby.filter(label=>['PRESENCE','BASS'].includes(label.text));
    assert.equal(tone.length,2);
    for(const label of tone) assert.ok(label.y+label.size/2<=top || label.y-label.size/2>=top+h);
  }
});

test('Mark IIC+ has seven front and two rear skirts, six independent buttons and three two-way levers',()=>{
  const slot=fixture('mark-iic-plus');
  assert.equal(slot.id,'6e5c01fe-e1be-4e91-8657-74718ac8cb6e');
  assert.equal(cards[slot.id],'mark-iic-plus');
  assert.equal(slot.fields.length,22);
  const panel=hardware.drawingFor(slot);
  assert.deepEqual(panel.pages.map(p=>p.controls.length),[20,3]);
  const [front,rear]=panel.pages;
  const keys=(page,type)=>page.controls.filter(c=>c.type===type).map(c=>c.key.split('_')[0]);
  assert.deepEqual(keys(front,'dial'),['Volume','Treble','Bass','Middle','Master','LeadDrive','LeadMaster']);
  assert.deepEqual(keys(front,'push'),['Bright1','TrebleShift','BassShift','Deep','Lead','Bright2']);
  assert.deepEqual(keys(front,'slider'),[80,240,750,2200,6600].map(hz=>'Band'+hz+'Hz'));
  assert.deepEqual(keys(front,'lever'),['Eq','@power']);
  assert.deepEqual(keys(rear,'dial'),['Presence','Reverb']);
  assert.deepEqual(keys(rear,'lever'),['Class']);
  for (const control of panel.pages.flatMap(p=>p.controls)) {
    const {type,key}=control;
    const field=slot.fields.find(f=>f.key===key);
    if(type==='dial'){
      assert.deepEqual([control.dial,control.arc,control.skirtZero],['skirted',276,true]);
    }
    if(type==='dial'||type==='slider') assert.deepEqual([field.min,field.max],[0,10]);
    if(type==='lever') {
      assert.equal(!!control.flip,key==='Eq_MesaMarkIICPlus');
      assert.equal(control.singlePress,true,key+' must ignore key repeat');
    }
    if(key==='@power') assert.equal(slot.canBypass,true);
    else if(field.kind==='choice') assert.deepEqual(field.items,
      key==='Class_MesaMarkIICPlus'?['Class A','Simul-Class']:['Off','On']);
  }
});

test('the scale and the DSP range can differ without moving the stop or quantising the value',()=>{
  let checks=0;
  for(const [slug,from,to] of [['jca100h',0,11],['super-sonic',1,10]]){
    const slot=fixture(slug);
    const layout=hardware.drawingFor(slot);
    for(const dial of layout.pages[0].controls.filter(c=>c.type==='dial')){
      const field=slot.fields.find(f=>f.key===dial.key);
      // Keep coverage of the alternate 0–11 face as a conversion case.
      // The blue NORMAL version now carries the matching native 0–9 print.
      if(slug==='jca100h'){
        assert.deepEqual([field.min,field.max,dial.arc,dial.scale.steps],[0,9,292,9]);
        assert.equal(hardware.printedScale(field,dial.scale),undefined);
      }
      const series=slug==='jca100h'?{...dial.scale,steps:11}:dial.scale;
      const project=hardware.printedScale(field,series);
      assert.equal(typeof project,'function');
      const save=structuredClone(field);
      for(let n=0;n<=100;n++){
        near(project(field.min+(field.max-field.min)*n/100),from+(to-from)*n/100);
        checks++;
      }
      assert.deepEqual(field,save);
    }
  }
  assert.equal(checks,1515);
});

test('speaker cones stay circular in cabinet space and microphone movement is invertible',()=>{
  const california=new Map([
    ['road-king-vintage-412',4],
    ['rectifier-traditional-412',4],
    ['road-king-212',2],
    ['california-tweed-112',1],
  ]);
  let positions=0,drivers=0,combos=0;
  let newPositions=0,newDrivers=0,newCount=0;
  for(const [id,slug] of hardware.cabinets){
    const slot=fixture(slug);
    const face=hardware.baffleFor(id);
    assert.equal(slot.id,id);
    assert.equal(face.slug,slug);
    const eq=slot.panel.equipment;
    const {area,speakerCircles}=eq.cabinet??eq;
    const added=california.has(slug);
    if(added){
      assert.equal(cards[id],slug);
      assert.equal(face.drivers.length,california.get(slug));
      assert.equal(speakerCircles.length,2);
      newCount++;
    }
    combos+=Number(eq.kind==='combo');
    for(const [index,d] of face.drivers.entries()){
      if(added) newDrivers++; else drivers++;
      const box=hardware.driverRect(face,d);
      near(box.width,box.height/face.ratio);
      near(box.x+box.width/2,d[0]);
      near(box.y+box.height/2,d[1]);
      for(const [x,y,r] of face.drivers.slice(0,index)){
        assert.ok(Math.hypot(d[0]-x,(d[1]-y)/face.ratio)>=r+d[2],slug+' cone overlap');
      }
    }
    for (const [i,circle] of speakerCircles.entries()){
      const [x,y,r]=face.drivers[i]??face.drivers[0];
      const tr=hardware.projection(face,area,circle,i);
      const ox=(circle[0]+circle[2]/2)/1000,oy=(circle[1]+circle[3]/2)/1000;
      const center=tr.project({x:ox,y:oy});
      near(center.x*area[2]+area[0],x);
      near(center.y*area[3]+area[1],y);
      for(let a=0;a<360;a++){
        const angle=Math.PI*a/180;
        const u=Math.cos(angle)*circle[2]/2000, v=Math.sin(angle)*circle[3]/2000;
        const hit=tr.project({x:ox+u,y:oy+v});
        const dx=hit.x-center.x,dy=hit.y-center.y;
        near(Math.hypot(dx*area[2],dy*area[3]/face.ratio/hardware.driverForeshortening(face,i)),r*.87);
        const inverse=tr.delta({x:dx,y:dy});
        near(inverse.x,u);
        near(inverse.y,v);
        if(added) newPositions++; else positions++;
      }
    }
  }
  assert.equal(positions,8640);
  assert.equal(drivers,27);
  assert.equal(combos,7);
  assert.equal(hardware.cabinets.size-newCount,12);
  assert.equal(newCount,california.size);
  assert.equal(newPositions,california.size*720);
  assert.equal(newDrivers,[...california.values()].reduce((sum,n)=>sum+n,0));
});

test('movement is bounded, follows the finger and resolves to an exact stop',()=>{
  for (const action of ['pot','selector','lever','rocker','press','return']) {
    const curve=t=>hardware.strokeProgress(action,t);
    assert.equal(curve(-.01),0);
    assert.equal(curve(1.01),1);
    let last=0;
    for(let i=0;i<=1000;i++){
      const progress=curve(i/1000);
      assert.ok(progress>=0 && progress<=1,action);
      if(action!=='lever') assert.ok(progress>=last,action);
      else if(progress<last) assert.ok(progress>=.958&&i>=690);
      last=progress;
    }
  }
  assert.equal(hardware.rotaryDuration(0,true),hardware.rotaryDuration(215,true));
  assert.ok(hardware.rotaryDuration(-.1)<hardware.rotaryDuration(30));
  assert.ok(hardware.rotaryDuration(310)<150);
  for(const count of [2,3]) for(const top of [0,count-1]){
    const bottom=count-1-top;
    const steps={count,value:bottom,top};
    assert.equal(hardware.detentKey(steps,'End'),bottom);
    assert.equal(hardware.detentKey(steps,'Home'),top);
    assert.equal(hardware.detentDrag(steps,3,false,34),undefined);
    assert.equal(hardware.detentDrag(steps,3,true,34),bottom);
    assert.equal(hardware.detentDrag(steps,5,true,34),count===3?1:top);
    assert.equal(hardware.detentDrag(steps,12,true,34),top);
    assert.equal(hardware.detentDrag(steps,-20,true,34),bottom);
    assert.equal(hardware.leverTravel(29,200,bottom,count,top),top);
    assert.equal(hardware.leverTravel(-14,18,top,count,top),bottom);
    near(hardware.leverTravel(7,22,bottom,count,top),(count-1)/2);
  }
  const fader={min:-12,max:12,step:0,value:0,trim:.1};
  near(hardware.keyPosition(fader,'ArrowUp',false),.24);
  near(hardware.keyPosition(fader,'ArrowDown',true),-.024);
  near(hardware.dragPosition(fader,0,40,100,false),12);
  near(hardware.dragPosition(fader,0,40,100,true),1.8);
});

test('a late display frame preserves key travel but never replays a stale stroke', () => {
  for (const action of ['press','return','lever','rocker']) {
    assert.equal(hardware.strokeSample(action,1.33,.001),.5);
    assert.equal(hardware.strokeSample(action,1.38,.5),1);
    assert.equal(hardware.strokeSample(action,6,0),1);
    for(const hz of [60,90,120,240]) {
      let progress=0;
      for(let ms=0;ms<56;ms+=1000/hz) {
        progress=hardware.strokeSample(action,ms/56,progress);
        near(progress,hardware.strokeProgress(action,ms/56));
      }
    }
  }
  assert.equal(hardware.strokeSample('pot',1.33,0),1);
});

test('a power lever accepts a tap after panning even if the browser omits the click', () => {
  const button = Object.assign(new EventTarget(), {
    focus() {}, setPointerCapture() {}, hasPointerCapture() { return false; },
    getBoundingClientRect() { return {width:52, height:68}; }
  });
  const state = {value:1, top:1, count:2, touchRelease:true};
  const changes = [];
  const release = hardware.bindLever(button, {
    read:()=>state, preview() {}, change:value=>{ changes.push(value); state.value=value; }
  });
  const fire = (type,extra={})=>button.dispatchEvent(Object.assign(new Event(type), {
    isPrimary:true, pointerType:'touch', pointerId:3, button:0, clientX:32, clientY:44, detail:1, ...extra
  }));
  fire('pointerdown'); fire('pointerup');
  assert.deepEqual(changes,[0]);
  fire('pointerdown'); fire('pointerup'); fire('click');
  assert.deepEqual(changes,[0,1]);
  fire('pointerdown'); fire('pointermove',{clientX:52}); fire('pointerup'); fire('click');
  fire('pointerdown'); fire('pointercancel'); fire('click');
  assert.deepEqual(changes,[0,1]);
  fire('pointerdown'); fire('pointerup',{clientY:73}); fire('click');
  fire('click',{detail:0});  // Keyboard activation
  assert.deepEqual(changes,[0,1,0,1]);
  release();
  fire('pointerdown'); fire('pointerup'); fire('click');
  assert.deepEqual(changes,[0,1,0,1]);
});

test('three-way levers settle on the visible stop at normal and enlarged scale', () => {
  for (const top of [0,2]) {
    const bottom = 2-top;
    for (const [span,travel] of [[22,14],[34,15.64],[51,23.46],[220,29]]) {
      const detent=(value,delta)=>hardware.detentDrag({value,count:3,top},delta,true,span);
      assert.equal(detent(top,6), top);
      assert.equal(detent(bottom,-6), bottom);
      assert.equal(detent(top,-travel/2),1);
      assert.equal(detent(bottom,travel/2),1);
      assert.equal(detent(1,travel/2),top);
      assert.equal(detent(1,-travel/2),bottom);
      for(const value of [0,1,2]) for(let px=-36; px<=36; px+=.25) {
        const pose=hardware.leverTravel(px,span,value,3,top);
        const stop=detent(value,px);
        assert.ok(Number.isInteger(stop) && stop>=0 && stop<=2);
        if(Math.abs(px)>=4) assert.ok(Math.abs(stop-pose)<=.50000001);
        else assert.equal(stop,value);
      }
    }
  }
});

test('linear switches keep the real cap under the finger when zoomed', () => {
  for (const span of [25, 50, 80, 175]) for (const count of [2,3]) {
    const top = count - 1;
    const steps = {count, top, value:0, linear:true};
    const travel = span * .64;
    for (let n=0; n<=20; n++) {
      const px=travel*n/20;
      const pos=hardware.leverTravel(px,span,0,count,top,true);
      near(pos/top*travel,px);
      if (px>=4) assert.ok(Math.abs(hardware.detentDrag(steps,px,true,span)-pos)<=.500001);
    }
    assert.equal(hardware.detentDrag(steps,-7,true,span),0);
    assert.equal(hardware.detentDrag({...steps,value:top},7,true,span),top);
  }
});

test('relative circular travel ignores the shaft and cannot overshoot either stop',()=>{
  const arc={min:0,max:10,value:2,arc:300,step:.01};
  assert.equal(hardware.angleChange(177,-178),5);
  assert.equal(hardware.angleChange(-170,162),-28);
  assert.equal(hardware.angleChange(0,177),0);
  assert.equal(hardware.angleChange(83,undefined),0);
  assert.equal(hardware.angleChange(undefined,56),0);
  near(hardware.twistPosition(arc,2,90,false),5);
  near(hardware.twistPosition(arc,2,90,true),2.45);
  assert.equal(hardware.twistPosition(arc,8,90,false),10);
  assert.equal(hardware.twistPosition(arc,2,-90,false),0);
});

test('art imports cannot change the approved wiring, hide a control or detach a coaxial pair',()=>{
  const fixture=[...hardware.drawings.values()].map(d=>hardware.asChange(d.slug,0,'controls',0));
  assert.deepEqual(hardware.inspect(fixture),[]);
  const create=(key,values)=> {
    const slug='metal-zone';
    const page=hardware.drawings.get(slug).pages[0];
    const c=hardware.asChange(slug,0,'controls',page.controls.findIndex(a=>a.key===key));
    c.set=values;
    return c;
  };
  const decode=(...changes)=>hardware.decode({format:'tonecoil-art/1',changes});
  const correct=create('Bass',{x:432});
  assert.deepEqual(hardware.inspect(decode(correct)),[]);
  assert.throws(()=>decode(create('Bass',{key:'unused'})));
  assert.throws(()=>decode(create('Bass',{option:1})));
  assert.throws(()=>decode(create('Treble',{x:200})));
  assert.throws(()=>decode({...correct,page:'0'}));
  assert.throws(()=>decode({...correct,set:null}));
  assert.throws(()=>decode({...correct,ref:'old'}));
  assert.throws(()=>decode(correct,correct));
  assert.ok(hardware.inspect(decode(create('Bass',{x:220}))).length>0);
  assert.ok(hardware.inspect(decode(create('Bass',{x:602}))).length>0);
  assert.ok(hardware.inspect(decode(create('Bass',{x:2}))).length>0);
});

test('round dial hit areas may touch diagonally but cannot intersect',()=>{
  const move=x=>hardware.inspect([{...hardware.asChange('ds-1',0,'controls',0),set:{x}}]);
  // x = 405 leaves a 0.077 px gap from LEVEL. Moving 1 px further overlaps it.
  assert.deepEqual(move(405).filter(s=>s.includes('Level')),[]);
  assert.deepEqual(move(406).filter(s=>s.includes('Level')),['ds-1 · Tone перекрывает Level']);
});

const fixedSheets=['phillips','pv-screw','v3-socket'];
for(const part of fixedSheets)test(part+' has a full-resolution sheet of independent, fixed castings',()=>{
  const {columns,side}=finishes[part];
  assert.equal(columns,part==='v3-socket'?3:2);
  const bytes=readFileSync(new URL('../../hardware/art/parts/'+part+'.webp',import.meta.url));
  assert.equal(bytes.toString('ascii',8,16),'WEBPVP8X');
  assert.equal(1+bytes.readUIntLE(24,3),side*columns);
  assert.equal(1+bytes.readUIntLE(27,3),side*columns);
});

for(const [slug,count] of [['ds-1',3],['od-1',2],['metal-zone',6]]){
  test(slug+' partitions the lid after the stationary controls with a single bypass surface',()=>{
    const {pages:[front]}=hardware.drawingFor(fixture(slug));
    const {hinge,controls,lamps,print}=front;
    assert.ok(hinge);
    assert.deepEqual(front.crop,[0,0,1080,1856]);
    assert.equal(controls.filter(c=>c.type==='dial').length,count);
    assert.equal(controls.length,count+1);
    const buttons=controls.filter(c=>c.key==='@power');
    assert.equal(buttons.length,1);
    const [{type,x,y,w,h}]=buttons;
    assert.equal(type,'pad');
    assert.deepEqual([x-w/2,y-h/2,w,h],[75,596.5,930,1121]);
    // The trigger must stop short of the hinge pins and battery screw.
    assert.ok(x-w/2>65 && x+w/2<1015 && y+h/2<1730);
    assert.equal(lamps.length,1);
    assert.ok(lamps[0].y+lamps[0].d/2<y-h/2);
    assert.deepEqual(print.slice(hinge.print).map(t=>t.text),['OUTPUT','INPUT']);
    assert.ok(print.slice(0,hinge.print).every(t=>t.y<y-h/2));
    assert.ok(controls.filter(c=>c.type==='dial').every(c=>c.y+c.h/2<y-h/2));
  });
}

test('Peavey 5150 keeps nine independent axes, three latches, one rocker and no extra input switch',()=>{
  const slot=fixture('sj50');
  const {pages:[front]}=hardware.drawingFor(slot);
  const c=front.controls;
  assert.equal(c.length,13);
  assert.equal(c.filter(s=>s.type==='push'&&s.face==='pv-key').length,3);
  assert.equal(c.filter(s=>s.type==='rocker'&&s.rocker==='pv-power').length,1);
  assert.deepEqual(front.focusSpan,[116,154]);
  assert.deepEqual(c.filter(s=>s.hintOnFocus).map(s=>[s.legend,...s.states]),[
    ['CHANNEL','RHYTHM','LEAD'],['BRIGHT','OFF','ON'],['CRUNCH','OFF','ON'],['POWER','OFF','ON']
  ]);
  for(const band of ['LOW','MID','HIGH']){
    const control=c.find(s=>s.legend===band);
    for(const [key,name] of [['Ch1_','RHYTHM'],['Ch2_','LEAD']]){
      const field=control.key.replace('Ch1_',key);
      assert.ok(slot.fields.some(f=>f.key===field));
      assert.equal(control.legendByField[field],name+' · '+band);
    }
  }
  const dials=c.filter(s=>s.type==='dial');
  assert.equal(dials.length,9);
  assert.equal(new Set(dials.map(s=>s.lightOffset)).size,9);
  assert.ok(dials.every(s=>s.arc===280&&s.dial==='rail'&&s.scale.steps===10&&Math.abs(s.lightOffset)<10));
  assert.deepEqual(front.lamps.map(l=>l.color),['green','red','green','red']);
});

test('Mark III is one short chassis with the same 24 controls and one centred 12-inch driver',()=>{
  const slot=fixture('mark-iii');
  const {pages:[front,back]}=hardware.drawingFor(slot);
  const c=[...front.controls,...back.controls];
  assert.equal(c.length,24);
  for (const [type,count] of Object.entries({dial:9,push:7,slider:5,lever:3}))
    assert.equal(c.filter(s=>s.type===type).length,count,type);
  const keys=front.controls.filter(s=>s.type==='push');
  assert.deepEqual(keys.map(s=>s.key.split('_')[0]),['VolumeBright','TrebleShift','BassShift','Rhythm2','Deep','Lead','Bright']);
  assert.ok(keys.every(c=>c.accent==='amber'&&c.face==='silver'));
  assert.ok(!front.controls.some(c=>c.pull||c.type==='pull'));
  for(const knob of c.filter(s=>s.type==='dial')){
    assert.equal(knob.dial,'skirted');
    const f=slot.fields.find(field=>field.key===knob.key);
    assert.deepEqual([f.min,f.max],[1,10]);
    if(front.controls.includes(knob)){
      const key=keys.find(s=>s.x===knob.x);
      assert.ok(key && key.y+key.h/2<=knob.y-knob.h/2-4);
      assert.notEqual(key.key,knob.key);
    }
  }
  assert.deepEqual(c.filter(s=>s.type==='lever').map(s=>s.lever),['mark-toggle','mark-power','mark-toggle']);
  assert.ok(c.filter(s=>s.type==='slider').every(s=>s.fader==='mark-fader'));
  const face=hardware.baffleFor(slot.id);
  assert.equal(face.drivers.length,1);
  assert.equal(face.inches,12);
  near(face.drivers[0][0],500);
  // W=1448 with a 1318-px case and a 19-inch real width, excluding shadows.
  const r=face.drivers[0][2], inch=1318/19;
  assert.equal(face.voice,'shadow12');
  // 12 inches is the nominal size. The outside diameter is 310 mm.
  assert.ok(Math.abs((r*1448/500)/inch*25.4-310)<.01);
  const h=front.crop[3]+1448/face.ratio-2.896-58;
  assert.ok(Math.abs(h/1318-18/19)<.012);
});

test('Super-Sonic uses one rear-mounted Vintage 30, seven radio knobs and one power lever',()=>{
  const slot=fixture('super-sonic');
  const face=hardware.baffleFor(slot.id);
  const design=hardware.drawingFor(slot);
  const front=design.pages[0];
  assert.equal(design.pages.length,1);
  assert.equal(front.controls.length,8);
  assert.equal(front.controls.filter(c=>c.type==='lever'&&c.key==='@power').length,1);
  assert.deepEqual(front.controls.filter(c=>c.type==='dial').map(c=>c.key.split('_')[0]),
    ['Gain1','Gain2','Treble','Bass','Middle','Volume','Reverb']);
  assert.equal(face.voice,'vintage30');
  assert.equal(face.drivers.length,1);
  const [x,y,r]=face.drivers[0];
  near(x,500);near(y,439.1);
  const mm=r*2*1254/1000/1234*645;
  assert.ok(Math.abs(mm-309)<.01);
  assert.ok(Math.abs(mm*283/309-283)<.01);
  near(hardware.axialCos**2+hardware.axialSin**2,1);
});

test('Satch 60 locates four complete G12T-75s behind one straight baffle and preserves two pickup zones',()=>{
  const slot=fixture('satch-60'),face=hardware.baffleFor(slot.id);
  const design=slot.panel.equipment;
  assert.equal(design.kind,'cabinet');
  assert.equal(face.voice,'ceramic12');
  assert.equal(face.drivers.length,4);
  assert.deepEqual(design.micKeys,['mic.a','mic.b']);
  assert.equal(design.speakerCircles.length,2);
  const [a,b,c,d]=face.drivers;
  const mm=770*1254/1178/1000;
  near(a[0],d[0]);near(a[1],c[1]);
  near(b[0],c[0]);near(b[1],d[1]);
  near((c[0]-a[0])*mm,342);
  near((d[1]-a[1])*mm/face.ratio,330);
  const [l,t,w,h]=face.cloth;
  for(const [index,[cx,cy,r]] of face.drivers.entries()){
    near(r*2*mm,309);
    const cutout=r*283/309;
    assert.ok(cx-r>l&&cy-r*face.ratio>t&&cx+r<l+w&&cy+r*face.ratio<t+h);
    for(const [x,y,other] of face.drivers.slice(0,index))
      assert.ok(Math.hypot(y/face.ratio-cy/face.ratio,x-cx)>r+other);
    if(index>=2)continue;
    const rect=design.speakerCircles[index];
    const [left,top,width,height]=design.area;
    const pos=hardware.projection(face,design.area,rect,index);
    for(let i=0;i<360;i+=3){
      const theta=i*Math.PI/180;
      const x=(rect[0]+rect[2]/2*(1+Math.cos(theta)))/1000;
      const y=(rect[1]+rect[3]/2*(1+Math.sin(theta)))/1000;
      const q=pos.project({x,y});
      const dist=Math.hypot(left+width*q.x-cx,(top+height*q.y-cy)/face.ratio);
      near(dist,.87*r);
      assert.ok(dist<cutout);
    }
  }
});

test('Satch Green projects the two upper drivers and capsule travel on a slanted board',()=>{
  const slot=fixture('satch-green'),face=hardware.baffleFor(slot.id);
  const design=slot.panel.equipment;
  assert.equal(design.kind,'cabinet');
  assert.equal(face.voice,'green12-nw');
  assert.equal(face.drivers.length,4);
  assert.deepEqual(design.micKeys,['mic.a','mic.b']);
  assert.equal(design.speakerCircles.length,2);
  assert.equal(design.profileMics.length,11);
  const mmX=29.75*25.4*1254/1177/1000;
  const mmY=29.25*25.4*1254/1162/1000;
  const [a,b,c,d]=face.drivers;
  near(a[0],d[0]);near(a[1],c[1]);
  near(b[0],c[0]);near(b[1],d[1]);
  near((c[0]-a[0])*mmX,350);
  const [l,t,w,h]=face.cloth;
  const rise=14+3/8,lean=rise/Math.hypot(rise,14-10-11/16);
  const fold=612.5/1254*1000;
  for(const [index,[cx,cy,r]] of face.drivers.entries()){
    const slope=index%2===0?lean:1;
    const ry=r*face.ratio*slope;
    near(r*mmX*2,309);near(ry*mmY*2,309*slope);
    near(hardware.driverForeshortening(face,index),slope);
    const art=hardware.driverRect(face,face.drivers[index]);
    near(art.width*mmX,art.height*mmY); // Upper meshes have a built-in tilt.
    assert.ok(cx-r>l&&cy-ry>t&&cx+r<l+w&&cy+ry<t+h);
    assert.ok(index%2===0?cy+ry<fold:cy-ry>fold);
    if(index>=2)continue;
    const rect=design.speakerCircles[index];
    const [left,top,width,height]=design.area;
    const pos=hardware.projection(face,design.area,rect,index);
    const centre={x:(rect[0]+rect[2]/2)/1000,y:(rect[1]+rect[3]/2)/1000};
    const zero=pos.project(centre);
    for(let i=0;i<360;i++){
      const theta=i*Math.PI/180;
      const x=rect[2]*Math.cos(theta)/2000,y=rect[3]*Math.sin(theta)/2000;
      const q=pos.project({x:centre.x+x,y:centre.y+y});
      const delta=pos.delta({x:q.x-zero.x,y:q.y-zero.y});
      near(delta.x,x);near(delta.y,y);
      const dx=(left+width*q.x-cx)*mmX,dy=(top+height*q.y-cy)*mmY/slope;
      near(Math.hypot(dx,dy),.87*309/2);
      assert.ok(Math.hypot(dx,dy)<283/2);
    }
  }
});

for(const [slug,expected] of [['satch-green',43200],['satch-60',43200],['v3m-212',21600],['mark-iii',54000],['super-sonic',75600],['jazz-combo',54000]])
test(slug+' cables follow the XLR axis, curve smoothly and leave through the bottom of the view',()=>{
  const slot=fixture(slug);
  const face=hardware.baffleFor(slot.id);
  const depth=1000/face.ratio;
  const bodies={'dynamic-57':.103,'condenser-87':.175};
  if(slug==='satch-60'||slug==='satch-green') Object.assign(bodies,{'condenser-414':.181,'dynamic-421':.155});
  if(slug==='mark-iii'||slug==='jazz-combo') Object.assign(bodies,{'condenser-414':.181,'dynamic-421':.155,'ribbon-121':.209});
  const {sprites}=slot.panel.equipment.cabinet??slot.panel.equipment;
  if(slug==='super-sonic'){
    Object.assign(bodies,{'condenser-414':.181,'dynamic-421':.155,'dynamic-441':.126,'condenser-84':.103,'velo-8':.189});
    // The historical sprite sheet omits three available microphones.
    // Read every choice in the device, including profile overrides.
    for(const key of slot.panel.equipment.cabinet.micKeys){
      const f=slot.fields.find(f=>f.key===key);
      const names=new Set((f.captureItems??f.items).slice(2).map(s=>s.split(' ·')[0].toLowerCase().replaceAll(' ','-')));
      assert.deepEqual([...names].sort(),Object.keys(bodies).sort());
    }
  }else assert.deepEqual(Object.keys(sprites).sort(),Object.keys(bodies).sort());
  let count=0;
  for(const index of [0,1]){
    const [cx,cy,r]=face.drivers[index]??face.drivers[0];
    for(const [mic,axis] of Object.entries(bodies))for(const distance of [0,.25,.65,.926,1]){
      let last;
      for(let deg=0;deg<=360;deg++){
        const angle=deg*Math.PI/180,offset=distance*r*.87;
        const x=cx+offset*Math.cos(angle),y=cy/face.ratio+offset*Math.sin(angle)*hardware.driverForeshortening(face,index);
        const pose=hardware.attachLead(face.slug,mic,x,y,axis,index===0?-1:1,depth);
        if(slug==='super-sonic'||slug==='satch-60'||slug==='satch-green'||slug==='jazz-combo'){
          const axial=mic.startsWith('dynamic-')||mic==='condenser-84';
          assert.equal(!!pose.axial,axial,mic);
          const projection=axial?hardware.axialCos:1;
          near(pose.length,62*pose.unit*projection);
          const reach=pose.width*(pose.barrel/348-axis)+pose.length;
          near(pose.x,x+reach*Math.cos(pose.angle));
          near(pose.y,y+reach*Math.sin(pose.angle));
        }
        if(last!==undefined)assert.ok(Math.abs(last-pose.angle)<.021,'sudden change of microphone angle');
        last=pose.angle;
        if(deg===360)continue;
        for(const lag of [-22,0,22]){
          const path=hardware.layLead(pose,lag);
          near(path[1].x,pose.x);
          near(path[1].y,pose.y);
          near(pose.x-path[0].x,6*Math.cos(pose.angle));
          near(pose.y-path[0].y,6*Math.sin(pose.angle));
          for(let n=1;n<path.length;n++){
            const p=path[n],prev=path[n-1];
            assert.ok(p.y>prev.y,'folded back on itself');
            assert.ok(Math.abs(p.heading-prev.heading)<.065,'creased jacket');
            if(p.y<depth*.96)assert.ok(Math.min(p.x,1000-p.x)>(lag?50:55),'side trim');
          }
          assert.ok(path.at(-1).y>depth+105,'visible free end');
          count++;
        }
      }
    }
  }
  assert.equal(count,expected);
});

test('world light wraps at 360 degrees, levers never wrap and endpoint frames are exact',()=>{
  let pots=0;
  for(const [id,p] of Object.entries(finishes)){
    // Fixed fittings are addressed directly by the SVG, without LitPart.
    if (p.columns===1 || fixedSheets.includes(id)) continue;
    const layout=hardware.optics(id);
    assert.equal(layout.columns,p.columns??8,id);
    assert.equal(layout.turns,!p.columns);
    const sample=t=>hardware.samplePose(t,layout);
    assert.equal(sample(0).from,0);
    if(layout.turns){
      pots++;
      assert.deepEqual(sample(.25),sample(1.25));
      assert.deepEqual(sample(-.125),sample(.875));
      assert.deepEqual(sample(.5/64),{from:0,to:1,blend:.5});
      assert.deepEqual(sample(-.5/64),{from:63,to:0,blend:.5});
    } else {
      assert.equal(sample(1.05).from,layout.frames-1);
      assert.equal(sample(-1).from,0);
      assert.equal(sample(1).blend,0);
      if (layout.discrete) assert.equal(sample(.318).blend,0);
    }
    for (let i=0;i<layout.frames;i++) {
      const t=i/(layout.frames-(layout.turns?0:1));
      assert.equal(sample(t).from,i);
      near(sample(t).blend,0);
    }
  }
  assert.equal(pots,hardware.dials.length);
  assert.deepEqual([...hardware.dials].sort(),Object.keys(finishes).filter(k=>!finishes[k].columns).sort());
});

function checkCabinetFields(slot) {
  const keys = slot.fields.map(field => field.key);
  assert.deepEqual(keys, [
    'mic.a.x', 'mic.a.y', 'mic.b.x', 'mic.b.y', 'cab.profile',
    'mic.a', 'mic.b', 'room.capture', 'capture.start', 'mic.a.db', 'mic.b.db'
  ]);
  const cabinet = slot.panel.equipment;
  assert.equal(cabinet.profileMicDb10.length, cabinet.profileMics.length);
  for (const pair of cabinet.profileMicDb10) {
    assert.equal(pair.length, 2);
    assert.ok(pair.every(Number.isInteger));
  }
  for (const key of cabinet.micKeys) {
    const field = slot.fields.find(f => f.key === key + '.db');
    assert.deepEqual([field.kind, field.min, field.max, field.step, field.value],
      ['control', -62, 6, 0.1, -62], key);
  }
}

test('Hiwatt SE4123 uses a straight 30 inch baffle and preserves the two recorded diagonals',()=>{
  const slot=fixture('hiwatt-cab'),face=hardware.baffleFor(slot.id);
  const design=slot.panel.equipment;
  assert.equal(design.kind,'cabinet');
  assert.equal(face.voice,'fane12-nw');
  assert.equal(face.ratio,1);
  assert.deepEqual(design.micKeys,['mic.a','mic.b']);
  assert.equal(design.speakerCircles.length,2);
  assert.equal(design.profileMics.length,14);
  checkCabinetFields(slot);
  const mmX=30*25.4/960, mmY=mmX;
  assert.deepEqual(face.drivers.map(([x,y])=>[x,y]),[[288,302],[712,726],[712,302],[288,726]]);
  const [l,t,w,h]=face.cloth;
  for(const [index,[cx,cy,r]] of face.drivers.entries()){
    const slope=hardware.driverForeshortening(face,index);
    near(slope,1);
    near(r*mmX*2,309);
    const art=hardware.driverRect(face,face.drivers[index]);
    near(art.width,art.height);
    assert.ok(cx-r>l&&cy-r>t&&cx+r<l+w&&cy+r<t+h);
    for(const [x,y] of face.drivers.slice(index+1))assert.ok(Math.hypot(x-cx,y-cy)>r*2);
    if(index>=2)continue;
    const rect=design.speakerCircles[index];
    const [left,top,width,height]=design.area;
    const pos=hardware.projection(face,design.area,rect,index);
    const centre={x:(rect[0]+rect[2]/2)/1000,y:(rect[1]+rect[3]/2)/1000};
    const zero=pos.project(centre);
    for(let i=0;i<360;i++){
      const theta=i*Math.PI/180;
      const x=rect[2]*Math.cos(theta)/2000,y=rect[3]*Math.sin(theta)/2000;
      const q=pos.project({x:centre.x+x,y:centre.y+y});
      const delta=pos.delta({x:q.x-zero.x,y:q.y-zero.y});
      near(delta.x,x);near(delta.y,y);
      const dx=(left+width*q.x-cx)*mmX,dy=(top+height*q.y-cy)*mmY/slope;
      near(Math.hypot(dx,dy),.87*309/2);
      assert.ok(Math.hypot(dx,dy)<283/2);
    }
  }
});


test('SE4123 mic models follow their XLRs and leave clearance throughout the recorded range',()=>{
  const slot=fixture('hiwatt-cab'),face=hardware.baffleFor(slot.id);
  const bodies={'dynamic-57':.103,'condenser-87':.175,'vintage-dynamic-20':.149,'studio-mic-1':.183};
  assert.deepEqual(Object.keys(slot.panel.equipment.sprites).sort(),Object.keys(bodies).sort());
  let checked=0;
  for(const index of [0,1]){
    const [cx,cy,r]=face.drivers[index];
    for(const [mic,axis] of Object.entries(bodies))for(const distance of [0,.25,.65,.926,1]){
      let last;
      for(let deg=0;deg<=360;deg++){
        const angle=deg*Math.PI/180,offset=distance*r*.87;
        const x=cx+offset*Math.cos(angle),y=cy+offset*Math.sin(angle);
        const pose=hardware.attachLead(face.slug,mic,x,y,axis,index===0?-1:1,1000);
        const axial=mic==='dynamic-57'||mic==='vintage-dynamic-20';
        assert.equal(!!pose.axial,axial,mic);
        const reach=pose.width*(pose.barrel/348-axis)+pose.length;
        near(pose.x,x+reach*Math.cos(pose.angle));
        near(pose.y,y+reach*Math.sin(pose.angle));
        if(last!==undefined)assert.ok(Math.abs(last-pose.angle)<.021,'sudden change of microphone angle');
        last=pose.angle;
        if(deg===360)continue;
        for(const lag of [-22,0,22]){
          const path=hardware.layLead(pose,lag,1800);
          near(path[1].x,pose.x);near(path[1].y,pose.y);
          near(pose.x-path[0].x,6*Math.cos(pose.angle));
          near(pose.y-path[0].y,6*Math.sin(pose.angle));
          for(let n=1;n<path.length;n++){
            const p=path[n],prev=path[n-1];
            assert.ok(p.y>prev.y,'cable folds back');
            assert.ok(Math.abs(p.heading-prev.heading)<.065,'creased jacket');
            assert.ok(p.x>p.radius&&p.x+p.radius<1000,'side clipping');
          }
          assert.ok(path.at(-1).y>1800,'loose end visible');
          checked++;
        }
      }
    }
  }
  assert.equal(checked,43200);
});

test('Rectifier Standard Slant tilts only its upper 12-inch pair and preserves the two recorded diagonals',()=>{
  const slot=fixture('mesa-cab'),face=hardware.baffleFor(slot.id);
  const design=slot.panel.equipment;
  assert.equal(design.kind,'cabinet');
  assert.equal(face.voice,'mesa-v30-nw');
  assert.equal(face.ratio,1202/1308);
  assert.deepEqual(design.micKeys,['mic.a','mic.b']);
  assert.equal(design.speakerCircles.length,2);
  assert.equal(design.profileMics.length,47);
  checkCabinetFields(slot);
  const mmX=30.125*25.4/942, mmY=mmX/face.ratio;
  assert.deepEqual(face.drivers.map(([x,y])=>[x,y]),[[290,275],[710,720],[710,275],[290,720]]);
  const [l,t,w,h]=face.cloth;
  for(const [index,[cx,cy,r]] of face.drivers.entries()){
    const slope=hardware.driverForeshortening(face,index);
    near(slope,cy===275 ? Math.cos(Math.PI/15) : 1);
    near(r*mmX*2,309);
    const art=hardware.driverRect(face,face.drivers[index]);
    // Convert viewBox units back to screen units on this portrait cabinet.
    near(art.width,art.height/face.ratio);
    const ry=r*face.ratio*slope;
    assert.ok(cx-r>l&&cy-ry>t&&cx+r<l+w&&cy+ry<t+h);
    for(const [x,y] of face.drivers.slice(index+1))assert.ok(Math.hypot(x-cx,(y-cy)/face.ratio)>r*2);
    if(index>=2)continue;
    const rect=design.speakerCircles[index];
    const [left,top,width,height]=design.area;
    const pos=hardware.projection(face,design.area,rect,index);
    const centre={x:(rect[0]+rect[2]/2)/1000,y:(rect[1]+rect[3]/2)/1000};
    const zero=pos.project(centre);
    for(let i=0;i<360;i++){
      const theta=i*Math.PI/180;
      const x=rect[2]*Math.cos(theta)/2000,y=rect[3]*Math.sin(theta)/2000;
      const q=pos.project({x:centre.x+x,y:centre.y+y});
      const delta=pos.delta({x:q.x-zero.x,y:q.y-zero.y});
      near(delta.x,x);near(delta.y,y);
      const dx=(left+width*q.x-cx)*mmX,dy=(top+height*q.y-cy)*mmY/slope;
      near(Math.hypot(dx,dy),.87*309/2);
      assert.ok(Math.hypot(dx,dy)<283/2);
    }
  }
});


test('Rectifier mic models follow their XLRs and leave clearance throughout the recorded range',()=>{
  const slot=fixture('mesa-cab'),face=hardware.baffleFor(slot.id);
  const bodies={'dynamic-57':.103,'condenser-87':.175,'condenser-414':.181,'studio-mic-2':.103,'dynamic-421':.155,'ribbon-121':.209};
  assert.deepEqual(Object.keys(slot.panel.equipment.sprites).sort(),Object.keys(bodies).sort());
  let checked=0;
  for(const index of [0,1]){
    const [cx,cy,r]=face.drivers[index];
    for(const [mic,axis] of Object.entries(bodies))for(const distance of [0,.25,.65,.926,1]){
      let last;
      for(let deg=0;deg<=360;deg++){
        const angle=deg*Math.PI/180,offset=distance*r*.87;
        const x=cx+offset*Math.cos(angle),y=cy/face.ratio+offset*Math.sin(angle)*hardware.driverForeshortening(face,index);
        const pose=hardware.attachLead(face.slug,mic,x,y,axis,index===0?-1:1,1000/face.ratio);
        const axial=mic==='dynamic-57'||mic==='studio-mic-2'||mic==='dynamic-421';
        assert.equal(!!pose.axial,axial,mic);
        const reach=pose.width*(pose.barrel/348-axis)+pose.length;
        near(pose.x,x+reach*Math.cos(pose.angle));
        near(pose.y,y+reach*Math.sin(pose.angle));
        if(last!==undefined)assert.ok(Math.abs(last-pose.angle)<.021,'sudden change of microphone angle');
        last=pose.angle;
        if(deg===360)continue;
        for(const lag of [-22,0,22]){
          const path=hardware.layLead(pose,lag,1800);
          near(path[1].x,pose.x);near(path[1].y,pose.y);
          near(pose.x-path[0].x,6*Math.cos(pose.angle));
          near(pose.y-path[0].y,6*Math.sin(pose.angle));
          for(let n=1;n<path.length;n++){
            const p=path[n],prev=path[n-1];
            assert.ok(p.y>prev.y,'cable folds back');
            assert.ok(Math.abs(p.heading-prev.heading)<.065,'creased jacket');
            assert.ok(p.x>p.radius&&p.x+p.radius<1000,'side clipping');
          }
          assert.ok(path.at(-1).y>1800,'loose end visible');
          checked++;
        }
      }
    }
  }
  assert.equal(checked,64800);
});

test('calibrated fabric samples keep full coverage across each resolution boundary',()=>{
  const data=JSON.parse(readFileSync(new URL('../src/modules/hardware/cabinetLayers.json',import.meta.url)));
  const cloth=data['road-king-vintage-412'].front.find(p=>p.layer==='weave');
  const {sampleCenters:centers,oversample,sizes}=cloth;
  const sample=pixels=>{
    const i=sizes.findIndex(n=>n>=pixels*oversample);
    const other=hardware.neighborSample(centers,i,pixels);
    const fractions=sizes.map(()=>0);
    if(other) {
      assert.equal(Math.abs(other.index-i),1);
      assert.ok(other.weight>0 && other.weight<=1);
      fractions[other.index]=other.weight;
    }
    fractions[i]=1-(other?.weight??0);
    near(fractions.reduce((a,b)=>a+b),1);
    return fractions;
  };
  for(const [i,n] of centers.entries()){
    near(sample(n)[i],1);
    if(!i)continue;
    const edge=sizes[i-1]/oversample;
    const before=sample(edge-1e-8),after=sample(edge+1e-8);
    before.forEach((v,j)=>near(v,after[j]));
    const middle=sample((centers[i-1]+n)/2);
    near(middle[i],.5);
    near(middle[i-1],.5);
  }
  for(const source of [-1,centers.length,0]){
    assert.equal(hardware.neighborSample(centers,source,12),undefined);
  }
});
