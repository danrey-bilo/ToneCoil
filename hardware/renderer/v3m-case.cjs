// Author the V3M folded shell at twice panel scale, in drawing units.
// All optical work is offline. The live view only cuts apertures, places the
// fixtures and changes opacity on the two banks of glass.
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
sharp.concurrency(1);
const home=path.resolve(__dirname,'../sources/v3m');
const stock=path.resolve(__dirname,'../art/stock');
const target=n=>path.join(stock,'v3-'+n+'.webp');
const log=(n,info)=>console.log(n,info.width,info.height,info.size);
const sq=x=>x*x;
const exp=x=>Math.exp(-x*x);
const sat=x=>x>1?1:x<0?0:x;
function smooth(a,b,z){const k=sat((z-a)/(b-a));return k*k*(3-2*k)}
function hash(x,y){
 let h=Math.imul(x,1297199)^Math.imul(y,21301129);
 h=Math.imul(h^(h>>>16),0x45d9f3b);
 h=Math.imul(h^(h>>>16),0x45d9f3b);
 return (((h^(h>>>16))>>>0)+.5)/2147483648-1;
}
function frost(x,y){
 const i=x|0,j=y|0,f=x-i,g=y-j;
 return (hash(i,j)*(1-f)+hash(i+1,j)*f)*(1-g)+(hash(i,j+1)*(1-f)+hash(i+1,j+1)*f)*g;
}
function box(x,y,a,b,r){
 const u=Math.abs(x)-a+r,v=Math.abs(y)-b+r;
 return Math.min(0,Math.max(u,v))+Math.sqrt(sq(Math.max(0,u))+sq(Math.max(0,v)))-r;
}
const byte=v=>Math.max(0,Math.min(255,Math.round(v)));
async function draw(name,w,h,top,shader,res=2,quality=96) {
 const width=res*w,height=res*h,raw={width,height,channels:4};
 const pix=Buffer.alloc(width*height*4);
 for(let j=0,k=0;j<height;j++)for(let i=0;i<width;i++,k+=4) {
   const x=(i+.5)/res,y=(j+.5)/res+top;
   const val=shader(x,y,hash(i,j));
   if(!val)continue;
   const [r,g,b,a=1]=val;
   pix[k]=byte(r);pix[k+1]=byte(g);pix[k+2]=byte(b);pix[k+3]=byte(a*255);
 }
 const conf=quality===100?{lossless:true,effort:4}:{quality,alphaQuality:100,effort:4,smartSubsample:true};
 log(name,await sharp(pix,{raw}).webp(conf).toFile(target(name)));
}

