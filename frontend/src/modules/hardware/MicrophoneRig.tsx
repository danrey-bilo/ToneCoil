import type { CSSProperties } from 'react';
import { attachLead, axialStand, type LeadPose } from './lead';
import { StudioLead, StudioPlug } from './StudioLead';
import { clamp } from '../../shared/clamp';
import type { EquipmentRect } from '../../api';
import { EquipmentSprite } from '../EquipmentSprite';
import type { Baffle } from './baffles';

// Axial reference, tail of the barrel and collar diameter in the original
// 348x140 contact sheet. Different microphone lengths must not move the capsule.
type Body = [slug:string,axis:number,tail:number,diameter:number];
const bodies: Record<string,Body> = {
  'Dynamic 57':['dynamic-57',.103,248,38],
  'Dynamic 421':['dynamic-421',.155,294,45],
  'Dynamic 441':['dynamic-441',.126,308,46],
  'Condenser 87':['condenser-87',.175,273,71],
  'Condenser 414':['condenser-414',.181,239,40],
  'Condenser 84':['condenser-84',.103,246,33],
  'Ribbon 121':['ribbon-121',.209,254,43],
  'Velo-8':['velo-8',.189,276,51],
  'Vintage Dynamic 20':['vintage-dynamic-20',.149,285,58],
  'Studio Mic 1':['studio-mic-1',.183,315,49],
  'Studio Mic 2':['studio-mic-2',.103,246,33]
};
const tweed = new Set(['dynamic-57','condenser-414','condenser-87']);
export function microphonePhoto(name:string) {
  const file=bodies[name]?.[0];
  // Studio Mic 1 and 2 live on the original cabinet sprite sheet.
  if(file==='studio-mic-1'||file==='studio-mic-2')return undefined;
  return file ? (tweed.has(file)?'/factory/tweed-custom/mics/':'/factory/hardware/mics/')+file+'.webp':undefined;
}

// A 348 × 140 atlas has generous transparent gutters around the barrel.
// Keep the visible contact shadow intact and clip only the pointer target.
// Each sample gives the axial station and the half width including a small
// allowance for a finger. The last station includes the crimp of the XLR.
function grip(samples: [number,number][]) {
  const polygon=[...samples.map(([x,r])=>[x,70-r]),...samples.slice().reverse().map(([x,r])=>[x,70+r])];
  return 'polygon('+polygon.map(([x,y])=>(x/3.48).toFixed(2)+'% '+(y/1.4).toFixed(2)+'%').join(',')+')';
}
const axialGrips:Record<string,string>={
  'vintage-dynamic-20':grip([[6,25],[17,41],[43,46],[162,44],[209,39],[228,29],[314,20],[338,13]]),
  'studio-mic-2':grip([[11,14],[22,20],[45,21],[70,19],[153,18],[186,21],[236,21],[285,14]]),
  'ribbon-121':grip([[15,19],[24,28],[116,29],[156,26],[233,25],[261,23],[347,16]]),
  'studio-mic-1':grip([[27,29],[47,39],[115,37],[292,31],[308,24],[348,22]]),
  'dynamic-57':grip([[8,16],[22,29],[45,32],[99,29],[153,23],[231,22],[286,14]]),
  'condenser-84':grip([[11,14],[22,20],[45,21],[70,19],[153,18],[186,21],[236,21],[285,14]]),
  'dynamic-421':grip([[11,21],[21,37],[59,49],[89,48],[144,40],[205,31],[222,23],[269,22],[326,14]]),
  'dynamic-441':grip([[10,19],[19,33],[60,36],[136,33],[229,28],[249,23],[300,22],[341,14]]),
  'condenser-87':grip([[16,39],[25,49],[107,46],[263,41],[288,23],[348,22]]),
  'condenser-414':grip([[16,34],[26,40],[151,41],[185,37],[192,23],[305,22],[348,15]]),
  'velo-8':grip([[16,31],[28,41],[139,42],[194,34],[239,29],[258,23],[348,22]])
};

