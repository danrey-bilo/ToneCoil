// SE4123. Millimetre dimensions are projected onto a square 1000-unit
// canvas. This offline generator bakes the fixed finish once. The editor
// only composites the layers, and keeps cones and cloth independent.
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
// Pebble grain on the skin is a deformed two-way imprint. Sample height
// first so that the glancing light can reverse on the rolled return.
function vinyl(x,y,roll) {
 const u=x+.19*noise(.51*x,.22*y)+.35*noise(x*.086,y*.071);
 const v=y+.16*noise(x*.24,y*.46)+.45*noise(x*.094,y*.055);
 const a=u*1.595+sin(v*1.694)*.39,b=v*1.765+sin(u*1.613)*.63;
 const crossing=cos(a)*cos(b);
 const tile=(x,y)=>sin(x*1.63+.36*cos(y*1.5))+.94*sin(y*1.53+.22*cos(x*2.9));
 const wave=sin(a*2)+sin(b*2)+1.2*crossing+1.55*tile(u,v);
 return (.125*wave+.33*noise(u*1.14,v*.85)+.37*noise(u*.67,v*.49)+.13*noise(2.07*u,1.9*v))*(1+.19*roll);
}
async function render(name,left,top,w,h,shader,lossless=false){
 const width=w*S,height=h*S,buf=Buffer.alloc(width*height*4);
 for(let j=0;j<height;j++)for(let i=0;i<width;i++){
   const x=(i+.5)/S+left,y=(j+.5)/S+top;
   let v=shader(x,y,hash(i,j));if(!v)continue;
   const o=(i+j*width)*4;
   buf[o]=byte(v[0]);buf[o+1]=byte(v[1]);buf[o+2]=byte(v[2]);buf[o+3]=byte((v[3]??1)*255);
 }
 const out=await sharp(buf,{raw:{width,height,channels:4}}).webp({quality:name==='board'?77:name==='weave'?89:93,alphaQuality:name==='shade'?84:100,effort:5,lossless}).toFile(path.join(root,'se-'+name+'.webp'));
 console.log(name,out.size);
}

// The front is 960 wide. Show a short receding top without tilting the
// baffle or turning any speaker into an ellipse.
function contour(x,y) {
 const t=step(51,11,y);
 return -box((x-500)*(1+.090*t),y,0,500,480,488,24);
}
const aperture=(x,y)=>box(x,y,500,514,434,430,7);
function join(x,y) {
 const dx=abs(x-500);
 const a=abs(dx-434),b=y<514?84-y:y-944;
 return (a-b)*.707;
}
function shell(x,y,g){
 if(x>72&&x<928&&y>90&&y<938)return;
 const q=contour(x,y),inner=aperture(x,y);
 if(q<-.5||inner< -3)return;
 const dx=abs(x-500),top=step(68,39,y),side=step(423,465,dx);
 const edge=max(0,q),roll=step(13,-1,edge);
 const curveY=y+min(0,y-48)*2.34+4.5*step(14,0,q);
 const u=(x-500)*(1+.089*step(51,11,y))+(x<500?-1:1)*2.7*roll;
 // Fine pores change direction over each pressed radius.
 const a=u*1.52+.5*noise(x*.073,y*.12), b=curveY*1.45;
 const h=vinyl(a,b,roll),nx=vinyl(a-.24,b,roll)-h,ny=vinyl(a,b-.24,roll)-h;
 const crests=sin(a*1.53+sin(b*1.72)*.51+noise(.14*a,.11*b))*.59+sin(b*1.65+.37*sin(1.63*a))*.41;
 const joinFront=y<514?84-y:y-944;
 const seam=abs(join(x,y)+.15*noise(x*.95,y));
 const joint=dx>433&&joinFront>0&&y>=42?step(41,49,y)*step(985,969,y):0;
 const line=joint*(.63*bell(seam/.75)-.23*bell((seam-1.22)/.59));
 const p=step(0,37,inner);
 const grain=step(6,0,inner);
 const spec=bell((nx+.083*roll-.04)/.172)*bell((ny+.185-.038*roll)/.156);
 const sky=.15+.68*bell((y-53+3.1*noise(x*.003,y*.02))/10.8)+.31*top+
     (.35+(x<500?.23:0))*side*bell((dx-466)/8.7)+.30*bell((y-953)/7.6);
 const luminance=.77+.24*bell((x-332+.18*y)/458)+.089*bell((x-913)/125)-.155*step(255,995,y);
 const tooth=16+17*h+9.4*g+63*nx+92*ny+spec*77+18*crests;
 const t=(13+28*sky+max(-23,tooth)*(.58+sky*.89))*(.96+.12*noise(a*.085,b*.1)+.09*noise(x*.044,y*.015));
 const shadow=(1-.81*grain)*(.62+.38*step(0,7,q))*(1-.49*roll)*(.92+.08*p);
 const l=4+max(0,t)*shadow*luminance*(1-line)*(1-.59*step(967,988,y));
 return [l*.982,l*.978,l+.28,sat(q*S+.5)*sat(inner+3)];
}
function onRim(t,phase,dust) {
 // Tubular cream strip with a specular crest facing the top left.
 const m=(.92+.072*phase+.046*dust);
 const value=(121+91*bell(t/.675)+50*bell((t+.38)/.265)-66*step(.5,1,t))*m;
 return [value*1.027,value*.965,value*.855];
}
function cord(x,y,g){
 if(x>74&&x<926&&y>92&&y<936)return;
 const q=contour(x,y),l=aperture(x,y);
 if(q<0)return;
 const top=step(49,12,y),dx=abs(x-500),a=dx-434,b=abs(y-514)-430;
 const m=(dx-(401.5-32.5*top-.22*sin(.149*y)))*(x>500?1:-1);
 const light=1-.18*step(0,986,y)+.043*noise(x*.045,y*.045);
 if((y<85||y>942)&&l>1.63){
   const w=1.54+.35*top, d=m/w;
   const nearEdge=step(0,4,q);
   if(abs(m)<3.36&&nearEdge>0){
     if(abs(d)<1.1){
       const color=onRim(d,.96+.19*g,g);
       const intensity=light*(.60+.40*step(2,12,q))*(1-.31*step(968,991,y));
       return [...color.map(v=>v*intensity),nearEdge*step(1.12,.87,abs(d))];
     }
     return [5,3,2,nearEdge*.70*step(3.36,1.52,abs(m))];
   }
 }
 // The stripe is continuous, including the four mitres.
 const r=l-.27+.115*noise(.05*x,.06*y)+.035*g;
 if(r< -4.5||r>5)return;
 const sign=a>b?(x>500?1:-1):(y>514?1:-1);
 const t=r/1.94;
 if(abs(t)<1.15) {
   const color=onRim(t*sign,.56,g);
   const v=light*(1-.083*step(412,434,dx));
   return [...color.map(c=>c*v),step(1.12,.92,abs(t))];
 }
 return [13,8,7,.91*step(r<0?4.5:5,1.4,abs(r))];
}
// The shadow stays with the frame when the removable cloth is lifted.
function recess(x,y,g){
 const x1=abs(x-500),y1=abs(y-514);
 if(x1<336&&y1<309)return;
 const d=-aperture(x,y);
 if(d< -1.5)return;
 const u=max(0,d),top=y<514&&y1+4>x1,left=x<500&&x1>=y1+4;
 const depth=top?1:left?.77:.52;
 const occ=(.80*bell(u/(top?8:4.7))+.22*bell(u/(top?18:9))+.16*bell(u/45))*depth;
 const edge=(.65+.18*noise(.31*x,.11*y))*step(3.9,.97,u);
 return [11,7,5,sat(occ+edge+.018*g*step(28,1,u))*step(-1.5,0,d)];
}
function back(x,y,g){
 const j=21.5+6*noise(.018*x,.014*y)+4.2*noise(.54*x,.099*y)+3.6*g+5*noise(.65*x,.65*y);
 return [j*.98,j*.986,j];
}

