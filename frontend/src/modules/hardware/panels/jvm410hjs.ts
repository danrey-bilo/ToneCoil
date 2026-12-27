import { POWER, dialStyle, instrument } from '../design';

// The head is 750 by 310 mm. Match the eleven scale marks and the
// stagger of the short keys between rows. The audio package has seven
// momentary switches and one power rocker. There is no second rocker.
const jvm=instrument('jvm410hjs',1600,662,'_MarshallJVMSatriani');
const p=jvm.page('#21180f');
const upper=436.9, lower=525.2;
const mid=(upper+lower)/2+3.46;
p.control(POWER,'rocker',169,mid,53,67,{red:true,flip:true,plain:true,rocker:'jvm-power'});
p.text(169,443,'0',10.8,5.6);
p.text(169,526,'I',11.4,2.4);
p.text(169,538.7,'POWER',13.7,43.2);
p.text(1435,516,'INPUT',12.15,32);
p.rule(505,406.2,110,'MASTER',12.25,44);
p.rule(631,406.2,122,'GATE THRESHOLD',11.85,87);

const d=dialStyle('crown',39.25,300,{radius:20.43,steps:10,length:3.37});
const widths:Record<string,number>={
  '2':6.2,'1':6.2,RESONANCE:55.2,PRESENCE:49,
  CLEAN:31.5,CRUNCH:40.6,OD1:19,OD2:19,
  VOLUME:39.2,BASS:24.6,MIDDLE:34.73,TREBLE:33.92,GAIN:23.8
};
function knob(key: string,x: number,y: number,label: string) {
  // A wide source reflected in 28 turned caps moves gradually across
  // the head. This offset changes the lighting lookup only.
  const lightOffset=(x-881)*.016+(y===upper?-1.35:1.35);
  p.dial(key,x,y,d,{lightOffset});
  p.text(x-14.4,y+25.75,'0',8.15,4.5);
  p.text(x+14.4,y+25.75,'10',8.15,8.74);
  p.text(x,y+34.06,label,11.45,widths[label]);
}
knob('Master2_Volume',475,upper,'2');
knob('Master1_Volume',535,upper,'1');
knob('Master1_Reso',475,lower,'RESONANCE');
knob('Master1_Presence',535,lower,'PRESENCE');
knob('OD1_Gate',601,upper,'OD1');
knob('OD2_Gate',601,lower,'OD2');
knob('Clean_Gate',661,upper,'CLEAN');
knob('Crunch_Gate',661,lower,'CRUNCH');

function button(key:string,x:number,caption:string,width:number){
  p.control(key,'push',x,mid,29.8,15.91,{accent:'red'});
  p.text(x,mid+14.1,caption,9.43,width);
}
button('Clean_MasterType',505,'MASTER 2',36.42);
button('Clean_Green_GateOn',631,'ENABLE',30.7);
button('OD1_MidShift',868,'MID-SHIFT',40.25);

for (const [option,channel] of ['Clean','Crunch','OD1','OD2'].entries()) {
  const x = option<2 ? 1077 : 718;
  const y = option%2===0 ? upper : lower;
  const name=channel.toUpperCase();
  p.rule(x+120,y===upper ? 406.2 : 569.4,282,name,12.25,widths[name]);
  for (const [i,band] of ['Volume','Bass','Middle','Treble','Gain'].entries())
    knob(channel+'_'+band,x+60*i,y,band.toUpperCase());
  if (!option) p.text(x,y+44.5,'Orange & Red',8.76,47);
  p.control('Mode','channel',x+291,y,30.5,16.3,{option});
  p.text(x+291,y+16.9,name,10.4,widths[name]*.87);
  p.text(x+291,y+27.7,'MODE',10.4,25.9);
}
export default jvm.design;
