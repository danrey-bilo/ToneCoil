// Check the projected edges in each actual frame, on both transparent
// material passes and the final lit atlas. Keeps the macro view reproducible.
const fs=require('node:fs'),path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const profiles=require('./finishes.json');
const root=path.resolve(__dirname,'../..');
const output=path.resolve(process.argv[2]||path.join(root,'out/atelier-checks'));
async function inspect(id){
  const {side:s,columns:n}=profiles[id],frames=n*n;
  const {data:raw,info}=await sharp(path.join(root,'hardware/art/parts/'+id+'.webp'))
    .ensureAlpha().raw().toBuffer({resolveWithObject:true});
  const body=await sharp(path.join(root,'out/hardware/passes',id,'body.webp')).ensureAlpha().raw().toBuffer();
  assert.equal(info.width,n*s);assert.equal(info.height,n*s);
  const rows=[],tiles=[];
  const physical=id==='key-mode';
  const edge=physical?282:202;
  let margin=s;
  for(let f=0;f<frames;f++){
    const top=Math.floor(f/n)*s,left=f%n*s;
    const pos=(x,y)=>4*((top+y)*s*n+left+x);
    const middle=pos(s/2,0);
    let centre=0,weight=0,light=0;
    for(let y=0;y<s;y++){
      const i=middle+y*4*s*n;
      const a=body[i+3];
      centre+=a*y;weight+=a;
      if(a>248)light+=raw[i+1];
      for(let x=0;x<s;x++){
        if(raw[pos(x,y)+3])margin=Math.min(margin,x,y,s-x-1,s-y-1);
      }
    }
    const row=(y)=>body[pos(s/2,y)+3]/255;
    let a=0,b=s-1;
    while(a<s-1 && row(a)<.5)a++;
    while(b>0 && row(b)<.5)b--;
    const upper=a-.5+(1-row(a))-row(a-1),lower=b+.5-(1-row(b))+row(b+1);
    // Find the centre of the brightest continuous reflection, ignoring
    // the bevel. It must travel in one direction, even around the detent.
    let luminance=0,ySum=0;
    for(let y=Math.floor(s*.285);y<s*.715;y++){
      for(let x=Math.floor(s*.425);x<s*.575;x++){
        const w=Math.max(0,raw[pos(x,y)+1]-120);
        luminance+=w;ySum+=y*w;
      }
    }
    const sample={f,upper,lower,centre:centre/weight,light:light/(weight/255),shine:luminance?ySum/luminance:0};
    rows.push(sample);
    const input=await sharp(raw,{raw:info}).extract({top,left,width:s,height:s})
      .resize(edge).flatten({background:'#C1A16F'}).png().toBuffer();
    tiles.push({input,top:Math.floor(f/n)*edge,left:(f%n)*edge});
  }
  await sharp({create:{width:n*edge,height:n*edge,channels:3,background:'#131417'}})
    .composite(tiles).png().toFile(path.join(output,id+'.png'));
  const rounded=x=>+Number(x).toFixed(3);
  const centre=rows.map(r=>rounded(r.centre)),upper=rows.map(r=>rounded(r.upper));
  const result={id,margin,centre,upper,lower:rows.map(r=>rounded(r.lower)),light:rows.map(r=>rounded(r.light))};
  if(!physical){
    result.stripe=rows.map(r=>rounded(r.shine));
    for(let f=1;f<frames;f++){
      const delta=result.stripe[f-1]-result.stripe[f];
      assert(delta>1.55 && delta<4.2,'Highlight reversed or jumped across the curved lens at '+f+': '+delta);
    }
    console.log(id,'stripe',result.stripe);
  }
  fs.writeFileSync(path.join(output,id+'.json'),JSON.stringify(result,null,2));
  for(let f=1;f<frames;f++){
    const step=(centre[f]-centre[f-1])*(physical?1:-1);
    assert(step>.12 && step<.75,id+' projection jumped or reversed at '+f);
    if(physical)assert(upper[f]-upper[f-1]>1.24 && upper[f]-upper[f-1]<1.76);
  }
  if(physical){
    // Spring plunger drops by 63 scene units and also narrows by 7.6%.
    // At 240 px this moves the upper edge by just under twelve pixels.
    const expected=(63*.235+.076*55.5)*s/384;
    assert(Math.abs(upper.at(-1)-upper[0]-expected)<.32);
    assert(result.light[8]<result.light[0]*.78);
  }else{
    assert(Math.abs(centre[12]-(s-1)/2)<.18);
    for(let i=0;i<12;i++)assert(Math.abs(centre[i]+centre[24-i]-(s-1))<.32);
  }
  console.log(id,'frames',frames,'clear border',margin,'px','travel',rounded(centre.at(-1)-centre[0]));
  assert(margin>=2,'The optical tail touches an adjacent tile');
}
(async()=>{
  fs.mkdirSync(output,{recursive:true});
  for(const name of ['key-mode','jvm-power'])await inspect(name);
})().catch(err=>{console.error(err);process.exitCode=1;});
