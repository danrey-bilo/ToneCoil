import { createContext, useContext, memo, useEffect, type CSSProperties } from 'react';
import { Handle, Position, EdgeLabelRenderer, useUpdateNodeInternals,
  type Node, type NodeProps, type Edge, type EdgeProps } from '@xyflow/react';
import { type Translate } from '../api';
import { cardInset, cardStopsDash, contactDash, pathColors, socketY, stereoOffset, terminalRadius, type Route, type makeRoom } from './boardLayout';
import { ChannelFork } from './ChannelFork';
import { endpointName, laneName, letter } from './routing';
import { familyName } from '../modules/families';
import { DeviceImage } from '../modules/DeviceImage';
import { AudioTile } from '../modules/AudioPedal';
import { audioPedal } from '../modules/localAudio';
import type { DropPreview, usePlacement } from './usePlacement';
import { tileLabel, type SlotFace } from './tiles';

export const BoardActions = createContext<{
  tr: Translate;
  preview: (DropPreview & NonNullable<ReturnType<typeof makeRoom>>) | null;
  placement: ReturnType<typeof usePlacement>['board'];
  openControls(id: string, inspector?: boolean): void;
  confirmRemoval(id: string): void;
  navigate(id: string, key: string): void;
}>({
  tr: id => id, preview: null, openControls() {}, navigate() {}, confirmRemoval() {},
  placement: { source: undefined, start() {}, move() {}, finish() {}, dragged: () => false }
});

export type Unit = Node<{ slot?: SlotFace; active: boolean; connected: boolean; inputs: number; outputs: number; channels: boolean; monoMonitor?: boolean }, 'unit'>;
export type Wire = Edge<{ route: Route; highlight?: boolean }, 'wire'>;

// React Flow needs measured endpoints to mount edges. Only the SVG path is visible.
function endpoints(side: 'in' | 'out', count: number, terminal?: 'mono' | 'stereo') {
  const position = (port: number) => {
    if (terminal === 'mono') return '50%';
    if (terminal === 'stereo') return port === 0 ? terminalRadius : 'calc(100% - ' + terminalRadius + 'px)';
    return 100 * (port + 1) / (count + 1) + '%';
  };
  return Array.from({ length: count }, (_, port) => (
    <Handle key={side + port} id={String(port)} type={side === 'in' ? 'target' : 'source'}
      position={side === 'in' ? Position.Left : Position.Right}
      isConnectable={false} aria-hidden="true" style={{ top: position(port), visibility: 'hidden' }}/>
  ));
}

