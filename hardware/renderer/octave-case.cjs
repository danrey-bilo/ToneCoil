// Wide black Ultimate Octave. The powder coat is a continuous non-tiling
// rough surface. No holes, print, button shadows or lamps in the enamel.
// Rebuild at authoring time only, from the project root, with
// node hardware/renderer/octave-case.cjs.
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
 const file=path.join(dir,'octave-'+name+'.webp');
 await sharp(rgba,{raw:{width,height,channels:4}}).webp({
    quality,alphaQuality:100,smartSubsample:true,effort:5
 }).toFile(file).then(info=>console.log(file,info.size));
}
function steelFace(x,y,i,j){
 const X=x/1920,Y=y/1080;
 const r=10, dx=abs(x-960)-940+r,dy=abs(y-555)-501+r;
 const d=r-min(0,max(dx,dy))-sqrt(sq(max(0,dx))+sq(max(0,dy)));
 if(d<-.5)return;
 const thin=noise(x*.92,y*.88,61),frost=hash(i,j,2121);
 const granules=noise(.382*x,.37*y,6991),pits=noise(.147*x,.134*y,1335);
 const irregular=noise(.053*x,.051*y,4310);
 // Derivative of the pebbled enamel in the direction of the softbox.
 const ledge=noise((x-.92)*.305,(y-1.10)*.306,449)-noise((x+.92)*.305,(y+1.10)*.306,449);
 const pepper=.48*frost+.34*thin+.48*granules+.41*pits+.19*irregular;
 const roll=.17*thin+.32*granules+.31*pits;
 const D=d+roll;
 // A 90 degree bend across each long edge and the sheared, painted
 // ends. Keep the rounded front reveal distinct even on a dark stage.
 const rear=y<555,lip=dy>dx,high=rear&&lip;
 const radius=lip?(high?21:17):3.1;
 const k=sat(D/radius),bend=1-sqrt(1-sq(1-k));
 const light=bell((X-.29)/.61)*bell((Y+.08)/.93);
 const returnCard=bell((X-.922)/.24)*bell((Y-.491)/.651);
 const grain=.92*granules+.42*pits+.48*thin+.27*irregular+.3*frost;
 const white=bell((.511+grain*.221-.108*X+.119*Y+ledge*.195)/.303);
 const cast=15.3+14.2*light+9.22*returnCard+2.2*(1-X)+
    2.36*noise(4.26*X,4.14*Y,92414)+2.4*pepper;
 const coat=cast+white*(20.1+light*27.3+returnCard*14.1)+grain*.87-ledge*6.37;
 const line=cubic((1-k)*1.3)*(high?
  (42+49*bell((X-.236)/.196)+14*bell((X-.69)/.39))*bell((bend-.16+roll*.067)/.113):
   (lip?9.8:22.3)*(1+.6*pepper)*bell((bend-.251+roll*.094)/.157));
 const crown=6.9*bell((y-53)/49)*(.86+.31*pepper)+4*bell((x-17)/31);
 const cut=1-.6*sat(bend*1.9)-(!rear&&lip?.36:0)*sat((1-k)*1.48);
 const enamel=(coat+crown)*cut+line+(lip?.3:4)*bell((D-.64)/.56);
 const sheen=.98+roll*.037;
 return [enamel*.984+.83,enamel*.991+.49,enamel*sheen+1.39,255*sat(D*2+.5)];
}
// Project a jack across the upper edge. Each flats pattern has an
// independent stop angle. The black DC bush is almost flush.
function jack(X,Y,seq){
 const x=X-93;const a=abs(x),w=64;
 const seed=919+seq;
 const burr=.28*noise(X*.449,Y*.301,seed)+.12*noise(X,Y,seed);
 const q=Y+burr-13-3*seq;
 const g=hash(X*2,Y*2,400+seq);
 const edge=q<3?2.16+4.4*sq((q-3)/3):q<13?2.1:0;
 const d=54.6-a-edge;
 const lo=q-1.6-6.7*sq(a/w);
 const toe=q-17-1.9*sq(a/w);
 const l=x/w;
 if(seq===2){
    const y=Y-34-4.1*sq(x/69);if(y<0||a>68)return;
    const t=24+bell((l+.55)/.104)*58+bell((l-.23)/.38)*31+
       52*bell((y-1.5)/1.45)+5.7*g-13*bell((y-7.3)/1.27)+11*bell((y-13)/1.54);
    return [t+1,t,t,255*min(sat(68-a),sat(y))];
 }
 const outline=toe>0?min(79-a,toe+.8):min(d,lo);
 if(outline<0)return;
 const grooves=sin((q-l*.78)*1.95);
 const ring=.74*bell((lo-2.62)/1.13)+.29*bell((lo-5.8)/.88)+.38*bell((toe+1.62)/.85);
 let c=85+41*grooves+99*ring+123*bell((l+.481)/.181)+
  62*bell((l-.458)/.071)+54*bell((l+.09)/.382)-63*bell((l-.813)/.144);
 if(toe>=0){
    const xx=l-(seq?.22:-.182);
    const t=toe+.15*g;
    const angle=xx<-.694?.343:xx<.501?.822:.282;
    const metal=bell((t-4.15+1.31*sq(xx))/.877)*132+58*bell((t-2.41)/2.37);
    c=(69+angle*135+51*bell((xx+.474)/.214)-103*bell((xx-.3)/.19))*
       (.57+.43*sat(t-2)) + metal+82*bell((xx+.689)/.047)-60*bell((xx-.513)/.037);
    c*=1-.56*sat((t-19.2)/2.1);
    if(t>24)c=67+88*bell((l+.2)/.48)+38*sin(l*9.54)+33*bell((t-27)/1.2);
 }
 c+=g*13+noise(X*.091,Y*.31,seed)*9;
 return [c*1.027,c*.997,c*.946,255*sat(outline*1.4)];
}
function grommet(X,Y,i,j) {
 const x=X-60,y=Y-60,r=Math.hypot(x,y),u=r/54.4;
 if(r>55)return;
 const a=Math.atan2(y,x);
 const b=.43*noise(X*.86,Y*.75)+.43*hash(i,j,86)+.36*noise(X*.23,Y*.26);
 const light=cos(a+2.193),bounce=cos(a-.819);
 const lens=.68+light*.32,flank=.49+light*.5;
 const highlight=bell((u-.849+.008*b)/.063)*(47*lens+19*max(0,bounce));
 let c=10+highlight+21*bell((u-.914)/.197)*flank+5.88*b+
       17*bell((u-.971)/.018)*lens+47*bell((u-.645)/.043)*max(0,bounce);
 if(u<.61)c*=.52;
 return [c*1.016,c,c*.938,255*sat((54.48-r)*2)];
}
async function bake(){
 await sheet('case',1920,1080,1,steelFace,97);
 for(const [seq,key] of ['out','in','dc'].entries())
     await sheet(key,186,72,3,(x,y)=>jack(x,y,seq),98);
 await sheet('ring',120,120,2,grommet,97);
}
bake().catch(error=>{console.error(error);process.exitCode=1;});
