// Produce display levels only. Keep the master WebP and the individual material passes intact.
// Run from hardware/renderer with the pinned version of sharp used by the lighting renderer.
const { readFile, mkdir, writeFile } = require('node:fs/promises');
const { join, resolve } = require('node:path');
const assert = require('node:assert/strict');
const sharp = require('sharp');
const fittings = require('./fittings.cjs');
const profiles = require('./finishes.json');
const root = resolve(__dirname, '../..');
const sizes = require('../../frontend/src/modules/hardware/atlasSizes.json');
const rows = require('../../frontend/src/modules/hardware/rowSizes.json');
const directory = join(root, 'hardware/art/display');
const tweed = new Set(['vintage', 'honey', 'alloy', 'bronze', 'ebony', 'precision', 'lever', 'mini', 'foot']);
const verify = process.argv.includes('--check');

// Check the source and output together. A stale layer with the same dimensions
// as its replacement must fail verification too.
async function level(original, target, width, height, crop) {
  const input = sharp(original);
  const output = crop ? input.extract({...crop, width, height})
    : input.resize(width, height, {fit:'fill', kernel:'lanczos3'});
  return storeLevel(target, output);
}

async function storeLevel(target, output) {
  const packed = await (target.endsWith('.png')
    ? output.png({compressionLevel:9, adaptiveFiltering:true})
    : output.webp({lossless:true, effort:3})).toBuffer();
  if (verify) {
    const stored = await readFile(target);
    if (!packed.equals(stored)) {
      // Encoders can use different lossless layouts on other platforms.
      const pixels = data => sharp(data).ensureAlpha().raw().toBuffer();
      assert((await pixels(packed)).equals(await pixels(stored)), 'Stale display level ' + target);
    }
    return stored;
  }
  const before = await readFile(target).catch(error => {
    if (error.code !== 'ENOENT') throw error;
  });
  if (!before?.equals(packed)) await writeFile(target, packed);
  return packed;
}

// The largest dials show one or two of 64 illumination samples at rest.
// Keep their exact cells, centres and rotation, but permit individual rows
// to be decoded separately. Full-resolution masters remain as fallbacks.
async function bakeRows(id, side, original, columns, full) {
  const target = join(directory, 'rows');
  if (!verify) await mkdir(target, {recursive:true});
  const width = side * columns, stride = width * side * 4;
  const source = sharp(original);
  if (!full) source.resize(width, width, {fit:'fill', kernel:'lanczos3'});
  const data = await source.ensureAlpha().raw().toBuffer();
  assert.equal(data.length, stride * columns, id);
  let bytes = 0;
  for (let n = 0; n < columns; n++) {
    const row = data.subarray(n*stride, (n+1)*stride);
    const slice = sharp(row, {raw: {width,height:side,channels:4}});
    const packed = await storeLevel(join(target, id + '-' + n + '.webp'), slice);
    const decoded = await sharp(packed).ensureAlpha().raw().toBuffer();
    assert.equal(decoded.length, row.length, id);
    for (let i=0; i<row.length; i+=4) {
      if (row.readUInt32LE(i) === decoded.readUInt32LE(i)) continue;
      // WebP can clear RGB under fully transparent pixels.
      assert(row[i+3] === 0 && decoded[i+3] === 0, id + ' row ' + n + ' pixel ' + i/4);
    }
    bytes += packed.length;
  }
  return bytes;
}

async function bake(id, cell) {
  const { side, columns = 8 } = profiles[id];
  const src = tweed.has(id) ? 'collections/tweed-custom/art/hardware' : 'hardware/art/parts';
  const original = join(root, src, id + '.webp');
  const target = join(directory, id + '.webp');
  const {width, height} = await sharp(original).metadata();
  assert.equal(width, columns * side, id);
  assert.equal(height, width, id);
  if (rows[id]) {
    assert.equal(rows[id].side, sizes[id] ?? side, 'Wrong row size for ' + id);
    assert.equal(columns, 8, id);
    assert(cell >= 64 && (sizes[id] ? cell < side : cell === side), id);
    return bakeRows(id, cell, original, columns, cell === side);
  }
  assert(Number.isInteger(cell) && cell >= 64 && cell < side);
  // Filter in premultiplied alpha, keeping illumination, frame count and pivots.
  const bytes = await level(original, target, cell * columns, cell * columns);
  const meta = await sharp(bytes).metadata();
  assert.equal(meta.width, columns * cell, id);
  assert.equal(meta.height, columns * cell, id);
  assert(meta.hasAlpha, id);
  return bytes.length;
}

// Calibrated layers that are several times wider than their normal footprint.
// Keep each speaker cone and grille independent. Preserve the master pitch for zoom.
// Retain the 1.25x margin at common desktop widths. The half-size
// versions of these five masters would be too small at that scale.
const widths = new Map([
  ['jvm-shell', 2304], ['pv-depth', 2220], ['v3-panel', 2000],
  ['v3-cover', 2000], ['octave-case', 1632]
]);
const layers = [
  ...widths.keys(), 'jz-shell', 'jz-face-metal', 'jz-face-shade', 'jz-face-ink',
  'compact-rubber', 's60-board', 'sg-board', 's60-cloth', 'sg-cloth',
  ...['ds-1','od-1','metal-zone'].flatMap(id => ['base','seat','leaf','glint'].map(part => id + '-' + part)),
  'driver-enamel', 'hi-frame',
  'hi-vinyl', 'hi-cord', 'se-board', 'se-shell', 'se-shade', 'se-cord',
  'jc-vinyl', 'jc-shade', 'jc-frame', 'recto-board',
  'recto-shell', 'recto-shade', 'recto-cord', 'pb-shade',
  'pb-valves', 'pb-heaters', 'pb-metal',
  'vh-tubes', 'vh-return', 'vh-metal',
  'pb-frame', 'shimmer-case', 'vh-shade', 'vh-frame',
];
// Never mirror a cone or bake it into the weave. The direction of its light
// and its position behind the grille must survive microphone movement.
const speakers = ['ceramic12', 'green12', 'fane12', 'mesa-v30'].flatMap(model =>
  ['nw','se','ne','sw'].map(corner => model === 'ceramic12' && corner === 'nw'
    ? model : model + '-' + corner));
