import { useRef, type MouseEvent, type PointerEvent } from 'react';

// Pointer capture can deliver a double click after either press was a drag.
// A plain click on a slider track can change its value without any movement.
export function useDoubleClickReset(axis: 'clientX' | 'clientY', reset?: () => void) {
  const press = useRef({ origin: 0, moved: false, firstMoved: false });
  return {
    onPointerDownCapture(event: PointerEvent) {
      if (!event.isPrimary || event.button !== 0) return;
      press.current.origin = event[axis];
      press.current.moved = false;
    },
    onPointerMoveCapture(event: PointerEvent) {
      if (event.isPrimary && (event.buttons & 1) && event[axis] !== press.current.origin)
        press.current.moved = true;
    },
    onClick(event: MouseEvent) {
      if (event.detail === 1) press.current.firstMoved = press.current.moved;
    },
    onDoubleClick() {
      if (!press.current.firstMoved && !press.current.moved) reset?.();
    }
  };
}
