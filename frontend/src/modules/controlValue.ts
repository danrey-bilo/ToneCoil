import { clamp } from '../shared/clamp';

export function snapControl(value: number, min: number, max: number, step: number) {
  if (value <= min) return min;
  if (value >= max) return max;
  if (step <= 0) return value;
  const snapped = min + Math.round((value - min) / step) * step;
  return clamp(Number(snapped.toPrecision(15)), min, max);
}
