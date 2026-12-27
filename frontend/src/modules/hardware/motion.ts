import { clamp } from '../../shared/clamp';

export type Action = 'pot' | 'selector' | 'lever' | 'rocker' | 'press' | 'return';
const smooth=(t:number)=>t*t*(3-2*t);

// Normalised position between two mechanical stops. These short envelopes
// are visual approximations. The DSP state is never inferred from a frame.
export function strokeProgress(action:Action, elapsed:number) {
  const x=clamp(elapsed,0,1);
  if (x===0 || x===1) return x;
  if (action==='rocker') {
    // A wide curved lens reflects one continuous strip across the full
    // stroke. Do not replay the exposed toggle's recoil on its end stops.
    return smooth(x);
  }
  if (action==='lever') {
    // Preload, break-over and impact. Keep the handle inside its stops and
    // reserve one frame of travel for the return from the stop.
    if(x<.19) return .085*(x/.19)**2;
    if(x<.69) return .085+.915*smooth((x-.19)/.5);
    return 1-.042*Math.sin(Math.PI*(x-.69)/.31)**2;
  }
  if (action==='selector') return smooth(1-(1-x)**1.4);
  if (action==='press') return x*x*(2-x);
  if (action==='return') return 1-(1-x)**3;
  return smooth(x);
}

// A slow paint can miss the entire plunger stroke. If the surface has not
// yet shown any meaningful travel, spend one frame at half stroke and catch
// up on the next. A suspended window must resume at its current position.
export function strokeSample(action: Action, elapsed: number, previous: number) {
  const next=strokeProgress(action,elapsed);
  if ((action==='press' || action==='return' || action==='lever' || action==='rocker') &&
    previous<.16 && next>.84 && elapsed<2.5) return .5;
  return next;
}

export function rotaryDuration(distance:number, selector=false) {
  return selector ? 96 : Math.min(148,Math.round(51+Math.abs(distance)*.565));
}

// Project lever tilt to shaft travel, with the pivot at the centre of the nut.
// A small throw on a zoomed-in drawing should not require a sweeping gesture.
export const slideSpan = .64;
export function leverTravel(delta:number, distance:number, value:number, count:number, top:number, linear=false) {
  // A sliding cap must track the pointer even in the enlarged view. Its
  // centre can travel from 18% to 82% of the slot, with no angular pivot.
  const throwLength=linear ? Math.max(1,distance*slideSpan) : clamp(distance*.46,14,29);
  return clamp(value+(top===0?-1:1)*delta*(count-1)/throwLength,0,count-1);
}
