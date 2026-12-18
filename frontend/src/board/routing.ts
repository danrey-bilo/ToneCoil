import type { Cable, PortTarget, Slot, Translate } from '../api';

export const letter = (index: number) => String.fromCharCode(65 + index);
export const laneName = (lane: number) => lane === 1 ? 'L' : 'R';
export const cableId = (c: Cable) => [c.from, c.outlet, c.to, c.inlet].join(':');
export const socket = (c: Cable): PortTarget => ({
  to: c.to, inlet: c.inlet, previous: c.from, previousPort: c.outlet
});
export const inputCount = (s?: Pick<Slot, 'kind' | 'width'>) => s?.kind === 'mix' ? (s.width ?? 2) : 1;
export const outputCount = (s?: Pick<Slot, 'kind' | 'width'>) => s?.kind === 'split' ? (s.width ?? 2) : 1;

export function endpointName(id: string, tr: Translate, name?: string) {
  if (id === 'in') return tr('common.input');
  if (id === 'out') return tr('common.output');
  return name ?? id;
}

export type CableIndex = {
  incoming: ReadonlyMap<string, readonly Cable[]>;
  outgoing: ReadonlyMap<string, readonly Cable[]>;
};

export function indexCables(cables: readonly Cable[]): CableIndex {
  const incoming = new Map<string, Cable[]>();
  const outgoing = new Map<string, Cable[]>();
  const add = (index: Map<string, Cable[]>, id: string, cable: Cable) => {
    const group = index.get(id);
    if (group) group.push(cable);
    else index.set(id, [cable]);
  };
  for (const cable of cables) {
    add(incoming, cable.to, cable);
    add(outgoing, cable.from, cable);
  }
  return { incoming, outgoing };
}

export function connectionAllowed(index: CableIndex, from: string, outlet: number, to: string, inlet: number) {
  if (from === 'out' || to === 'in' || from === to) return false;

  // Count fan-out after freeing this input.
  let connections = 0;
  for (const cable of index.outgoing.get(from) ?? []) {
    if (cable.outlet === outlet && !(cable.to === to && cable.inlet === inlet)) ++connections;
  }
  if (connections >= 4) return false;

  const seen = new Set([to]);
  const pending = [to];
  while (pending.length) {
    const current = pending.pop()!;
    for (const cable of index.outgoing.get(current) ?? []) {
      if (cable.to === from) return false;
      if (seen.has(cable.to)) continue;
      seen.add(cable.to);
      pending.push(cable.to);
    }
  }
  return true;
}

export function traceCables(index: CableIndex, node: string) {
  const highlighted = new Set<string>();
  // Trace both directions independently at junctions.
  for (const upstream of [false, true]) {
    const cables = upstream ? index.incoming : index.outgoing;
    const seen = new Set([node]);
    const pending = [node];
    while (pending.length) {
      const current = pending.pop()!;
      for (const cable of cables.get(current) ?? []) {
        highlighted.add(cableId(cable));
        const next = upstream ? cable.from : cable.to;
        if (seen.has(next)) continue;
        seen.add(next);
        pending.push(next);
      }
    }
  }
  return highlighted;
}
