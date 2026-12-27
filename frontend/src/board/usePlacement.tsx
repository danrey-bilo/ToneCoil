import { useEffect, useEffectEvent, useRef, useState, type PointerEvent } from 'react';
import { createPortal } from 'react-dom';
import { send, type Cable, type Effect, type Model, type Slot, type Translate } from '../api';
import { Icon } from '../shared/Icon';
import { DeviceImage } from '../modules/DeviceImage';
import { AudioTile } from '../modules/AudioPedal';
import { audioPedal } from '../modules/localAudio';
import { cableId } from './routing';
import { canRelocate, deviceTarget, insertion, relocate, type DropVersion } from './dropTarget';
import type { useBoardView } from './useBoardView';
import type { BoardLayout, Route } from './boardLayout';
import { tileLabel } from './tiles';
import { ChannelFork } from './ChannelFork';
import { clamp } from '../shared/clamp';

export type DropPreview = { wire: string; module: Effect & Partial<Pick<Slot, 'boardValues' | 'bypassed' | 'instance'>>; both: boolean };

type Drag = {
  wire: string;
  both: boolean;
  candidate: string;
  entered: number;
  module: Effect;
  source?: Slot;
  lane: number;
  canScroll: boolean;
  touch: boolean;
  version: DropVersion;
  pointer: number;
  startX: number;
  startY: number;
  x: number;
  y: number;
  moved: boolean;
};

type Props = {
  model: Model;
  confirmRemoval(slot: Slot): void;
  close(): void;
  layout: BoardLayout;
  camera: ReturnType<typeof useBoardView>;
  tr: Translate;
  highlight(preview: DropPreview | null): void;
};

function contains(rect: DOMRect | undefined, x: number, y: number) {
  return rect && x >= rect.left && x <= rect.right && y >= rect.top && y <= rect.bottom;
}

function positionTile(tile: HTMLDivElement, drag: Drag, rect: DOMRect | undefined,
  route: Pick<Route, 'left' | 'right' | 'trackY'> | undefined, view: Props['camera']['view']) {
  // A long parallel path can have its insertion preview entirely off screen.
  const previewVisible = rect && route && contains(rect,
    rect.left + (route.left + route.right) * view.zoom / 2 + view.x, rect.top + route.trackY * view.zoom + view.y);
  tile.hidden = !!previewVisible;
  if (tile.hidden) return;
  const w = tile.offsetWidth / 2, h = tile.offsetHeight / 2;
  const left = clamp(drag.x, w, window.innerWidth - w);
  const top = clamp(drag.touch ? drag.y - h - 12 : drag.y, h, window.innerHeight - h);
  tile.style.transform = 'translate(' + left + 'px,' + top + 'px)';
}

