// Standalone physical swatches. No source panel, cone, lettering or badge is
// used to build a tile. The same seed gives a periodic bolt of the same cloth.
const fs=require('node:fs');
const sharp=require('sharp');
const path=require('node:path');
const dir=path.join(__dirname,'../art/stock');
fs.mkdirSync(dir,{recursive:true});
const pi=Math.PI;
const frac=x=>x-Math.floor(x);
const mod=(n,d)=>(n%d+d)%d;
const sat=x=>Math.max(0,Math.min(x,1));
const byte=x=>Math.round(sat(x/255)*255);
const blend=(a,b,t)=>a+(b-a)*t;
const wave=v=>Math.sin(2*pi*v);
const spike=(v,q)=>Math.exp(-v*v/q);
const side=512;
// Balanced runs prevent bright lines and texture seams when zooming.
const fabrics={
  onyx:    {n:64,m:64,warp:[33,33,33],weft:[23,24,24],width:.86,depth:.39},
  bone:    {n:48,m:48,warp:[207,193,164],weft:[142,134,119],width:.95,depth:.37},
  flax:    {n:48,m:48,warp:[183,168,143],weft:[171,156,135],width:.86,depth:.48},
  charcoal:{n:64,m:64,warp:[41,42,44],weft:[28,28,30],width:.86,depth:.49},
  reed:    {n:36,m:36,warp:[114,93,66],weft:[90,76,58],width:.73,depth:.46},
  frost:   {n:48,m:48,warp:[186,177,154],weft:[117,110,99],width:.93,depth:.48},
  jazz:    {n:40,m:40,warp:[116,116,117],weft:[80,81,84],width:.66,depth:.48}
};
function cloth(seed,id,p) {
  function random(){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/4294967296-.5;}
  const picks=Array.from({length:p.n},random);
  const ends=Array.from({length:p.m},random);
  const irregularity=id==='jazz'?.04:id==='flax'?.24:.12;
  const strand=(cross,along,width,shift,over,swatch,dy,light)=>{
    const normal=cross/(width*.5);
    const cap=Math.sqrt(Math.max(0,1-normal*normal));
    const helix=wave(normal*1.71+along+shift)*.074 +wave(normal*8+shift+along*2)*.036;
    const k=(.65+cap*.4-normal*.162 + wave(along*.5)*.064+helix)*
      (1-p.depth*(1-over))*(1+shift*.16+dy*.19)*light;
    return [swatch[0]*k,swatch[1]*k,swatch[2]*k,sat((1-Math.abs(normal))*5+.4)];
  };
  return (x,y)=>{
    let u=x/side*p.n,v=y/side*p.m;
    u+=irregularity*(.275*wave(y*2/side)+.17*wave(7*y/side+u*2/p.n));
    v+=irregularity*(.286*wave(x*3/side)+.156*wave(8*x/side+v*2/p.m));
    const i=Math.round(u),j=Math.round(v);
    const a=picks[mod(i,p.n)],b=ends[mod(j,p.m)];
    const tx=u-i-a*irregularity*.56,ty=v-j-b*irregularity*.61;
    const raised=.5+.5*Math.cos(pi*u)*Math.cos(pi*v);
    let lamp1=1,lamp2=1;
    if(id==='bone'){lamp1=i%3===0?1.18:.82;lamp2=j%4===0?.85:1.04;}
    if(id==='flax'){lamp1=i%4<2?1.16:.79;lamp2=j%6===0?1.2:.98;}
    if(id==='reed'){lamp1=i%3?1.04:.75;lamp2=j%4?1.11:.79;}
    if(id==='frost'){
      lamp1=i%4===0?1.1:.84;
      lamp2=j%4===0?1.67:j%2===0?.97:.68;
      if(j%4===0)lamp2+=spike(wave(u*.5),.08)*.33;
    }
    const a0=strand(tx,v,p.width+a*irregularity,a,raised,p.warp,random(),lamp1);
    const b0=strand(ty,u,p.width+b*irregularity,b,1-raised,p.weft,random(),lamp2);
    const top=raised>=.5?a0:b0,under=raised>=.5?b0:a0;
    const alpha=top[3]+(1-top[3])*under[3];
    // Transparent spaces reveal the cone behind the thread intersections.
    if(!alpha)return [0,0,0,0];
    const t=top[3]/alpha;
    return [blend(under[0],top[0],t),blend(under[1],top[1],t),blend(under[2],top[2],t),255*alpha];
  };
}
function grille(x,y){
  // Half-pitch staggering and a narrow stamped bevel. A matte highlight on
  // the lower inside edge is opposite the direction of the incident light.
  const row=Math.round(24*y/side);
  const a=frac(x*20/side+row*.5+.5)-.5,b=(y*24/side-row)*.8660254038;
  const r=Math.hypot(a,b);
  const n=(b*.89+a*.46)/Math.max(.00001,r);
  const d=r-.392;
  const under=sat((d+.025)*63);
  const level=46-10*wave(x*27/side)*wave(y*23/side)+spike(d-.017,.00039)*(4+44*n)
    +spike(d-.045,.000136)*(-10-9*n)+spike(d+.01,.000093)*24;
  return [level,level+.5,level+3,under*255];
}
async function render(name,fn) {
  const values=Buffer.alloc(side*side*4);
  for (let y=0;y<side;y++)for(let x=0;x<side;x++){
    let r=0,g=0,b=0,a=0;
    for(const dy of [.25,.75])for(const dx of [.25,.75]){
      const [i,j,k,p]=fn(x+dx,y+dy);
      r+=i*p;g+=j*p;b+=k*p;a+=p;
    }
    const at=(x+y*side)*4;
    if(a){values[at]=byte(r/a);values[at+1]=byte(g/a);values[at+2]=byte(b/a);}
    values[at+3]=byte(a/4);
  }
  await sharp(values,{raw:{width:side,height:side,channels:4}}).webp({quality:95,alphaQuality:94,effort:5})
    .toFile(path.join(dir,'fabric-'+name+'.webp'));
}
async function main(){
  for(const [key,def] of Object.entries(fabrics))await render(key,cloth(1732448,key,def));
  await render('steel',grille);
}
main().catch(error=>{console.error(error);process.exitCode=1;});
