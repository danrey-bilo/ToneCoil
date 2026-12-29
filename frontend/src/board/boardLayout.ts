import type { Cable, Effect, Slot } from '../api';
import cardContacts from '../modules/hardware/cardContacts.json';
import { audioPedal, pedalSize } from '../modules/localAudio';
import { cableId, letter, inputCount, outputCount, type CableIndex } from './routing';

export const pathColors = ['#e8b665', '#7ec8b4', '#91baf4', '#d2a3d8'];
export type Box = { x: number; y: number; width: number; height: number; caption?: number };
export type Route = {
  cable: Cable;
  left: number;
  right: number;
  sourceInset: number;
  targetInset: number;
  dashLanding?: boolean;
  sourceY: number;
  targetY: number;
  turn: number;
  trackY: number;
  branch: number;
};

export const defaultTileSize = 116;
export const terminalRadius = 30;
export const stereoOffset = 32;
const maxBend = 37;

// Only a complete presentation replaces the host's square placeholder.
export function deviceSize(effect: Effect, fallback: number) {
  if (effect.conversion) return { width: 88, height: 96 };
  if (audioPedal(effect)) return pedalSize;
  const tile = effect.tile;
  if (effect.iconUrl && tile && [tile.width, tile.height].every(n => Number.isInteger(n) && n >= 48 && n <= 384))
    return tile;
  return { width: fallback, height: fallback };
}

// Card PNG/WebP margins and object-fit:contain letterboxing are not
// physical gaps in the signal line. Keep all logical hit areas unchanged.
export function cardInset(effect: Effect, size: Pick<Box,'width'|'height'>) {
  if (!effect.iconUrl || !effect.tile) return 0;
  const fallback = size.width / 16;
  const card = cardContacts[effect.id as keyof typeof cardContacts];
  if (!card || !Object.prototype.hasOwnProperty.call(cardContacts, effect.id)) return fallback;
  const scale = Math.min(size.width / card.width, size.height / card.height);
  const padding = (size.width - card.width * scale) / 2;
  // A calibrated stereo pair uses the same overlap on both sides.
  // On wide heads the generic padding pushes the whole first dash
  // under the shell. Its following space may then reach the edge.
  // A lead curving around the side wall can cross the dash before the
  // wall itself. Keep both intersections within the same opaque dash.
  const overlap = 'overlap' in card ? card.overlap : 6;
  const measured=padding + card.margin * scale + overlap;
  return Math.min(size.width / 2, cardStopsDash(effect)?measured:Math.max(fallback,measured));
}

// Fractions are measured on the artwork before object-fit letterboxing.
// Index zero is the mono connection, followed by the two stereo lanes.
export function socketY(effect: Effect | undefined, size: Pick<Box, 'width' | 'height'>,
                        centre: number, lane: number, fallback: number) {
  if (!effect?.tile || !effect.iconUrl) return fallback;
  const card = cardContacts[effect.id as keyof typeof cardContacts];
  if (!card || !('socketY' in card) || card.socketY[lane] === undefined) return fallback;
  const height = Math.min(size.height, size.width * card.height / card.width);
  return centre + height * (card.socketY[lane] - .5);
}

// Where the right input meets a calibrated photo, six units of the line
// are under the frame. Start a fresh dash across those six plus the four
// units that can fall in a gap. Leave the logical path and hit area intact.
export function cardStopsDash(effect?: Effect) {
  if (!effect?.tile || !effect.iconUrl) return false;
  const card = cardContacts[effect.id as keyof typeof cardContacts];
  return !!card && 'dashLanding' in card && card.dashLanding === true;
}

export function contactDash(x: number, y: number) {
  return ' M ' + (x - 10) + ' ' + y + ' H ' + x;
}

function commonPath(paths: string[]) {
  let shared = paths[0] ?? '';
  for (const path of paths) while (!path.startsWith(shared)) shared = shared.slice(0, -1);
  return shared;
}

