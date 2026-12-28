import { POWER, dialStyle, instrument } from '../design';

// Mark V 90 W, medium head. The three recessed strips have identical
// mounting points, but the contacts and legends differ between channels.
const amp = instrument('mark-v', 2048, 2048, '_MesaMarkV');
const iv = '#f2e8ce';
const front = amp.page(iv, [0, 0, 2048, 1024]);
const rear = amp.page(iv, [0, 1024, 2048, 1024]);
const knob = dialStyle('mv-dial', 72, 270);
const mini = {lever:'mark-toggle', singlePress:true, hintOnFocus:true} as const;
const power = {...mini, lever:'mark-power'} as const;
const channelModes = [
  {mode:'CleanFatTweed', top:'CLEAN', mid:'FAT', base:'TWEED', trim:'Bold', light:'green'},
  {mode:'EdgeCrunchMark1', top:'EDGE', mid:'CRUNCH', base:'MARK I', trim:'Thick', light:'amber'},
  {mode:'MK2MK4Extreme', top:'MK IIC+', mid:'MKIV', base:'XTREME', trim:'Bright', light:'red'}
] as const;

front.text(168,274,'INPUT',15.7,51);
const labels = ['Gain','Master','Presence','Treble','Mid','Bass'];
for (const [i,bank] of channelModes.entries()) {
  const offset = 327*i;
  const shaft = offset + 257;
  const prefix = 'Ch'+(i+1)+'_';
  const stack = (value:string,y:number) => {
    const n = value.length;
    const step = Math.min(11.9,51/n);
    Array.from(value).forEach((ch,j)=> {
      if(ch!==' ') front.text(223.8+offset,y+step*(j-(n-1)*.5),ch,step*1.04,ch==='I'?3.4:8.6);
    });
  };
  front.control(prefix+bank.mode,'lever',shaft,260,36,49,{...mini,flip:true});
  front.text(shaft,229.9,bank.top,14.4,[49,40,52][i]);
  stack(bank.mid,260);
  front.text(shaft,289.2,bank.base,14.3,[51,51,58][i]);
  front.control(prefix+'EqOnOff','lever',shaft,335,36,49,mini);
  front.text(shaft,307,'EQ ON',14.2,47);
  front.text(shaft,363,'OFF',14.2,30);
  front.control(prefix+'Watt','lever',shaft,411,36,49,{...mini,flip:true});
  front.text(shaft,381.4,'90 W',14.1,38);
  stack('45W',411);
  front.text(shaft,440.2,'10 W',14.1,38);

  for (const [j,key] of labels.entries()) {
    const x=offset+318+(j%3)*88;
    front.dial(prefix+key,x,j<3?261:411,knob,{lightOffset:(x-1024)*.009});
    front.text(x,j<3?309:361,key.toUpperCase(),15.6,[38,61,68,58,29,44][j]);
  }
  front.control(prefix+'Normal'+bank.trim,'lever',offset+365,335,46,34,
    {horizontal:true,singlePress:true,hintOnFocus:true});
  front.text(offset+313,335,'NORM',13.5,40);
  front.text(offset+416,335,bank.trim.toUpperCase(),13.5,[38,42,49][i]);
  front.text(offset+463,335,'CH',13.8,20);
  front.choiceLamp(offset+487,335,19,bank.light,'Channel',i,[offset+445,317,80,36]);
  front.text(offset+507,335,String(i+1),14.2,8);

  const y=255+i*80;
  front.control('SlidersPreset'+(i+1),'lever',1235,y,36,48,{...mini,flip:true});
  front.text(1235,y-29,'SLIDERS',14.1,60);
  front.text(1235,y+29,'PRESET',14.1,56);
  front.dial('PresetDepth'+(i+1),1663,247+i*88,dialStyle('mv-dial',49,270),{lightOffset:5});
  if (i<2) {
    front.text(1663,284+i*88,'PRESET',13.8,54);
    front.text(1663,298+i*88,'DEPTH',13.8,47);
  }
}

// The slider shoes use 80% of the rail length. Break each gauge at the
// machined opening, including at the detent in the middle.
const slots = [1308,1376,1444,1512,1580];
front.path('M1282 233H1597Q1611 233 1611 247V414Q1611 426 1597 426H1289Q1276 426 1276 414V247Q1276 233 1289 233Z',3.3);
for(const k of [-.4,0,.4]) {
  const y=329+k*176;
  for(let n=0;n<=slots.length;n++)
    front.line(n===0?1284:slots[n-1]+7.1,y,n===5?1604:slots[n]-7.1,y,k===0?2.8:2);
}
[80,240,750,2200,6600].forEach((hz,i)=>{
  front.control('Eq'+hz+'Hz','slider',slots[i],329,56,176,{fader:'mark-fader'});
  front.text(slots[i],444,i===0?'80Hz':String(hz),15.1,[36,27,27,38,38][i]);
});
front.dial('Output',1761,273,knob,{lightOffset:6.5});
front.text(1761,322,'OUTPUT',15.5,65);
front.dial('Solo',1761,401,knob,{lightOffset:6.5});
front.text(1761,353,'SOLO',15.5,45);
front.control(POWER,'lever',1861,278,56,75,power);
front.text(1861,230,'ON',14.8,25);
front.text(1861,324,'OFF',14.8,31);
front.lamp(1817,230,18.3,'blue');
front.control('FullTweed','lever',1861,391,56,75,{...power,flip:true});
front.text(1861,344,'FULL',14.8,39);
front.text(1861,439,'VARIAC',14.8,58);

