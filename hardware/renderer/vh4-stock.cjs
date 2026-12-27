// VH4, silver front. Orthographic material passes in front-panel units. The renderer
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
 const out=await sharp(buf,{raw:{width,height,channels:4}}).webp({quality:95,alphaQuality:100,effort:4,lossless}).toFile(path.join(root,'vh-'+name+'.webp'));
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
 const d=-box(x,y,800,385,788,333,28);
 const rim=box(x,y,800,393,720,270,5);
 if(d<-.4||rim<-.4)return;
 const upper=y<337,left=x<800,wide=min(x-12,1588-x)>min(y-52,718-y);
 const roll=step(17,0,d)-step(19,0,rim);
 const tx=wide?x:y,ty=wide?y:x;
 const h=grain(tx*.759+ty*.18,ty*.797-tx*.078+roll*2.7),v=(wide?(upper?1:-1):(left?.57:-.57));
 const key=(.87+.28*bell((tx-400)/320)+.17*bell((tx-1470)/159));
 const spec=bell((d-10.7)/6.7)*max(0,v)+bell((rim-7)/4.3)*max(0,-v);
 let L=35+5*v+key*(43*spec+13*v*roll)+h*(25+16*spec)+g*4.8+3*noise(.077*tx,.055*ty);
 L*=.37+.63*step(-1,4,min(d,rim));L*=.64+.36*step(718,694,y);
 return [L*.981,L,L*1.041,sat(.5+S*min(d,rim))];
}
function strap(x,y,g){
 const u=(x-800)/206,k=abs(u),q=step(.876,1.02,k);
 const z=7.1+26*u*u-4.1*q;
 const t=(y-z)/(31.1-2.1*k+3.1*q);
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
 const top=y<392,west=x<800;
 const u=west?x-8:1592-x,v=top?y-48:722-y;
 if(u>80||v>80)return;
 const outer=-box(u,v,56,56,55,55,31);
 const end=-box(u,v,23,23,42,42,3.8);
 const lip=max(-box(u,v,37,16,28,15,3.8),-box(u,v,16,37,15,28,3.8),-box(u,v,25,25,19,19,11));
 const cut=box(u,v,58,58,27,28,8);
 const d=min(outer,end,cut,lip);
 if(d<-.34)return [0,0,1,.75*bell((d+.9)/2.6)*step(1,6,min(u,v))];
 const w=u<v?u:v;
 const b=step(30,18,w);
 const ax=atan2(max(0,32-v),max(0,32-u)+.0001);
 const side=step(.24,1.3,ax);
 const tilt=outer+.38*noise(.073*x,.09*y)+.027*(u+v);
 const stripe=91*bell((tilt-12.4)/6.7)-53*bell((tilt-3.1)/3.9)+42*bell((tilt-23.2)/9.6);
 const light=123+19*cos(ax*5.4+.7)+57*bell((ax-.97)/.37)+stripe+22*side*(top?1:-1);
 let l=light*(.945+.055*cos(.064*u+v*.061))+
   51*bell((d-2)/.71)-91*bell((d-.7)/.57)-12*step(8,2,d)+
   8*noise(x*.36,y*.66)+5*g+6*noise(.12*x,.18*y)+4*noise(u*1.6,v*.103);
 l*=.71+.29*step(-.1,1.2,d);
 return [l+8,l+1,l-6-b*3,sat(.5+d*S)];
}
function shoes(x,y,g){
 const u=x<800?x-553:1047-x;
 const d=-box(u,y,1,45,54,17.4,9.3);
 if(y>55||d<-.5)return;
 const t=y-27.1+.12*noise(x*.12,y*.5),edge=step(10,4,d);
 let l=134+36*bell((u+29)/11)+82*bell((t-4)/2.5)-72*bell((t-10)/3.2)
    -68*bell((u-30)/2.3)+92*bell((u-34)/2.1)-69*bell((u-40)/5)
    +79*bell((d-2.8)/1.1)-86*bell((d-.81)/1.2)+edge*13*cos(u*.14)
    +9*noise(.07*x,.98*y)+5.5*g+12*noise(x*.4,y*.18);
 const crimp=step(33,38,u);
 l+=crimp*(48*bell((t-4)/.94)+32*bell((u-47)/2)-66*bell((t-10)/3));
 l+=17*noise(x*.148,y*.39)+35*bell((abs(u)-34)/2.3)*bell((t-14)/6);
 l*=1-.47*step(48,55,y);
 const tab=-box(u,y,-4,45,36,9.3,4.21);
 l=mix(l,21+bell((tab-1.6)/1.07)*52+22*bell((y-39)/2.3)+4*g+4*noise(.51*x,y),step(-.4,.4,tab));
 return [l+6,l+2,l-7,sat(.5+d*S)];
}
function seat(x,y){
 const d=abs(x-800);
 return [0,0,2,step(51,54,y)*bell((y-55)/6)*(.54*step(323,295,d)*step(174,217,d)+.64*step(237,172,d))];
}
function foot(x,y,g){
 const u=x<800?x-139:x-1461,v=y-724,w=41-max(0,v)*.081;
 const d=-box(u,v,0,-1,w,27.7,4.7);
 if(d<-.3)return;
 const l=(18+19*bell((u+16)/9)+7*bell((u-28)/6)+3.5*g+1.6*cos(u*3.4))*(.21+.79*step(718,736,y))*(1-.59*step(745,751,y));
 return [l*.961,l,l*1.026,sat(.5+d*S)];
}
function recess(x,y){
 const d=-box(x,y,800,393,721,271,5);
 if(d< -2||d>75)return;
 const a=.74*bell((d+1)/7)+.42*bell((d+1)/22)+.27*bell((y-125)/36);
 return [2,2,4,sat(a)];
}

