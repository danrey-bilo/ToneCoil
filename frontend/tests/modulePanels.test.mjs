import assert from 'node:assert/strict';
import test from 'node:test';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { createElement } from 'react';
import { renderToStaticMarkup } from 'react-dom/server';

const bundle = await build({
  stdin: {
    contents: `
      export { applyParameters, applySnapshot, empty } from './api';
      export { parseTags, matchesPreset } from './pages/presetPreferences';
      export { parameterGroups } from './modules/ModuleParameters';
      export { snapControl } from './modules/controlValue';
      export { chooserOptions } from './modules/CabinetMicrophones';
      export { translator } from './i18n';
      export { filterModules, ModuleBrowser, LibraryShelf, recentImport } from './modules/ModuleBrowser';
      export { AudioPanel, AudioTile } from './modules/AudioPedal';
      export { EquipmentPanel, equipmentFor } from './modules/EquipmentPanel';
      export { DeviceImage } from './modules/DeviceImage';
      export { default as factoryCards } from './modules/hardware/cards.json';
      export { tileFaces } from './board/tiles';
      export { ModuleInspector } from './modules/ModuleInspector';
      export { createLiveFeed } from './api/liveFeed';
      export { Levels } from './shared/Levels';
      export { PresetDialogs } from './pages/PresetDialogs';
      export { AudioSettings } from './pages/AudioSettings';
      export { healthMessages, SignalHealth, showDawBackupHint } from './shared/SignalHealth';
      export { Settings } from './pages/Settings';
    `,
    resolveDir: fileURLToPath(new URL('../src', import.meta.url))
  },
  bundle: true, write: false, format: 'esm', platform: 'node',
  define: { 'window.__JUCE__': 'undefined' },
  loader: { '.css': 'empty' },
  // Use the renderer's React instance so components can call hooks.
  plugins: [{
    name: 'shared-react',
    setup(builder) {
      builder.onResolve({ filter: /^react(-dom)?(\/|$)/ }, ({ path }) => ({
        path: import.meta.resolve(path), external: true
      }));
    }
  }]
});
const source = Buffer.from(bundle.outputFiles[0].contents).toString('base64');
const {
  applySnapshot, empty, EquipmentPanel, parameterGroups, ModuleInspector, ModuleBrowser, LibraryShelf, filterModules, translator,
  AudioSettings, Levels, createLiveFeed, healthMessages, parseTags, matchesPreset, applyParameters, PresetDialogs,
  Settings, SignalHealth, showDawBackupHint, equipmentFor, tileFaces, DeviceImage, factoryCards, snapControl, chooserOptions, AudioPanel, AudioTile, recentImport
} = await import('data:text/javascript;base64,' + source);
const tr = translator('en');
function stream(frame) {
  const feed = createLiveFeed();
  if (frame) feed.publish(frame);
  return feed;
}

test('live frames only notify views that use changed values', () => {
  const feed = stream();
  const events = { meters: 0, stats: 0, status: 0 };
  const stop = Object.keys(events).map(key => feed[key].subscribe(() => ++events[key]));
  const frame = { peaks: [-72, -72, -72, -72], muted: true, dsp: 0, tempo: 120 };
  feed.publish(frame);
  feed.publish({ ...frame, peaks: [...frame.peaks] });
  assert.deepEqual(events, { meters: 1, stats: 1, status: 1 });
  feed.publish({ ...frame, dsp: 4 });
  feed.publish({ ...frame, dsp: 4, trimIn: 1 });
  feed.publish({ ...frame, dsp: 4, trimIn: 1, peaks: [-22,-72,-72,-72] });
  assert.deepEqual(events, { meters: 3, stats: 2, status: 1 });
  feed.publish({ ...frame, muted: false, tempo: 73, clipIn: true });
  assert.equal(feed.status.read().tempo, 73);
  assert.equal(feed.meters.read().clipIn, true);
  assert.deepEqual(events, { meters: 4, stats: 3, status: 2 });
  stop.forEach(dispose => dispose());
  feed.publish(frame);
  assert.deepEqual(events, { meters: 4, stats: 3, status: 2 });
});
const mode = { kind: 'choice', key: 'shape.v2', name: 'Shape', items: ['One', 'Two', 'Three', 'Four'], value: 3 };
const slot = { id: 'vendor.shape', instance: '7', name: 'Shaper', family: 'Custom', fields: [mode] };

