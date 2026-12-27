// Rectifier Standard Slant, Black Bronco. All distances in thousandths
// of the full artwork width. Y is converted to the portrait view at export.
// Render these static materials offline. No noise generation during audio.
const path=require('node:path');
const sharp=require('sharp');
const root=path.resolve(__dirname,'../art/stock');
sharp.concurrency(1);
const S=3;
const {floor,abs,min,max,sqrt,sin,cos,exp,round,PI}=Math;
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
 const out=await sharp(buf,{raw:{width,height,channels:4}}).webp({quality:name==='board'?77:name==='weave'?91:94,alphaQuality:name==='shade'?84:100,effort:5,lossless}).toFile(path.join(root,'recto-'+name+'.webp'));
 console.log(name,out.size);
}


const aspect=1308/1202, depth=1000*aspect;
const aperture=(x,y)=>box(x,y,500,495*aspect,434,436*aspect,7.5);
const outer=(x,y)=>box(x,y,500,539,471,514,26);
// Rolled pebble grain. The depth at the seam drops quickly and the dome
// has a small plateau. Use the same directional slope on both rails.
function hide(u,v){
 const X=u*.369+.21*noise(u*.267,v*.362)+.28*noise(.072*u,v*.041);
 const Y=v*.399+.19*noise(u*.412,v*.187)+.25*noise(.09*u,.083*v);
 const xx=floor(X),yy=floor(Y);
 let one=4,two=4;
 for(let j=yy-1;j<=yy+1;j++)for(let i=xx-1;i<=xx+1;i++){
   const a=X-(i+.49+.408*hash(i+89,j)),b=Y-(j+.48+.40*hash(i,j+19));
   const d=a*a+b*b;
   if(d<one){two=one;one=d;}else if(d<two)two=d;
 }
 return .91*step(.01,.29,two-one)-.33*one+.19*noise(.87*u,1.14*v)+.095*noise(1.71*u,1.84*v);
}
function shell(x,h,g){
 const y=h*aspect;
 if(x>72&&x<928&&h>66&&h<922)return;
 const d=-outer(x,y),e=aperture(x,y);
 const back=step(30,10,y),topPlane=-box((x-500)*(1+.089*back),y,0,29,456,18,8);
 if(e< -1.45)return;
 if(d<-.31){
   if(topPlane<-.25)return;
   const l=(35+12*bell((topPlane-1.6)/1.01)+8*g+3*noise(x*.26,y*1.6))*(.62+.38*step(0,7,-d));
   return [l,l*.985,l*.978,step(-.25,.25,topPlane)];
 }
 const up=y<76,down=y>1003,left=x<500;
 const sd=abs(x-500),corner=step(442,468,sd),top=step(69,32,y);
 const bend=step(14,0,d)-step(9,0,e);
 const u=x+3*bend*corner*(left?-1:1),v=y+3.26*bend*(down?1:-1)*step(477,505,abs(y-539));
 const skin=hide(u,v),height=skin-hide(u-.295,v-.378);
 const lamp=.94+.315*bell((y-102)/331)+.15*bell((x-250)/435)-.17*step(534,1050,y);
 const flank=sd>abs(y-539)-43;
 const high=flank?(left?1:.42):(up?1:.37),low=1.27-high;
 const glint=(bell((d-5.3)/3.2)*high*.94+bell((e-4.9)/2.3)*low*.81);
 const tone=lamp*(.93+.057*noise(u*.033,v*.022)+.058*noise(u*.092,v*.119)+glint);
 const recess=.46+.54*step(-.3,3.8,e);
 const l=max(6,(26+14*skin+12*g+46*height)*tone)*recess*(.31+.69*step(-.41,3.8,d));
 const m=step(-.27,.28,d)*step(-1.43,-.93,e);
 return [l*.984,l,l*1.045,m];
}
function cord(x,h,g){
 const y=h*aspect, a=aperture(x,y);
 if(a>1||a< -11)return;
 const isSide=abs(x-500)-434>abs(y-495*aspect)-436*aspect;
 const n=isSide?(x>500?1:-1):(h>495?1:-1);
 const r=a+6+.08*noise(.61*x,.18*y);
 const f=step(2.83,1.9,abs(r));
 const hot=bell((r+.65*n)/.66)*(n>0?1.06:.68);
 const l=mix(5.3+1.62*g,16+13*bell((r+.3*n)/1.4)+42*hot+3*g,f);
 return [l*.975,l,l*1.04,step(-11,-9,a)*step(.96,.27,a)];
}
function recess(x,h,g){
 const y=h*aspect,d=-aperture(x,y);
 if(d<0||d>94)return;
 const side=abs(x-500)-434>abs(y-495*aspect)-436*aspect;
 const u=max(0,d-6);
 const occ=(side?(x<500?.9:.67):(h<495?1:.48))*(.77*bell(u/6)+.28*bell(u/21)+.16*bell(u/41));
 return [6,5,7,sat(occ+.03*g*bell(u/17))];
}
function back(x,h,g){
 const y=h*aspect;
 const l=20.8+3.2*noise(.02*x,.037*y)+3*noise(.47*x,.075*y)+2.57*noise(.27*x,.84*y)+3.6*g+3*step(493,473,h)-6.7*bell((h-496)/1.1);
 return [l*.987,l*.975,l*1.019];
}
// One warp over both planes. The change in pitch integrates from the
// bend. There is no texture restart or second layer at the slant.
function cloth(x,h,g){
 const y=h*aspect;
 const u=x+.79*noise(.028*x,.018*y)+1.2*noise(.011*x,.012*y)+.167*noise(.25*x,.195*y)+.048*g;
 const v=y+min(0,y-496*aspect)*(1/cos(PI/15)-1)+.52*noise(.021*x,.013*y)+1.15*noise(x*.007,y*.014)+.14*noise(.127*x,.12*y)+.056*g;
 // The black warp dives under the grey weft every second pick. Stagger
 // the binding points to show the short diagonal floats on the original.
 const row=(v-.015*u)/4.3,k=floor(row),b=row-k-.5;
 const col=u/3.39,n=floor(col),a=col-n-.5;
 const over=((k+n)&1)===0;
 const r=a+.034*sin(PI*b*2+.1*n)+.037*hash(n,k);
 const m=b+.093*sin(PI*(col+k))+.034*hash(k+917,n);
 // Below the fold the upper light skims the horizontal yarns, while
 // on the inclined panel more of the dark warp is visible.
 const lower=step(492,501,h);
 const warp=step(.251,.055,abs(r))*(1-.298*lower);
 const weft=step(.338,.18,abs(m-.029*lower));
 const loft=hash(n+729,k);
 const ver=42+36*bell((r+.057)/.083)+11*loft+6*cos(r*39+b*.5)+25*g;
 const hor=35+9*lower+(55+17*lower)*bell((m+.147)/.097)+8*loft+11*sin(m*44+a)+20*g;
 const crossing=over?mix(hor*weft*(1-.18*warp),ver,warp*(1-.278*lower)):mix(ver*warp,hor,weft);
 const variation=1+.037*noise(x*.021,y*.014)+.062*noise(x*.078,y*.069)+.157*hash(n,k+98);
 const lamp=.788+.293*step(500,491,h)+.115*bell((h-484)/12)+.117*bell((x-285+y*.12)/387)-.024*step(624,992,h);
 const l=(6+crossing*(1.245-.053*lower)+8*g)*variation*lamp;
 return [l*1.017,l,l*1.012];
}

