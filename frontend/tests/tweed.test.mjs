import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const js = await build({
  stdin: {
    contents: ['bindings', 'catalog', 'hardware'].map(name =>
      'export * from "./modules/tweed/' + name + '"').join('\n'),
    resolveDir: fileURLToPath(new URL('../src/', import.meta.url))
  },
  bundle: true, write: false, format: 'esm', platform: 'node'
});
const { ids, initial, models, divisionsFor, mapping, asNative, asPanel } =
  await import('data:text/javascript;base64,' + Buffer.from(js.outputFiles[0].contents).toString('base64'));

const fixture = file => JSON.parse(readFileSync(
  new URL('../../collections/tweed-custom/modules/' + file + '.json', import.meta.url), 'utf8'));
const packages = fixture('index');
const defaults = fixture('defaults');

test('each Tweed panel resets to the factory controls and follows host bypass', () => {
  assert.equal(packages.length, 10);
  assert.equal(models.length, packages.length);
  assert.equal(new Set(Object.values(ids)).size, packages.length);
  for (const entry of packages) {
    const model = models.find(m => m.id === ids[entry.id]);
    assert.equal(model?.name, entry.name, entry.slug);
    const expected = defaults[entry.slug].controls;
    assert.deepEqual(initial[model.id], expected, model.id);
    const roles = mapping(model);
    // GE-7 quality is a processor option without a physical dial.
    assert.deepEqual([...roles.values()].sort(), Object.keys(expected).filter(k => k !== 'HighQuality').sort());
    const state = asPanel(model, roles, {}, false);
    const active = model.kind === 'amp' ? 'power' : 'enabled';
    assert.equal(state[active], true);
    assert.deepEqual(asPanel(model, roles, expected, true), { ...state, [active]: false });
    for (const [part, key] of roles)
      assert.equal(asNative(model.id, part, state[part]), expected[key], model.id + '/' + part);
  }
});

test('all tempo subdivisions and five digital delay modes survive a round trip', () => {
  const effects = models.filter(m => mapping(m).has('division'));
  assert.equal(effects.length, 5);
  for (const model of effects) {
    const roles = mapping(model);
    const notes = divisionsFor(model.id);
    const count = model.id === 'rack' ? 18 : 14;
    assert.deepEqual(notes.map(n => n.index).sort((a,b) => a-b), Array.from({length: count}, (_, i) => i));
    for (const [position, note] of notes.entries()) {
      const state = asPanel(model, roles, { BPMSync: 1, BPMMeter: note.index }, false);
      assert.equal(state.sync, true);
      assert.equal(state.division, position);
      assert.equal(asNative(model.id, 'division', position), note.index);
    }
    const quarter = notes.findIndex(n => n.text === '1/4');
    assert.equal(asNative(model.id, 'division', quarter), model.id === 'rack' ? 9 : 6);
  }
  const rack = effects.find(model => model.id === 'rack');
  for (const [position, mode] of [1,3,0,4,2].entries()) {
    assert.equal(asPanel(rack, mapping(rack), { Mode: mode }, false).mode, position);
    assert.equal(asNative(rack.id, 'mode', position), mode);
  }
});

test('Tweed cable positions recall the right jack, channel and bridge switch', () => {
  for (const model of models.filter(m => m.kind === 'amp')) {
    const roles = mapping(model);
    for (const input of [1,2]) {
      const native = input - Number(model.id === 'champ');
      assert.equal(asNative(model.id, 'input', input), native);
      assert.equal(asPanel(model, roles, {[roles.get('input')]: native}, false).input, input);
      if (model.id === 'champ') continue;
      for (const first of [true,false]) {
        const channel = Number(model.id === 'deluxe' ? !first : first);
        const state = asPanel(model, roles, { [roles.get('first')]: channel, [roles.get('input')]: input }, false);
        assert.equal(state.first, first);
        assert.equal(state.input, input);
        assert.equal(asNative(model.id, 'first', first), channel);
      }
    }
    assert.equal(roles.has('bridge'), ['deluxe','pro'].includes(model.id));
  }
});
