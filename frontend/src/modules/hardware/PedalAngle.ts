import { useLayoutEffect,useRef,useState } from 'react';
import { rotaryDuration } from './motion';
/** A single mechanical angle for the index, relief and lighting. No idle ticker. */
export function usePedalAngle(target:number,dragging:boolean){
 const last=useRef(target);
 const [angle,set]=useState(target);
 useLayoutEffect(()=>{
  const media=window.matchMedia('(prefers-reduced-motion: reduce)');
  let handle=0;
  const from=last.current, start=performance.now();
  function paint(value:number){last.current=value;set(value)}
  const distance=target-from;
  const duration=rotaryDuration(distance);
  if(dragging||Math.abs(distance)<.45||media.matches){paint(target);return}
  function tick(time:number){
    const t=Math.max(0,Math.min(1,(time-start)/duration));
    paint(t===1?target:from+distance*(1-Math.pow(1-t,2.4)));
    if(t<1)handle=requestAnimationFrame(tick);
  }
  handle=requestAnimationFrame(tick);
  return ()=>cancelAnimationFrame(handle);
 },[target,dragging]);
 return dragging?target:angle;
}