function silver(x,y,n){
 // A single continuous sheet. The paint carries a broad highlight over
 // the rolled shoulder and a second narrow caustic near the front tangent.
 const d=x-800,u=Math.abs(d);
 // Blend both lateral silhouettes into the bend with C1 continuity.
 const rear=smooth(92,23,y);
 const radius=19.17;
 const slope=66.5/63.2;
 const planar=(86.6-y)*slope;
 const fold=planar>radius?planar:planar<-radius?0:sq(planar+radius)/(4*radius);
 const max=793.75-fold-5.4*sq(sat((y-102)/317));
 const gap=box(d,y-218.5,max,195,3.8);
 if(gap>1)return;
 const fog=1+.64*frost(x*.006,y*.011);
 const speckle=6.9*n+3.1*hash((x*1.29)|0,(y*1.27)|0)+2.82*frost(x*.79,y*.83)+1.8*frost(x*.131,y*.155);
 const flare=exp((x-389+54*sq(y/411))/237);
 const baffle=.69*exp((x-1324+y*.11)/167);
 const wash=14.3*flare+6.6*baffle-13*exp((x-991-y*.14)/228);
 const end=exp((u-773)/15);
 let coat=157.4+wash+(4.2-y*.019)+10.6*exp((x+y*.088-215)/357)+
           8.86*exp((x-1367)/189)+10.93*exp((y-91)/76)+1.82*fog;
 const front=smooth(93,138,y);
 const crown=exp((y-110.2)/10.28);
 const strip=exp((y-109.12)/4.21);
 const soft=exp((y-103.82)/17.43);
 const arch=exp((y-99)/3.12);
 const roof=189.82+wash*.85-10.14*rear+3.52*fog+9.7*exp((x-1456)/59);
 coat=coat*front+roof*(1-front)+31.3*crown+13.22*strip+16.58*soft+5.23*arch;
 coat+=4.4*exp((y-121.8)/6.7)-5.9*exp((y-126.8)/4.13)+2.81*exp((y-137.8)/3.82);
 coat+=smooth(64,101,y)*exp((max-u-3.3)/2.15)*exp((y-101)/23)*21.6;
 coat+=2.35*exp((x-3.71*y-443)/87)-.92*exp((x-4*y-501)/53);
 // Soft lateral light and the thin, darker cut at the ends of the fold.
 const edge=max-u;
 coat+=smooth(82,104,y)*((d<0?10.6:2.41)*end+18*exp((edge-4.1)/3));
 coat-=10.1*exp((y-410.7)/3.4)+25.41*exp((y-413.5)/1.01);
 coat+=19.4*exp((y-24.76)/.982)+8.61*exp((gap+1.714)/.924)-38.5*exp((gap+.21)/.57);
 coat+=speckle*(.89+.31*front-.27*crown);
 // Seven slots over the power valves. Perspective is in the projection,
 // so their vertical walls fan slightly away from the handle.
 if(y>53&&y<93&&u<278){
   const slot=Math.round(d/(77.54+(y-75.5)*.0464));
   if(Math.abs(slot)<=3) {
     const a=d-slot*(77.54+(y-75.5)*.0464),b=y-75.5;
     const r=box(a,b,13.27,11.31,4.35);
     coat+=31.4*exp((r-.536)/.79)*smooth(.96,-1,b)-22.6*exp((r-.63)/.682)*smooth(-1,.93,b);
     if(r<.375){
       const inside=box(a-.292*slot,b-3.63,12.12,10.55,3.8);
       const rib=sq(.5+.5*Math.cos((y-.12*a+slot*.46)*2.37));
       const lip=exp((b+8.87)/.97);
       const well=13.8+9.4*rib+frost(x*.25,y*.44)*4.6+n*3.1+4*exp((a+9)/2)+3.6*slot;
       const wall=51.6+1.79*b+5.73*n+43*lip+26*exp((Math.abs(a)-11.1)/1.44)-26.1*exp((b+6.78)/1);
       const tone=wall+(Math.max(9,well)-wall)*smooth(.47,-.28,inside);
       coat+=(tone-coat)*smooth(.34,-.28,r);
     }
   }
 }
 const blue=4.2-5.25*flare+2.3*exp((x-1002)/219);
 return [coat-1.6,coat-1.4+blue*.31,coat+blue,sat(.5-gap*2)];
}

