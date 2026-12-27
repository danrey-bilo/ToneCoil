// Iron Horizon · Shimmer Reverb. A clean cast case with a fine, continuous
// powder coat. Full metal remains under each control and under every legend.
// node hardware/renderer/shimmer-case.cjs
const sharp=require('sharp');
const path=require('node:path');
const dir=path.resolve(__dirname,'../art/stock');
sharp.concurrency(1);

const {floor,abs,sqrt,sin,cos,min,max,exp,PI}=Math;
const sq=x=>x*x,bell=x=>exp(-x*x);
const sat=x=>min(1,max(0,x));
const cubic=x=>sat(x)**2*(3-2*sat(x));
const byte=x=>min(255,max(0,Math.round(x)));
const hash=(x,y,n=91213)=>{
 let q=(Math.imul(x,0x684ea70b)+Math.imul(y,0x2965d785)+n)|0;
 q=Math.imul(q^(q>>>16),0x45d9f3b);
 q=Math.imul(q^(q>>>16),0x45d9f3b);
 return ((q^(q>>>16))>>>0)/2147483648-1;
};
function noise(x,y,seed){
 const X=floor(x),Y=floor(y),a=cubic(x-X),b=cubic(y-Y);
 return (hash(X,Y,seed)*(1-a)+hash(X+1,Y,seed)*a)*(1-b)+
        (hash(X,Y+1,seed)*(1-a)+hash(X+1,Y+1,seed)*a)*b;
}

async function sheet(name,w,h,S,fn,quality=95){
 const width=w*S,height=h*S,rgba=Buffer.alloc(width*height*4);
 for(let j=0;j<height;j++)for(let i=0;i<width;i++){
   const k=(j*width+i)*4;
   const val=fn((i+.5)/S,(j+.5)/S,i,j);
   if(!val)continue;
   for(let c=0;c<4;c++)rgba[k+c]=byte(val[c]);
 }
 const file=path.join(dir,'shimmer-'+name+'.webp');
 await sharp(rgba,{raw:{width,height,channels:4}}).webp({
    quality,alphaQuality:100,smartSubsample:true,effort:5
 }).toFile(file).then(info=>console.log(file,info.size));
}

const mix=(a,b,t)=>a+(b-a)*t;
function metal(x,y,i,j){
 const X=(x-40)/1002,Y=(y-16)/1431;
 const r=69,dx=abs(x-541)-(501-r),dy=abs(y-731.5)-(715.5-r);
 const ex=max(0,dx),ey=max(0,dy),corner=sqrt(ex*ex+ey*ey);
 const d=r-min(0,max(dx,dy))-corner;
 if(d<-.5)return;
 const ny=corner?ey/corner:+(dy>dx);
 const nx=corner?ex/corner:1-ny;
 const left=nx*+(x<541),right=nx-left,top=ny*+(y<731),lower=ny-top;
 // Surface grains and their two directional derivatives. No repeated tile,
 // airbrushed disc or dark spot at any of the six shaft centres.
 const pepper=hash(i,j,65483);
 const edge=noise(1.13*x,.9*y,802);
 const roll=noise(.47*x,.46*y,2775);
 const small=noise(.21*x,.23*y,13975);
 const large=noise(.067*x,.069*y,1339);
 const rise=noise(.515*x+.32,.53*y+.385,2739)-noise(.515*x-.32,.53*y-.385,2739);
 const tooth=rise*.92+edge*.38+pepper*.52+small*.195+.178*roll+.137*large;
 const h=d+roll*.41+edge*.21+small*.322;
 const glaze=bell((.79+rise*.36+edge*.166+pepper*.202)/.432);
 // Short diagonal grains follow the grazing direction. Pair each ridge
 // with its own narrow shade rather than spreading uncorrelated noise.
 const U=(x+y)*.493,V=(y-x)*.301;
 const crest=noise(U+.43,V,1351),dip=noise(U-.43,V,1351);
 const stipple=(crest-dip)*9.4;
 const texture=tooth*3.79+glaze*25+pepper*3.52+edge*2.34+roll*1.42+stipple;
 const shade=6.45*(1-X)+2.53*(1-Y)+
    9.81*bell((X-.084)/.47)*bell((Y+.07)/.27)+1.62*noise(X*4.68,Y*4.12,2167);
 const q=54.28+shade+texture-3.12;
 const plane=[q-43.9+roll*1.1,q,q-.63+small*.66];
 const glint=bell((h-29.33+1.6*rise)/6.36)*(.76+.21*tooth+.61*glaze);
 const narrow=bell((h-28.13+rise*1.91)/1.826)*(.63+.45*tooth);
 const warm=bell((X-.034)/.447)*bell((Y-.044)/.492);
 const flare=bell((x-83)/32)*bell((y-60)/36);
 const high=glint*(top*(29+14*warm)+left*(17+13*warm)+flare*79)+
      narrow*(6*left+4*top+flare*66);
 const amount=1-cubic((h-8)/(23.6+lower*24+right*8));
 const depth=(1-cubic((h-12)/32))*lower;
 const tint=3*left+9*top+11.4*right-12.1*lower;
 const edgeV=21.5+tint+4.4*bell(h/3.2)+texture*.329+3.46*warm;
 const side=[edgeV+2.67*lower,edgeV+16.9+9*left+11*top-6.9*lower,edgeV+16.1+8*left+10*top-7.5*lower];
 const occlusion=lower*(16*bell((h-40)/7.8)+6*bell(h/9)+6*bell((h-31)/12))+
    right*(8.8*bell((h-21)/6.7)+9.4*bell((h-30)/8.1));
 const rgba=plane.map((v,k)=>mix(v,side[k],amount)+high*(k?1:1.074)+
   (k?0:-6)*(right-.52*lower)*bell((h-22)/10.7)-occlusion+depth*(2.2+.19*h));
 return [...rgba,sat(d*2+.5)*255];
}

