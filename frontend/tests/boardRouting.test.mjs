import assert from 'node:assert/strict';
import test from 'node:test';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

async function load(path) {
  const bundle = await build({
    entryPoints: [fileURLToPath(new URL(path, import.meta.url))],
    bundle: true,
    format: 'esm',
    platform: 'node',
    write: false
  });
  const source = Buffer.from(bundle.outputFiles[0].contents).toString('base64');
  return import('data:text/javascript;base64,' + source);
}

const { cableId, connectionAllowed, indexCables, traceCables } = await load('../src/board/routing.ts');
const { arrange, cardInset, cardStopsDash, contactDash, deviceSize, makeRoom, defaultTileSize } = await load('../src/board/boardLayout.ts');
const { tileFaces } = await load('../src/board/tiles.ts');
const { nearestCable, insertion, relocate, deletion, deviceTarget } = await load('../src/board/dropTarget.ts');
const { boardLimits, constrain, initialView, magnify, reveal, zoomSetting } = await load('../src/board/viewport.ts');

test('NAM and IR keep their 2:3 footprint, accessible size and caption space at all zoom levels', () => {
  for (const format of ['nam', 'ir']) {
    const pedal = { id: 'local-' + format + '-' + 'a'.repeat(64), instance: '1' };
    const cables = [cable('in', '1'), cable('1', 'out')];
    const layout = arrange([pedal], cables, indexCables(cables), 116);
    const box = layout.boxes.get('1');
    const { width, height, y } = box;
    assert.deepEqual({ width, height }, { width: 70, height: 105 });
    assert.equal(layout.height, defaultTileSize);
    assert.deepEqual(deviceSize(pedal, 116), { width, height });
    assert.ok(layout.bottom >= y + height + 46);
    for (const zoom of [.9, 1, 1.8]) {
      assert.ok(width * zoom >= 44 && height * zoom >= 44);
      const size = { width: 700, height: 326 };
      const view = constrain(reveal({ x: 0, y: 500, zoom }, size, box), boardLimits(layout, size, zoom));
      assert.ok(view.y + (y + height + 46) * zoom <= size.height);
      const short = { ...size, height: height * zoom + 48 };
      const top = reveal({ x: 0, y: 500, zoom }, short, box).y + y * zoom;
      assert.ok(top >= 0 && top + height * zoom <= short.height);
    }
  }
  assert.deepEqual(deviceSize({ id: 'vendor-ir', family: 'Impulse' }, 116), { width: 116, height: 116 });
});

test('NAM and IR previews keep stereo, L and R targets and leave space for a two-line caption', () => {
  const cables = [
    { ...cable('in', 's'), lane: 0 },
    { ...cable('s', 'out'), lane: 1 },
    { ...cable('s', 'out', 1, 1), lane: 2 }
  ];
  const layout = arrange([{ instance: 's', conversion: 'split' }], cables, indexCables(cables), defaultTileSize);
  const [pair] = layout.pairs.values();
  const x = (pair.left + pair.right) / 2;
  for (const format of ['nam', 'ir']) {
    const pedal = { id: 'local-' + format + '-test' };
    const stereo = deviceTarget(layout, x, pair.trackY, pedal);
    assert.equal(stereo.both, true);
    const both = makeRoom(layout, cableId(stereo.cable), pedal, true);
    assert.equal(both.y, pair.trackY);
    assert.deepEqual(both.size, { width: 70, height: 105 });
    for (const key of pair.wires) {
      const line = layout.routes.get(key);
      const target = deviceTarget(layout, x, line.trackY, pedal);
      assert.equal(target.cable, line.cable);
      assert.equal(target.both, false);
      const preview = makeRoom(layout, key, pedal);
      const other = layout.routes.get(pair.wires.find(id => id !== key));
      assert.deepEqual(preview.size, both.size);
      assert.ok(Math.abs(preview.y - other.trackY) - preview.size.height / 2 > 46);
      assert.deepEqual(deviceTarget(layout, x, line.trackY, pedal), target);
    }
  }
});

