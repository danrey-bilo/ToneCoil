import { instrument } from '../design';

// Japanese HM-2 (1985). Positions measured at the inlay, 217 above datum.
// The archive order is Level, Dist, ColorL, ColorH.
const box=instrument('boss-hm2',1080,1856);
const orange='#ff9f3c';
const p=box.page(orange);
for(const [i,x] of [214,431,649,866].entries()){
  p.control(['Level','ColorL','ColorH','Dist'][i],'dial',x,217,168,168,
    {arc:300,visual:'hm2-knob',cancelOnEscape:true});
  for(const d of [-54,54])p.path('M'+(x+d-11.9)+' 415a11.9 11.9 0 1 1 23.8 0a11.9 11.9 0 1 1 -23.8 0Z',.6,orange,orange);
}
p.lamp(540,127,49,'red');
p.text(540,71,'CHECK',39,138,'compact');
p.text(214,478,'LEVEL',62,194,'compact');
p.text(373,471,'L',39,22,'compact');
p.text(540,471,'COLOR MIX',39,226,'compact');
p.text(707,471,'H',39,27,'compact');
p.path('M375 496V505H705V496',9);
p.text(866,478,'DIST.',62,158,'compact');
p.tread();
p.data.controls[p.data.controls.length-1].filmedTread=true;
p.text(338,690,'OUTPUT',63,247,'compact');
p.text(773,690,'INPUT',63,179,'compact');
for(const x of [126,892]){
  p.path('M'+(x+62)+' 690h-62m26 -26l-26 26 26 26',17);
}
export default box.design;
