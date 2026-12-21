import { useCallback, useLayoutEffect, useMemo, useRef, useState, type RefObject } from 'react';
import type { Viewport } from '@xyflow/react';
import type { arrange, Box } from './boardLayout';
import { boardLimits, constrain, initialView, magnify, reveal } from './viewport';

export function useBoardView(layout: ReturnType<typeof arrange>, selected: string, generation: string,
  saved: RefObject<{ view: Viewport; generation: string } | null>, zoom: number, dropX?: number) {
  const viewport = useRef<HTMLDivElement>(null);
  const [size, setSize] = useState({ width: 0, height: 0 });
  const [position, setPosition] = useState(saved.current?.view ?? { ...initialView, zoom });
  const limits = useMemo(() => boardLimits(layout, size, zoom), [layout, size, zoom]);
  const view = useMemo(() => constrain({ ...position, zoom }, limits), [position, limits, zoom]);
  const last = useRef({ generation: saved.current?.generation, selected, size, dropX, box: undefined as Box | undefined });

  useLayoutEffect(() => {
    const element = viewport.current!;
    const measure = () => setSize({ width: element.clientWidth, height: element.clientHeight });
    const observer = new ResizeObserver(measure);
    observer.observe(element);
    measure();
    return () => observer.disconnect();
  }, []);

  useLayoutEffect(() => {
    if (!size.width || !size.height) return;
    const previous = last.current;
    const reset = previous.generation !== generation;
    const box = layout.boxes.get(selected);
    last.current = { generation, selected, size, box, dropX };
    setPosition(current => {
      let start = reset ? { zoom, x: limits.x.max, y: limits.y.max } : magnify(current, size, zoom);
      if (!reset && box && previous.selected !== selected && previous.dropX !== undefined && dropX === undefined) {
        // Keep the new instance at the insertion preview when a long chain grows to the right.
        start = { ...start, x: start.x + (previous.dropX - box.x - box.width / 2) * zoom };
      }
      // Preserve a deliberate pan away from the selection when the window resizes.
      const wasVisible = previous.box && (previous.size !== size || previous.box !== box)
        && previous.box.x * current.zoom + current.x >= 0
        && (previous.box.x + previous.box.width) * current.zoom + current.x <= previous.size.width
        && previous.box.y * current.zoom + current.y >= 0
        && (previous.box.y + previous.box.height) * current.zoom + current.y <= previous.size.height;
      const focus = reset || previous.selected !== selected || wasVisible;
      const next = constrain(focus && box ? reveal(start, size, box) : start, limits);
      return next.x === current.x && next.y === current.y && next.zoom === current.zoom ? current : next;
    });
  }, [layout, size, selected, limits, generation, dropX, zoom]);

  useLayoutEffect(() => {
    if (size.width && size.height) saved.current = { view, generation };
  }, [view.x, view.y, view.zoom, generation, size, saved]);

  const change = useCallback((next: Viewport) => {
    setPosition(current => {
      const updated = constrain(next, limits);
      return current.x === updated.x && current.y === updated.y && current.zoom === updated.zoom ? current : updated;
    });
  }, [limits]);
  const pan = useCallback((dx: number, dy = 0) => {
    change({ ...view, x: view.x - dx, y: view.y - dy });
  }, [change, view]);
  function onFocus(event: React.FocusEvent<HTMLDivElement>) {
    if (!event.target.matches('button:focus-visible')) return;
    const node = event.target.closest<HTMLElement>('[data-instance]');
    const box = layout.boxes.get(node?.dataset.instance ?? '');
    if (box) return change(reveal(view, size, box));
    const rect = event.target.getBoundingClientRect();
    const board = event.currentTarget.getBoundingClientRect();
    change(reveal(view, size, {
      x: (rect.left - board.left - view.x) / view.zoom, y: (rect.top - board.top - view.y) / view.zoom,
      width: rect.width / view.zoom, height: rect.height / view.zoom
    }));
  }
  const onWheel = (event: React.WheelEvent) => {
    if (event.ctrlKey || event.metaKey) return;
    const unit = event.deltaMode === 1 ? 22 : event.deltaMode === 2 ? size.width : 1;
    const vertical = event.shiftKey || limits.x.min === limits.x.max;
    if (event.shiftKey && event.deltaX && !event.deltaY) pan(0, event.deltaX * unit);
    else if (event.deltaX) pan(event.deltaX * unit, event.deltaY * unit);
    else if (vertical) pan(0, event.deltaY * unit);
    else pan(event.deltaY * unit);
  };
  return { viewport, view, change, onWheel, onFocus, pan, limits };
}