export const PatchUnit = memo(function PatchUnit({ id, data }: NodeProps<Unit>) {
  const { tr, placement, openControls, navigate, preview, confirmRemoval } = useContext(BoardActions);
  const { slot, active } = data;
  const terminal = !slot, input = id === 'in';
  const router = slot?.kind ?? (data.channels ? slot?.conversion : undefined);
  const name = endpointName(id, tr, slot?.name) + (slot?.ordinal ? ' · ' + slot.ordinal : '');
  const ins = input ? 0 : data.inputs, outs = id === 'out' ? 0 : data.outputs;
  const inactive = !!slot?.conversion && data.channels && ins === outs;
  const portName = (port: number) => data.channels ? laneName(port + 1) : letter(port);
  const output = terminal && ins === 2 ? (data.monoMonitor ? 'mono' : 'stereo') : undefined;
  const refreshHandles = useUpdateNodeInternals();
  useEffect(() => refreshHandles(id), [id, ins, outs, output]);
  const art = slot?.art;
  const pedal = audioPedal(slot);
  const color = router ? '#8bbfae' : slot?.accent ?? '#c1ab85';
  return (
    <div className={'patch-unit' + (slot ? ' tc-pedal' : ' patch-terminal') + (router ? ' patch-router' : '')}
      style={{ '--unit-color': color, transform: 'translateX(' + (preview?.offsets.get(id) ?? 0) + 'px)' } as CSSProperties}
      data-photo={!!pedal || (!!art && !!slot?.tile && !router)} data-pedal={pedal} data-moving={placement.source === id}
      data-converter={data.channels && slot?.conversion ? slot.conversion : undefined}
      data-selected={active} data-off={inactive || slot?.bypassed || slot?.missing}
      data-disconnected={!input && !data.connected} data-instance={id} data-kind={router ?? (terminal ? id : 'effect')}>
      {endpoints('in', ins, output)}
      {terminal ? output === 'stereo' ?
        <div className="terminal-pair" style={{ '--jack-size': 2 * terminalRadius + 'px' } as CSSProperties}>
          {[0, 1].map(port => <div key={port} className="terminal-body" style={{ color: pathColors[port] }}>
            <b>{name} {portName(port)}</b>
          </div>)}
        </div> : <div className="terminal-body"><b>{output === 'mono' ? tr('routing.monoMonitor') : name}</b></div> :
        <button className="patch-face slot nopan" aria-pressed={active}
          title={name + ' · ' + tr('board.moveHint') + '\n' + tr('module.quickActions', { name })}
          aria-label={[name, tr('board.position', { number: slot.position }), inactive && tr('routing.inactive'), slot.bypassed && tr('board.bypassed'),
            slot.missing && tr('board.missing'), slot.releaseMissing && tr('status.releaseMissing')].filter(Boolean).join(' · ')}
          aria-haspopup="dialog"
          onPointerDown={event => placement.start(event, id)}
          onPointerMove={placement.move} onPointerUp={placement.finish}
          onPointerCancel={placement.finish} onLostPointerCapture={placement.finish}
          aria-keyshortcuts="Shift+F10 Delete Backspace"
          onContextMenu={event => {
            event.preventDefault();
            openControls(id, true);
          }}
          onClick={event => { if (!event.detail || !placement.dragged()) openControls(id); }}
          onKeyDown={e => {
            if (e.key === 'ContextMenu' || (e.shiftKey && e.key === 'F10')) {
              e.preventDefault();
              if (!e.repeat) openControls(id, true);
            }
            if (e.key === 'Delete' || e.key === 'Backspace') {
              e.preventDefault();
              e.stopPropagation();
              if (!e.repeat) confirmRemoval(id);
            }
            if (['ArrowLeft', 'ArrowRight', 'ArrowUp', 'ArrowDown', 'Home', 'End'].includes(e.key)) {
              e.stopPropagation();
              e.preventDefault();
              navigate(id, e.key);
            }
          }}>
          {data.channels && slot.conversion ? <ChannelFork conversion={slot.conversion}/> : router ? <>
            <span className="router-mark" aria-hidden="true">{ins + ' → ' + outs}</span>
            <strong>{name}</strong>
            {!inactive && <span className={'router-ports ' + router} aria-hidden="true">{Array.from({ length: slot.width ?? 2 }, (_, port) =>
              <i key={port} style={{ top: (port + 1) * 100 / ((slot.width ?? 2) + 1) + '%', color: pathColors[port] }}>{portName(port)}</i>)}</span>}
          </> : <>
            {pedal ? <AudioTile className="patch-product" kind={pedal} device={slot}/> :
              art ? <DeviceImage id={slot.id} className="patch-product" src={art} thumbnail={slot.thumbnail}
                boardValues={slot.boardValues} bypassed={slot.bypassed} instance={slot.instance}/> :
              <span className="patch-family">{familyName(slot.family, tr)}</span>}
            {slot.lane !== 0 && <span className="patch-side" style={{ color: pathColors[slot.lane - 1] }}>{laneName(slot.lane)}</span>}
            <strong>{slot.label}</strong>
            {slot.releaseMissing && <span className="revision-badge" title={tr('status.releaseMissing')}>!</span>}
            {slot.ordinal && <span className="patch-ordinal">{slot.ordinal}</span>}
          </>}
        </button>}
      {slot && active && <span className="selection-mark" aria-hidden="true">✓</span>}
      {slot?.missing && <span className="patch-missing">{tr('board.missing')}</span>}
      {endpoints('out', outs)}
    </div>
  );
});

