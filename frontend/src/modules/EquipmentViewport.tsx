import { useLayoutEffect, useRef, type ReactNode } from 'react';

type Props = { magnified?: boolean; name: string; ratio: number; rear: boolean; children: ReactNode };

export function EquipmentViewport({ magnified, name, ratio, rear, children }: Props) {
  const viewport = useRef<HTMLDivElement>(null);
  const drag = useRef({ x: 0, y: 0 });
  useLayoutEffect(() => {
    const pane = viewport.current;
    if (!pane) return;
    pane.style.removeProperty('--magnified-width');
    if (!magnified) return;
    // Measure the artwork at its fitted size. Scale all overlays with it so adjacent
    // switches retain their original spacing and a pointer still hits the right key.
    const frame = requestAnimationFrame(() => {
      const body = pane.querySelector('.equipment-body');
      if (!body) return;
      const targets = Array.from(body.querySelectorAll('button'));
      const smallest = targets.reduce((size, button) => {
        const { width, height } = button.getBoundingClientRect();
        return Math.min(size, width, height);
      }, 26);
      const scale = Math.max(1.7, 26 / Math.max(1, smallest));
      pane.style.setProperty('--magnified-width', Math.min(3000, body.clientWidth * scale) + 'px');
      const first = targets[0]?.getBoundingClientRect();
      const area = pane.getBoundingClientRect();
      pane.scrollLeft = first ? first.left - area.left + pane.scrollLeft - pane.clientWidth / 3 : 0;
      pane.scrollTop = first ? first.top - area.top + pane.scrollTop - pane.clientHeight / 2 : 0;
    });
    return () => cancelAnimationFrame(frame);
  }, [magnified, ratio, rear]);

  return <div ref={viewport} className="equipment-viewport" data-magnified={!!magnified}
    role={magnified ? 'region' : undefined} aria-label={magnified ? name : undefined}
    tabIndex={magnified ? 0 : undefined}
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
