// Static parts for the black/silver 60. Build the camera-aligned grip passes
// with sonic-grip.py. This packer never paints a substitute grip over them.
// Only transparent, precomputed WebP plates run in the player.
const sharp=require('sharp');
const path=require('node:path');
const {sqrt,hypot,min,max,abs,round,imul,pow}=Math;
const sq=x=>x*x;
const sat=x=>min(1,max(0,x));
const fall=(x,w)=>1/sq(1+sq(x/w));
const smooth=x=>sat(x)*sat(x)*(3-2*sat(x));
function grain(i,j,k=0){
  let h=imul(i,120649789)^imul(j,65349)^k;
  h=imul(h^(h>>>16),1090726559);
  h=imul(h^(h>>>15),171206575);
  return ((h^(h>>>15))>>>0)/2147483648-1;
}
const dark=(a=1)=>[3,3,5,a];
const metal=(v,a=1)=>[1.034*v+2,1.005*v,.929*v+1,a];
const strip=(x,r)=>1/(1+pow(x/r,8));
async function sheet(name,w,h,paint){
 const n=6,width=w*n,height=h*n;
 const p=Buffer.alloc(width*height*4);
 for(let y=0;y<height;y++)for(let x=0;x<width;x++){
   const k=4*(y*width+x);
   const v=paint((x+.5)/n-w*.5,(y+.5)/n,grain(x,y),grain(x>>1,y>>1,57));
   for(let c=0;c<4;c++)p[k+c]=round(255*sat(v[c]/(c===3?1:255)));
 }
 const out=path.join(__dirname,'../art/stock/sonic-'+name+'.webp');
 const info=await sharp(p,{raw:{width,height,channels:4}}).resize(width/2,height/2).webp({lossless:true,effort:5}).toFile(out);
 // A translucent cast shadow at an atlas edge creates a visible cut line.
 const {data,info:meta}=await sharp(out).ensureAlpha().raw().toBuffer({resolveWithObject:true});
 for(let j=0;j<meta.height;j++)for(let i=0;i<meta.width;i++){
    if(i>0&&i<meta.width-1&&j>0&&j<meta.height-1)continue;
    if(data[(j*meta.width+i)*4+3])throw Error(name+' reaches sprite boundary at '+i+','+j);
 }
 console.log(name,info.width,info.height,info.size,'clear edges');
}
function boot(x,y,g,a){
 const u=abs(x);
 let layer=dark(.33*strip(x-1.8,24)*fall(y-19,2)*(1-smooth((u-26)/5.5))*(1-smooth((y-20)/3))*(1-smooth((4-y)/3)));
 if(y>3&&hypot(x/25.65,max(0,y-11)/8.14)<1){
    const edge=sqrt(sat(1-sq(x/25.65)));
    const ref=y-6.31*edge;
    const rim=strip(ref-10.92,.8);
    const k=132+19*edge+50*fall(x+11,4.27)+38*fall(x-13.5,4.27)
      -63*fall(x+3,8.33)-83*fall(x-20.4,2.79)-77*fall(x+23,2.53)
      +rim*68+32*fall(ref-7.34,.57)-61*fall(y-6,4.92)
      +6.4*g+7.7*a;
    layer=metal(k);
    if(ref>11.8)layer=metal(24+14*edge+5*a);
 }
 return layer;
}

// Reduce contact-pass noise before cutting to the actual cabinet lid.
// The back edge of the lid is y = 39 and the grip origin is y = 13.45.
// Let the broad penumbra dissipate before the rounding of the front lip.
async function plate(dir,kind){
 const shadow=kind==='contact';
 const {data,info}=await sharp(path.join(dir,kind+'.png')).ensureAlpha().raw().toBuffer({resolveWithObject:true});
 const {width,height}=info;
 const k=width/400;
 if(k<2||k>8||!Number.isInteger(k)||height!==k*68)throw Error('Wrong projection for '+kind);
 if(shadow){
   const alpha=await sharp(data,{raw:info}).extractChannel(3).blur(k*.36).raw().toBuffer();
   for(let j=0;j<height;j++)for(let i=0;i<width;i++){
     const x=(i+.5)/k,y=(j+.5)/k,p=j*width+i;
     const mask=smooth((y-25.65)/6.7)*smooth((67-y)/8.4)*smooth((min(x,400-x)-1)/18);
     const weight=alpha[p]*mask;
     data[4*p]=7;data[4*p+1]=6;data[4*p+2]=7;
     data[4*p+3]=weight<1.6?0:round(sat((weight-1.6)/254)*248);
   }
 }
 const out=path.join(__dirname,'../art/stock/sonic-'+kind+'.webp');
 for(let i=0;i<data.length;i+=4){
   const x=(i/4)%width,y=Math.floor(i/(4*width));
   if((x===0||x===width-1||y===0||y===height-1)&&data[i+3])throw Error(kind+' touches the cut');
 }
 const meta=await sharp(data,{raw:info}).webp({lossless:true,effort:5}).toFile(out);
 console.log(kind,width,height,meta.size,'clear edges');
}
(async()=>{
 const dir=process.argv[2]||path.resolve(__dirname,'../../out/sonic');
 for(const piece of ['strap','buckle','heads','contact'])await plate(dir,piece);
 await sheet('boot',66,24,boot);
})().catch(err=>{console.error(err);process.exitCode=1;});
