import { POWER, dialStyle, instrument } from '../design';

// The factory model exposes Channel 2 only. The input pair is part of the
// printed hardware view, the actual connection lives on the routing board.
const amp=instrument('jazz-combo',1600,244,'_Roland120');
const p=amp.page('#f3f5f4');
p.data.focusSpan=[120,118];
p.rule(650,96,1162,'CHANNEL-2',13,82);
p.metal('jack',111,139,32);
p.metal('jack',111,196,32);
p.text(111,114,'HIGH',11,33);
p.text(111,171,'LOW',11,29);
p.text(196,117,'BRI',13,24);
p.control('Bright','rocker',196,166,25,36,{rocker:'v3-power',plain:true,hintOnFocus:true});
for(const [y,label] of [[137,'ON'],[199,'OFF']] as const){
  p.line(170,y,181,y,2.4);
  p.text(198,y,label,11.5);
}
const ink='#ebeff1';
const knobs=['Volume','Treble','Mid','Bass','Distortion','Reverb','Speed','Depth'];
const widths=[61,54,54,37,85,58,48,48];
for(const [i,key] of knobs.entries()){
  const x=i<6?284+111*i:959+113*(i-6),y=173;
  p.line(x-(i>=6?56.5:55.5),116,x-(i>=6?56.5:55.5),206,1.55,ink);
  p.text(x,115,key==='Mid'?'MIDDLE':key.toUpperCase(),13.8,widths[i],'jz-label');
  const profile=dialStyle('jc-dial',65,270,{radius:38,steps:10,arcOnly:true,
      length:1.75,size:11.2,ends:[i===4?'':'0','10']});
  p.dial(key,x,y,profile,{lightOffset:(i-4)*.85});
  if(i===4)p.text(x-39,205,'OFF',10.8,20);
  p.text(x,127,'5',11,7);
  for(let n=0;n<=10;n++){
    const a=(n-5)*27*Math.PI/180;
    const r=n===5?32.8:33.9;
    p.line(x+r*Math.sin(a),y-r*Math.cos(a),x+37.8*Math.sin(a),y-37.8*Math.cos(a),n===5?1.95:1.55,ink);
  }
}
p.line(1128.5,116,1128.5,206,1.6);
p.dial('VibChr',1196,173,dialStyle('jc-dial',62,104),{flip:true});
p.text(1196,117,'OFF',12,26);
p.text(1154,130,'VIB',11,19);
p.text(1236,130,'CHORUS',11,45);
for(const a of [-52,0,52]){
  const dir=a*Math.PI/180;
  p.line(1196+Math.sin(dir)*35,173-Math.cos(dir)*35,1196+Math.sin(dir)*43,173-Math.cos(dir)*43,2);
}
p.text(1408,123,'JAZZ CHORUS-120',32,207,'jz-title');
p.lamp(1399,180,24,'red',{},'pilot');
p.control(POWER,'lever',1481,185.6,39,48,{lever:'v3-toggle',legend:'POWER',states:['OFF','ON'],hintOnFocus:true});
p.text(1481,156,'POWER',12,48,'jz-label');
export default amp.design;
