// Diezel VH4 silver head. Measure the actual four passes in shaft space,
// then check the compressed runtime dial in panel space, including the
// two grazing views where paint on the wall comes into and out of view.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const id='vh-dial';
const {side:n}=require('./finishes.json')[id];
const root=path.resolve(__dirname,'../..');
const dir=path.join(root,'out/hardware');
const out=path.resolve(process.argv[2]||dir);
const offset=(f,x,y)=>4*((f%8)*n+x+((f>>3)*n+y)*n*8);
const pitch=384/n;
const rise=.18*(156-32);
const stops=[-135,-67.5,0,67.5,135];
const crossing=angle=>[-2,-1,0,1,2].map(step=>angle+step*360/64);
const views=[...stops,...crossing(-90),...crossing(90)];

async function sheet(file){
  const {data,info}=await sharp(file).ensureAlpha().raw().toBuffer({resolveWithObject:true});
  assert.equal(info.width,n*8);
  assert.equal(info.height,n*8);
  return data;
}

function inspect(f,[ink,body,spec,shadow],image) {
  const degrees=f*360/64-180;
  const sn=Math.sin(degrees*Math.PI/180),cs=Math.cos(degrees*Math.PI/180);
  let face=0,cx=0,cy=0,visible=0,heel=0,painted=0,inner=0;
  let cast=0,dx=0,dy=0,shine=0,sx=0,sy=0;
  let socket=0,metal=0,bore=0,edge=0;
  for(let y=0;y<n;y++)for(let x=0;x<n;x++){
    const p=offset(f,x,y);
    const X=(x+.5-n/2)*pitch,Y=(n/2-.5-y)*pitch;
    const u=X*cs+Y*sn,v=Y*cs-X*sn;
    const along=Y-rise*cs,across=X+rise*sn;
    const alpha=body[p+3]/255;
    const gloss=spec[p+1]*alpha;
    const shade=shadow[p+3]*(1-alpha);
    shine+=gloss;sx+=u*gloss;sy+=v*gloss;
    cast+=shade;dx+=u*shade;dy+=v*shade;
    // The screw sits below the grip face, surrounded by a dark recess.
    const r2=u*u+(v-21.24)**2;
    if(r2<10**2){socket+=image[p+1];bore++;}
    if(r2>21**2&&r2<29**2){metal+=image[p+1];edge++;}
    if(ink[p+3]<128)continue;
    painted++;
    // At the rolled edge the enamel reaches the silhouette. Its opacity
    // is relative to the covered subsamples, clipped by body on composition.
    assert(alpha>0&&(along>82||alpha>.99),'Paint outside grip in frame '+f);
    if(image[p+1]>136)visible++;
    if(along>=57&&along<65&&image[p+1]>200)inner++;
    if(along>=67&&along<=80){
      face++;cx+=across;cy+=along;
    }
    if(along>89)heel++;
  }
  const stats={frame:f,degrees,painted,visible,inner,face,heel,cx:cx/face,cy:cy/face,
    highlight:[sx/shine,sy/shine],shadow:[dx/cast,dy/cast],shine,
    socket:socket/bore,metal:metal/edge};
  assert(stats.metal>stats.socket+32,'Lost socket recess in frame '+f);
  assert(dx>0&&dy<0,'Shadow facing key in frame '+f);
  assert(sx<0&&sy>0,'Moving key light in frame '+f);
  assert(face>135&&visible>painted*.67,'Missing index in frame '+f);
  assert(inner>56,'Short index in frame '+f);
  assert(Math.abs(stats.cx)<.65&&Math.abs(stats.cy-73.5)<.8,'Moving index in frame '+f);
  if(cs>=0)assert.equal(heel,0,'Paint showing through back wall in frame '+f);
  if(cs<-.63)assert(heel>70,'Missing return down wall in frame '+f);
  return stats;
}

async function render(image,frame) {
  const degrees=frame*360/64-180;
  const tile=await sharp(image,{raw:{width:n*8,height:n*8,channels:4}})
    .extract({left:(frame%8)*n,top:(frame>>3)*n,width:n,height:n}).png().toBuffer();
  const rotated=await sharp(tile).rotate(degrees,{background:'#00000000'}).png()
    .toBuffer({resolveWithObject:true});
  const margin=(rotated.info.width-n)>>1;
  return sharp(rotated.data).extract({left:margin,top:margin,width:n,height:n}).png().toBuffer();
}

async function readability(tile,degrees,size) {
  const data=await sharp(tile).resize(size).ensureAlpha().raw().toBuffer();
  const a=degrees*Math.PI/180;
  const x0=size*(.5+75*Math.sin(a)/384),y0=size*(.5-(rise+75*Math.cos(a))/384);
  let peak=0;
  for(let y=Math.floor(y0)-1;y<=Math.floor(y0)+1;y++)
    for(let x=Math.floor(x0)-1;x<=Math.floor(x0)+1;x++){
      const i=4*(x+y*size);
      peak=Math.max(peak,data[i+1]*data[i+3]/255);
    }
  assert(peak>118,'Index unreadable at '+degrees+'° and '+size+' px');
  return peak;
}

(async()=>{
  const passes=[];
  for(const name of ['index','body','specular','shadow'])
    passes.push(await sheet(path.join(dir,'passes',id,name+'.webp')));
  const image=await sheet(path.join(root,'hardware/art/parts',id+'.webp'));
  const poses=[],tiles=[];
  for(let f=0;f<64;f++){
    const stats=inspect(f,passes,image);
    const tile=await render(image,f);
    const i=views.indexOf(stats.degrees);
    if(i>=0)tiles.push({input:tile,left:(i%5)*n,top:Math.floor(i/5)*n});
    for(const size of [86,52])stats['peak'+size]=await readability(tile,stats.degrees,size);
    poses.push(stats);
  }
  for(const p of poses){
    const next=poses[(p.frame+1)%64];
    assert(Math.abs(p.shine/next.shine-1)<.16,'Reflection jump after '+p.frame);
  }
  const maxAxisError=Math.max(...poses.map(p=>Math.abs(p.cx)));
  const minPeak=field=>Math.min(...poses.map(p=>p[field]));
  const summary={maxAxisError,full:minPeak('peak86'),reduced:minPeak('peak52')};
  fs.mkdirSync(out,{recursive:true});
  const strip=Buffer.from(`<svg width="${n*5}" height="${n*3}">
    <rect width="100%" height="100%" fill="#d5d4d2"/>
    ${[0,1,2].map(j=>`<rect x="0" y="${(j+.384)*n}" width="100%" height="${.232*n}" fill="#242329"/>`).join('')}
  </svg>`);
  const plate=await sharp(strip).composite(tiles).png().toBuffer();
  for(const size of [n,149,86,52]){
    const suffix=size===n?'':'-'+size;
    await sharp(plate).resize(size*5).png().toFile(path.join(out,id+'-stops'+suffix+'.png'));
  }
  fs.writeFileSync(path.join(out,id+'-stops.json'),JSON.stringify({views,summary,poses},null,2)+'\n');
  console.log(poses.length,'poses, peak lateral offset and minimum white levels',summary);
})().catch(err=>{console.error(err);process.exitCode=1;});
