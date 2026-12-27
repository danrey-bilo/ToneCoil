import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const js = await build({
  stdin: {
    contents: [
      'export { sameControlState } from "./modules/hardware/controlState";',
      'export { createLiveFeed } from "./api/liveFeed";',
      'export { LitPart, atlasSource, optics, rasterEdge } from "./modules/hardware/lighting";',
      'export { observePixelDensity } from "./modules/hardware/pixelDensity";',
      'export { surfaceFile } from "./modules/hardware/SurfaceLayer";'
    ].join('\n'), resolveDir: fileURLToPath(new URL('../src/', import.meta.url))
  },
  define: { 'process.env.NODE_ENV': '"production"' },
  bundle: true, write: false, format: 'esm', platform: 'node'
});
const { sameControlState, createLiveFeed, LitPart, atlasSource, optics, surfaceFile, rasterEdge, observePixelDensity } = await import(
  'data:text/javascript;base64,' + Buffer.from(js.outputFiles[0].contents).toString('base64'));

test('live meters and CPU updates leave the pedalboard snapshot stable', () => {
  const feed = createLiveFeed();
  const calls = { status: 0, stats: 0, meters: 0 };
  const cleanups = Object.keys(calls).map(k => feed[k].subscribe(() => calls[k]++));
  const frame = {
    rate: 48000, dsp: 4, muted: false, silentTuning: false, tempo: 104, fault: 0,
    inputs: 1, outputs: 2, trimIn: 0, trimOut: -12, initialOutputDb: -12,
    clipIn: false, clipOut: false, peaks: [-72, -72, -72, -72]
  };
  feed.publish(frame);
  const old = feed.status.read();
  feed.publish({ ...frame, peaks: [...frame.peaks] });
  assert.deepEqual(calls, {status: 1, stats: 1, meters: 1});
  for (let n = 0; n < 120; n++)
    feed.publish({ ...frame, peaks: [-n/2, -72, -30, -30], dsp: n });
  assert.equal(feed.status.read(), old);
  assert.deepEqual(calls, {status: 1, stats: 121, meters: 121});
  feed.publish({ ...frame, fault: 4 });
  assert.equal(feed.status.read().fault, 4);
  feed.publish({ ...frame, clipOut: true });
  assert.equal(feed.status.read().clipOut, true);
  assert.equal(feed.meters.read().clipOut, true);
  for (const unsubscribe of cleanups) unsubscribe();
  const final = { ...calls };
  feed.publish({ ...frame, muted: true, dsp: 0, tempo: 110 });
  assert.deepEqual(calls, final);
  assert.equal(feed.status.read().tempo, 110);
  assert.equal(feed.stats.read().dsp, 0);
});

function index(name) {
  return JSON.parse(readFileSync(new URL('../src/modules/hardware/'+name+'.json',import.meta.url), 'utf8'));
}

test('every atlas reverts to its exact full-resolution master above its display size', () => {
  const cells = index('atlasSizes');
  const rows = index('rowSizes');
  const profiles = JSON.parse(readFileSync(new URL('../../hardware/renderer/finishes.json',import.meta.url),'utf8'));
  for (const [id,size] of Object.entries(cells)) {
    assert.ok(size >= 64 && size < profiles[id].side, id);
    const original = optics(id).file;
    assert.deepEqual(atlasSource(id,size), rows[id] ?? '/factory/hardware/display/'+id+'.webp');
    for (const edge of [size+.001, Infinity, NaN, 0]) assert.equal(atlasSource(id,edge), original, id);
    assert.equal(optics(id).columns,profiles[id].columns ?? 8);
    for(const displayed of [60, 110, 125, 185, 225, 264, 325, size/1.2, size/1.2+.1]){
      const target = rasterEdge(id,displayed);
      assert.ok(target >= displayed * 1.2 - 1e-8, id);
      assert.equal(target % 2,0,id);
      if (displayed * 1.2 > size) assert.equal(atlasSource(id,target),original,id);
    }
  }
  for (const id of Object.keys(profiles).filter(id=>!cells[id]))
    assert.deepEqual(atlasSource(id,64),rows[id] ?? optics(id).file,id);
  for (const [id,row] of Object.entries(rows)) {
    assert.equal(row.side, cells[id] ?? profiles[id].side, id);
    assert.equal(optics(id).columns,8,id);
  }
});

