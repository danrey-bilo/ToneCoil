import { dialStyle, instrument } from '../design';

// Silver screw, wide hyphen and two identical fluted knobs. These keys
// follow the left-to-right order of the shipping controls, including Drive.
const box=instrument('od-1',1080,1856);
const p=box.page('#241e1b');
const grip=dialStyle('compact-od',270,300);
p.dial('Level',311,198,grip);
p.dial('Drive',769,198,grip);
p.lamp(540,120,45,'red');
p.text(540,71,'CHECK',33,127,'od-label');
p.text(311,455,'LEVEL',58,189,'od-label');
p.text(769,455,'OVER DRIVE',58,355,'od-label');
for(const [x,y] of [[311,112],[235,391],[387,391],[769,112],[693,391],[845,391]])
  p.path('M'+(x-12.1)+' '+y+'a12.1 12.1 0 1 1 24.2 0a12.1 12.1 0 1 1 -24.2 0Z',.58,'#29211e','#29211e');

p.tread();
p.text(336,688,'OUTPUT',61,249,'od-label');
p.text(787,688,'INPUT',61,183,'od-label');
for(const x of [126,892]){
  p.path('M'+(x+62)+' 688h-62m25 -25l-25 25 25 25',14);
}
export const od1=box.design;
