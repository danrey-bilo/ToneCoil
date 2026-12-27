// Jet City JCA100H. Inspect every baked lighting pose, including the seam
// between the last and first frames. Run after atlas.cjs jet.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const {side:n}=require('./finishes.json').jet;
const root=path.resolve(__dirname,'../..');
const output=path.resolve(process.argv[2]||path.join(root,'out/hardware'));
const passes=path.join(root,'out/hardware/passes/jet');
const pitch=n/384;
const index=(x,y,j)=>4*(x+n*(j%8)+(y+n*(j>>3))*8*n);
sharp.concurrency(1);

async function sheet(file) {
  const {data,info}=await sharp(file).ensureAlpha().raw().toBuffer({resolveWithObject:true});
  assert.equal(info.height,n*8);
  assert.equal(info.width,n*8);
  return data;
}

function islands(mask) {
  const result=[];
  for(let k=0;k<mask.length;k++){
    if(!mask[k])continue;
    const stack=[k];
    mask[k]=0;
    let x=0,y=0,count=0;
    while(stack.length){
      const p=stack.pop();
      x+=p%n+.5-n/2;
      y+=n/2-.5-Math.floor(p/n);
      count++;
      for(const d of [1,-1,n,-n]){
        if(!mask[p+d])continue;
        stack.push(p+d);mask[p+d]=0;
      }
    }
    result.push({count,x:x/count/pitch,y:y/count/pitch});
  }
  return result.sort((a,b)=>b.count-a.count);
}

function inspect(data,j) {
  const [ink,body,specular,shadow,pixels]=data;
  const mask=new Uint8Array(n*n);
  const angle=j*Math.PI/32-Math.PI;
  const sn=Math.sin(angle),cs=Math.cos(angle);
  let lit=0,lightX=0,lightY=0,cast=0,shadowX=0,shadowY=0,area=0,bx=0,by=0;
  let line=0,spot=0,painted=0,margin=n;
  for(let y=0;y<n;y++)for(let x=0;x<n;x++){
    const i=index(x,y,j);
    if(pixels[i+3])margin=Math.min(margin,x,y,n-x-1,n-y-1);
    const X=(x+.5-n/2)/pitch,Y=(n/2-y-.5)/pitch;
    const wx=X*cs+Y*sn,wy=Y*cs-X*sn;
    const fill=body[i+3]/255;
    const gloss=specular[i+1]*fill;
    const shade=shadow[i+3]*(1-fill);
    const pigment=ink[i+3];
    lit+=gloss;lightX+=wx*gloss;lightY+=wy*gloss;
    cast+=shade;shadowX+=wx*shade;shadowY+=wy*shade;
    area+=fill;bx+=wx*fill;by+=wy*fill;
    if(pigment>127)mask[y*n+x]=1;
    if(pigment>225&&ink[i+1]>112){
      painted++;
      assert(fill>.99,'paint off the mould at '+j);
      if(pixels[i+1]>94){
        if(Y>76)spot++;
        else line++;
      }
    }
  }
  const pieces=islands(mask);
  assert.equal(pieces.length,2,'Pointer and its skirt dot must be intact at '+j);
  const [stripe,dot]=pieces;
  // Both wells share an axis in 3D. At this viewing angle the recessed
  // dot follows the skirt, 73.7 model units behind the crown pivot.
  const dotError=Math.hypot(dot.x-73.7*.065*sn,dot.y-85.2+73.7*.065*cs);
  const pose={frame:j,angle:j*360/64-180,margin,stripe,dot,dotError,line,spot,painted,
    radius:Math.sqrt(area/Math.PI)/pitch,centre:[bx/area,by/area],
    highlight:[lightX/lit,lightY/lit],shadow:[shadowX/cast,shadowY/cast],lit};
  assert(margin>=2,'Cut shadow at '+j);
  assert(Math.abs(stripe.x)<.65&&Math.abs(stripe.y-37)<1.1,'Pointer off axis at '+j);
  assert(dotError<.45,'Dot off axis at '+j);
  assert(line>290&&spot>13&&line+spot>=painted*.97,'Paint missing at '+j);
  assert(Math.abs(pose.radius-92.4)<.28&&Math.hypot(pose.centre[0],pose.centre[1]+5)<.3,'Skirt drift at '+j);
  assert(pose.highlight[0]<0&&pose.highlight[1]>0,'Spinning highlight at '+j);
  assert(pose.shadow[0]>0&&pose.shadow[1]<0,'Spinning shadow at '+j);
  return pose;
}

(async()=>{
  const data=[];
  for(const name of ['index','body','specular','shadow'])data.push(await sheet(path.join(passes,name+'.webp')));
  data.push(await sheet(path.join(root,'hardware/art/parts/jet.webp')));
  const poses=Array.from({length:64},(_,i)=>inspect(data,i));
  for(const p of poses){
    const next=poses[(p.frame+1)%poses.length];
    assert(Math.abs(p.lit/next.lit-1)<.20,'Light flicker at '+p.frame);
  }
  const maxDotError=Math.max(...poses.map(p=>p.dotError)),minMargin=Math.min(...poses.map(p=>p.margin));
  fs.mkdirSync(output,{recursive:true});
  fs.writeFileSync(path.join(output,'jet-dial.json'),JSON.stringify({maxDotError,minMargin,poses},null,2)+'\n');
  console.log(poses.length,'poses, spot projection error',maxDotError,'model units, min margin',minMargin);
})().catch(err=>{console.error(err);process.exitCode=1;});