const stockIndex = join(root,'frontend/src/modules/hardware/surfaceSizes.json');
async function stock() {
  const sizes = {};
  let bytes = 0, levels = 0;
  if (!verify) for (const dir of ['stock','parts'])
    await mkdir(join(directory,dir),{recursive:true});
  const entries = [...layers.map(id => 'stock/'+id), ...speakers.map(id => 'parts/'+id)];
  for (const name of entries) {
    const id = name.split('/')[1];
    const file = join(root,'hardware/art',name+'.webp');
    const {width,height} = await sharp(file).metadata();
    const w = widths.get(id) ?? Math.ceil(width / 2);
    const h = Math.ceil(widths.has(id) ? height * w / width : height / 2);
    assert(w < width && h < height, id);
    // The tall cabinets use 3000px masters and are usually 600–760px
    // high on screen. Build each level directly from its master.
    const options = [[w,h,'']];
    if (id.startsWith('recto-') || id.startsWith('se-'))
      options.push([Math.ceil(width / 3), Math.ceil(height / 3), '-small']);
    sizes[name] = [];
    for (const [x,y,suffix] of options) {
      const output = await level(file, join(directory,name+suffix+'.webp'), x, y);
      const meta = await sharp(output).metadata();
      assert.equal(meta.width,x,id);
      assert.equal(meta.height,y,id);
      sizes[name].push(x,y);
      bytes += output.length;
      levels++;
    }
  }
  if(verify) assert.deepEqual(JSON.parse(await readFile(stockIndex,'utf8')),sizes);
  else await writeFile(stockIndex, JSON.stringify(sizes,null,2)+'\n');
  console.log(entries.length,'static layers,',levels,'display images, bytes',bytes);
}

async function jazzHead() {
  // The head-only view clips after 244 design units. Keep four extra rows
  // on the hidden edge, at the original 2x scale, without resampling.
  const target = join(directory, 'stock');
  if (!verify) await mkdir(target, {recursive:true});
  const file = join(root, 'hardware/art/stock/jz-shell.webp');
  const small = join(target, 'jz-shell-head.webp');
  const {width} = await sharp(file).metadata();
  assert.equal(width, 3200, 'jz-shell');
  const data = await level(file, small, width, 496, {left:0, top:0});
  console.log('Jazz head shell, bytes', data.length);
}

// The same registration table supplies the on-screen pivot. Include a small
// margin for subpixel sampling at the edge of the original clipping rectangle.
async function tweedParts() {
  const {side,guard,parts} = require('../../frontend/src/modules/tweed/parts.json');
  const target = join(directory, 'tweed');
  if (!verify) await mkdir(target, {recursive:true});
  let bytes = 0;
  for (const [id,[sheet,x,y,w,h]] of Object.entries(parts)) {
    const file = join(root, 'collections/tweed-custom/art', sheet+'.png');
    const small = join(target, id+'.png');
    const crop = {left:x-guard,top:y-guard};
    // Retain the master pixel grid. WebView snaps scaled CSS image edges
    // to device pixels before resampling, even inside a clipping rectangle.
    const width=w+2*guard, height=h+2*guard;
    const source = sharp(file);
    const meta = await source.metadata();
    assert.equal(meta.width,side);
    assert.equal(meta.height,side);
    const section = source.extract({...crop,width,height}).extend({
      ...crop, right:side-crop.left-width, bottom:side-crop.top-height,
      background:{r:0,g:0,b:0,alpha:0}
    });
    const data = await storeLevel(small, section);
    bytes += data.length;
  }
  console.log(Object.keys(parts).length, 'registered Tweed parts, bytes', bytes);
}

async function main() {
  if (process.argv.includes('--tweed-only')) return tweedParts();
  if (process.argv.includes('--stock-only')) return stock();
  if (process.argv.includes('--jazz-only')) return jazzHead();
  if (process.argv.includes('--fittings-only')) return fittings(root,verify,storeLevel);
  if (!verify) await mkdir(directory, { recursive:true });
  let size = 0;
  const ids = process.argv.slice(2).filter(arg => !arg.startsWith('--'));
  const catalog = {...sizes};
  for (const [id, row] of Object.entries(rows)) catalog[id] = row.side;
  for (const id of ids) assert(Object.hasOwn(catalog,id), 'Unknown atlas ' + id);
  const queue = process.argv.includes('--layers') ? []
    : Object.entries(catalog).filter(([id]) =>
      (!ids.length || ids.includes(id)) && (!process.argv.includes('--rows-only') || rows[id]));
  const count = queue.length;
  async function next() {
    while (queue.length) {
      const [id, cell] = queue.shift();
      const bytes = await bake(id, cell);
      size += bytes;
    }
  }
  sharp.concurrency(1);
  await Promise.all([next(),next(),next()]);
  if (size) console.log(count, 'display atlases, bytes',size);
  if (ids.length || process.argv.includes('--rows-only')) return;
  await stock();
  await jazzHead();
  await tweedParts();
  await fittings(root,verify,storeLevel);
}
main().catch(error=>{console.error(error);process.exitCode=1;});
