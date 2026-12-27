import { POWER, dialStyle, instrument } from '../design';

const amp=instrument('mark-iii',1448,720,'_MesaMKIIILead');
const front=amp.page('#ded4bf',[0,0,1448,312]);
const rear=amp.page('#e2d8c6',[0,416,1448,211]);

// Simul-Class short chassis. The blank space in the switch bank is left
// unoccupied: only the two actual toggles are wired by this module.
front.plate([113,134,1221,178],'graphite',10,1.8,.93);
front.path('M143 142H1301Q1322 142 1322 162V283Q1322 302 1303 302H144Q124 302 124 282V162Q124 142 143 142Z',3.76,'pinstripe');
front.metal('jack',160,215,44);
front.text(160,172,'INPUT',12.6,39);
const d=dialStyle('skirted',86,270);
const knobs=['Volume','Treble','Bass','Middle','Master','Drive','LeadMaster'];
const names=['VOLUME','TREBLE','BASS','MIDDLE','MASTER','LEAD DRIVE','LEAD MASTER'];
const modes=['VolumeBright','TrebleShift','BassShift','Rhythm2','Deep','Lead','Bright'];
const stamps=['BRIGHT','SHIFT','SHIFT','RHYTHM 2','DEEP','LEAD','BRIGHT'];
knobs.forEach((key,i)=>{
  const x=234+i*93;
  // Keep the 0.9.4 field bindings. A button can be clicked separately
  // from its neighbour even when the dial is at the top of its sweep.
  front.control(modes[i],'push',x,158,88,30,{face:'silver',accent:'amber'});
  const length=[44.8,36,36,53.8,33,32,44.8][i];
  front.text(x+12.7,157.8,stamps[i],12.2,length);
  front.line(x,168.3,x,180.8,2.65,'#ede3c7');
  front.dial(key,x,222,d);
  front.text(x,281,names[i],13.2,[54,50,33,49,50,73,82][i]);
});

front.plate([853,146,253,119],'brushed-black',15,2);
front.plate([859,150,241,111],'blued-steel',11,2,.82);
front.path('M867 149H1091Q1103 149 1103 162V248Q1103 262 1091 262H868Q856 262 856 248V162Q856 149 867 149Z',5.38,'pinstripe');
// The 80% fader throw in DialImage must meet all three physical marks.
const eqCenter=206, eqTrack=95;
for (const k of [-.4,0,.4]){
  const y=eqCenter+k*eqTrack;
  front.line(859,y,1100,y,k===0?2.4:1.75,'#dfd2b9');
}
for (const [i,freq] of [80,240,750,2200,6600].entries()){
  const x=883+48*i;
  front.control('Band'+freq+'Hz','slider',x,eqCenter,38,eqTrack,{fader:'mark-fader'});
  front.text(x,281,String(freq),12.8,[17,23,24,30,30][i]);
}
for (const [i,key] of ['Eq',POWER].entries()){
  const x=1146+i*92;
  front.control(key,'lever',x,211,46,70,{lever:i?'mark-power':'mark-toggle'});
  front.text(x,166,i?'ON':'EQ ON',12.6,i?21:44);
  front.text(x,254,i?'POWER':'EQ OFF',12.6,i?48:46);
}
front.text(1208,281,'MESA/BOOGIE MARK III',13.5,164,'slant');
front.lamp(1293,211,27,'blue',{},'diode');

// The steel shell in the 0.9.4 atlas is a vertically enlarged detail.
// Return the chassis, heat-sink fins and cable gland to the same scale.
// Front/back navigation belongs to the host. The repair uses an adjacent
// section of the satin rail and never covers a live control.
// Omit the lower tail of the plug that now lives on its own layer.
rear.data.shellStrip={shape:'M460 602H537V659H460Z',offset:-87};
rear.data.shellBounds=[0,153.52,1448,496.8];
rear.data.cleanRail={source:[142,573,81,27],target:[142,558.55,81,48.3],feather:2.45,exposure:.967};
rear.plate([392.5,430.5,577,174.8],'graphite',6,1.4,.74);
rear.plate([1314,430,106,175],'graphite',5,1.4,.74);
rear.path('M407 433H955Q966 433 966 444V593Q966 602 955 602H407Q396 602 396 593V444Q396 433 407 433Z',3.3,'pinstripe');
rear.path('M1324 434H1408Q1416 434 1416 442V592Q1416 601 1408 601H1324Q1317 601 1317 592V442Q1317 434 1324 434Z',2.45,'pinstripe');
rear.text(878,521,'SPEAKER',14.3,79);
rear.text(867,556,'MESA/BOOGIE MARK III',16.3,182,'slant');
rear.text(866,576,'PATENT #4,211,893',10,103);
rear.text(866,589,'AND OTHERS WORLD WIDE',10,123);
rear.text(521,589,'HANDMADE IN U.S.A.',12.5,138);
for (const [i,key] of ['Presence','Reverb'].entries()) {
  const x=502+i*122;
  rear.dial(key,x,498,dialStyle('skirted',76,270));
  rear.line(x,441,x,461,2.4);
  rear.text(x,553,key.toUpperCase(),14.8);
}
rear.control('Class','lever',1366,512,51,74,{lever:'mark-toggle'});
rear.text(1366,453,'SIMUL-CLASS',14.3,86);
rear.text(1366,577,'CLASS A',14,63);
export default amp.design;
