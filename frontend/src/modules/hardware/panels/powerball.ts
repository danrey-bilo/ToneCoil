import { CHARCOAL, POWER, dialStyle, instrument } from '../design';

const amp=instrument('powerball',1600,636,'_GermanGain');
const p=amp.page(CHARCOAL);
p.data.focusSpan=[116,152];
// E645 first series. Centre the single software master below Presence and
// Depth Punch. No second volume or disconnected standby control.
p.text(144,391,'Tube',14,34,'serif');
p.text(144,432,'Amp',14,33,'serif');
p.metal('jack',144,491,42);
p.text(144,532,'Input',16,undefined,'serif');
const heads=['Ch1Gain','Ch1Bass','Ch1Middle','Ch1TrebleClean','Ch1TrebleCrunch','Ch1CleanVolume',
  'Ch1CrunchVolume','Presence','DepthPunch'];
const rear=['Ch2Gain','Ch2Bass','Ch2MidOpen','Ch2MidFocused','Ch2Treble','Ch2LoLedVolume','Ch2HiLedVolume','Master'];
const names=[['Ch I Gain','Bass','Middle','Treble Clean','Treble Crunch','Clean Volume',
  'Crunch Volume','Presence','Depth Punch'],['Ch II Gain','Bass','Mid-open','Mid-focused','Treble',
  'Lo Lead Vol.','Hi Lead Vol.','Master']];
const pot=dialStyle('power-spear',45,292,{radius:39.7,steps:10,length:4.15});
[heads,rear].forEach((bank,j)=>{
  bank.forEach((key,i)=>{
    const x=(j===1&&i===7) ? 1193 : [235,422,516,610,705,802,900,1144,1242][i], y=393+105*j;
    p.dial(key,x,y,pot);
    const label=names[j][i];
    p.text(x,y-55,label,14.5,Math.min(81,label.length*7.12),'serif');
    if(i===5||i===6) p.lamp(x+39,y-34,12.7,j===1?'red':i===5?'green':'amber',{[p.id('Channel')]:j,[p.id('LoHiGain')]:i-5});
  });
});
['Bright','Bottom','LoLeadBottom','HiLeadBottom'].forEach((key,i)=>{
  const x=i%2 ? 351:303,y=i>=2 ? 498:393;
  p.control(key,'push',x,y,23,23,{face:'power-key',hintOnFocus:true});
  p.text(x,y-26,['Bright','Bottom','Lo Lead','Hi Lead'][i],12.5,i<2?37:40,'serif');
  if (i>=2) p.text(x,y+26,'Bottom',12.5,38,'serif');
});
// The four Power Tube Monitor fault windows have no control or warning
// source in the module. They are never used as extra channel indicators.
for(let i=0;i<4;i++){
  const x=975+31*i;
  p.text(x,367,'V'+(i+1),12.8,undefined,'serif');
  p.lamp(x,393,13,'red',{'@fault':1});
}
p.rule(1021.5,340,122,'P.T.M.',12.3,36);
for (const [i,key] of ['OpenFocused','Channel','LoHiGain'].entries()) {
  const x=974+i*47.5;
  p.control(key,'push',x,498,23,23,{face:'power-key',hintOnFocus:true});
  p.text(x,472,['Open','Ch I','Gain Lo'][i],12.5,i===2?40:undefined,'serif');
  p.text(x,524,['Focused','Ch II','Gain Hi'][i],12.5,i===0?41:i===2?38:undefined,'serif');
}
p.text(1335,403,'ENGL',14.5,40,'heavy');
p.text(1335,422,'6L6GC',11.4,36,'serif');
p.text(1335,436,'powered',11.4,39,'pb-italic');
p.text(1435,360,'Powerball',23,122,'heavy');
p.control(POWER,'rocker',1435,445,62,81,{red:true,plain:true,rocker:'power-amber',
  hintOnFocus:true,legend:'POWER',states:['OFF','ON']});
p.text(1435,508,'Power',17,undefined,'serif');
export default amp.design;
