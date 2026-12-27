// Compare the pre-rendered layers with a single render of the assembled meshes.
// Usage: node hardware/renderer/check-fittings.cjs od-1 out/od-fittings [report.json]
'use strict';
const fs = require('node:fs');
const path = require('node:path');
const assert = require('node:assert/strict');
const sharp = require('sharp');

const [slug, source, report] = process.argv.slice(2);
const art = path.resolve(__dirname, '../art/stock');
sharp.concurrency(1);
const grab = file => sharp(file).ensureAlpha().raw().toBuffer({resolveWithObject: true});
const results = {};
// Relative diameters at the lip in the 1080-unit projection. In the
// DS-1 front photograph the lip spans 76 px of the 461 px wide pedal.
const headWidth = {'metal-zone':158, 'od-1':113, 'ds-1':154}[slug];
assert(headWidth, 'unknown compact model');

// Work in premultiplied colour. Random samples (soft shadows, bounced light,
// partial pixels) differ between ray passes even for a fixed seed.
async function assembly(name, rear, face) {
  const {data: reference, info: {width: w, height: h}} = await grab(path.join(source, name + '.png'));
  const toe = name === 'toe';
  const scale = w / (toe ? 196 : 140);
  assert(Number.isInteger(scale) && scale >= 2 && h === (toe ? 150 : 270) * scale);
  const layers = [];
  for (const key of [rear, face]) {
    const {data, info} = await grab(path.join(art, slug + '-' + key + '.webp'));
    assert.equal(info.width, w);
    assert.equal(info.height, h);
    const shot = key === name ? key + '-socket' : key;
    const plate = await grab(path.join(source, shot + '.png'));
    let l=w, r=0, t=h, b=0, n=0, clipped=0;
    for (let i=0; i<w*h; i++) {
      const o=i*4;
      if (!data[o+3] && !plate.data[o+3]) continue;
      assert.equal(data.readUInt32LE(o), plate.data.readUInt32LE(o), key);
      if (data[o+3]<128) continue;
      const x=i%w, y=Math.floor(i/w);
      l=Math.min(l,x); r=Math.max(r,x); t=Math.min(t,y); b=Math.max(b,y);
      n++;
      if (data[o+1]>244) clipped++;
    }
    const box=[l,r+1,t,b+1].map(x=>x/scale);
    assert(l>scale && r+scale<w && t>scale && b+scale<h, 'crop: '+key);
    assert(n>900*scale*scale && clipped/n<.015, 'coverage or light: '+key);
    if (key.endsWith('-axis')) {
      assert(Math.abs((box[2]+box[3])*.5+600-678)<1, 'axle: '+key);
    } else if (toe) {
      assert(Math.abs((l+r+1)*.5-w*.5)<scale, 'offset: '+key);
      if (key==='thumb') assert(Math.abs(box[1]-box[0]-headWidth)<3, 'diameter');
    }
    results[key]={box,coverage:n/(scale*scale),clipped:clipped/n};
    layers.push(data);
  }
  const [back, top] = layers;
  let visible=0, overlap=0, total=0, maxAlpha=0, differing=0;
  for (let i=0; i<reference.length; i+=4) {
    const front=top[i+3]/255;
    const behind=back[i+3]/255*(1-front);
    const mask=reference[i+3]/255;
    if (!mask && !front && !behind) continue;
    visible++;
    if (top[i+3]>127 && back[i+3]>127) overlap++;
    maxAlpha=Math.max(maxAlpha,Math.abs(mask-front-behind)*255);
    let peak=0;
    for (let k=i; k<i+3; k++) {
      const err=Math.abs(reference[k]*mask - top[k]*front - back[k]*behind);
      total+=err;
      peak=Math.max(peak,err);
    }
    if (peak>24) differing++;
  }
  const mean=total/(3*visible);
  results[name+'-assembly']={mean, maxAlpha, visible, overlap, differing};
  console.log(name, results[name+'-assembly']);
  assert(overlap > .04*visible && overlap < .40*visible, 'unseated: '+name);
  assert(maxAlpha<64 && mean<.5 && differing/visible<.006, 'assembly: '+name);
}

(async()=>{
  for (const side of ['left','right']) await assembly(side,side,side+'-axis');
  await assembly('toe','bush','thumb');
  if (report) fs.writeFileSync(report, JSON.stringify(results,null,2));
})().catch(err=>{console.error(err);process.exitCode=1;});
