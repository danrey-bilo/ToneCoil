import test from 'node:test';
import assert from 'node:assert/strict';
import { build } from 'esbuild';
import { fileURLToPath } from 'node:url';

const bundle = await build({
  entryPoints: [fileURLToPath(new URL('../src/shared/release.ts', import.meta.url))],
  bundle: true, format: 'esm', platform: 'node', write: false
});
const source = Buffer.from(bundle.outputFiles[0].contents).toString('base64');
const { checkRelease, newerVersion, automaticChecks, saveChecks } = await import('data:text/javascript;base64,' + source);
const stable = { tag_name: 'v0.10.0', draft: false, prerelease: false };

function environment(t, response) {
  const values = new Map();
  const saved = Object.getOwnPropertyDescriptor(globalThis, 'localStorage');
  Object.defineProperty(globalThis, 'localStorage', {
    configurable: true, value: {
      getItem: key => values.get(key),
      setItem: (key, value) => values.set(key, value)
    }
  });
  t.after(() => {
    if (saved) Object.defineProperty(globalThis, 'localStorage', saved);
    else delete globalThis.localStorage;
  });
  return t.mock.method(globalThis, 'fetch', response);
}

test('the release tag must identify a strictly newer stable version', () => {
  assert.equal(newerVersion('0.9.0', 'v0.10.0'), '0.10.0');
  assert.equal(newerVersion('0.9.0', '0.9.1'), '0.9.1');
  assert.equal(newerVersion('0.9.0', '1.0.0'), '1.0.0');
  for (const tag of ['v0.9.0', 'v0.8.99', 'v1.0.0-rc.1', 'v1.0', '2026', '1.2.3/extra', null, 2])
    assert.equal(newerVersion('0.9.0', tag), undefined);
  assert.equal(newerVersion('broken', 'v1.0.0'), undefined);
});

test('one anonymous check serves different instances and installed versions', async t => {
  const request = environment(t, async () => Response.json(stable));
  const { signal } = new AbortController();
  assert.equal(await checkRelease('0.9.0', signal), '0.10.0');
  assert.equal(await checkRelease('0.10.0', signal), undefined);
  assert.equal(await checkRelease('0.8.0', signal), '0.10.0');
  assert.equal(request.mock.callCount(), 1);
  const [url, options] = request.mock.calls[0].arguments;
  assert.equal(url, 'https://api.github.com/repos/danrey-bilo/ToneCoil/releases/latest');
  assert.equal(options.credentials, 'omit');
  assert.equal(options.redirect, 'error');
  assert.equal(options.referrerPolicy, 'no-referrer');
  assert.equal(options.signal, signal);
});

for (const [condition, respond] of [
  ['no public release', () => new Response(null, { status: 404 })],
  ['request limit', () => new Response(null, { status: 403 })],
  ['preview', () => Response.json({ ...stable, prerelease: true })],
  ['draft', () => Response.json({ ...stable, draft: true })],
  ['untrusted tag', () => Response.json({ ...stable, tag_name: 'https://example.org' })],
  ['invalid response', () => new Response('<html>')],
  ['offline', () => { throw new Error('offline'); }]
]) {
  test('no update prompt for ' + condition, async t => {
    const request = environment(t, respond);
    const { signal } = new AbortController();
    assert.equal(await checkRelease('0.9.0', signal), undefined);
    assert.equal(await checkRelease('0.9.0', signal), undefined);
    assert.equal(request.mock.callCount(), 1);
  });
}

test('the update preference is stored independently of the release cache', t => {
  environment(t, () => { throw new Error('unexpected network request'); });
  assert.equal(automaticChecks(), true);
  saveChecks(false);
  assert.equal(automaticChecks(), false);
  saveChecks(true);
  assert.equal(automaticChecks(), true);
});