// Reserve a row for each branch, including open outputs.
export function arrange(chain: readonly Slot[], cables: readonly Cable[], index: CableIndex, width: number, monoMonitor = false) {
  const ids = ['in', ...chain.map(s => s.instance), 'out'];
  const slots = new Map(chain.map(s => [s.instance, s]));
  const { incoming, outgoing } = index;
  const channelMap = cables[0]?.lane !== undefined;
  const stereo = channelMap && cables.some(c => c.lane);
  const ports = new Map(ids.map(id => [id, {
    inputs: channelMap ? (incoming.get(id)?.length ?? 0) : inputCount(slots.get(id)),
    outputs: channelMap ? (outgoing.get(id)?.length ?? 0) : outputCount(slots.get(id))
  }]));
  const waits = new Map(ids.map(id => [id, incoming.get(id)?.length ?? 0]));
  const queue = ids.filter(id => waits.get(id) === 0);
  const columns = new Map<string, number>();
  const tracks = new Map<string, string>();
  const wireTrack = new Map<string, string>();
  const reserved = new Set<string>();
  for (let cursor = 0; cursor < queue.length; ++cursor) {
    const id = queue[cursor];
    const slot = slots.get(id);
    const ins = incoming.get(id) ?? [];
    const column = ins.reduce((x, c) => {
      // Leave room for the parallel returns of a directly connected split and mixer.
      const minGap = slot?.kind === 'mix' && slots.get(c.from)?.kind === 'split' ? 2 : 1;
      return Math.max(x, minGap + (columns.get(c.from) ?? 0));
    }, 1);
    columns.set(id, id === 'in' ? 0 : column);
    const inputTracks = ins.map(c => wireTrack.get(cableId(c)) ?? '');
    let track = commonPath(inputTracks);
    if (!ins.length && slot) track = '~' + id.padStart(16, '0') + '/';
    // Preserve rows when a mixer input opens.
    if (slot?.kind === 'mix' && ins.length < inputCount(slot) && /^[A-D]$/.test(track.slice(-1))
      && inputTracks.every(path => path === track))
      track = track.slice(0, -1);
    tracks.set(id, track);

    const outs = outgoing.get(id) ?? [];
    const groups = new Map<number, Cable[]>();
    for (const cable of outs) {
      const group = groups.get(cable.outlet);
      if (group) group.push(cable);
      else groups.set(cable.outlet, [cable]);
    }
    if (slot?.kind === 'split')
      for (let port = 0; port < outputCount(slot); ++port) reserved.add(track + letter(port));
    for (const c of outs) {
      let branch = track;
      if (slot?.kind === 'split') branch += letter(c.outlet);
      const group = groups.get(c.outlet)!;
      if (group.length > 1) branch += letter(group.indexOf(c));
      wireTrack.set(cableId(c), channelMap ? (c.lane ? letter(c.lane - 1) : '') : branch);
      const remaining = waits.get(c.to)! - 1;
      waits.set(c.to, remaining);
      if (!remaining) queue.push(c.to);
    }
  }

  const paths = [...new Set([...tracks.values(), ...wireTrack.values(), ...reserved])].sort();
  const rows = new Map<string, number>();
  let rowCount = 0;
  // Sorted prefixes share their first leaf's row. Keep row zero free of isolated modules.
  paths.forEach((path, i) => {
    if (rowCount === 0 && path.startsWith('~')) ++rowCount;
    rows.set(path, rowCount);
    if (!paths[i + 1]?.startsWith(path)) ++rowCount;
  });
  const rowOf = (path = '') => stereo && !path ? .5 : rows.get(path) ?? 0;
  const sizes = new Map(chain.map(slot => [slot.instance, deviceSize(slot, width)]));
  const height = Math.max(width, ...[...sizes.values()].map(size => size.height));
  const spacing = channelMap ? 76 : Math.round(width * .72);
  const stepX = width + spacing;
  const separateRows = chain.some(slot => tracks.get(slot.instance));
  const stepY = stereo && !separateRows ? 2 * stereoOffset : height + 58;
  const lastColumn = Math.max(2, columns.get('out') ?? 0, ...chain.map(s => (columns.get(s.instance) ?? 1) + 1));
  columns.set('out', lastColumn);

  // Parallel branches share column centres while retaining each device's own dimensions.
  const widths = Array<number>(lastColumn + 1).fill(0);
  for (const [id, size] of sizes) {
    const column = columns.get(id) ?? 1;
    widths[column] = Math.max(widths[column], size.width);
  }
  const centres = [0];
  for (let column = 1; column <= lastColumn; ++column)
    centres.push(centres[column - 1] + ((widths[column - 1] || width) + (widths[column] || width)) / 2 + spacing);

  const boxes = new Map<string, Box>();
  const taken = new Set<string>();
  for (const id of ids) {
    const column = columns.get(id) ?? 1;
    let row = rowOf(tracks.get(id));
    while (taken.has(column + '/' + row)) ++row;
    taken.add(column + '/' + row);
    rowCount = Math.max(rowCount, row + 1);
    const stereoOut = id === 'out' && channelMap && ports.get(id)?.inputs === 2 && !monoMonitor;
    const size = sizes.get(id) ?? (stereoOut ? { width: 146, height: 2 * (stereoOffset + terminalRadius) }
      : { width: Math.max(70, width - 16), height: 54 });
    // Narrow pedals need both lines of the external caption (10px gap, two 18px lines).
    const slot = slots.get(id);
    const caption = audioPedal(slot) ? 46 : slot?.iconUrl && slot.tile ? 28 : 0;
    boxes.set(id, { x: centres[column] - size.width / 2, y: row * stepY - size.height / 2, ...size, caption });
  }
  // Extend only the drawing under the sockets and transparent margins of device photos.
  const inset = (id: string, box: Box) => {
    const slot = slots.get(id);
    if (!slot) return id === 'out' && stereo && !monoMonitor && ports.get(id)?.inputs === 2
      ? terminalRadius : box.width / 2;
    return cardInset(slot, box);
  };
  // Shared stereo devices have a common socket pitch regardless of photo height.
  const portY = (box: Box, port: number, count: number) => channelMap && count === 2
    ? box.y + box.height / 2 + (port ? 1 : -1) * Math.min(stereoOffset, box.height / 2 - 5)
    : box.y + box.height * (port + 1) / (count + 1);
  const routes = new Map<string, Route>();
  for (const cable of cables) {
    const track = wireTrack.get(cableId(cable)) ?? '';
    const row = rowOf(track);
    const letterIndex = track.charCodeAt(track.length - 1) - 65;
    const branch = letterIndex >= 0 && letterIndex < 4 ? letterIndex : -1;
    const source = boxes.get(cable.from)!, target = boxes.get(cable.to)!;
    const left = source.x + source.width, right = target.x;
    const outputs = ports.get(cable.from)!.outputs;
    const trackStart = portY(source, cable.outlet, outputs);
    const sourceY = outputs > 2 ? trackStart : socketY(slots.get(cable.from), source,
      source.y + source.height / 2, outputs === 2 ? cable.outlet + 1 : 0, trackStart);
    const inputs = ports.get(cable.to)!.inputs;
    const trackEnd = channelMap && cable.to === 'out' && monoMonitor && inputs === 2
      ? stepY / 2 : portY(target, cable.inlet, inputs);
    const targetY = inputs > 2 ? trackEnd : socketY(slots.get(cable.to), target,
      target.y + target.height / 2, inputs === 2 ? cable.inlet + 1 : 0, trackEnd);
    // Keep insertion points on their original tracks, even for offset jacks.
    // A pedal on one side never diverts the other cable.
    const trackY = cable.lane && outputs === 2 && inputs === 2 ? trackStart : row * stepY;
    // Drawing and drop detection must use the same staggered bends at each router.
    const turn = sourceY === trackY && targetY === trackY ? 0
      : Math.min(maxBend, (right - left) * .4) * (branch > 0 ? 1 - (branch - 1) * .26 : .82);
    const route: Route = {
      cable, left, right, sourceY, targetY, turn, trackY, branch,
      sourceInset: inset(cable.from, source), targetInset: inset(cable.to, target),
      dashLanding: cable.lane === 2 && cardStopsDash(slots.get(cable.to))
    };
    routes.set(cableId(cable), route);
  }
  // Keep the two open cables at each legal insertion point, including gaps
  // between independent effects on parallel lanes. Never pair separate splits.
  const pairs = new Map<string, Pick<Route, 'cable' | 'left' | 'right' | 'trackY'> & { wires: string[] }>();
  if (stereo) {
    const open = new Map<number, Route>();
    for (const id of ids) {
      const a = open.get(1), b = open.get(2);
      if (a && b && (a.cable.to === id || b.cable.to === id)) {
        const cable = a.cable.to === id ? a.cable : b.cable;
        const left = Math.max(a.left, b.left), right = Math.min(a.right, b.right);
        if (right > left) pairs.set(cableId(cable), {
          // Keep Stereo on the centre line even when just one lane diverges.
          cable, wires: [cableId(a.cable), cableId(b.cable)], left, right, trackY: stepY / 2
        });
      }
      for (const c of incoming.get(id) ?? []) if (c.lane) open.delete(c.lane);
      for (const c of outgoing.get(id) ?? []) if (c.lane) open.set(c.lane, routes.get(cableId(c))!);
    }
  }
  // Photographic tiles place their caption outside the image's clickable rectangle.
  const bottom = Math.max((rowCount - 1) * stepY + height / 2, ...chain.map(slot => {
    const box = boxes.get(slot.instance)!;
    return box.y + box.height + (box.caption ?? 0);
  }));
  return { boxes, ports, channelMap, routes, pairs, rowCount, stepX, stepY, height, bottom, spacing, width };
}

