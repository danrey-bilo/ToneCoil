import { instrument,POWER } from '../design';
const art=instrument('silencer',1000,1580);
const p=art.page('#eff4fa');
for(const [key,visual,x,y] of [
  ['Release','ehx-release',284,228],
  ['ThresholdDB','ehx-thresh',722,228],
  ['Depth','ehx-depth',504,454]
] as const)p.control(key,'dial',x,y,232,232,{visual,flip:key==='Depth',arc:280,cancelOnEscape:true});
p.control(POWER,'foot',502,1087,186,202,{visual:'ehx-switch',singlePress:true,touchRelease:true});
p.lamp(500,682,42,'green');
export default art.design;
