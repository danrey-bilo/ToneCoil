// Powerball I. Orthographic material passes in front-panel units. The renderer
// is an offline tool. No surface synthesis or per-pixel work in the client.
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
 const out=await sharp(buf,{raw:{width,height,channels:4}}).webp({quality:95,alphaQuality:100,effort:4,lossless}).toFile(path.join(root,'pb-'+name+'.webp'));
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
function frame(x,y,g){
 const d=-box(x,y,800,326,788,281,28);
 const rim=box(x,y,800,329,725,227,7);
 if(d<-.4||rim<-.4)return;
 const upper=y<337,left=x<800,wide=min(x-12,1588-x)>min(y-49,607-y);
 const roll=step(17,0,d)-step(19,0,rim);
 const tx=wide?x:y,ty=wide?y:x;
 const h=grain(tx*.877+ty*.24,ty*.87-tx*.032+roll*2.7),v=(wide?(upper?1:-1):(left?.57:-.57));
 const key=(.87+.28*bell((tx-400)/320)+.17*bell((tx-1470)/159));
 const spec=bell((d-10.7)/6.7)*max(0,v)+bell((rim-7)/4.3)*max(0,-v);
 let L=27+4*v+key*(52*spec+13*v*roll)+h*(20+17*spec)+g*4.8+3*noise(.077*tx,.055*ty);
 L*=.37+.63*step(-1,4,min(d,rim));L*=.64+.36*step(609,588,y);
 return [L*.981,L,L*1.041,sat(.5+S*min(d,rim))];
}
function strap(x,y,g){
 const u=(x-800)/206,k=abs(u),q=step(.876,1.02,k);
 const z=4.1+29*u*u-4.1*q;
 const t=(y-z)/(24.3-2.1*k+3.1*q);
 const a=step(1.031,1.008,k)*step(0,.026,t)*step(1,.97,t);
 if(a<=0||t<0||t>1)return;
 const wrap=bell((k-.909)/.042);
 const bend=t-.055*u+.045*u*u;
 const l=15+11*bell((t-.36)/.3)+57*bell((bend-.235)/.127)+30*bell((bend-.171)/.04)
    +7*bell((t-.92)/.046)-9*step(.5,.91,t)+4.1*noise(.57*x,.84*y)+3*noise(x*.16,t*7)+17*bell((k-.882)/.014)*bell((t-.21)/.25)-18*bell((k-.897)/.015)*bell((t-.39)/.28)+14*bell((k-.924)/.015)*bell((t-.26)/.22)+3.6*g+13*bell((t-.086)/.027)+6*bell((t-.917)/.022)
    +wrap*(21*bell((t-.16)/.228)-13)+q*14*bell((t-.28)/.065);
 const ridge=23*bell((k-.946)/.008)*bell((t-.32)/.21)-12*bell((k-.936)/.007);
 const s=(l+ridge)*(.88+.12*cos(3*u-1.6));
 return [s*.98,s,s*1.04,a];
}

