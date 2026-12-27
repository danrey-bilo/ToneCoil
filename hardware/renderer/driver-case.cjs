// Orthographic face of the early four-pot Chandler with the black side plates.
// node hardware/renderer/driver-case.cjs. No dial, button, lettering or baked
// hole shadows. All of these remain removable in the editor.
const sharp=require('sharp');
const path=require('node:path');
const dir=path.resolve(__dirname,'../art/stock');
sharp.concurrency(1);
const S=4,width=360*S,height=620*S;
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
function layer(name,pixel){
 const rgba=Buffer.alloc(width*height*4);
 for(let j=0;j<height;j++)for(let i=0;i<width;i++){
   const k=(j*width+i)*4;
   const val=pixel((i+.5)/S,(j+.5)/S,i,j);
   if(!val)continue;
   for(let c=0;c<4;c++)rgba[k+c]=byte(val[c]);
 }
 const file=path.join(dir,'driver-'+name+'.webp');
 return sharp(rgba,{raw:{width,height,channels:4}}).webp({
    quality:name==='sides'?97:91,alphaQuality:100,smartSubsample:true,effort:5
 }).toFile(file).then(info=>console.log(file,info.size));
}
// d is measured in the plane from the outer tangent of a rolled end.
// The radius changes the apparent slope very quickly at the first pixel.
function bend(d,r){
 const v=sat(1-d/r);
 return 1-sqrt(1-v*v);
}
async function bake(){
 await layer('sides',(x,y,i,j)=>{
   const right=x>180,d=right?360-x:x;
   const t=y-4.9,b=614.24-y;
   const round=bend(t,23)+bend(b,30);
   const wobble=.034*noise(.57*x,.94*y)+.015*sin(y*1.1);
   const v=d-(right?1.26:1.04)-3.08*round-wobble;
   const a=sat(min(t,b,v,10.06-d-1.6*round)*S+.5);
   if(!a)return;
   const sampled=noise(y*2.86,x*2.52)+.62*hash(i,j,3267)+.32*noise(.42*x,.32*y);
   const edge=bell((v-.59)/.35),lip=bell((7-d-.16*round)/.28);
   const skimmer=bell((v-2.67+.55*round)/2.84);
   const light=17+4*sin(.011*y+4)+3*sampled+2*noise(x*.29,y*.053)-9*cubic((y-573)/34);
   const grip=.49+.10*cos(y*.027)+.089*noise(.48*x,.12*y)+.067*sampled;
   const gleam=(right?46:69)*edge+(right?16:23)*skimmer*grip+56*lip*grip+35*round;
   const tone=light+gleam*(1+.12*sampled);
   return [tone*1.02,tone*.989,tone*.952,a*255];
 });
 await layer('enamel',(x,y,i,j)=>{
   const t=y-3.23,b=615.66-y;
   const k=bend(t,32),h=bend(b,38);
   const left=x<180;
   const rim=(left?x:360-x)-7.62+.42*(k+h)+.019*noise(.23*x,.82*y);
   const a=sat(min(t,b,rim)*S+.5);
   if(!a)return;
   const X=x/360,Y=y/620;
   const fall=1-.55*X-.82*Y;
   const warm=bell((X-.45)/.64)*bell((Y-.33)/.62);
   const casts=1.03+.19*noise(x*.041,y*.035,613);
   const haze=1.19*noise(.020*x,.019*y)+1.2*noise(.056*x,.055*y,7532);
   const peel=(2.65*noise(1.47*x,1.56*y)+1.63*noise(2.42*x,2.25*y)+
        1.36*noise(.54*x,.52*y,72114)+1.85*hash(i,j))*casts;
   // At the two folds the direction of the normal changes. Keep the
   // highlight on the upper roll separate from the brown reflected floor.
   const roll=13*bell((k-.139)/.168)-39*k*k-72*h-66*h*h;
   const bottom=14*bell((b-9.14)/9.3)+10*bell((b-2.7)/3.12);
   const grain=(peel*(.96+1.9*k+1.9*h)+haze);
   const contact=-(left?43:48)*exp(-max(0,rim)*1.79)+(left?8:4)*bell((rim-1.27)/.69);
   const panel=9.61*fall+4.8*warm-6*sq(X-.44)+1.41*sin(x*.016+.15)*cos(.006*y);
   const sheen=7.8*bell((y-.14*x-99)/117)+6.2*bell((x+.094*y-304)/99);
   const light=panel+roll-bottom+grain+contact+sheen;
   return [227.9+light,210.7+light*1.016+2.25*warm,178.5+light*.977+3*warm-2.6*Y,a*255];
 });
}
bake().catch(e=>{console.error(e);process.exitCode=1;});