test('stored pedalboard zoom uses bounded ten-percent steps and a safe default', () => {
  for (const raw of [0, -1, NaN, Infinity]) assert.equal(zoomSetting(raw), 1);
  assert.equal(zoomSetting(.5), .9);
  assert.equal(zoomSetting(2), 1.8);
  assert.equal(zoomSetting(1.1 + .1), 1.2);
  assert.equal(zoomSetting(1.86), 1.8);
});

function cable(from, to, outlet = 0, inlet = 0) {
  return { from, outlet, to, inlet };
}

test('tile labels respect publisher metadata, collisions and repeated instances', () => {
  const chain = [
    { name: 'North Fold', collection: 'North', iconUrl: 'fold.png', photoUrl: 'large.jpg' },
    { name: 'South Fold', collection: 'South' },
    { name: 'South Delay', collection: 'South' },
    { name: 'South Delay', collection: 'South' },
    { name: 'Northern Sky', collection: 'North' },
    { name: 'North Echo' }
  ];
  const faces = tileFaces(chain);
  assert.deepEqual(faces.map(face => face.label), ['North Fold', 'South Fold', 'Delay', 'Delay', 'Northern Sky', 'North Echo']);
  assert.deepEqual(faces.map(face => face.name), chain.map(slot => slot.name));
  assert.deepEqual(faces.map(face => face.ordinal), [undefined, undefined, 1, 2, undefined, undefined]);
  assert.equal(faces[0].art, 'fold.png');
  assert.equal(faces[0].photoUrl, undefined);
});

test('replacing a cable frees its fan-out slot', () => {
  const index = indexCables(['a', 'b', 'c', 'd'].map(to => cable('in', to)));
  assert.equal(connectionAllowed(index, 'in', 0, 'd', 0), true);
  assert.equal(connectionAllowed(index, 'in', 0, 'e', 0), false);
  assert.equal(connectionAllowed(index, 'in', 1, 'e', 0), true);
});

test('connections cannot close a cycle or reverse a terminal', () => {
  const index = indexCables([cable('in', 'a'), cable('a', 'b'), cable('b', 'out')]);
  assert.equal(connectionAllowed(index, 'b', 0, 'a', 0), false);
  assert.equal(connectionAllowed(index, 'a', 0, 'a', 0), false);
  assert.equal(connectionAllowed(index, 'out', 0, 'b', 0), false);
  assert.equal(connectionAllowed(index, 'a', 0, 'in', 0), false);
  assert.equal(connectionAllowed(index, 'in', 0, 'b', 0), true);
});

test('highlighting a branch does not follow its siblings', () => {
  const paths = [
    cable('in', 'split'), cable('split', 'a'), cable('split', 'b', 1),
    cable('a', 'mix'), cable('b', 'mix', 0, 1), cable('mix', 'out')
  ];
  const index = indexCables(paths);
  assert.deepEqual(traceCables(index, 'a'), new Set([0, 1, 3, 5].map(i => cableId(paths[i]))));
  assert.deepEqual(index.incoming.get('mix'), [paths[3], paths[4]]);
});

test('four split outputs remain distinct without permanent insertion tiles', () => {
  const slots = [{ instance: 'split', kind: 'split', width: 4 }, { instance: 'mix', kind: 'mix', width: 4 }];
  const direct = Array.from({ length: 4 }, (_, i) => cable('split', 'mix', i, i));
  const links = [cable('in', 'split'), ...direct, cable('mix', 'out')];

  for (const width of [80, 88, 116]) {
    const layout = arrange(slots, links, indexCables(links), width);
    const routes = direct.map(link => layout.routes.get(cableId(link)));
    assert.deepEqual(routes.map(route => route.branch), [0, 1, 2, 3]);
    assert.deepEqual(routes.map(route => route.trackY), [0, 1, 2, 3].map(row => row * layout.stepY));
    for (const route of routes) {
      const gap = makeRoom(layout, cableId(route.cable));
      assert.ok(gap.offsets.get('split') < 0 && gap.offsets.get('mix') > 0);
      assert.equal(layout.boxes.size, slots.length + 2);
    }
  }
});