function metal(x,y,g){
 const f=y+.19*noise(.014*x,y*.053);
 const rim=min(x-72,1528-x);
 const dull=bell((x-1185+.69*(y-571))/183)+.75*bell((x-60+.3*y)/196);
 const wall=step(399,445,y)*.24+.76;
 const soft=27*bell((x-348+.65*(y-440))/258)+15*bell((x-1415)/155);
 const hairline=noise(x*.037,f*2.35)*5.4+3.7*noise(x*.0078,f*.87)+2.4*g;
 const l=(206+soft-21*dull+hairline+8*bell((y-501)/103)-16*step(601,668,y)+
     10*bell((y-657)/1.1))*wall*(.64+.36*step(0,40,rim));
 return [l+2,l+1,l-.48];
}
async function shell(){
 await render('frame',0,48,1600,675,frame);
 await render('corners',0,46,1600,680,corners,true);
 await render('shade',70,116,1460,552,recess,true);
 await render('feet',70,699,1460,59,foot,true);
 await render('shoes',466,22,668,38,shoes,true);
 await render('strap',575,0,450,69,strap,true);
 await render('seat',464,50,672,25,seat,true);
 await render('metal',70,400,1460,268,metal);
}

// Four glass envelopes, folded plates, mica spacers and heater wiring.
// Keep the cavity black where an opening looks past a valve.
function envelope(x,y,g){
 const k=round((x-424)/251),u=x-424-251*k,ax=abs(u),v=y-259;
 const depth=(.5+.5*step(110,193,y))*(.5+.5*step(400,310,y));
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
 const inner=9+blade*plate+flanges*(81+18*sin(.34*u))+leads*(40+22*cos(.27*v));
 const l=inner+6+13*cap+69*bell((glass-1.6)/1.2)+113*bell((glass-6)/2.4)*step(3,-23,u)
     +24*bell((glass-7)/3)*step(1,14,u)+16*bell((glass-13)/2.4)+20*bell((u+19+shift)/12)*cap
     +22*bell((u+32+.15*v+shift)/3.2)*step(50,37,abs(v))+2.4*g;
 return [l*.93,l,l*1.08];
}

// The front is bent from one sheet. Each slot has a straight return and
// concave heel. The slots on the folded bottom flange are foreshortened.
async function screen(){
 const apertures=[];
 for(let j=0;j<5;j++)for(let i=0;i<9;i++){
   const a=j===4?123+148*i:92+142*i+65*(3-j), b=j===4?342:132+j*40;
   apertures.push('<path transform="translate('+a+' '+b+') scale(.91 '+(j===4?.57:.939)+')" d="M1 1Q49 6 76 41Q80 49 75 54Q40 51 9 63L6 59Q36 39 42 21Q26 10 1 4Z"/>');
 }
 const w=1460,h=284,width=w*S;
 const svg='<svg xmlns="http://www.w3.org/2000/svg" width="'+width+'" height="'+h*S+'" viewBox="70 116 1460 284">'+apertures.join('')+'</svg>';
 const cut=await sharp(Buffer.from(svg)).extractChannel('alpha').raw().toBuffer();
 const mask=(x,y)=>cut[floor((y-116)*S)*width+floor((x-70)*S)]/255||0;
 await render('tubes',70,116,w,h,(x,y,g)=>{
   const [r,a,b]=envelope(x,y,g);
   const steel=(18+11*cos(x*.062)+g*4)*bell((y-367)/15)+23*bell((y-383)/1.7);
   return [r*.86+steel,a*.85+steel,b*.82+steel];
 });
 await render('vent',70,116,w,h,(x,y,g)=>{
   const hole=mask(x,y);
   if(hole>.98)return;
   const rolled=bell((y-318)/5.5);
   const stepDown=step(313,334,y);
   const sheen=10*bell((x-421)/298)+6*bell((x-1204)/157);
   const key=mask(x+1.23,y+1.98)-mask(x-.72,y-1.21);
   const val=(30+sheen+5*rolled-10*stepDown+5*noise(x*.43,y*.5)+4*g
    +3*noise(x*.024,y*.027)-9*bell((y-393)/6)+17*bell((y-399)/.91))*(.55+.45*step(114,184,y))-key*21;
   return [val*.971,val,val*1.082,1-hole];
 });
 await render('return',70,116,w,h,(x,y,g)=>{
   const hole=mask(x,y);
   if(!hole)return;
   const back=1-mask(x-1.6,y-4),deep=1-mask(x-5,y-10);
   const rim=mask(x+1,y+1)-mask(x-1,y-1);
   const c=11+4*g+4*noise(x*.83,y*.22)+17*bell((x-416)/184)*max(0,rim);
   return [c,c,c+1,hole*min(1,back*.94+deep*.58)];
 });
}

