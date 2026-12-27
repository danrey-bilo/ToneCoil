import { POWER, dialStyle, instrument } from '../design';

// BRIDGE is the panel name. Keep the existing Bright keys for preset compatibility.
const amp=instrument('hiamp',1600,667,'_HiAmp');
const p=amp.page('#f4ebdc');
p.data.focusSpan=[121,153];
p.text(799,451,'CUSTOM HIWATT 100',18.9,431,'hi-title');
for(const [i,x] of [276,346].entries()){
  p.metal('jack',x,465,43.2);
  p.metal('jack',x,546,43.2);
  p.text(x,506,i?'BRIDGE':'NORMAL',9.4,i?57.5:67.5);
}
// Original DR103 wings have no painted arc or graduated skirt.
const grip=dialStyle('paddle',75,270);
const legends=['NORMAL','BRIDGE','BASS','TREBLE','MIDDLE','PRESENCE','MASTER'];
const widths=[67.6,58.4,43.2,62,60.9,87.6,67.1];
['NormalVolume','BrightVolume','Bass','Treble','Middle','Presence','Master'].forEach((key,i)=>{
  const x=448+i*102.9;
  p.dial(key,x,506,grip,{lightOffset:-4.6+i*1.52,legend:key==='BrightVolume'?'Bridge Volume':undefined});
  p.text(x,559,legends[i],9.65,widths[i]);
  if(i<2||i===6)p.text(x,573,'VOL',9.4,32.8);
});
p.lamp(1169,506,38.5,'red',{},'pilot');
p.control('Bright','lever',1244,506,55,78,{lever:'hi-input',legend:'INPUT',states:['NORMAL','BRIDGE'],hintOnFocus:true});
p.control(POWER,'lever',1323,506,55,78,{lever:'hi-toggle',legend:'MAINS',states:['OFF','ON'],flip:true,hintOnFocus:true});
p.text(1244,452,'BRIDGE',9.4,58);
p.text(1244,560,'NORMAL',9.4,64);
p.text(1323,452,'MAINS',9.4,55);
p.text(1323,560,'ON',9.5,23.5);
p.path('M1288 552V560H1306M1340 560H1358V552',1.45);
export default amp.design;
