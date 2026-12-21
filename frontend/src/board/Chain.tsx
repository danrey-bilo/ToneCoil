import { memo, useCallback, useEffect, useMemo, useState, type RefObject, type ReactNode } from 'react';
import { send, type Model, type PickerMode, type Translate } from '../api';
import type { Viewport } from '@xyflow/react';
import { Dialog } from '../shared/Dialog';
import { EquipmentPanel, equipmentFor } from '../modules/EquipmentPanel';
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

export const Chain = memo(function Chain({
  model,
  requestedSlot, selectionHandled,
  tr,
  boardZoom,
  camera, presetBar
}: {
  presetBar: ReactNode;
  camera: RefObject<{ view: Viewport; generation: string } | null>;
  model: Model;
  requestedSlot?: string;
  selectionHandled(): void;
  tr: Translate;
  boardZoom: number;
}) {
  const selected = model.chain.findIndex(s => s.instance === model.selected);
  const slot = model.chain[selected];
  const [dialog, setDialog] = useState<{
    instance: string; generation: string; inspector: boolean; magnified?: boolean;
    choosingModel?: boolean; replacement?: string;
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
  const selectors = useMemo(() => new Map<string, number>(), [generation]);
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
  const equipment = equipmentFor(slot);
  const pedal = !slot?.missing && !slot?.parametersFailed ? audioPedal(slot) : undefined;
  const hasPanel = !!pedal || !!equipment;
  const showEquipment = hasPanel && !dialog?.inspector;
  return <div className="tc-workspace">
    <PatchBoard model={model} openPicker={openPicker} openControls={openControls} tr={tr}
      confirmRemoval={confirmRemoval} presetBar={presetBar} savedView={camera} boardZoom={boardZoom} picker={picker} closePicker={closePicker}>
      {model.libraryReady && <MissingModules key={generation} chain={model.chain} tr={tr}/>}
    </PatchBoard>
    {slot && dialog?.instance === slot.instance && dialog.generation === model.generation && (dialog.choosingModel && pedal ?
      <ModuleBrowser tr={tr} model={model} mode="replace"
        close={() => setDialog({ ...dialog, choosingModel: false })}
        audioPicker={{ kind: pedal, choose: replacement => setDialog({ ...dialog, choosingModel: false, replacement }) }}/> :
      <Dialog tr={tr} key={slot.instance}
      bare className={showEquipment ? 'equipment-dialog' : 'board-controls-dialog'}
      title={hasPanel ? slot.name : tr('common.controls')} close={() => setDialog(null)}>
      <div className="inspector-actions">
        {showEquipment && <button type="button" data-action="panel-zoom" aria-pressed={!!dialog.magnified}
          aria-label={tr('equipment.enlarge')} title={tr(dialog.magnified ? 'equipment.fit' : 'equipment.enlarge')}
          onClick={() => setDialog({ ...dialog, magnified: !dialog.magnified })}>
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
        showEquipment && equipment ? <EquipmentPanel selectors={selectors} slot={slot} equipment={equipment} generation={model.generation} tr={tr}
        magnified={dialog.magnified} /> :
        slot.kind ? <RouterInspector slot={slot} model={model} tr={tr}/> :
        <ModuleInspector slot={slot} index={selected} model={model} openPicker={openPicker} tr={tr}/>}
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