test('disconnected modules leave the main signal row free', () => {
  const slots = [{ instance: '12' }, { instance: '3' }];
  const links = [cable('in', 'out')];
  const layout = arrange(slots, links, indexCables(links), 88);
  const row = id => (layout.boxes.get(id).y + layout.height / 2) / layout.stepY;
  assert.equal(row('3'), 1);
  assert.equal(row('12'), 2);
  assert.equal(layout.rowCount, 3);
  assert.equal(layout.routes.get(cableId(links[0])).trackY, 0);
});

test('nested splitters share their first child row and reserve open paths', () => {
  const slots = [{ instance: '1', kind: 'split', width: 2 }, { instance: '2', kind: 'split', width: 3 }];
  const links = [cable('in', '1'), cable('1', '2'), cable('1', 'out', 1)];
  const layout = arrange(slots, links, indexCables(links), 80);
  assert.equal(layout.rowCount, 4);
  assert.deepEqual(links.map(link => layout.routes.get(cableId(link)).trackY), [0, 0, 3 * layout.stepY]);
});

test('a long chain scrolls to the last output and back without shrinking the tiles', () => {
  const size = { width: 1920, height: 900 };
  for (const n of [12, 32, 256]) {
    const slots = Array.from({ length: n }, (_, i) => ({ instance: String(i + 1) }));
    const ids = ['in', ...slots.map(s => s.instance), 'out'];
    const links = ids.slice(1).map((id, i) => cable(ids[i], id));
    const layout = arrange(slots, links, indexCables(links), defaultTileSize);
    const limits = boardLimits(layout, size, 1);
    assert.ok(limits.x.min < limits.x.max);
    assert.equal(layout.boxes.get('1').width, defaultTileSize);
    let view = initialView;
    for (const id of ['out', String(n), '1', 'in']) {
      const box = layout.boxes.get(id);
      view = constrain(reveal(view, size, box), limits);
      assert.ok(view.x + box.x >= 0 && view.x + box.x + box.width <= size.width);
      assert.equal(view.zoom, 1);
    }
    const enlarged = magnify(view, size, 1.5);
    assert.equal(enlarged.zoom, 1.5);
    const reset = magnify(enlarged, size, 1);
    assert.ok(Math.abs(reset.x - view.x) < 1e-8 && Math.abs(reset.y - view.y) < 1e-8);
  }
});

test('each empty split lane is reachable and vertical turns select the correct socket', () => {
  const slots = [{ instance: 's', kind: 'split', width: 4 }, { instance: 'm', kind: 'mix', width: 4 }];
  const direct = Array.from({ length: 4 }, (_, i) => cable('s', 'm', i, i));
  const links = [cable('in', 's'), ...direct, cable('m', 'out')];
  for (const width of [80, 88, 116]) {
    const layout = arrange(slots, links, indexCables(links), width);
    const size = { width: 720, height: 204 };
    const limits = boardLimits(layout, size, 1);
    for (const link of direct) {
      const { trackY, left, right, sourceY, targetY, turn } = layout.routes.get(cableId(link));
      assert.ok(limits.y.min + trackY + layout.height / 2 <= size.height);
      assert.equal(nearestCable(layout.routes, (left + right) / 2, trackY, false), link);
      assert.equal(nearestCable(layout.routes, left, sourceY, false), link);
      assert.equal(nearestCable(layout.routes, right, targetY, false), link);
      if (link.outlet > 0) {
        assert.equal(nearestCable(layout.routes, left + turn, 110, false), link);
        assert.equal(nearestCable(layout.routes, right - turn, 110, false), link);
      }
    }
  }
});

test('the preview opens a full slot without moving the logical drop target', () => {
  const links = [cable('in', 'a'), cable('a', 'b'), cable('b', 'out')];
  for (const width of [80, 88, 116]) {
    const layout = arrange([{ instance: 'a' }, { instance: 'b' }], links, indexCables(links), width);
    const original = structuredClone(layout);
    const gap = makeRoom(layout, cableId(links[1]));
    const a = layout.boxes.get('a'), b = layout.boxes.get('b');
    assert.equal(a.x + gap.offsets.get('a') + width / 2, gap.middle - layout.stepX);
    assert.equal(b.x + gap.offsets.get('b') + width / 2, gap.middle + layout.stepX);
    assert.equal(gap.offsets.get('in'), gap.offsets.get('a'));
    assert.equal(gap.offsets.get('out'), gap.offsets.get('b'));
    assert.equal(nearestCable(layout.routes, gap.middle, 0, false), links[1]);
    assert.deepEqual(layout, original);
    assert.equal(makeRoom(layout, 'removed'), null);
  }
});

