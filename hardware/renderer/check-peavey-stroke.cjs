// Inspect the saved optical passes without changing the displayed pose.
// The key sinks in a square bezel, the POWER paddle pivots about X.
const fs=require('node:fs'),path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const profiles=require('./finishes.json');
const root=path.resolve(__dirname,'../..');
const output=path.resolve(process.argv[2]||path.join(root,'out/atelier-checks'));
const rounded=x=>+Number(x).toFixed(3);
async function inspect(id,press){
  const {side:s,columns:n}=profiles[id],frames=n*n;
  const {data:raw,info}=await sharp(path.join(root,'hardware/art/parts/'+id+'.webp'))
    .ensureAlpha().raw().toBuffer({resolveWithObject:true});
  const body=await sharp(path.join(root,'out/hardware/passes',id,'body.webp')).ensureAlpha().raw().toBuffer();
  assert.equal(info.width,n*s);assert.equal(info.height,n*s);
  const rows=[],tiles=[];
  const edge=press?244:196;
  let margin=s;
  for(let f=0;f<frames;f++){
    const top=Math.floor(f/n)*s,left=f%n*s;
    const pos=(x,y)=>4*((top+y)*s*n+left+x);
    let centre=0,weight=0,light=0;
    for(let y=0;y<s;y++){
      const i=pos(s/2,y),a=body[i+3]/255;
      centre+=a*y;weight+=a;light+=raw[i+1]*a;
      for(let x=0;x<s;x++){
        if(raw[pos(x,y)+3])margin=Math.min(margin,x,y,s-x-1,s-y-1);
      }
    }
    const row=(y)=>body[pos(s/2,y)+3]/255;
    let a=0,b=s-1;
    while(a<s-1 && row(a)<.5)a++;
    while(b>0 && row(b)<.5)b--;
    const upper=a-.5+(1-row(a))-row(a-1),lower=b+.5-(1-row(b))+row(b+1);
    // Locate the brightest broad reflection, never include the bevel.
    let luminance=0,ySum=0;
    for(let y=a+9;y<=b-9;y++){
      for(let x=Math.floor(s*.423);x<s*.577;x++){
        const w=Math.max(0,raw[pos(x,y)+1]-42);
        luminance+=w;ySum+=y*w;
      }
    }
    rows.push({f,upper:rounded(upper),lower:rounded(lower),centre:rounded(centre/weight),
        light:rounded(light/weight),reflection:rounded(luminance?ySum/luminance:0)});
    const input=await sharp(raw,{raw:info}).extract({top,left,width:s,height:s})
      .resize(edge).flatten({background:'#ABA7A3'}).png().toBuffer();
    tiles.push({input,top:Math.floor(f/n)*edge,left:(f%n)*edge});
  }
  await sharp({create:{width:n*edge,height:n*edge,channels:3,background:'#131417'}})
    .composite(tiles).png().toFile(path.join(output,id+'.png'));
  const get=key=>rows.map(r=>r[key]);
  console.log(id,margin,get('centre'),press?get('upper'):get('reflection'),get('light'));
  fs.writeFileSync(path.join(output,id+'.json'),JSON.stringify({id,margin,rows},null,2));
  assert(margin>=2,'The optical tail touches an adjacent tile');
  return rows;
}
async function run(){
 fs.mkdirSync(output,{recursive:true});
 const key=await inspect('pv-key',true);
 const paddle=await inspect('pv-power',false);
 assert.equal(key.length,9);assert.equal(paddle.length,25);
 for(let i=1;i<key.length;i++){
    const delta=key[i].upper-key[i-1].upper;
    assert(delta>1.8 && delta<2.58,'Plunger edge jumped or reversed');
    assert(key[i].centre>key[i-1].centre);
 }
 const drop=key[8].upper-key[0].upper;
 const expected=(101*.243+107*.094)*profiles['pv-key'].side/384;
 assert(Math.abs(drop-expected)<.32);
 assert(key[8].light<key[0].light*.76);
 assert(key[6].light<key[0].light*.82);
 for(let i=1;i<paddle.length;i++){
    const delta=paddle[i-1].reflection-paddle[i].reflection;
    const movement=paddle[i-1].centre-paddle[i].centre;
    assert(delta>.03 && delta<7.6,'Paddle reflection jumped or reversed');
    assert(movement>.11 && movement<.41,'Paddle pivot reversed');
    const mirror=paddle[i].centre+paddle[24-i].centre;
    assert(Math.abs(mirror+1-profiles['pv-power'].side)<.075,'Pivot shifted');
 }
 console.log('Verified key travel, paddle pivot and moving reflection');
}
run().catch(err=>{console.error(err);process.exitCode=1;});
