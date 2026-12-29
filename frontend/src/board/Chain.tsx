import { memo, useCallback, useEffect, useMemo, useState, type RefObject, type ReactNode } from 'react';
import { send, type Model, type PickerMode, type Translate } from '../api';
import type { Viewport } from '@xyflow/react';
import { Dialog } from '../shared/Dialog';
import { EquipmentPanel, equipmentFor } from '../modules/EquipmentPanel';
import { hasMicrophoneLevels } from '../modules/MicrophoneLevels';
import { PanelFeedback, PanelReadout } from '../modules/hardware/Readout';
import { BoardSelectors, SelectorContext } from '../modules/hardware/V3MCard';
import { CryToe } from '../modules/hardware/CryBabyCase';
import { drawingFor } from '../modules/hardware/registry';
import { AudioPanel } from '../modules/AudioPedal';
import { ModuleBrowser } from '../modules/ModuleBrowser';
import { audioPedal } from '../modules/localAudio';
// Workspace defaults precede inspector styles.
import './chain.css';
import { ModuleInspector } from '../modules/ModuleInspector';
import { MissingModules } from '../modules/ModuleRecovery';
import { PatchBoard } from './PatchBoard';
import { deletion } from './dropTarget';
import { Icon } from '../shared/Icon';
import { RouterInspector } from './RouterInspector';
import './patch.css';

// The native dialog makes the entire board inert. Live edits only change
// the panel in front, and the next complete snapshot refreshes the tiles.
// On close, always render the latest command version before enabling input.
const BoardBackdrop = memo(function BoardBackdrop({ children }: {
  snapshot?: Model; children: ReactNode;
}) {
  return children;
}, (a, b) => !!a.snapshot && a.snapshot === b.snapshot);

