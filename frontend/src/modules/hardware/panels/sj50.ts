import { POWER, dialStyle, instrument } from '../design';

const amp=instrument('sj50',1600,604,'_Peavey5150Satriani');
const p=amp.page('#141318');
p.data.focusSpan=[116,154];

// 13 actions, exactly as exposed by the signed 0.9.4 package. The silkscreen
// marks the two sockets. Neither is an input selector. There is no STANDBY.
p.text(140.5,425,'INPUTS',11.9,48,'heavy');
for (const [i,x] of [115,166].entries()) {
  p.text(x,500,i?'NORMAL':'HIGH',10.7,i?46:27,'heavy');
  p.text(x,513,'GAIN',10.7,27,'heavy');
}
p.text(210.5,433,'CHANNEL',10.25,44,'heavy');
p.control('Channel','push',210.5,452,46,43,{
  face:'pv-key',legend:'CHANNEL',states:['RHYTHM','LEAD'],hintOnFocus:true
});
for(const [i,name] of ['Bright','Crunch'].entries()){
  const y=451+33*i;
  p.control('Ch1_'+name,'push',379,y,45,33,{
    face:'pv-key',legend:name.toUpperCase(),states:['OFF','ON'],hintOnFocus:true
  });
  p.text(379,i?505:430,name.toUpperCase(),10.2,i?39:36,'heavy');
}
// Both latches use the same silk-screened legend. The pin and the filled
// rectangle make the two strokes recognisable, even with no mouse present.
for(const [i,y] of [459.5,476].entries()){
  const w=i?8.6:5.5;
  p.path('M392.5 '+y+'h7.5',1.25);
  p.path('M400 '+(y-3.1)+'h'+w+'v6.2h-'+w+'Z',1.16,undefined,'#141318');
  p.text(420,y,i?'OFF':'ON',8.5,i?14:11,'heavy');
}
for (const x of [241,433,557,850,949,1048]) p.line(x,420,x,517,1.35);
for (const [i,x] of [261,451].entries()) p.lamp(x,442,22.2,i?'red':'green',{[p.id('Channel')]:i},'slot');

p.rule(703.5,416.1,258,'EQUALIZATION',11.9,95);
p.rule(1145,416.1,175,'POWER AMP',11.9,77);
// 71 is the pickup area. The moulding spans 56.9 at the widest point.
// The three shared tone knobs change binding as CHANNEL is latched.
const knob=dialStyle('rail',71,280,{radius:33.69,steps:10,size:10.63,bold:false,length:0});
const axes=[313,507,606,704,802,900,999,1097,1195];
const labels=['PRE GAIN','PRE GAIN','LOW','MID','HIGH','POST GAIN','POST GAIN','RESONANCE','PRESENCE'];
const widths=[56,56,28,25,32,64,64,78,66];
['Ch1_PreGain','Ch2_PreGain','Ch1_Low','Ch1_Mid','Ch1_High','Ch1_PostGain','Ch2_PostGain','Resonance','Presence']
.forEach((key,i)=>{
  const x=axes[i];
  // The shoulder catches a slightly different part of the overhead strip
  // along the width of the panel. Keep that offset out of the knob angle.
  const legendByField = i<=6 ? {
    [p.id(key.replace('Ch2_', 'Ch1_'))]:'RHYTHM · '+labels[i],
    [p.id(key.replace('Ch1_', 'Ch2_'))]:'LEAD · '+labels[i]
  } : undefined;
  p.dial(key,x,468.8,knob,{lightOffset:(x-754)*.021,legend:labels[i],legendByField});
  p.text(x,514.4,labels[i],11.42,widths[i],'heavy');
  if ([0,1,5,6].includes(i)) {
    const rhythm=i===0||i===5;
    p.text(x,416,rhythm?'RHYTHM':'LEAD',11.2,rhythm?55:33,'heavy');
  }
});
for (const [i,x] of [1272,1321].entries()) {
  p.lamp(x,441,22.2,i?'red':'green',{},'slot');
  p.text(x,423,i?'POWER':'ACTIVE',10.13,i?37:39,'heavy');
}
p.text(1317,513,'PEAVEY ELECTRONICS CORP.',10.4,145,'heavy');
p.control(POWER,'rocker',1470,467,39,51,{
  plain:true,rocker:'pv-power',legend:'POWER',states:['OFF','ON'],hintOnFocus:true
});
p.text(1470,428,'ON',11.35,16,'heavy');
p.text(1470,502,'POWER',10.8,39,'heavy');
p.text(1470,516.5,'PATENT PENDING',9.65,79,'heavy');
export default amp.design;
