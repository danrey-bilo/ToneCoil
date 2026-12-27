// ENGL EPK-5. Check the inlay in shaft coordinates and render the E645
// stops from the actual WebP using the client's premultiplied interpolation.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const id='power-spear';
const {side:n}=require('./finishes.json')[id];
const root=path.resolve(__dirname,'../..');
const dir=path.join(root,'out/hardware');
const out=path.resolve(process.argv[2]||dir);
const scale=384/n;
const pixel=(f,x,y)=>4*((f%8)*n+x+((f>>3)*n+y)*n*8);

async function sheet(file){
  const {data,info}=await sharp(file).ensureAlpha().raw().toBuffer({resolveWithObject:true});
  assert.equal(info.width,n*8);
  assert.equal(info.height,n*8);
  return data;
}

function inspect(f,body,ink,runtime) {
  let length=0,diameter=0,cx=0,cy=0,area=0,bright=0;
  const widths=[];
  for(let y=0;y<n;y++){
    let row=0;
    for(let x=0;x<n;x++){
      const p=pixel(f,x,y);
      if(x===n/2)length+=body[p+3]*scale/255;
      if(y===n/2)diameter+=body[p+3]*scale/255;
      if(ink[p+3]<128)continue;
      const along=(n/2-y-.5)*scale;
      const across=(x+.5-n/2)*scale;
      assert(along>124&&along<152&&Math.abs(across)<12,'Paint outside tip at '+f);
      for(const offset of [2,-2,16*n,-16*n])
        assert.equal(body[p+4*offset+3],255,'Missing black border at '+f);
      if(runtime[p+1]>130)bright++;
      cx+=across;cy+=along;area++;row++;
    }
    if(row)widths.push(row);
  }
  cx/=area;cy/=area;
  // The inlay is on a steep slope. Its apparent length changes slightly
  // with the viewing angle. The pointed end must always be narrower.
  // The heel extends past the tip in depth by 77 units. The outer wall
  // runs for 45 units before turning into the shoulder of the boss.
  const angle=(f-32)*Math.PI/32;
  const wing=295.7+.072*77*Math.max(0,-Math.cos(angle));
  const boss=184.8+.072*45*Math.abs(Math.sin(angle));
  assert(Math.abs(length-wing)<1 && Math.abs(diameter-boss)<1.2,'Mould size at '+f);
  assert(area>150 && bright>area*.68,'Low paint contrast at '+f);
  assert(Math.abs(cx)<.7 && Math.abs(cy-137)<1.7,'Off-axis paint at '+f);
  assert(widths[2]+3<widths.at(-3),'Lost taper at '+f);
  return {frame:f,length,diameter,cx,cy,area,bright};
}

async function pose(data,degrees) {
  const frame=(degrees+180)*64/360;
  const first=Math.floor(frame),t=frame-first;
  const buf=Buffer.alloc(n*n*4);
  for(let y=0;y<n;y++)for(let x=0;x<n;x++){
    const a=pixel(first,x,y),b=pixel((first+1)%64,x,y),p=4*(y*n+x);
    const u=data[a+3]*(1-t),v=data[b+3]*t;
    if(u+v===0)continue;
    for(let i=0;i<3;i++)buf[p+i]=Math.round((u*data[a+i]+v*data[b+i])/(u+v));
    buf[p+3]=Math.round(u+v);
  }
  const turn=await sharp(buf,{raw:{width:n,height:n,channels:4}})
    .rotate(degrees,{background:'#00000000'}).png().toBuffer({resolveWithObject:true});
  const edge=(turn.info.width-n)>>1;
  return sharp(turn.data).extract({left:edge,top:edge,width:n,height:n}).png().toBuffer();
}

(async()=>{
  const pass=name=>sheet(path.join(dir,'passes',id,name+'.webp'));
  const body=await pass('body'),ink=await pass('index');
  const runtime=await sheet(path.join(root,'hardware/art/parts',id+'.webp'));
  const poses=Array.from({length:64},(_,i)=>inspect(i,body,ink,runtime));
  const stops=[-146,-73,0,73,146];
  const tiles=[];
  for(const [i,degrees] of stops.entries())tiles.push({input:await pose(runtime,degrees),left:i*n,top:0});
  // A neutral bench plate with the reflected lower rail for contrast.
  const plate=Buffer.from(`<svg xmlns="http://www.w3.org/2000/svg" width="${n*5}" height="${n}">
    <linearGradient id="metal" x2="0" y2="1">
      <stop stop-color="#7e7b77"/><stop offset=".44" stop-color="#dcdad4"/>
      <stop offset=".65" stop-color="#a7a5a3"/><stop offset=".79" stop-color="#858383"/>
      <stop offset=".84" stop-color="#a7a6a4"/><stop offset="1" stop-color="#c1c0bf"/>
    </linearGradient><rect width="100%" height="100%" fill="url(#metal)"/></svg>`);
  fs.mkdirSync(out,{recursive:true});
  await sharp(plate).composite(tiles).png().toFile(path.join(out,id+'-stops.png'));
  fs.writeFileSync(path.join(out,id+'-stops.json'),JSON.stringify({stops,poses},null,2)+'\n');
  console.log(poses.length,'poses, peak lateral offset',Math.max(...poses.map(p=>Math.abs(p.cx))),
    'model units, min visible inlay',Math.min(...poses.map(p=>p.bright)));
})().catch(err=>{console.error(err);process.exitCode=1;});