test('a preview on a long parallel path leaves the block above it in place', () => {
  const chain = [{ instance: 's', kind: 'split' }, { instance: 'a' }, { instance: 'm', kind: 'mix' }];
  const link = cable('s', 'm', 1, 1);
  const links = [cable('in', 's'), cable('s', 'a'), cable('a', 'm'), link, cable('m', 'out')];
  const layout = arrange(chain, links, indexCables(links), 88);
  const gap = makeRoom(layout, cableId(link));
  assert.equal(gap.offsets.get('a'), 0);
  assert.equal(nearestCable(layout.routes, gap.middle, layout.stepY, false), link);
});

const version = { generation: '7', presetEdits: '13' };
const model = { ...version, patched: false, library: [{ id: 'vendor' }], cables: [cable('in', '1'), cable('1', 'out')] };

test('a drop on an empty canvas or serial cable uses the existing insertion command', () => {
  const direct = cable('in', 'out');
  const layout = arrange([], [direct], indexCables([direct]), 88);
  assert.equal(nearestCable(layout.routes, 405, 120, true), direct);
  assert.equal(nearestCable(layout.routes, 405, 120, false), undefined);
  for (const link of model.cables) {
    const before = link.to === 'out' ? '0' : link.to;
    assert.deepEqual(insertion(model, 'vendor', version, link),
      { action: 'add', payload: { value: 'vendor', lane: 0, before, ...version } });
  }
});

test('a dragged module keeps its channel on a serial cable', () => {
  for (const lane of [1, 2]) {
    const command = insertion(model, 'vendor', version, model.cables[0], lane);
    assert.deepEqual(command, { action: 'add', payload: { value: 'vendor', lane, before: '1', ...version } });
  }
});

test('a patched drop preserves both ports and never falls back to append', () => {
  const link = cable('2', '4', 3, 2);
  const patch = { ...model, patched: true, cables: [link] };
  assert.deepEqual(insertion(patch, 'vendor', version, link), {
    action: 'wiring', payload: { kind: 'insert', to: '4', inlet: 2, previous: '2', previousPort: 3, value: 'vendor', ...version }
  });
  for (const changed of [{ generation: '9' }, { presetEdits: '14' }, { library: [] }, { cables: [cable('2', '4', 0, 2)] }])
    assert.equal(insertion({ ...patch, ...changed }, 'vendor', version, link), null);
});

test('Mark III card joins both lines on the board and in drag preview without moving the slot', () => {
  const tile = { width: 214, height: 160 };
  const amp = { id: '4af9d89a-c06b-4c8f-b137-af72bc58fded', instance: 'a', iconUrl: 'mark.webp', tile };
  const links = [cable('in', 'a'), cable('a', 'out')];
  const layout = arrange([amp], links, indexCables(links), 88);
  assert.deepEqual(deviceSize(amp, 88), tile);
  const gap = makeRoom(layout, cableId(links[0]), amp);
  const overlap = cardInset(amp, gap.size);
  assert.ok(overlap >= 33 && overlap < 40);
  assert.equal(layout.routes.get(cableId(links[0])).targetInset, overlap);
  assert.equal(layout.routes.get(cableId(links[1])).sourceInset, overlap);
  assert.equal(cardInset({ ...amp, id: 'other' }, tile), tile.width / 16);
  assert.equal(cardInset({ ...amp, id: 'constructor' }, tile), tile.width / 16);
  assert.equal(cardInset({ ...amp, iconUrl: undefined }, tile), 0);
  assert.equal(cardInset({ ...amp, tile: undefined }, tile), 0);
});

