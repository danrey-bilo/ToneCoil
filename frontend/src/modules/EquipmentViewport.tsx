import { useLayoutEffect, useRef, type ReactNode } from 'react';

type Props = { magnified?: boolean; fitOnResize?: boolean; name: string; ratio: number; rear: boolean; children: ReactNode };

export function EquipmentViewport({ magnified, fitOnResize, name, ratio, rear, children }: Props) {
  const viewport = useRef<HTMLDivElement>(null);
  const focusedMic = useRef<string | undefined>(undefined);
  const rememberMic = (event: { type: string; target: EventTarget | null }) => {
    if (!(event.target instanceof Element)) return;
    const mic = event.target.closest<HTMLElement>('[data-axial][data-mic]');
    if (mic) {
      focusedMic.current = mic.dataset.mic;
      const pane = viewport.current;
      // Stop any pending reveal before the next gesture captures its origin.
      if (event.type === 'pointerdown' && pane && magnified)
        pane.scrollTo({left: pane.scrollLeft, top: pane.scrollTop, behavior: 'instant'});
    }
  };
  const drag = useRef({ x: 0, y: 0 });
  useLayoutEffect(() => {
    const pane = viewport.current;
    if (!pane) return;
    pane.style.removeProperty('--magnified-width');
    if (!magnified) return;
    // Measure the artwork at its fitted size. Scale all overlays with it so adjacent
    // switches retain their original spacing and a pointer still hits the right key.
    const fit = () => {
      pane.style.removeProperty('--magnified-width');
      const body = pane.querySelector('.equipment-body');
      if (!body) return;
      const centerSurface = body.hasAttribute('data-baffle') && !!body.querySelector('.hp-cabinet-study');
      const targets = Array.from(body.querySelectorAll('button')).filter(button=>!centerSurface||button.offsetWidth>0);
      // Wider dials can accommodate a larger touch target on narrow screens.
      const target = Number(getComputedStyle(body).getPropertyValue('--zoom-contact')) || 26;
      const smallest = targets.reduce((size, button) => {
        const { width, height } = button.getBoundingClientRect();
        return Math.min(size, width, height);
      }, target);
      const scale = Math.max(1.7, target / Math.max(1, smallest));
      pane.style.setProperty('--magnified-width', Math.min(3000, body.clientWidth * scale) + 'px');
      const area = pane.getBoundingClientRect();
      const contacts = [...body.querySelectorAll<HTMLElement>('.hp-rig[data-axial]')];
      if (centerSurface && targets.length === 0) {
        pane.scrollLeft = (pane.scrollWidth - pane.clientWidth) / 2;
        pane.scrollTop = (pane.scrollHeight - pane.clientHeight) / 2;
        return;
      }
      const touched = contacts.find(item => item.dataset.mic === focusedMic.current);
      const points = (touched ? [touched] : contacts).flatMap(item => {
        const mark = item.querySelector('.hp-contact')?.getBoundingClientRect();
        return mark ? [{ x: mark.left + mark.width / 2, y: mark.top + mark.height / 2 }] : [];
      });
      if (points.length) {
        // The user zooms a microphone to make a small adjustment. Aim at
        // the diaphragm, even if the body and its stand face the other way.
        const last = points[points.length - 1];
        const together = Math.abs(points[0].x - last.x) < pane.clientWidth * .78 &&
          Math.abs(points[0].y - last.y) < pane.clientHeight * .78;
        const focus = together ? { x: (points[0].x + last.x) / 2, y: (points[0].y + last.y) / 2 } : points[0];
        pane.scrollLeft += focus.x - area.left - pane.clientWidth / 2;
        pane.scrollTop += focus.y - area.top - pane.clientHeight / 2;
        return;
      }
      const first = targets[0]?.getBoundingClientRect();
      pane.scrollLeft = first ? first.left - area.left + pane.scrollLeft - pane.clientWidth / 3 : 0;
      pane.scrollTop = first ? first.top - area.top + pane.scrollTop - pane.clientHeight / 2 : 0;
    };
    let frame = requestAnimationFrame(fit);
    if (!fitOnResize || !pane.closest('.equipment-dialog,.cabinet-preview')) return () => cancelAnimationFrame(frame);
    // Recompute the size and reveal the same capsule on a portrait/landscape
    // change. Coalesce successive sizes and never poll the idle viewport.
    const resize = () => {
      cancelAnimationFrame(frame);
      frame = requestAnimationFrame(fit);
    };
    window.addEventListener('resize', resize);
    return () => {
      window.removeEventListener('resize', resize);
      cancelAnimationFrame(frame);
    };
  }, [magnified, ratio, rear, fitOnResize]);

  return <div ref={viewport} className="equipment-viewport" data-magnified={!!magnified}
    role={magnified ? 'region' : undefined} aria-label={magnified ? name : undefined}
    tabIndex={magnified ? 0 : undefined}
    onPointerDownCapture={rememberMic} onFocusCapture={rememberMic}
    onPointerDown={event => {
      if (!magnified || !event.isPrimary || event.button !== 0 || !(event.target instanceof Element)
        || event.target.closest('button') || event.target === event.currentTarget) return;
      const pane = event.currentTarget;
      drag.current = { x: pane.scrollLeft + event.clientX, y: pane.scrollTop + event.clientY };
      pane.setPointerCapture(event.pointerId);
    }}
    onPointerMove={event => {
      const pane = event.currentTarget;
      if (!pane.hasPointerCapture(event.pointerId)) return;
      pane.scrollLeft = drag.current.x - event.clientX;
      pane.scrollTop = drag.current.y - event.clientY;
    }}>
    {children}
  </div>;
}
