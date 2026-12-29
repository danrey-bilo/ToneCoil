import { pressTravel } from './lighting';
import { strokeSample } from './motion';

// The pad and its ribs share one hinge. Project the whole assembly at
// each angle so that the stops disappear behind the fixed lip. Only the
// crop changes in the SVG. A held key has no tick or animation loop.
export function bindTread(button: HTMLButtonElement) {
  const sheets=Array.from(button.closest('.hp-body')!.querySelectorAll<SVGSVGElement>('svg[data-tread]'),
    el=>({el,cols:Number(el.dataset.tread),w:el.width.baseVal.value,h:el.height.baseVal.value}));
  const reduced=window.matchMedia('(prefers-reduced-motion: reduce)');
  let frame=0, position=0, cancelled=false;
  function paint(value: number) {
    position=value;
    for(const {el,cols,w,h} of sheets) {
      const index=Math.round((cols*cols-1)*value);
      if(Number(el.dataset.frame)===index)continue;
      el.dataset.frame=String(index);
      el.setAttribute('viewBox',[index%cols*w,Math.floor(index/cols)*h,w,h].join(' '));
    }
  }
  function move(down: boolean) {
    cancelAnimationFrame(frame);
    const target=Number(down && !cancelled);
    const from=position;
    if(from===target || reduced.matches || cancelled) {paint(target);return;}
    const start=performance.now();
    const duration=(target?64:98)*Math.sqrt(Math.abs(target-from));
    let amount=0;
    function advance(now:number) {
      amount=strokeSample(target?'press':'return',(now-start)/duration,amount);
      paint(from+(target-from)*amount);
      if(amount<1)frame=requestAnimationFrame(advance);
      else frame=0;
    }
    frame=requestAnimationFrame(advance);
  }

  // Touch input can retain implicit capture outside the switch. Treat an
  // outside release or cancelled press as a return, without a bypass edit.
  const events=new AbortController();
  const {signal}=events;
  const cancel=()=>{
    cancelled=true;
    button.classList.remove('depressed');
    move(false);
  };
  button.addEventListener('pointerdown',e=>{
    if(e.isPrimary && e.button===0)cancelled=false;
  },{signal});
  button.addEventListener('keydown',e=>{
    if(!e.repeat && (e.key===' ' || e.key==='Enter'))cancelled=false;
    if(e.key==='Escape' && button.classList.contains('depressed')) {
      e.preventDefault();
      cancel();
    }
  },{signal});
  button.addEventListener('pointerup',e=>{
    if(!e.isPrimary || e.button!==0)return;
    const r=button.getBoundingClientRect();
    if(e.clientX<r.left || e.clientX>r.right || e.clientY<r.top || e.clientY>r.bottom)cancel();
  },{signal});
  button.addEventListener('pointercancel',cancel,{signal});
  button.addEventListener('click',e=>{
    if(cancelled) {e.preventDefault();e.stopImmediatePropagation();cancelled=false;}
  },{signal,capture:true});
  window.addEventListener('blur',()=>{
    if(button.classList.contains('depressed'))cancel();
  },{signal});
  const stop=pressTravel(button,move,button.closest('[data-hardware-id=boss-hm2]')?.querySelector('.hp-leaf'));
  return ()=>{
    events.abort();
    stop();
    cancelAnimationFrame(frame);
  };
}
