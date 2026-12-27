// Silver/white/black tinsel weave. The lengthwise black pairs, metallic
// tape and plain backing yarn have separate tension and reflectance.
// This compiler samples the entire cloth once, including its non-repeating
// lighting and thread deviations. No procedural work in the audio host.
const path=require('node:path');
const sharp=require('sharp');
const full=process.argv.includes('--full');
const out=path.join(__dirname,full?'../art/stock/sonic-silver.webp':'../../out/hardware/silver-patch.webp');
const tau=2*Math.PI;
const density=full?4:6;
const width=(full?1154:240)*density,height=(full?621:180)*density;
const step=1154/53,rows=621/55;
const samples=Buffer.alloc(width*height*3);
const {abs,sin,cos,min,max,sqrt,round,imul}=Math;
const sat=x=>max(0,min(1,x));
const smooth=x=>x*x*(3-2*x);
const ramp=(x,a,b)=>smooth(sat((x-a)/(b-a)));
function seed(x,y,k=0){
  let a=imul(x,1515717923)^imul(y,742796159)^k;
  a=imul(a^(a>>>13),2014449815);
  a=imul((a>>>12)^a,1028472157);
  return ((a^(a>>>15))>>>0)/2147483648-1;
}
function noise(x,y,tag){
  const i=Math.floor(x), j=Math.floor(y);
  const u=smooth(x-i),v=smooth(y-j);
  return (seed(i,j,tag)*(1-u)+seed(i+1,j,tag)*u)*(1-v)
        +(seed(i,j+1,tag)*(1-u)+seed(i+1,j+1,tag)*u)*v;
}
const sq=v=>v*v;
const peak=(x,w)=>1/sq(1+sq(x/w));
const byte=z=>max(0,min(255,round(z)));
const shift=full?0:312;
for(let j=0;j<height;j++)for(let i=0;i<width;i++){
  const x=(i+.5)/density+shift,y=(j+.5)/density+shift;
  const n0=seed(i,j,31);
  const a=noise(.008*x,.013*y,72), b=noise(.005*x,.009*y,54);
  const xn=x+1.16*a+.37*noise(x*.051,y*.031,56)+.19*noise(x*.072,y*.191,611);
  const yn=y+1.15*b+.278*noise(x*.032,y*.066,46)+.138*noise(x*.273,y*.105,329);
  const u=xn/step+.29,v=yn/rows+.36;
  const m=round(u),n=round(v);
  const dx=(u-m)*step,dy=(v-n)*rows;
  const crossing=seed(m,n,92);
  const grain=seed(i,j,781);
  const light=1.032+.023*a+.026*b-.023*x/1154+.021*sin(.004*x+.004*y);
  // There are ten upright, fine translucent fibres per dark span. The
  // black pair weaves around them and picks up little dashes of white.
  const fine=u*10+sin(2*tau*v)*.083+.132*noise(x*.26,y*.273,27);
  const knot=v*8+.073*cos(u*tau*2.7)+.094*noise(x*.24,y*.27,23);
  const fx=(fine-round(fine))*step/10,fy=(knot-round(knot))*rows/8;
  const bend=cos(tau*fine*.5)*cos(tau*knot*.5);
  const under=1-ramp(abs(fx),.12,.51);
  const over=1-ramp(abs(fy),.115,.46);
  const webX=(173-53*fx+32*peak(fx+.13,.088)+16*grain)*(1+.29*bend);
  const webY=(184-52*fy+35*peak(fy+.11,.099)+21*n0)*(1-.26*bend);
  let silk=92+22*n0;
  if(bend>0){
    silk+=(webY-silk)*over;
    silk+=(webX-silk)*under;
  }else{
    silk+=(webX-silk)*under;
    silk+=(webY-silk)*over;
  }
  // Twin jet-black filaments with a shaded wall in the cloth.
  const pair=abs(dy)-rows*.464+.076*cos(tau*fine);
  const ridge=abs(pair)-.503;
  const ridgeMask=1-ramp(abs(ridge),.3,.715);
  const strand=33+10*grain+46*peak(ridge+.1,.293)+96*peak(ridge+.234,.117)*(.5+.5*bend);
  silk+=(strand-silk)*ridgeMask*(1-.59*under*ramp(bend,-.55,.65));
  const warm=1-ridgeMask;
  // Flat tinsel folds about the load-bearing yarn. Broad faces pick up
  // the source, then fall into shadow before the next crossing.
  const warp=.275*sin(tau*v+.75*crossing);
  const weft=.252*sin(tau*u+.85*crossing);
  const bx=dx+.077*n0+warp;
  const by=dy+.054*grain+weft;
  const xt=abs(bx)-1.04-.176*sin(v*tau*1.205+.51*crossing);
  const yt=abs(by)-1.05-.113*sin(u*tau*1.41+.84*crossing);
  const X=1-ramp(abs(xt),.39,.96),Y=1-ramp(abs(yt),.35,.94);
  const Xcore=1-ramp(abs(bx),1.79,3.54),Ycore=1-ramp(abs(by),2.21,3.53);
  const tinsel=1-(1-Xcore)*(1-Ycore);
  const rise=sin(tau*(u+v)*.5);
  const gleamX=peak(xt+.052,.25)*peak(sin(tau*v)+crossing*.6,.545);
  const gleamY=peak(yt-.142,.218)*peak(sin(tau*u*2.05)+crossing*.35,.594);
  const vShadow=.5+.5*cos(tau*v);
  const uShadow=.5+.5*cos(tau*u);
  const xTone=184+18*grain+16*crossing-21*xt-24*vShadow+102*peak(xt+.45,.213)+344*gleamX;
  const yTone=198+12*n0+16*crossing-17*yt-19*uShadow+98*peak(yt+.41,.26)+495*gleamY;
  const bright=212+18*bend+17*n0+18*grain;
  silk+=(bright-silk)*tinsel*.86;
  if(rise>0){
    silk+=(xTone-silk)*X;
    silk+=(yTone-silk)*Y;
  }else{
    silk+=(yTone-silk)*Y;
    silk+=(xTone-silk)*X;
  }
  const hi=96*peak(dx+.18,.38)*peak(dy-.32,.45);
  const tone=light*(silk+hi+8*n0);
  const tint=warm*(1-.94*tinsel);
  const row=3*(j*width+i);
  samples[row]=byte(tone*(1+.052*tint+.015*a));
  samples[row+1]=byte(tone*(.994+.036*tint));
  samples[row+2]=byte(tone*(1.008-.061*tint-.018*b));
}
sharp(samples,{raw:{width,height,channels:3}})
  .resize(width/2,height/2,{kernel:'mitchell'}).webp({quality:93,smartSubsample:true,effort:4})
  .toFile(out).then(info=>console.log(info.width,info.height,info.size)).catch(err=>{console.error(err);process.exitCode=1;});