test('Peavey seats the first ten-pixel dash across the outgoing corner in both board and preview',()=>{
  const tile={width:242,height:91};
  const amp={id:'1e170e52-9ff7-40ff-995f-fab2cdef7cf5',instance:'p',iconUrl:'peavey.webp',tile};
  const cables=['in','p'].flatMap(from=>[0,1].map(n=>({
    ...cable(from,from==='in'?'p':'out',n,n),lane:n+1
  })));
  const layout=arrange([amp],cables,indexCables(cables),88);
  assert.deepEqual(cables.map(c=>layout.routes.get(cableId(c)).dashLanding),[false,true,false,false]);
  const size=makeRoom(layout,cableId(cables[0]),amp).size;
  const overlap=cardInset(amp,size);
  const padding=(size.width-600*size.height/227)/2;
  const beyond=overlap-padding-6*size.height/227;
  assert.ok(Math.abs(beyond-6)<.00001);
  assert.ok(overlap<10);
  assert.equal(layout.routes.get(cableId(cables[1])).targetInset,overlap);
  assert.equal(layout.routes.get(cableId(cables[3])).sourceInset,overlap);
});

test('Satch Green terminates the right dash under the visible edge in a slot and during insertion', () => {
  const tile = { width: 156, height: 156 };
  const cab = { id: '731c81dc-7cb5-5ce6-b218-34595969adc7', instance: 'g', iconUrl: 'cab.webp', tile };
  const cables = ['in', 'g'].flatMap(from => [0, 1].map(n => ({
    ...cable(from, from === 'in' ? 'g' : 'out', n, n), lane: n + 1
  })));
  const layout = arrange([cab], cables, indexCables(cables), 88);
  assert.deepEqual(cables.map(c => layout.routes.get(cableId(c)).dashLanding), [false, true, false, false]);
  assert.equal(cardStopsDash(cab), true);
  assert.equal(cardStopsDash({ ...cab, iconUrl: undefined }), false);
  assert.equal(cardStopsDash({ ...cab, tile: undefined }), false);
  assert.equal(cardStopsDash({ ...cab, id: 'constructor' }), false);
  assert.equal(contactDash(30, 42), ' M 20 42 H 30');
  assert.equal(cardInset(cab, tile), tile.width * 18 / 502 + 6);
});

test('sizing and insertion space follow the package only with a complete icon and tile', () => {
  const tile = { width: 216, height: 162 };
  const amp = { instance: 'a', iconUrl: 'device.png', tile };
  for (const effect of [{ tile }, { iconUrl: 'icon.png' }, ...[0, 47, 384.5, 385, NaN].map(width =>
    ({ ...amp, tile: { ...tile, width } }))])
    assert.deepEqual(deviceSize(effect, 88), { width: 88, height: 88 });
  assert.deepEqual(deviceSize(amp, 88), tile);
  const links = [cable('in', 'a'), cable('a', 'b'), cable('b', 'out')];
  const layout = arrange([amp, { instance: 'b' }], links, indexCables(links), 88);
  const a = layout.boxes.get('a'), b = layout.boxes.get('b');
  const input = layout.routes.get(cableId(links[0]));
  const middle = layout.routes.get(cableId(links[1]));
  assert.equal(input.sourceInset, layout.boxes.get('in').width / 2);
  assert.ok(input.targetInset > 0 && input.targetInset === middle.sourceInset);
  assert.equal(middle.targetInset, 0);
  assert.equal(a.width, tile.width);
  assert.equal(a.y, -tile.height / 2);
  assert.equal(b.x - a.x - a.width, layout.spacing);
  const gap = makeRoom(layout, cableId(links[1]), amp);
  assert.deepEqual(gap.size, tile);
  assert.equal(gap.middle - tile.width / 2 - (a.x + a.width + gap.offsets.get('a')), layout.spacing);
  assert.equal(b.x + gap.offsets.get('b') - (gap.middle + tile.width / 2), layout.spacing);
});