// Side nuts shown in projection. Turned thread, chamfer, flats, washer
// and barrel are shaded in their own local axes and separately replaceable.
function socket(X,Y,i,j,right){
 const seed=right?273:982;
 const x=right?47-X:X,y=Y-56;
 const t=y/52,g=hash(i,j,seed),rub=noise(x*.45,y*.3,seed);
 const r=abs(y),curve=t*t;
 const D=x-1.1-2.37*curve+.094*rub;
 const body=x-19.51-2.75*curve+.15*rub;
 const d=body>0?min(52-r,body*2.35+40.2-r):min(D,40.5-r-1.46*sat(2.34-D));
 if(d<-.7)return;
 const key=bell((t+.351)/.231),strip=bell((t+.11)/.122);
 const tone=right?.89:1;
 const thread=cos((x+.018*y+rub*.061-curve*1.74)*1.84);
 let L=103+key*102+strip*68-42*bell((t-.511)/.292)+32*bell((t-.724)/.105);
 let value=L*(.711+.171*thread-.12*bell((D-5)/1.1))+
   48*bell((D-2.3)/1.93)+27*bell((t+.571)/.095);
 if(body>=0){
    const u=t+(right?.031:.106)+g*.002;
    const edge=body-3.1+.94*curve;
    const light=124+94*bell((u+.32)/.44)+32*bell((u+.726)/.106);
    const flats=u<-.641?110:u<.026?light:u<.591?77+12*bell((u-.321)/.18):112;
    const flash=51*bell((u+.633)/.016)+37*bell((u-.027)/.011)+35*bell((u-.59)/.012);
    value=mix(62+.39*L,flats+flash,cubic((edge+1.28)*.481))+88*bell((edge+.51)/1.19);
    value+=26*bell((edge-1.03)/.54)+33*bell((x-37.3)/.529);
    value*=1-.62*cubic((x-37.5)/2.35);
 }
 value+=g*13+rub*9;
 return [value*1.042*tone,value*.994*tone,value*.924*tone,255*sat(d*2+.5)];
}
function dc(X,Y,i,j){
 const u=(X-60)/56.3,v=Y-1.2-3.06*u*u;
 const d=min(v-3.36*sq(max(0,(abs(u)-.922)/.086)),56.3*(1-abs(u)));
 if(d<-.5)return;
 const g=hash(i,j,782);
 const c=21.8+9*g+39*bell((u+.201)/.206)+17*bell((u-.542)/.274)+
    33*bell((v-1.14)/1.23)+15*bell((v-3.8)/.71)-11*bell((v-9)/1.89);
 return [c*.99,c,c+2,255*sat(d*2+.5)];
}
// Turned steel retainer. The clear illuminated dome is its own pass.
function bezel(X,Y,i,j){
 const x=X-50,y=Y-50,r=sqrt(x*x+y*y),a=Math.atan2(y,x);
 if(r>49.7)return;
 const hot=bell((a+2.35)/.572),soft=bell((a-.624)/.826);
 const g=.54*hash(i,j,71)+.42*noise(X*.75,Y*.8,279);
 const rr=r+.14*g;
 const lathe=11*cos(rr*5.36)+7*cos(rr*3.21);
 const curve=bell((rr-44)/3.17);
 const rim=bell((rr-44.8-1.19*cos(a+.476))/1.013);
 let v=24+14*hot+curve*(137+96*hot-38*cos(a*3+1.22)*cos(a-.421))+
    rim*(95+138*hot)+63*bell((rr-47.92)/.636)*soft+16*g+lathe*curve;
 v+=bell((rr-40.558)/1.52)*(117*soft+47);
 if(r<37.4)v*=.36;
 return [v*1.072,v*.988,v*.888,255*sat((49.4-r)*2)];
}
async function bake(){
 await sheet('case',1082,1453,2,metal,97);
 for(const [seq,key] of ['out','in'].entries())
    await sheet(key,47,112,4,(x,y,i,j)=>socket(x,y,i,j,seq),98);
 await sheet('dc',120,25,4,dc,98);
 await sheet('ring',100,100,2,bezel,98);
}
bake().catch(error=>{console.error(error);process.exitCode=1;});