export type BoardLayout = ReturnType<typeof arrange>;

// Keep the logical routes fixed for hit testing. Moving a block must not move the drop target under the pointer.
export function makeRoom(layout: BoardLayout, wire: string, effect?: Effect, both = false) {
  const target = layout.routes.get(wire);
  if (!target) return null;
  const pair = both ? layout.pairs.get(wire) : effect?.conversion === 'sum'
    ? [...layout.pairs.values()].find(group => group.wires.includes(wire)) : undefined;
  const { left, right } = pair ?? target;
  const middle = (left + right) / 2;
  const size = effect ? deviceSize(effect, layout.width) : { width: layout.width, height: layout.width };
  const offset = Math.max(12, (size.width + 2 * layout.spacing - (right - left)) / 2);
  const offsets = new Map<string, number>();
  for (const [id, box] of layout.boxes) {
    const distance = box.x + box.width / 2 - middle;
    // A block on a parallel path may already sit directly above or below the gap.
    const delta = Math.abs(distance) < box.width / 2 ? 0 : Math.sign(distance) * offset;
    offsets.set(id, delta);
  }
  // Keep the other cable visible beside a large single-lane photo during a drag.
  let y = pair?.trackY ?? target.trackY;
  if (!pair && (effect?.tile || audioPedal(effect)) && target.cable.lane && layout.pairs.size) {
    const side = target.cable.lane === 1 ? -1 : 1;
    // Reserve room for the name below L and the fixed-size R badge above its photo.
    const clearance = size.height / 2 + 24;
    y = layout.stepY / 2 + side * Math.max(Math.abs(y - layout.stepY / 2), clearance);
  }
  return { offsets, middle, size, wires: pair?.wires ?? [wire], y };
}
