import { build } from 'esbuild';
import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
const src = fileURLToPath(new URL('.',import.meta.url));
const dest = process.env.TONECOIL_ATELIER_OUTPUT ? path.resolve(process.env.TONECOIL_ATELIER_OUTPUT) : path.resolve(src,'../../out/Atelier');
if(!process.argv.includes('--fast')) {
  execFileSync(process.env.PYTHON || (process.platform==='win32'?'python':'python3'),
    ['-X','utf8',path.join(src,'prepare.py')], {stdio:'inherit'});
  const render = path.resolve(src,'../../hardware/renderer');
  const sharp = (await import('node:module')).createRequire(path.join(render,'package.json'))('sharp');
  const data = JSON.parse(fs.readFileSync(path.join(render,'finishes.json'),'utf8'));
  const directory=path.join(dest,'assets/parts');
  fs.mkdirSync(directory,{recursive:true});
  for (const [name,profile] of Object.entries(data)) {
    const cols=profile.columns??8;
    const frame=profile.columns?0:32;
    const base=profile.tweed?'tweed-custom/hardware':'hardware/parts';
    const input=path.join(dest,'assets',base,name+'.webp');
    const size=profile.side;
    await sharp(input).extract({left:(frame%cols)*size,top:Math.floor(frame/cols)*size,width:size,height:size})
      .resize(112).webp({quality:90}).toFile(path.join(directory,name+'.webp'));
  }
}
const bundle = await build({
  entryPoints:[path.join(src,'app.tsx')], bundle:true, format:'iife', target:'es2022',
  jsx:'automatic', minify:true, write:false, outfile:path.join(dest,'atelier.js'),
  define:{'process.env.NODE_ENV':'"production"'},
  loader:{'.woff2':'dataurl','.webp':'dataurl','.svg':'dataurl','.png':'dataurl'},
  legalComments:'external', charset:'utf8'
});
for(const f of bundle.outputFiles){
  // The host normally serves these resources via JUCE. Keep them relative
  // so Windows paths containing spaces or Cyrillic work under file:// too.
  let content=f.text.replaceAll('/factory/','assets/');
  for (const id of ['controls','title']) {
    const file='assets/tweed-custom/'+id+'.woff2';
    const data=fs.readFileSync(path.join(dest,file)).toString('base64');
    content=content.replaceAll(file,'data:font/woff2;base64,'+data);
  }
  fs.writeFileSync(f.path,content);
}
for(const file of ['index.html','preview.js'])fs.copyFileSync(path.join(src,file),path.join(dest,file));
console.log('Atelier:',dest);
