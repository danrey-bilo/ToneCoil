import { POWER, dialStyle, instrument } from '../design';

// California Drive · 1984/85 short chassis. The shaft, its index line
// and its mode switch are three independent physical parts.
const amp = instrument('mark-iic-plus', 1800, 1920, '_MesaMarkIICPlus');
const ivory = '#ede4cf';
const front = amp.page(ivory, [0, 0, 1800, 960]);
const rear = amp.page(ivory, [0, 960, 1800, 960]);
const edge = '#dfd4bc';
const rearY = (y:number) => 960 + y;
const knobs = dialStyle('skirted', 101, 276);
const labels = ['VOLUME 1', 'TREBLE', 'BASS', 'MIDDLE', 'MASTER 1', 'LEAD DRIVE', 'LEAD MASTER'];
const names = ['Volume', 'Treble', 'Bass', 'Middle', 'Master', 'LeadDrive', 'LeadMaster'];
const switches = ['Bright1', 'TrebleShift', 'BassShift', '', 'Deep', 'Lead', 'Bright2'];
const legends = ['BRIGHT', 'SHIFT', 'SHIFT', '', 'DEEP', 'LEAD', 'BRIGHT'];

front.path('M143 173H1658Q1678 173 1678 193V347Q1678 367 1658 367H143Q122 367 122 347V193Q122 173 143 173Z', 4.3, edge);
front.text(171,201,'INPUT',15.8,51);
names.forEach((name, i) => {
  const x = 256 + i * 121;
  if (switches[i]) {
    front.control(switches[i], 'push', x, 193, 108, 36,
      {face:'silver', accent:'amber', hintOnFocus:true});
    front.text(x+15.2, 193.5, legends[i], 15.1, [55,42,42,0,40,40,55][i]);
  }
  front.line(x, i===3 ? 174.3 : 204.7, x, 217.1, 3.35);
  front.dial(name,x,269,knobs,{skirtZero:true,lightOffset:[-7,-4.5,-2,0,2,4.5,7][i]});
  front.text(x,345.4,labels[i],16.8,[78,65,46,61,79,96,109][i]);
});

front.path('M1073 186H1379Q1392 186 1392 199V314Q1392 327 1379 327H1073Q1060 327 1060 314V199Q1060 186 1073 186Z',4.6,edge);
// The 80% fader throw meets these exact gauge lines. Stop the paint at
// each slot so the silk screen never crosses through the moving shoe.
const slots = [1092,1159,1226,1293,1360];
for (const k of [-.4,0,.4]) {
  const y=255+k*124;
  for(let i=0;i<=5;i++)
    front.line(i===0?1069:slots[i-1]+6.84,y,i===5?1383:slots[i]-6.84,y,k===0?2.54:1.75,ivory);
}
[80,240,750,2200,6600].forEach((hz,i) => {
  front.control('Band'+hz+'Hz','slider',slots[i],255,49.5,124,{fader:'mark-fader'});
  front.text(slots[i],345,String(hz),16.7,[21,31,31,40,40][i]);
});
// Only two electrical contacts are available in this package.
front.control('Eq','lever',1447,265,54,86,{lever:'mark-toggle',singlePress:true,flip:true,hintOnFocus:true});
front.text(1447,207,'EQ OUT',16,61);
front.text(1447,317,'EQ IN',16,43);
front.control(POWER,'lever',1533,265,59,90,{lever:'mark-power',singlePress:true,hintOnFocus:true});
front.text(1533,207,'ON',16,25);
front.text(1533,317,'POWER',16,61);
front.lamp(1623,265.5,39.6,'blue',{},'diode');
front.text(1535,346,'MESA/Boogie  Ltd.',16,144,'mesa-brand');

rear.path('M369 1133H1148Q1159 1133 1159 1145V1314Q1159 1326 1148 1326H369Q357 1326 357 1314V1145Q357 1133 369 1133Z',3.3,edge);
rear.path('M512 1133V1312Q512 1326 526 1326M498 1326Q512 1326 512 1312',2.92,edge);
rear.text(435,rearY(193),'FUSE',16,43);
rear.text(435,rearY(211),'SLO-BLOW',14.2,82);
rear.text(435,rearY(340),'3A 100 WATT',14,98);
rear.text(607,rearY(199),'SPEAKER',16,74);
rear.text(943,rearY(195),'MESA/Boogie  Ltd.',22.3,194,'mesa-brand');
rear.text(943,rearY(213),'PATENT #4,211,893',10.6,103);
rear.text(943,rearY(226),'AND OTHERS WORLD WIDE',10.5,147);
rear.text(704,rearY(344),'HANDMADE IN U.S.A.',13.1,147);
for(const [i,name] of ['Presence','Reverb'].entries()) {
  const x=851+i*185;
  rear.line(x,rearY(218),x,rearY(234),3.12);
  rear.dial(name,x,rearY(280),dialStyle('skirted',94,276),{skirtZero:true,lightOffset:i?5:1.75});
  rear.text(x,rearY(345),name.toUpperCase(),16.8,i?70:92);
}
rear.path('M1586 1133H1669Q1678 1133 1678 1143V1316Q1678 1326 1669 1326H1586Q1576 1326 1576 1316V1143Q1576 1133 1586 1133Z',3.12,edge);
rear.control('Class','lever',1628,rearY(270),56,83,{lever:'mark-toggle',singlePress:true,hintOnFocus:true});
rear.text(1628,rearY(201),'SIMUL-',15.6,53);
rear.text(1628,rearY(219),'CLASS',15.6,50);
rear.text(1628,rearY(337),'CLASS A',15.7,69);
export default amp.design;