test('moving an instance keeps cable ports, rejects stale destinations and distinguishes router removal', () => {
  const source = { instance: '2' };
  const slot = { ...model, chain: [source, { instance: '1' }] };
  const destination = slot.cables[1];
  assert.deepEqual(relocate(slot, '2', version, destination), {
    action: 'move', payload: { instance: '2', before: '0', ...version }
  });
  const link = cable('s', 'm', 1, 1);
  const patch = { ...slot, patched: true, cables: [link, cable('2', 'm')] };
  assert.deepEqual(relocate(patch, '2', version, link), {
    action: 'wiring', payload: { kind: 'move', instance: '2', previous: 's', previousPort: 1,
      to: 'm', inlet: 1, ...version }
  });
  for (const change of [{ generation: '8' }, { presetEdits: '14' }, { cables: [] }, { chain: [] },
    { chain: [{ ...source, kind: 'mix' }] }]) assert.equal(relocate({ ...patch, ...change }, '2', version, link), null);
  assert.equal(relocate(patch, '2', version, patch.cables[1]), null);
  assert.deepEqual(deletion(source, version), { action: 'remove', payload: { instance: '2', ...version } });
  assert.deepEqual(deletion({ instance: 's', kind: 'split' }, version), {
    action: 'wiring', payload: { kind: 'remove', to: 'out', instance: 's', ...version }
  });
});

test('a stereo amp and cabinet fit at 1280px with usable stereo and individual cable targets', () => {
  const slots = [{ instance: 'split', conversion: 'split' },
    { instance: 'amp', iconUrl: 'amp.png', tile: { width: 260, height: 116 } },
    { instance: 'cab', iconUrl: 'cab.png', tile: { width: 164, height: 164 } }];
  const links = [{ ...cable('in', 'split'), lane: 0 }];
  for (const [from, to] of [['split', 'amp'], ['amp', 'cab'], ['cab', 'out']]) {
    links.push({ ...cable(from, to), lane: 1 }, { ...cable(from, to, 1, 1), lane: 2 });
  }
  const layout = arrange(slots, links, indexCables(links), defaultTileSize);
  const { x } = boardLimits(layout, { width: 1280, height: 500 }, 1);
  assert.equal(x.min, x.max);
  assert.equal(layout.boxes.get('amp').width, 260);
  assert.equal(layout.pairs.size, 3);
  assert.ok(layout.spacing >= 60 && layout.spacing <= 84);
  for (const pair of layout.pairs.values()) {
    const middle = (pair.left + pair.right) / 2;
    assert.ok(deviceTarget(layout, middle, pair.trackY, {}).both);
    for (const key of pair.wires) {
      const line = layout.routes.get(key);
      assert.equal(line.sourceY, line.targetY, 'parallel runs join equipment at the same height');
      assert.equal(line.sourceY, line.trackY, 'no excursions between stereo devices');
      assert.ok(Math.abs(line.trackY - pair.trackY) >= 24);
      assert.ok(line.right - line.left - 2 * line.turn >= 44);
      for (const x of [line.left + 2, middle, line.right - 2]) {
        assert.equal(deviceTarget(layout, x, pair.trackY, {}).both, true);
        assert.equal(deviceTarget(layout, x, line.trackY, {}).cable.lane, line.cable.lane);
      }
      const target = deviceTarget(layout, middle, line.trackY, {});
      assert.equal(target.cable, line.cable);
      assert.equal(target.both, false);
      const gap = makeRoom(layout, key, slots[2]);
      const opposite = layout.routes.get(pair.wires.find(id => id !== key));
      const space = Math.abs(gap.y - opposite.trackY) - gap.size.height / 2;
      assert.ok(space > 46 && .9 * space > 36, 'caption and channel badge clear the opposite cable at minimum zoom');
    }
  }
});

test('a separate side pedal only spreads the cables around that pedal', () => {
  const slots = ['split', 'amp', 'pedal', 'cab', 'sum'].map(instance => ({ instance }));
  const links = [
    { ...cable('in', 'split'), lane: 0 },
    { ...cable('split', 'amp'), lane: 1 }, { ...cable('split', 'amp', 1, 1), lane: 2 },
    { ...cable('amp', 'pedal'), lane: 1 }, { ...cable('pedal', 'cab'), lane: 1 },
    { ...cable('amp', 'cab', 1, 1), lane: 2 },
    { ...cable('cab', 'sum'), lane: 1 }, { ...cable('cab', 'sum', 1, 1), lane: 2 },
    { ...cable('sum', 'out'), lane: 0 }
  ];
  const layout = arrange(slots, links, indexCables(links), defaultTileSize);
  const routes = links.map(link => layout.routes.get(cableId(link)));
  for (const i of [1, 2, 5, 6, 7]) {
    assert.equal(routes[i].trackY, routes[i].sourceY);
    assert.equal(routes[i].targetY, routes[i].sourceY);
  }
  const pedal = layout.boxes.get('pedal');
  assert.ok(routes[5].trackY > pedal.y + pedal.height);
  assert.equal(routes[3].targetY, pedal.y + pedal.height / 2);
  for (const pair of layout.pairs.values()) {
    const x = (pair.left + pair.right) / 2;
    assert.equal(deviceTarget(layout, x, pair.trackY, {}).both, true);
  }
});

