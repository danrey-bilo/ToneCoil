import { dialStyle, instrument } from '../design';

// Front photograph of the orange DS-1 scaled to 1080 × 1856. The centre
// of the top insert, rather than the skirt footprint, is the shaft origin.
const box=instrument('ds-1',1080,1856);
const p=box.page('#241f23');
const outside=dialStyle('compact-grip',270,300);
p.dial('Tone',312,212,outside);
p.dial('Level',540,402,dialStyle('compact-level',196,300));
p.dial('Dist',768,212,outside);
p.lamp(540,131,49,'red');
p.text(540,68,'CHECK',36,131,'compact');
p.text(312,470,'TONE',56.5,162,'compact');
p.text(540,276,'LEVEL',45,151,'compact');
p.text(768,470,'DIST',56.5,136,'compact');

// Six fixed printed dots. The index line belongs to the rotating moulding.
for(const [x,y] of [[312,94],[230,400],[394,400],[768,94],[686,400],[850,400]])
  p.path('M'+(x-12.8)+' '+y+'a12.8 12.8 0 1 1 25.6 0a12.8 12.8 0 1 1 -25.6 0Z',.64,'#282125','#282125');

p.tread();
p.text(338,690,'OUTPUT',61,248,'compact');
p.text(784,690,'INPUT',61,180,'compact');
for(const x of [126,892]){
  p.path('M'+(x+62)+' 690h-62m25 -25l-25 25 25 25',15);
}
export const ds1=box.design;
