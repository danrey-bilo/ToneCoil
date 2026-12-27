// JC-120 effects-channel insert. Offline lacquer, enamel and brushed edges.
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
 const out=await sharp(buf,{raw:{width,height,channels:4}}).webp({quality:95,alphaQuality:100,effort:4,lossless}).toFile(path.join(root,'jz-face-'+name+'.webp'));
 console.log(name,out.size);
}

function underlying(x,y,g){
 const k=step(88,215,y);
 const f=bell((x-505)/463)+.65*bell((x-1390)/233);
 const n=3.6*g+1.6*noise(x*1.5,y*1.4)+1.2*noise(.01*x,1.3*y);
 const inner=min(box(x,y,672,155,608,67,6),box(x,y,1411,155,125,67,6));
 if(inner>0){
   const b=188+30*f-34*k+8*g+8*noise(.005*x,y*1.15)+39*bell((y-86)/2)
    -45*bell((y-82)/1.8)+52*bell((y-222)/1.1)-37*bell((y-228)/2.3)+56*bell((inner-1.6)/1.45);
   const v=b*step(76,85,y)*step(237,226,y);
   return [v*.96,v,v*1.045];
 }
 const b=17+4*f+5*(1-k)+n+9*step(215,92,y);
 const bevel=16*bell((inner+2.6)/.78)-9*bell((inner+1.3)/.64);
 return [b+bevel,b+bevel+2.6,b+bevel+5.3];
}
function screen(x,y,g){
 const panel=(xc,yc,w,h,r)=>-box(x,y,xc,yc,w/2,h/2,r);
 const blue=panel(515,159.5,750,105,4.6),gold=panel(1089,159.5,358,105,4.6);
 const logo=panel(1408,122,222,38,4.4);
 const sign=max(panel(1330,180,66,61,4),panel(1399,180,60,61,4),panel(1477,180,84,61,4));
 const d=max(blue,gold,logo,sign);
 if(d<-.9)return;
 const tone=6*cos(.005*x-1.4)+3.3*g+1.6*noise(x*.54,y*1.4)+.94*noise(.01*x,y*2.7)+7*step(210,119,y);
 const rgb=d===gold?[97,79,44]:d===sign?[21,21,24]:[47,60,69];
 const edge=step(1.54,.48,d)*(.63+.18*step(211,106,y));
 const spec=5*bell((x-1090)/110)+2*bell((y-135)/68);
 return [...rgb.map((v,i)=>mix(v+tone+spec,153+12*i+tone,edge)),sat(.5+d*S)];
}
function recess(x,y,g){
 const sides=min(x-60,1540-x);
 const band=step(228,238,y);
 const lower=step(216,233,y)*step(242,226,y)*.29;
 const s=1-(1-.87*exp(-sides/8))*(1-.83*exp((75-y)/11))*(1-lower);
 return [6+g*1.9,6.6+g*2,8+g*2,max(s,band)];
}
(async()=>{
  await render('metal',60,74,1480,168,underlying);
  await render('ink',60,74,1480,168,screen);
  await render('shade',60,74,1480,168,recess);
})().catch(err=>{console.error(err);process.exitCode=1;});