test('one converter exposes two real cable targets and a downstream sum takes both lanes', () => {
  const split = { id: 'split', instance: '1', converter: true, conversion: 'split' };
  const sum = { id: 'join', converter: true, conversion: 'sum' };
  const input = { ...cable('in', '1'), lane: 0 };
  const left = { ...cable('1', 'out'), lane: 1 };
  const right = { ...cable('1', 'out', 1, 1), lane: 2 };
  const cables = [input, left, right];
  const board = { ...model, library: [split, sum, ...model.library], cables };
  const layout = arrange([split], cables, indexCables(cables), 116);
  assert.deepEqual(layout.ports.get('1'), { inputs: 1, outputs: 2 });
  assert.equal(layout.ports.get('out').inputs, 2);
  assert.equal(insertion(board, sum.id, version, input), null);
  const gap = makeRoom(layout, cableId(right), sum);
  assert.deepEqual(gap.wires, [cableId(left), cableId(right)]);
  assert.equal(gap.y, layout.stepY / 2);
  const monitor = arrange([split], cables, indexCables(cables), 116, true);
  for (const link of [left, right]) {
    const route = layout.routes.get(cableId(link));
    assert.equal(route.trackY, route.targetY);
    assert.equal(monitor.routes.get(cableId(link)).targetY, layout.stepY / 2);
    assert.equal(nearestCable(layout.routes, (route.left + route.right) / 2, route.trackY, false), link);
    assert.equal(insertion(board, split.id, version, link), null);
    assert.equal(insertion(board, sum.id, version, link).payload.lane, 0);
    assert.equal(insertion(board, 'vendor', version, link).payload.lane, link.lane);
  }
});

test('drop labels match the cable or the stereo pair on either side of one pedal', () => {
  for (const lane of [1, 2]) for (const size of [86, 134, 168]) {
    const side = lane - 1;
    const other = 1 - side;
    const chain = [{ instance: 's', conversion: 'split' },
      { instance: 'p', lane, iconUrl: 'pedal.png', tile: { width: 100, height: size } }];
    const links = [
      { ...cable('in', 's'), lane: 0 }, { ...cable('s', 'p', side), lane },
      { ...cable('p', 'out', 0, side), lane },
      { ...cable('s', 'out', other, other), lane: other + 1 }
    ];
    const layout = arrange(chain, links, indexCables(links), defaultTileSize);
    assert.equal(layout.pairs.size, 2);
    const clean = layout.routes.get(cableId(links[3]));
    assert.equal(clean.sourceY, clean.trackY);
    assert.equal(clean.sourceY, clean.targetY);
    for (const pair of layout.pairs.values()) {
      const x = (pair.left + pair.right) / 2;
      assert.equal(deviceTarget(layout, x, pair.trackY, {})?.both, true);
      for (const key of pair.wires) {
        const line = layout.routes.get(key);
        const hit = deviceTarget(layout, x, line.trackY, {});
        assert.equal(hit?.both, false);
        assert.equal(hit.cable.lane, line.cable.lane);
      }
    }
  }
});

test('one-sided pedals align with their own wire and can move to the other side', () => {
  const chain = [{ instance: '1', conversion: 'split' }, { instance: '2', lane: 1 }, { instance: '3', lane: 2 }];
  const cables = [
    { ...cable('in', '1'), lane: 0 }, { ...cable('1', '2'), lane: 1 }, { ...cable('1', '3', 1), lane: 2 },
    { ...cable('2', 'out'), lane: 1 }, { ...cable('3', 'out', 0, 1), lane: 2 }
  ];
  const layout = arrange(chain, cables, indexCables(cables), 116);
  assert.equal(layout.boxes.get('2').x, layout.boxes.get('3').x);
  assert.equal(layout.boxes.get('3').y - layout.boxes.get('2').y, layout.stepY);
  assert.equal(relocate({ ...model, chain, cables }, '2', version, cables[4]).payload.lane, 2);
  assert.equal(relocate({ ...model, chain, cables }, '3', version, cables[0]).payload.lane, 0);
});

