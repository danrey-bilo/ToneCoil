// DR103 shell. Geometry is in 1600 x 667 panel coordinates. Offline finish
// only. The client decodes each material once and never runs this generator.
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
function lamp(x,y) {
 return .69+.31*bell((x-392-y*.23)/657)+.13*bell((x-1500)/164);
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
 const out=await sharp(buf,{raw:{width,height,channels:4}}).webp({quality:93,alphaQuality:100,effort:5,lossless}).toFile(path.join(root,'hi-'+name+'.webp'));
 console.log(name,out.size);
}
function wrap(x,y,grain) {
 const cut=box(x,y,800,351,757,251,13);
 if(cut < -13 || (cut < -1 && y>527 && x>199 && x<1401))return;
 const side=step(77,32,y);
 const xx=(x-800)*(1+.035*side*side);
 const d=-box(xx,y,0,338,796,305,52);
 if(d<-.45)return;
 const far=max(0,abs(xx)-739);
 const seam=y-(83+far*.154);
 const upper=step(119,87,y);
 const u=x+max(0,-d);
 const y2=y+min(0,seam)*1.72+3*step(5,0,d);
 const edge=max(0,d),roll=step(22,0,edge);
 const h=vinyl(u,y2,roll);
 const nx=vinyl(u-.26,y2,roll)-h,ny=vinyl(u,y2-.26,roll)-h;
 const topKey=bell((seam+13)/14.9),baseKey=bell((y-611)/9);
 const lr=(x<800?.82:.61)*bell((cut-32)/13);
 const sky=mix(mix(.55*lr,.5*baseKey,step(578,615,y)),.06+.54*topKey+.29*step(-.4,15,-seam),upper);
 const gloss=bell((nx+.07)/.21)*bell((ny+.185-.038*roll)/.156);
 const fibre=sin(u*1.52+.44*sin(y2*1.58)+noise(.031*u,.056*y2)+.55*noise(.17*u,.36*y2));
 const tooth=sin(y2*1.59+.69*fibre+noise(.048*u,.071*y2));
 const nap=1+.09*noise(x*.33,y2*.13)+.1*noise(x*.04,y2*.071);
 const grainLight=(16+17*h+9*grain)+(55*nx+94*ny)+gloss*78+(8.3*fibre+12*tooth)*nap;
 const l=lamp(x,y);
 const tone=(17+32*sky+max(-25,grainLight)*(.63+sky)*nap)*(1-.56*roll)*(.72+.28*l);
 const ridge=1-.91*step(7,-2.5,cut);
 const crease=step(31,43,y)*(.82+.18*step(3,14,abs(cut-9)));
 const lum=(tone*ridge+5)*(.76+.24*crease)*(.58+.42*step(0,7,d))*(1-.53*step(622,645,y));
 return [lum*.947,lum*.957,lum+.8,sat(d*S+.5)];
}
function facing(x,y,g) {
 const trim=-box(x,y,800,351,757,251,13);
 const lip=box(x,y,800,539,611,122,6.6);
 if(trim<-.45||lip<-.45)return;
 const edge=min(trim,lip);
 const nx=step(16,0,edge);
 const u=x+.39*noise(.11*x,.042*y)+2.6*nx*(x<800?1:-1);
 const v=y+.28*noise(.068*x,.114*y)+4.8*nx;
 const a=vinyl(u,v,0),b=vinyl(u-.37,v,0)-a,c=vinyl(u,v-.33,0)-a;
 const u1=1.35*(u+1.23*noise(.053*u,.026*v)+.41*noise(.32*u,.49*v)+.28*noise(.083*u,.33*v));
 const v1=1.68*(v+1.27*noise(.048*u,.058*v)+.31*noise(.37*u,.27*v)+.21*noise(.116*u,.19*v));
 const fold=sin(u1+cos(v1)*.52),warp=sin(v1+.47*sin(u1));
 const peaks=bell((fold-.12)/.51)*bell((warp-.29)/.84);
 const ridge=sin(u1*2)*.75+cos(v1*2)*.63+warp+fold;
 const fill=.91+.156*bell((x-134)/450)+.114*noise(.0046*x,.008*y)+.066*noise(.029*x,.04*y);
 const buff=bell((b+.092)/.191)*bell((c+.22)/.14);
 const value=(25+14*a+g*10+22*b+32*c+buff*32+noise(.78*u,.84*v)*8+17*peaks+9.1*ridge)*fill;
 const ambient=step(0,20,trim)*step(-1,15,lip);
 const luminance=6+max(6,value)*(.43+.57*ambient)*(1-.29*step(136,102,y));
 return [luminance*.957,luminance*.96,luminance,sat(edge*S+.5)];
}
function cheek(x,y,g){
 const inset=box(x,y,800,539,612,123,7.5);
 const hole=box(x,y,800,545,586,111,3.8);
 if(inset>.3||hole<-.4||y>600)return;
 const drop=min(x-188,1412-x);
 const line=y-416;
 const v=min(drop/26,line/18);
 const top=line*1.44<drop;
 const h=vinyl(x+v*5,y+v*2,0);
 const tone=(top?19:x<800?28:40)*(1-.78*step(.06,1,v))+(h*18+g*6+7)*(.3+.7*step(1,0,v));
 return [tone*.97,tone,tone*1.04,sat(min(-inset,hole)*S+.5)*step(600,588,y)];
}
function plate(x,y,g) {
 const near=min(1386-x,x-214);
 const glow=bell((x-468+.46*y)/266)+.49*bell((x-1213)/196);
 const side=step(-6,18,near),v=step(425,464,y);
 const ground=13*step(527,591,y);
 const value=(18+6.6*glow+ground+noise(x*.035,y*1.81)*2.7+1.6*g)*(.34+.66*side)*(.24+.76*v);
 const bounce=2*bell((x-1296)/109);
 const recess=.2+.8*step(600,589,y);
 const glint=bell((y-590.25)/1.07)*(.46+.12*noise(x*.032,1)+.18*noise(.78*x,.1))*152;
 const col=value*recess+glint;
 return [col+bounce,col*.96,col*.965];
}
function feet(x,y,g){
 const z=x<800?x-145:x-1451;
 const h=y-656;
 const d=-box(z,h,0,-12,43-step(-3,6,h),22.2,6);
 if(d<-.33)return;
 let v=15+11*bell((z+17)/13)+5*bell((z-34)/6)+2*g+2*noise(z*.39,h*.85);
 v*=.29+.7*step(635,651,y);
 v*=1-.62*step(1,10,h);
 return [v*.976,v,v*1.03,sat(.5+d*S)];
}
async function body(){
 await render('frame',0,31,1600,614,wrap);
 await render('vinyl',42,99,1516,504,facing);
 await render('return',186,414,1228,188,cheek);
 await render('panel',199,423,1202,177,plate);
 await render('feet',92,631,1416,36,feet,true);
}