export function rigGeometry(face:Baffle,area:EquipmentRect,letter:'A'|'B',name:string,pos:{x:number;y:number},reverse=false) {
  const [left,top,w,h]=area;
  const x=left+w*pos.x, y=(top+h*pos.y)/face.ratio;
  const height=1000/face.ratio;
  const [slug,axis,tail,diameter]=bodies[name]??['',.2,256,47];
  const sign=(letter==='A')!==reverse?-1:1;
  const lead=attachLead(face.slug,slug,x,y,axis,sign,height);
  const edgeY=face.edge/face.ratio;
  const availableX=Math.max(20,(sign<0?x:1000-x)-32);
  const availableY=Math.max(32,edgeY-y-20);
  // Never scale a physical microphone while it moves. Reserve room for
  // the lower-right driver in the two cabinets with the tightest corners.
  const width=lead?.width ?? (face.slug==='twin' ? 215 : clamp(height*.31,171,250));
  const reach=width*(1-axis);
  const min=Math.acos(clamp(availableX/reach,0,1));
  const max=Math.asin(clamp(availableY/reach,0,1));
  const direction=clamp(Math.PI*.212,Math.min(min,max),max);
  const angle=lead?.angle ?? (sign<0?Math.PI-direction:direction);
  const c=Math.cos(angle),s=Math.sin(angle);
  const degree=angle*180/Math.PI;
  const startX=x+c*width*(.896-axis),startY=y+s*width*(.896-axis);
  const span=clamp((edgeY-startY)*.45,12,116);
  const x1=clamp(startX+c*span,13,987);
  const y1=startY+s*span;
  const x3=clamp(startX+sign*clamp((edgeY-startY)*.47,20,133),34,966);
  const x2=clamp(x3-sign*.32*span,26,974);
  const y2=Math.max(y1,edgeY-span);
  const curve='M'+startX+' '+startY+'C'+x1+' '+y1+' '+x2+' '+y2+' '+x3+' '+edgeY;
  const style={
    left:pos.x*100+'%',top:pos.y*100+'%',width:100*width/w+'%',
    transformOrigin:100*axis+'% 50%',transform:'translate('+-100*axis+'%,-50%) rotate('+degree+'deg)',
    '--mic-grip':axialStand(face.slug)?axialGrips[slug]:undefined,
    '--hp-cant':(lead?.cant??0)+'deg','--hp-tilt':-degree+'deg','--hp-up':sign,'--hp-tail':(tail-9)/3.48+'%',
    '--hp-girth':(diameter+10)/1.4+'%','--hp-shadow-x':(.87*c+1.57*s)+'cqw',
    '--hp-shadow-y':(1.57*c-.87*s)+'cqw','--hp-axis':100*axis+'%'
  } as CSSProperties;
  const frame={left:-100*left/w+'%',top:-100*top/h+'%',width:100000/w+'%',height:100000/h+'%'};
  return {style,curve,frame,height,slug,lead};
}
type Rig = ReturnType<typeof rigGeometry>;
const bands:[number,string,number,number][] = [
  [14,'#030304',0,0],[12,'#121113',0,0],[9,'#222023',-.41,-.8],
  [5.1,'#353435',-1.12,-1.55],[2.5,'#4e4b47',-1.78,-2.16],[.88,'#716b63',-2,-2.5]
];
export function MicCable({ rig, letter, moving }: { rig:Rig;letter:string;moving:boolean }) {
  if(rig.lead)return <StudioLead frame={rig.frame} pose={rig.lead} moving={moving} letter={letter}/>;
  return <svg className="hp-cable" aria-hidden="true" data-layer="cable" data-lead={letter}
    viewBox={'0 0 1000 '+rig.height} style={rig.frame} preserveAspectRatio="none">
    <g data-layer="cable-shadow" transform="translate(6 10)">
      <path d={rig.curve} stroke="#10090721" strokeWidth="27"/>
      <path d={rig.curve} stroke="#10090756" strokeWidth="18"/>
    </g>
    {bands.map(([width,color,x,y])=><path key={width} d={rig.curve}
      strokeWidth={width} stroke={color} transform={'translate('+x+' '+y+')'}/>)}
  </svg>;
}

export function MicBody({ letter, name, frame,lead }: { letter:string;name:string;frame?:EquipmentRect;lead?:LeadPose }) {
  const image=lead?.axial??microphonePhoto(name);
  return <span className="hp-mic-head" aria-hidden="true">
    {image?<img className="hp-capsule" data-layer="microphone" src={image} alt="" draggable={false}/> :
      frame&&lead?<span className="hp-capsule" data-layer="microphone"><EquipmentSprite frame={frame} className="hp-sheet-body"/></span> :
      frame?<EquipmentSprite frame={frame} className="hp-capsule"/>:<span className="equipment-mic-fallback"/>}
    {lead?<StudioPlug pose={lead} letter={letter}/>:<>
      <span className="hp-xl" data-layer="connector"/>
      <span className="hp-clamp" data-layer="collar"><span>{letter}</span></span>
    </>}
    <span className="hp-contact" data-layer="axis"/>
  </span>;
}
