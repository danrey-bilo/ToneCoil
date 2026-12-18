import type { Cable, Effect, Model, Slot } from '../api';
import type { CommandArguments } from '../api/commands';
import { cableId, socket } from './routing';
import type { BoardLayout, Route } from './boardLayout';

function distance(value: number, a: number, b: number) {
  return Math.max(0, Math.min(a, b) - value, value - Math.max(a, b));
}

// Follow all five cable segments, including the vertical part of an empty branch.
export function nearestCable(routes: ReadonlyMap<string, Route>, x: number, y: number, empty: boolean, radius = 52) {
  let hit: Cable | undefined;
  let best = radius;
  for (const { cable, left, right, sourceY, targetY, trackY, turn } of routes.values()) {
    if (empty && routes.size === 1) return cable;
    if (x < left - best || x > right + best) continue;
    const start = left + turn, end = right - turn;
    const d = Math.min(
      Math.hypot(distance(x, left, start), y - sourceY),
      Math.hypot(x - start, distance(y, sourceY, trackY)),
      Math.hypot(distance(x, start, end), y - trackY),
      Math.hypot(x - end, distance(y, trackY, targetY)),
      Math.hypot(distance(x, end, right), y - targetY)
    );
    if (d < best) {
      best = d;
      hit = cable;
    }
  }
  return hit;
}

// A converter owns both sides of the junction. Other devices follow the cable under the cursor.
export function acceptsCable(effect: Effect, lane?: number) {
  return lane === undefined || !effect.conversion || (effect.conversion === 'sum') === (lane !== 0);
}

export function deviceTarget(layout: BoardLayout, x: number, y: number, effect: Effect) {
  if (effect.conversion !== 'split') {
    for (const pair of layout.pairs.values()) {
      if (x < pair.left || x > pair.right || Math.abs(y - pair.trackY) > Math.min(42, layout.stepY * .22)) continue;
      // Keep the side nearest a cable available when the other lane spreads out.
      const line = nearestCable(layout.routes, x, y, false, Math.max(9, Math.abs(y - pair.trackY)));
      if (line?.lane && !effect.converter) return { cable: line, both: false };
      return { cable: pair.cable, both: true };
    }
  }
  const cable = nearestCable(layout.routes, x, y, layout.boxes.size === 2);
  if (cable && acceptsCable(effect, cable.lane)) return { cable, both: false };
}

export function canRelocate(slot: Slot, cable: Cable, both: boolean) {
  if (slot.kind || slot.canBypass === false) return false;
  if (slot.instance !== cable.from && slot.instance !== cable.to) return true;
  // A device can change channels without changing its position.
  return !!cable.lane && !slot.converter && slot.lane !== (both ? 0 : cable.lane);
}

type Insertion = { action: 'wiring'; payload: CommandArguments<'wiring'>[0] }
  | { action: 'add'; payload: CommandArguments<'add'>[0] };

export type DropVersion = Pick<Model, 'generation' | 'presetEdits'>;

export function insertion(model: Pick<Model, 'patched' | 'generation' | 'presetEdits' | 'cables' | 'library'>,
  moduleId: string, { generation, presetEdits }: DropVersion, cable: Cable, lane = 0, both = false): Insertion | null {
  const effect = model.library.find(e => e.id === moduleId);
  if (!effect || !acceptsCable(effect, cable.lane) || generation !== model.generation || presetEdits !== model.presetEdits
    || !model.cables.some(current => cableId(current) === cableId(cable))) return null;
  if (model.patched) return {
    action: 'wiring',
    payload: { kind: 'insert', ...socket(cable), value: moduleId, generation, presetEdits }
  };
  return {
    action: 'add',
    payload: { value: moduleId, before: cable.to === 'out' ? '0' : cable.to, lane: effect.converter || both ? 0 : cable.lane ?? lane, generation, presetEdits }
  };
}

type PatchModel = Pick<Model, 'chain' | 'cables' | 'generation' | 'presetEdits' | 'patched'>;

export function relocate(model: PatchModel, instance: string, version: DropVersion, cable: Cable, both = false) {
  const slot = model.chain.find(s => s.instance === instance);
  if (!slot || !canRelocate(slot, cable, both)
    || model.generation !== version.generation || model.presetEdits !== version.presetEdits
    || !model.cables.some(link => cableId(link) === cableId(cable))) return null;
  if (model.patched) return {
    action: 'wiring' as const, payload: { kind: 'move' as const, instance, ...socket(cable), ...version }
  };
  return {
    action: 'move' as const, payload: { instance, before: cable.to === 'out' ? '0' : cable.to,
      ...(slot.converter || cable.lane === undefined ? {} : {lane: both ? 0 : cable.lane}), ...version }
  };
}

export function deletion(slot: Slot, version: DropVersion) {
  return slot.kind ? {
    action: 'wiring' as const, payload: { kind: 'remove' as const, to: 'out' as const, instance: slot.instance, ...version }
  } : {
    action: 'remove' as const, payload: { instance: slot.instance, ...version }
  };
}