// The three folds in each bright nickel protector reflect different parts
// of the room. Keep the flange narrow, with a round return at each end.
function corners(x,y,g){
 const top=y<325,west=x<800;
 const u=west?x-8:1592-x,v=top?y-41:611-y;
 if(u>80||v>80)return;
 const outer=-box(u,v,56,56,55,55,31);
 const end=-box(u,v,23,23,42,42,8);
 const lip=max(-box(u,v,37,16,28,15,7.8),-box(u,v,16,37,15,28,7.8),-box(u,v,25,25,19,19,11));
 const cut=box(u,v,58,58,27,28,8);
 const d=min(outer,end,cut,lip);
 if(d<-.34)return [0,0,1,.75*bell((d+.9)/2.6)*step(1,6,min(u,v))];
 const w=u<v?u:v;
 const b=step(30,18,w);
 const ax=atan2(max(0,32-v),max(0,32-u)+.0001);
 const side=step(.24,1.3,ax);
 const tilt=outer+.38*noise(.073*x,.09*y)+.027*(u+v);
 const stripe=132*bell((tilt-8.6)/3.3)-94*bell((tilt-16)/2.75)+59*bell((tilt-23.9)/1.94);
 const light=130+35*cos(ax*6.8+.7)+59*bell((ax-.84)/.28)+stripe+31*side*(top?1:-1);
 let l=light*(.945+.055*cos(.064*u+v*.061))+
   51*bell((d-2)/.71)-91*bell((d-.7)/.57)-12*step(8,2,d)+
   8*noise(x*.36,y*.66)+6*g+7*noise(.12*x,.18*y)+11*noise(u*1.6,v*.103);
 l*=.71+.29*step(-.1,1.2,d);
 return [l+8,l+1,l-6-b*3,sat(.5+d*S)];
}
function shoes(x,y,g){
 const u=x<800?x-550:1050-x;
 const d=-box(u,y,1,44,54,16.9,11.8);
 if(y>50||d<-.5)return;
 const t=y-27.1+.12*noise(x*.12,y*.5),edge=step(10,4,d);
 let l=145+41*bell((u+29)/11)+82*bell((t-4)/2.5)-72*bell((t-10)/3.2)
    -68*bell((u-30)/2.3)+92*bell((u-34)/2.1)-69*bell((u-40)/5)
    +79*bell((d-2.8)/1.1)-86*bell((d-.81)/1.2)+edge*13*cos(u*.14)
    +9*noise(.07*x,.98*y)+5.5*g+12*noise(x*.4,y*.18);
 const crimp=step(33,38,u);
 l+=crimp*(48*bell((t-4)/.94)+32*bell((u-47)/2)-66*bell((t-10)/3));
 l+=17*noise(x*.148,y*.39)+35*bell((abs(u)-34)/2.3)*bell((t-14)/6);
 l*=1-.72*step(42,50,y);
 return [l+6,l+2,l-7,sat(.5+d*S)];
}
function seat(x,y){
 const d=abs(x-800);
 return [0,0,2,step(44,47,y)*bell((y-48)/6)*(.54*step(323,295,d)*step(174,217,d)+.64*step(237,172,d))];
}
function foot(x,y,g){
 const u=x<800?x-129:x-1471,v=y-604,w=35-max(0,v)*.081;
 const d=-box(u,v,0,-1,w,27.7,4.7);
 if(d<-.3)return;
 const l=(18+19*bell((u+16)/9)+7*bell((u-28)/6)+3.5*g+1.6*cos(u*3.4))*(.21+.79*step(606,622,y))*(1-.59*step(626,631,y));
 return [l*.961,l,l*1.026,sat(.5+d*S)];
}
function recess(x,y){
 const d=-box(x,y,800,329,726,228,7);
 if(d< -2||d>75)return;
 const a=.74*bell((d+1)/7)+.42*bell((d+1)/22)+.27*bell((y-105)/36);
 return [2,2,4,sat(a)];
}
function metal(x,y,g){
 const t=y+.0026*x+1.4*noise(.0025*x,y*.003);
 const softbox=45*bell((x-347+.49*(y-490))/192)+34*bell((x-1433-.7*(y-490))/115);
 const dark=-36*bell((x-1150+.56*(y-440))/157)-29*bell((x-586-.19*(y-430))/72);
 // Environment at grazing incidence. Keep ink readable even in the
 // dark reflection of the folded flags to the right of the softbox.
 const flag=x+.23*(y-414)+6*noise(.004*x,.011*y);
 const mirror=24*step(76,93,flag)*step(188,148,flag)-25*bell((flag-210)/36)
   +27*step(500,475,flag)*step(272,306,flag)-22*step(516,555,flag)*step(653,623,flag)
   -22*step(832,868,flag)*step(987,968,flag)+26*step(1240,1263,flag)*step(1350,1325,flag);
 const room=151+mirror*1.14+softbox+dark*.77+19*bell((t-478)/90)-21*step(503,550,t)+7*noise(.008*x,.006*y);
 const reflection=38*step(443,449,t)*step(494,453,t)-15*step(432,442,t)*step(458,452,t)+7*bell((t-460)/1.6);
 const polish=noise(x*.052,t*2)*4.7+noise(x*.009,t*.42)*3.2+g*3.1;
 const l=(room+reflection+polish)*(.56+.44*step(318,338,y))*(.82+.18*step(557,544,y));
 return [l+6,l+2,l-4.1-3.1*bell((x-344)/326)];
}
async function shell(){
 await render('frame',0,43,1600,568,frame);
 await render('corners',0,39,1600,576,corners,true);
 await render('shade',70,96,1460,464,recess,true);
 await render('feet',70,598,1460,38,foot,true);
 await render('shoes',466,24,668,31,shoes,true);
 await render('strap',575,0,450,58,strap,true);
 await render('seat',464,43,672,21,seat,true);
 await render('metal',70,318,1460,242,metal);
}

