// Bake small cast parts once. No material sampling or full-frame blending at idle.
// node hardware/renderer/compact-fittings.cjs out/fittings metal-zone
'use strict';
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const {render,shell,grain,field,bell,unit,step,rounded}=require('./compact-cast.cjs');
const {abs,min,max}=Math;
const art=path.resolve(__dirname,'../art/stock');
sharp.concurrency(1);
const [source,slug='metal-zone']=process.argv.slice(2);
assert(['metal-zone','od-1','ds-1'].includes(slug));
const paint=shell[slug];

// The return under the radiused toe is a separate face. It sits behind the rolled
// edge, just ahead of the die casting. It has a shorter projected depth at the stop.
function apron(x,y){
  const u=x-540, v=y-1710, seed=paint.seed+50;
  const [d,nx,ny]=rounded(u,v+36,932.54,147,35.75);
  if(d<-.6)return;
  const top=step(-48,-34,v), end=step(31,38,v);
  const texture=(field(x,y,1.79,seed)*5.62+grain(1.7*x,1.7*y,seed+1)*4.37)*(paint.silver?.61:1);
  const edge=(.098-.068*nx)*bell((d-16)/8)*step(.98,.13,abs(ny))*(.78+.22*step(8,-33,v));
  const gloss=.131*bell((u+285+.21*v)/302)+.054*bell((u-265)/177);
  const flash=step(33,15,v)*(.018-.024*nx)*field(x*.5,y,3.8,seed+85);
  const shadow=bell((x-542)/(paint.silver?64:87))*step(-5,21,v);
  const light=gloss+edge+flash+.012*field(x,y,4.8,seed+2);
  const shade=.249+.384*end+.024*step(-1,32,v)+.45*shadow+.424*step(10,0,d);
  const k=paint.metallic?1.05:.46;
  const f=paint.body.map((v,i)=>v*(1-shade)+paint.depth[i]*shade+
    (paint.foil[i]-v)*k*light*(1-.67*shadow)*(1-.57*end)+texture);
  return [...f,unit(.5+d)*top];
}

// Difference between the softbox at the two stops. Only one RGBA pass
// is needed. A positive signed lobe adds light, a negative one flags it.
function lobe(x,y){
  const u=x-540, v=y-1157;
  const taper=step(622,1695,y)*1.3;
  const [d,nx,ny]=rounded(u,v,930+2*taper,1121,36);
  if(d<1)return;
  const [pad]=rounded(x-544,y-1374,853,557,24);
  const worn=field(x,y,2,paint.seed+5);
  const fine=grain(x*1.5,y*1.5,paint.seed+6);
  const k=d+.6*worn+.31*fine;
  const rim=bell((k-14)/6.7);
  const roll=bell((k-18.42)/3)-bell((k-12.65)/3.2);
  const broad=bell((u+177+.11*v)/232);
  const edge=(.63-.29*ny-.15*nx);
  const gloss=roll*edge*(.23+.065*worn+.025*fine)+
    rim*(.154*ny-.116*nx+.081*broad);
  const ward=step(576,1650,y);
  const back=step(2,26,d)*step(1,-2,pad);
  // A warm die-cast surface reflects the softbox across the entire radius.
  // Flag the upper shoulder gently. A deep black lobe here would look like
  // a second seam stamped into the yellow paint.
  const rolloff=gloss<0 ? (paint.silver?.162:paint.orange?.23:1) : 1;
  let c=rolloff*gloss+.052*back*broad*bell((v+269)/369);
  c-=(paint.silver?.056:paint.orange?.074:.114)*back*bell((u-185)/375)*ward;
  c+=.082*bell((pad+4.3)/2.56)*(y<1360?-1:1);
  // Rubber is broad and diffuse, the crest is satin, the pocket stays dark.
  c+=step(0,6,pad)*(.048*bell((u+202-.39*v)/370)-.134*bell((u-348)/358));
  c*=step(1,4,d);
  if(abs(c)<.0025)return;
  return c>0?[235,238,245,unit(c)]:[6,5,4,unit(-c)];
}

function stopper(x,y){
  const u=(x-540)/(paint.silver?.73:1);
  const v=y-1748;
  const bore=step(56,44,abs(u))*step(-19,-8,v);
  const contact=bell((u-4)/69)*.68+.24*bell((u-21)/80);
  const cut=step(126,107,abs(u))*step(1759,1757,y);
  return [paint.silver?69:paint.orange?56:9,paint.silver?34:paint.orange?13:7,6,unit(.64*bore+.54*contact*step(-35,-2,v))*cut];
}

// Contact falloff in the two narrow gaps under the side of the tread.
// Zero outside the actual metal silhouette, including through the jack.
function jointShade(x,y,left){
  const u=left?75-x:x-1005;
  const v=abs(y-678);
  const mid=paint.orange?(left?738:731):(left?751:758);
  const pin=step(44,37,v)*step(12,1,u)*.48;
  const nut=step(79,67,abs(y-mid))*step(left?23:26,0,u)*.46;
  const gap=.32*bell((y-(paint.orange?708:716))/14)*step(26,3,u)*step(698,724,y);
  return [9,7,5,unit(pin+nut+gap)*step(-4,1,u)];
}

async function part(input,name,w,h){
  const file=path.join(source,input+'.png');
  const {data,info}=await sharp(file).ensureAlpha().raw().toBuffer({resolveWithObject:true});
  const k=info.width/w;
  assert(k>=2 && k<=6 && Number.isInteger(k) && h*k===info.height,name);
  for(let i=3;i<data.length;i+=4){
    const x=(i>>2)%info.width, y=Math.floor((i>>2)/info.width);
    if(!x||!y||x+1===info.width||y+1===info.height)
      assert(!data[i],name+' boundary '+x+','+y);
  }
  const bytes=await sharp(data,{raw:info}).webp({lossless:true,effort:5}).toBuffer();
  const packed=await sharp(bytes).ensureAlpha().raw().toBuffer();
  for(let i=3;i<data.length;i+=4)if(data[i]||packed[i])
    assert(data.readUInt32LE(i-3)===packed.readUInt32LE(i-3),'WebP '+name);
  fs.writeFileSync(path.join(art,slug+'-'+name+'.webp'),bytes);
  console.log(name,info.width,info.height,bytes.length);
}

(async()=>{
  fs.mkdirSync(art,{recursive:true});
  if(!process.argv.includes('--finish-only')){
    for(const side of ['left','right']){
      await part(side+'-axis',side+'-axis',140,270);
      await part(side+'-socket',side,140,270);
    }
    await part('thumb','thumb',196,150);
    await part('bush','bush',196,150);
  }
  await render(slug+'-apron',[60,1660,960,110],apron,2,97);
  for(const [side,x] of [['left',43],['right',995]]){
    await render(slug+'-'+side+'-joint',[x,625,42,225],(u,v)=>jointShade(u,v,side==='left'),2,98);
  }
  await render(slug+'-shade',[405,1694,270,78],stopper,2,99);
  await render(slug+'-glint',[60,574,960,1162],lobe,1.5,95);
})().catch(err=>{console.error(err);process.exitCode=1;});