export function usePlacement({ model, close, layout, camera, tr, highlight, confirmRemoval }: Props) {
  const [active, setActive] = useState<Drag | null>(null);
  const [removing, setRemoving] = useState(false);
  const trash = useRef<HTMLDivElement>(null);
  const dragged = useRef(false);
  const drag = useRef<Drag | null>(null);
  const settle = useRef<number | undefined>(undefined);
  const ghost = useRef<HTMLDivElement>(null);
  const { viewport, view, pan } = camera;

  function target(x: number, y: number, rect = viewport.current?.getBoundingClientRect()) {
    if (!rect || !contains(rect, x, y)) return;
    const current = drag.current;
    if (!current) return;
    const drop = deviceTarget(layout, (x - rect.left - view.x) / view.zoom,
      (y - rect.top - view.y) / view.zoom, current.module);
    if (drop && (!current.source || canRelocate(current.source, drop.cable, drop.both))) return drop;
  }

  function cancel() {
    window.clearTimeout(settle.current);
    settle.current = undefined;
    drag.current = null;
    setActive(null);
    setRemoving(false);
    highlight(null);
  }

  function dismiss() {
    cancel();
    close();
  }

  const track = useEffectEvent((current: Drag, now: number, elapsed: number, dwell: number) => {
    const { x, y } = current;
    const rect = viewport.current?.getBoundingClientRect();
    const overTrash = !!current.source && !!contains(trash.current?.getBoundingClientRect(), x, y);
    if (overTrash !== removing) setRemoving(overTrash);
    const drop = overTrash ? undefined : target(x, y, rect);
    const wire = drop ? cableId(drop.cable) : '';
    const both = drop?.both ?? false;
    const candidate = both ? wire + '/both' : wire;
    if (candidate !== current.candidate) {
      current.candidate = candidate;
      current.entered = now;
    }
    // A quick sweep from the library should not open every cable it crosses.
    if ((wire !== current.wire || both !== current.both) && (!wire || current.wire || now - current.entered >= 40)) {
      current.wire = wire;
      current.both = both;
      highlight(wire ? { wire, module: current.module, both } : null);
    }
    if (ghost.current) {
      const route = current.both ? layout.pairs.get(current.wire) : layout.routes.get(current.wire);
      positionTile(ghost.current, current, rect, route, view);
    }
    if (overTrash || !rect || !contains(rect, x, y)) return false;
    const dx = x < rect.left + 32 ? -1 : x > rect.right - 32 ? 1 : 0;
    const dy = y < rect.top + 26 ? -1 : y > rect.bottom - 26 ? 1 : 0;
    if (!dx && !dy) return false;
    // Only a deliberate hold near the edge should scroll the board.
    if (dwell >= 160) pan(dx * elapsed * .52, dy * elapsed * .36);
    return true;
  });

  useEffect(() => {
    if (!active) return;
    const escape = (event: KeyboardEvent) => {
      if (event.key === 'Escape') {
        event.preventDefault();
        dismiss();
      }
    };
    let frame = 0, last = performance.now(), dwell = 0;
    const follow = (now: number) => {
      const current = drag.current;
      if (!current) return;
      const elapsed = Math.min(40, Math.max(0, now - last));
      last = now;
      dwell = track(current, now, elapsed, dwell) ? dwell + elapsed : 0;
      frame = requestAnimationFrame(follow);
    };
    frame = requestAnimationFrame(follow);
    window.addEventListener('keydown', escape);
    window.addEventListener('blur', dismiss);
    return () => {
      cancelAnimationFrame(frame);
      window.removeEventListener('keydown', escape);
      window.removeEventListener('blur', dismiss);
    };
  }, [active, highlight, close]);

  // A changed patch invalidates the insertion points seen when the drag started.
  useEffect(() => () => {
    if (drag.current) close();
    cancel();
  }, [layout, model.generation, model.presetEdits, highlight, close]);

  useEffect(() => {
    const current = drag.current;
    if (current && !current.source
      && !model.library.some(item => item.id === current.module.id)) dismiss();
  }, [model.library]);

  function start(event: PointerEvent<HTMLButtonElement>, module: Effect, lane: number, canScroll: boolean, source?: Slot) {
    if (event.button !== 0 || !event.isPrimary || drag.current) return;
    dragged.current = false;
    if (settle.current !== undefined) cancel();
    event.currentTarget.setPointerCapture(event.pointerId);
    const version = { generation: model.generation, presetEdits: model.presetEdits };
    drag.current = {
      module, source, lane, canScroll, version, pointer: event.pointerId, touch: event.pointerType === 'touch',
      wire: '', both: false, candidate: '', entered: 0, moved: false,
      startX: event.clientX, startY: event.clientY, x: event.clientX, y: event.clientY
    };
  }

  function move(event: PointerEvent<HTMLButtonElement>) {
    const current = drag.current;
    if (!current || current.pointer !== event.pointerId) return;
    current.x = event.clientX;
    current.y = event.clientY;
    if (current.moved) return;
    const dx = current.x - current.startX, dy = current.y - current.startY;
    if (Math.hypot(dx, dy) < 7 || (current.canScroll && Math.abs(dy) > Math.abs(dx))) return;
    current.moved = true;
    dragged.current = true;
    setActive(current);
  }

  function finish(event: PointerEvent<HTMLButtonElement>) {
    const current = drag.current;
    if (!current || current.pointer !== event.pointerId) return;
    if (!current.moved) {
      drag.current = null;
      return;
    }
    const { source, version } = current;
    if (event.type !== 'pointerup' || model.generation !== version.generation
      || model.presetEdits !== version.presetEdits) return dismiss();
    if (source && contains(trash.current?.getBoundingClientRect(), event.clientX, event.clientY)) {
      dismiss();
      if (source.kind || source.canBypass === false) confirmRemoval(source);
      else send('remove', { instance: source.instance, ...version });
      return;
    }
    const drop = target(event.clientX, event.clientY);
    if (!drop) return dismiss();
    const { cable, both } = drop;
    const command = source ? relocate(model, source.instance, version, cable, both)
      : insertion(model, current.module.id, version, cable, current.lane, both);
    if (!command) return dismiss();
    drag.current = null;
    setActive(null);
    setRemoving(false);
    // Keep the gap until the host publishes its edit. A rejected command may leave the layout unchanged.
    if (current.wire !== cableId(cable) || current.both !== both) highlight(null);
    settle.current = window.setTimeout(cancel, 400);
    if (command.action === 'wiring') send('wiring', command.payload);
    else if (command.action === 'move') send('move', command.payload);
    else send('add', command.payload);
    close();
  }

  const startSlot = (event: PointerEvent<HTMLButtonElement>, id: string) => {
    const source = model.chain.find(slot => slot.instance === id);
    if (source) start(event, source, source.lane, false, source);
  };
  const handlers = { move, finish, dragged: () => dragged.current };
  const pedal = audioPedal(active?.module);
  const overlay = active && createPortal(<>
    {active.source && <div ref={trash} data-action="trash" className="drop-trash" data-over={removing} role="status">
      <Icon name="trash"/>{tr(removing ? 'board.releaseRemove' : 'board.dropRemove')}
    </div>}
    <div className="module-ghost" ref={ghost} data-photo={!!pedal || !!active.module.tile} data-removing={removing} aria-hidden="true">
      {active.module.conversion ? <ChannelFork conversion={active.module.conversion}/> : <>
        {pedal ? <AudioTile kind={pedal} device={active.module}/> :
          active.module.iconUrl && <DeviceImage id={active.module.id} src={active.module.iconUrl} thumbnail={active.module.thumbnail}
            boardValues={active.source?.boardValues} bypassed={active.source?.bypassed} instance={active.source?.instance}/>}
        <strong>{tileLabel(active.module)}</strong>
      </>}
    </div>
  </>, document.body);
  return {
    overlay, dismiss,
    canDrop: (cable: Cable, both: boolean) => !!active && !active.module.converter
      && (!active.source || canRelocate(active.source, cable, both)),
    library: { active: !!active && !active.source, start, ...handlers },
    board: { source: active?.source?.instance, start: startSlot, ...handlers }
  };
}
