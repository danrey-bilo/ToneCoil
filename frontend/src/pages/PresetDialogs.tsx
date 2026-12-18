import { useCallback, useEffect, useState } from 'react';
import { formatDiagnostic } from '../i18n';
import { editor, send, type Model, type Translate } from '../api';
import type { PresetIntent, PresetNavigation } from '../api/commands';
import { Dialog } from '../shared/Dialog';

type PresetSave = { name: string; copy: boolean; generation: string; after: PresetNavigation | null };

function dispatch(navigation: PresetNavigation) {
  const { action, generation, presetEdits } = navigation;
  const version = { generation, presetEdits };
  if (action === 'load') send(action, { ...version, value: navigation.value });
  else if (action === 'step') send(action, { ...version, value: navigation.value });
  else send(action, version);
}

export function usePresetDialogs(model: Model, tr: Translate) {
  const [saving, setSaving] = useState<PresetSave | null>(null);
  const [pending, setPending] = useState<PresetNavigation | null>(null);
  const { generation, presetEdits, preset, dirty, comparison } = model;
  const save = saving?.generation === generation ? saving : null;
  const confirmation = pending?.generation === generation ? pending : null;

  useEffect(() => editor.on('confirmPresetNavigation', setPending), []);
  useEffect(() => {
    setSaving(current => current?.generation === generation ? current : null);
    setPending(current => current?.generation === generation ? current : null);
  }, [generation]);

  const beginSave = useCallback((copy = false, after: PresetNavigation | null = null) => {
    const suffix = tr('preset.copySuffix');
    const name = copy && preset ? preset.slice(0, 128 - suffix.length) + suffix : preset;
    setSaving({ name, copy, generation, after });
  }, [generation, preset, tr]);

  const leave = useCallback((intent: PresetIntent) => {
    const navigation = { ...intent, generation, presetEdits };
    if (dirty || comparison) setPending(navigation);
    else dispatch(navigation);
  }, [dirty, comparison, generation, presetEdits]);
  return {
    beginSave,
    leave,
    save,
    confirmation,
    rename: (name: string) => setSaving(current => current && { ...current, name }),
    cancelSave: () => { setSaving(null); setPending(save?.after ?? null); },
    cancelNavigation: () => setPending(null),
    submitSave: () => {
      if (save) send('save', { value: save.name, copy: save.copy, generation: save.generation, after: save.after });
    },
    saveAndContinue: () => {
      if (!confirmation) return;
      beginSave(false, confirmation);
      setPending(null);
    },
    discardAndContinue: () => {
      if (confirmation) dispatch(confirmation);
      setPending(null);
    }
  };
}

export function PresetDialogs({ dialogs, model, tr }: {
  dialogs: ReturnType<typeof usePresetDialogs>; model: Model; tr: Translate;
}) {
  const { save, confirmation } = dialogs;
  const [reload, setReload] = useState(false);
  const conflict = model.notice && 'id' in model.notice && model.notice.id === 'preset.sourceChanged';
  const pinned = model.chain.some(slot => slot.version);
  useEffect(() => { setReload(false); }, [model.generation, save?.copy, conflict]);
  return <>
    {save && (
      <Dialog tr={tr} title={tr(save.copy ? 'preset.saveCopyTitle' : 'preset.savePreset')}
        className="preset-save" close={dialogs.cancelSave}>
        <form onSubmit={event => {
          event.preventDefault();
          if (!conflict || save.copy) dialogs.submitSave();
        }}>
          <label>
            {tr('preset.name')}
            <input data-dialog-entry required maxLength={128} value={save.name}
              onChange={event => dialogs.rename(event.target.value)} />
          </label>
          {model.factoryPreset && (
            <p className="context" data-save-bank="user">{tr('preset.factoryCopyHint')}</p>
          )}
          {model.notice && <p role="status">{formatDiagnostic(model.notice, tr)}</p>}
          {model.comparison && <p className="context">{tr('compare.temporary')}</p>}
          {(pinned || !model.standalone) && <div className="format-warning">
            {pinned && <p>{tr('preset.format13')}</p>}
            {!model.standalone && <p>{tr('preset.dawCopy')}</p>}
          </div>}
          <div className="tools">
            <button className="primary" disabled={!!conflict && !save.copy}>
              {tr(save.copy || model.factoryPreset ? 'preset.saveCopy' : 'common.save')}
            </button>
            {!save.copy && !model.factoryPreset && model.presetFile && (conflict || save.name.trim() === model.preset) && (
              <button type="button" onClick={() => {
                dialogs.beginSave(true, save.after);
                if (save.name.trim() !== model.preset) dialogs.rename(save.name);
              }}>{tr('preset.saveAs')}</button>
            )}
            {conflict && !save.copy && <button type="button" data-action="reload-preset"
              onClick={() => setReload(true)}>{tr('preset.reload')}</button>}
          </div>
          {reload && conflict && <Dialog title={tr('preset.reload')} tr={tr} close={() => setReload(false)}>
            <p>{tr('preset.reloadWarning')}</p>
            <div className="dialog-foot">
              <button type="button" autoFocus onClick={() => setReload(false)}>{tr('common.cancel')}</button>
              <button type="button" data-action="confirm-reload" onClick={() => {
                send('reloadPreset', { generation: model.generation, presetEdits: model.presetEdits });
                setReload(false);
              }}>{tr('preset.reload')}</button>
            </div>
          </Dialog>}
          {!conflict && <details>
            <summary>{tr('preset.exportCompatible')}</summary>
            <p>{tr('preset.exportHint')}</p>
            <button type="button" data-action="compatible-preset" onClick={() => send('exportPreset', {
              generation: model.generation, presetEdits: model.presetEdits
            })}>{tr('preset.exportFile')}</button>
          </details>}
        </form>
      </Dialog>
    )}
    {confirmation && (
      <Dialog tr={tr} title={tr('preset.unsavedChanges')} close={dialogs.cancelNavigation}>
        <p>{tr('preset.confirmSave')}</p>
        {model.comparison && <p>{tr('compare.temporary')}</p>}
        <button className="primary" onClick={dialogs.saveAndContinue}>{tr('preset.saveAndContinue')}</button>{' '}
        <button onClick={dialogs.cancelNavigation}>{tr('common.cancel')}</button>{' '}
        <button data-action="discard-preset-changes" onClick={dialogs.discardAndContinue}>{tr('preset.discardChanges')}</button>
      </Dialog>
    )}
  </>;
}
