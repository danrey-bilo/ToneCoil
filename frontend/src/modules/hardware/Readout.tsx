import { createContext, useCallback, useContext, useLayoutEffect, useRef, type ReactNode, type RefObject } from 'react';
import './readout.css';

// Keep the live value in a stationary area of the editor. A readout inside
// the drawing scrolls out of view when enlarged and can cover moving parts.
const Value = createContext<RefObject<HTMLOutputElement | null> | null>(null);

export function PanelFeedback({children}: {children: ReactNode}) {
  const sink = useRef<HTMLOutputElement>(null);
  return <Value.Provider value={sink}>{children}</Value.Provider>;
}

export function PanelReadout() {
  const sink = useContext(Value);
  // A Ctrl-drag can leave Chromium in keyboard modality. Preserve actual
  // focus, but draw the ring only when the player returns to the keyboard.
  // One delegated pair covers conventional, coaxial and shadow DOM controls.
  useLayoutEffect(() => {
    const area=sink?.current?.closest<HTMLElement>('.equipment-dialog,.work-area,[data-panel-host]');
    if (!area) return;
    let active: HTMLButtonElement | undefined;
    function clear() {
      if (active) {
        delete active.dataset.gripped;
        delete active.dataset.pointerFocus;
      }
      active=undefined;
    }
    function press(event:PointerEvent) {
      if (!event.isPrimary || event.button!==0) return;
      clear();
      const button=event.composedPath().find(node=>node instanceof HTMLButtonElement);
      if (button instanceof HTMLButtonElement && button.matches('.hp-control,.control,.parameter-dial')) {
        active=button;
        active.dataset.gripped='true';
        // Lever travel also owns data-gripped. Its release must not
        // change the input modality of an already focused switch.
        active.dataset.pointerFocus='true';
      }
    }
    function keyboard(event:KeyboardEvent) {
      if (!event.ctrlKey && !event.metaKey && !event.altKey && event.key!=='Shift') clear();
    }
    area.addEventListener('pointerdown',press,true);
    area.addEventListener('keydown',keyboard,true);
    return () => {
      clear();
      area.removeEventListener('pointerdown',press,true);
      area.removeEventListener('keydown',keyboard,true);
    };
  },[sink]);
  return <output className="panel-readout" ref={sink} aria-live="off"/>;
}

export function usePanelHint(view: string) {
  const sink = useContext(Value);
  const timer = useRef(0);
  const clear = useCallback(() => {
    window.clearTimeout(timer.current);
    if (sink?.current) sink.current.textContent = '';
  }, [sink]);
  useLayoutEffect(() => clear, [clear, view]);
  return useCallback((label: string) => {
    const target = sink?.current;
    if (!target) return;
    if (!label) { clear(); return; }
    if (target.textContent !== label) target.textContent = label;
    window.clearTimeout(timer.current);
    timer.current = window.setTimeout(clear, 1850);
  }, [clear, sink]);
}
