import type { Viewport } from '@xyflow/react';
import { clamp } from '../shared/clamp';
import type { Box, arrange } from './boardLayout';

export const minZoom = .9;
export const maxZoom = 1.8;
export const initialView: Viewport = { x: 0, y: 0, zoom: 1 };

export function zoomSetting(value: number) {
  return Number.isFinite(value) && value > 0 ? clamp(Math.round(value * 10) / 10, minZoom, maxZoom) : 1;
}

type Size = { width: number; height: number };
const inset = 24;

function axis(first: number, last: number, size: number, zoom: number) {
  const margin = clamp((size - (last - first) * zoom) / 2, 4, inset);
  const start = margin - first * zoom;
  const end = size - margin - last * zoom;
  const center = (start + end) / 2;
  return end > start ? { min: center, max: center } : { min: end, max: start };
}

export function boardLimits(layout: ReturnType<typeof arrange>, size: Size, zoom: number) {
  const bounds = [...layout.boxes.values()];
  return {
    x: axis(Math.min(...bounds.map(b => b.x)), Math.max(...bounds.map(b => b.x + b.width)), size.width, zoom),
    // An empty split lane still contains an editable cable even without a node.
    y: axis(-layout.height / 2, layout.bottom, size.height, zoom)
  };
}

export function constrain(view: Viewport, limits: ReturnType<typeof boardLimits>): Viewport {
  return { zoom: view.zoom, x: clamp(view.x, limits.x.min, limits.x.max), y: clamp(view.y, limits.y.min, limits.y.max) };
}

export function magnify(view: Viewport, size: Size, requested: number): Viewport {
  const zoom = clamp(requested, minZoom, maxZoom);
  const factor = zoom / view.zoom;
  return {
    x: view.x * factor + (1 - factor) * size.width / 2,
    y: view.y * factor + (1 - factor) * size.height / 2,
    zoom
  };
}

// Move only the distance needed to show the selected block and its adjacent jacks.
export function reveal(view: Viewport, size: Size, box: Box): Viewport {
  const { zoom } = view;
  // Keep the entire button visible before making room for the label on a short screen.
  const caption = clamp(size.height - 2 * inset - box.height * zoom, 0, (box.caption ?? 0) * zoom);
  return {
    zoom,
    x: clamp(view.x, inset - box.x * zoom, size.width - inset - (box.x + box.width) * zoom),
    y: clamp(view.y, inset - box.y * zoom, size.height - inset - (box.y + box.height) * zoom - caption)
  };
}
