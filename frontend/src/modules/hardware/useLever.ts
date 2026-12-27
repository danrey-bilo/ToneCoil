import { useLayoutEffect, useRef, useState, type RefObject } from 'react';
import { bindLever, type Detents } from './detents';

export function useLever(button: RefObject<HTMLButtonElement | null>, enabled: boolean, state: Detents,
  change: (index:number) => void) {
  const binding = useRef({state,change});
  const [pose,setPose] = useState<number>();
  binding.current = {state,change};
  useLayoutEffect(() => {
    if (!enabled || !button.current) return;
    return bindLever(button.current, {
      read: () => binding.current.state,
      preview: setPose,
      change: value => binding.current.change(value)
    });
  }, [enabled,button]);
  return {value:pose ?? state.value, dragging:pose!==undefined};
}