// Four glass envelopes, folded plates, mica spacers and heater wiring.
// A separate light map lives behind the front wire, as on the first E645.
function envelope(x,y,g){
 const k=round((x-521)/186),u=x-521-186*k,ax=abs(u),v=y-209;
 const depth=(.5+.5*step(110,193,y))*(.5+.5*step(306,257,y));
 const cage=step(257,246,y)*step(64,55,ax)*step(69,63,abs(v));
 const b=10+noise(.022*x,.051*y)*4.5+g*1.6+7.5*cage*cos(u*.19)+5*bell((v-70)/4);
 const glass=k>=0&&k<4?-box(u,v,0,-1,48,74,37):-1;
 if(glass<=0)return [b*depth,b*depth,(b+2)*depth];
 const shift=4.2*sin(1.7*k);
 const cap=step(-36,-55,v);
 const stem=step(27,30,v)*(1-step(56,58,v));
 const blade=step(2,-1,box(u,v,1,1,30,39,2));
 const grid=bell((abs(u)-11)/7)*step(35,31,abs(v))*(14+12*cos(v*3.1));
 const flanges=bell((abs(v)-39)/2.2)*step(47,39,ax);
 const leads=max(bell((abs(u)-14-.33*(v-47))/1.4),bell((abs(u)-22)/1.15))*stem;
 const plate=13+10*cos(u*.102)+16*bell((ax-27)/2)+9*bell((ax-21)/2)+grid-
      15*step(8,3,abs(u))*step(2.4,1.8,abs(v-14*round(v/14)));
 const inner=9+blade*plate+flanges*(47+18*sin(.34*u))+leads*(40+22*cos(.27*v));
 const l=inner+6+13*cap+36*bell((glass-1.6)/1.2)+53*bell((glass-6)/2.4)*step(3,-23,u)
     +24*bell((glass-7)/3)*step(1,14,u)+16*bell((glass-13)/2.4)+20*bell((u+19+shift)/12)*cap
     +22*bell((u+32+.15*v+shift)/3.2)*step(50,37,abs(v))+2.4*g;
 return [l*.93,l,l*1.08];
}
function heaters(x,y,g){
 const k=max(0,min(3,round((x-521)/186))),u=x-521-186*k;
 const v=y-257-2*cos(k*2.7);
 const r=abs(u);
 const lens=bell(u/88)*bell(v/62),pool=bell((x-800)/554)*bell(v/53);
 const flare=bell(u/34)*bell(v/11);
 const shine=(.59+.41*cos(u*.26))*bell(u/68);
 const glass=step(48,46,r)*step(61,56,abs(v+23));
 const led=bell((r-14-1.6*k)/6.1)*bell((v+5)/3.2)+.63*bell((r-34)/6)*bell((v+.7)/3.1);
 const coil=step(32,27,r)*bell((v+3+2*sin(.45*u))/2)*(.51+.49*cos(u*.59));
 const rays=(.86*bell((r-23-.15*v)/2.6)+.86*bell((r-44)/2.48))*bell((v+24)/42);
 const reflection=glass*(.34*shine+led*3+coil*1.29+rays+.42*flare+.79*bell((v+22)/2.3)*shine);
 const a=step(87,193,y)*(.11*pool+.24*lens+reflection*(.93+.09*cos(.109*u+k)));
 return [255,8+12*flare+134*led+100*coil+4*g,9+8*flare+56*led+19*coil,sat(a*.92)];
}
// Crimp weave, fourteen half waves high. Alternating crowns along both
// directions put the nearer wire and its contact shadow on the right side.
const pitch=1420/54;
function lattice(x,y,g){
 const rim=-box(x,y,800,208,710.4,93.2,3.8);
 const wall=min(x-76,1524-x);
 const end=step(84,148,min(x,1600-x))*(.48+.52*step(109,165,y));
 if(rim<0){
   const t=y<208?y-102:318-y;
   const l=(116+28*bell((x-y-112)/227)+17*cos(x*.011+y*.017)+7*g+
     76*bell((rim+1.1)/.76)-57*bell((rim+.22)/.48)+93*bell((t-2.1)/.92)-62*bell((t-.53)/.58)
    +23*bell((wall-7.5)/1.46))*(.48+.52*end);
   return [l+5,l+2,l-1];
 }
 const a=(x-90)/pitch+.007*noise(.05*x,.012*y);
 const b=(y-208)/pitch+.008*noise(.015*x,.046*y);
 const i=round(a),j=round(b),u=(a-i)*pitch,v=(b-j)*pitch;
 const front=(i+j)%2===0;
 const vert=abs(u)<3.62,horiz=abs(v)<3.62;
 if(!vert&&!horiz)return [0,0,1,.52*bell((min(abs(u),abs(v))-2.49)/3)+.86*bell(rim/3)];
 const column=vert&&(!horiz||front);
 const ny=column?v:u;
 const nx=(column?u:v)+.216*cos(PI*ny/pitch)*(front===column?1:-1);
 const phase=(front===column?1:-1),t=nx/3.29;
 const z=cos(PI*ny/pitch)*phase;
 const slope=sin(PI*ny/pitch)*phase;
 const window=noise(x*.006,y*.011);
 const reflect=t+(column?.39:.51)+slope*(column?.32:-.24)+.087*window+.032*noise(x*.051,y*.057);
 const lobe=bell(reflect/.22)+.73*bell((reflect-.41)/.57);
 const spec=65*lobe+98*bell((reflect+.064)/.098)+43*bell((t-.87)/.088);
 const ambient=16*noise(x*.012,y*.014)+17*bell((x-465-y*.34)/270)+11*bell((x-1248)/221);
 const body=91+ambient+spec*(.86+.25*window+.16*noise(x*.017,y*.038))-59*step(.12,.83,t)-39*step(.71,.99,abs(t))+30*z+7.6*g+6*noise(x*.48,y*.37);
 const occlusion=front===column?1:1-.83*bell((ny-.81)/5.41);
 const l=body*occlusion*(.66+.34*end)*(.33+.67*step(-1,5,rim));
 return [l+4,l+1,l-4,sat(.5+(3.19+.112*z-abs(nx))*S)];
}
function spill(x,y){
 const d=abs(x-800);
 const u=abs(x-521-186*round((x-521)/186));
 const l=bell((y-271)/43)*bell(u/61)*step(407,263,d);
 const cx=(x-90)/pitch,cy=(y-208)/pitch;
 const dx=(cx-round(cx))*pitch,dy=(cy-round(cy))*pitch;
 const lateral=step(3.21,2.1,abs(dx))*(.16+.19*bell((dx+.94)/1.15));
 const cross=step(3.21,2.1,abs(dy))*(.12+.27*bell((dy-1.6)/1.1));
 const stain=max(lateral,cross)*step(302,298,y);
 return [255,32,14,l*step(314,294,y)*(.041+stain)];
}
async function screen(){
 await render('valves',70,96,1460,222,envelope);
 await render('heaters',70,96,1460,222,heaters);
 await render('wire',70,96,1460,222,lattice);
 await render('spill',370,118,860,197,spill);
}

