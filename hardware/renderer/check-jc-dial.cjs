// JC-120 dial and vibrato selector. Check the cap's horizontal reflections
// in room coordinates and the black enamel in shaft coordinates.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const id='jc-dial';
const {side:n}=require('./finishes.json')[id];
const root=path.resolve(__dirname,'../..');
const dir=path.join(root,'out/hardware');
const out=path.resolve(process.argv[2]||dir);
const offset=(f,x,y)=>4*((f%8)*n+x+((f>>3)*n+y)*n*8);
const unit=384/n;
const views=[[-135,-67.5,0,67.5,135],[-52,-26,0,26,52]];

async function sheet(file){
  const {data,info}=await sharp(file).ensureAlpha().raw().toBuffer({resolveWithObject:true});
  assert.equal(info.width,n*8);
  assert.equal(info.height,n*8);
  return data;
}

function inspect(f,[ink,body,spec,shadow],image) {
  const degrees=f*360/64-180;
  const sn=Math.sin(degrees*Math.PI/180),cs=Math.cos(degrees*Math.PI/180);
  let painted=0,dark=0,cx=0,cy=0,area=0,cast=0,dx=0,dy=0;
  let wide=0,silk=0,resin=0;
  let flange=0,white=0,wx=0,wy=0;
  for(let y=0;y<n;y++)for(let x=0;x<n;x++){
    const p=offset(f,x,y);
    const X=(x+.5-n/2)*unit,Y=(n/2-.5-y)*unit;
    const u=X*cs+Y*sn,v=Y*cs-X*sn;
    const r2=X*X+Y*Y;
    const alpha=body[p+3]/255;
    const shade=shadow[p+3]*(1-alpha);
    area+=alpha;
    cast+=shade;dx+=u*shade;dy+=v*shade;
    // Measure the aluminium without ink, so the pointer passing through
    // a reflection cannot falsely suggest that the light source moved.
    if(r2>18**2&&r2<45**2){
      if(Math.abs(v)<.25*Math.abs(u))wide+=spec[p+1];
      if(Math.abs(u)<.25*Math.abs(v))silk+=spec[p+1];
    }
    if(r2>61**2&&r2<88**2)resin+=spec[p+1];
    if(ink[p+3]<128)continue;
    assert(alpha===1,'Floating mark in frame '+f);
    if(Y>62){
      // The centre of the return is 110.3 units lower than the cap.
      // Undo parallax before checking the two marks share a radius.
      const a=X-.073*110.3*sn,b=Y+.073*110.3*cs;
      assert(Math.abs(a)<4.5&&b>72&&b<91.5,'Misplaced flange inlay in frame '+f);
      flange++;wx+=a;wy+=b;
      if(image[p+1]>105)white++;
      continue;
    }
    assert(Math.abs(X)<5.4&&Y>14&&Y<61,'Ink outside pointer in frame '+f);
    painted++;
    cx+=X;cy+=Y;
    if(Y>=21&&Y<=45&&Math.abs(X)<=3&&image[p+1]<55)dark++;
  }
  const stats={frame:f,degrees,painted,dark,cx:cx/painted,cy:cy/painted,
    flange,white,wx:wx/flange,wy:wy/flange,
    skirt:2*Math.sqrt(area/Math.PI)*unit,glare:wide/silk,resin,shadow:[dx/cast,dy/cast]};
  assert(stats.glare>1.17,'Rotating aluminium reflection in frame '+f);
  assert(dx>0&&dy<0,'Shadow facing key in frame '+f);
  assert(painted>370&&dark>=129,'Missing pointer in frame '+f);
  assert(flange>76&&white>54,'Missing flange inlay in frame '+f);
  assert(Math.abs(stats.wx)<.65&&Math.abs(stats.wy-81.65)<1.1,'Misaligned inlay in frame '+f);
  assert(Math.abs(stats.cx)<.5&&Math.abs(stats.cy-37.55)<.65,'Off axis in frame '+f);
  assert(Math.abs(stats.skirt-184.64)<.24,'Skirt drift in frame '+f);
  return stats;
}

async function imageAt(image,degrees){
  const frame=(degrees+180)*64/360;
  const first=Math.floor(frame),t=frame-first;
  const buf=Buffer.alloc(n*n*4);
  for(let y=0;y<n;y++)for(let x=0;x<n;x++){
    const a=offset(first,x,y),b=offset((first+1)%64,x,y),p=4*(y*n+x);
    const u=image[a+3]*(1-t),v=image[b+3]*t;
    if(u+v===0)continue;
    for(let i=0;i<3;i++)buf[p+i]=Math.round((u*image[a+i]+v*image[b+i])/(u+v));
    buf[p+3]=Math.round(u+v);
  }
  const turned=await sharp(buf,{raw:{width:n,height:n,channels:4}})
    .rotate(degrees,{background:'#00000000'}).png().toBuffer({resolveWithObject:true});
  const edge=(turned.info.width-n)>>1;
  return sharp(turned.data).extract({left:edge,top:edge,width:n,height:n}).png().toBuffer();
}

async function proof(image){
  const tiles=[];
  for(const [row,angles] of views.entries())for(const [col,deg] of angles.entries()){
    const size=row===0?n:Math.round(n*62/65);
    const pad=(n-size)>>1;
    const input=await sharp(await imageAt(image,deg)).resize(size).png().toBuffer();
    tiles.push({input,top:row*n+pad,left:col*n+pad});
  }
  const base=Buffer.from(`<svg width="${5*n}" height="${2*n}">
    <path d="M0 0h${5*n}v${n}H0Z" fill="#394146"/>
    <path d="M0 ${n}h${5*n}v${n}H0Z" fill="#71653d"/>
  </svg>`);
  const plate=await sharp(base).composite(tiles).png().toBuffer();
  for(const size of [n,135,80]){
    const suffix=size===n?'':'-'+size;
    await sharp(plate).resize(size*5).png().toFile(path.join(out,id+'-stops'+suffix+'.png'));
  }
}

(async()=>{
  const passes=[];
  for(const name of ['index','body','specular','shadow'])
    passes.push(await sheet(path.join(dir,'passes',id,name+'.webp')));
  const image=await sheet(path.join(root,'hardware/art/parts',id+'.webp'));
  const poses=Array.from({length:64},(_,i)=>inspect(i,passes,image));
  const ratios=poses.map((p,i)=>p.resin/poses[(i+1)%64].resin);
  const delta=Math.max(...ratios.map(r=>Math.abs(r-1)));
  assert(delta>.002&&delta<.18,'Frozen or discontinuous side reflections');
  const summary={maxAxisError:Math.max(...poses.map(p=>Math.abs(p.cx))),
    minGlare:Math.min(...poses.map(p=>p.glare)),delta};
  fs.mkdirSync(out,{recursive:true});
  await proof(image);
  fs.writeFileSync(path.join(out,id+'-stops.json'),JSON.stringify({views,summary,poses},null,2)+'\n');
  console.log(poses.length,'poses, maximum lateral error, reflection contrast and change',summary);
})().catch(err=>{console.error(err);process.exitCode=1;});
