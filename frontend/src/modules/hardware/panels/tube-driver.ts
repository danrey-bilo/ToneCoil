import { POWER, dialStyle, instrument } from '../design';

const td=instrument('tube-driver',1080,1860);
const p=td.page('#171412');
// The drawing is three units to one at the reference size of 360 × 620.
// x and y always refer to the centre of the printed area / control.
const ink=(label:string,x:number,y:number,w:number,h:number,style='wide')=>
  p.text(x*3,y*3,label,h*3,w*3,style);

ink('OUT',92,68.3,30,7.2);
ink('IN',260,68.3,14,7.2);
p.path('M332 226L362 167L392 226Z M696 164H756L726 223Z',.3,undefined,'currentColor');
p.line(25,267,1055,267,13.2);
ink('POWER',94,106.8,66,8.7);
ink('DRIVE',267,106.8,51,8.7);
p.lamp(282,374,56,'green',{},'diode',undefined,true);
p.lamp(801,374,56,'red');
const rotary=dialStyle('driver-cap',188,300);
['Level','EqHi','EqLo','Drive'].forEach((key,i)=>{
  const x=[50,137,223,310][i];
  p.dial(key,x*3,510,rotary,{legend:['OUT LEVEL','HI','LO','TUBE DRIVE'][i]});
  ink(['OUT','HI','LO','TUBE'][i],x,232.2,[43,21,24,57][i],10.3);
});
ink('LEVEL',50,248.5,65,10);
ink('DRIVE',310,248.5,62,10);
ink('E.Q.',180,248.5,39.6,10);
p.path('M411 722V745.5H473M607 745.5H669V722',5.2);
p.line(25,796,1055,796,12.2);
ink('TUBE',180,302,265,47.6,'block');
ink('DRIVER',180,365,265,35.81,'block');
ink('®',329.5,372.5,18.3,18.3,'seal');
p.line(25,1191,1055,1191,11.35);
p.control(POWER,'foot',540,1290,191,191,{foot:'driver-foot'});
ink('REAL TUBE OVERDRIVE',180,466.7,266,10.64);
ink('®',322.7,469.5,8.9,8.9,'seal');
ink('Concept & Design :',105,501.5,173,12.62,'credit');
ink('B. K. Butler',278.4,495.5,139.4,19.86,'copperplate');
ink('CHANDLER INDUSTRIES, INC.',180,523,200,15.44,'heavy');
ink('SAN FRANCISCO',180,536.3,159,7.14,'city');
ink('MADE IN USA',182,557,157,10.94);
ink('©',288.5,553.7,19.55,19.55,'seal');
export default td.design;
