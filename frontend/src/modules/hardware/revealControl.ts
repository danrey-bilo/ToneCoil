import type { FocusEvent } from 'react';

// Browsers may leave a partially visible dial at the viewport edge on Tab.
// Reveal the entire legend, keeping the page and the rest of the board still.
export function revealControl(event: FocusEvent<HTMLElement>, width: number, span: readonly [number, number]) {
  const panel = event.currentTarget;
  const key = event.target;
  if (!key.matches('button.hp-control:focus-visible:not(:active,[data-gripped=true])')) return;
  const pane = panel.closest<HTMLElement>('.equipment-viewport[data-magnified=true]');
  if (!pane) return;
  const box = pane.getBoundingClientRect();
  const part = key.getBoundingClientRect();
  const scale = panel.getBoundingClientRect().width / width;
  const move = (offset: number, size: number, extent: number) => {
    const radius = Math.min(size, extent * scale) / 2;
    return offset < radius || offset > size - radius ? offset - size / 2 : 0;
  };
  const x = move(part.left - box.left + part.width / 2, pane.clientWidth, span[0]);
  const y = move(part.top - box.top + part.height / 2, pane.clientHeight, span[1]);
  if (x || y) pane.scrollTo({left: pane.scrollLeft + x, top: pane.scrollTop + y, behavior: 'instant'});
}