export const Chain = memo(function Chain({
  model, snapshot,
  requestedSlot, selectionHandled,
  tr,
  boardZoom,
  camera, presetBar
}: {
  presetBar: ReactNode;
  camera: RefObject<{ view: Viewport; generation: string } | null>;
  model: Model;
  snapshot: Model;
  requestedSlot?: string;
  selectionHandled(): void;
  tr: Translate;
  boardZoom: number;
}) {
  const selected = model.chain.findIndex(s => s.instance === model.selected);
  const slot = model.chain[selected];
  const [dialog, setDialog] = useState<{
    instance: string; generation: string; inspector: boolean; magnified?: boolean;
    choosingModel?: boolean; replacement?: string; speaker?: boolean; rear?: boolean; levelsHidden?: boolean; toe?: boolean;
  } | null>(null);
  const openControls = useCallback((instance: string, inspector = false) =>
    setDialog({ instance, generation: model.generation, inspector }), [model.generation]);
  useEffect(() => {
    if (!requestedSlot) return;
    send('inspect', { instance: requestedSlot, generation: model.generation });
    openControls(requestedSlot, true);
    selectionHandled();
  }, [requestedSlot, model.generation, openControls, selectionHandled]);
  const { generation, presetEdits } = model;
  // A swap gets a new slot instance. Follow only the model requested from this panel.
  useEffect(() => {
    if (!dialog?.replacement || dialog.generation !== generation || slot?.instance === dialog.instance) return;
    setDialog(slot?.id === dialog.replacement
      ? { ...dialog, instance: slot.instance, replacement: undefined } : null);
  }, [dialog, generation, slot]);
  const selectors = useMemo(() => new BoardSelectors(), [generation]);
  const [removal, setRemoval] = useState<{ instance: string; generation: string; presetEdits: string } | null>(null);
  const confirmRemoval = useCallback((instance: string) => {
    setRemoval({ instance, generation, presetEdits });
  }, [generation, presetEdits]);
  const removeSlot = removal?.generation === generation && removal.presetEdits === presetEdits
    ? model.chain.find(s => s.instance === removal.instance) : undefined;
  const branch = removeSlot?.kind || removeSlot?.canBypass === false;
  const [request, setRequest] = useState<{ mode: PickerMode; generation: string; presetEdits: string } | null>(null);
  const picker = request?.generation === generation && request.presetEdits === presetEdits ? request.mode : null;
  const openPicker = (mode: PickerMode) => {
    setDialog(null);
    setRequest({ mode, generation, presetEdits });
  };
  const closePicker = useCallback(() => setRequest(null), []);
  const equipment = dialog ? equipmentFor(slot) : undefined;
  const pedal = !slot?.missing && !slot?.parametersFailed ? audioPedal(slot) : undefined;
  const hasPanel = !!pedal || !!equipment;
  const showEquipment = hasPanel && !dialog?.inspector;
  const drawing = showEquipment && dialog ? drawingFor(slot) : undefined;
  const reversible = (drawing?.pages.length ?? 0) > 1;
  const wah = drawing?.slug === 'dunlop-gcb95';
  const combo = equipment?.kind === 'combo';
  const cabinet = combo && dialog?.speaker ? equipment.cabinet : equipment?.kind === 'cabinet' ? equipment : undefined;
  return <div className="tc-workspace">
    <SelectorContext.Provider value={selectors}>
      <BoardBackdrop snapshot={dialog && dialog.generation === generation && slot?.instance === dialog.instance ? snapshot : undefined}>
        <PatchBoard model={model} openPicker={openPicker} openControls={openControls} tr={tr}
          confirmRemoval={confirmRemoval} presetBar={presetBar} savedView={camera} boardZoom={boardZoom} picker={picker} closePicker={closePicker}>
          {model.libraryReady && <MissingModules key={generation} chain={model.chain} tr={tr}/>}
        </PatchBoard>
      </BoardBackdrop>
    </SelectorContext.Provider>
    {slot && dialog?.instance === slot.instance && dialog.generation === model.generation && (dialog.choosingModel && pedal ?
      <ModuleBrowser tr={tr} model={model} mode="replace"
        close={() => setDialog({ ...dialog, choosingModel: false })}
        audioPicker={{ kind: pedal, choose: replacement => setDialog({ ...dialog, choosingModel: false, replacement }) }}/> :
      <Dialog tr={tr} key={slot.instance}
      bare className={showEquipment ? 'equipment-dialog' : 'board-controls-dialog'}
      title={hasPanel ? slot.name : tr('common.controls')} close={() => setDialog(null)}>
      <PanelFeedback>
      <div className="inspector-actions">
        {showEquipment && <PanelReadout/>}
        {showEquipment && (combo || reversible) && (
          <div className="tw-faces" role="group" aria-label={slot.name}>
            <button type="button" data-action="show-amp" aria-pressed={!dialog.speaker && !dialog.rear}
              onClick={()=>setDialog({...dialog,speaker:false,rear:false,magnified:false})}>
              {tr(reversible ? 'equipment.front' : 'tweed.controls')}
            </button>
            {reversible && <button type="button" data-action="show-rear" aria-pressed={!!dialog.rear}
              onClick={()=>setDialog({...dialog,speaker:false,rear:true,magnified:false})}>
              {tr('equipment.rear')}
            </button>}
            {combo && <button type="button" data-action="show-mics" aria-pressed={!!dialog.speaker}
              onClick={()=>setDialog({...dialog,speaker:true,rear:false,magnified:false})}>
              {tr('tweed.mics')}
            </button>}
          </div>
        )}
        {wah && <button type="button" data-action="show-toe" aria-pressed={!!dialog.toe}
          aria-label={tr('equipment.toe')} title={tr('equipment.toe')}
          onClick={() => setDialog({ ...dialog, toe: !dialog.toe, magnified: false })}>
          <Icon name="inspect"/>
        </button>}
        {showEquipment && (wah || equipment?.kind==='cabinet') && slot.canBypass && <button type="button"
          data-action={wah ? 'wah-power' : 'cabinet-power'} aria-pressed={!slot.bypassed}
          aria-label={tr('board.bypass',{name:slot.name})} title={tr('board.bypass',{name:slot.name})}
          onClick={()=>send('bypass',{instance:slot.instance,value:!slot.bypassed,generation})}>
          <Icon name="power"/>
        </button>}
        {showEquipment && cabinet && hasMicrophoneLevels(slot,cabinet) &&
          <button type="button" data-action="mic-levels" aria-pressed={!dialog.levelsHidden}
            aria-label={tr('cabinet.micLevels')} title={tr('cabinet.micLevels')}
            onClick={()=>setDialog({...dialog,levelsHidden:!dialog.levelsHidden,magnified:false})}>
            <Icon name="micLevels"/>
          </button>}
        {showEquipment && <button type="button" data-action="panel-zoom" aria-pressed={!!dialog.magnified}
          aria-label={tr('equipment.enlarge')} title={tr(dialog.magnified ? 'equipment.fit' : 'equipment.enlarge')}
          onClick={() => setDialog({ ...dialog, magnified: !dialog.magnified, toe: false })}>
          <Icon name={dialog.magnified ? 'fit' : 'magnify'} />
        </button>}
        {hasPanel && <button type="button" className="panel-toggle" data-action="panel-toggle"
          title={tr(showEquipment ? 'module.allControls' : 'module.panelView')}
          aria-label={tr(showEquipment ? 'module.allControls' : 'module.panelView')}
          onClick={() => setDialog({ ...dialog, inspector: !dialog.inspector })}>
          {showEquipment ? <Icon name="settings" /> : tr('module.panelView')}
        </button>}
        <button type="button" data-action="remove-slot" aria-label={tr('module.removeDevice', { name: slot.name })}
          title={tr('routing.remove')} onClick={() => confirmRemoval(slot.instance)}><Icon name="trash" /></button>
        <button type="button" data-action="close-controls" aria-label={tr('common.close')} title={tr('common.close')}
          onClick={() => setDialog(null)}><Icon name="close" /></button>
      </div>
      {showEquipment && pedal ? <AudioPanel kind={pedal} slot={slot} generation={generation} tr={tr}
        magnified={dialog.magnified} changeModel={() => setDialog({ ...dialog, choosingModel: true })}/> :
        showEquipment && equipment ? <EquipmentPanel speaker={dialog.speaker} levelsHidden={dialog.levelsHidden} rear={dialog.rear} selectors={selectors} slot={slot} equipment={equipment} generation={model.generation} tr={tr}
        magnified={dialog.magnified} /> :
        slot.kind ? <RouterInspector slot={slot} model={model} tr={tr}/> :
        <ModuleInspector slot={slot} index={selected} model={model} openPicker={openPicker} tr={tr}/>}
      {wah && dialog.toe && <CryToe label={tr('equipment.toe')}/>}
      </PanelFeedback>
    </Dialog>)}
    {removeSlot && <Dialog tr={tr} close={() => setRemoval(null)}
      title={branch ? tr(removeSlot.kind === 'mix' ? 'routing.removeMixer' : removeSlot.kind ? 'routing.removeSplitter' : 'module.removeThisBranch')
        : tr('module.removeConfirm', { name: removeSlot.name })}>
      <p>{branch ? tr(removeSlot.kind === 'mix' ? 'routing.removeMixerHint' : removeSlot.kind ? 'routing.removeSplitterHint' : 'module.removeBranchHint')
        : tr('module.removeDetails')}</p>
      <div className="dialog-foot">
        <button autoFocus onClick={() => setRemoval(null)}>{tr('common.cancel')}</button>
        <button className="disconnect" data-action="confirm-removal" onClick={() => {
          const command = deletion(removeSlot, { generation, presetEdits });
          if (command.action === 'wiring') send('wiring', command.payload);
          else send('remove', command.payload);
          setDialog(null);
          setRemoval(null);
        }}>{tr('routing.remove')}</button>
      </div>
    </Dialog>}
  </div>;
});
