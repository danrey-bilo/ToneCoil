import { clamp } from '../../shared/clamp';
import { snapControl } from '../controlValue';

export type Range = {
  value: number; min: number; max: number; step: number;
  tick?: number; trim?: number; cycle?: boolean; arc?: number;
  cancelOnEscape?: boolean;
  followTrack?: boolean;
};

type SliderBinding = {
  read(): Range;
  change(value: number, dragging: boolean, raw: number): void;
  reset(): void;
  describe?(): void;
  finish?(): void;
};

export function increment(r: Range, fine: boolean) {
  const unit = r.step || (r.max - r.min) / 1000;
  return fine ? unit : r.tick || Math.max(unit, (r.max - r.min) / 100);
}

export function keyPosition(r: Range, key: string, fine: boolean) {
  const tick = increment(r, fine);
  switch (key) {
    case 'Home': return r.min;
    case 'End': return r.max;
    case 'ArrowDown': case 'ArrowLeft': return r.value - tick;
    case 'ArrowUp': case 'ArrowRight': return r.value + tick;
    case 'PageUp': return r.value + 5 * tick;
    case 'PageDown': return r.value - 5 * tick;
  }
}

export function dragPosition(r: Range, previous: number, pixels: number, height: number, fine: boolean) {
  const travel = r.trim ? height * (1 - 2 * r.trim) : clamp(window.innerHeight * .4, 145, 250);
  return clamp(previous + pixels * (r.max - r.min) / Math.max(1, travel) * (fine ? .15 : 1), r.min, r.max);
}

type Pivot = { x: number; y: number; radius: number; bearing?: number };

function bearing(pivot: Pivot, x: number, y: number) {
  const dx=x-pivot.x,dy=pivot.y-y;
  if (dx*dx+dy*dy<pivot.radius*pivot.radius) return undefined;
  return Math.atan2(dx,dy)*180/Math.PI;
}

// Integrate signed travel, rather than snapping the mark to the press point.
// The bearing restarts after crossing the shaft. A jump straight through the
// centre is not a half turn, even if the driver coalesced the middle events.
export function angleChange(before?:number, after?:number) {
  if (before===undefined || after===undefined) return 0;
  const delta=(after-before+540)%360-180;
  return Math.abs(delta)>115?0:delta;
}

export function twistPosition(r:Range, previous:number, degrees:number, fine:boolean) {
  const distance=degrees*(r.max-r.min)/(r.arc??270)*(fine ? .15 : 1);
  return clamp(previous+distance,r.min,r.max);
}

