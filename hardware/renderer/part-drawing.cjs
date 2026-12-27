// A large, transparent studio negative of one actual 3D part. Shadow,
// pigment, screen reflection and paint can all be switched off separately.
// Example: node part-drawing.cjs compact-grip 0 864
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const {execFileSync}=require('node:child_process');
const sharp=require('sharp');
const {writePsdBuffer,readPsd,initializeCanvas}=require('ag-psd');
const profiles=require('./finishes.json');
const {compose}=require('./compose.cjs');
const root=path.resolve(__dirname,'../..');
const output=path.join(root,'out/drawings/parts');
const renderer=path.join(root,'out/hardware',process.platform==='win32'?'render.exe':'render');
initializeCanvas(()=>{throw Error('Use RGBA buffers');},(width,height)=>({width,height,data:new Uint8ClampedArray(width*height*4)}));
const byte=x=>Math.round(Math.max(0,Math.min(x,255)));
function plates(raw,finish){
  const [shadow,cap,mark,spec]=raw.map(a=>new Uint8ClampedArray(a));
  for(let i=0;i<shadow.length;i+=4){
    const j=i+3;
    shadow[j]=byte(shadow[j]*finish.shadow);
    mark[j]=byte(mark[j]*finish.index);
    const strength=finish.highlight*(1-mark[j]/255*.96);
    for(let k=i;k<j;k++){
      cap[k]=byte(cap[k]*finish.tint[k-i]);
      spec[k]=byte(spec[k]*strength);
    }
    spec[j]=cap[j]?255:0;
  }
  return [shadow,cap,spec,mark];
}
function verify(bytes,ref){
  const {children}=readPsd(bytes,{useImageData:true,skipThumbnail:true,skipCompositeImageData:true});
  assert.equal(children.length,4);
  const [shadow,cap,spec,mark]=children.map(it=>it.imageData.data);
  assert(children[2].clipping && children[2].blendMode==='screen' && children[3].clipping);
  let worst=0,light=0,line=0,coverage=0,silhouette=0;
  for(let i=0;i<ref.length;i+=4){
    const j=i+3,body=cap[j]/255,cast=shadow[j]/255*(1-body),a=body+cast;
    if(Math.abs(ref[j]-255*a)>1.51)silhouette++;
    if(a===0)continue;
    if(body>0 && mark[j])line++;
    if(body>0 && spec[i]+spec[i+1]+spec[i+2]>3)light++;
    coverage++;
    for(let k=i;k<j;k++){
      const lit=cap[k]+(1-cap[k]/255)*spec[k]*spec[j]/255;
      const paint=lit+(mark[k]-lit)*mark[j]/255;
      const color=body*paint+cast*shadow[k];
      worst=Math.max(worst,Math.abs(color-ref[k]*ref[j]/255));
    }
  }
  assert.equal(silhouette,0);assert(worst<2.8 && light>0,JSON.stringify({worst,light}));
  return {layers:children.map(c=>c.name),coverage,light,line,silhouette,worst:+worst.toFixed(3)};
}
async function bake(id,angle=0,n=864) {
  const profile=Object.hasOwn(profiles,id)&&profiles[id];
  assert(profile && Number.isInteger(n) && n>=192 && n<=1536);
  assert(Number.isFinite(angle) && Math.abs(angle)<=360);
  if(profile.columns)assert(angle>=0 && angle<=1);
  fs.mkdirSync(output,{recursive:true});
  const base=path.join(output,id+'-'+angle),dest=base+'.rgba';
  let raw;
  if(process.argv.includes('--from-layers')){
    // The full-size negative is already saved as lossless passes.
    // This route also respects hand edits made after the last offline bake.
    // Export the exact production pose, including the shaft-aligned
    // lighting on a rotary sheet. Never round a request to a nearby frame.
    const cols=profile.columns??8;
    const frame=cols===1?0:profile.columns?angle*(cols*cols-1):((angle+180)%360+360)%360*64/360;
    assert(profile.side===n && Number.isInteger(frame) && (cols!==1||angle===0),
      'Use a baked pose at native resolution');
    const left=frame%cols*n,top=Math.floor(frame/cols)*n;
    raw=[];
    for(const name of ['shadow','body','index','specular']){
      const file=path.join(root,'out/hardware/passes',id,name+'.webp');
      const sheet=sharp(file);
      const meta=await sheet.metadata();
      assert(meta.width===n*cols&&meta.height===n*cols,name+' sheet dimensions');
      const {data,info}=await sheet.extract({left,top,width:n,height:n}).ensureAlpha().raw().toBuffer({resolveWithObject:true});
      assert(info.width===n && info.height===n && info.channels===4,name+' format mismatch');
      raw.push(data);
    }
  }else{
    execFileSync(renderer,[id,dest,n,1,2,profile.samples??28,28,angle],{stdio:'inherit'});
    const data=fs.readFileSync(dest),len=n*n*4;
    assert.equal(data.length,len*4);
    fs.unlinkSync(dest);
    raw=[0,1,2,3].map(i=>data.subarray(i*len,(i+1)*len));
  }
  const result=compose(raw,profile);
  const imageData=data=>({width:n,height:n,data});
  const names=['01 · Тень','02 · Материал','03 · Отражения','04 · Метка'];
  const children=plates(raw,profile).map((plane,i)=>({
    name:names[i],left:0,top:0,right:n,bottom:n,clipping:i>=2,
    blendMode:i===2?'screen':'normal',imageData:imageData(plane)
  }));
  const doc={width:n,height:n,imageData:imageData(result),children};
  const bytes=writePsdBuffer(doc,{noBackground:true,generateThumbnail:false,trimImageData:false});
  const stats=verify(bytes,result);
  fs.writeFileSync(base+'.psd',bytes);
  await sharp(Buffer.from(result.buffer),{raw:{width:n,height:n,channels:4}}).png().toFile(base+'.png');
  fs.writeFileSync(base+'.json',JSON.stringify({id,angle,n,stats},null,2)+'\n');
  console.log(id,JSON.stringify(stats));
}
const [id,pose,dim]=process.argv.slice(2);
bake(id,Number(pose??0),Number(dim??864)).catch(err=>{console.error(err);process.exitCode=1;});
