// Glass gobos and lighting for the two rows of noval valves. The eight
// photographic materials stay in hardware/sources/v3m. In the runtime
// view all four light passes use identical UVs and the same panel aperture.
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
sharp.concurrency(1);
const home=path.resolve(__dirname,'../sources/v3m');
const stock=path.resolve(__dirname,'../art/stock');
const target=n=>path.join(stock,'v3-'+n+'.webp');
const lampCenters=[1152,1381,1611,1839,141,396,651,899];
const diameters=[189,187,185,188,202,199,196,195];
const types=['cold','heat','blue','red'];
const side=224,h=640,width=8*side;
const sat=x=>Math.max(0,Math.min(1,x));
const byte=x=>Math.min(255,Math.max(0,Math.round(x)));
const lobe=x=>Math.exp(-x*x);
const gaussian=(x,y)=>Math.exp(-x*x-y*y);
const rgb=(r,g,b,a)=>[byte(r),byte(g),byte(b),byte(255*sat(a))];
function bulb(index,x,y,tex) {
 const pre=index<4;
 // In glass space y=0 is the tip and 1 is the foot of the envelope.
 // Material blends into the dark void near the curved shoulders.
 const half=diameters[index]*.5;
 const st=(pre?251:18),foot=675;
 const u=Math.round(lampCenters[index]+half*x);
 const v=Math.round(st+y*(foot-st));
 const i=(1962*v+u)*3;
 const r=tex[i],g=tex[i+1],b=tex[i+2];
 const beam=(.24*r+.63*g+.13*b)/255;
 const glass=sat((beam-.004)*54);
 const pole=sat((Math.abs(x)-.707)*3.49);
 const sideWall=(.69+.38*lobe((x+.681)/.127)+.08*pole)*glass;
 const intensity=(.228+beam*.207)*(.84+.16*sideWall);
 const fill=glass*4.8;
 const cold=rgb(r*intensity+fill,g*intensity+fill,b*intensity+fill*1.16,glass);
 const shoulder=pre?.453:.361,base=pre?.756:.795;
 const delta=x+.058*Math.sin((index+5)*1.78);
 const upper=gaussian(delta/.416,(y-shoulder)/.081);
 const bottom=gaussian(delta/.473,(y-base-.081)/.087);
 const core=pre?
    gaussian((delta-.26)/.044,(y-shoulder+.041)/.038)+gaussian((delta+.257)/.051,(y-shoulder+.043)/.035):
    gaussian(delta/.046,(y-shoulder+.005)/.026);
 const coil=gaussian((delta+.147)/.086,(y-base-.047)/.026)+
    gaussian((delta-.117)/.074,(y-base-.046)/.031);
 const rod=lobe((delta+.04)/.107)*sat((y-shoulder)*36)*sat((base-y)*37);
 const flare=.46*upper+.62*bottom+.213*rod+.29*gaussian(x/.7,(y-.75)/.31);
 const glow=flare*(.41+2.27*beam);
 const leg=1.27*core+.923*coil;
 const heat=rgb(255,74+41*glow+110*leg,11.4+14*glow+127*leg,.65*glow+leg);
 // The side window light is reflected in the getter. A separate light
 // below the chassis catches the foot, the wire ends and the mica plates.
 const left=lobe((x+.797)/.105);
 const right=lobe((x-.751)/.063);
 const heel=lobe((y-base-.09)/.151);
 const socket=gaussian((x+.18)/.77,(y-.93)/.241);
 const point=gaussian((delta-.176)/.496,(y-shoulder)/.092);
 const falloff=pre?.76:1.;
 const lamp=(.87+.081*Math.sin(index*3.47))*falloff;
 const energy=lamp*(.093+beam*(.71+.561*left+.428*right+.571*heel+.6*socket+.213*point)+.092*heel+.158*socket+.089*left);
 const peak=sat((energy-.41)*1.43);
 const hot=sat(1.38*leg+.43*glow);
 const blue=rgb(14+94*peak+beam*41,46+119*peak+beam*38,252,.829*sat(energy*1.418)*(1-.83*hot)*glass);
 const red=rgb(255,10+75*peak+beam*17,8+38*peak+beam*21,.94*sat(energy*1.52)*(1-.766*hot)*glass);
 return [cold,heat,blue,red];
}
async function bake(){
 const snap=await sharp(path.join(home,'valves.png')).removeAlpha().raw().toBuffer({resolveWithObject:true});
 assert.equal(snap.info.width,1962);
 assert.equal(snap.info.height,801);
 const layers=types.map(()=>Buffer.alloc(width*h*4));
 for(let ix=0;ix<8;ix++){
   const height=ix<4?402:616;
   const diameter=ix<4?182:188;
   for(let j=0;j<h;j++)for(let i=0;i<side;i++){
     const x=((i+.5)/side-.5)*2*side/diameter,y=1+(j+.5-627)/height;
     if(y<-.01||y>1.003||Math.abs(x)>1.031)continue;
     const output=bulb(ix,x,y,snap.data);
     const k=4*(width*j+i+ix*side);
     for(const [a,plane] of layers.entries()){
       const v=output[a];plane[k]=v[0];plane[k+1]=v[1];plane[k+2]=v[2];plane[k+3]=v[3];
     }
   }
 }
 for(const [a,plane] of layers.entries()){
    const n=types[a];
    const info=await sharp(plane,{raw:{width,height:h,channels:4}}).webp({quality:98,alphaQuality:100,effort:5}).toFile(target(n));
    console.log(n,info.width,info.height,info.size);
 }
}
bake().catch(e=>{console.error(e);process.exitCode=1;});
