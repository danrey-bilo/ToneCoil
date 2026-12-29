import { instrument,POWER } from '../design';

const art=instrument('tonecoil-pitch-shifter',1000,1620);
const p=art.page('#191111');
for(const [key,visual,x,y] of [
 ['Coarse','ps-coarse',310,234],['Fine','ps-fine',694,234],['Level','ps-level',502,625]
] as const)p.control(key,'dial',x,y,350,350,{visual,arc:270,cancelOnEscape:true});
p.control(POWER,'foot',502,1326,186,202,{visual:'ps-switch',singlePress:true,touchRelease:true});
p.lamp(502,1112,49,'red');
export default art.design;