test('Peavey 5150 displays individual channel EQ, physical latches, heaters and power on its own board card', () => {
  const id='1e170e52-9ff7-40ff-995f-fab2cdef7cf5';
  const base={ ...slot, id, fields:[], bypassed:false, parametersReady:false };
  const make=values=>Object.fromEntries(Object.entries(values).map(([k,v])=>[k+'_Peavey5150Satriani',v]));
  const eq={Ch1_Low:0,Ch1_Mid:4,Ch1_High:8,Ch2_Low:10,Ch2_Mid:1,Ch2_High:2};
  const [clean,lead]=tileFaces([
    { ...base, boardValues:make({ ...eq, Channel:0, Ch1_PreGain:4.5, Ch2_PreGain:9, Ch1_Bright:1, Ch1_Crunch:0 }) },
    { ...base, instance:'12', boardValues:make({ ...eq, Channel:1, Ch1_PreGain:9, Ch2_PreGain:5, Ch1_Bright:0, Ch1_Crunch:1 }) }
  ]);
  const draw=props=>renderToStaticMarkup(createElement(DeviceImage,{ ...props, src:'fallback.webp' }));
  const c=draw(clean),l=draw(lead),m=draw({...lead,bypassed:true});
  assert.match(l,/peavey-board-card/);
  assert.equal((l.match(/data-card-part=/g)||[]).length,18);
  assert.equal((l.match(/rotate\(/g)||[]).length,9);
  assert.match(c,/data-card-part="Ch1_PreGain"[^>]+rotate\(-14 /);
  assert.match(l,/data-card-part="Ch1_PreGain"[^>]+rotate\(112 /);
  for(const [screen,angles,cells] of [[c,[-140,-28,84],[0,1,0,2,5,6,5,7,8]],[l,[140,-112,-84],[1,0,1,2,4,7,5,7,8]],[m,[140,-112,-84],[1,0,1,3,4,6,4,6]]]){
    ['Low','Mid','High'].forEach((tag,i)=>assert.match(screen,new RegExp('data-card-part="'+tag+'"[^>]+rotate\\('+angles[i]+' ')));
    cells.forEach((v,i)=>{
      const tag=['Channel','Ch1_Bright','Ch1_Crunch','Power','Rhythm','Lead','Active','Pilot','Heaters'][i];
      assert.ok(screen.includes('data-card-part="'+tag+'" data-frame="'+v+'"'),tag);
    });
    assert.doesNotMatch(screen,/<canvas|<button|NaN/);
  }
  assert.doesNotMatch(m,/data-card-part="Heaters"/);
  assert.match(draw({id}),/cards\/sj50\.webp/);
  assert.equal(draw(lead),l);
});

test('JVM410HJS mirrors the selected channel, colour, gate and master without sharing state between heads', () => {
  const id='57c43635-a976-46e0-a5c1-ef843bbba616';
  const base={ ...slot, id, fields:[], bypassed:false, parametersReady:false };
  const make=values=>Object.fromEntries(Object.entries(values).map(([k,v])=>[k+'_MarshallJVMSatriani',v]));
  const [clean,od]=tileFaces([
    { ...base, boardValues:make({ Mode:0, Clean_Mode:0, Clean_Green_GateOn:0, Master1_Reso:5, Master1_Presence:0, Master2_Presence:10, OD1_MidShift:1 }) },
    { ...base, instance:'12', boardValues:make({ Mode:3, OD2_Mode:1, OD2_Orange_GateOn:1, OD2_MasterType:1, Master1_Reso:10, Master2_Reso:0, Master2_Presence:10, Master1_Volume:8, OD2_MidShift:1 }) }
  ]);
  const draw=props=>renderToStaticMarkup(createElement(DeviceImage,{ ...props, src:'fallback.webp' }));
  const sound=draw(od);
  assert.match(sound,/jvm-board-card/);
  assert.equal((sound.match(/data-card-part=/g)||[]).length,36);
  assert.match(sound,/data-card-part="Master1_Reso"[^>]+rotate\(-150 /);
  assert.match(sound,/data-card-part="Master1_Presence"[^>]+rotate\(150 /);
  assert.match(sound,/data-card-part="Master1_Volume"[^>]+rotate\(90 /);
  assert.match(sound,/data-card-part="Mode3" data-frame="2"/);
  assert.match(sound,/data-card-part="Power" data-frame="4"/);
  for (const indicator of ['GateOn','Master2','MidShift']) {
    assert.ok(sound.includes('data-card-part="'+indicator+'" data-frame="3"'));
    assert.ok(draw(clean).includes('data-card-part="'+indicator+'" data-frame="0"'));
  }
  assert.match(draw(clean),/data-card-part="Master1_Reso"[^>]+rotate\(0 /);
  assert.match(draw(clean),/data-card-part="Mode0" data-frame="1"/);
  const mute=draw({...od,bypassed:true});
  assert.match(mute,/data-card-part="Power" data-frame="5"/);
  assert.doesNotMatch(mute,/<canvas|<button|NaN|data-card-part="(GateOn|MidShift|Master2|Mode\d)" data-frame="[123]"/);
  assert.match(draw({id}),/cards\/jvm410hjs\.webp/);
  assert.equal(draw(od),sound);
});

test('Shimmer shows six live angles and an independent two-colour mode in bypass', () => {
  const id = '1520c0ae-a27f-4b36-a73f-942f9cd3e262';
  const base = { ...slot, id, fields: [], bypassed: false, parametersReady: false };
  const chain = [
    { ...base, boardValues: { Decay: 10, Size: 56, Shift: 12, Modulation: 0, ModRate: 20, Mix: 50, Mode: 0 } },
    { ...base, instance: '8', boardValues: { Decay: 55, Size: 33, Shift: -12, Modulation: 100, ModRate: 0, Mix: 33, Mode: 1 } }
  ];
  const [first, second] = tileFaces(chain);
  const draw = face => renderToStaticMarkup(createElement(DeviceImage, { ...face, src: 'fallback.webp' }));
  const clean = draw(first);
  assert.match(clean, /shimmer-board-card/);
  assert.match(clean, /data-card-part="Decay"[^>]+rotate\(-138 /);
  assert.match(clean, /data-card-part="Shift"[^>]+rotate\(138 /);
  assert.match(clean, /data-card-part="Mix"[^>]+rotate\(0 /);
  assert.match(clean, /data-card-part="amber" data-frame="2"/);
  assert.match(clean, /data-card-part="mode" data-frame="0"/);
  const off = draw({ ...second, bypassed: true });
  assert.match(off, /data-card-part="Decay"[^>]+rotate\(0 /);
  assert.match(off, /data-card-part="Shift"[^>]+rotate\(-138 /);
  assert.match(off, /data-card-part="Modulation"[^>]+rotate\(138 /);
  assert.match(off, /data-card-part="mode" data-frame="1"/);
  assert.match(off, /data-card-part="amber" data-frame="3"/);
  assert.equal((off.match(/data-card-part=/g) || []).length, 8);
  assert.equal(draw(first), clean);
  assert.doesNotMatch(off, /<canvas|<button/);
  const library = draw({ id });
  assert.match(library, /cards\/shimmer\.webp/);
  assert.doesNotMatch(library, /data-card-part/);
});

test('Ultimate Octave board states follow the individual slot even when its editor is closed', () => {
  const id = '84de10c4-22cf-4e69-9c2d-b7fbc7a8cea2';
  const base = { ...slot, id, fields: [], bypassed: false, parametersReady: false };
  const chain = [
    { ...base, boardValues: { Dist: 3.01563, Level: 2, Tone: 2.42, Fat: 1, OctaveUp: 0 } },
    { ...base, instance: '8', boardValues: { Dist: 0, Level: 10, Tone: 4, Fat: 0, OctaveUp: 1 } }
  ];
  const [first, second] = tileFaces(chain);
  const draw = face => renderToStaticMarkup(createElement(DeviceImage, { ...face, src: 'fallback.webp' }));
  const ragged = draw(first);
  assert.match(ragged, /data-card-part="Level"[^>]+rotate\(-81 /);
  assert.match(ragged, /data-card-part="amber" data-frame="3"/);
  assert.match(ragged, /data-card-part="red" data-frame="4"/);
  assert.match(ragged, /data-card-part="Fat" data-frame="0"/);
  const independent = draw(second);
  assert.match(independent, /data-card-part="Level"[^>]+rotate\(135 /);
  assert.match(independent, /data-card-part="Dist"[^>]+rotate\(-135 /);
  assert.match(independent, /data-card-part="Fat" data-frame="1"/);
  assert.match(independent, /data-card-part="red" data-frame="5"/);
  const off = draw({ ...second, bypassed: true });
  assert.match(off, /data-card-part="red" data-frame="4"/);
  assert.match(off, /data-card-part="amber" data-frame="2"/);
  assert.equal(draw(second), independent);
  assert.equal(draw(first), ragged);
  assert.doesNotMatch(independent, /<canvas|<button/);
  const library = draw({ id });
  assert.match(library, /cards\/ultimate-octave\.webp/);
  assert.doesNotMatch(library, /data-card-part/);
});

test('NAM has one output dial, a model selector and power in both languages', () => {
  const field = { kind: 'control', key: 'output_db', min: -60, max: 12, unit: 'dB', step: .1, value: -7.5 };
  const nam = { ...slot, name: 'NAM · Lead <A>', canBypass: true, bypassed: false, fields: [field] };
  for (const language of ['en', 'ru']) {
    const translate = translator(language);
    const panel = renderToStaticMarkup(createElement(AudioPanel, { kind: 'nam', slot: nam, generation: '1', tr: translate }));
    assert.equal(panel.match(/role="slider"/g)?.length, 1);
    assert.match(panel, /data-parameter="output_db"/);
    assert.match(panel, /aria-valuenow="-7.5"/);
    assert.match(panel, /aria-pressed="false"/);
    assert.doesNotMatch(panel, /role="switch"/);
    assert.match(panel, /<span>Lead &lt;A&gt;<\/span>/);
    assert.ok(panel.includes(translate('nam.volume')));
    const choice = { kind: 'choice', key: 'nam_mode', items: ['A2', 'A2 Lite'], value: 1 };
    const dual = renderToStaticMarkup(createElement(AudioPanel, {
      kind: 'nam', slot: { ...nam, fields: [choice, field], bypassed: true }, generation: '1', tr: translate
    }));
    assert.match(dual, /role="switch" aria-label="A2 Lite" aria-checked="true"/);
    assert.match(dual, /aria-pressed="true"/);
  }
});

test('IR pedal uses its WAV waveform, localized live output level, picker and bypass', () => {
  const field = { kind: 'control', key: 'output_db', min: -60, max: 12, unit: 'dB', step: .1, value: -7.5 };
  const ir = { ...slot, id: 'local-ir-test', family: 'Impulse', name: 'IR · Hall <B>', canBypass: true,
    bypassed: false, fields: [field], irChannels: 2, irSeconds: 45.25, irPreview: [1, .5, 0] };
  for (const language of ['en', 'ru']) {
    const tr = translator(language);
    const props = { kind: 'ir', generation: '1', tr, changeModel() {} };
    const panel = renderToStaticMarkup(createElement(AudioPanel, { ...props, slot: ir }));
    assert.match(panel, /class="ir-panel /);
    assert.match(panel, /class="ir-preview"/);
    assert.match(panel, /d="M10 5v86M110 26v44M210 48v0"/);
    assert.match(panel, /class="ir-model /);
    assert.match(panel, /<span>Hall &lt;B&gt;<\/span>/);
    assert.ok(panel.includes(tr('board.stereo')));
    assert.ok(panel.includes(language === 'ru' ? '45,25 с' : '45.25 s'));
    assert.equal(panel.match(/role="slider"/g)?.length, 1);
    assert.match(panel, /data-parameter="output_db"/);
    assert.match(panel, /aria-valuemin="-60" aria-valuemax="12" aria-valuenow="-7.5"/);
    assert.ok(panel.includes(language === 'ru' ? 'value="-7,5"' : 'value="-7.5"'));
    assert.match(panel, /class="ir-power /);
    assert.match(panel, /aria-pressed="false"/);
    assert.doesNotMatch(panel, /role="switch"|nam-network/);
    const bypassed = renderToStaticMarkup(createElement(AudioPanel, { ...props, slot: { ...ir, bypassed: true } }));
    assert.match(bypassed, /data-off="true"/);
    assert.match(bypassed, /aria-pressed="true"/);
  }
  const [face] = tileFaces([ir]);
  assert.deepEqual(face.irPreview, ir.irPreview);
  const tile = renderToStaticMarkup(createElement(AudioTile, { kind: 'ir', device: face, className: 'patch-product' }));
  assert.match(tile, /class="ir-tile audio-tile patch-product"/);
  assert.match(tile, /d="M10 5v86M110 26v44M210 48v0"/);
  assert.doesNotMatch(tile, /<button|<input/);
});

test('board pedal shows its saved output position when the editor closes', () => {
  const ir = { ...slot, id: 'local-ir-test', localAudio: true, pedalOutputDb: -60, fields: [] };
  const [closed] = tileFaces([ir]);
  const [editing] = tileFaces([{ ...ir, fields: [{ kind: 'control', key: 'output_db', value: 12 }] }]);
  const draw = device => renderToStaticMarkup(createElement(AudioTile, { kind: 'ir', device }));
  assert.match(draw(closed), /--angle:-135deg/);
  assert.match(draw(editing), /--angle:135deg/);
  assert.match(draw({ name: 'IR' }), /--angle:90deg/);
});

function renderShelf(model, family, props = {}) {
  return renderToStaticMarkup(createElement(LibraryShelf, {
    model, family, mode: 'add', tr, batch: 0, back() {}, ...props
  }));
}

test('model picker only offers NAM, while normal replacement also accepts IR and other devices', () => {
  const capture = { id: 'local-nam-' + 'e'.repeat(64), instance: '9', family: 'Neural', name: 'NAM · Solo', importedAt: 2, namFormat: 'A2' };
  const impulse = { id: 'local-ir-' + 'c'.repeat(64), family: 'Impulse', name: 'IR · Cabinet', importedAt: 1 };
  const model = { ...empty, pickerOpen: true, libraryReady: true, selected: '9', chain: [capture],
    library: [impulse, capture, slot] };
  assert.equal(recentImport(model.library), 2);
  assert.equal(recentImport([]), 0);
  const html = renderToStaticMarkup(createElement(ModuleBrowser, { model, mode: 'replace', tr, audioPicker: { kind: 'nam', choose() {} } }));
  assert.match(html, /class="nam-tile/);
  assert.ok(html.includes('data-module="' + capture.id + '"'));
  assert.ok(!html.includes('data-module="' + impulse.id + '"'));
  assert.ok(html.includes(tr('nam.active')));
  assert.ok(html.includes('A2 / A2 Lite'));
  assert.deepEqual(filterModules(model.library, { query: 'lite', family: '' }, tr), [capture]);
  assert.ok(!html.includes(tr('library.importIr')));
  const all = renderToStaticMarkup(createElement(ModuleBrowser, { model, mode: 'replace', tr }));
  assert.match(all, /data-family="Impulse"/);
  assert.match(all, /data-family="Neural"/);
  assert.match(all, /data-family="Custom"/);
  assert.doesNotMatch(all, /data-module=/);
  assert.doesNotMatch(html, /library-back|data-family=/);
  assert.match(html, /type="search"/);
  assert.ok(renderShelf(model, 'Impulse', { mode: 'replace' }).includes('data-module="' + impulse.id + '"'));
});

test('IR pedal picker shows local waveform thumbnails, active format and WAV import in both languages', () => {
  const impulse = { id: 'local-ir-first', instance: '2', family: 'Impulse', name: 'IR · Plate', canReplace: true,
    irPreview: [1, .5, 0], irChannels: 2, irSeconds: .25 };
  const model = { ...empty, pickerOpen: true, libraryReady: true, selected: '2', chain: [impulse], library: [
    impulse, { ...impulse, id: 'local-ir-second', name: 'IR · Spring', irPreview: [0, 0, 0] },
    { ...impulse, id: 'external-fx', name: 'Third-party' },
    { id: 'local-nam-one', family: 'Neural', name: 'NAM · Lead' }, slot
  ] };
  for (const language of ['en', 'ru']) {
    const tr = translator(language);
    const html = renderToStaticMarkup(createElement(ModuleBrowser, {
      model, mode: 'replace', tr, audioPicker: { kind: 'ir', choose() {} }
    }));
    assert.match(html, /class="module-dialog ir-picker /);
    assert.ok(html.includes(tr('ir.chooseModel')));
    assert.ok(html.includes(tr('ir.active')));
    assert.match(html, /data-module="local-ir-first" aria-current="true" disabled=""/);
    assert.match(html, /data-module="local-ir-second"/);
    assert.match(html, />Spring<\/b>/);
    assert.match(html, /class="library-group devices impulses"/);
    assert.match(html, /type="search"/);
    assert.equal(html.match(/class="ir-preview"/g)?.length, 2);
    assert.equal(html.match(/stroke-width="2\.5" d="M10 5v86M110 26v44M210 48v0"/g)?.length, 1);
    assert.ok(html.includes(tr('ir.active') + ' · ' + tr('board.stereo') + (language === 'ru' ? ' · 0,25 с' : ' · 0.25 s')));
    assert.doesNotMatch(html, /audio-tile|ir-chassis|module-initial|M10 48v0/);
    assert.match(html, /data-import="wav"/);
    assert.doesNotMatch(html, /data-import="nam"|data-family=|library-back|external-fx|local-nam-|vendor.shape/);
  }
});

function inspector(module) {
  const model = { language: 'en', chain: [module], generation: '1' };
  return renderToStaticMarkup(createElement(ModuleInspector, { slot: module, model, tr, index: 0 }));
}

test('factory thumbnails and inspector photos always show the same current design', () => {
  const vendor = { ...slot, iconUrl: 'original-icon.webp', photoUrl: 'original-photo.webp' };
  assert.match(inspector(vendor), /original-photo\.webp/);
  assert.equal(Object.keys(factoryCards).length,46);
  for (const [id, slug] of Object.entries(factoryCards)) {
    const src = '/factory/hardware/cards/' + slug + '.webp';
    const tile = renderToStaticMarkup(createElement(DeviceImage, { id, src: vendor.iconUrl }));
    for (const view of [tile, inspector({ ...vendor, id }), inspector({ ...vendor, id, photoUrl: undefined })]) {
      assert.ok(view.includes('src="' + src + '"'), slug);
      assert.doesNotMatch(view, /original-(icon|photo)\.webp/);
    }
  }
});

test('a different control layout for a factory model goes to the parameter list', () => {
  const id = Object.keys(factoryCards).find(id => factoryCards[id] === 'vh4');
  const equipment = { kind: 'amp', anchors: { Unknown: [30, 40] } };
  const entry = { ...slot, id, panel: { equipment }, equipmentUrl: 'original.webp' };
  assert.equal(equipmentFor(entry), undefined);
  assert.match(inspector(entry), /Shape/);
});

test('knobs and typed values use the same steps and reach both ends of a range', () => {
  assert.equal(snapControl(.1 + .2, 0, 1, .1), .3);
  assert.equal(snapControl(-1.72, -4, 4, .5), -1.5);
  assert.equal(snapControl(1, 0, 1, .3), 1);
  assert.equal(snapControl(-10, -5, 5, 0), -5);
  assert.equal(snapControl(.1234567, 0, 1, 0), .1234567);
});

test('the save dialog explains compatibility before replacing a versioned preset or DAW state', () => {
  const dialogs = { save: { name: 'Lead', copy: false } };
  const render = (entry, standalone) => renderToStaticMarkup(createElement(PresetDialogs, {
    model: { ...empty, chain: [entry], standalone }, dialogs, tr
  }));
  const pinned = render({ ...slot, version: '1.2.3' }, false);
  assert.ok(pinned.includes(tr('preset.format13')) && pinned.includes(tr('preset.dawCopy')));
  assert.ok(pinned.includes(tr('preset.exportHint')) && pinned.includes('data-action="compatible-preset"'));
  const standalone = render({ ...slot, version: '1.2.3' }, true);
  assert.ok(standalone.includes(tr('preset.format13')) && !standalone.includes(tr('preset.dawCopy')));
  assert.ok(!render(slot, true).includes(tr('preset.format13')));
});

test('only a ready factory module offers a full reset in the parameter inspector', () => {
  const ready = { ...slot, hasFactoryDefaults: true };
  for (const language of ['en', 'ru']) {
    const model = { language, chain: [ready], generation: '7' };
    const translate = translator(language);
    const html = renderToStaticMarkup(createElement(ModuleInspector, { slot: ready, model, tr: translate, index: 0 }));
    assert.ok(html.includes(translate('controls.restoreFactory')));
    assert.equal(html.match(/data-action="reset-module"/g)?.length, 1);
    assert.equal(html.match(/class="tc-reset"/g)?.length, 1);
  }
  for (const target of [slot, { ...ready, missing: true }, { ...ready, parametersFailed: true },
    { ...ready, parametersReady: false }, { ...ready, fields: [] }])
    assert.doesNotMatch(inspector(target), /data-action="reset-module"/);
  const amp = { kind: 'amp', anchors: { [mode.key]: [300, 180] }, power: [70, 80] };
  assert.doesNotMatch(equipmentPanel(amp, ready.fields, ready), /data-action="reset-module"/);
});

test('the inspector abbreviates fractional readings and keeps the original value in the title', () => {
  const view = inspector({ ...slot, fields: [
    { kind: 'control', key: 'level', name: 'Level', unit: 'dB', min: -10, max: 10, step: 0, value: 4.296875 }
  ] });
  assert.match(view, /value="4\.297"/);
  assert.match(view, /title="4\.296875 dB/);
});

test('ASIO uses one interface for both directions and keeps the driver menu available without hardware', () => {
  const device = {
    types: ['Windows Audio', 'ASIO'], type: 'ASIO', separate: false,
    output: 'Studio USB', outputs: ['Studio USB'], input: 'Studio USB', inputs: ['Studio USB'],
    panel: true, outputReady: true, rate: 48000, rates: [44100, 48000], buffer: 128, buffers: [64, 128]
  };
  for (const language of ['en', 'ru']) {
    const translate = translator(language);
    const show = data => renderToStaticMarkup(createElement(AudioSettings, { device: data, tr: translate }));
    const connected = show(device);
    assert.equal(connected.match(/<select/g)?.length, 4);
    assert.equal(connected.match(/value="Studio USB"/g)?.length, 1);
    assert.ok(connected.includes(translate('audio.driverControlPanel')));
    assert.ok(connected.includes('src="asio.png"'));
    const empty = show({ ...device, outputs: [], inputs: [], input: '', output: '', outputReady: false, panel: false });
    assert.match(empty, /value="ASIO" selected/);
    assert.ok(empty.includes(translate('audio.noAsioDriver')));
    assert.ok(!empty.includes(translate('audio.driverControlPanel')));
  }
});

test('a selected output name is insufficient for a test tone', () => {
  const device = { types: [], output: 'Headphones', outputReady: false, outPorts: [{ name: 'Main', active: true }] };
  const view = renderToStaticMarkup(createElement(AudioSettings, { device, tr }));
  assert.match(view, /<button disabled=""[^>]*>Test output/);
  assert.ok(view.includes(tr('audio.noActiveOutput')));
  assert.match(view, /<input type="checkbox" disabled/);
  const ready = renderToStaticMarkup(createElement(AudioSettings, { device: { ...device, outputReady: true }, tr }));
  assert.match(ready, /<button>Test output/);
});

test('project details show missing devices and bypassed slots without host paths', () => {
  const marker = 'private-example';
  const model = { ...empty, presetFile: marker, chain: [
    { ...slot, missing: true }, { ...slot, instance: '8', bypassed: true }
  ] };
  const view = renderToStaticMarkup(createElement(SignalHealth, { model, tr, open: true }));
  assert.ok(view.includes(tr('board.missing')) && view.includes(tr('board.bypassed')));
  assert.equal(view.match(/data-action="inspect-slot"/g)?.length, 2);
  assert.ok(!view.includes(marker));
});

test('the library offers local audio import even when the device list is empty', () => {
  for (const language of ['en', 'ru']) {
    const translate = translator(language);
    const model = { ...empty, pickerOpen: true, libraryReady: true };
    const view = renderToStaticMarkup(createElement(ModuleBrowser, { model, mode: 'add', tr: translate }));
    assert.ok(view.includes(translate('library.getStarted')));
    assert.ok(view.includes(translate('library.importNam')));
    assert.ok(view.includes(translate('library.importIr')));
    assert.equal(view.match(/class="library-count">0</g)?.length, 2);
    assert.ok(view.includes(translate('family.neural')));
    assert.ok(view.includes(translate('library.impulses')));
    assert.doesNotMatch(view, /data-module=|type="search"/);
    for (const [family, hint] of [['Neural', 'library.emptyNam'], ['Impulse', 'library.emptyIr']]) {
      const shelf = renderShelf(model, family, { tr: translate });
      assert.ok(shelf.includes(translate(hint)));
      assert.ok(shelf.includes(translate('library.categories')));
      assert.doesNotMatch(shelf, /data-module=/);
    }
  }
});

test('audio failures keep priority without losing save or local import notices', () => {
  const audio = { id: 'status.graphBudget' };
  const model = { ...empty, audioWarnings: [audio], status: [audio], notice: { id: 'preset.sourceChanged' } };
  model.status.push({ text: 'Cannot read this file' });
  const live = { fault: 0 };
  assert.deepEqual(healthMessages(model, live, tr), {
    warning: true, messages: [tr('status.graphBudget'), tr('preset.sourceChanged'), 'Cannot read this file']
  });
  assert.equal(healthMessages(model, { ...live, fault: 2 }, tr).messages[0], tr('status.bypassing', { slot: 2 }));
  assert.deepEqual(healthMessages(empty, { muted: true }, tr).messages, [tr('health.muted')]);
  assert.deepEqual(healthMessages({ ...empty, standalone: true }, { muted: true }, tr).messages, [tr('health.mutedApp')]);
});

test('only actionable sound issues interrupt playing, even on an older factory preset', () => {
  const render = (patch, live = {}, open = false) => renderToStaticMarkup(createElement(SignalHealth, {
    model: { ...empty, libraryReady: true, outputReady: true, ...patch }, live, tr, open
  }));
  const legacy = { ...slot, revisionIssue: { legacy: true, installedVersion: '1.0.0' } };
  for (const audioReady of [true, false]) {
    const model = { chain: [legacy], audioReady, status: [{ id: 'status.releaseUnknown' }] };
    assert.equal(render(model), '');
    assert.match(render(model, {}, true), /signal-dialog/);
  }
  assert.match(render({}, { clipOut: true }), /data-action="signal-alert"/);
  assert.match(render({ chain: [{ ...slot, missing: true }] }), /data-action="signal-alert"/);
  assert.match(render({ chain: [{ ...slot, revisionIssue: { legacy: false } }] }), /data-action="signal-alert"/);
  assert.equal(render({ chain: [{ ...slot, revisionIssue: { retained: true } }] }), '');
});

test('Advanced settings offer only sound comparison and diagnostics, including during A/B playback', () => {
  for (const language of ['en', 'ru', 'uk', 'de', 'fr']) {
    const translate = translator(language);
    const render = model => renderToStaticMarkup(createElement(Settings, {
      tr: translate, language, zoom: 1, model, feed: stream({ rate: 48000, dsp: 4 })
    }));
    const advanced = view => view.match(/<details[^>]*data-action="advanced"[^>]*>.*?<\/details>/s)?.[0];
    const actions = html => Array.from(html.matchAll(/<button[^>]+data-action="([^"]+)"/g), match => match[1]);
    for (const model of [empty, { ...empty, chain: [slot], selected: slot.instance }]) {
      const view = render(model);
      const tools = advanced(view);
      assert.ok(tools.includes(translate('settings.advanced')));
      assert.doesNotMatch(tools, /<details[^>]* open/);
      assert.deepEqual(actions(tools), ['compare', 'signal-check']);
      assert.ok(view.includes('48 ' + translate('unit.kilohertz')) && view.includes('4' + translate('preference.decimalSeparator') + '0%'));
    }
    const active = advanced(render({ ...empty, comparison: 'B' }));
    assert.match(active, /<details[^>]* open/);
    assert.deepEqual(actions(active), ['compare', 'compare-switch', 'signal-check']);
    assert.ok(active.includes(translate('compare.switch', { side: 'A' })));
  }
});

test('library settings include both file and folder import for personal sounds', () => {
  for (const language of ['en', 'ru']) {
    const translate = translator(language);
    const model = { ...empty, clientVersion: '1.0.0' };
    const html = renderToStaticMarkup(createElement(Settings, { tr: translate, language, zoom: 1, model, feed: stream() }));
    assert.ok(html.includes('ToneCoil 1.0.0'));
    for (const key of ['library.importNamWav', 'settings.namWavFolder', 'settings.refresh'])
      assert.ok(html.includes(translate(key)));
  }
});

test('the plug-in shows a backup tip for file-backed or extended DAW state, without a preset save dialog', () => {
  const plugin = { ...empty, standalone: false };
  assert.equal(showDawBackupHint(plugin), false);
  assert.equal(showDawBackupHint({ ...plugin, chain: [slot] }, { trimIn: 4, trimOut: -7 }), false);
  assert.equal(showDawBackupHint(plugin, { muted: true }), true);
  for (const state of [{ presetFile: 'current' }, { chain: [{ ...slot, version: '1.2.3' }] }]) {
    assert.equal(showDawBackupHint({ ...plugin, ...state }), true);
    assert.equal(showDawBackupHint({ ...plugin, ...state, standalone: true }, { muted: true }), false);
  }
});

test('playable presets keep their equipment and hide technical release details until requested', () => {
  const equipment = { kind: 'amp' };
  const device = { ...slot, iconUrl: 'amp-icon', equipmentUrl: 'amp-front', panel: { equipment } };
  const legacy = { legacy: true, expectedVersion: '', expectedRevision: '', installedVersion: '1.0.0', installedRevision: 'digest' };
  for (const revisionIssue of [undefined, legacy, { ...legacy, legacy: false, retained: true }]) {
    const playable = { ...device, revisionIssue };
    assert.equal(equipmentFor(playable), equipment);
    const [tile] = tileFaces([playable]);
    assert.equal(tile.art, 'amp-icon');
    assert.equal(tile.releaseMissing, false);
  }
  const old = inspector({ ...device, revisionIssue: legacy });
  assert.match(old, /<details class="revision-info"[^>]*><summary>/);
  assert.doesNotMatch(old, /<details class="revision-info"[^>]* open/);
  assert.ok(old.includes('data-action="use-installed"') && old.includes('data-parameter="shape.v2"'));
  const incompatible = { ...device, revisionIssue: { ...legacy, legacy: false } };
  assert.equal(tileFaces([incompatible])[0].releaseMissing, true);
  for (const item of [incompatible, { ...device, missing: true }, { ...device, parametersFailed: true },
    { ...device, equipmentUrl: undefined }]) assert.equal(equipmentFor(item), undefined);
});

test('the project version keeps controls, a missing release allows repair and explicit migration', () => {
  const revisionIssue = { expectedVersion: '1.0', installedVersion: '2.0', expectedRevision: 'older', installedRevision: 'newer' };
  const unavailable = inspector({ ...slot, revisionIssue });
  assert.ok(unavailable.includes('older') && unavailable.includes('newer') && unavailable.includes('data-action="use-installed"'));
  assert.ok(unavailable.includes(tr('module.restoreReleaseHint')));
  assert.ok(!unavailable.includes(tr('recovery.importOriginalNamWav')));
  const same = inspector({ ...slot, revisionIssue: { ...revisionIssue, installedRevision: 'older' } });
  assert.ok(same.includes(tr('module.restoreReleaseHint')) && !same.includes('data-action="use-installed"'));
  assert.ok(!unavailable.includes('data-parameter="shape.v2"'));
  const retained = inspector({ ...slot, revisionIssue: { ...revisionIssue, retained: true } });
  assert.ok(retained.includes(tr('revision.retained')) && retained.includes('data-parameter="shape.v2"'));
  assert.ok(!retained.includes(tr('module.restoreReleaseHint')));
  const missing = inspector({ ...slot, revisionIssue: { ...revisionIssue, installedRevision: '' }, missing: true });
  assert.ok(!missing.includes('data-action="use-installed"') && missing.includes('class="tc-bypass"'));
});

test('a control edit reaches both the inspector and the amplifier without changing adjacent settings', () => {
  const gain = { key: 'gain', kind: 'control', min: 0, max: 10, value: 3, step: .1, name: 'Gain', unit: 'dB' };
  const bright = { key: 'bright', kind: 'choice', value: 1, name: 'Bright', items: ['Off', 'On'] };
  const amp = { kind: 'amp', anchors: { gain: [150, 500], bright: [320, 500] }, power: [100, 100] };
  const model = { ...empty, selected: slot.instance, chain: [{ ...slot, fields: [gain, bright] }] };
  const changed = applyParameters(model, { instance: slot.instance, generation: model.generation, presetEdits: '1',
    fields: [{ ...gain, value: 6.5 }, bright] });
  const selected = changed.chain[0];
  const panel = equipmentPanel(amp, selected.fields);
  const controls = inspector(selected);
  for (const view of [controls, panel]) {
    const dial = view.match(/<button[^>]*data-parameter="gain"[^>]*>/)?.[0];
    assert.match(dial, /role="slider"[^>]*aria-valuenow="6.5"[^>]*aria-valuetext="6.5 dB"/);
    assert.doesNotMatch(dial, /disabled/);
  }
  assert.match(controls, /<input[^>]*value="6\.5"/);
  assert.ok(controls.includes(tr('controls.reset', { name: gain.name })));
  assert.match(panel, /data-parameter="bright"[^>]*aria-pressed="true"/);
  assert.equal(model.chain[0].fields[0].value, 3);
});

test('the fader bank and the two independent gain trims keep their own values', () => {
  const fields = ['Low', 'Mid', 'High'].map((name, i) => ({
    kind: 'control', key: name, name, min: -10, max: 10, step: .1, unit: 'dB', value: i - 1
  }));
  const section = { layout: 'faders', title: { en: 'EQ' }, controls: fields.map(field => field.key) };
  const faders = inspector({ ...slot, fields, panel: { sections: [section] } });
  const ranges = html => Array.from(html.matchAll(/<input[^>]*type="range"[^>]*value="([^"]+)"/g), match => match[1]);
  assert.deepEqual(ranges(faders), ['-1', '0', '1']);
  assert.equal(faders.match(/aria-orientation="vertical"/g)?.length, 3);
  const live = { trimIn: -6, trimOut: 2.5, initialOutputDb: -12, peaks: [-72, -72, -72, -72] };
  const levels = renderToStaticMarkup(createElement(Levels, { feed: stream(live), tr }));
  assert.match(levels, /Reset Input gain to 0 dB/);
  assert.match(levels, /Reset Output gain to -12 dB/);
  assert.deepEqual(ranges(levels), ['-6', '2.5']);
  assert.match(levels, /aria-valuetext="-6.0 dB"/);
  assert.match(levels, /aria-valuetext="\+2.5 dB"/);
});

function equipmentPanel(equipment, fields, extra) {
  return renderToStaticMarkup(createElement(EquipmentPanel, {
    slot: { ...slot, fields, equipmentUrl: '/art/test.webp', ...extra }, tr, equipment, generation: '1'
  }));
}

test('model updates keep unchanged library rows and explicitly clear them when closed', () => {
  const { library, ...rest } = { ...empty, pickerOpen: true, library: [slot] };
  const full = applySnapshot(empty, { ...rest, library });
  const next = applySnapshot(full, { ...rest, selected: '9' });
  assert.equal(next.library, library);
  assert.equal(next.selected, '9');
  assert.deepEqual(applySnapshot(next, empty).library, []);
});

test('Undo immediately after turning a dial uses the value and edit count from the same event', () => {
  const model = { ...empty, chain: [slot], selected: slot.instance, generation: '7', presetEdits: '9999999999999999' };
  const edit = { generation: '7', instance: slot.instance, presetEdits: '10000000000000000',
    fields: [{ ...mode, value: 1 }], canUndo: true, canRedo: false, dirty: true };
  const next = applyParameters(model, edit);
  assert.equal(next.presetEdits, edit.presetEdits);
  assert.equal(next.chain[0].fields[0].value, 1);
  assert.ok(next.canUndo && next.dirty && !next.canRedo);
  assert.equal(applyParameters(next, edit), next);
  assert.equal(applyParameters(model, { ...edit, generation: '6' }), model);
  assert.equal(applyParameters(model, { ...edit, instance: '0' }), model);
});

test('preset search includes tags, favorites and dependencies', () => {
  const preset = { bank: 'Mine', name: 'Lead', modules: ['Tape Echo'] };
  const prefs = { tags: parseTags('  dry, crisp, dry,   ,'), favorite: true };
  assert.deepEqual(prefs.tags, ['dry', 'crisp']);
  assert.ok(matchesPreset(preset, prefs, 'Echo', ':favorites'));
  assert.ok(matchesPreset(preset, prefs, 'CRISP', 'Mine'));
  assert.equal(matchesPreset(preset, prefs, 'dry', ':mine'), false);
  assert.equal(matchesPreset(preset, { ...prefs, favorite: false }, 'dry', ':favorites'), false);
});

test('the picker matches original and translated families, publisher text and unknown categories', () => {
  const ru = translator('ru');
  const echo = { id: 'external.1', name: 'Orbit', family: 'Delay', collection: 'Космос', description: 'Wide repeats' };
  const library = [slot, echo];
  for (const query of ['orbit', ' DElay ', ru('family.delay'), 'КОСМОС', 'repeats'])
    assert.deepEqual(filterModules(library, { query, family: '' }, ru), [echo]);
  assert.deepEqual(filterModules(library, { query: 'custom', family: 'Custom' }, ru), [slot]);
  assert.deepEqual(filterModules(library, { query: 'orbit', family: 'Custom' }, ru), []);
  assert.deepEqual(filterModules(library, { query: '', family: '' }, ru), library);
});

test('the picker searches collection names and filters families without changing the catalog', () => {
  const amp = { id: 'head', name: 'Lead', family: 'Amps', collection: 'Summer Tour' };
  const cab = { id: 'cab', name: 'Studio', family: 'Cabinets', collection: 'Summer Tour' };
  const library = Object.freeze([amp, cab, slot]);
  assert.deepEqual(filterModules(library, { query: ' summer ', family: '' }, tr), [amp, cab]);
  assert.deepEqual(filterModules(library, { query: 'TOUR', family: 'Amps' }, tr), [amp]);
  const model = { ...empty, pickerOpen: true, libraryReady: true, hasModules: true,
    library, chain: [slot], selected: slot.instance };
  for (const mode of ['add', 'insert', 'replace', { to: 'out', inlet: 1, label: 'Insert here' }]) {
    const html = renderToStaticMarkup(createElement(ModuleBrowser, { model, mode, tr }));
    assert.doesNotMatch(html, /data-family="Routing"|data-module=|type="search"/);
    for (const item of library) {
      assert.ok(html.includes('data-family="' + item.family + '"'));
      const shelf = renderShelf(model, item.family, { mode });
      assert.match(shelf, /class="library-back"/);
      assert.match(shelf, /type="search"/);
      assert.equal(shelf.match(/data-module=/g)?.length, 1);
      assert.ok(shelf.includes('data-module="' + item.id + '"'));
      if (item.collection) assert.ok(shelf.includes(item.collection));
    }
  }
  assert.deepEqual(library, [amp, cab, slot]);
});

test('the category page groups effects, keeps publisher families and localizes labels and counts', () => {
  const library = [
    { ...slot, id: 'verb', family: 'Reverb', name: 'Spring' },
    { ...slot, id: 'drive', family: 'Overdrive', name: 'Lead Drive' },
    { ...slot, id: 'amp', family: 'Amp', name: 'Lead Amp' },
    { ...slot, id: 'cab', family: 'Cab', name: 'Studio' },
    { ...slot, id: 'wire', family: 'Routing', name: 'Wire' },
    { ...slot, id: 'unknown', family: 'constructor', name: 'Third-party' }
  ];
  const model = { ...empty, pickerOpen: true, libraryReady: true, library };
  for (const language of ['en', 'ru']) {
    const tr = translator(language);
    const html = renderToStaticMarkup(createElement(ModuleBrowser, { model, mode: 'add', tr, placement: {} }));
    assert.deepEqual([...html.matchAll(/data-family="([^"]+)"/g)].map(match => match[1]),
      ['Amp', 'Cab', 'Effect', 'Neural', 'Impulse', 'Routing', 'constructor']);
    for (const name of ['family.amp', 'family.cabinet', 'library.pedals', 'family.neural', 'library.impulses', 'family.routing'])
      assert.ok(html.includes(tr(name)));
    assert.equal(html.match(/class="category-art"/g)?.length, 7);
    assert.match(html, /class="library-count">2</);
    assert.doesNotMatch(html, /data-module|data-library-id|type="search"|<select/);
    const shelf = renderShelf(model, 'Effect', { tr });
    assert.equal(shelf.match(/data-module=/g)?.length, 2);
    assert.ok(shelf.includes(tr('family.reverb')));
    assert.ok(shelf.includes(tr('family.overdrive')));
    assert.deepEqual(filterModules(library, { query: tr('family.reverb'), family: 'Effect' }, tr), [library[0]]);
    assert.deepEqual(filterModules(library, { query: 'Lead', family: 'Effect' }, tr), [library[1]]);
  }
});

test('NAM and IR batches refresh separately and new files are shown first within their category', () => {
  const library = [
    { id: 'local-ir-1', family: 'Impulse', name: 'Original', importedAt: 1 },
    { id: 'local-nam-1', family: 'Neural', name: 'Capture', importedAt: 5 },
    { id: 'local-ir-2', family: 'Impulse', name: 'New', importedAt: 3 }
  ];
  assert.equal(recentImport(library, 'Impulse'), 3);
  assert.equal(recentImport(library, 'Neural'), 5);
  const html = renderShelf({ ...empty, library }, 'Impulse', { batch: 3 });
  assert.doesNotMatch(html, /local-nam-/);
  assert.deepEqual([...html.matchAll(/data-module="([^"]+)"/g)].map(match => match[1]), ['local-ir-2', 'local-ir-1']);
  assert.ok(html.includes(tr('library.newImport')));
});

test('the IR library uses draggable waveform thumbnails with duration, channels and the full name', () => {
  const name = 'IR · Falling_echo_recording_with_a_long_file_name';
  const impulse = { id: 'local-ir-1', family: 'Impulse', name, irChannels: 2, irSeconds: .2,
    irPreview: Array.from({ length: 48 }, (_, index) => index === 0 ? 1 : 0) };
  const model = { ...empty, library: [impulse] };
  const html = renderShelf(model, 'Impulse', { placement: { active: false } });
  assert.match(html, /class="library-group devices impulses"/);
  assert.match(html, /class="drag-grip"/);
  assert.match(html, /class="ir-preview"/);
  assert.doesNotMatch(html, /audio-tile|ir-chassis|module-initial/);
  assert.match(html, /d="M10 5v86M14 48v0/);
  assert.ok(html.includes('title="' + name + '"'));
  assert.ok(html.includes('>Falling_echo_recording_with_a_long_file_name</b>'));
  assert.match(html, /<small>Stereo · 0\.20 s<\/small>/);
  assert.match(html, /aria-label="[^"]*Stereo · 0\.20 s"/);
  assert.match(html, /data-library-id="local-ir-1"/);
  const ru = renderShelf(model, 'Impulse', { tr: translator('ru') });
  assert.match(ru, /Стерео · 0,20 с/);
});

test('IR cards only show a baseline when peaks are missing, malformed or silent', () => {
  for (const irPreview of [undefined, [], [0, 0, 0], [NaN, Infinity, -1]]) {
    const impulse = { id: 'local-ir-1', family: 'Impulse', name: 'IR · Silent', irPreview, irChannels: 1, irSeconds: .023 };
    const html = renderShelf({ ...empty, library: [impulse] }, 'Impulse');
    assert.match(html, /class="ir-preview"[^>]*><svg[^>]*><path d="M0 48H220"[^>]*><\/path><\/svg>/);
    assert.match(html, /Mono · 23 ms/);
    assert.doesNotMatch(html, /audio-tile|module-initial|NaN/);
  }
});

test('stereo insertion leaves channel choice to the cable', () => {
  const effect = { ...slot, canAppend: true, canInsert: true, canAppendSide: true, canInsertSide: true };
  const model = { ...empty, pickerOpen: true, hasModules: true, library: [effect], chain: [slot], selected: slot.instance };
  for (const mode of ['add', 'insert']) {
    const html = renderShelf(model, 'Custom', { mode });
    assert.doesNotMatch(html, /<select|>[LR]<\/option>|disabled=""/);
    assert.match(html, /data-module="vendor.shape"/);
  }
});

test('routing cards show the two directions with a fork and one name per card', () => {
  const library = ['split', 'sum'].map((conversion, index) => ({
    id: conversion, family: 'Routing', converter: true, conversion, canAppend: true,
    name: tr(index ? 'board.sumName' : 'board.splitName')
  }));
  const view = renderShelf({ ...empty, library }, 'Routing');
  assert.equal(view.match(/class="channel-fork"/g)?.length, 2);
  assert.doesNotMatch(view, /1 → 2|2 → 1/);
  for (const effect of library) assert.equal(view.split(effect.name).length - 1, 1);
});

test('only the add dialog offers dragging, even for a module that cannot be appended', () => {
  const effect = { ...slot, iconUrl: 'tile.png', photoUrl: 'photo.png', canAppend: false, canReplace: false };
  const model = { ...empty, pickerOpen: true, library: [effect] };
  const render = (mode, placement) => renderShelf(model, 'Custom', { mode, placement });
  const add = render('add', { active: false });
  assert.match(add, /data-library-id="vendor.shape"/);
  assert.match(add, /src="tile.png"/);
  assert.match(add, /Cannot append/);
  assert.doesNotMatch(add, /disabled=""/);
  const dragging = renderToStaticMarkup(createElement(ModuleBrowser, { model, mode: 'add', placement: { active: true }, tr }));
  assert.match(dragging, /class="module-dialog placing"/);
  const replace = render('replace');
  assert.match(replace, /src="photo.png"/);
  assert.match(replace, /disabled=""/);
  assert.doesNotMatch(replace, /data-library-id/);
});

test('unknown publisher categories and unlisted field keys survive the panel fallback', () => {
  const html = inspector({ ...slot, family: 'constructor', panel: { sections: [] } });
  assert.match(html, /constructor · 1\/1/);
  assert.match(html, /data-parameter="shape.v2"/);
  assert.match(html, /value="3" selected="">Four/);
});

test('the host decides how to recover a missing asset, even when a package resembles a local ID', () => {
  const missing = { ...slot, id: 'local-nam-external', missing: true, fields: [] };
  const builtIn = inspector({ ...missing, localAudio: false });
  assert.ok(builtIn.includes(tr('module.missingDeviceHint')));
  assert.ok(!builtIn.includes(tr('recovery.importOriginalNamWav')));
  const local = inspector({ ...missing, id: 'opaque', localAudio: true });
  assert.ok(local.includes(tr('module.restoreAudioHint')));
  assert.ok(local.includes(tr('recovery.importOriginalNamWav')));
});

test('a selector follows the published order and only renders prepared anchors', () => {
  const amp = { kind: 'amp', anchors: { [mode.key]: [250, 500], absent: [0, 0] }, power: [100, 100] };
  const html = equipmentPanel(amp, [mode]);
  assert.match(html, /aria-valuenow="3" aria-valuetext="Four"/);
  assert.doesNotMatch(html, /data-parameter="absent"/);
});

test('a three-way lever, binary EQ and a pair of channel switches use the signed frames', () => {
  const frame = [15, 20, 35, 40];
  const positions = (key, count) => Object.fromEntries(
    Array.from({ length: count }, (_, i) => ['lever.' + i + '.' + key, frame]));
  const amp = {
    kind: 'amp', anchors: { mode: [100, 250], eq: [220, 250], channel: [920, 250] }, power: [70, 70],
    sprites: {
      photoControls: frame, ...positions('mode', 3), ...positions('eq', 2),
      ...positions('channel', 2), 'override.channel': [800, 230, 40, 40]
    }
  };
  const html = equipmentPanel(amp, [
    { ...mode, key: 'mode', items: ['Bright', 'Normal', 'Soak'], value: 1 },
    { ...mode, key: 'eq', items: ['Off', 'On'], value: 1 },
    { ...mode, key: 'channel', items: ['CH 1', 'CH 2', 'CH 3'], value: 2 }
  ], { equipmentSpritesUrl: '/art/sprites.webp' });
  assert.match(html, /data-precision="true"/);
  assert.match(html, /data-parameter="mode" data-lever="mode" data-position="1"/);
  assert.match(html, /data-parameter="eq" data-lever="mode" data-position="1"/);
  assert.match(html, /data-lever="override" data-position="1".*left:82%;top:25%/);
  assert.match(html, /data-lever="select" data-position="0"/);
  assert.doesNotMatch(html, /role="slider"/);
});

test('VH4 keeps the spindle still and selects the original frames through the full sweep', () => {
  const amp = {
    kind: 'amp', anchors: { treble: [329, 733] }, power: [920, 580],
    sprites: { 'dial.treble': [324, 8, 39, 82] }
  };
  for (const [value, viewBox] of [[0, '0 2'], [5, '0 674'], [10, '0 1346']]) {
    const field = { kind: 'control', key: 'treble', name: 'Treble', min: 0, max: 10, step: .01, value };
    const html = equipmentPanel(amp, [field], {
      id: '185e9cde-535b-42ab-abd1-4fbdb52d4808', equipmentSpritesUrl: '/art/sprites.webp'
    });
    assert.ok(html.includes('viewBox="' + viewBox + ' 112 112"'));
    assert.match(html, /vh4Dial\.webp/);
    assert.match(html, /left:32.9%;top:73.3%/);
  }
});

test('Powerball uses the shaft as its origin and keeps the original 292 degree scale', () => {
  const amp = {
    kind: 'amp', anchors: { gain: [166, 642] }, power: [920, 580],
    sprites: { 'dial.gain': [2, 6, 54, 143], 'dial292.gain': [2, 6, 54, 143] }
  };
  for (const [value, angle] of [[0, -146], [5, 0], [10, 146]]) {
    const field = { kind: 'control', key: 'gain', name: 'Gain', min: 0, max: 10, step: .01, value };
    const html = equipmentPanel(amp, [field], {
      id: '88d927a0-e399-4a1d-ac68-0699eee85f02', equipmentSpritesUrl: '/art/sprites.webp'
    });
    assert.ok(html.includes('--angle:' + angle + 'deg'));
    assert.match(html, /viewBox="-55 -55 110 110"/);
    assert.match(html, /powerballDial\.webp/);
    assert.ok(html.includes('translate(-127.3 -138.2)'));
  }
});

test('partial lever sheets fall back to a visible selector', () => {
  const amp = {
    kind: 'amp', anchors: { mode: [500, 300] }, power: [0, 0],
    sprites: { 'lever.0.mode': [10, 10, 25, 30] }
  };
  const html = equipmentPanel(amp, [{ ...mode, key: 'mode' }], { equipmentSpritesUrl: '/art/sprites.webp' });
  assert.match(html, /role="slider"/);
  assert.doesNotMatch(html, /data-lever/);
});

test('shared controls use section indices even if DSP fields arrive in another order', () => {
  const frame = [15, 20, 35, 40];
  const amp = {
    kind: 'amp', anchors: { first: [200, 200], gate: [400, 200] }, power: [0, 0],
    sprites: { 'bind.0.1.2.1': frame, 'enable.3.2.2.3': frame, 'bind.0.9.9.1': frame }
  };
  const fields = ['second', 'gate', 'channel', 'first'].map(key =>
    ({ ...mode, key, value: 1, items: key === 'gate' ? ['Off', 'On'] : mode.items }));
  const panel = { sections: [{ controls: ['first', 'second'] }, { controls: ['channel', 'gate'] }] };
  const html = equipmentPanel(amp, fields, { equipmentSpritesUrl: '/art/sprites.webp', panel });
  assert.match(html, /data-parameter="second"/);
  assert.doesNotMatch(html, /data-parameter="first"/);
  assert.match(html, /data-parameter="gate"[^>]+disabled/);
});

test('the mode sprite keeps its counterclockwise scale and published label', () => {
  const amp = {
    kind: 'amp', anchors: { [mode.key]: [250, 500] }, power: [100, 100],
    sprites: { mode: [0, 0, 1000, 1000] }
  };
  const html = equipmentPanel(amp, [mode], { equipmentSpritesUrl: '/art/sprites.webp' });
  assert.match(html, /aria-valuenow="0" aria-valuetext="Four"/);
});

test('only a cabinet with both level controls renders a mixer and follows its active captures', () => {
  const keys=['mic.a','mic.b'];
  const cabinet={ kind:'cabinet', area:[0,0,1000,1000], profileKey:'cab.profile',
    micKeys:keys, profileMics:[[2,1],[2,3]] };
  const id=Object.keys(factoryCards).find(id=>factoryCards[id]==='hiwatt-cab');
  const mic=key=>({ kind:'choice',key,value:0,name:key,
    items:['From profile','Off','Dynamic 57','Studio Mic 1'] });
  const volume=(mic,value)=>({ kind:'control',key:mic+'.db',value,name:mic+' Level',
    min:-61,max:6,step:.1,unit:'dB' });
  const fields=[...keys.map(mic),volume(keys[0],-12.5),volume(keys[1],3)];
  const render=fields=>equipmentPanel(cabinet,fields,{id});
  assert.doesNotMatch(render(fields.slice(0,-1)),/class="mic-desk"/);
  const a=render(fields);
  assert.match(a,/class="mic-desk"[^>]+aria-label="Microphone levels"/);
  assert.equal((a.match(/class="mic-pick"/g)||[]).length,2);
  assert.match(a,/Microphone A · Dynamic 57/);
  assert.match(a,/data-parameter="mic.a.db"[^>]+aria-valuenow="-12.5"/);
  assert.match(a,/aria-disabled="true" data-parameter="mic.b.db"[^>]+aria-valuenow="-61"/);
  const b=render([...fields,{kind:'choice',key:'cab.profile',name:'Profile',items:['A','AB'],value:1}]);
  assert.match(b,/Microphone B · Studio Mic 1/);
  assert.match(b,/aria-disabled="false" data-parameter="mic.b.db"[^>]+aria-valuenow="3"/);
  assert.doesNotMatch(inspector({...slot,id,fields,panel:{equipment:cabinet}}),/mic\.[ab]\.db/);
});

test('Thunder Riff inherits the captured balance until a fader is explicitly changed', () => {
  const keys=['mic.a','mic.b'];
  const cabinet={kind:'cabinet',area:[0,0,1000,1000],profileKey:'cab.profile',
    micKeys:keys,profileMics:[[2,3],[2,3],[1,3]],profileMicDb10:[[-30,-90],[0,-2000],[-2010,-90]]};
  const id=Object.keys(factoryCards).find(id=>factoryCards[id]==='satch-green');
  function render(profile, a=0, bDb=-62) {
    return equipmentPanel(cabinet,[
      {kind:'choice',key:'cab.profile',value:profile,name:'Profile',items:['Clean','Thunder Riff','Single']},
      ...keys.flatMap((key,i)=>[
        {kind:'choice',key,name:key,value:i===0?a:0,items:['From profile','Off','Dynamic 57','Condenser 87']},
        {kind:'control',key:key+'.db',name:key+' Level',value:i===0?-62:bDb,min:-62,max:6,step:.1,unit:'dB'}
      ])
    ],{id});
  }
  assert.match(render(0),/data-parameter="mic.a.db"[^>]+aria-valuenow="-3"/);
  assert.match(render(0),/data-parameter="mic.b.db"[^>]+aria-valuenow="-9"/);
  assert.match(render(1),/data-parameter="mic.a.db"[^>]+aria-valuenow="0"/);
  assert.match(render(1),/aria-disabled="false" data-parameter="mic.b.db"[^>]+aria-valuenow="-61" aria-valuetext="−∞ dB"/);
  assert.match(render(1,1,-.7),/data-parameter="mic.b.db"[^>]+aria-valuenow="-0.7"/);
  assert.match(render(1,1,0),/data-parameter="mic.b.db"[^>]+aria-valuenow="0"/);
  assert.match(render(2,2),/data-parameter="mic.a.db"[^>]+aria-valuenow="0"/);
});

test('combos show microphone faders only on the speaker side and preserve silent levels', () => {
  const cabinet={ kind:'cabinet', area:[0,0,1000,1000], profileKey:'cab.profile',
    micKeys:['mic.a','mic.b'],profileMics:[[2,3]] };
  const equipment={kind:'combo',cabinet,cabinetCropTop:0,amp:{kind:'amp',anchors:{},power:[200,200]}};
  const fields=cabinet.micKeys.flatMap(key=>[
    {kind:'choice',key,name:key,value:0,items:['From profile','Off','Dynamic 57','Condenser 87']},
    {kind:'control',key:key+'.db',name:key+' Level',value:key==='mic.a'?-61:0,min:-61,max:6,step:.1,unit:'dB'}]);
  const render=speaker=>renderToStaticMarkup(createElement(EquipmentPanel,{
    tr:translator('ru'),speaker,equipment,generation:'1',
    slot:{...slot,fields,equipmentUrl:'test.webp',cabinetUrl:'cab.webp',panel:{equipment,sections:[]}}
  }));
  assert.doesNotMatch(render(false),/mic-desk/);
  const panel=render(true);
  assert.match(panel,/Громкость микрофонов/);
  assert.match(panel,/data-parameter="mic.a.db"[^>]+aria-valuetext="−∞ дБ"/);
  assert.match(panel,/data-parameter="mic.b.db"[^>]+aria-valuetext="0,0 дБ"/);
});

test('returning to a profile mic can recall its own take on a divided cabinet', () => {
  const sources = [
    { index:2, name:'Condenser 87', x:.23, y:.23 },
    { index:3, name:'Condenser 414', x:.78, y:.67 },
    { index:4, name:'Condenser 414', x:.22, y:.09 }
  ];
  const find = (active, recall) => chooserOptions(active, sources, {x:.26,y:.19}, undefined, tr, 3, recall)
    .find(item => item.label === 'Condenser 414');
  assert.equal(find(2, false).value, 4);
  assert.equal(find(2, true).value, 3);
  assert.equal(find(1, true).value, 3);
  assert.equal(find(4, true).value, 4);
  assert.ok(find(4, true).selected);
});

test('cabinet profiles support plain names and measured captures at package-defined keys', () => {
  const cabinet = {
    kind: 'cabinet', area: [0, 0, 1000, 1000], profileKey: 'configuration',
    micKeys: ['source.a', 'source.b'], profileMics: [[2, 2]]
  };
  const fields = cabinet.micKeys.map((key, index) => ({
    kind: 'choice', key, name: key, value: 0, items: ['Profile', 'Off', index ? 'Ribbon · X 0 Y 0 D 1' : 'Dynamic']
  }));
  const html = equipmentPanel(cabinet, fields);
  assert.match(html, /aria-label="source.a · Dynamic"/);
  assert.match(html, /aria-label="source.b · Ribbon"/);
  const coordinates = ['x', 'y'].map(axis => ({
    kind: 'control', key: 'source.a.' + axis, min: 0, max: 1, value: .4
  }));
  const placed = equipmentPanel(cabinet, [...fields, ...coordinates]);
  assert.match(placed, /data-mic="A"[^>]*data-movable="true"/);
  assert.match(placed, /data-mic="B"[^>]*data-movable="false"/);
  assert.match(html, /left:50%;top:50%/);
  const controls = inspector({ ...slot, fields, panel: { equipment: cabinet } });
  assert.match(controls, /value="0" selected="">From profile · Dynamic/);
  assert.match(controls, /value="1">Off/);
  assert.match(controls, /value="2">Dynamic/);
});

test('the centered inspector follows package order, skip absent keys and localize the actual dial value', () => {
  const fields = ['a', 'b', 'c', 'd', 'e'].map(key => ({
    kind: 'control', name: 'Knob ' + key, key, min: 0, max: 1, step: 0.0001, unit: '', value: 0.0002
  }));
  const panel = { sections: [{ title: { en: 'Panel' }, controls: ['d', 'absent', 'a', 'd', 'e'] }] };
  const device = { ...slot, fields, panel };
  const groups = parameterGroups(device, 'ru', translator('ru'));
  assert.deepEqual(groups.flatMap(group => group.entries.map(field => field.key)), ['d', 'a', 'e', 'b', 'c']);
  const html = renderToStaticMarkup(createElement(ModuleInspector, {
    slot: device, model: { language: 'ru', chain: [device], generation: '1' }, tr: translator('ru'), index: 0
  }));
  assert.match(html, /aria-valuetext="0,02 %"/);
  assert.match(html, /value="0,02"/);
  assert.doesNotMatch(html, /quick-controls|data-action="board-controls"|close-dialog/);
});