function cableBend(x: number, fromY: number, toY: number, limit: number) {
  const radius = Math.min(Math.abs(toY - fromY) / 2, limit);
  if (!radius) return '';
  const bend = Math.sign(toY - fromY) * radius;
  return ' H ' + (x - radius) + ' Q ' + x + ' ' + fromY + ' ' + x + ' ' + (fromY + bend)
    + ' V ' + (toY - bend) + ' Q ' + x + ' ' + toY + ' ' + (x + radius) + ' ' + toY;
}

export const PatchWire = memo(function PatchWire(props: EdgeProps<Wire>) {
  const { preview: gap } = useContext(BoardActions);
  const { data } = props;
  if (!data) return null;
  const { route } = data;
  const { branch, cable, sourceY, targetY, turn, trackY } = route;
  const preview = gap?.wire === props.id ? gap.module : null;
  const pedal = audioPedal(preview);
  const left = route.left + (gap?.offsets.get(cable.from) ?? 0);
  const right = route.right + (gap?.offsets.get(cable.to) ?? 0);
  const inserting = gap?.wires.includes(props.id);
  const color = branch < 0 ? '#70d7bf' : pathColors[branch];
  const bends = (x1: number, y1: number, x2: number, y2: number) => {
    if (y1 === trackY && y2 === trackY) return '';
    if (!turn || x2 - x1 <= 2 * turn)
      return cableBend((x1 + x2) / 2, y1, y2, Math.min(7, (x2 - x1) / 2));
    const radius = Math.min(7, (x2 - x1) / 2 - turn, turn / 2);
    return cableBend(x1 + turn, y1, trackY, radius) + cableBend(x2 - turn, trackY, y2, radius);
  };
  let d = 'M ' + (left - route.sourceInset) + ' ' + sourceY;
  let landings = '';
  if (inserting && gap) {
    const lane = gap.wires.length === 2 ? (branch === 0 ? 1 : 2) : 0;
    const fallback = lane ? gap.y + (lane === 1 ? -1 : 1) * stereoOffset : gap.y;
    const sideY = socketY(gap.module, gap.size, gap.y, lane, fallback);
    const start = gap.middle - gap.size.width / 2, end = gap.middle + gap.size.width / 2;
    const inset = cardInset(gap.module, gap.size);
    if (cable.lane === 2 && cardStopsDash(gap.module)) landings += contactDash(start + inset, sideY);
    d += bends(left, sourceY, start, sideY) + ' H ' + (start + inset)
      + ' M ' + (end - inset) + ' ' + sideY + bends(end, sideY, right, targetY);
  } else {
    d += bends(left, sourceY, right, targetY);
  }
  d += ' H ' + (right + route.targetInset);
  if (route.dashLanding) landings += contactDash(right + route.targetInset, targetY);
  d += landings;
  return (
    <>
      <path className="react-flow__edge-path" data-wire={props.id} d={d} aria-hidden="true"
        strokeDasharray={cable.lane === 2 ? '10 4' : undefined}
        style={{ stroke: color, strokeWidth: inserting ? 4 : data.highlight ? 3.8 : 2.6,
          opacity: !inserting && data.highlight === false ? .38 : 1 }} />
      {preview && gap && <EdgeLabelRenderer>
        <div className="wire-preview" aria-hidden="true" data-photo={!!pedal || (!!preview.iconUrl && !!preview.tile)}
          data-converter={preview.conversion} data-pedal={pedal}
          style={{ ...gap.size, '--wire': color,
            transform: 'translate(-50%, -50%) translate(' + gap.middle + 'px, ' + gap.y + 'px)' } as CSSProperties}>
          {preview.conversion ? <ChannelFork conversion={preview.conversion}/> : <>
            {pedal ? <AudioTile className="patch-product" kind={pedal} device={preview}/> :
              preview.iconUrl && <DeviceImage id={preview.id} className="patch-product" src={preview.iconUrl} thumbnail={preview.thumbnail}
                boardValues={preview.boardValues} bypassed={preview.bypassed} instance={preview.instance}/>}
            <strong>{tileLabel(preview)}</strong>
          </>}
        </div>
      </EdgeLabelRenderer>}
    </>
  );
});