// Continuous salt-and-pepper basket weave. Two lighter twisted yarns face
// the key light. Paired warp strings catch it between successive picks.
function cloth(x,y,g){
 const u=x+.6*noise(.038*x,.024*y)+.82*noise(x*.007,y*.016)+.123*noise(.21*x,.22*y)+.065*g;
 const v=y+.49*noise(.021*x,.017*y)+.69*noise(.005*x,.017*y)+.14*noise(.127*x,.12*y)+.034*g;
 const period=7.98,rowHeight=2.81;
 const k=floor(v/rowHeight);
 const t=u/period+(k&1)*.5;
 const n=floor(t),r=t-n-.5;
 const b=2*(v/rowHeight-k)-1;
 const factor=1+.07*hash(k+42,n)+.089*noise(x*.082,.026*y);
 const h=b+.045*sin(u*3.1)+.063*hash(n,k);
 const dx=abs(r);
 const twine=step(.992,.575,abs(h)/factor)*step(.406,.261,dx);
 const yarn=sin(h*8.15+r*1.1+g*.19)+.65*cos(h*18.84+r*1.71);
 const turn=bell((h+.29)/.38);
 const vertical=sin(2*PI*(u*4/period+.031*noise(u*.41,y*.087)));
 const groove=cos(2*PI*(u*2/period));
 const binding=bell((abs(r)-.44)/.056);
 const warp=hash(floor(2*u/period),18);
 const dark=61+16*vertical+12*groove+19*bell((b+.73)/.18)+14*g+5*warp+binding*(45+9*warp);
 const natural=171+37*turn+24*yarn+15*g+29*hash(k,n)+3.1*hash(7,k)+2.4*hash(n,17);
 const spec=1-.18*step(.06,.41,dx)-.18*step(.23,.89,h);
 const l=mix(max(18,dark),natural*spec,twine);
 const light=(1.04-.134*step(60,990,y)+.078*bell((x-295+y*.23)/369)+.043*noise(x*.014,y*.017)+.043*noise(x*.096,y*.17));
 const tone=l*light;
 const scale=.025*noise(x*.031,y*.059);
 return [tone*1.06,tone*1.014,tone*(.917+scale)];
}

(async()=>{
 const items=process.argv.slice(2);
 if(!items.length||items.includes('case')){
   await render('shell',0,0,1000,1000,shell);
   await render('cord',0,0,1000,1000,cord);
   await render('shade',0,0,1000,1000,recess);
   await render('board',62,80,876,868,back);
 }
 if(!items.length||items.includes('cloth')){
   await render('weave',62,80,876,868,cloth);
   // Suppress high-frequency aliasing at ordinary editor and card sizes.
   const source=path.join(root,'se-weave.webp');
   for(const [name,w,blur] of [['mid',1260,.69],['small',706,.72],['mini',370,.8]]){
     await sharp(source).resize(w).blur(blur).webp({quality:91,alphaQuality:96,effort:5}).toFile(path.join(root,'se-weave-'+name+'.webp'));
   }
 }
})().catch(err=>{console.error(err);process.exitCode=1;});
