import { instrument,POWER } from '../design';
const art=instrument('dunlop-gcb95',1100,2730);
const p=art.page();
p.control('Wah','slider',550,1350,658,1598,{visual:'gcb95-wah',cancelOnEscape:true,relativeSlide:true});
p.control('Mode','push',550,2640,836,132,{visual:'gcb95-mode',singlePress:true});
p.control(POWER,'foot',550,330,718,442,{visual:'gcb95-toe',singlePress:true,touchRelease:true});
export default art.design;
