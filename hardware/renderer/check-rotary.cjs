// Check composited rotary atlases at all angles. A nonzero alpha at a
// cell edge would leave a line or pick up a neighbouring frame.
const fs=require('node:fs'),path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const profiles=require('./finishes.json');
const root=path.resolve(__dirname,'../..');
const output=path.resolve(process.argv[2]||path.join(root,'out/hardware'));
const colors=['#171619','#ebded0'];
// Every paint stroke on the compact pedal grip must connect to the mark
// on the face. Work on the unrotated paint pass, so a detached reflection
// on the cap cannot be mistaken for isolated paint on the skirt.
function inspectMark(pixels,n,f,lo=0,hi=n){
  const edge=n*8,at=(f%8*n+Math.floor(f/8)*n*edge)*4;
  const mask=new Uint8Array(n*n);
  let count=0,start=-1;
  for(let y=lo;y<hi;y++)for(let x=0;x<n;x++){
    // Require a legible connection, independent of faint AA edge pixels.
    if(pixels[at+(y*edge+x)*4+3]<96)continue;
    const k=y*n+x;
    mask[k]=1;
    count++;start=k;
  }
  assert(count>50,'Missing mark at frame '+f);
  const stack=[start];mask[start]=0;
  let left=count;
  while(stack.length){
    const k=stack.pop();left--;
    for(let d=-1;d<=1;d++)for(let q=-1;q<=1;q++){
      const next=k+d*n+q;
      if(mask[next]){mask[next]=0;stack.push(next);}
    }
  }
  return {frame:f,degrees:f*360/64-180,count,left};
}
async function inspectIndex(id,n) {
  const img=path.resolve(root,'out/hardware/passes',id,'index.webp');
  const {data,info}=await sharp(img).ensureAlpha().raw().toBuffer({resolveWithObject:true});
  assert.equal(info.width,8*n);assert.equal(info.height,8*n);
  // JC-120 has two separate marks on opposite sides of the raised
  // grip. Require each moulded insert to be individually continuous.
  const rows=Array.from({length:64},(_,f)=>{
    if(id!=='jc-dial')return inspectMark(data,n,f);
    const split=Math.round(n*(.5-62/384));
    const cap=inspectMark(data,n,f,split);
    const skirt=inspectMark(data,n,f,0,split);
    return {...cap,skirt:skirt.count,left:cap.left+skirt.left};
  });
  fs.writeFileSync(path.join(output,id+'-mark.json'),JSON.stringify(rows,null,2)+'\n');
  const detached=rows.filter(v=>v.left>0);
  assert.deepEqual(detached,[],id+' isolated index '+JSON.stringify(detached));
  console.log(id,rows.length,'connected marks');
}
async function proof(id){
  const cfg=profiles[id],n=cfg.side;
  assert(cfg&&!cfg.columns);
  const filename=path.join(root,cfg.tweed?'collections/tweed-custom/art/hardware':'hardware/art/parts',id+'.webp');
  const {data,info}=await sharp(filename).ensureAlpha().raw().toBuffer({resolveWithObject:true});
  assert.equal(info.width,8*n); assert.equal(info.height,8*n);
  let minMargin=n, worst=0;
  const plates=colors.map(()=>[]);
  for(let f=0;f<64;f++){
    const left=f%8*n,top=(f>>3)*n;
    for(let i=0;i<n;i++)for(let j=0;j<n;j++){
      const a=data[((top+i)*info.width+left+j)*4+3];
      if(!a)continue;
      const margin=Math.min(i,j,n-1-i,n-1-j);
      minMargin=Math.min(minMargin,margin);
      if(margin<2) worst=Math.max(worst,a);
    }
    const original=await sharp(data,{raw:info}).extract({left,top,width:n,height:n}).png().toBuffer();
    const turn=await sharp(original).rotate(f*360/64-180,{background:'#00000000'}).png().toBuffer({resolveWithObject:true});
    const edge=(turn.info.width-n)>>1;
    const square=await sharp(turn.data).extract({left:edge,top:edge,width:n,height:n}).resize(184).png().toBuffer();
    for(const [i,background] of colors.entries()){
      const input=await sharp(square).flatten({background}).png().toBuffer();
      plates[i].push({input,left:(f%8)*184,top:(f>>3)*184});
    }
  }
  for(const [i,background] of colors.entries())
    await sharp({create:{width:8*184,height:8*184,channels:3,background}})
      .composite(plates[i]).png().toFile(path.join(output,id+'-'+(i?'light':'dark')+'.png'));
  console.log(id,JSON.stringify({frames:64,minMargin,worst}));
  assert.equal(worst,0,id+' clipped at the edge');
  if(['compact-grip','compact-level','compact-od','compact-mt','compact-dist','driver-cap','octave-bar','shimmer-knob','crown','rail','bar','inner','band','paddle','power-spear','vh-dial','jc-dial'].includes(id))await inspectIndex(id,n);
}
(async()=>{
  fs.mkdirSync(output,{recursive:true});
  for(const id of process.argv.slice(3))await proof(id);
})().catch(err=>{console.error(err);process.exitCode=1;});
