// Registered stock for the straight 1960B. Keep the unassembled shell
// source, the model badge and the grille independent of the four cones.
// No tile repetition, image filters or thread calculations at runtime.
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const {abs,sin,cos,min,max,sqrt,round}=Math;
const {script,seed,noise,peak,sq,sat,smooth,ramp,byte,tau}=require('./cabinet-stock.cjs');
sharp.concurrency(1);
const base=path.join(__dirname,'../sources/satch-60/marshall-1960b-cloth.png');
const stock=path.join(__dirname,'../art/stock');
const output=name=>path.join(stock,'s60-'+name+'.webp');
// The lower welt is round. The supplied case art had a shadow belonging
// to the gold plate baked into one short length. Sweep the same measured
// ivory profile across the entire rail. The plate owns its shadow now.
function lowerWelt(){
 const w=1034,h=17,start=111;
 const pixels=Buffer.alloc(w*h*4);
 const p=[6,36,202,251,246,248,247,245,226,180,99,66,103,103,83,81,94,105,72,48];
 for(let i=0;i<w;i++){
   const x=i+start;
   const shift=.205*noise(x*.007,3,471)+.132*sin(x*.008)+.067*noise(x*.037,4,43);
   const roll=.97+.014*noise(.008*x,3,114)+.012*sin(.0067*x);
   for(let j=0;j<h;j++){
     const a=j+1+shift,k=Math.floor(a);
     const trim=ramp(j,9,13);
     const level=(p[k]+(a-k)*(p[k+1]-p[k]))*roll+seed(i,j,192)*2.1+
        trim*(noise(x*.16,j*.72,12)*9.4+seed(i,j,571)*5.8);
     const off=4*(j*w+i);
     pixels[off]=byte(level*1.022);
     pixels[off+1]=byte(level*1.006);
     pixels[off+2]=byte(level*.984);
     pixels[off+3]=byte(255*ramp(i,-1.4,4)*ramp(i,w-2,w-9)*ramp(j,h,h-2)*(1-ramp(j,9,12)*ramp(i,137,159)));
   }
 }
 return {input:pixels,raw:{width:w,height:h,channels:4},left:start,top:1114};
}
// Printed gold strip in its own black seat. Keep the vertical catchlight,
// parallel brush marks and screen print independent of the textile.
async function plaque(){
 const letters=path.join(__dirname,'../sources/satch-60/1960.svg');
 const w=1136,h=396;
 const sheet=Buffer.alloc(w*h*4);
 for(let y=0;y<h;y++)for(let x=0;x<w;x++){
   const u=x/w,v=y/h,i=(y*w+x)*4;
   const d=Math.min(x,y,w-x-1,h-y-1);
   const stripe=.024*seed(1,y,49)+.023*noise(x*.007,y*.75,719)
       +.018*noise(x*.033,y*.869,476)+.023*seed(x,y,0);
   const reflection=.172*peak(u+.02*v-.779,.292)+.071*peak(u-.18,.135);
   const edges=.03*peak(v-.012,.093)-.028*peak(v-.98,.113);
   const plate=.938+stripe+reflection+edges-.066*peak(u-.04,.085);
   const bevel=Math.min(.99,peak(y-7,4)+.56*peak(x-7,3.8)+.33*peak(x-w+5,4));
   const surround=12.4+7.5*seed(x,y,95)+5.6*noise(x*.04,y*.03,78)+bevel*48;
   const metal=Math.min(x-28,w-29-x,y-28,h-29-y);
   const inner=metal<0?0:1+.17*peak(metal,3.8);
   const rgb=metal<0 ? [surround,surround*.95,surround*.94] :
    [211*plate*inner,181*plate*inner,124*plate*inner];
   for(let c=0;c<3;c++)sheet[i+c]=byte(rgb[c]);
   const corner=Math.hypot(Math.min(x,w-1-x,9)-9,Math.min(y,h-1-y,9)-9);
   sheet[i+3]=byte(255*ramp(corner,10.5,8.5)*ramp(d,-1,1));
 }
 const coat=await sharp(sheet,{raw:{width:w,height:h,channels:4}}).resize(w/2,h/2)
     .webp({quality:95,effort:5}).toFile(output('plate'));
 const legend=await sharp(letters).blur(2.03).extend({top:28,bottom:28,left:28,right:28,background:'#0000'})
     .webp({lossless:true,effort:5}).toFile(output('print'));
 console.log('brushed gold, legend',coat.size,legend.size);
}
// Contact and warm grazing reflection live under the removable plate.
// Offset along the same down/right direction as the script and cables.
async function plaqueShadow(){
 const w=148*4,h=61*4;
 const rgba=Buffer.alloc(w*h*4);
 const fall=x=>Math.exp(-x*x);
 for(let y=0;y<h;y++)for(let x=0;x<w;x++){
   const u=(x+.5)/4-6,v=(y+.5)/4-4;
   const body=Math.max(0,Math.abs(u-68.65)-67.54);
   const edge=Math.max(0,Math.abs(v-24.79)-23.48);
   const tight=.63*fall(body/.84)*fall(edge/1.26);
   const loose=.43*fall(Math.max(0,Math.abs(u-69.32)-66.85)/2.6)
       *fall(Math.max(0,Math.abs(v-25.48)-23.06)/2.56);
   const shade=(1-tight)*loose+tight;
   const glint=.178*ramp(u,-4,8)*ramp(u,141,127)*fall((v-52.6)/3.08);
   const alpha=shade+(1-shade)*glint;
   const f=alpha>0?(1-shade)*glint/alpha:0;
   const i=4*(w*y+x);
   rgba[i]=byte(11+146*f);rgba[i+1]=byte(7+89*f);rgba[i+2]=byte(6+39*f);
   rgba[i+3]=byte(255*alpha);
 }
 await sharp(rgba,{raw:{width:w,height:h,channels:4}}).resize(w/2,h/2)
  .webp({lossless:true,effort:4}).toFile(output('shade'));
}
// Sealed birch in the opening. The sparse pores of the veneer run across
// the whole board, whereas the paint roll varies on a much smaller scale.
// The lens views this once over the full 1000 by 1000 cabinet, without tiles.
async function plywood(){
 const w=1984,h=1984,p=Buffer.alloc(w*h*3);
 for(let j=0;j<h;j++)for(let i=0;i<w;i++){
   const x=i/w*1254,y=j/h*1254;
   if(x<101||x>1153||y<102||y>1127)continue;
   const uneven=noise(x*.0054,y*.011,816)+.4*noise(x*.012,y*.03,78);
   const v=y+1.79*uneven+.88*sin(.004*x+.0113*y);
   const bands=noise(x*.003,v*.047,11)+.54*noise(x*.013,v*.165,39);
   const pores=noise(x*.037,v*.66,18);
   const under=noise(x*.106,v*.242,17);
   const roll=noise(x*.388,y*.441,13);
   const rough=noise(x*.97,y*1.04,48);
   const fibre=seed(i,j,194);
   const pits=peak(pores+.81,.11)*ramp(under,-.32,.56);
   const sheen=max(0,.29*roll+.67*rough+.51*fibre+.22*under);
   const light=20.15+1.38*bands+.65*uneven+1.95*pores+1.4*under+1.99*roll
     +1.66*rough+2.42*fibre-7.5*pits+8.7*sheen*sheen;
   const n=(j*w+i)*3;
   p[n]=byte(light*1.023+.52*bands);p[n+1]=byte(light);p[n+2]=byte(light*.976+.27*under);
 }
 const info=await sharp(p,{raw:{width:w,height:h,channels:3}})
   .webp({quality:91,effort:5}).toFile(output('board'));
 console.log('birch',info.size);
}
// Low moulded stacking cups, seen edge-on behind the rounded front rail.
async function cups(){
 const w=1254*4,h=16*4,p=Buffer.alloc(w*h*4);
 for(const [x0,x1,top,key] of [[113,267,37.42,107],[987,1141,37.14,415]]){
  for(let i=4*(x0-6);i<4*(x1+6);i++)for(let j=0;j<h;j++){
   const x=(i+.5)/4,y=33+(j+.5)/4;
   const dx=min(x-x0,x1-x);
   const a=noise(.143*x,2,key),b=noise(.031*x,4,key);
   const lift=top+4.81*sq(1-ramp(dx,0,10))+.078*a+.062*b;
   const edge=y-lift,t=(x-x0)/(x1-x0);
   const shine=peak(edge-.76,.59)*(.78+.18*b)+.37*peak(edge-1.6,1.3);
   const lip=27+4.6*b+4.2*a+4.1*seed(i,j,key)+6.2*sin(12*t);
   const k=lip+shine*(45+32*sin(t*4.86+.71)+27*peak(t-.87,.063))
      +17.4*peak(edge-4.19,.66)-10.8*peak(dx-9.2,2.1);
   const n=(j*w+i)*4;
   p[n]=byte(k);p[n+1]=byte(k*.996);p[n+2]=byte(k*.978);
   p[n+3]=byte(255*ramp(edge,-.47,.45)*ramp(dx,0,1.44));
  }
 }
 await sharp(p,{raw:{width:w,height:h,channels:4}}).resize(w/2,h/2)
  .webp({lossless:true,effort:3}).toFile(output('cups'));
}
// Shape, raised edge, polished face and cast are reconstructed from the
// local vector, using the same optical scale as the cabinet. No shadows
// or highlights from the old baffle are baked into the grille.
async function housing(){
 const src=sharp(base);
 const meta=await src.metadata();
 assert(meta.width===1254 && meta.height===1254 && meta.hasAlpha);
 await plaque();
 await plaqueShadow();
 await cups();
 await script(path.join(__dirname,'../sources/satch-60/script.svg'),output);
 // The backing is open, including the area behind the old script. Keep
 // a subpixel rabbet to cover both the textile and the board at any zoom.
 const aperture='<svg xmlns="http://www.w3.org/2000/svg" width="1254" height="1254">'+
   '<path d="M113 116H1141L1140.6 1114.7H112.2Z" fill="#fff"/></svg>';
 const shell=await src.composite([{input:Buffer.from(aperture),blend:'dest-out'},lowerWelt()])
   .webp({lossless:true,effort:5}).toFile(output('shell'));
 console.log('frame',shell.size);
}
// Work in the 1254-pixel lens coordinate system. The first pair of
// warp strands comes up between two staggered wefts. Uneven tension
// across the full width keeps the rows straight without a perfect grid.
function point(x,y,i,j,pixels){
 const a=noise(x*.0063,y*.0039,157),b=noise(x*.0054,y*.0088,613);
 const speck=seed(i,j,241);
 const fibre=seed(i,j,37);
 const nx=x+.96*a+.24*noise(.034*x,.021*y,983)+.062*noise(.34*x,.27*y,168);
 const ny=y+.92*b+.36*noise(.012*x,.067*y,216)+.081*noise(.266*x,.167*y,559)
   +.68*cos((x-516)*.0053);
 const u=nx*(145/1033),v=ny*(246/1003);
 const n=round(v),odd=(n&1)*.5;
 const col=u-odd;
 const m=round(col);
 const s=seed(m,n,4203);
 const twist=sin(tau*(u+v*.5)+.57*s);
 const dx=col-m+.035*twist+.012*s;
 const dy=v-n+.055*sin(tau*(u-odd)+.41*s)+.018*fibre;
 const raised=peak(dx,.304);
 const ridge=dy+.26*dx;
 // A dark pair of taut, lightly twisted running strands. Shading
 // alternates at the crossings and is soft at the selvedges.
 const warp=u*2+.047*twist;
 const offset=warp-round(warp);
 const cord=abs(offset)-.178+.017*cos(3.12*v);
 const longitudinal=(22.1+3.1*speck+3.9*fibre-7.9*cord+14.2*peak(cord+.061,.067))
   *(.84+.15*cos(tau*(v*.5+odd))+.085*noise(u*.46,v*1.7,210));
 const body=14.9+3.25*speck;
 const twine=body+(longitudinal-body)*(1-ramp(abs(cord),.093,.218));
 // The bent yarn faces a warm strip above the photographer. The top
 // fibres pick up a broken glint, not white circles in a punched sheet.
 const pass=1-ramp(abs(ridge),.214,.427);
 const visible=pass*(1-ramp(abs(dx),.286,.492));
 const crossing=peak(ridge+.05,.323);
 const twin=peak(abs(ridge+.08)-.102,.067);
 const trough=peak(ridge-.204,.216);
 const lint=noise(1.34*x,.73*y,65);
 const gleam=peak(ridge+.163+.47*dx,.137)*peak(dx+.037,.264);
 const yarn=21.5+3.44*speck+2.86*fibre+2.27*lint-7.7*trough+4.01*twin
   +raised*(8.2+12.6*crossing+5.9*s+2.4*b)+gleam*(24.3+12*s+7.61*lint);
 const transit=peak(.5-abs(dx),.163)*peak(dy+.007,.33);
 const tone=twine+(yarn-twine)*visible;
 const scatter=1+.031*a+.027*b+.028*noise(x*.013,y*.022,41)+.016*seed(1,n,74)
   +.024*seed(m,1,65)+.016*sin(.1*x-.088*y);
 const exposed=tone*scatter;
 const t=(j*pixels.w+i)*4;
 pixels.p[t]=byte(exposed*(1.021+.012*a));
 pixels.p[t+1]=byte(exposed*(1.009+.009*b));
 pixels.p[t+2]=byte(exposed*(.968+.008*b));
 pixels.p[t+3]=byte(249-122*transit-12*(1-visible)+3.6*s);
}
async function cloth(patch){
 const scale=4,w=(patch?290:1033)*scale,h=(patch?172:1003)*scale;
 const pixels={p:Buffer.alloc(w*h*4),w};
 for(let j=0;j<h;j++)for(let i=0;i<w;i++){
    point((i+.5)/scale+(patch?370:0),(j+.5)/scale+(patch?241:0),i,j,pixels);
 }
 const fabric=sharp(pixels.p,{raw:{width:w,height:h,channels:4}});
 if(patch){
   await fabric.flatten({background:'#141414'}).png().toFile(path.join(__dirname,'../../out/hardware/s60-patch.png'));
   return;
 }
 const opts={quality:93,alphaQuality:83,effort:5,smartSubsample:true};
 const info=await fabric.resize(w/2,h/2,{kernel:'mitchell'}).webp(opts).toFile(output('cloth'));
 console.log('woven sheet',info.width,info.height,info.size);
}
(async()=>{
 if(process.argv.includes('--patch'))return cloth(true);
 if(!process.argv.includes('--cloth'))await housing();
 if(process.argv.includes('--board')||(!process.argv.includes('--cloth')&&!process.argv.includes('--shell')))await plywood();
 if(!process.argv.includes('--shell'))await cloth(false);
})().catch(err=>{console.error(err);process.exitCode=1;});
