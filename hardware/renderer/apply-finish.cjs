// An exported material may only replace four numeric factors. It cannot
// select a file name, a render path, a command line or a model definition.
const assert=require('node:assert/strict');
const path=require('node:path');
const fs=require('node:fs');
const {execFileSync}=require('node:child_process');

const local=path.resolve(__dirname,'finishes.json');
const root=path.resolve(__dirname,'../..');
const read=f=>JSON.parse(fs.readFileSync(f,'utf8').replace(/^\uFEFF/,''));
function validate(packet,all) {
  const {format,id,finish}=packet??{};
  assert(format==='tonecoil-finish/1'&&typeof id==='string'&&/^[a-z0-9-]+$/.test(id)&&Object.hasOwn(all,id),
    'Unknown material or model');
  assert(finish&&typeof finish==='object'&&Object.keys(finish).length===4,'Not a material');
  const {shadow,highlight,index,tint}=finish;
  const scale=v=>Number.isFinite(v)&&v>=0&&v<=2;
  assert([shadow,highlight,index].every(scale)&&Array.isArray(tint)&&tint.length===3&&tint.every(scale),
    'Expected factors in [0,2]');
  return {id,settings:{shadow,highlight,index,tint}};
}

function apply(args) {
  assert(args.length===1||(args.length===2&&args[1]==='--write'),
    'node hardware/renderer/apply-finish.cjs material.json [--write]');
  const profiles=read(local);
  const {id,settings}=validate(read(args[0]),profiles);
  const before=profiles[id];
  const newProfile={...before,...settings};
  const source=path.resolve(root,'out/hardware/passes',id);
  for(const name of ['shadow','body','specular','index']){
    assert(fs.statSync(path.join(source,name+'.webp')).size>0,'Missing layer '+name);
  }
  console.log(id,settings);
  const changed=JSON.stringify(before)!==JSON.stringify(newProfile);
  if(!args.includes('--write') || !changed) {
    console.log(changed?'Dry run, no changes written.':'Already current.');
    return;
  }
  const backup=path.join(root,'out/hardware/backups',Date.now()+'-'+id);
  fs.mkdirSync(backup,{recursive:true});
  const file=path.join(root,before.tweed?'collections/tweed-custom/art/hardware':'hardware/art/parts',id+'.webp');
  const original=path.join(backup,'finishes.json');
  const art=path.join(backup,id+'.webp');
  fs.copyFileSync(local,original,fs.constants.COPYFILE_EXCL);
  fs.copyFileSync(file,art,fs.constants.COPYFILE_EXCL);
  profiles[id]=newProfile;
  try {
    fs.writeFileSync(local,JSON.stringify(profiles,null,2)+'\n');
    execFileSync(process.execPath,[path.resolve(__dirname,'atlas.cjs'),id,'--from-layers'],{stdio:'inherit'});
    console.log('Recomposed',file,'\nPrevious version:',backup);
  }catch(error) {
    fs.copyFileSync(original,local);
    fs.copyFileSync(art,file);
    throw error;
  }
}
module.exports={validate};
if(require.main===module)apply(process.argv.slice(2));
