import { instrument,POWER } from '../design';
const art=instrument('mxr-micro-amp',1000,1700);
const p=art.page('#30261b');
p.control('Gain','dial',500,309,404,404,{visual:'m133-control',arc:280,cancelOnEscape:true});
p.control(POWER,'foot',500,1148.5,192,209,{visual:'m133-switch',singlePress:true,touchRelease:true});
p.lamp(500,952.6,72,'red');
export default art.design;
