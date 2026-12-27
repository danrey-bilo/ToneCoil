// Offline, source-only merge. No module, DSP, runtime or preset file is opened for writing.
import { build } from 'esbuild';
import { createRequire } from 'node:module';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import fs from 'node:fs';
const dir = path.dirname(fileURLToPath(import.meta.url));
const file = path.resolve(dir,'../src/modules/hardware/changes.json');
const bundle = await build({ entryPoints:[path.resolve(dir,'adjust.ts')], bundle:true, platform:'node',
  format:'cjs', write:false, target:'node20' });
const code = {exports:{}};
Function('module','exports','require',bundle.outputFiles[0].text)(code,code.exports,createRequire(import.meta.url));
const {decode, merge,inspect} = code.exports;
const args=process.argv.slice(2);
const source = args.find(arg=>!arg.startsWith('--'));
if (!source || args.some(arg=>arg!==source && arg!=='--write'))
  throw new Error('node atelier/apply.mjs path/to/tonecoil-art.json [--write]');
const data=JSON.parse(fs.readFileSync(source,'utf8').replace(/^\uFEFF/,''));
const incoming=decode(data);
const original=fs.readFileSync(file,'utf8');
const previous=decode({format:'tonecoil-art/1',changes:JSON.parse(original)});
const updated=merge(previous,incoming);
const issues=inspect(updated);
if(issues.length)throw new Error(issues.join('\n'));
console.log('Verified',incoming.length,'items across',new Set(incoming.map(c=>c.module)).size,'drawings');
const output=JSON.stringify(updated,null,2)+'\n';
if(args.includes('--write') && output!==original){
  const backups=path.resolve(dir,'../../out/hardware/backups');
  fs.mkdirSync(backups,{recursive:true});
  const backup=path.join(backups,'changes-'+Date.now()+'.json');
  fs.writeFileSync(backup,original,{flag:'wx'});
  fs.writeFileSync(file,output);
  console.log('Saved',file,'\nPrevious version:',backup);
} else console.log('No source files changed.');
