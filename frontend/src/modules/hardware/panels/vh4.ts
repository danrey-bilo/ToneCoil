import { CHARCOAL, POWER, dialStyle, instrument } from '../design';

const amp=instrument('vh4',1600,760,'_Diezel');
const p=amp.page(CHARCOAL);
p.data.focusSpan=[108,106];
p.metal('jack',223,480,37);
p.metal('jack',172,516,37);
p.text(192,479,'In',15,15,'oblique');
p.text(128,517,'Thru',15,40,'oblique');
// The five rows follow the axis of the original diagonal control bank.
// The black bands are screen printed. There are no extra tick marks.
const pot=dialStyle('vh-dial',41.5,270);
const pitch=181;
for (const [j,key] of ['Gain','Volume','Treble','Mid','Bass'].entries()){
  const x=402-j*51, y=483+j*36;
  p.path('M'+(x-10)+' '+(y+10)+'l16 -20h'+(3*pitch)+'l-8 20Z',0,'none','#202024');
  for(let n=0;n<4;n++){
    p.dial('Ch'+(n+1)+key,x+pitch*n,y,pot);
    if(n<3)p.text(x+pitch*(n+.5),y,key==='Mid'?'Middle':key,15.2,undefined,'oblique','#fbfaf6');
  }
}
for(let n=0;n<4;n++){
  const x=352+n*pitch;
  p.control('Ch'+(n+1)+'Bright','lever',x,449,31,42,{lever:'v3-toggle',hintOnFocus:true});
  p.text(x+38,445,'Bright',14.2,41,'vh-script');
  p.text(x+100,426,'CH '+(n+1),14,33,'oblique');
  p.control('ChannelSwitch','channel',x+100,450,27,27,{option:n,face:'glass',accent:'red'});
}
for(const [i,name] of ['Volume','Presence','Deep'].entries()){
  const x=1252-i*106,y=483+i*72;
  p.path('M'+(x-150)+' '+(y+10)+'l31 -20h123l-7 20Z',0,'none','#202024');
  p.text(x-71,y,name,15.2,undefined,'oblique','#faf9f6');
  p.dial(name,x,y,pot);
}
p.control(POWER,'rocker',1410,484,57,46,{rocker:'v3-power',hintOnFocus:true,
  legend:'POWER',states:['OFF','ON']});
p.text(1410,444,'ON',16,26,'oblique');
p.text(1410,524,'POWER',15,67,'oblique');
export default amp.design;
