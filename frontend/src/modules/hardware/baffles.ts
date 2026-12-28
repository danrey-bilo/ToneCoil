import { cabinetStudies } from './cabinetStudies';
import type { EquipmentRect } from '../../api';
import { cabinets } from './registry';

// Front coordinates are per thousand of the complete artwork. An outer frame
// radius is always a fraction of WIDTH. Do not copy DSP ellipses into the art.
export type Driver = [x:number, y:number, radius:number];
type Voice = 'gt12'|'weber8'|'alnico12'|'legend15'|'silver12'|'fane12-nw'|'mesa-v30-nw'|'heavy12'|'shadow12'|'vintage30'|'british12'|'ceramic12'|'green12-nw'|'speaker'|'blackbird-100'|'c90-v30'|'v30-traditional'|'rk-vintage';
export type Baffle = {
  slug:string; ratio:number; cloth:EquipmentRect; badges:EquipmentRect[];
  drivers:Driver[]; voice:Voice; inches:number; opacity:number; edge:number; photo?:string;
  // Stack is the lower part of a combo; inset replaces the dark header on a
  // full-height cabinet. The amp and the microphones share the same slot.
  mount?:'stack'|'inset';
};

const fronts = new Map<string,Baffle>();
function face(slug:string,ratio:number,cloth:EquipmentRect,badges:EquipmentRect[],
  drivers:Driver[],voice:Voice,opacity:number,edge:number,mount?:Baffle['mount']) {
  fronts.set(slug,{slug,ratio,cloth,badges,drivers,voice,inches:12,opacity,edge,mount});
}
// A and B address the two recorded diagonals, in that order. The other two
// drivers only affect the appearance of the grille.
const quad=(a:number,b:number,u:number,v:number,r:number):Driver[]=>[[a,u,r],[b,v,r],[b,u,r],[a,v,r]];
// The straight 1960B has a 770 × 755 mm cabinet. Its visible frame spans
// 1178 × 1161 pixels inside a square source with unequal clear margins.
// The inferred centres are 342 mm apart horizontally and 330 mm vertically.
// A and B keep the upper-left / lower-right projection from the package.
const caseX=1000*1178/(1254*770),caseY=1000*1161/(1254*755);
const mid=615*1000/1254;
face('satch-60',caseY/caseX,[89,91,822,799],[[309,423,381,134],[91,849,108,39]],
  quad(500-171*caseX,500+171*caseX,mid-165*caseY,mid+165*caseY,154.5*caseX),
  'ceramic12',1,956);
// 1960A. Scale the case and the 309 mm frames against the unobscured
// silhouette. The 350 mm centre spacing is an estimate. The top baffle
// leans back with the enclosure, while the lower half remains vertical.
const greenX=1000*1177/(1254*29.75*25.4),greenY=1000*1162/(1254*29.25*25.4);
const greenMid=626*1000/1254;
const upperSlope=14.375/Math.hypot(14.375,3.3125);
face('satch-green',greenY/greenX,[72.568,77.35,853.27,837.32],[[390,429,218,74]],
  quad(greenMid-175*greenX,greenMid+175*greenX,357.45*1000/1254,877*1000/1254,154.5*greenX),
  'green12-nw',1,968);

// Apply the tilt to holes and microphone travel only. The driver textures
// were rendered with the complete three-dimensional geometry in position.
export function driverForeshortening(face:Baffle,index:number){
  const slope = cabinetStudies[face.slug]?.foreshortening?.[index];
  if(slope!==undefined)return slope;
  if(index!==0&&index!==2)return 1;
  if(face.slug==='mesa-cab')return Math.cos(Math.PI/15);
  return face.slug==='satch-green'?upperSlope:1;
}
face('v3m-212',1532/1027,[50.91,94.45,898.83,811.1],[[411.88,832.52,176.24,81.79]],
  [[285.25,474.2,206.5],[712.45,474.2,206.5]],'gt12',1,973);
// SE4123, straight 30-inch square enclosure. The frame spans 960 units.
// A 309 mm basket over a 283 mm cutout. The inferred 337 mm pitch
// keeps the original recorded A/B diagonal and a clear central strip.
const seScale=960/(30*25.4);
face('hiwatt-cab',1,[68,86,864,856],[[382,485.6,236,56.8]],
  quad(288,712,302,726,154.5*seScale),'fane12-nw',1,988);