test('sparse hardware uses one master-resolution sheet without overlaps or missing edges', () => {
  const sheets = index('fittings');
  const overlap = (a,b,x,y) => a[x] < b[x]+b.w && b[x] < a[x]+a.w &&
    a[y] < b[y]+b.h && b[y] < a[y]+a.h;
  for (const [source, {width, height, columns, rows, parts}] of Object.entries(sheets)) {
    assert.ok(parts.length > 1 && parts.length <= 48, source);
    assert.ok(columns * rows * 3 < width * height, source);
    for (const [i, part] of parts.entries()) {
      const {x,y,w,h,u,v} = part;
      assert.ok([x,y,w,h,u,v].every(Number.isInteger), source);
      assert.ok(w > 0 && h > 0 && x >= 0 && y >= 0 && u >= 0 && v >= 0, source);
      assert.ok(x+w <= width && y+h <= height && u+w <= columns && v+h <= rows, source);
      for (const other of parts.slice(i+1)) {
        assert.equal(overlap(part,other,'x','y'), false, source+' source');
        assert.equal(overlap(part,other,'u','v'), false, source+' sheet');
      }
    }
  }
});

test('static layers never degrade the detail of a zoomed faceplate', () => {
  for (const [id,[width,height,w,h]] of Object.entries(index('surfaceSizes'))) {
    const original = '/factory/hardware/'+id+'.webp';
    const reduced = '/factory/hardware/display/'+id+'.webp';
    if (w && h) {
      const small = '/factory/hardware/display/'+id+'-small.webp';
      assert.equal(surfaceFile(original,w*.8,h*.8),small);
      assert.equal(surfaceFile(original,w*.8+.01,1),reduced);
      assert.equal(surfaceFile(original,1,h*.8+.01),reduced);
    }
    assert.equal(surfaceFile(original,width*.8,height*.8),reduced);
    assert.equal(surfaceFile(original,width*.8+.01,1),original);
    assert.equal(surfaceFile(original,1,height*.8+.01),original);
    assert.equal(surfaceFile(original,1,0),original);
    assert.equal(surfaceFile(original,NaN,1),original);
  }
  for (const url of ['/factory/hardware/stock/unknown.webp','/factory/hardware/stock/vh-frame.png','#grille'])
    assert.equal(surfaceFile(url,1,1),url);
});

test('four independent cones per cabinet and the anti-aliasing threshold of the Green weave', () => {
  const names = Object.keys(index('surfaceSizes')).filter(s=>s.startsWith('parts/'));
  assert.equal(names.length,16);
  for (const model of ['ceramic12','green12','fane12','mesa-v30']) {
    const group = names.filter(s=>s.startsWith('parts/'+model));
    assert.equal(group.length,4);
    for (const name of group) {
      const file = '/factory/hardware/'+name+'.webp';
      assert.equal(surfaceFile(file,330,330),'/factory/hardware/display/'+name+'.webp');
      assert.equal(surfaceFile(file,650,650),file);
    }
  }
  const master = '/factory/hardware/stock/sg-cloth.webp';
  assert.equal(surfaceFile(master,512.9,503),'/factory/hardware/stock/sg-cloth-small.webp');
  assert.equal(surfaceFile(master,513,503),'/factory/hardware/display/stock/sg-cloth.webp');
  assert.equal(surfaceFile(master,900,883),master);
});

test('one density subscription updates all surfaces once and leaves no timers after unmount', () => {
  const events = new Map(), frames = new Map(), queries = [];
  const listener = () => ({
    addEventListener(type, cb) { assert.ok(!events.has(type)); events.set(type,cb); },
    removeEventListener(type, cb) { assert.equal(events.get(type),cb); events.delete(type); }
  });
  const flush = () => {
    assert.equal(frames.size,1);
    const cb = frames.get(1);
    frames.clear();
    cb();
  };
  globalThis.window = {
    ...listener(), devicePixelRatio: 1,
    matchMedia: query => { queries.push(query); return listener(); },
    requestAnimationFrame: cb => { assert.equal(frames.size,0); frames.set(1,cb); return 1; },
    cancelAnimationFrame: id => frames.delete(id)
  };
  globalThis.document = { documentElement: listener() };
  try {
    let calls = 0;
    const stop = observePixelDensity(() => calls++);
    const stopOther = observePixelDensity(() => calls += 10);
    assert.deepEqual(queries,['(resolution: 1dppx)']);
    events.get('resize')();
    flush();
    assert.equal(calls,0);
    window.devicePixelRatio = 1.5;
    events.get('change')();
    events.get('resize')();
    events.get('focus')();
    flush();
    assert.equal(calls,11);
    assert.equal(queries.at(-1),'(resolution: 1.5dppx)');
    stopOther();
    window.devicePixelRatio = 2;
    events.get('pointerenter')();
    flush();
    assert.equal(calls,12);
    events.get('resize')();
    stop();
    assert.equal(events.size,0);
    assert.equal(frames.size,0);
  } finally {
    delete globalThis.window;
    delete globalThis.document;
  }
});