// One polished, water-cut badge. The reveal follows the same outline down
// into the metal. Its projected shadow belongs to the grille, not the ink.
async function badge(){
 const w=502,h=211,width=w*S,height=h*S;
 const contour='M99 2H43C4 2 -9 46 12 70C-11 99 6 140 45 140H138V57C138 25 197 25 197 57V140H230V119C252 142 288 145 322 134V58H290V107C242 110 233 35 281 35H340V101C340 129 354 140 381 140H416V108H387C376 108 374 106 374 96V2H283Q239 2 225 42C211 -17 104 -12 104 56V107H45C31 107 30 85 45 85H99V54H45C30 54 32 34 46 34H99Z';
 const src=Buffer.from('<svg xmlns="http://www.w3.org/2000/svg" width="'+width+'" height="'+height+'" viewBox="0 0 '+w+' '+h+'"><path fill="white" transform="translate(43 32)" d="'+contour+'"/></svg>');
 const mask=await sharp(src).extractChannel('alpha').raw().toBuffer();
 const alpha=(u,v)=>mask[round(v*S)*width+round(u*S)]/255||0;
 const shadow=await sharp(src).blur(6.6*S).extractChannel('alpha').raw().toBuffer();
 const soft=(u,v)=>shadow[round(v*S)*width+round(u*S)]/255||0;
 await render('mount',0,0,w,h,(x,y)=>{
   const a=soft(x-6,y-12)*.77+soft(x-2,y-6)*.54;
   return [2,1,3,sat(a)];
 });
 await render('badge',0,0,w,h,(x,y,g)=>{
   const face=alpha(x,y);
   if(face<.5){
     let t=0; for(let i=1;i<=13;i++)if(alpha(x-i*.141,y-i*.31)>.33)t=i;
     if(!t)return;
     const l=41+35*bell((t-8)/3.3)+21*sin(.059*x)+7*g;
     return [l+5,l+1,l-2];
   }
   const edge=alpha(x+.83,y+1.21)-alpha(x-.83,y-1.21);
   const v=y-.177*x+1.6*noise(.008*x,.016*y);
   const lamp=x+.23*y+1.6*noise(x*.05,y*.036);
   const env=54*step(63,77,lamp)*step(156,139,lamp)-60*step(198,213,lamp)*step(282,231,lamp)
       -23*step(295,303,lamp)*step(368,356,lamp)+43*step(366,379,lamp)*step(447,436,lamp);
   const l=140+env+25*bell((x-103+y*.47)/69)-24*bell((x-260+.17*y)/48)
      +38*bell((x-375+.25*y)/52)+41*bell((v-43)/47)-35*step(112,159,v)
      +28*bell((v-13)/12)+4.6*noise(.062*x,y*1.41)+4.7*g+122*edge;
   return [l+7,l+3,l-4,face];
 },true);
}
(async()=>{const task=process.argv[2];if(!task||task==='shell')await shell();
 if(!task||task==='screen')await screen();
 if(task==='spill')await render('spill',370,118,860,197,spill);
 if(!task||task==='badge')await badge();
})().catch(err=>{console.error(err);process.exitCode=1;});
