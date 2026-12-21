import { useState, useMemo, useCallback, type CSSProperties, type ReactNode, type RefObject } from 'react';
import { ReactFlow, type Viewport } from '@xyflow/react';
import '@xyflow/react/dist/style.css';
import { type Cable, type Model, type PickerMode, type Translate, send } from '../api';
import { arrange, makeRoom, defaultTileSize } from './boardLayout';
import { Icon } from '../shared/Icon';
import { usePlacement, type DropPreview } from './usePlacement';
import { ModuleBrowser } from '../modules/ModuleBrowser';
import { audioPedal } from '../modules/localAudio';
import { useBoardView } from './useBoardView';
import { cableId, indexCables, laneName, traceCables } from './routing';
import { tileFaces } from './tiles';
import { BoardActions, PatchUnit, PatchWire, type Unit, type Wire } from './PatchNodes';
import { CableDialog, type CableMenu } from './CableDialog';
import { Dialog } from '../shared/Dialog';
import { SignalMap } from './SignalMap';

const nodeTypes = { unit: PatchUnit }, edgeTypes = { wire: PatchWire };

export function PatchBoard({ model, openPicker, openControls, tr, children, savedView, presetBar,
  boardZoom, picker, closePicker, confirmRemoval }: {
  confirmRemoval(id: string): void;
  savedView: RefObject<{ view: Viewport; generation: string } | null>;
  boardZoom: number; presetBar: ReactNode; picker: PickerMode | null; closePicker(): void;
  model: Model; openPicker(mode: PickerMode): void; openControls(id: string, inspector?: boolean): void; tr: Translate; children?: ReactNode;
}) {
  const [channels, setChannels] = useState(false);
  const [menu, setMenu] = useState<(CableMenu & { generation: string; presetEdits: string }) | null>(null);
  const [hovered, setHovered] = useState('');
  const wiring = useMemo(() => model.cables.map(c => cableId(c) + '/' + (c.lane ?? '')).join(','), [model.cables]);
  const geometry = useMemo(() => model.chain.map(s => [s.instance, s.kind, s.conversion, s.width, s.tile?.width, s.tile?.height, !!s.iconUrl, audioPedal(s)].join('/')).join(','), [model.chain]);
  const index = useMemo(() => indexCables(model.cables), [wiring]);
  const layout = useMemo(() => arrange(model.chain, model.cables, index, defaultTileSize, model.monoMonitor), [geometry, index, model.monoMonitor]);
  // Animate previews and cancellations in the current layout only. A committed insertion already moves the nodes.
  const [drag, setDrag] = useState<{ layout: typeof layout; preview: DropPreview | null } | null>(null);
  const highlight = useCallback((preview: DropPreview | null) => {
    setDrag(current => preview ? { layout, preview } : current?.preview ? { ...current, preview: null } : current);
  }, [layout]);
  const preview = drag?.layout === layout ? drag.preview : null;
  const gap = useMemo(() => preview && makeRoom(layout, preview.wire, preview.module, preview.both), [layout, preview]);
  const camera = useBoardView(layout, model.selected, model.generation, savedView, boardZoom, gap?.middle);
  const { viewport, view, limits, pan } = camera;
  const { zoom } = view;
  const overflow = limits.x.max - limits.x.min;
  const faces = useMemo(() => tileFaces(model.chain, index), [model.chain, index]);
  const appearance = useMemo(() => JSON.stringify(faces), [faces]);
  const slots = useMemo(() => new Map(faces.map(slot => [slot.instance, slot])), [appearance]);
  const traced = useMemo(() => hovered ? traceCables(index, hovered) : null, [hovered, index]);

  const nodes = useMemo((): Unit[] => [...layout.boxes].map(([id, box]) => ({
    id, type: 'unit', position: { x: box.x, y: box.y }, width: box.width, height: box.height,
    draggable: false, selectable: false, focusable: false, deletable: false,
    data: { slot: slots.get(id), ...layout.ports.get(id)!, channels: layout.channelMap,
      monoMonitor: model.monoMonitor, active: model.selected === id, connected: index.incoming.has(id) }
  })), [layout, slots, index, model.selected, model.monoMonitor]);
  const edges = useMemo((): Wire[] => {
    return model.cables.map(c => {
      const id = cableId(c), route = layout.routes.get(id)!;
      return {
        id, type: 'wire', source: c.from, sourceHandle: String(c.outlet), target: c.to, targetHandle: String(c.inlet),
        focusable: false, selectable: false, reconnectable: false,
        data: { route, highlight: traced?.has(id) }
      };
    });
  }, [wiring, layout, traced]);

  const placement = usePlacement({
    model, close: closePicker, layout, camera, tr, highlight,
    confirmRemoval: slot => confirmRemoval(slot.instance)
  });
  const choose = useCallback((id: string) => {
    send('inspect', { instance: id, generation: model.generation });
  }, [model.generation]);
  const controls = useCallback((id: string, inspector = false) => {
    choose(id);
    openControls(id, inspector);
  }, [choose, openControls]);
  const after = (id: string) => index.outgoing.get(id)?.reduce<Cable | undefined>(
    (best, cable) => !best || cable.outlet < best.outlet ? cable : best, undefined
  ) ?? index.incoming.get('out')?.[0];
  const connectMenu = () => {
    const cable = after(model.selected);
    setMenu({ to: cable?.to ?? 'out', inlet: cable?.inlet ?? 0,
      generation: model.generation, presetEdits: model.presetEdits });
  };
  const navigate = useCallback((id: string, key: string) => {
    const current = layout.boxes.get(id)!;
    const ordered = [...slots.keys()].sort((a, b) => {
      const first = layout.boxes.get(a)!, second = layout.boxes.get(b)!;
      return first.x + first.width / 2 - (second.x + second.width / 2)
        || first.y + first.height / 2 - (second.y + second.height / 2);
    });
    let next = key === 'Home' ? ordered[0] : key === 'End' ? ordered[ordered.length - 1] : undefined;
    if (!next) {
      const horizontal = key === 'ArrowLeft' || key === 'ArrowRight';
      const direction = key === 'ArrowLeft' || key === 'ArrowUp' ? -1 : 1;
      let nearest = Infinity;
      for (const other of ordered) {
        const box = layout.boxes.get(other)!;
        const dx = box.x + box.width / 2 - (current.x + current.width / 2);
        const dy = box.y + box.height / 2 - (current.y + current.height / 2);
        const axis = horizontal ? dx : dy;
        if (axis * direction <= 0) continue;
        const transverse = horizontal ? dy : dx;
        const distance = Math.abs(axis) + 2 * Math.abs(transverse);
        if (distance < nearest) { nearest = distance; next = other; }
      }
    }
    if (!next || next === id) return;
    choose(next);
    const button = viewport.current?.querySelector<HTMLButtonElement>('[data-instance="' + next + '"] .slot');
    button?.focus({ preventScroll: true });
  }, [layout, choose, slots, viewport]);
  const actions = {
    tr, openControls: controls, navigate, placement: placement.board, confirmRemoval,
    preview: preview && gap ? { ...preview, ...gap } : null
  };
  const disconnected = !index.incoming.has('out');
  const dropLane = preview && !preview.module.converter ? layout.routes.get(preview.wire)?.cable.lane : undefined;
  const legacyChannels = !layout.channelMap && !model.patched && !!model.map?.edges.some(e => e.path !== 0);
  return (
    <section className="tc-board patch-board" aria-label={tr('nav.signalChain')}>
      <header className="patch-toolbar">
        {presetBar}
        <div className="patch-tools">
          {(['undo', 'redo'] as const).map(action => {
            const label = tr(action === 'undo' ? 'board.undo' : 'board.redo');
            return <button key={action} data-action={action} aria-label={label} title={label}
              disabled={!(action === 'undo' ? model.canUndo : model.canRedo)}
              onClick={() => send(action, { generation: model.generation, presetEdits: model.presetEdits })}>
              <Icon name={action} />
            </button>;
          })}
          {model.patched && <button data-action="wire-connect" onClick={connectMenu} aria-label={tr('board.connect')}
            title={tr('board.connect')}><Icon name="connect"/><span>{tr('board.connect')}</span></button>}
        </div>
        <div className="patch-view-tools">
          {legacyChannels && <button onClick={() => setChannels(true)} title={tr('board.showChannelMap')}>L/R</button>}
          <button className="library-toggle" aria-haspopup="dialog" aria-expanded={picker === 'add'}
            onClick={() => openPicker('add')}
            data-action="library" aria-label={tr('settings.library')} title={tr('settings.library')}>
            <Icon name="library"/><span>{tr('settings.library')}</span></button>
        </div>
      </header>
      <div className="patch-canvas">
        {children}
        <div className="patch-viewport chain" ref={viewport}
          style={{ '--tile': defaultTileSize + 'px' } as CSSProperties} data-sliding={drag?.layout === layout}
          onWheel={camera.onWheel} onFocusCapture={camera.onFocus}>
          {model.chain.length === 0 && !preview && <button className="empty-chain" onClick={() => openPicker('add')}>
            <Icon name="library"/>{tr('board.emptyChain')}
          </button>}
          {!preview && (placement.board.source || placement.library.active) && [...layout.pairs].map(([wire, pair]) =>
            <div className="drop-guides" key={wire} aria-hidden="true"
              style={{ left: view.x + zoom * (pair.left + pair.right) / 2 }}>
              {pair.wires.map(key => {
                const { cable, trackY } = layout.routes.get(key)!;
                return placement.canDrop(cable, false) && <span className="stereo-drop" key={key} data-lane={cable.lane}
                  style={{ top: view.y + zoom * trackY }}>{laneName(cable.lane!)}</span>;
              })}
              {placement.canDrop(pair.cable, true) && <span className="stereo-drop"
                style={{ top: view.y + zoom * pair.trackY }}>{tr('board.stereo')}</span>}
            </div>)}
          {gap && preview && dropLane !== undefined && <span className="route-badge" role="status"
            data-lane={preview.both ? 0 : dropLane} style={{
              left: 'clamp(72px, ' + (view.x + zoom * gap.middle) + 'px, 100% - 72px)',
              top: 'clamp(19px, ' + (view.y + zoom * (gap.y - gap.size.height / 2) - 21) + 'px, 100% - 19px)'
            }}>
            {preview.both ? tr('board.stereoDrop') : dropLane ? laneName(dropLane) : tr('board.monoDrop')}
          </span>}
          <BoardActions.Provider value={actions}>
            <ReactFlow<Unit, Wire> nodes={nodes} edges={edges} nodeTypes={nodeTypes} edgeTypes={edgeTypes}
              minZoom={boardZoom} maxZoom={boardZoom} viewport={view} onViewportChange={camera.change}
              zoomOnScroll={false} zoomOnPinch={false} zoomActivationKeyCode={null}
              nodesDraggable={false} nodesFocusable={false} edgesFocusable={false} elementsSelectable={false}
              onNodeMouseEnter={(_, n) => setHovered(n.id)} onNodeMouseLeave={() => setHovered('')}
              nodesConnectable={false} edgesReconnectable={false}
              deleteKeyCode={null} multiSelectionKeyCode={null} selectionKeyCode={null} className="dark"
              zoomOnDoubleClick={false} preventScrolling={false} panOnDrag />
          </BoardActions.Provider>
        </div>
        {overflow > 0 && <div className="board-scroll" data-after-drop={!!drag?.preview}>
          <button onClick={() => pan(-layout.stepX * zoom)} disabled={view.x >= limits.x.max}
            aria-label={tr('board.scrollLeft')}><Icon name="left"/></button>
          <input type="range" min={0} max={overflow} step="any" value={limits.x.max - view.x}
            aria-label={tr('board.scrollPosition')} onChange={event => camera.change({ ...view,
              x: limits.x.max - event.target.valueAsNumber })} />
          <button onClick={() => pan(layout.stepX * zoom)} disabled={view.x <= limits.x.min}
            aria-label={tr('board.scrollRight')}><Icon name="right"/></button>
        </div>}
        {disconnected && <div className="patch-notice" role="status">
          {tr('board.outputDisconnected')}
        </div>}
      </div>
      {picker && <ModuleBrowser tr={tr} model={model} mode={picker} close={placement.dismiss}
        placement={picker === 'add' ? placement.library : undefined} /> }
      {placement.overlay}
      {channels && legacyChannels && model.map && <Dialog tr={tr} title={tr('board.channelMap')} close={() => setChannels(false)} className="patch-channel-dialog">
        <SignalMap map={model.map} chain={model.chain} selected={model.selected} tr={tr} />
      </Dialog>}
      {menu && model.patched && menu.generation === model.generation && menu.presetEdits === model.presetEdits &&
        <CableDialog menu={menu} model={model} index={index} tr={tr}
        openPicker={openPicker} close={() => setMenu(null)} />}
    </section>
  );
}