// A single pointer owner for knobs, detented switches and vertical faders.
// Pointer coordinates stay in viewport pixels even when the artwork is zoomed.
export function bindSlider(button: HTMLButtonElement, binding: SliderBinding) {
  let drag: { id: number; x: number; y: number; last: number; raw: number; height: number; pivot?: Pivot; origin?: number } | undefined;
  let moved = false, firstMoved = false;
  const listeners: (() => void)[] = [];
  function on<K extends keyof HTMLElementEventMap>(type: K, callback: (event: HTMLElementEventMap[K]) => void) {
    button.addEventListener(type, callback, { passive: false });
    listeners.push(() => button.removeEventListener(type, callback));
  }
  function apply(raw: number, dragging = false) {
    const { min, max, step } = binding.read();
    binding.change(snapControl(raw, min, max, step), dragging, clamp(raw, min, max));
    binding.describe?.();
  }
  function cycle(r: Range) { apply(r.value >= r.max ? r.min : r.value + r.step); }
  on('pointerdown', e => {
    if (button.disabled || e.button !== 0 || !e.isPrimary || drag) return;
    e.preventDefault();
    button.focus({ preventScroll: true });
    button.setPointerCapture(e.pointerId);
    const rect = button.getBoundingClientRect();
    const r = binding.read();
    moved = false;
    const origin = r.cancelOnEscape ? r.value : undefined;
    let raw = r.value;
    if (r.trim && !(e.target as Element).closest('.cap')) {
      const area = 1 - r.trim * 2;
      const pos = ((e.clientY - rect.top) / rect.height - r.trim) / area;
      const point = r.min + (1 - pos) * (r.max - r.min);
      raw = r.followTrack ? point : clamp(point, r.min, r.max);
      apply(raw);
    }
    drag = { id: e.pointerId, x: e.clientX, y: e.clientY, last: e.clientY, raw, height: rect.height, origin };
    if (origin !== undefined) window.addEventListener('blur', cancel);
    if ((e.ctrlKey || e.metaKey) && !r.trim && r.arc) {
      const pivot:Pivot={x:rect.x+rect.width/2,y:rect.y+rect.height/2,
        radius:clamp(Math.min(rect.width,rect.height)*.13,2.4,15)};
      pivot.bearing=bearing(pivot,e.clientX,e.clientY);
      drag.pivot=pivot;
      button.dataset.circular='true';
    }
    button.classList.add('held');
    binding.describe?.();
  });
  on('pointermove', e => {
    if (!drag || drag.id !== e.pointerId) return;
    if (!moved && Math.hypot(e.clientX - drag.x, e.clientY - drag.y) < 2) return;
    moved = true;
    if (drag.pivot) {
      const angle=bearing(drag.pivot,e.clientX,e.clientY);
      const delta=angleChange(drag.pivot.bearing,angle);
      drag.pivot.bearing=angle;
      if (!delta) return;
      drag.raw=twistPosition(binding.read(),drag.raw,delta,e.shiftKey);
    } else {
      const r=binding.read();
      if(r.followTrack && r.trim){
        // Keep the virtual pointer outside the travel limits. apply() clamps the
        // displayed and committed levels. Returning to the grab point restores
        // its level even after moving far past an end stop.
        const span=Math.max(1,drag.height*(1-2*r.trim));
        drag.raw+=(drag.last-e.clientY)*(r.max-r.min)/span*(e.shiftKey ? .15 : 1);
      }else drag.raw = dragPosition(r, drag.raw, drag.last - e.clientY, drag.height, e.shiftKey);
      drag.last = e.clientY;
    }
    apply(drag.raw, true);
  });
  function finish() {
    if (!drag) return;
    const {id,origin} = drag;
    drag = undefined;
    if (origin !== undefined) window.removeEventListener('blur', cancel);
    button.classList.remove('held');
    delete button.dataset.circular;
    binding.finish?.();
    if (button.hasPointerCapture(id)) button.releasePointerCapture(id);
  }
  function cancel() {
    if (drag?.origin === undefined) return;
    const {origin} = drag;
    // The value saved by the preset can have more precision than a UI
    // step. Restore it exactly. A cancelled gesture is never a click.
    moved = true;
    binding.change(origin, false, origin);
    binding.describe?.();
    finish();
  }
  function release(e: PointerEvent) {
    if (!drag || drag.id !== e.pointerId) return;
    if (e.type !== 'pointerup' && drag.origin !== undefined) return cancel();
    const r = binding.read();
    if (e.type === 'pointerup' && r.cycle && !moved) cycle(r);
    finish();
  }
  on('pointerup', release);
  on('pointercancel', release);
  on('lostpointercapture', release);
  on('click', e => { if (e.detail === 1) firstMoved = moved; });
  on('dblclick', e => {
    e.preventDefault();
    if (!firstMoved && !moved && !binding.read().cycle) binding.reset();
  });
  on('wheel', e => {
    if (button.disabled || e.ctrlKey || e.metaKey || !e.deltaY || drag) return;
    e.preventDefault();
    const r = binding.read();
    apply(r.value - Math.sign(e.deltaY) * increment(r, e.shiftKey));
  });
  on('focus', () => binding.describe?.());
  on('blur', cancel);
  on('keydown', e => {
    if (e.key === 'Escape' && drag?.origin !== undefined) {
      e.preventDefault();
      e.stopPropagation();
      cancel();
      return;
    }
    if (drag || e.ctrlKey || e.metaKey || e.altKey) return;
    const r = binding.read();
    const next = keyPosition(r, e.key, e.shiftKey);
    if (next === undefined && !['Enter', ' '].includes(e.key)) return;
    e.preventDefault();
    e.stopPropagation();
    if (next !== undefined) apply(next);
    else if (!e.repeat) {
      if (r.cycle) cycle(r);
      else binding.reset();
    }
  });
  return () => {
    for (const stop of listeners) stop();
    if (drag?.origin !== undefined) window.removeEventListener('blur', cancel);
    if (drag && button.hasPointerCapture(drag.id)) button.releasePointerCapture(drag.id);
    button.classList.remove('held');
    delete button.dataset.circular;
  };
}