// Chrome cleats and leather strap. The crown and hardware are independent,
// so relighting a single clip does not alter the silhouette of the grip.
const metal=t=>{
 const stops=[[0,37],[.052,155],[.122,219],[.16,252],[.225,157],[.31,73],[.39,42],[.46,33],[.64,47],[.702,70],[.74,139],[.817,104],[.89,186],[.969,91],[1,40]];
 for(let j=1;j<stops.length;j++){
  const [a,c]=stops[j-1],[b,d]=stops[j];
  if(t<=b)return mix(c,d,step(a,b,t));
 }
 return 17;
};
const arc=x=>5.8+20.5*((x-800)/216)**2;
function strap(x,y,g){
 const u=(x-800)/217;
 const v=y-arc(x);
 const h=20.2+3.4*bell(u/.57);
 const t=v/h;
 if(abs(u)>1.063||t<0||t>1)return;
 const edge=step(.16,0,t)+step(.85,1,t);
 const l=.78+.12*cos(u*PI*2)+.113*noise(.04*x,.16*y);
 const h1=bell((t-.186)/.17),h2=bell((t-.48)/.12);
 const v1=noise(.276*x,.57*v);
 const lip=(1-.48*edge)*(1-.59*step(.843,.997,abs(u)));
 const lum=(25+35*h1+9*h2+12*bell((t-.087)/.039)+v1*5+10*g+4*noise(x*1.61,y))*l*lip;
 return [lum*.96,lum*.98,lum+1,sat(min(t,1-t)*h*S)];
}
function buckle(x,y,g){
 const left=x<800,dir=left?1:-1;
 const q=abs(x-800);
 const u=q-220;
 const dx=u-64,dy=y-38+dx*.018+.52*dir;
 const v=y-(26.1+.138*(q-216));
 const joint=box(u,v,5.2,10.65,14.4,10.12,3.5);
 const cap=box(u,dy,64,0,48.5,10.05,3.25);
 if(min(joint,cap)>.3)return;
 const scratch=noise(x*.65,y*3.54)*6.8+noise(x*1.52,y*.84)*3.1+g*7;
 let value;
 if(cap>joint){
    const t=(v-.64)/20.15;
    const c=1-.52*bell((u+6)/.83)-.26*bell((u-10.71)/1.15);
    value=metal(t+.014*cos(u/3)+.008*noise(x*.11,y*.33))*c+scratch;
    value*=.73+.27*cos(u*.14+dir*1.35);
    value+=92*bell((t-.206)/.084);
    value+=84*bell((u+5)/1.22)+57*bell((u-8.5)/1.7);
 }else{
    const turn=44-abs(dx),p=(dy+10.05)/20.1;
    const end=step(7,-3,turn);
    const t=p+.081*end+.029*dx/45+.016*noise(.031*x,dir);
    const illum=metal(t);
    const reflected=17+67*bell((dx+dir*25)/17)+38*bell((dx-12*dir)/11)+16*bell((dx+4)/3);
    const room=.23+.59*bell((t-.573)/.178);
    value=mix(illum*.94+reflected*.24,reflected,room*.59)+scratch;
    value+=bell((p-.291+dx*.00037)/.047)*52;
    value+=bell((p-.123+dx*.00061)/.038)*37;
    value*=1-.48*bell((p-.68+.014*dir)/.041);
    value+=22*bell((p-.854)/.048);
    value+=82*bell((p-.147)/.079)+19*bell((p-.39)/.043);
    value=mix(value,metal(.96*end+.048),step(7.5,2.1,turn))*(1-.38*step(-1,1,cap));
    value*=1-.56*step(.856,1,p);
    value+=73*bell((turn+1.59)/1.8);
    const window=bell((dx+22*dir+4*p)/17)*bell((p-.27)/.149);
    const dim=bell((dx-27*dir)/34)*bell((p-.56)/.17);
    value=value*(.94+.07*sin(p*22+dx/14)-.51*dim)+window*61;
    value+=11*noise(.33*x,.82*y)+5*noise(x*.225,y*.16);
    if(dx<-42.9) value*=1-.53*bell((dx+44.3)/.97);
 }
 return [value*1.027,value*.995,value*.949+4,sat(.5-min(joint,cap)*S)];
}
function seat(x,y){
 const q=abs(x-800),d=y-arc(x)-28;
 const a=.66*bell((q-285)/52)*bell((y-48)/3.45);
 const b=.58*step(346,319,q)*bell((y-49)/10.5);
 const c=.31*step(247,188,q)*bell((d-5)/10.4);
 return [4,2,2,sat(a+b+c)];
}
function cord(x,y,g) {
 const u=x-800,v=y-349.5;
 const left=x<800;
 const si=left?1:-1;
 const side=abs(u)-746,turn=abs(v)-232.5;
 const border=box(u,v,0,0,754.3,240.8,8.3);
 const atBottom=step(541,565,y);
 const tail=6.45*step(603,571,abs(u));
 const path=border+atBottom*tail+.32*noise(.028*x,.028*y);
 const segment=abs(u)>568||y<565;
 const cross=y-321-.43*sin(.007*x);
 const divider=abs(u)<754&&abs(cross)<6;
 const low=y>500,top=y<120;
 const tieX=low?711:709-(22*step(73,24,y));
 const tie=abs(u)-tieX-.32*sin(y*.133);
 const seam=abs(tie)<7.8&&(y>=590&&y<=642||y>=33&&y<=107);
 let d,offset,power,shadow;
 if(divider && path < -4.18){
  d=abs(cross);offset=cross;power=2.76;shadow=cross-2.53;
 }else if(segment&&abs(path)<11){
  d=abs(path);power=4.2;
  offset=path*mix(.79,-1+2*step(150,504,y),step(0,7,turn));
  shadow=path-mix(1.47,top?-3.1:2.8,step(3,8,turn));
  if(atBottom>.95&&abs(u)<576.25)d=sqrt((576.25-abs(u))**2+path*path);
 }else if(seam){
  d=abs(tie);offset=tie*(left?-1:1);shadow=offset-1.6;power=2.69;
 }else return;
 const dir=offset/power;
 const body=step(power+.16,power-.16,d);
 const hold=.78*bell(shadow/(power*1.27))+.48*bell(d/(power*1.17));
 if(body<=.001)return [2,3,3,min(.93,hold)*(low&&abs(u)<585?step(571,577,abs(u)):1)];
 const join=divider||seam?1:.985-.075*bell((side-7)/9)*bell((turn-7)/11);
 const lum=(185+52*bell((dir+.32)/.44)-67*step(.17,1,dir)-38*step(-.67,-1,dir)
   +grain(x,y)+4*g)*join*(.903+.097*lamp(x,y));
 const k=seam&&abs(path)>=11?(.27+.73*step(32,44,y)*step(645,634,y)*step(99,89,low?50:y)*(low?.16+.84*step(599,615,y):1)):1;
 const light=lum*k*(.946+.054*bell((y-221)/177))*(low?.51+.49*step(571,582,abs(u)):1);
 return [light*1.065,light,light*.882,body];
}
// Convex red acrylic lens. The hot filament shines through the same
// concentrically turned Fresnel surface as the unpowered backing.
function pilot(on,shiny){
 return (x,y,g)=>{
   const u=(x-48)/46,v=(y-48)/46;
   const r=Math.hypot(u,v),phi=Math.atan2(v,u);
   if(r>1.015)return;
   const outer=step(.73,.85,r),bevel=step(.947,1,r);
   const texture=noise(x*.81,y*.86)*.025+.027*g;
   const irregular=r+.0035*noise(.29*x,.23*y);
   const glint=(a,w)=>bell((irregular-a)/w);
   const arc=(a,b)=>bell((u-a)/b);
   const alpha=sat(.5+(1-r)*118);
   if(shiny){
     const key=bell((v+.179+u*.36)/.12)*arc(-.396,.079)*1.13+
       ((.78*bell((u-.34)/.083)+.51*bell((u-.262)/.056))*bell((v+.263-u*.06)/.13));
     const strip=bell((r-.883)/.035)*step(.15,-.86,v)*(.71+.4*cos(8.7*phi));
     const scatter=.26*glint(.649,.017)+.33*glint(.783,.023)+.13*glint(.987,.011);
     const hot=key+strip+scatter*step(.22,-.57,v);
     const a=hot+.19*bell((r-.517)/.107)*step(.4,-.23,v)+.14*glint(.888,.049)*step(-.4,.75,v);
     return [255,213+32*key,189+51*key,alpha*sat(a*(1+2*texture))];
   }
   const lens=(.46+.28*v-.176*u+.07*cos(phi*7)+texture);
   const rim=.33+.52*outer-.4*bevel-.18*glint(.771,.05)+.19*glint(.872,.041);
   const cam=glint(.578,.069)+.44*glint(.629,.011);
   const bulb=bell((u+.014)/.199)*bell((v-.061)/.105);
   const hot=bell((r-.031)/.366);
   const bounce=bell((r-.374)/.089)*(.6+.31*cos(15*phi+.2)+.32*sin(phi*6));
   if(on){
     const a=(.135+.74*hot+.72*bulb+.39*glint(.511,.13)+.18*bounce+.22*glint(.885,.118))*(1+texture);
     return [255,18+87*hot+123*bulb+17*bounce,4+12*hot+79*bulb,alpha*sat(a)];
   }
   let ruby=26+95*rim+45*lens+39*cam+18*bounce+38*bulb+34*glint(.16,.095)-18*glint(.31,.04);
   ruby=(ruby+22*outer)*(1+texture);
   return [ruby,ruby*.1+3,ruby*.085+3,alpha];
 };
}
const grain=(x,y)=>3*noise(x*.2,y*.2)+2*noise(x*.88,y*.96);
async function fittings(){
 await render('glass',0,0,96,96,pilot(false,false),true);
 await render('filament',0,0,96,96,pilot(true,false),true);
 await render('gloss',0,0,96,96,pilot(false,true),true);
 await render('strap',563,1,474,62,strap,true);
 await render('cleats',461,17,678,44,buckle,true);
 await render('seat',437,31,726,54,seat,true);
 await render('cord',32,32,1536,613,cord,true);
}
(async()=>{
 if(!process.argv.includes('--fittings'))await body();
 if(!process.argv.includes('--shell'))await fittings();
})().catch(e=>{console.error(e);process.exitCode=1;});
