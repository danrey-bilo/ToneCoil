import { cabinetStudies, isCabinetStudy } from './cabinetStudies';
// Coordinates use one thousandth of the cabinet width on both axes.
// The cable is constrained by its plug at the top and free below the frame.
// Solve a smooth heading along the jacket instead of fitting a single cubic
// between an animated socket and a fixed (and often impossible) endpoint.
import { clamp } from '../../shared/clamp';

export type LeadPose = {
  x:number; y:number; angle:number; sign:number; depth:number;
  length:number; width:number; barrel:number; tape:number; collar:number; unit:number; taper:number; cant:number;
  axial?:string; sweep?:number; bore?:number; guide?:number; flag?:boolean;
};
const pi=Math.PI;
const tau=pi*2;
const mix=(a:number,b:number,q:number)=>a+(b-a)*q;
function easeIn(value:number,lo:number,hi:number){
  const u=clamp((value-lo)/(hi-lo),0,1);
  return u*u*(3-2*u);
}
function softMin(a:number,b:number,k:number){
  const f=Math.max(0,k-Math.abs(a-b))/k;
  return Math.min(a,b)-f*f*k/4;
}

// The anchor stays at the diaphragm. Barrel and collar are positions in the
// 348x140 source image. Diameters project to the common 188-wide reference.
type Mount = {
  barrel:number; collar:number; tape:number; taper:number; cant?:number;
};
const mounts:Record<string,Mount>={
  'vintage-dynamic-20':{barrel:296, collar:232, tape:37.14,taper:.082},
  'studio-mic-2': {barrel:250, collar:211, tape:15.15,taper:.01, cant:.201},
  'studio-mic-1': {barrel:315, collar:267, tape:25.85,taper:.044,cant:-.105},
  'dynamic-57':    {barrel:247, collar:213, tape:21.34,taper:.049},
  'condenser-87':  {barrel:284, collar:245, tape:41.05,taper:.029},
  'dynamic-421':   {barrel:294, collar:246, tape:29.9, taper:.31, cant:-.48},
  'condenser-414': {barrel:239, collar:214, tape:21.63,taper:.008},
  'dynamic-441':   {barrel:319, collar:261, tape:27.5, taper:.068,cant:-.137},
  'condenser-84':  {barrel:250, collar:211, tape:15.15,taper:.01, cant:.201},
  'velo-8':        {barrel:281, collar:219, tape:30.44,taper:.24, cant:-.089},
  'ribbon-121':    {barrel:255, collar:212, tape:23.54,taper:0}
};
type Stand={width:number; left:number; right:number; side:number; foot:number; axial?:boolean; sweep?:number; bore?:number; guide?:number;flag?:boolean};
// End-address bodies use the swept profile camera in axial.cjs. The same
// projection applies to the ferrule, paper wrap and plug. Side-address
// models stay transverse to the lens.
export const axialCos=.74;
export const axialSin=Math.sqrt(1-axialCos*axialCos);
const axialBodies:Record<string,string>={
  'vintage-dynamic-20':'/factory/hardware/stock/axial-vintage-dynamic-20.webp',
  'dynamic-57':'/factory/hardware/stock/axial-dynamic-57.webp',
  'dynamic-421':'/factory/hardware/stock/axial-dynamic-421.webp',
  'dynamic-441':'/factory/hardware/stock/axial-dynamic-441.webp',
  // Studio Mic 2 uses the same end-address pencil pictured in the slot
  // sprite. Use its measured full-size profile for the 3D projection.
  'studio-mic-2':'/factory/hardware/stock/axial-condenser-84.webp',
  'condenser-84':'/factory/hardware/stock/axial-condenser-84.webp'
};
const stands:Record<string,Stand>={
  'v3m-212':{width:188,left:.209,right:.224,side:74,foot:32},
  'mark-iii':{width:227,left:.202,right:.218,side:96,foot:36},
  'jazz-combo':{width:181,left:.207,right:.232,side:108,foot:21,axial:true,sweep:18,bore:4.08,guide:128,flag:true},
  'super-sonic':{width:187,left:.209,right:.221,side:73,foot:30,axial:true},
  'satch-60':{width:182,left:.214,right:.255,side:79,foot:26.8,axial:true,sweep:18,bore:4.08,guide:74.25},
  // The longest Studio Mic 1 must clear the lower-right corner, even with
  // the lead swinging outwards as the capsule reaches the edge of driver B.
  'mesa-cab':{width:181,left:.225,right:.245,side:106,foot:20,axial:true,sweep:18,bore:4.08,guide:131,flag:true},
  'hiwatt-cab':{width:174,left:.235,right:.249,side:121,foot:12,axial:true,sweep:18,bore:4.08,guide:154,flag:true},
  'satch-green':{width:179,left:.217,right:.255,side:75,foot:20,axial:true,sweep:18,bore:4.08,guide:109,flag:true}
};

for (const [slug,placement] of Object.entries(cabinetStudies)) stands[slug]=placement.stand;

export function axialStand(model?:string) { return !!model && !!stands[model]?.axial; }