function chamber(x,y,n){
 // Black satin cabinet under the projecting aluminium cover. The corner
 // radius tightens where the face is folded back into the side panel.
 const d=x-800,u=Math.abs(d);
 const floor=719.14;
 const w=780.7-5.56*sat((y-420)/292);
 const g=box(d,y-562.56,w,156.58,8.36);
 if(g>.5)return;
 const rt=exp((x-1592)/188);
 const left=exp((x-325)/247);
 const z=38.82+6.02*left-7.5*exp((x-1126+.35*y)/343)-2.4*rt;
 const base=z+(540-y)*.032+6.75*exp((y-454)/103)-6*exp((y-690)/40);
 const tint=1.64+.81*exp((x-377)/318);
 const flake=3.81*n+1.89*hash(x|0,y|0)+1.5*frost(x*.773,y*.699)+.87*frost(x*.049,y*.074);
 const edge=w-u;
 let enamel=base+flake+3.46*exp((x-241+y*.35)/117)+2.4*exp((x+y*.3-1573)/212)+1.99*frost(x*.0037,y*.025);
 const cut=414.37+1.05*exp((u-780)/5);
 const lip=y-cut;
 const slope=1-sat(edge/5.5);
 enamel+=13.36*exp((lip-6.56)/3.86)+25.4*exp((lip-6.18)/1.11);
 enamel+=7.1*exp((edge-6)/3.35)+11*exp((edge-3.61)/.73);
 enamel*=.41+.59*smooth(0,15,lip);
 enamel-=4.3*exp((lip-2.01)/.62);
 enamel*=1-.56*slope;
 enamel+=5.84*exp((floor-y-9.17)/3.33)-4.31*exp((floor-y-7.19)/1.27);
 enamel*=.448+.552*smooth(floor-1.6,floor-8.6,y);
 enamel+=4*exp((floor-y-1.99)/.76);
 const f=1-.46*exp((g+.51)/.89);enamel*=f;
 return [enamel-1.38,enamel-1.26,enamel+tint,sat(.5-g*2)];
}
function foot(x,y,n){
 const right=x>800,d=x-(right?1407:193),u=Math.abs(d);
 const g=box(d,y-732.5,58.56-2.9*sat((y-721)/28),16.7,4.1);
 if(g>.45)return;
 const low=749.2-y;
 const light=18+11*exp((d+12)/31)+27*exp((d+29)/8.5)+9.6*exp((d+34)/3.5)+8.7*exp((d-37)/10.3);
 const lip=8.3*exp((low-4.34)/1.74)-2.8*exp((low-2.8)/.5);
 const grain=4.58*n+1.65*frost(x*.59,y*.53);
 const k=(light+lip+grain)*(.38+.62*smooth(716,733,y))*(.45+.55*smooth(0,6,low))*(1-.64*smooth(51,58,u));
 return [k,k+.09,k+.11,sat(.5-g*2)];
}
// Contact shadow of each anchor. The underside is slightly forward of
// the rubber strap. Scattered light broadens across the silver top surface.
function cast(x,y){
 const d=x-550,u=Math.abs(d);
 const arch=sq(sat(1-sq(d/310)));
 const base=54.61-.84*d/550-1.6*arch;
 const dy=y-base;
 const plate=403.1;
 const fade=smooth(16.1,0,Math.max(0,dy));
 const fadeIn=smooth(-20,-8,dy);
 const bound=smooth(540,505,u);
 const shadow=((.419-.12*arch)*exp((dy+2.35)/(10.8+4.4*arch))+.169*exp((dy-1.6)/18))*smooth(476,306,Math.abs(d-9.25));
 const dx=Math.abs(d-plate*Math.sign(d)-1.48-.184*dy);
 const width=1.28+Math.max(0,dy)*.812;
 const contact=.758*exp((dy+.77)/3.48)+.294*exp((dy+.324)/8.22);
 const below=smooth(96.8+width,93.65-width,dx);
 const occlusion=contact*below+.107*exp(dy/14.34)*exp((dx-62)/52);
 const opacity=1-(1-sat(occlusion))*(1-sat(shadow));
 return [8,6,9,opacity*bound*fade*fadeIn];
}

async function shell(){
 await draw('cover',1600,396,20,silver);
 await draw('panel',1600,318,404,chamber);
 await draw('feet',1600,40,714,foot,3,100);
}
// A soft moulded strap emerges under the two rigid ends, with a small
// natural rise between the brackets and a grazing reflection over the fold.
function grip(x,y,n){
 const s=(x-323)/310;
 const z=y+6.35*sq(sat(1-s*s))+.73*s+.19*Math.sin(6.7*s);
 if(z<12||z>53)return;
 const edge=smooth(13.45,14.61,z)*smooth(52.22,51.25,z);
 const light=exp((z-29.11+.95*s)/3.76)*(.87+.22*exp((s+.4)/.48));
 const fall=exp((z-20.56)/7.45);
 const grain=4.8*n+5.13*frost(.93*x,.96*y)+1.4*frost(.12*x,.18*y);
 const top=46*exp((z-14.4)/.98)+14.4*exp((z-16.2)/2.35);
 let col=10.6+43*fall+light*94+top+10.72*exp((z-47.4)/3.43)-5.37*exp((z-51.2)/1.5);
 col+=grain*(.23+1.31*light+.56*fall)+2.23*exp((x-207)/102);
 col*=.54+.46*smooth(311,295,Math.abs(x-323));
 return [col*.982,col*.983,col*1.013,edge];
}
async function handle(){
 await draw('grip',646,60,0,grip,3,100);
 await draw('contact',1100,65,21,cast,2,100);
 const src=sharp(path.join(home,'strap.png'));
 const {width,height}=await src.metadata();
 assert(width===2172&&height===724);
 log('strap',await src.webp({quality:98,alphaQuality:100,effort:5}).toFile(target('strap')));
}
(async()=>{
 const task=process.argv[2];
 if(!task||task==='shell')await shell();
 if(!task||task==='strap')await handle();
})().catch(err=>{console.error(err);process.exitCode=1;});
