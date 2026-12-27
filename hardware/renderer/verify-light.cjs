// Read-only check for the four authoring layers and runtime atlas.
// Invoke from a source tree that includes out/hardware/passes.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const crypto=require('node:crypto');
const sharp=require('sharp');
const profiles=require('./finishes.json');
const {compose}=require('./compose.cjs');
const root=path.resolve(__dirname,'../..');
sharp.cache(false);
sharp.concurrency(1);
const sha=b=>crypto.createHash('sha256').update(b).digest('hex');
const round=v=>Math.round(v*100)/100;

function moments([shadow,body,ink,gloss],side,columns,turns) {
  const size=side*columns;
  const samples=[];
  for(let n=0;n<columns**2;n++){
    const left=(n%columns)*side, top=Math.floor(n/columns)*side;
    let ax=0,ay=0,mass=0,spec=0,mask=0,marker=0;
    for(let y=0;y<side;y+=2)for(let x=0;x<side;x+=2){
      const offset=4*((top+y)*size+left+x);
      const alpha=body[offset+3]/255;
      const weight=shadow[offset+3]/255*(1-alpha);
      mass+=weight; ax+=weight*(x+.5-side/2); ay+=weight*(y+.5-side/2);
      spec+=gloss[offset+1]/255*alpha;
      mask+=alpha;
      marker+=ink[offset+3]/255;
    }
    const a=turns?n*Math.PI*2/(columns**2)-Math.PI:0;
    const c=Math.cos(a),s=Math.sin(a);
    const scale=384/side/Math.max(1,mass);
    samples.push({
      body:round(mask),mark:round(marker),light:round(spec),shade:round(mass),
      dx:round((ax*c-ay*s)*scale),dy:round((ay*c+ax*s)*scale)
    });
  }
  return samples;
}
async function inspect(id){
  const profile=profiles[id];
  const columns=profile.columns||8;
  const width=columns*profile.side;
  const folder=path.join(root,'out/hardware/passes',id);
  const planes=[],passDigests={};
  for (const role of ['shadow','body','index','specular']) {
    const disk=fs.readFileSync(path.join(folder,role+'.webp'));
    passDigests[role]=sha(disk);
    const {info,data}=await sharp(disk).ensureAlpha().raw().toBuffer({resolveWithObject:true});
    assert.equal(info.width,width,id+' '+role+' width');
    assert.equal(info.height,width,id+' '+role+' height');
    assert.equal(info.channels,4,id+' '+role+' channels');
    planes.push(data);
  }
  const pixels=Buffer.from(compose(planes,profile).buffer);
  const raw={width,height:width,channels:4};
  const recorded=fs.readFileSync(path.join(root,profile.tweed?'collections/tweed-custom/art/hardware':
    'hardware/art/parts',id+'.webp'));
  const check=await sharp(pixels,{raw}).webp({quality:96,alphaQuality:99,effort:5,smartSubsample:true}).toBuffer();
  const actual=sha(recorded),regenerated=sha(check);
  const samples=moments(planes,profile.side,columns,!profile.columns);
  // Use the signed projection onto the shadow axis in panel coordinates.
  // light.h specifies a key at (-.506,+.609,+.61); the Y axis on the
  // drawing is down. On a narrow handle the uncovered shadow can be
  // laterally displaced by the tip, even with a completely stationary key.
  const projected=samples.map(({dx,dy})=>(.506*dx+.609*dy)/Math.hypot(.506,.609));
  const points=projected.filter(distance=>distance>0).length;
  const minProjection=round(Math.min(...projected));
  const mean=samples.reduce((s,p)=>({dx:s.dx+p.dx/samples.length,dy:s.dy+p.dy/samples.length}),{dx:0,dy:0});
  const direction=points===samples.length && mean.dx>0 && mean.dy>0;
  // A highlight baked into a spinning image would never change in shaft space.
  const specular=planes[3];
  const shift=profile.side*Math.floor(columns/2)*width*4;
  const relit=columns===1 || !specular.subarray(0,shift).equals(specular.subarray(shift,shift*2));
  const present=samples.every(item=>item.body>0&&item.light>0);
  const ok=actual===regenerated && present && relit && (profile.columns||direction);
  console.log(id,actual===regenerated?'byte match':'DIFFERENT',present?'lit':'EMPTY',
    profile.columns?samples.length+' poses':points+'/'+samples.length+' away from key, min '+minProjection,relit?'':'FROZEN');
  return {id,ok:!!ok,relit,minProjection,averageOffset:[round(mean.dx),round(mean.dy)],actual,regenerated,passDigests,bytes:recorded.length,samples};
}
async function main(){
  const args=process.argv.slice(2);
  assert(args.every(name=>Object.hasOwn(profiles,name)),'Unknown part');
  const results=[];
  for (const id of args.length?args:Object.keys(profiles)) results.push(await inspect(id));
  const output=path.join(root,'out/hardware',args.length?'light-check-selected.json':'light-check.json');
  fs.writeFileSync(output,JSON.stringify(results,null,2)+'\n');
  const failed=results.filter(item=>!item.ok).map(item=>item.id);
  console.log(results.length,'parts,',results.length*4,'layers,',results.reduce((n,r)=>n+r.samples.length,0),'poses');
  assert.deepEqual(failed,[],'Check atlas composition and cast direction for '+failed.join(', '));
}
main().catch(e=>{console.error(e);process.exitCode=1;});
