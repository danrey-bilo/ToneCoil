import { POWER, dialStyle, instrument } from '../design';

// Wide black two-switch enclosure with the ivory bar knobs. Coordinates
// are referenced to the top of the case, including the three rear jacks.
const octave=instrument('ultimate-octave',1920,1080);
const p=octave.page('#f6d14a');
const profile=dialStyle('octave-bar',239,270);
for (const [i,key] of ['Level','Tone','Dist'].entries()) {
  const x=[215,833,1463][i];
  const legend=['Volume','Tone','Fuzz'][i];
  p.dial(key,x,253,profile,{legend});
  p.text(x,436,legend,63,[179,118,116][i]);
}
p.text(1713,599,'Fat/Bright',57,209);
p.control('Fat','lever',1713,508,162,112,{
  horizontal:true,flip:true,lever:'octave-voice',legend:'Fat/Bright',states:['Bright','Fat']
});
p.lamp(161,868,109,'amber');
p.lamp(1748,868,109,'red',{OctaveUp:1});
p.control(POWER,'foot',406,868,232,232,{foot:'octave-bypass'});
p.control('OctaveUp','foot',1506,868,232,232,{foot:'octave-up',legend:'Octave-Up'});
p.text(161,972,'On/Off',54,149);
p.text(1748,972,'Octave-Up',54,204);
p.text(1135,956,'USA',78,118);
export default octave.design;
