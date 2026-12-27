// Orthographic castings in 1080 × 1856 panel coordinates. Separate the enamel,
// pad, deboss and ink from the machined parts produced by compact-fittings.py.
// Bake the finish once. No material sampling or image processing in the host.
'use strict';
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const out=path.resolve(__dirname,'../art/stock');
const {abs,min,max,sqrt,cos,sin,round,exp,PI,hypot}=Math;
const bell=u=>exp(-u*u);
const unit=k=>max(0,min(1,k));
const step=(lo,hi,x)=>{const a=unit((x-lo)/(hi-lo));return a*a*(3-2*a)};
const byte=x=>max(0,min(255,round(x)));
function grain(x,y,s=0){
  let a=Math.imul(x|0,64489)^Math.imul(y|0,78569)^Math.imul(s,837581);
  a=Math.imul(a^(a>>>13),0x45d9f3b);
  a=Math.imul(a^(a>>>16),0x45d9f3b);
  return ((a^(a>>>16))>>>0)/2147483648-1;
}
function field(x,y,scale,seed){
  const u=x/scale,v=y/scale;
  const i=Math.floor(u),j=Math.floor(v),a=step(0,1,u-i),b=step(0,1,v-j);
  const low=grain(i,j,seed)*(1-a)+grain(i+1,j,seed)*a;
  const high=grain(i,j+1,seed)*(1-a)+grain(i+1,j+1,seed)*a;
  return low*(1-b)+high*b;
}
// Distance to an actual rounded corner, including the 2D normal of its wall.
function rounded(dx,dy,w,h,r){
  const ax=abs(dx)-w*.5+r,ay=abs(dy)-h*.5+r;
  const x=max(ax,0),y=max(ay,0),n=sqrt(x*x+y*y);
  return [r-n-min(0,max(ax,ay)),(dx<0?-1:1)*(n?x/n:+(ax>=ay)),(dy<0?-1:1)*(n?y/n:+(ax<ay))];
}
async function render(name,extent,shade,scale=1.5,quality=95){
  const [l,t,w,h]=extent,width=round(w*scale),height=round(h*scale);
  const rgba=Buffer.alloc(width*height*4);
  for(let i=0;i<height;i++) for(let j=0;j<width;j++) {
    const color=shade(l+(j+.5)/scale,t+(i+.5)/scale);
    if(!color)continue;
    let k=(i*width+j)*4;
    for(let b=0;b<3;b++)rgba[k+b]=byte(color[b]);
    rgba[k+3]=byte(255*(color[3]??1));
  }
  const pixels=sharp(rgba,{raw:{width,height,channels:4}});
  const file=path.join(out,name+'.webp');
  const data=await pixels.webp({quality,alphaQuality:100,smartSubsample:true,effort:5}).toBuffer();
  const test=await sharp(data).ensureAlpha().raw().toBuffer();
  for(let i=0;i<test.length;i+=4*width) {
    assert(!test[i+3]&&!test[i+4*width-1],name+' side');
  }
  for(let i=3;i<4*width;i+=4)assert(!test[i]&&!test[test.length-4*width+i],name+' end');
  fs.writeFileSync(file,data);
  console.log(name,extent.join(','),width,height,data.length);
}
const shell={
  'metal-zone':{body:[42,44,47],depth:[5,5,7],foil:[182,188,198],seed:674,metallic:true},
  'od-1':{body:[240,198,54],depth:[109,62,11],foil:[255,250,203],seed:461,silver:true},
  'ds-1':{body:[234,105,24],depth:[98,62,18],foil:[253,208,139],seed:247,orange:true}
};
const baseBox=[72,12,936,1764],leafBox=[60,574,960,1162];
function enamel(x,y,paint,lid){
  const cx=540,cy=lid?1157:893;
  const dx=x-cx,dy=y-cy,seed=paint.seed+(lid?214:0);
  const edgeTexture=field(x,y,2.4,seed)*.35;
  const taper=lid?step(622,1695,y)*1.3:step(45,597,y)*3.2;
  const [distance,nx,ny]=rounded(dx,dy,(lid?930:902)+taper*2,lid?1121:1733,lid?36:34);
  const d=distance+edgeTexture;
  if(d<-.45)return;
  // The key reflects along the rolled shoulder. Powder breaks up only
  // the highlight. Hue and undercoat are continuous over the whole lid.
  const fine=grain(x*1.52,y*1.52,seed);
  const orangePeel=field(x,y,2.05,seed+7);
  const mottling=field(x,y,7.3,seed+8);
  const haze=field(x,y,68,seed+9);
  const texture=fine*2.7+orangePeel*3.1+mottling*1.5+haze*1.2;
  const wrap=step(24,0,d);
  const roll=(1-step(0,7,d));
  const strata=field(nx*4+dx,ny*3+dy,1.52,seed+6);
  const source=.565-.32*ny-.18*nx;
  // Early yellow lacquer picks up two rectangular soft sources of
  // different heights. A uniform ring would overstate the return on
  // the camera-right bevel, especially over a pale work surface.
  const key=.28+.73*bell((y-383)/370)+.42*bell((y-1031)/548);
  const fill=.156+.44*bell((y-183)/236)+.25*bell((y-898)/321)+.36*bell((y-1596)/191);
  const side=nx<0?key:fill;
  const vertical=.44+.44*bell((dx+220)/270)+.16*bell((dx-401)/196);
  const card=paint.silver?source*(vertical+(side-vertical)*abs(nx)):source;
  const bounce=.54+.29*nx+.22*ny;
  const k=d+.62*orangePeel+.26*strata;
  const white=card*(.38*bell((k-14.4)/4.3)+.135*bell((k-18.7)/10.7)
     +.25*bell((k-3.1)/2.8))*(1+.042*fine+.065*mottling);
  const edge=roll*.32+wrap*bounce*.18+step(5,0,d)*.135;
  const wash=bell((x+(lid?-.29:.38)*y-116)/312)*.050+
    bell((x-873+.067*y)/82)*.031+bell((x-405)/415)*bell((y-112)/405)*.048;
  const fall=lid?.101*step(1180,1734,y):.049*step(170,600,y);
  let shade=fall+edge+.022*dx/480;
  let reflection=wash+white;
  if(!lid){
    const deck=step(561,605,y);
    shade+=.066*bell((y-586)/10)+.17*deck+.13*bell((y-1712)/25);
    reflection+=.113*bell((y-579)/3)+.036*bell((y-585)/4);
    // The lower chassis remains still and the screw emerges from a recess.
    const collar=(paint.silver?step(65,49,abs(dx)):step(89,71,abs(dx)))*step(1691,1736,y);
    shade+=.49*collar;
    reflection+=.063*bell((abs(dx)-(paint.silver?61:81))/7)*step(1695,1735,y);
  } else {
    const [seam]=rounded(x-544,y-1374,853,557,24);
    shade+=.128*bell((seam+1.5)/3.2)+.113*step(-6,1,seam);
    reflection+=.16*bell((seam+5.25)/2.45);
    shade+=.09*step(1685,1715,y);
    reflection+=.064*bell((y-916-.176*dx)/280);
  }
  if(paint.silver){
    // The shallow facets of the early powder coat catch the long light
    // near the curved edges. Avoid adding a second border to the casting.
    const tooth=field(x+1.6,y-1.95,2.05,seed+7)-orangePeel;
    const ridge=bell((k-18.2)/11.1);
    reflection+=.076*ridge*card+.31*bell((k-19.2)/3.3)*ridge*card;
    reflection+=.041*tooth*(.61+white*.42)+.072*step(.45,1.04,tooth);
    shade+=.013*tooth+.0082*mottling+.041*bell((x-912+.123*y)/145)*step(1800,1022,y);
    shade+=.076*ridge*step(.06,.68,nx)*(.42+.58*step(621,1366,y));
    reflection+=.044*bell((x-228)/223)*bell((y-851)/458);
    if(lid)reflection+=.103*bell((y-1118+.143*dx)/178)*bell((dx+130)/451);
  }
  if(paint.metallic){
    const facet=field(x+1.23,y-1.6,2.1,seed+7)-orangePeel;
    const mica=grain(x*.81,y*.86,seed+97);
    // Fine aluminium flakes break up the reflection of the softbox.
    // The effect is weakest on the approach to the tread recess.
    const roll=bell((k-18.7)/10.23);
    const strip=vertical+(side-vertical)*abs(nx);
    const ambient=lid?.12*bell((x+.165*y-562)/475):.156*bell((x-381)/546);
    reflection=.148*wash+.49*white*strip+ambient;
    reflection+=.05*facet+.09*step(.54,1.39,facet)+.062*mica;
    reflection+=.236*roll*source*strip+.118*bell((k-19.2)/5.1)*strip*source;
    if(lid){
      const [well]=rounded(x-544,y-1374,853,557,24);
      const gradient=bell((y+.14*x-736)/428);
      shade+=.156*step(888,1700,y)+.154*step(631,978,x);
      shade+=.38*bell((well+1.4)/3.3);
      reflection+=.112*bell((well+5.25)/2.45)+.03*gradient;
      reflection+=.053*bell((x-236)/194)*bell((y-1029)/402);
    }else{
      reflection+=.167*bell((y-579)/3.3)+.043*bell((abs(dx)-81)/7)*step(1695,1735,y);
      shade+=.068*step(616,1700,y);
    }
    reflection*=.98-.48*step(1722,1754,y);
  }
  const result=[];
  for(let i=0;i<3;i++) {
    const lacquer=paint.body[i];
    const c=lacquer-(lacquer-paint.depth[i])*unit(shade);
    result[i]=c+(paint.foil[i]-c)*reflection+36*white+texture*(.87+.28*wrap);
  }
  // On the hinged casting the rolled face continues around the toe. Let
  // its last millimetre turn into the return without drawing a second rim.
  const blend=lid?step(1716,1701,y)*(1-step(1670,1684,y)*step(9,0,d)):1;
  result.push(unit(.52+d*1.32)*blend);
  return result;
}
function compound(x,y){
  // Non-periodic carbon rubber. The tread is a single uninterrupted field.
  const fine=grain(2*x,2*y,560);
  const tooth=field(x,y,1.26,111);
  const grainSpot=field(x,y,2.1,500);
  const fume=field(x,y,35,800);
  const pit=field(x+grainSpot*.71,y+tooth*.74,2.38,62);
  const shoulder=field(x+.92+grainSpot*.71,y-1.13+tooth*.74,2.38,62);
  const pores=(pit-shoulder)*(8.71+3.1*grainSpot)+6.2*step(.61,.812,pit);
  return fine*6.37+tooth*5.83+grainSpot*3.14+fume*1.23+pores;
}
function pad(x,y){
  const [d,nx,ny]=rounded(x-544,y-1374,844,548,21);
  const grain=compound(x,y);
  const noise=grain*.11;
  if(d<-.5){
    const [below]=rounded(x-544.8,y-1376.3,844,548,21);
    const alpha=step(-9,2,below)*.71;
    if(alpha<.001)return;
    return [26,16,14,alpha];
  }
  const ridge=.63-.43*ny-.15*nx;
  const light=25*ridge*bell((d-5.8+noise)/4.3)+31*ridge*bell((d-4+noise)/1.62);
  const soft=2.1*bell((x-314)/291)+4.71*bell((y-1122)/87);
  const mold=2.6*bell((d-12)/2);
  const v=35+soft+light+grain-mold-13.2*step(8,0,d)-7.2*step(1610,1648,y);
  return [v*.963,v,v*1.048,1];
}
// Contact and cast are separate from the lacquer. Reusing the whole
// tread as a drop-shadow source would duplicate its lettering in PSD.
function seat(x,y){
  const [d]=rounded(x-541.8,y-1162.5,930,1121,36);
  const a=.38*step(-17,5,d)+.47*step(-4,3,d);
  return [58,16,6,a];
}
// The raised lettering comes off the mould with a small draft angle.
// Compute normals from the height map and cast its shadow on plain rubber.
async function relief(){
  const letterS='M28 0H107Q134 0 134 27V38H98V30H35V46H108Q134 46 134 72V98Q134 126 107 126H26Q0 126 0 99V87H35V96H99V79H26Q0 79 0 53V26Q0 0 28 0Z';
  const width=1408,height=356,scale=2;
  const art=Buffer.from('<svg xmlns="http://www.w3.org/2000/svg" width="1408" height="356" viewBox="0 0 704 178">'+
    '<g transform="translate(36 28) scale(.864 .86)" fill="white" fill-rule="evenodd">'+
    '<path d="M0 0H27V60A37 37 0 1 0 64 23H36V0H127V126H0Z M13 10V113H114V13H53Q114 8 114 60A50 50 0 0 1 14 60V10Z"/>'+
    '<path d="M146 0H250Q277 0 277 27V43Q277 57 264 63Q277 70 277 84V99Q277 126 250 126H146Z M181 29V96H242V79H190V47H242V29Z"/>'+
    '<path d="M317 0H396Q423 0 423 27V99Q423 126 396 126H317Q290 126 290 99V27Q290 0 317 0Z M326 32V94H387V32Z"/>'+
    '<path d="'+letterS+'" transform="translate(436)"/><path d="'+letterS+'" transform="translate(583)"/></g></svg>');
  const mask=await sharp(art).extractChannel('alpha').raw().toBuffer();
  const blur=k=>sharp(mask,{raw:{width,height,channels:1}}).blur(k).greyscale().raw().toBuffer();
  const lip=await blur(3.1),soft=await blur(8.7),floor=await blur(4.4);
  await render('compact-badge',[196,1156,704,178],(x,y)=>{
    const u=Math.floor((x-196)*scale),v=Math.floor((y-1156)*scale),k=u+v*width;
    if(v<16||u<7||v+3>=height||u+3>=width)return;
    const a=lip[k]/255,t=mask[k]/255;
    const base=lip[k-5*width-2]/255, contact=floor[k-10*width-3]/255;
    const cast=soft[k-15*width-5]/255;
    if(t+a+base+cast+contact<.001)return;
    const nx=(lip[k+2]-lip[k-2])/255,ny=(lip[k+2*width]-lip[k-2*width])/255;
    const texture=compound(x,y);
    const facing=unit(.5+nx*.65+ny*.97);
    const strength=step(.16,.88,a);
    const band=bell((a-.723)/.23);
    const glaze=band*(17+44*facing)*facing;
    const slope=step(.07,.38,a);
    const matte=41+texture*.886+(facing-.5)*24+glaze+.6*grain(1.3*x,1.3*y);
    const wall=13+texture*.3+strength*3;
    const shadow=unit(.7*contact+.72*cast+.6*base);
    const value=wall+(matte-wall)*slope;
    return [value*.962,value,value*1.056,unit(.67*t+.75*step(.12,.43,a)+shadow*.92)];
  },scale,98);
}
// Side fittings are ray-traced separately by compact-fittings.py.
function neutralSeat(x,y,edge=469){
  const [, , ,a]=seat(x,y);
  // The slot and the washer are already lit by the ray-traced casting.
  // Limit this soft shadow to the cavity behind the plate at the hinge.
  const inside=step(edge,edge-7,abs(x-540));
  return [6,7,9,a*(1-step(870,842,y)*(1-inside))];
}
// The retaining hexagon is bolted to the panel, not to the moving skirt.
// Each shank has its own orientation. At this incidence the shadow of
// the pot leaves a small polished facet showing on the near side.
function ferrule(x,y,index){
  const shift=[.056,-.174,.132,-.08][index];
  const r=hypot(x,y);
  const t=Math.atan2(y,x)-shift;
  const sector=PI/3;
  const plane=Math.round(t/sector)*sector+shift;
  const nx=cos(plane),ny=sin(plane);
  const distance=83.15-(x*nx+y*ny);
  const height=7.65*ny;
  const back=distance+height;
  const side=max(distance,back);
  if(side<-.5){
    const dark=.53*step(-6,.54,side);
    if(dark<.003)return;
    return [2,3,5,dark];
  }
  const cap=step(-.69,.75,distance);
  const face=step(8.7,1.08,distance);
  const grainSpot=grain(x*3+150,y*3+126,index+34);
  const sheen=field(x,y,1.17,index+104);
  const silver=bell((nx+.542)/.219)+.34*bell((nx-.427)/.258);
  const stripe=bell((x+1.93*y-152+12*index)/9.6);
  const corner=bell((r-95)/2.87);
  const returnLight=bell((r-90.1)/3.41);
  const chisel=bell((distance-2.37)/1.07);
  const facet=(.93+.26*ny-.17*nx)*(.69+.48*silver);
  let c=21+34*silver+26*stripe;
  c+=14*bell((back-2.4)/1.65)-17*step(1.7,-.3,back);
  const surface=29+41*returnLight+(56*face+126*chisel+48*corner+68*stripe)*facet;
  c+=(surface-c)*cap;
  c+=9*grainSpot+11*sheen;
  c*=.81+.19*step(-58,56,y);
  return [c*.99,c,c*1.037,unit(side+.52)];
}
// Glossy black screen under the six controls. Its upper corners follow
// the case while the two lower ones are virtually square. The bevel and
// the studio reflection are separate from the printing and the knobs.
function insert(x,y){
  const [d,nx,ny]=rounded(x-540,y-306.5,827,509,y<307?29.2:3.85);
  if(d<-.45)return;
  const fine=grain(x*1.52,y*1.52,193);
  const frost=field(x,y,1.31,426);
  const dust=.89*frost+.51*fine;
  const ramp=step(51,566,y);
  const card=bell((x+.625*y-391)/522);
  const reflected=bell((y-.081*x-99)/211);
  const sky=.53*card+.356*reflected+.113*bell((x+y*.237-985)/228);
  const rim=bell((d-1.52)/.81);
  const bevel=step(4,0,d);
  const line=ny*.57+nx*.49;
  const source=x+.61*y;
  const window=bell((source-314)/188)*step(622,262,y);
  const reflectedEdge=step(160,279,source)*step(347,326,source);
  const returnCard=step(885,1126,source)*bell((y+83-.43*x)/306);
  let v=26.42+sky*23+2.6*bell((x-815)/250)+dust-2*ramp;
  v+=8.7*window+3.6*reflectedEdge+11.5*returnCard+2.72*bell((source-820)/81);
  v+=1.36*bell((y-102+.027*x)/16.5);
  v+=(-22.8-12*line)*bevel+rim*(14-12*line+.54*fine);
  const a=unit(d+.54);
  return [v*.924,v*.965,v*1.039,a];
}
async function bake(){
  fs.mkdirSync(out,{recursive:true});
  const args=process.argv.slice(2);
  for(const [name,paint] of Object.entries(shell)){
    if(args.length&&!args.includes(name))continue;
    await render(name+'-base',baseBox,(x,y)=>enamel(x,y,paint,false));
    await render(name+'-leaf',leafBox,(x,y)=>enamel(x,y,paint,true));
    if(paint.metallic){
      for(let i=0;i<4;i++){
        await render('metal-zone-nut-'+i,[-115,-115,230,230],(x,y)=>ferrule(x,y,i),2.5,98);
      }
      await render('metal-zone-board',[115,40,850,536],insert,2,98);
      // End the seat at the MT-2 tread's 930-unit face. The side
      // hardware has its own contact shadow outside this edge.
      await render('metal-zone-seat',[40,560,1000,1200],(x,y)=>neutralSeat(x,y,465),1,95);
    }
    if(!paint.metallic)await render(name+'-seat',[40,560,1000,1200],(x,y)=>[58,paint.silver?22:16,6,neutralSeat(x,y)[3]],1,95);
  }
  if(args.length&&!args.includes('common'))return;
  await render('compact-rubber',[96,1076,896,602],pad,2,97);
  await relief();
}
module.exports={render,neutralSeat,shell,grain,field,bell,unit,step,rounded};
if(require.main===module)bake().catch(e=>{console.error(e);process.exitCode=1;});
