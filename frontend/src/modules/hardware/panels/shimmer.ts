import { POWER, dialStyle, instrument } from '../design';

// Coordinates measured on the Iron Horizon Shimmer studio plate. Keys
// follow the actual two rows, independently of parameter storage order.
const shimmer=instrument('shimmer',1082,1453);
const p=shimmer.page('#f7ecd3');
p.text(540,128.5,'SHIMMER REVERB',81,682,'sh-name');
p.line(158,207.5,923,207.5,3.1);
const cap=dialStyle('shimmer-knob',176,276);
for(const [i,key] of ['Decay','Size','Shift','Modulation','ModRate','Mix'].entries()){
  const x=[226,541,856][i%3], y=i<3?350:687;
  p.dial(key,x,y,cap);
  p.text(x,y+154,key==='ModRate'?'MOD RATE':key.toUpperCase(),40,
    [114,75,97,222,175,59][i]);
}
p.text(540,948,'ToneCoil',62.8,249,'sh-brand');
p.line(163,956.5,352,956.5,3);
p.line(732,956.5,918,956.5,3);
p.text(118,1091,'OUT',30.5,58);
p.text(970,1091,'IN',30.5,28);
// The mode chip remains powered in bypass. Only the right status LED goes out.
p.lamp(315,1051,52,'violet',{Mode:1},'diode','green',true);
p.lamp(766,1051,52,'amber');
p.control('Mode','foot',315,1181,145,145,
  {foot:'shimmer-mode',legend:'Mode',states:['1','2']});
p.control(POWER,'foot',766,1181,145,145,{foot:'shimmer-bypass'});
p.text(315,1285,'MODE',40.75,100);
p.text(766,1285,'BYPASS',40.75,132);
export default shimmer.design;