// Resolve decodes manually. No browser, timers or machine-specific rasterizer.
test('shared decodes survive zoom, failed images and quick reopen without retaining the whole catalog', async () => {
  const parent = { append(){}, closest(){ return null; }, dataset: {}, style: {} };
  const assets = [], timers = new Map(), draws = [], samples = [];
  let sequence = 0;
  const frame = () => Promise.resolve();
  const resize = (part,n) => part.resize({width:n, height:n});
  globalThis.window = {
    devicePixelRatio: 1,
    setTimeout: f => { timers.set(++sequence,f); return sequence; },
    clearTimeout: id => timers.delete(id)
  };
  globalThis.document = {
    createElement() {
      return {
        dataset: {}, setAttribute(){}, addEventListener(){}, removeEventListener(){}, remove(){},
        getContext: () => ({clearRect(){},drawImage(image,x,y){draws.push(image.src);samples.push([x,y]);}})
      };
    }
  };
  globalThis.Image = class {
    decode() {
      assets.push(this);
      return new Promise((ok,fail) => {
        this.fail = fail;
        this.finish = (width=1024,height=width) => {
          this.complete=true;
          this.naturalHeight=height;
          this.naturalWidth=width;
          ok();
        };
      });
    }
  };
  globalThis.cancelAnimationFrame = () => {};
  const create = id => { const part = new LitPart(parent,id); part.set(.5); return part; };
  const purge = () => { for (const f of [...timers.values()]) f(); timers.clear(); };
  try {
    const a=create('crown'), b=create('crown');
    resize(a,64); resize(b,64);
    assert.equal(assets.length,1);
    assets[0].finish();
    await frame();
    assert.equal(draws.length,2);
    resize(a,64);
    assert.equal(draws.length,2);
    a.dispose(); b.dispose();
    assert.equal(timers.size,1);
    const c=create('crown');
    resize(c,64);
    assert.equal(timers.size,0);
    assert.equal(assets.length,1);
    await frame();
    assert.equal(c.canvas.dataset.painted,'true');
    c.dispose();
    purge();
    const d=create('crown');
    resize(d,64); resize(d,320); resize(d,64);
    assert.equal(assets.length,4);
    // An obsolete request for the same URL fails after returning from zoom.
    assets[1].fail();
    assets[2].finish(2048);
    assets[3].finish();
    await frame();
    assert.equal(assets.length,4);
    assert.equal(d.canvas.dataset.painted,'true');
    assert.equal(d.canvas.dataset.failed,undefined);
    d.dispose();
    purge();
    const e=create('crown');
    resize(e,64);
    assets.at(-1).fail();
    await frame();
    assert.equal(assets.at(-1).src,optics('crown').file);
    assets.at(-1).finish(2048);
    await frame();
    assert.equal(e.canvas.dataset.painted,'true');
    e.dispose();
    const f=create('rail');
    resize(f,320);
    assets.at(-1).finish(2048);
    await frame();
    f.dispose();
    assert.equal(timers.size,1, 'Two inactive 16 MiB atlases exceed the 24 MiB cache');
    const g=create('rail');
    resize(g,64);
    g.dispose();
    const n=draws.length;
    assets.at(-1).finish();
    await frame();
    assert.equal(draws.length,n);
    const small=create('precision'), large=create('precision');
    const before=assets.length;
    LitPart.resizeGroup([[small,{width:120,height:120}],[large,{width:320,height:320}]]);
    assert.equal(assets.length,before+1);
    assert.equal(assets.at(-1).src,optics('precision').file);
    assets.at(-1).finish(3072);
    await frame();
    assert.equal(small.canvas.dataset.painted,'true');
    assert.equal(large.canvas.dataset.painted,'true');
    assert.ok(small.canvas.width < large.canvas.width);
    small.dispose(); large.dispose();
    purge();

    // At the 15/16 boundary, the two light samples occupy different rows.
    // The full-resolution sheet must not be used until zoom requires it.
    const rows = new LitPart(parent,'compact-grip');
    const start = assets.length;
    rows.set(15.25 / 64);
    resize(rows,64);
    assert.deepEqual(assets.slice(start).map(a => a.src.split('/').pop()),
      ['compact-grip-1.webp', 'compact-grip-2.webp']);
    const cell = index('rowSizes')['compact-grip'].side;
    assets[start+1].finish(cell*8,cell);
    await frame();
    assert.equal(rows.canvas.dataset.painted,undefined);
    assets[start].finish(cell*8,cell);
    await frame();
    assert.equal(rows.canvas.dataset.painted,'true');
    assert.deepEqual(draws.slice(-2), assets.slice(start).map(a=>a.src));
    assert.deepEqual(samples.slice(-2),[[7*cell,0],[0,0]]);
    rows.set(27.5/64,0);
    assert.equal(assets.length,start+8);
    resize(rows,370);
    const master = assets.at(-1);
    assert.equal(master.src,optics('compact-grip').file);
    assets[start+2].fail();
    master.finish(8*320);
    await frame();
    assert.equal(assets.length,start+9);
    assert.equal(draws.at(-1),master.src);
    assert.equal(rows.canvas.dataset.failed,undefined);
    rows.dispose();
    purge();

    const faulty = create('octave-bar');
    resize(faulty,64);
    assert.match(assets.at(-2).src,/octave-bar-4\.webp$/);
    assert.match(assets.at(-1).src,/octave-bar-3\.webp$/);
    assets.at(-2).finish(64,64);
    await frame();
    assert.equal(assets.at(-1).src,optics('octave-bar').file);
    assets.at(-1).finish(8*352);
    await frame();
    assert.equal(faulty.canvas.dataset.painted,'true');
    faulty.dispose();
    purge();

    // Parent dimensions are ready before the first observer entry. Use
    // one shared image even if a matching view went away in the same task.
    const count = assets.length;
    const gone = create('rail'), first = create('crown'), second = create('crown');
    for (const item of [gone, first, second]) {
      item.canvas.offsetWidth = item.canvas.offsetHeight = 96;
    }
    gone.dispose();
    await frame();
    assert.equal(assets.length, count+1);
    assets.at(-1).finish();
    await frame();
    assert.equal(gone.canvas.dataset.painted,undefined);
    assert.equal(first.canvas.dataset.painted,'true');
    assert.equal(second.canvas.dataset.painted,'true');
    const beforeObserver = draws.length;
    resize(first,96);
    resize(second,96);
    assert.equal(draws.length,beforeObserver);
    first.dispose(); second.dispose();
  } finally {
    purge();
    for (const name of ['Image','window','document','cancelAnimationFrame']) delete globalThis[name];
  }
});