// The stamped protectors wrap over the outside edge into the side wall.
// Only the geometry is symmetric. Keep the key and reflected panel fixed.
function trim(x,y){
 const L=x<500,T=y<539;
 const u=(L?x:1000-x)-29,v=(T?y-25:1053-y);
 if(u>66||v>66||u< -12||v< -12)return;
 const arc=box(u,v,67,67,71,71,30);
 const edge=max(u-32-3.1*step(14,3,v),v-32-3.1*step(14,3,u));
 const radius=7.6,roll=max(u-32+radius,v-32+radius);
 const roundTip=min(u,v)>32-radius?sqrt((u-32+radius)**2+(v-32+radius)**2)-radius:edge;
 const d=max(arc,roundTip);
 return {u,v,d,arc,L,T};
}
function corner(x,h,g){
 const p=trim(x,h*aspect);if(!p)return;
 const {u,v,d,arc,L,T}=p;
 if(d>0){
   if(d>7||arc>.35)return;
   return [5,4,5,.9*bell(d/3.37)];
 }
 const a=(L?1:-1),b=(T?1:-1);
 const tx=clampN(1-(u+4)/26),ty=clampN(1-(v+4)/26);
 const len=sqrt(tx*tx+ty*ty+.003);
 const key=(a*tx*.54+b*ty*.84)/len;
 const center=bell((u-(L?16:21))/10.8)*bell((v-(T?17:20))/9.65);
 const grain=4*g+4.72*noise(1.33*x,.83*h)+3.16*noise(x*.49,.48*h);
 const reflect=(20+14*step(.91,.18,len)+15*key+grain+
  (L?74:26)*center*(T?1:.42)+23*bell((len-.52)/.17)*max(0,key)
  +13*bell((len-.95)/.033)+8*bell((len-.76)/.12))*(T?1:.72);
 const lip=(1-.63*bell((d+.82)/.62))*(1+.69*bell((d+1.79)/.45));
 const l=reflect*lip+28*bell((d+.24)/.28);
 return [l,l*.985,l*.99,step(.02,-.31,d)];
}
function clampN(t){return min(1,max(0,t));}
function pin(x,h,g){
 const p=trim(x,h*aspect);if(!p)return;
 const {u,v,L,T}=p, a=(u-22.1)*(L?1:-1),b=(v-22.1)*(T?1:-1);
 const r=sqrt(a*a+b*b);
 if(r>10)return;
 if(r>6.36)return [6,4,3,.72*bell((r-6.24)/1.53)];
 const theta=(a*.52+b*.84)/max(.06,r);
 const c=bell((a+1.5)/2.1)*bell((b+1.81)/2.13);
 const l=(18+max(0,1-r/5)*17-14*theta+153*c+28*bell((r-4.1)/.52)*(1+theta)-11*bell((r-5.06)/.83)+
   32*bell((r-5.96)/.36)*(1+.9*theta)+g*6)*(T?1:.73);
 return [l*1.03,l,l*.97,1];
}
function feet(x,h,g){
 const y=h*aspect;
 // Short rear protectors rise just over the far edge of the top.
 if(y<19){
   const u=x<500?x:1000-x;
   if(u<65||u>121)return;
   const d=box(u,y,91,15,20,7.08,4.7);
   if(d>.32)return;
   const j=13+g*3+12*bell((d+1.26)/.53)+14*bell((u-81)/2.05);
   return [j,j*.997,j*1.06,step(.32,-.22,d)];
 }
 if(y<1041||y>1069)return;
 const u=x<500?x:1000-x;
 const d=box(u,y,91,1051,24.2,15.2,6.12),c=box(u,y,174,1052,56,11.43,4.29);
 if(d>.32&&c>.32)return;
 const lamp=.56+.44*step(1052,1061,y);
 if(d<0){
   const l=(20+16*bell((u-(x<500?83:97))/8)+5*g+7*bell((d+1.5)/.43)-6*bell((y-1062)/.54))*lamp*(1-.5*bell(d/3.01));
   return [l,l*.986,l*1.013,step(.32,-.22,d)];
 }
 const l=(165+31*bell((u-164)/37)+39*bell((y-1060)/.58)+6*g-146*bell(c/.91)+2*sin(u*.317)-23*bell((y-1055.48)/.54))*lamp;
 return [l*1.04,l*1.025,l*.99,step(.32,-.22,c)];
}

