import { dialStyle, instrument } from '../design';

// The two small caps sit on the same shafts as their independent collars.
// In the original ordering the first outer ring is LOW, the second is FREQ.
const mt=instrument('metal-zone',1080,1856);
const p=mt.page('#f18232');
const white='#edeef0';
const level=dialStyle('compact-mt',186,300);
const dist=dialStyle('compact-dist',186,300);
const ring=dialStyle('band',173,300);
const core=dialStyle('inner',106,300);
const legend=(x:number,y:number,text:string,size:number,width:number)=>
  p.text(x,y,text,size,width,'compact',white);

p.lamp(540,128,48,'red');
legend(540,79,'CHECK',40,139);
legend(214,176,'LEVEL',36.5,124);
legend(540,176,'EQUALIZER',39,229);
legend(866,176,'DIST',36.5,92);
p.dial('Volume',214,288,level,{legend:'LEVEL'});
p.dial('Gain',866,288,dist,{legend:'DIST'});
for(const [i,x] of [431,649].entries()){
  p.dial(i?'Frequency':'Bass',x,288,ring,{concentric:'rim',legend:i?'MID FREQ':'LOW'});
  p.dial(i?'Mid':'Treble',x,288,core,{concentric:'center',legend:i?'MIDDLE':'HIGH'});
}
for(const [i,x] of [214,431,649,866].entries()){
  const ends = i===1 ? ['−15','+15'] : i===2 ? ['200','5k'] : ['MIN','MAX'];
  legend(x-41,447,ends[0],30.7,i===2?57:59);
  legend(x+41,447,ends[1],30.7,i===2?38:65);
  for(const dx of [-57,57]){
    p.path('M'+(x+dx-10.1)+' 414a10.1 10.1 0 1 1 20.2 0a10.1 10.1 0 1 1 -20.2 0Z',.58,white,white);
  }
}
// Pictograms use a filled dot to label the upper knob and a broken ring
// for the outer collar. White ink on both, the way it is silkscreened.
for(const [x,sign,tail] of [[327,1,55],[781,-1,32]]){
  p.path('M'+(x+17.2*sign)+' 475a18.7 18.7 0 1 '+(sign===1?0:1)+' 0 14',5.7,white);
  p.path('M'+(x-8.8)+' 482a8.8 8.8 0 1 1 17.6 0a8.8 8.8 0 1 1 -17.6 0Z',.66,white,white);
  p.path('M'+x+' 482h'+(sign*tail)+'M'+x+' 501v24h'+(sign*tail),4.4,white);
}
legend(434,482,'HIGH',34,88);
legend(434,525,'LOW',34,78);
legend(650,482,'MIDDLE',34,135);
legend(650,525,'MID FREQ',34,181);

p.tread();
p.text(338,687,'OUTPUT',61,248,'compact');
p.text(780,687,'INPUT',61,180,'compact');
for(const x of [126,892]){
  p.path('M'+(x+62)+' 687h-62m26 -26l-26 26 26 26',15.8);
}
export default mt.design;
