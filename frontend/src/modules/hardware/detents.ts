import { leverTravel } from './motion';

// Numbers in the model need not run in the same direction as a physical
// switch. "top" is the index at the top (or right) end, never an audio value.
export type Detents = {
  value: number;
  count: number;
  top: number;
  horizontal?: boolean;
  linear?: boolean;
  touchRelease?: boolean;
};

export function detentKey({value,count,top}: Detents, key: string) {
  const up = top === 0 ? -1 : 1;
  switch (key) {
    case 'ArrowUp': case 'ArrowRight': return value + up;
    case 'ArrowDown': case 'ArrowLeft': return value - up;
    case 'Home': return top;
    case 'End': return count - 1 - top;
  }
}

export function detentDrag({value,count,top,linear}: Detents, delta: number, dragging: boolean, span: number) {
  if (Math.abs(delta) < 4) return dragging ? value : undefined;
  if (count > 2 || linear) {
    // At either stop a continued push must stay there. Half-way between
    // positions, take the stop in the direction of travel, even when inverted.
    const pose = leverTravel(delta, span, value, count, top, linear);
    return (delta > 0) === (top > 0) ? Math.floor(pose + .5) : Math.ceil(pose - .5) || 0;
  }
  return delta > 0 ? top : count - 1 - top;
}

type Lever = {
  read(): Detents;
  preview(position?: number): void;
  change(position: number): void;
};

// A cancelled drag must never latch a channel, even if the pointer returns to
// the button and Chromium dispatches a compatibility click after pointerup.
export function bindLever(button: HTMLButtonElement, binding: Lever) {
  let drag: { id:number; x:number; y:number; span:number; start:Detents; next?:number; pose?:number; slipped?:boolean } | undefined;
  let suppressClick = false;
  const off: (() => void)[] = [];
  function on<K extends keyof HTMLElementEventMap>(type: K, callback: (event: HTMLElementEventMap[K]) => void) {
    button.addEventListener(type, callback);
    off.push(() => button.removeEventListener(type, callback));
  }
  function commit(value?: number) {
    const current = binding.read();
    if (!button.disabled && value !== undefined && value >= 0 && value < current.count && value !== current.value)
      binding.change(value);
  }
  function cancel() {
    if (!drag) return;
    const {id} = drag;
    drag = undefined;
    suppressClick = true;
    binding.preview();
    if (button.hasPointerCapture(id)) button.releasePointerCapture(id);
  }
  on('pointerdown', e => {
    if (button.disabled || !e.isPrimary || e.button !== 0 || drag) return;
    suppressClick = false;
    const start=binding.read();
    const box=button.getBoundingClientRect();
    drag = { id:e.pointerId, x:e.clientX, y:e.clientY, start, span:start.horizontal?box.width:box.height };
    button.focus({preventScroll:true});
    button.setPointerCapture(e.pointerId);
  });
  function move(e: PointerEvent) {
    if (!drag || drag.id !== e.pointerId) return;
    const start=drag.start;
    const state=binding.read();
    if (state.value!==start.value || state.count!==start.count || state.top!==start.top) {
      cancel();
      return;
    }
    const delta = start.horizontal ? e.clientX - drag.x : drag.y - e.clientY;
    // Preview the very same travel used to choose the nearest mechanical stop.
    if (start.touchRelease && Math.abs(start.horizontal ? e.clientY-drag.y : e.clientX-drag.x) > 7)
      drag.slipped=true;
    drag.next=detentDrag(start,delta,drag.next!==undefined,drag.span);
    if (drag.next===undefined && Math.abs(delta)<1.5 && drag.pose===undefined) return;
    const pose=leverTravel(delta,drag.span,start.value,start.count,start.top,start.linear);
    if (pose===drag.pose) return;
    drag.pose=pose;
    binding.preview(pose);
  }
  on('pointermove', move);
  on('pointerup', e => {
    if (!drag || drag.id !== e.pointerId) return;
    move(e);
    if (!drag) return;
    const {next,pose,start,slipped} = drag;
    drag = undefined;
    if (next !== undefined) {
      suppressClick = true;
      commit(next);
    } else if (start.touchRelease && e.pointerType==='touch') {
      // A touch after panning may end without a browser-generated click.
      // Commit the tap here and consume the compatibility click, if any.
      suppressClick = true;
      if (!slipped) cycle();
    }
    if (pose!==undefined) binding.preview();
  });
  for (const type of ['pointercancel','lostpointercapture'] as const) {
    on(type, e => { if (e.pointerId === drag?.id) cancel(); });
  }
  on('blur', cancel);
  on('keydown', e => {
    if (e.ctrlKey || e.metaKey || e.altKey || button.disabled) return;
    if (e.key === 'Escape' && drag) {
      e.preventDefault();
      e.stopPropagation();
      cancel();
      return;
    }
    const next = detentKey(binding.read(),e.key);
    if (next === undefined) return;
    e.preventDefault();
    e.stopPropagation();
    if (!drag) commit(next);
  });
  function cycle() {
    const {value,count,top} = binding.read();
    commit((value + (top ? -1 : 1) + count) % count);
  }
  on('click', e => {
    if (suppressClick && e.detail) {
      suppressClick = false;
      return;
    }
    cycle();
  });
  return () => {
    for (const stop of off) stop();
    if (drag && button.hasPointerCapture(drag.id)) button.releasePointerCapture(drag.id);
  };
}