// Fine stipple of the cast nameplate. The edge, type and screws remain
// independently editable. Do not put turbulence filters on the live SVG.
function speck(x,h,g){
 const l=96+91*g+40*noise(x*.51,h*.77)+21*noise(x*.125,h*.08);
 return [l,l,l,1];
}
(async()=>{
 const items=process.argv.slice(2);
 if(!items.length||items.includes('plate'))await render('stipple',0,0,410,120,speck);
 if(!items.length||items.includes('case')){
   await render('shell',0,0,1000,1000,shell);
   await render('cord',0,0,1000,1000,cord);
   await render('shade',0,0,1000,1000,recess);
   await render('board',64,57,872,876,back);
 }
 if(!items.length||items.includes('trim')){
   await render('boots',0,0,1000,1000,feet);
   await render('caps',0,0,1000,1000,corner);
   await render('rivets',0,0,1000,1000,pin);
 }
 if(!items.length||items.includes('cloth')){
   await render('weave',64,57,872,876,cloth);
   // Suppress high-frequency aliasing at ordinary editor and card sizes.
   const source=path.join(root,'recto-weave.webp');
   for(const [name,w,blur] of [['mid',1260,.38],['small',706,.711],['mini',370,.8]]){
     await sharp(source).resize(w).blur(blur).webp({quality:91,alphaQuality:96,effort:5}).toFile(path.join(root,'recto-weave-'+name+'.webp'));
   }
 }
})().catch(err=>{console.error(err);process.exitCode=1;});
