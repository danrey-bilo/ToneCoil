import assert from 'node:assert/strict';
import test from 'node:test';
import { build } from 'esbuild';
import { fileURLToPath } from 'node:url';

const bundle = await build({
  entryPoints: [fileURLToPath(new URL('../src/api/index.ts', import.meta.url))],
  bundle: true, format: 'esm', platform: 'node', write: false
});
const source = Buffer.from(bundle.outputFiles[0].contents).toString('base64');
const { editor, createEditor, apiVersion, empty } = await import('data:text/javascript;base64,' + source);

test('the web SDK needs no browser and subscribes before the first synchronous snapshot', () => {
  assert.equal(editor.available, false);
  const events = new Map(), commands = [], states = [], errors = [], peaks = [];
  const session = createEditor({
    listen(event, receive) {
      events.set(event, receive);
      return () => { assert.ok(events.delete(event)); };
    },
    command(payload) {
      commands.push(payload);
      if (payload.action === 'ready') {
        events.get('model')({ ...empty, library: [{ id: 'fx' }] });
        events.get('live')({ dsp: 4 });
      }
    }
  });
  const release = session.open({
    model: state => states.push(state),
    incompatible: version => errors.push(version),
    live: update => peaks.push(update.dsp)
  });
  assert.deepEqual(peaks, [4]);
  const { library, ...rest } = empty;
  events.get('model')({ ...rest, apiVersion: apiVersion + 1 });
  assert.deepEqual(errors, [apiVersion + 1]);
  assert.equal(states.length, 1);
  events.get('model')({ ...rest, dirty: true });
  assert.equal(states[1].library, states[0].library);
  assert.equal(states[1].library[0].id, 'fx');
  events.get('model')(empty);
  assert.deepEqual(states[2].library, []);
  session.send('picker', { value: true });
  assert.deepEqual(commands, [{ action: 'ready' }, { action: 'picker', value: true }]);
  release();
  release();
  assert.equal(events.size, 0);
});

test('a session listens only to model changes, live meters and preset navigation', () => {
  const events = new Map(), opened = [];
  const session = createEditor({
    listen(event, receive) {
      events.set(event, receive);
      return () => events.delete(event);
    },
    command(payload) {
      assert.deepEqual(payload, { action: 'ready' });
      events.get('opened')('Lead.tcpr');
    }
  });
  const close = session.open({
    model: assert.fail, incompatible: assert.fail, live: assert.fail, opened: name => opened.push(name)
  });
  assert.deepEqual([...events.keys()].sort(), ['live', 'model', 'opened', 'slotParameters']);
  assert.deepEqual(opened, ['Lead.tcpr']);
  close();
  assert.equal(events.size, 0);
});

test('parameter bursts retain one complete board and advance the live command version', () => {
  const events = new Map(), edits = [];
  const session = createEditor({
    listen(event, receive) {
      events.set(event, receive);
      return () => events.delete(event);
    },
    command() {}
  });
  const close = session.open({
    model: (live, board) => edits.push([live, board]), incompatible: assert.fail
  });
  const first = { ...empty, generation: '7', selected: '9', chain: [{ instance: '9', fields: [] }] };
  events.get('model')(first);
  const edit = count => events.get('slotParameters')({
    instance: '9', generation: '7', presetEdits: String(count), dirty: true,
    fields: [{ key: 'gain', value: count }]
  });
  edit(1);
  edit(2);
  edit(1);
  assert.equal(edits.length, 3);
  assert.equal(edits[0][0], edits[0][1]);
  assert.equal(edits[2][1], edits[0][0]);
  assert.equal(edits[2][0].presetEdits, '2');
  assert.equal(edits[2][0].chain[0].fields[0].value, 2);
  events.get('model')({ ...edits[2][0], language: 'de' });
  assert.equal(edits[3][0], edits[3][1]);
  assert.notEqual(edits[3][1], edits[2][1]);
  edit(3);
  assert.equal(edits[4][1].language, 'de');
  assert.equal(edits[4][1], edits[3][0]);
  close();
});
