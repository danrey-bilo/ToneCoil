import { POWER, dialStyle, instrument } from '../design';

// The Burn channel has seven original shaft bindings. Chassis width stays
// at 1,254 to meet both side rails. No cloth belongs to the head crop.
const amp=instrument('super-sonic',1254,310,'_Supersonic');
const p=amp.page('#edece5',[0,0,1254,235]);
p.plate([49.4,121.5,1155.2,112.3],'black',4.6,1.32,.61);
p.path('M56 126H1198Q1200 126 1200 129V226Q1200 229 1198 229H56Q54 229 54 226V129Q54 126 56 126Z',2.45);
p.metal('jack',100,174,37);
p.text(100,214,'INPUT',13.5,39.2);
const d=dialStyle('radio',44.3,269,{radius:28.2,steps:9,from:1,size:11.5,length:0});
const labels=['GAIN 1','GAIN 2','TREBLE','BASS','MIDDLE','VOLUME','REVERB'];
['Gain1','Gain2','Treble','Bass','Middle','Volume','Reverb'].forEach((key,i)=>{
  const x=i===6 ? 777 : 190+i*94.8;
  p.dial(key,x,171,d);
  p.text(x,214,labels[i],13.8,[45,45,48,34,51,55,53][i]);
});
p.line(719,127,719,228,3.8);
// Sloping Super-Sonic screen lettering is in SonicHead, independent of OS fonts.
p.text(981,217,'F E N D E R',8.9,32);
p.text(1020.5,217,'M U S I C A L',8.9,39);
p.text(1074,217,'I N S T R U M E N T S',8.9,61);
p.control(POWER,'lever',1119,182,41,61,{lever:'mark-power'});
p.text(1119,142,'POWER',12.9,48);
p.lamp(1169,178,40,'red',{},'jewel');
export default amp.design;
