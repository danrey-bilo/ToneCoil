import { instrument,POWER } from '../design';
const art=instrument('mxr-m108',1440,1128);
const p=art.page('#f3f1e8');
export const slots=[107,247,357,467,577,687,827,937,1047,1157,1267];
const keys=['Level','Band31','Band62','Band125','Band250','Band500','Band1000','Band2000','Band4000','Band8000','Band16000'];
keys.forEach((key,i)=>p.control(key,'slider',slots[i],532,96,445,{visual:'mxr-'+i,cancelOnEscape:true,followTrack:true}));
p.control(POWER,'foot',720,857.5,144,157,{visual:'m108-switch',singlePress:true,touchRelease:true});
// Centred under the POWER label. The lens sits just above its projected bezel.
p.lamp(720,153,50,'red');
export default art.design;