test('hardware reuses unchanged fields but notices rebindings, labels and limits', () => {
  const knob = {
    kind: 'control', key: 'gain', name: 'Gain', value: 1, items: ['Low', 'High'],
    min: 0, max: 1, step: 1, unit: ''
  };
  const page = { kind: 'choice', key: 'channel', name: 'Channel', value: 0,
    items: ['Clean', 'Crunch'], captureItems: ['ch1', 'ch2'] };
  for (const field of [knob, page]) {
    assert.ok(sameControlState(field, structuredClone(field)));
    assert.ok(!sameControlState(undefined, field));
    assert.ok(!sameControlState(field, undefined));
    for (const change of [{name: 'Kanal'}, {key: 'bridge'}, {value: 2},
      {items: ['On']}, {items: field.items.slice().reverse()}])
      assert.ok(!sameControlState(field, { ...field, ...change }));
  }
  for (const change of [{step: .1}, {min: -1}, {max: 2}, {unit: 'dB'}, {items: undefined}])
    assert.ok(!sameControlState(knob, { ...knob, ...change }));
  assert.ok(!sameControlState(knob, { ...knob, kind: 'choice' }));
  assert.ok(!sameControlState(page, { ...page, captureItems: ['ch1', 'ch3'] }));
  assert.ok(!sameControlState(page, { ...page, captureItems: undefined }));
  assert.ok(sameControlState(undefined, undefined));
});