// Standard Slant, Black Bronco. Face width 942 over 30 1/8 inches.
// The two recorded diagonals keep their indices. The top plane recedes
// by approximately 12 degrees. Only the two upper apertures foreshorten.
const rectoScale=942/(30.125*25.4);
face('mesa-cab',1202/1308,[68,62,864,866],[[344,396,312,84]],
  quad(290,710,275,720,154.5*rectoScale),'mesa-v30-nw',1,980);
// Rejoin the amplifier rails to the grille. The original sprites describe
// only the lower fragment, without the height of the amp chassis.
face('mark-iii',1448/1008,[84.25,0,826.66,844],[[127.76,21.82,363.25,102.2]],
  [[500,422,292.342]],'shadow12',.41,943,'stack');
// 645 mm wide, viewed from the front. The 309 mm frame sits behind
// a 283 mm opening. The centre is taken from the back of the 60 W combo.
face('super-sonic',1254/704,[41.07,0,917.46,877.84],[[68.58,44.03,188.5,271]],
  [[500,439.1,235.71455]],'vintage30',1,956,'stack');
// The front elevation includes the caster kit. The two silver domes are
// centred on (456,689) and (1144,689) in the 1600 × 1328 drawing. Scale
// the nominal 12-inch diameter to the 760 mm case width.
const jazzRadius=12*25.4*500/760;
face('jazz-combo',1600/1328,[36.875,198.795,926.25,634.036],[[78.125,208.58,98.125,98.64]],
  [[285,689000/1328,jazzRadius],[715,689000/1328,jazzRadius]],'silver12',.55,892,'inset');
function tweed(slug:string,ratio:number,cloth:EquipmentRect,mark:EquipmentRect,drivers:Driver[],voice:Voice,inches:number) {
  fronts.set(slug,{slug,ratio,cloth,badges:[mark],drivers,voice,inches,opacity:.09,edge:slug==='pro'?950:984,
    photo:'/factory/tweed-custom/'+slug+'.png'});
}
// Rear views are mirrored when locating the baffle from the audience side.
// Allow for the bezel, camera elevation and depth between magnet and dust cap.
tweed('champ',2516/2352,[63,239,862,618],[350,128,305,94],[[503,545,286]],'weber8',8);
tweed('deluxe',3000/2528,[50,186,888,694],[386,84,232,83],[[426,527,293]],'alnico12',12);
tweed('twin',3000/2536,[42,158,911,738],[394,59,226,79],[[290,401,232],[713,652,232]],'alnico12',12);
tweed('pro',1299/1211,[58,128,883,740],[379,45,226,75],[[432,539,325]],'legend15',15);

for (const [slug, placement] of Object.entries(cabinetStudies)) {
  const {ratio,cloth,badges,drivers,voice,inches,opacity,edge}=placement;
  fronts.set(slug,{slug,ratio,cloth,badges,drivers,voice:voice as Voice,inches,opacity,edge});
}

export function baffleFor(id:string) {
  const name=cabinets.get(id);
  return name ? fronts.get(name) : undefined;
}

export function driverRect(face:Baffle,[x,y,radius]:Driver) {
  // 320 world units of basket occupy the central part of a 384-unit render.
  const width=radius*2*384/320, height=width*face.ratio;
  return {x:x-width/2,y:y-height/2,width,height};
}

type XY = {x:number;y:number};
export function projection(face:Baffle|undefined, area:EquipmentRect, circle:EquipmentRect|undefined,index:number) {
  if (!face || !circle || !circle[2] || !circle[3]) return {
    project:(p:XY)=>p,delta:(p:XY)=>p
  };
  const [left,top,w,h]=area;
  const [cx,cy,r]=face.drivers[index]??face.drivers[0];
  const origin={x:(circle[0]+circle[2]/2)/1000,y:(circle[1]+circle[3]/2)/1000};
  const center={x:(cx-left)/w,y:(cy-top)/h};
  // Place the capsule on the exposed paper, inside the gasket. This also
  // accounts for the fact that X and Y in older packages have different scales.
  const kx=.87*r/w*2000/circle[2],ky=.87*r*face.ratio*driverForeshortening(face,index)/h*2000/circle[3];
  return {
    project:({x,y}:XY)=>({x:center.x+(x-origin.x)*kx,y:center.y+(y-origin.y)*ky}),
    delta:({x,y}:XY)=>({x:x/kx,y:y/ky})
  };
}
