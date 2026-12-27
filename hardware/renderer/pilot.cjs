// Pack only the lamp needed by this chassis. Coordinates are shared with
// the Tweed library. Keep the optical axis at the centre of an even square.
const path = require('node:path');
const sharp = require('sharp');
const root = path.resolve(__dirname, '../..');
const pilot=path.join(root,'collections/tweed-custom/art/parts.png');
const dest=path.join(root,'hardware/art/stock/pilot.webp');
sharp(pilot).extract({left:648,top:47,width:556,height:556}).resize(256)
  .webp({quality:98,alphaQuality:100,smartSubsample:true}).toFile(dest)
  .then(v=>console.log('Red pilot lens',v.size,'bytes')).catch(e=>{console.error(e);process.exitCode=1;});
