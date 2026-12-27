import type { ReactNode } from 'react';

// Regions are measured in thousandths of the current view, without changing
// the supplied skin. A logo region includes the small patch of cloth behind
// the lettering. The grille has a matching opening, so no pixels are doubled.
type Bounds=[x:number,y:number,width:number,height:number];
type Region = {part:string; paths:Bounds[]};
const zone=(part:string,...paths:Bounds[]):Region=>({part,paths});
const handle=(end:number,left=300,w=400)=>zone('handle',[left,0,w,end]);
const feet=(y:number)=>zone('feet',[0,y,1000,1000-y]);
const corners=(x:number,y:number,bottom:number,end=1000)=>zone('corners',
  [0,0,x,y],[1000-x,0,x,y],[0,bottom,x,end-bottom],[1000-x,bottom,x,end-bottom]);
const front=(panel:Bounds,...labels:Bounds[])=>[
  zone('cloth',panel,...labels),zone('shield',...labels)
];
const sockets=(l:number,t:number,h:number)=>zone('sockets',[0,t,l,h],[1000-l,t,l,h]);

const surfaces: Record<string,Region[]> = {
  jvm410hjs:[handle(54,313,377),feet(948),corners(53,174,827,948),
    zone('cloth',[52,175,896,426]),zone('metal',[50,601,900,268])],
  sj50:[handle(95,342,318),feet(958),corners(61,257,831,958)],
  v3m:[handle(112,172,660),zone('vent',[0,112,1000,438]),feet(936)],
  'v3m-rear':[handle(112,172,660),zone('vent',[0,112,1000,438]),feet(936)],
  hiamp:[handle(80,264,472),feet(956),
    ...front([53,171,894,306],[340,244,320,192])],
  jca100h:[handle(77,304,393),feet(971),corners(56,162,835,971),
    ...front([57,173,886,450],[414,197,172,416])],
  powerball:[handle(66,321,358),feet(965),corners(49,171,838,965),
    ...front([43,144,914,383],[362,205,269,290])],
  vh4:[handle(118,278,444),feet(956),corners(50,213,842,956),
    ...front([62,213,876,339],[288,226,405,232])],
  'mark-iii':[handle(216,291,418),zone('corners',[0,139,92,307],[904,139,96,307])],
  'mark-iii-rear':[zone('heat-sink',[671,42,235,882]),zone('fuse',[177,64,94,837]),
    zone('mains-lead',[54,356,57,644])],
  'jazz-combo':[zone('handle',[364,117,274,288]),zone('corners',[0,0,96,597],[908,0,92,597])],
  shimmer:[sockets(44,721,93)]
};
const cabinets: Record<string,Region[]> = {
  'satch-60':[corners(90,83,898,947),feet(947),zone('piping',[81.35,85,837.2,812.35])],
  'satch-green':[feet(958)],'v3m-212':[handle(62,280,440),corners(55,111,897,952),feet(952)],
  'hiwatt-cab':[zone('top-rail',[0,0,1000,82])],
  'mark-iii':[zone('corners',[0,822,95,105],[905,822,95,105]),feet(927)],
  'super-sonic':[zone('corners',[0,842,61,97],[939,842,61,97])],
  'jazz-combo':[zone('wheels',[0,887,1000,113])],
  champ:[handle(103,173,654),feet(950)],deluxe:[handle(76,214,572),feet(955)],
  pro:[handle(84,239,522),feet(943)],twin:[handle(55,233,534),feet(965)]
};

export function housingMap(slug:string,cabinet=false){
  return (cabinet?cabinets:surfaces)[slug]??[];
}

// Partition one SVG clip instead of drawing a second copy of the chassis
// for every accessory. Its subpaths are individually switchable in the
// workshop. All visible regions together use the same image and one light.
export function Housing({id,slug,crop,children,cabinet=false}:{
  id:string;slug:string;crop:Bounds;children:ReactNode;cabinet?:boolean;
}){
  const zones=housingMap(slug,cabinet);
  if(!zones.length)return <>{children}</>;
  const [x,y,w,h]=crop;
  const shape=([a,b,width,height]:Bounds)=>
    'M'+(x+a*w/1000)+' '+(y+b*h/1000)+'h'+width*w/1000+'v'+height*h/1000+'h-'+width*w/1000+'Z';
  const profiles=zones.map(z=>z.paths.map(shape).join(''));
  const base=shape([0,0,1000,1000])+profiles.join('');
  return <>
    <defs>
      <clipPath id={id} clipPathUnits="userSpaceOnUse">
        <path clipRule="evenodd" d={base} data-zone="case" data-layer="case"/>
        {zones.map(({part},i)=><path key={part} clipRule="evenodd" d={profiles[i]} data-zone={part} data-layer={part}/>)}
      </clipPath>
    </defs>
    <g clipPath={'url(#'+id+')'}>{children}</g>
  </>;
}