// Shapes of the raised calligraphic badge in a local coordinate space.
// Nickel faces and the black, die-cut backing have separate silhouettes.
async function badge(){
 const w=636,h=208,width=w*S,height=h*S;
 const pieces=[
 'M137 59Q218 77 259 113L237 115Q198 95 162 87Z',
 'M178 66Q292 95 342 154L326 176Q262 177 178 207Q218 169 236 122L260 120Q249 149 227 174Q262 163 315 154Q279 105 178 66Z',
 'M269 120Q285 131 299 146L285 149L265 132Z',
 'M148 225Q242 187 329 184L342 166Q345 182 359 179L397 166Q399 190 407 186L452 162Q474 159 514 161L511 171Q466 168 457 170L418 191Q400 200 393 184L359 196Q348 199 342 185L334 199Q257 201 161 237Z',
 'M378 108L396 108Q405 108 397 120L379 150L408 141Q421 106 434 108H459L464 126L443 149L434 139L451 122H438Q427 135 421 161L441 150L437 161L408 180Q397 187 402 159L360 174Q345 178 354 162L383 115Z',
 'M398 85Q423 97 424 73Q432 96 410 97Q401 96 398 85Z',
 'M395 71A11 11 0 1 1 417 71A11 11 0 1 1 395 71Z',
 'M470 108Q520 108 538 116L534 123L490 144L521 145L516 158Q480 157 451 163L464 142L497 124L477 123Z',
 'M520 179Q535 118 553 116L578 119L589 134L563 153L554 142L566 132L553 130L539 163L570 153L567 169Q540 177 524 185Q517 187 520 179Z',
 'M606 122L619 130L606 154Q695 168 754 186L592 166Q578 165 589 151L601 127Z',
 'M511 190Q517 197 529 192L573 174L580 164Q581 174 591 176Q716 181 800 196L809 208Q707 190 585 191Q579 192 575 185L527 204Q515 209 511 190Z'
 ];
 const paths=pieces.map(d=>'<path d="'+d+'"/>').join('');
 const svg=(fill,stroke,pen)=>'<svg xmlns="http://www.w3.org/2000/svg" width="'+width+'" height="'+height+'" viewBox="0 0 '+w+' '+h+'"><g transform="translate(-93 -22) scale(.886)" fill="'+fill+'" stroke="'+stroke+'" stroke-linejoin="round" stroke-width="'+pen+'">'+paths+'</g></svg>';
 const plate=Buffer.from(svg('#fff','#fff',9.4));
 const base=await sharp(plate).extractChannel('alpha').raw().toBuffer();
 const mask=await sharp(Buffer.from(svg('#fff','#fff',.45))).extractChannel('alpha').raw().toBuffer();
 const shadow=await sharp(plate).blur(5.1*S).extractChannel('alpha').raw().toBuffer();
 const a=(data,x,y)=>data[floor(y*S)*width+floor(x*S)]/255||0;
 await render('mount',0,0,w,h,(x,y)=>[0,0,1,sat(.6*a(shadow,x-3,y-9)+.43*a(shadow,x-1,y-6))]);
 await render('badge',0,0,w,h,(x,y,g)=>{
   const face=a(mask,x,y),d=a(base,x,y);
   if(d<.02)return [13,13,16,max(a(base,x-.7,y-1.6),a(base,x-1.3,y-3.4))];
   const edge=a(mask,x+.78,y+1.23)-a(mask,x-.78,y-1.23);
   const v=y-.17*x;
   const body=26+8*bell((x-177)/151)+25*(a(base,x+1,y+1)-a(base,x-1,y-1));
   const ink=196+37*bell((x+.45*y-114)/88)+23*bell((v-25)/31)-34*bell((x+y*.52-296)/48)
     +31*bell((x-491+.54*y)/106)-28*step(112,159,v)+4.8*noise(x*.031,y*1.52)+4*g;
   const l=mix(body,ink,face)+71*edge;
   return [l+2,l,l-1,d];
 },true);
}
(async()=>{const task=process.argv[2];if(!task||task==='shell')await shell();
 if(!task||task==='screen')await screen();
 if(!task||task==='badge')await badge();
})().catch(err=>{console.error(err);process.exitCode=1;});
