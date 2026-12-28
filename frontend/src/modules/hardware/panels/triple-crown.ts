import { POWER, dialStyle, instrument } from '../design';

// The panel is read HI → LO → CLEAN. The channel selector is indexed
// in the opposite order, while Ch1_* is the bank at the left of the face.
const amp = instrument('triple-crown', 2048, 2048, '_MesaTripleCrown');
const paint = '#f2ebdd';
const front = amp.page(paint, [0,0,2048,1024]);
const rear = amp.page(paint, [0,1024,2048,1024]);
const knob = dialStyle('tc-knob', 64, 270);
const soak = dialStyle('tc-knob', 54, 126.5625);
const press = {singlePress:true, hintOnFocus:true} as const;
const lever = {...press, lever:'mark-toggle'} as const;
const banks = [
  {channel:'HI', mode:'Tight', led:'red'},
  {channel:'LO', mode:'Tight', led:'blue'},
  {channel:'CLEAN', mode:'Drive', led:'green'},
] as const;

front.control(POWER,'lever',384,706,73,55,
  {...press, lever:'tc-power', horizontal:true, flip:true, states:['OFF','ON']});
front.text(338,706,'ON',15,22);
front.text(431,706,'OFF',15,28);
front.text(384,751,'POWER',15.8,62);
front.text(449,627,'SOLO',15.4,42);
front.lamp(449,648,16.3,'blue',{[amp.id('SoloOn')]:1});
front.text(449,744,'REV',15.4,33);
front.lamp(449,764,16.3,'green',{[amp.id('ReverbOn')]:1});
front.dial('Solo',518,650,knob,{lightOffset:-5.2});
front.text(518,694,'SOLO',16,47);
front.text(518,721,'OUTPUT',16,66);
front.dial('Output',518,763,knob,{lightOffset:-5});
front.text(363,801,'Triple',18.7,53,'tc-script');
front.text(472,801,'Crown',18.7,59,'tc-script');
front.path('M398 800L392 784L403 792L402 780L412 789L416 776L421 789L430 780L429 792L441 784L435 800Z',1.6);
front.path('M399 797Q416 794 434 797M399 802H434M321 804H332M507 804H534',2.1);
for (let i=0;i<4;i++)front.line(565+349*i,624,565+349*i,807,2.1);

for (const [i,bank] of banks.entries()) {
  const x = 565 + 349*i;
  const prefix = 'Ch'+(i+1)+'_';
  const shafts = [x+119, x+222, x+304];
  const upper = ['Presence','Master','Gain'];
  const lower = ['Bass','Mid','Treble'];
  for (const [j,axis] of shafts.entries()) {
    const lightOffset = (axis-1024)*.009;
    front.dial(prefix+upper[j],axis,650,knob,{lightOffset});
    front.dial(prefix+lower[j],axis,780,knob,{lightOffset});
    front.text(axis,693,['PRES','MASTER','GAIN'][j],16,[38,54,38][j]);
    front.text(axis,737,lower[j].toUpperCase(),16,[38,29,55][j]);
  }
  front.text(x+165,690,bank.mode.toUpperCase(),14.7,39);
  front.control(prefix+'Normal'+bank.mode,'lever',x+165,715,43,47,lever);
  front.text(x+165,740,'NORM',14.7,38);
  front.lamp(x+321,715,15.2,bank.led,{[amp.id('Channel')]:2-i});
  front.text(x+49,632,'MULTI',15,48);
  front.text(x+49,648,'SOAK',15,43);
  front.dial(prefix+'MultiSoak',x+51,735,soak,{lightOffset:(x-967)*.009});
  // Follow the centre of the moving pointer at all five detents.
  for(const [j,label] of ['3','7','20','50','100'].entries()) {
    const a = (j-2)*soak.sweep*Math.PI/720;
    const dx = Math.sin(a), dy = -Math.cos(a);
    const r = [45,46,48,46,49][j];
    front.line(x+51+dx*30,735+dy*30,x+51+dx*34,735+dy*34,1.67);
    front.text(x+51+dx*r,735+dy*r,label,13.8,label.length*7.5);
  }
  front.text(x+51,795,bank.channel,17.4,i===2?59:25);
}
front.control('Channel','lever',1677,654,47,43,
  {...press,horizontal:true,flip:true,states:['CH 1 · CLEAN','CH 2 · LO','CH 3 · HI']});
front.text(1677,626,'LO',15,22);
front.text(1638,654,'HI',15,17);
front.text(1714,654,'CL',15,20);
front.text(1677,684,'INPUT',15.4,49);
front.text(1677,795,'TC-100',21.1,89,'tc-brand');

// The connectors are fixed hardware. Only the six controls in the
// rear routing table have hit areas or write to an amplifier parameter.
const back = (y:number) => 1024+y;
const print = (x:number,y:number,label:string,size:number,width:number,style?:string) =>
  rear.text(x,back(y),label,size,width,style);
const line = (x:number,y:number,u:number,v:number,w=1.6) => rear.line(x,back(y),u,back(v),w);
print(1024,620,'M E S A',24,115,'tc-brand');
print(1024,640,'ENGINEERING',13.5,104);
for (const s of [-1,1]) {
  for (let i=0;i<5;i++) {
    line(1024+s*(68+i),613+i*5.5,1024+s*(135-[0,7,17,30,44][i]),613+i*5.5,3.8-.31*i);
  }
}
print(415,676,'MIDI',17,39);
print(362,791,'IN',15.2,17);
print(468,791,'THRU / OUT',15.2,83);
print(603,672,'CABCLONE',16.6,94);
print(603,802,'D.I. OUT',14.9,68);
print(746,661,'HEADPHONE',15.1,97);
print(746,812,'LINE OUT',14.2,70);
print(900,812,'SPEAKERS',14.2,79);
print(1054,661,'RETURN',15.1,62);
print(1054,739,'EFX LOOP',14.1,72);
print(1054,812,'SEND',14.2,44);
for(const x of [532,828,975,1130,1625])line(x,654,x,810,1.9);
for(const [i,name] of ['Solo','Reverb'].entries()) {
  const x=1202+111*i;
  print(x,665,name.toUpperCase(),15.7,i?62:46);
  rear.control(name+'On','lever',x,back(696),44,47,lever);
  print(x,725,'OFF',13.5,31);
}
print(1530,756,'REVERB',15,64);
print(1530,774,'LEVELS',15,58);
for(const [i,label] of ['CLEAN','LO','HI'].entries()) {
  const x=1202+i*111;
  rear.dial('Ch'+(3-i)+'_Reverb',x,back(768),knob,{lightOffset:(x-1024)*.009});
  print(x,810,label,15.5,i===0?52:21);
}
print(1424,664,'BIAS SELECT',14.1,95);
rear.control('EL34_6L6','lever',1424,back(696),44,47,{...lever,flip:true});
print(1467,686,'EL34',14.6,38);
print(1467,707,'6L6',14.6,30);
print(1551,666,'TC-100',18,83,'tc-brand');
print(1551,693,'MESA ENGINEERING',12.1,111);
print(1551,709,'PETALUMA, CA',12.1,92);
print(1684,672,'FUSE',17,51);
print(1684,790,'SLO-BLO',14.2,68);
export default amp.design;
