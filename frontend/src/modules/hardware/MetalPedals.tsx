import { M108Case, M108Fader } from './M108Case';
import { MicroAmpCase, MicroGain } from './MicroAmpCase';
import { CryBabyCase, CryPedal } from './CryBabyCase';
import { HMDial } from './HeavyMetalCase';
import { PitchCase, PitchDial, PitchSwitch } from './PitchCase';
import { SilencerCase } from './SilencerCase';
import { Plunger, Thumb, type ErrorAction, type SurfaceControl } from './BenchParts';
import './metal-pedals.css';
const cases:Record<string,(props:{fail:ErrorAction})=>React.JSX.Element>={
 'mxr-m108':M108Case,
 'mxr-micro-amp':MicroAmpCase,
 'dunlop-gcb95':CryBabyCase,
 'tonecoil-pitch-shifter':PitchCase,
 'silencer':SilencerCase
};
export const hasPedalCase=(slug:string)=>Object.prototype.hasOwnProperty.call(cases,slug);
export const isMetalPedal=(slug:string)=>slug==='boss-hm2'||hasPedalCase(slug);
export function PedalCase({slug,fail}:{slug:string;fail:ErrorAction}){
 const Shell=cases[slug];
 return <Shell fail={fail}/>;
}
export function PedalPart(props:SurfaceControl){
 const {spec}=props;
 if(spec.visual==='ps-switch')return <PitchSwitch/>;
 if(spec.visual?.startsWith('ps-'))return <PitchDial {...props}/>;
 if(spec.visual==='hm2-knob')return <HMDial {...props}/>;
 if(spec.visual?.startsWith('gcb95-'))return <CryPedal {...props}/>;
 if(spec.visual==='m133-switch')return <Plunger id="m133-switch"/>;
 if(spec.visual==='m133-control')return <MicroGain {...props}/>;
 if(spec.visual==='m108-switch')return <Plunger id="m108-switch"/>;
 if(spec.visual?.startsWith('mxr-'))return <M108Fader {...props}/>;
 if(spec.visual==='ehx-switch')return <Plunger id="ehx-switch"/>;
 return <Thumb {...props}/>;
}
