import { POWER, dialStyle, instrument } from '../design';

// The power selector is indexed 0..4, and is the only control whose
// parameter name does not carry the amplifier suffix.
const amp = instrument('california-tweed', 2048, 2048);
const ink = '#281c16';
const face = amp.page(ink, [0, 0, 2048, 1024]);
const rear = amp.page(ink, [0, 1024, 2048, 1024]);
const smooth = dialStyle('ctw-knob', 107, 270);
const selector = dialStyle('ctw-knob', 98, 120);
const row = [
  ['Gain', 477, 51], ['Treble', 630, 75], ['Mid', 783, 36],
  ['Bass', 936, 52], ['Presence', 1089, 103], ['Master', 1338, 82]
] as const;
face.text(380,241,'INPUT',18.4,61);
for (const [label,x,width] of row) {
  face.dial(label+'_CaliforniaTweed',x,312,smooth,{lightOffset:(x-1000)*.006});
  face.text(x,241,label.toUpperCase(),18.4,width);
}
face.dial('MultiWatt',1463,319,selector,{lightOffset:3.1});
face.text(1463,236,'MULTI-WATT',17,110);
face.text(1529.5,231,'TM',8.4,11);
for (const [i,value] of ['2W','10W','20W','30W','40W'].entries()) {
  const rad = (i-2) * selector.sweep * Math.PI / 720;
  const r = i===2 ? 63 : 67;
  face.text(1463+r*Math.sin(rad),319-r*Math.cos(rad),value,13.8,i ? 29 : 20.5);
}
face.lamp(1584.4,308.1,39.6,'amber',{},'pilot');
face.control(POWER,'lever',1673,300,72,93,
  {lever:'mark-power',singlePress:true,hintOnFocus:true,touchRelease:true});
face.text(1673,241,'ON',17.8,27);
face.text(1673,352,'POWER',16.6,61);

// Rear reverb follows the control arrangement of the smaller California
// Tweed. The four output valves and the five-position switch stay 4:Forty.
const back = (y:number) => 1024+y;
const print = (x:number,y:number,text:string,size:number,width:number,style?:string) =>
  rear.text(x,back(y),text,size,width,style);
const line = (x:number,y:number,u:number,v:number,w=1.5) => rear.line(x,back(y),u,back(v),w);
rear.dial('Reverb_CaliforniaTweed',1087,back(306),dialStyle('ctw-knob',86,270),
  {lightOffset:.54,hintOnFocus:true});
print(1087,359,'REVERB',17.2,76);

// Fixed metal fittings have no routing parameter. Place their legends on
// the same projection as the socket centres, with a clear lane for the knob.
print(1086,227,'MESA/BOOGIE',34,207,'ctw-logo');
line(993,242,1179,242,1.58);
print(1086,251,'DYNA-WATT™ POWER',10.7,135,'ctw-sub');
for(const [centre,rows] of [
  [903,['CALIFORNIA TWEED','VACUUM TUBE','AMPLIFIER']],
  [1252,['HAND BUILT','IN PETALUMA,','CALIFORNIA, USA']]
] as const) {
  for(const [i,t] of rows.entries())print(centre,219+i*11.6,t,10.2,t.length*6.02,'ctw-sub');
}
print(490,250,'WARNING',11.4,61);
print(490,263,'Unplug power before servicing',10.7,149);
print(493,350.5,'FUSE',13.5,35);
print(393,292,'POWER FUSE',12.1,83);
line(348,301,437,301);
line(392,300,392,352,1.08);
for(const [i,item] of ['120 V~','60 Hz','2.5 A'].entries()) {
  print(369,312+15.2*i,item,11.8, i===0 ? 39 : 30);
  print(415,312+15.2*i,['2.5 A','SLO','BLO'][i],11.8,i===0?32:25);
}
for (const [left,right,name] of [[682,773,'EFFECTS'],[1323,1505,'SPEAKERS']] as const){
  const middle=(left+right)/2;
  for(const [x,sign] of [[left,1],[right,-1]] as const) {
    line(x,278,x,262);
    line(x,262,middle-35*sign,262);
  }
  print(middle,262,name,12.4,62);
}
for (const [x,name,width] of [[682,'SEND',42],[773,'RETURN',59],[864,'REV FTSW',76],
                             [1323,'8 OHM',49],[1414,'4 OHM',49],[1505,'4 OHM',49]] as const)
  print(x,352,name,14.4,width);
print(864,366,'(USE SHIELDED CABLE)',10.6,124);
for(const x of [1368,1459])
  rear.path('M'+(x+6)+' '+back(289)+'l-12 20 9 -3 -7 18 12 -23 -9 3Z',1.8,ink,ink);

print(1625,265,'TUBE GUIDE',13.6,91);
for (const [i,t] of ['5 × 12AX7','1 × 12AT7','4 × 6V6'].entries())
  print(1625,282+i*15,t,12.7,i===2?54:69);
print(1625,345,'PATENTED',11.4,65);
print(1625,360,'7,173,488',11.5,61);
print(1625,375,'9,917,560',11.5,61);
print(469,398,'6V6 4:40',15.8,88);
print(1576,399,'DUO-CLASS® POWER',13.7,161);
print(1087,376,'HOME OF TONE',9.4,97);
rear.path('M1001 '+back(391)+'q0 -8 8 -8h156q8 0 8 8v14q0 8 -8 8h-26m-104 0h-26q-8 0 -8 -8v-14',1.25);
print(1087,395,'MESA',20.5,139);
rear.path('M1043 '+back(405)+'h88a8 8 0 0 1 0 16h-88a8 8 0 0 1 0 -16Z',1.12);
print(1087,413,'ENGINEERING',8.4,74);

// Each set of legends sits inside the outline, leaving the tips free.
// Mirror the feather cuts but keep both blocks of type upright.
for (const sign of [-1,1]) {
  const x = (offset: number) => 1087 + sign * offset;
  const point = (dx: number,y: number) => x(dx)+' '+back(y);
  rear.path([
    'M'+point(86,396),'Q'+point(100,394)+' '+point(94,386),
    'Q'+point(88,379)+' '+point(123,379),'L'+point(369,379),
    'Q'+point(364,385)+' '+point(340,387),'L'+point(350,387),
    'Q'+point(340,393)+' '+point(318,395),'L'+point(332,395),
    'Q'+point(319,401)+' '+point(300,403),'L'+point(313,403),
    'Q'+point(300,409)+' '+point(278,410),'L'+point(291,410),
    'Q'+point(273,415)+' '+point(249,415),'L'+point(113,415),
    'Q'+point(112,417)+' '+point(96,416),'L'+point(102,414),
    'Q'+point(92,413)+' '+point(86,407)
  ].join(' '),1.12);
  const title = sign<0 ? 'CAUTION' : 'WARNING';
  const first = sign<0 ? 'Risk of electric shock. Do not open.' : 'Replace fuse with same type and rating.';
  const second = sign < 0 ? 'No user serviceable parts inside.' : 'Do not expose to rain or moisture.';
  print(x(205),386,title,9.7,54);
  print(x(205),397.4,first,9.55,sign<0 ? 168 : 176);
  print(x(197),407.8,second,9.55,148);
  rear.path('M'+point(363,388)+'l-14 26h28Z',1.34);
  print(x(363),405,'!',14.3,4.1);
}
export default amp.design;
