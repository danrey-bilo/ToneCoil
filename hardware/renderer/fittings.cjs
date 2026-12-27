// Omit the fully transparent centre of corner and hardware passes. Each
// piece keeps its original pixel grid, including a transparent sampling guard.
const { readFile, mkdir, writeFile } = require('node:fs/promises');
const { join } = require('node:path');
const assert = require('node:assert/strict');
const sharp = require('sharp');

const sources = [
  'recto-rivets', 'recto-caps', 'recto-boots',
  'pb-corners', 'pb-feet', 'vh-corners', 'vh-feet', 'jc-corners',
  'driver-sides', 'v3-feet', 'jz-corners', 'jz-studs', 'jz-wheels'
];
// Keep downsampled texels on the same grid as the full master. Otherwise
// the edge of a screw can move a fraction of a pixel at small zoom levels.
const grid = 8;
const guard = grid;
const align = value => Math.floor(value / grid) * grid;
const extend = value => Math.ceil(value / grid) * grid;

function spans(projection, origin) {
  const ranges = [];
  for (let i = 0; i < projection.length; ++i) {
    if (!projection[i]) continue;
    const position = i + origin;
    const range = ranges.at(-1);
    if (!range || position - range[1] > 2 * (guard + grid)) ranges.push([position, position + 1]);
    else range[1] = position + 1;
  }
  return ranges;
}

// Split only across an empty band. Never tile through a shadow, cutout,
// anti-aliased edge or a continuous part of the enclosure.
function regions(pixels, width, height) {
  const result = [];
  function visit(l, t, r, b) {
    const cols = new Uint8Array(r - l), rows = new Uint8Array(b - t);
    for (let y = t; y < b; ++y)
      for (let x = l, index = 4 * (y * width + l) + 3; x < r; ++x, index += 4)
        if (pixels[index]) cols[x - l] = rows[y - t] = 1;
    const horizontal = spans(cols, l), vertical = spans(rows, t);
    for (const [left, right] of horizontal)
      for (const [top, bottom] of vertical) {
        if (horizontal.length > 1 || vertical.length > 1) {
          visit(left, top, right, bottom);
          continue;
        }
        const x = Math.max(0, align(left - guard)), y = Math.max(0, align(top - guard));
        result.push({ x, y, w: Math.min(width, extend(right + guard)) - x,
          h: Math.min(height, extend(bottom + guard)) - y });
      }
  }
  visit(0, 0, width, height);
  return result.sort((a,b) => b.h - a.h || a.y - b.y || a.x - b.x);
}

function pack(parts, height) {
  // Feet and wheel layers span almost the full height. Preserve that axis
  // exactly, including its rounding at fractional scales.
  if (parts.length === 2 && parts.every(p => p.h > height * .8)) {
    for (const p of parts) { p.y = 0; p.h = height; }
  }
  const rowLength = parts.length === 2 ? Infinity : Math.max(...parts.map(p => p.w), Math.ceil(Math.sqrt(parts.reduce((n,p) => n + p.w * p.h, 0))));
  let u = 0, v = 0, columns = 0, rows = 0;
  for (const part of parts) {
    if (u + part.w > rowLength) {
      u = 0;
      v = rows;
    }
    part.u = u;
    part.v = v;
    u += extend(part.w);
    rows = Math.max(rows, v + (parts.length === 2 ? part.h : extend(part.h)));
    columns = Math.max(columns, u);
  }
  return { columns, rows };
}

async function generate(file, target, encode) {
  const { data: pixels, info: { width, height } } = await sharp(file).ensureAlpha().raw().toBuffer({ resolveWithObject:true });
  const parts = regions(pixels, width, height);
  assert(parts.length > 1 && parts.length <= 48, 'Unexpected component count in ' + file);
  const { columns, rows } = pack(parts, height);
  assert(columns * rows * 3 < width * height, 'Ineffective packing for ' + file);
  const packed = Buffer.alloc(columns * rows * 4);
  for (const {x,y,w,h,u,v} of parts) {
    for (let row = 0; row < h; ++row) {
      const start = 4 * ((y + row) * width + x);
      pixels.copy(packed, 4 * ((v + row) * columns + u), start, start + w * 4);
    }
  }
  const bytes = await encode(target, sharp(packed, { raw:{width:columns, height:rows, channels:4} }));

  // Decode the actual shipped file back to the original coordinates and
  // compare the alpha and every visible colour component, including shadows.
  const data = await sharp(bytes).ensureAlpha().raw().toBuffer();
  const restored = Buffer.alloc(pixels.length);
  for (const {x,y,w,h,u,v} of parts)
    for (let row = 0; row < h; ++row) {
      const start = 4 * ((v + row) * columns + u);
      data.copy(restored, 4 * ((y + row) * width + x), start, start + w * 4);
    }
  for (let i = 0; i < pixels.length; i += 4) {
    if (pixels[i+3] !== restored[i+3] || (pixels[i+3] && pixels.readUInt32LE(i) !== restored.readUInt32LE(i)))
      throw new Error('Part changed in ' + file + ' at pixel ' + i / 4);
  }
  return { width, height, columns, rows, parts };
}

module.exports = async function fittings(root, verify, encode) {
  const target = join(root, 'hardware/art/display/fittings');
  const index = join(root, 'frontend/src/modules/hardware/fittings.json');
  if (!verify) await mkdir(target, {recursive:true});
  const table = {};
  let input = 0, output = 0;
  for (const name of sources) {
    const original = join(root, 'hardware/art/stock', name + '.webp');
    const info = await generate(original, join(target,name+'.webp'), encode);
    input += info.width * info.height;
    output += info.columns * info.rows;
    table[name] = info;
  }
  if (verify) assert.deepEqual(JSON.parse(await readFile(index, 'utf8')), table);
  else await writeFile(index, '{\n' + Object.entries(table).map(([name,value]) =>
    '  "' + name + '": ' + JSON.stringify(value)).join(',\n') + '\n}\n');
  console.log(sources.length, 'fitting layers, source pixels', input, 'packed pixels', output);
};
