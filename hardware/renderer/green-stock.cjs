// Angled 1969 cabinet. Keep the upholstery and the cream piping from the
// project's 0.9.4 plate. The grille has one continuous pair of warp and
// weft coordinates, including its inclined upper half.
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const {sin,cos,abs,min,max,round,sqrt}=Math;
const {script,seed,noise,peak,sq,sat,smooth,ramp,byte,tau}=require('./cabinet-stock.cjs');
const source=path.join(__dirname,'../sources/satch-green');
const stock=path.join(__dirname,'../art/stock');
const output=name=>path.join(stock,'sg-'+name+'.webp');
const patchFile=name=>path.join(__dirname,'../../out/hardware/sg-'+name+'.png');
const rise=14.375,fall=3.3125;
const lean=rise/Math.hypot(rise,fall);
const fold=612.5;
const width=1070,height=1050;
const left=91,top=97;
sharp.concurrency(1);
function pathMask(d) {
 return Buffer.from('<svg xmlns="http://www.w3.org/2000/svg" width="1254" height="1254"><path d="'+d+'" fill="#fff"/></svg>');
}
async function shell(){
 const base=path.join(source,'marshall-1960a-1969-cloth.png');
 const meta=await sharp(base).metadata();
 assert(meta.width===1254&&meta.height===1254&&meta.hasAlpha);
 const rabbet=pathMask('M112 98H1140Q1150 98 1150.3 111L1160 612L1155 1134Q1155 1146 1142 1146H110Q96 1146 96 1133L92 612L102.4 111Q103 98 112 98Z');
 const trim=pathMask('M109 92H1143Q1157 92 1157.3 110L1166.3 612L1162 1136Q1162 1154 1145 1154H104Q89 1154 89 1133L85 612L95.6 109Q96 92 109 92Z');
 const aperture=pathMask('M116 102.15L1136 102.78Q1146.59 102.78 1146.87 114L1156 611L1152.2 1131.1Q1152.2 1141.18 1141 1141.18L110 1141.65Q99.4 1141.65 99.29 1131L95.92 612L105.85 114Q105.97 102.15 116 102.15Z');
 const opts={lossless:true,effort:5};
 await sharp(base).composite([{input:rabbet,blend:'dest-out'}]).webp(opts).toFile(output('shell'));
 await sharp(base).composite([{input:trim,blend:'dest-in'},{input:aperture,blend:'dest-out'}]).webp(opts).toFile(output('piping'));
 await script(path.join(source,'script.svg'),output,true);
 console.log('upholstery, cream piping, cast six-inch script');
}
// Lateral limits follow the foreshortening of the old slanted shell.
function rails(y){
 const shift=y<fold?(fold-y)/510.5:(y-fold)/529;
 return [95.92+shift*(y<fold?9.93:3.37),1156-shift*(y<fold?9.13:3.8)];
}
function recess(){
 const p=Buffer.alloc(width*height*4);
 for(let j=0;j<height;j++)for(let i=0;i<width;i++){
   const x=i+.5+left,y=j+.5+top;
   const [l,r]=rails(y);
   const v=y-102.4;
   const delta=fold-y+.25*sin(x*.016)+.3*noise(x*.007,y*.008,383);
   const d=max(0,min(x-l,r-x));
   const u=(x-626)/533;
   const side=expFall(d,4.35)*.52+expFall(d,24)*.107;
   const shadow=expFall(v,11.1)*.86+expFall(v,47)*.173;
   const foot=expFall(1141.51-y,6.1)*.27+expFall(1141.51-y,29)*.044;
   const tone=.031*u*u+.035*(1-ramp(delta,-13,13));
   const a=1-(1-tone)*(1-side)*(1-shadow)*(1-foot);
   const t=(j*width+i)*4;
   p[t]=12;p[t+1]=9;p[t+2]=7;p[t+3]=byte(255*a);
 }
 return sharp(p,{raw:{width,height,channels:4}}).webp({lossless:true,effort:5}).toFile(output('recess'));
}
function expFall(value,distance){return Math.exp(-max(0,value)/distance);}
// Dark-stained birch. Separate veneers above and below the fold. The
// board is registered to the entire 1254 square, never to a cone.
async function plywood(){
 const w=1984,h=1984,p=Buffer.alloc(w*h*3);
 for(let j=0;j<h;j++)for(let i=0;i<w;i++){
   const x=(i+.5)/w*1254,y=(j+.5)/h*1254;
   if(x<85||x>1167||y<94||y>1150)continue;
   const shift=y<fold? -356:437;
   const u=x+shift,v0=(y<fold?y/lean:y)+shift*.392;
   const curl=noise(u*.0058,v0*.009,184)+.48*noise(u*.013,v0*.02,119);
   const v=v0+4.18*curl+1.6*sin(.007*u+.026*v0);
   const growth=noise(u*.004,v*.052,261)+.44*noise(u*.013,v*.22,258);
   const strand=noise(u*.046,v*.61,492);
   const scratches=noise(u*.137,v*.227,137);
   const roll=noise(u*.435,v*.441,138);
   const rough=noise(u*.97,v*1.04,481);
   const speck=seed(i,j,149);
   const streak=peak(strand+.86,.106)*ramp(scratches,-.32,.56);
   const sheen=max(0,.29*roll+.67*rough+.51*speck+.22*scratches);
   const split=y-fold+noise(x*.011,y*.046,216)*.32;
   const lip=5.8*peak(split+1.24,.82)-13.5*peak(split,.52)-5.8*peak(split-.8,1.66);
   const light=(y<fold?29.72:23.56)+1.62*growth+.76*curl+1.91*strand+1.44*scratches+2.01*roll
     +1.24*rough+2.4*speck-8.8*streak+8.1*sheen*sheen+lip;
   const k=(j*w+i)*3;
   p[k]=byte(light*1.073+.74*growth);
   p[k+1]=byte(light*1.014);
   p[k+2]=byte(light*.923+.49*scratches);
 }
 const info=await sharp(p,{raw:{width:w,height:h,channels:3}})
   .webp({quality:92,effort:5}).toFile(output('board'));
 console.log('inclined birch',info.size);
}
// The original salt-and-pepper cloth has light paired vertical yarns
// over a darker horizontal pair. A white pair is never on top twice in
// the same pick. The weave is baked once at four samples per linear unit.
function thread(x,y,i,j,pixels){
 const [a,b]=rails(y);
 const widthScale=1060.08/(b-a);
 const broad=noise(x*.0063,y*.003,48),tension=noise(x*.0093,y*.012,66);
 const off=fold+.39*noise(x*.013,7,128)+.25*sin(x*.0167);
 const dy=y-off;
 const warp=(x-626)*widthScale+626+1.37*broad+.54*tension
     +.235*noise(.061*x,.021*y,983)+.034*noise(.34*x,.27*y,168);
 const weft=off+dy/(dy<0?lean:1)+1.21*noise(x*.0054,y*.0088,613)
     +.36*noise(.016*x,.067*y,216)+.066*noise(.266*x,.167*y,559)
     +.66*cos((x-516)*.0053);
 const u=warp*260/1060,v=weft*268/1055;
 const col=round(u),row=round(v);
 const forward=(col+row)&1;
 const k=seed(col,row,707);
 const px=u-col,py=v-row;
 const dx=px+.039*k+.017*sin(2.49*py+tau*row*.158+.46*col);
 const hy=py+.044*k+.024*cos(2.4*px+.89*col);
 const aw=abs(dx),ah=abs(hy);
 const s=seed(i,j,79),t=seed(i,j,693);
 const w=aw/(.338+.018*k+.014*seed(col,7,453)+.013*s);
 const h=ah/(.347+.022*seed(9,row,24)+.023*k+.018*t);
 const strand=ramp(w,1.091,.899);
 const cross=ramp(h,1.109,.89);
 const up=forward?strand:strand*(1-cross);
 const across=forward?cross*(1-strand):cross;
 const cells=up+across;
 const under=1-cells;
 const face=ramp(-dy,-6.76,8.34);
 const tangency=.027*peak(dy+4.06,5.28)-.044*peak(dy-5.22,7.63);
 const sheet=.956+.148*face+.023*broad+.022*tension+tangency;
 const blush=seed(col,74,762);
 const pair=(w-.517)*2;
 const lobe=sqrt(max(0,1-sq(pair)));
 const cap=1-.19*sq(hy*1.6);
 const lustre=.169*peak(pair+(dx<0?-.24:.28),.38);
 const cream=(.869+.031*blush+.034*k+.034*s+.017*t);
 const vertical=cream*(.75+.266*lobe+lustre)*cap*(forward?1:.759)*(1-.19*peak(w,.141));
 const edge=(h-.529)*2;
 const satiny=.57+.312*sqrt(max(0,1-sq(edge)))+.16*peak(edge-(hy<0?.42:-.39),.311);
 const centre=.23*peak(h,.147);
 const ash=1+.109*seed(row,17,873)+.093*k+.127*t+.057*s;
 const horizontal=ash*(satiny-centre)*(.93-.227*sq(dx*1.88))*(forward?.6:1);
 const fringe=seed(round(28*u),round(4.5*v),883)*.046;
 const yarns=up*vertical*(226+12.6*fringe)+across*horizontal*111+under*43;
 const halo=.518+.099*noise(x*.33,y*.153,777);
 const value=(yarns*(1-halo)+halo*(134+13*blush+10*k+13*t+7*cos(tau*dx)))*sheet;
 const red=1.057+.016*broad+.013*s;
 const blue=.884+.018*blush+.009*seed(row,84,29)+.026*t;
 const index=4*(j*pixels.w+i);
 pixels.p[index]=byte(value*red);
 pixels.p[index+1]=byte(value*(.996+.009*t));
 pixels.p[index+2]=byte(value*blue+across*4);
 pixels.p[index+3]=byte(255-76*under-5*across+2.9*s);
}
async function cloth(patch){
 const scale=4,w=(patch?292:width)*scale,h=(patch?185:height)*scale;
 const pixels={p:Buffer.alloc(w*h*4),w};
 for(let j=0;j<h;j++)for(let i=0;i<w;i++){
    thread((i+.5)/scale+(patch?274:left),(j+.5)/scale+(patch?534:top),i,j,pixels);
 }
 const fabric=sharp(pixels.p,{raw:{width:w,height:h,channels:4}});
 if(patch){
   await fabric.flatten({background:'#141414'}).png().toFile(patchFile('patch'));
   return;
 }
 const opt={quality:93,alphaQuality:83,effort:5,smartSubsample:true};
 const info=await fabric.resize(w/2,h/2,{kernel:'mitchell'}).webp(opt).toFile(output('cloth'));
 console.log('woven sheet',info.width,info.height,info.size);
}
// Pre-filter only the cloth, before it drops below two screen pixels
// per pair of yarns. Keep the cabinet art and lettering at full resolution.
async function distant(){
 const reduced=await sharp(output('cloth')).resize(394,387,{kernel:'lanczos3',fit:'fill',fastShrinkOnLoad:false})
   .blur(.42).webp({quality:97,alphaQuality:94,effort:5}).toFile(output('cloth-small'));
 console.log('small window',reduced.width,reduced.height,reduced.size);
}
(async()=>{
 const flags=process.argv.slice(2);
 if(flags.includes('--patch'))return cloth(true);
 if(!flags.length||flags.includes('--shell')){await shell();await recess();}
 if(!flags.length||flags.includes('--board'))await plywood();
 if(!flags.length||flags.includes('--cloth'))await cloth(false);
 if(!flags.length||flags.includes('--cloth')||flags.includes('--small'))await distant();
})().catch(err=>{console.error(err);process.exitCode=1;});
