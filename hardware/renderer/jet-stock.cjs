// JCA100H blue 333 head. Projection in drawing units. Only run off-line.
// Solid cabinets use a folded vinyl emboss, not grille cloth or woven mesh.
const sharp=require('sharp'),path=require('node:path');
const root=path.resolve(__dirname,'../art/stock');
sharp.concurrency(1);
const S=3;
const {floor,abs,min,max,sqrt,sin,cos,exp,round,PI,atan2}=Math;
const sat=x=>min(1,max(0,x)),mix=(a,b,t)=>a+(b-a)*t;
const step=(a,b,x)=>{const u=sat((x-a)/(b-a));return u*u*(3-2*u)};
const bell=x=>exp(-x*x);
const byte=x=>max(0,min(255,round(x)));
function hash(x,y){
 let a=Math.imul(x|0,4283653)^Math.imul(y|0,19461287);
 a=Math.imul(a^(a>>>13),0x38f54251);
 a=Math.imul(a^(a>>>11),0x3da81351);
 return (a^(a>>>14))/2147483648;
}
function noise(x,y){
 const l=floor(x),t=floor(y);
 x-=l;y-=t;x*=x*(3-2*x);y*=y*(3-2*y);
 return mix(mix(hash(l,t),hash(l+1,t),x),mix(hash(l,t+1),hash(l+1,t+1),x),y);
}
function box(x,y,a,b,w,h,r){
 const u=abs(x-a)-w+r,v=abs(y-b)-h+r;
 return sqrt(max(0,u)**2+max(0,v)**2)+min(0,max(u,v))-r;
}
async function render(name,left,top,w,h,shader,lossless=false){
 const width=w*S,height=h*S,buf=Buffer.alloc(width*height*4);
 for(let j=0;j<height;j++)for(let i=0;i<width;i++){
   const x=(i+.5)/S+left,y=(j+.5)/S+top;
   let v=shader(x,y,hash(i,j));if(!v)continue;
   const o=(i+j*width)*4;
   buf[o]=byte(v[0]);buf[o+1]=byte(v[1]);buf[o+2]=byte(v[2]);buf[o+3]=byte((v[3]??1)*255);
 }
 const out=await sharp(buf,{raw:{width,height,channels:4}}).webp({quality:95,alphaQuality:100,effort:4,lossless}).toFile(path.join(root,'jc-'+name+'.webp'));
 console.log(name,out.size);
}
// Distance to the nearest soft valley in a distorted cast of pebbled vinyl.
function relief(x,y){
 let u=x*.275+y*.081+.21*noise(x*.104,y*.092);
 let v=y*.397-x*.103+.22*noise(x*.112+41,y*.144);
 const a=floor(u),b=floor(v);let f=20,s=20;
 for(let j=b-1;j<=b+1;j++)for(let i=a-1;i<=a+1;i++){
   const dx=i+.5+.413*hash(i+395,j)-u,dy=j+.5+.42*hash(j,i-51)-v,r=dx*dx+dy*dy;
   if(r<f){s=f;f=r}else if(r<s)s=r;
 }
 return .88*step(.01,.63,s-f)+.43*noise(x*.49,y*.583)+.225*noise(1.23*x,1.08*y);
}
function grain(x,y){
 const a=relief(x-.141,y-.266),b=relief(x+.141,y+.266);
 return (b-a)*1.24+(a+b-.88)*.24;
}
function facing(x,y,g){
 const u=x+.34*noise(x*.34,y*.61),v=y+.35*noise(x*.41,y*.13);
 const q=grain(u,v);
 const sky=.5*bell((x-501-y*.29)/615)+.37*bell((x-1415+y*.16)/282);
 const bulk=1.5*noise(x*.091,y*.051)+1.4*noise(x*.021,y*.029);
 const shade=(.73+.27*step(95,164,y))*(.5+.5*step(421,405,y));
 const spec=max(0,q-.27)**2*22;
 const f=(.86+.25*sky)*shade;
 const L=14*q+spec+bulk+3*g;
 return [(37+16*sky+L)*f,(51+15*sky+L)*f,(88+13*sky+L)*f];
}
function cord(x,y,g){
 const z=y-258.3+.12*noise(x*.03,1),t=(z+4.4)/8.8;
 if(t<0||t>1)return [3,4,19,.75*bell((z-4.1)/3.3)+.4*bell((z+4.3)/1.4)];
 const b=167+56*sin(t*PI)+20*bell((t-.155)/.083)-54*step(.75,1,t)-58*bell((t-.067)/.062)+5*g+3*noise(x*.47,y*.65)+9*bell((x-492)/320);
 return [b+3,b+1,b-4];
}
function panel(x,y,g){
 const sheen=7*bell((x-378-y*.12)/390)+4*bell((x-1316)/204);
 const side=step(55,101,min(x,1600-x));
 const rise=step(418,451,y),bounce=step(533,573,y);
 const glint=bell((y-573.7)/1.09)*28;
 const l=(18.8+sheen+7*bounce+3.1*g+1.6*noise(.283*x,y*.375)+1.3*noise(x*.029,y*1.41))*(.56+.44*side)*(.28+.72*rise)+glint;
 return [l+1,l,l+.72];
}
function recess(x,y){
 const d=-box(x,y,800,337,741,239,10);
 if(d< -2||d>75)return;
 const a=.72*bell((d+1)/6)+.28*bell((d+1)/16)+.27*bell((y-95)/41);
 return [2,2,4,sat(a)];
}
function frame(x,y,g){
 const d=-box(x,y,800,335,793,286,29);
 const rim=box(x,y,800,337,740,238,8);
 if(d<-.4||rim<-.4)return;
 const upper=y<337,left=x<800,wide=min(x-7,1593-x)>min(y-49,621-y);
 const roll=step(17,0,d)-step(19,0,rim);
 const tx=wide?x:y,ty=wide?y:x;
 const h=grain(tx*.985,ty*.83+roll*2.7),v=(wide?(upper?1:-1):(left?.57:-.57));
 const key=(.87+.28*bell((tx-400)/320)+.17*bell((tx-1470)/159));
 const spec=bell((d-10.7)/6.7)*max(0,v)+bell((rim-7)/4.3)*max(0,-v);
 let L=27+4*v+key*(48*spec+13*v*roll)+h*(20+17*spec)+g*4.8+3*noise(.077*tx,.055*ty);
 L*=.37+.63*step(-1,4,min(d,rim));L*=.64+.36*step(621,601,y);
 return [L*.981,L,L*1.041,sat(.5+S*min(d,rim))];
}
function corners(x,y,g){
 const u=x<800?x:1600-x,v=y<336?y-46:624-y;
 if(u>91||v>98)return;
 const outer=-box(u,v,68,66,64,65,33);
 const edge=-box(u,v,33,31,45,46,7.4);
 const cut=(120-u-v)*.707+1.76*bell((u-56)/12);
 const d=min(outer,edge,cut);
 if(d<-.36)return u>73||v>72?[3,3,4,.83*bell((d+1)/3.8)*step(9,26,min(u,v))]:undefined;
 const top=y<336,west=x<800;
 const sv=step(25,2,v),su=step(29,5,u);
 const r=bell((outer-11.3)/7.3);
 const corner=bell((u-17)/12)*bell((v-13)/13);
 let l=23+7*step(76,29,v)+r*(top?46:17)+corner*(top?55:23);
 l+=6.3*sin(u*.084+v*.046)+12*sv+(west?14:7)*su;
 l+=bell((d-1.6)/.86)*(outer<3?38:(top?-12:32))-17*bell(d/1.26);
 l+=bell((v-11.3)/2.21)*step(24,46,u)*(top?19:8);
 l+=(g*2+noise(x*.37,y*.52))*2.2;
 return [l*.992,l,l*1.037,sat(.5+d*S)];
}
function foot(x,y,g){
 const u=x<800?x-110:x-1490,v=y-619,w=44-max(0,v)*.147;
 const d=-box(u,v,0,-1,w,18.3,4.7);
 if(d<-.3)return;
 const l=(14+13*bell((u+19)/13)+7*bell((u-34)/6)+2.5*g+1.6*cos(u*3.4))*(.33+.67*step(621,631,y))*(1-.59*step(633,637,y));
 return [l*.961,l,l*1.026,sat(.5+d*S)];
}
async function body(){
 if(process.argv.includes('--caps'))return render('corners',0,43,1600,584,corners,true);
 await render('frame',0,46,1600,578,frame);
 await render('corners',0,43,1600,584,corners,true);
 await render('vinyl',54,95,1492,325,facing);
 await render('cord',54,247,1492,25,cord,true);
 await render('metal',54,420,1492,161,panel);
 await render('shade',55,94,1490,486,recess,true);
 await render('feet',54,613,1492,27,foot,true);
}
// The steel strap is sleeved in moulded black vinyl. A pair of
// ferrules crimp the folded ends under black metal mounting shoes.
function strap(x,y,g){
 const u=(x-800)/204,k=abs(u),q=step(.876,1.02,k);
 const z=4.1+32*u*u-4.1*q;
 const t=(y-z)/(21.9-2.1*k+3.1*q);
 const a=step(1.031,1.008,k)*step(0,.026,t)*step(1,.97,t);
 if(a<=0||t<0||t>1)return;
 const wrap=bell((k-.909)/.042);
 const bend=t-.055*u+.045*u*u;
 const l=15+11*bell((t-.36)/.3)+57*bell((bend-.235)/.127)+30*bell((bend-.171)/.04)
    +7*bell((t-.92)/.046)-9*step(.5,.91,t)+3.7*noise(.57*x,.84*y)+3.6*g+13*bell((t-.086)/.027)+6*bell((t-.917)/.022)
    +wrap*(21*bell((t-.16)/.228)-13)+q*14*bell((t-.28)/.065);
 const ridge=23*bell((k-.946)/.008)*bell((t-.32)/.21)-12*bell((k-.936)/.007);
 const s=(l+ridge)*(.88+.12*cos(3*u-1.6));
 return [s*.98,s,s*1.04,a];
}
function cleat(x,y,g){
 const u=x<800?x-552:1048-x;
 const d=-box(u,y,0,45,56,16,7.3);
 if(y>54||d<-.5)return;
 const t=y-29,b=step(9,0,t);
 const l=20.1+14*b+40*bell((t-3.1)/2.45)+8*bell((t-1.61)/.71)
   +9*bell((u+34)/23)+2.7*noise(.14*x,.94*y)+2.7*g+10*bell((t-1.6)/.33)+7*bell((t-22.7)/.34)
   +(x<800?37:16)*bell((u+52)/2.17)+(x<800?18:41)*bell((u-52)/2.06)
   -19*bell((d-.84)/1.01)-8*step(44,55,y);
 const gloss=11*bell((t-3.1)/2.1)*cos(.053*u)+6*bell((u+6)/18);
 const seam=-14*step(51,53.96,y);
 const c=l+gloss+seam;
 return [c*.992,c,c*1.049,sat(.5+d*S)];
}
function seat(x,y){
 const d=abs(x-800);
 const s=step(48,51,y)*bell((y-53)/6)*(.62*step(325,292,d)*step(169,221,d)+.5*step(235,168,d));
 return [0,0,2,s];
}
// Chrome bezel and a round deep-blue pilot. The front reflection is still
// visible with the tubes bypassed. The backlight illuminates through it.
function lamp(layer){return(x,y,n)=>{
 const u=(x-48)/48,v=(y-48)/48,r=sqrt(u*u+v*v);
 if(r>1.003)return;
 const a=atan2(v,u),cone=(u*.42+v*.91)/max(r,.01);
 const line=(q,w)=>bell((r-q)/w);
 if(layer==='glass'){
  if(r>.704){
   const tilt=sin(a-.2)*.34+cos(a*3+.4)*.24+cos(a*7-.4)*.073+.057*noise(u*8,v*8);
   const env=step(.1,.41,tilt+(r-.824)*1.51);
   const key=bell((r-.806+cone*.047)/.061);
   const bright=65+68*key+76*env+36*sin(a*5-.31)+20*cos(a*8)+37*line(.928,.026)-105*line(.741,.031);
   let c=(bright+5*n)*(1-.83*step(.94,.997,r))+17*line(.719,.016);
   return [c*1.028,c,c*.947,sat(235*(1-r))];
  }
  const glass=13+29*line(.54,.155)+33*line(.639,.019)+24*bell((r-.32)/.226);
  return [5+glass*.08,6+glass*.11,glass*.865+3*n,1];
 }
 if(layer==='gloss'){
   if(r>.7)return;
   const source=step(.012,-.021,box(u,v-.175*u,-.141,-.322,.242,.043,.017));
   const strip=bell((r-.547)/.033)*step(-.05,-.38,v)*(.54+.42*sin(a*6));
   const studio=bell((u+.32)/.21)*bell((v+.31)/.107);
   return [223,233,251,sat(.62*source+.48*strip+.34*studio+.18*line(.626,.011)+.17*line(.544,.037)*step(.15,.55,v))];
 }
 if(r>=.752)return;
 const core=bell((u+.024)/.289)*bell((v-.041)/.241);
 const die=bell((u+.029)/.159)*bell((v-.041)/.106);
 const bounce=line(.511,.11)*(.55+.35*sin(a*7)+.22*cos(a*11));
 return [39+139*core+89*die+24*bounce,83+156*core+56*die+21*bounce,255,
    step(.741,.618,r)*sat(.95+.036*n-.49*line(.573,.142)+.31*bounce)];
}}
async function fittings(){
 await render('strap',584,0,432,55,strap,true);
 await render('shoes',488,25,624,30,cleat,true);
 await render('seat',465,47,670,31,seat,true);
 for(const layer of ['glass','gloss','light'])await render(layer,0,0,96,96,lamp(layer),true);
}
(async()=>{
 if(!process.argv.includes('--fittings'))await body();
 if(!process.argv.includes('--shell'))await fittings();
})().catch(e=>{console.error(e);process.exitCode=1;});