test('drag from mono to both stereo lines, to either side and back without replacing the device', () => {
  const source = { instance: '2', lane: 0 };
  const split = { instance: '1', conversion: 'split' };
  const chain = [source, split];
  const mono = { ...cable('in', '2'), lane: 0 };
  const left = { ...cable('1', 'out'), lane: 1 };
  const right = { ...cable('1', 'out', 1, 1), lane: 2 };
  const cables = [mono, { ...cable('2', '1'), lane: 0 }, left, right];
  const board = { ...model, chain, cables };
  const layout = arrange(chain, cables, indexCables(cables), 116);
  const route = layout.routes.get(cableId(left));
  const x = (route.left + route.right) / 2;
  for (const [y, lane] of [[0, 1], [layout.stepY, 2], [layout.stepY / 2, 0]]) {
    const target = deviceTarget(layout, x, y, source);
    assert.equal(target.both, !lane);
    const move = relocate(board, '2', version, target.cable, target.both);
    assert.deepEqual(move.payload, { instance: '2', before: '0', lane, ...version });
    const gap = makeRoom(layout, cableId(target.cable), source, target.both);
    assert.equal(gap.y, y);
    assert.equal(gap.wires.length, lane ? 1 : 2);
    assert.equal(insertion(board, 'vendor', version, target.cable, 0, target.both).payload.lane, lane);
  }
  const input = { ...cable('in', '1'), lane: 0 };
  const pair = [{ ...left, to: '2' }, { ...right, to: '2' }];
  const stereo = { ...model, chain: [split, source], cables: [input, ...pair, { ...left, from: '2' }, { ...right, from: '2' }] };
  assert.equal(relocate(stereo, '2', version, input).payload.before, '1');
  assert.equal(relocate(stereo, '2', version, pair[0]).payload.lane, 1);
  assert.equal(relocate(stereo, '2', version, pair[1]).payload.lane, 2);
  assert.equal(relocate(stereo, '2', version, pair[1], true), null);
  assert.equal(relocate(board, '2', version, left, true).payload.lane, 0);
  assert.equal(relocate({ ...board, presetEdits: '999' }, '2', version, left, true), null);
});

test('paired targets follow the chain between two rows of independent devices', () => {
  const chain = ['split', 'l1', 'r1', 'l2', 'r2', 'sum'].map(instance => ({ instance }));
  const link = (a, b, lane, outlet = 0, inlet = 0) => ({ ...cable(a, b, outlet, inlet), lane });
  const cables = [link('in', 'split', 0), link('split', 'l1', 1), link('split', 'r1', 2, 1),
    link('l1', 'l2', 1), link('r1', 'r2', 2), link('l2', 'sum', 1), link('r2', 'sum', 2, 0, 1), link('sum', 'out', 0)];
  const layout = arrange(chain, cables, indexCables(cables), 116);
  assert.equal(layout.pairs.size, 3);
  const { left, right } = layout.routes.get(cableId(cables[3]));
  const center = deviceTarget(layout, (left + right) / 2, layout.stepY / 2, {});
  assert.equal(center.both, true);
  assert.equal(center.cable.to, 'l2');
  const start = layout.routes.get(cableId(cables[1]));
  const bend = deviceTarget(layout, start.left + 5, start.sourceY, {});
  assert.equal(bend.both, false);
  assert.equal(bend.cable.lane, 1);
});

test('a saved side tag only appears when that branch has a signal', () => {
  const stored = [{ instance: '2', name: 'Amp', lane: 2 }];
  const incoming = lane => indexCables([{ ...cable('1', '2'), lane }]);
  assert.equal(tileFaces(stored, incoming(0))[0].lane, 0);
  assert.equal(tileFaces(stored, incoming(2))[0].lane, 2);
  assert.equal(stored[0].lane, 2);
});