export function attachLead(model:string,slug:string,x:number,y:number,axis:number,sign:number,depth:number):LeadPose|undefined{
  const stand=stands[model],mount=mounts[slug];
  if(!stand||!mount)return;
  const axial=stand.axial ? axialBodies[slug] : undefined;
  const shrink=axial ? axialCos : 1;
  const {tape,taper,cant=0}=mount;
  const barrel=348*axis+(mount.barrel-348*axis)*shrink;
  const collar=348*axis+(mount.collar-348*axis)*shrink;
  const width=stand.width;
  const scale=width/348;
  const unit=width/188;
  const length=62*unit*shrink;
  const reach=scale*(barrel-348*axis)+length;
  // A stiff boot must clear both the side rail and the lower corner. Ease
  // into its stops so the angle never snaps when the microphone crosses them.
  const roomX=Math.max(23,((sign<0?x:1000-x)-stand.side)*.865);
  const roomY=Math.max(30,depth-y-stand.foot);
  const low=Math.acos(clamp(roomX/reach,0,1));
  const nominal=pi*(sign<0?stand.left:stand.right);
  let aim:number;
  if(isCabinetStudy(model)||model==='hiwatt-cab'||model==='mesa-cab'||model==='jazz-combo'){
    // A long upright mic can approach both the foot and side at once.
    // asin has an infinite slope at full reach. Its tangent at 65% reach
    // stays below the physical stop while keeping angular speed bounded.
    const u=.65;
    const footLimit=Math.asin(u)+(roomY/reach-u)/Math.sqrt(1-u*u);
    const high=softMin(pi/2,footLimit,.16);
    aim=softMin(-softMin(-low,-nominal,.39),high,.27);
  }else{
    const high=Math.asin(clamp(roomY/reach,0,1));
    aim=Math.min(high,Math.max(Math.min(low,high),softMin(-softMin(-low,-nominal,.27),high,.22)));
  }
  const angle=sign<0 ? pi-aim : aim;
  return {x:x+Math.cos(angle)*reach,y:y+Math.sin(angle)*reach,angle,sign,depth,length,width,barrel,tape,collar,unit,taper,cant,axial,
    flag:stand.flag,sweep:sign<0?stand.sweep:undefined,bore:stand.bore,guide:sign<0?stand.guide:undefined};
}

export type Section = { x:number; y:number; radius:number; heading:number; distance:number; depthSlope:number };
// A first-order elastic rod under tension. Change of direction starts
// gradually outside the moulded boot, then relaxes into a near plumb line.
// Horizontal lag is zero at the connector and maximum near the floor.
export function layLead(start:LeadPose,lag=0,extension=113){
  const {x,y,angle,sign,depth}=start;
  const initial=pi/2-angle;
  const space=sign>0 ? 994-x:x-6;
  const horizontal=Math.max(.08,Math.abs(Math.sin(initial)));
  // A long lead hanging from the upper driver descends across the welt.
  // Relax the bend when there is room, instead of tracing the white rail.
  const room=start.sweep?start.sweep*easeIn(space,142,184):0;
  const bend=clamp(softMin(148,Math.max(14,space-72)/horizontal,32),50,154)+room;
  const wind=clamp(lag,-22,22)/(1+room/89);
  const drift=clamp((space-171)/132,-.96,.68)*.152*sign;
  // Let the cable leave tall portrait windows, too. Resolve the last bend
  // toward vertical once the free cable hangs below the cabinet.
  const end=depth+extension;
  const step=2.6;
  const path:Section[]=[];
  let cx=x,cy=y;
  const limit=Math.ceil((end-y+380)/step);
  for(let n=0;n<limit;n++){
    const t=n*step;
    const k=Math.max(0,t-4)/bend;
    const drop=Math.exp(-k*k*1.21);
    const slow=easeIn(t,13,Math.max(46,(depth-y)*.9));
    const pendulum=wind*(.008*Math.exp(-((t-89)**2)/6100))*easeIn(t,1,55);
    const hang=easeIn(cy,depth+6,depth+300);
    // The lead from the upper driver is dressed along the side below the
    // plug. Ease toward its hanging position under gravity, leaving the
    // free end and the tangent at the connector unconstrained.
    const fall=start.guide===undefined ? drift : clamp((start.guide-cx)/Math.max(83,(depth-cy)*.411),-.237,.171);
    const heading=mix(fall*(1-hang),initial,drop)+pendulum+
      .03*Math.sin(t*tau/445+sign*.21)*slow*(1-hang*.72);
    // The projected curve departs slightly from the grille plane. This
    // changes rim and highlight positions even on an almost straight hang.
    const depthSlope=.071+.126*Math.exp(-t/34)+.18*slow+.039*Math.sin(t/64);
    const radius=start.unit*4.26*(1+.066*slow+.036*Math.exp(-t/19));
    if(n===0)path.push({x:cx-6*Math.sin(initial),y:cy-6*Math.cos(initial),radius,heading:initial,distance:-6,depthSlope});
    path.push({x:cx,y:cy,radius,heading,distance:t,depthSlope});
    if(cy>end)break;
    cx+=Math.sin(heading)*step;
    cy+=Math.cos(heading)*step;
  }
  return path;
}