// The lower elevation keeps the matching channel numbers in the physical
// order of the reverb controls, from right to left when viewed from behind.
const back = (y:number) => 1024+y;
const print = (x:number,y:number,text:string,size:number,width:number,style?:string) =>
  rear.text(x,back(y),text,size,width,style);
const line = (x:number,y:number,u:number,v:number,w=2) => rear.line(x,back(y),u,back(v),w);
for (const x of [711,1298]) line(x,286,x,435,2.4);
print(275,301,'FUSE',16,40);
print(275,407,'SLO-BLO',12.4,58);
print(275,424,'4 A',13,23);
print(182,318,'WARNING',12.4,61);
print(182,337,'DO NOT OPEN',10.8,73);
print(182,351,'REFER SERVICE TO',10.8,92);
print(182,365,'QUALIFIED',10.8,55);
print(182,379,'PERSONNEL',10.8,61);

rear.dial('Channel',416,back(354),dialStyle('mv-selector',74,118),{hintOnFocus:true});
for (const [i,a] of [-59,0,59].entries()) {
  const radians = a*Math.PI/180;
  const ux=Math.sin(radians), uy=-Math.cos(radians);
  line(416+ux*40,354+uy*40,416+ux*46,354+uy*46,2.5);
  print(416+ux*73,354+uy*(i===1?60:74),'CH '+(i+1),15.5,36);
}
print(416,414,'CHANNEL',15.7,75);
print(416,431,'SELECT',15.7,59);
rear.dial('SendKnob',595,back(351),knob,{lightOffset:-4});
for (const x of [1,-1]) {
  rear.path('M'+(595+x*13)+' '+back(297)+'Q'+(595+x*39)+' '+back(304)+' '+(595+x*49)+' '+back(328),2.6);
  rear.path('M'+(595+x*51)+' '+back(331)+'l'+(-x*10)+' -7 '+(x*8)+' -4Z',1.2,iv,iv);
  print(595+x*59,340,x>0?'+':'−',22,15);
}
print(595,411,'SEND',15.5,42);
print(595,428,'LEVEL',15.5,51);
for (const [i,ch] of [3,2,1].entries()) {
  const x = 820+190*i;
  const prefix='Ch'+ch+'_';
  rear.dial(prefix+'Reverb',x,back(314),dialStyle('mv-dial',61,270),{lightOffset:(i-1)*2.8});
  print(x,356,'REVERB  CH '+ch,14.9,101);
  rear.control(prefix+(ch===3?'PentodeTriode':'DiodeTube'),'lever',x,back(404),37,48,{...mini,flip:true});
  print(x,375,ch===3?'PENTODE':'DIODE',14.5,ch===3?70:48);
  print(x,433,ch===3?'TRIODE':'TUBE',14.5,ch===3?56:42);
}
line(1032,404,1054,404);line(1156,404,1178,404);
rear.path('M1054 '+back(392)+'h102v24h-102Z',1.9);
print(1105,404,'45 W ONLY',14,84);
rear.control('SoloOn','lever',1378,back(400),42,53,mini);
print(1378,366,'SOLO',15.5,44);
print(1378,434,'OFF',15.5,31);
rear.control('EL34_6L6','lever',1631,back(400),42,53,{...mini,flip:true});
print(1631,366,'EL34',15.5,39);
print(1631,434,'6L6',15.5,28);
print(1504,308,'MARK FIVE™',24,153,'mv-model');
print(1504,345,'MESA/Boogie',35,191,'mv-model');
line(1410,361,1596,361,1.9);
rear.path('M1742 '+back(308)+'l-17 32h34Z',2.4);
print(1742,330,'!',20,5);
for (const [i,t] of ['BIAS SWITCH','MUST MATCH','TUBES IN USE'].entries())
  print(1742,361+16*i,t,12.5,[84,85,87][i]);
print(1843,306,'SIMUL-CLASS',12.7,88);
print(1843,325,'POWER',12.7,47);
line(1811,339,1875,339,1.6);
for (const [i,t] of ['90 WATTS','45 WATTS','10 WATTS'].entries()) print(1843,356+18*i,t,12.9,65);
print(1024,242,'M E S A',29,136,'mv-logo');
print(1024,264,'ENGINEERING',13.4,107);
for (const sign of [-1,1]) {
  for (let i=0;i<5;i++) {
    const near=1024+sign*(80+1.5*i);
    const far=1024+sign*(162-[0,8,19,33,51][i]);
    line(near,232+i*6,far,232+i*6,3.8-i*.29);
  }
  print(1024+sign*223,240,sign<0?'ALL TUBE':'HAND BUILT',13.1,sign<0?68:74);
  print(1024+sign*223,257,sign<0?'AMPLIFIER':'PETALUMA, CA',13.1,sign<0?73:88);
}
export default amp.design;
