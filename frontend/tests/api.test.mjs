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
