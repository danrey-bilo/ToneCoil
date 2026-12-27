import { POWER, dialStyle, instrument } from '../design';

// Blue 333, NORMAL face. The graphics follow the 0–9 silk screen, and
// the shaft retains the exact 292 degree stop-to-stop motion of the package.
const amp=instrument('jca100h',1600,640,'_JCA100');
const p=amp.page('#eeeae0');
p.data.focusSpan=[120,165];
p.text(197,446,'INPUT',13.5,43,'heavy');
p.metal('jack',197,486,47);
p.text(197,524,'JET CITY 100',16.7,156,'heavy');
p.text(197,544,'DESIGN BY',10.7,66,'heavy');
p.text(197,560,'soldano',18.7,103,'heavy');
const pitch=109, first=338;
for(const [i,name] of [[0,'PREAMP'],[5,'MASTER']] as const){
  const x=first+pitch*i+pitch/2;
  p.path('M'+(x-pitch/2)+' 443v-5q0-4 4-4h16M'+(x+pitch/2)+' 443v-5q0-4-4-4h-16',1.45);
  p.text(x,434,name,13,58,'heavy');
}
const pot=dialStyle('jet',65,292,{radius:38.4,steps:9,size:12.9,length:0,bold:true});
const labels=['NORMAL','OVERDRIVE','BASS','MIDDLE','TREBLE','NORMAL','OVERDRIVE','PRESENCE'];
const widths=[63,85,41,57,56,63,85,78];
['PreNormal','PreOverdrive','Bass','Middle','Treble','MasterNormal','MasterOverdrive','Presence']
  .forEach((key,i)=>{
    const x=first+pitch*i;
    p.dial(key,x,498,pot,{lightOffset:-4.2+i*1.25});
    p.text(x,558,labels[i],14.7,widths[i],'heavy');
  });
// The existing channel selector occupies the left position. The original
// standby circuit has no corresponding parameter in the ToneCoil package.
p.control('OverdriveNormal','lever',1263,498,55,77,{lever:'jet-input',flip:true,states:['NORMAL','OVERDRIVE'],hintOnFocus:true});
p.control(POWER,'lever',1347,498,55,77,{lever:'jet-toggle',legend:'POWER',states:['OFF','ON'],hintOnFocus:true});
p.lamp(1429,498,46,'blue',{},'pilot');
p.text(1263,447,'NORMAL',13.4,57,'heavy');
p.text(1263,551,'OVERDRIVE',13.4,77,'heavy');
p.text(1347,447,'POWER',13.4,49,'heavy');
p.text(1347,551,'OFF',13.4,28,'heavy');
export default amp.design;
