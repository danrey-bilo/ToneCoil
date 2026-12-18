import { useState } from 'react';
import { send, type Model, type Translate } from '../api';
import { Dialog } from '../shared/Dialog';
import { Icon } from '../shared/Icon';
import { matchesPreset, parseTags, usePresetPreferences, type Preset } from './presetPreferences';

export function Presets({
  model,
  tr,
  open,
  load,
  retry
}: {
  model: Model;
  tr: Translate;
  open(): void;
  load(id: string): void;
  retry(): void;
}) {
  const [query, setQuery] = useState(''),
    [bank, setBank] = useState('');
  const [deleting, setDeleting] = useState<Model['presets'][number] & Pick<Model, 'generation' | 'presetEdits'>>();
  const closeDelete = () => setDeleting(undefined);
  const prefs = usePresetPreferences();
  const [editing, setEditing] = useState<Preset>();
  const busy = model.presetsLoading || model.presetsError;
  const banks = [...new Set(model.presets.map((p) => p.bank).filter(Boolean))].sort();
  const presets = model.presets.filter(p => matchesPreset(p, prefs.get(p), query, bank));
  return (
    <section className="panel presets-page">
      <header className="section-head">
        <h2>{tr('preset.presetLibrary')}</h2>
        <button onClick={open}>{tr('preset.openFile')}</button>
      </header>
      <div className="browser-filters">
        <input
          type="search"
          placeholder={tr('preset.searchEverything')}
          aria-label={tr('preset.findPreset')}
          value={query}
          onChange={(e) => setQuery(e.target.value)}
        />
        <select
          aria-label={tr('preset.presetBank')}
          value={bank}
          onChange={(e) => setBank(e.target.value)}>
          <option value="">{tr('preset.allBanks')}</option>
          <option value=":mine">{tr('preset.myPresets')}</option>
          <option value=":favorites">{tr('preset.favorite')}</option>
          {banks
            .filter((b) => b !== 'User')
            .map((b) => (
              <option key={b}>{b}</option>
            ))}
        </select>
      </div>
      {prefs.unsaved && <p role="status">{tr('preset.tagFailed')}</p>}
      <div className="preset-list" aria-busy={model.presetsLoading}>
        {presets.map((p) => (
          <div className="preset-row" key={p.id}>
            <button className="preset-open" aria-current={p.id === model.presetFile ? true : undefined}
              onClick={() => load(p.id)}>
              <b>{p.name}{!!prefs.get(p).tags.length && <small>{prefs.get(p).tags.join(' · ')}</small>}</b>
              <span>{p.user ? tr('preset.myPresets') : p.bank}</span>
              {p.id === model.presetFile && <small>{tr('preset.active')}</small>}
            </button>
            <button type="button" className="preset-mark" aria-pressed={prefs.get(p).favorite}
              title={tr('preset.favorite')} aria-label={tr('preset.favoriteNamed', { name: p.name })}
              data-action="favorite" onClick={() => prefs.set(p, { favorite: !prefs.get(p).favorite })}>
              <Icon name="star" />
            </button>
            <button type="button" className="preset-mark" data-action="tags"
              title={tr('preset.tags')} aria-label={tr('preset.tagsNamed', { name: p.name })}
              onClick={() => setEditing(p)}><Icon name="tag" /></button>
            {p.user && p.stamp && (
              <button type="button" className="preset-delete" data-action="delete-preset" disabled={busy}
                title={tr('preset.delete')} aria-label={tr('preset.deleteNamed', { name: p.name })}
                aria-haspopup="dialog" onClick={() => setDeleting({ ...p,
                  generation: model.generation, presetEdits: model.presetEdits })}>
                <Icon name="trash" />
              </button>
            )}
          </div>
        ))}
      </div>
      {editing && <Dialog title={tr('preset.tags')} tr={tr} close={() => setEditing(undefined)}>
        <form onSubmit={event => {
          event.preventDefault();
          prefs.set(editing, { tags: parseTags(String(new FormData(event.currentTarget).get('tags'))) });
          setEditing(undefined);
        }}>
          <label>{editing.name}<input name="tags" maxLength={272} data-dialog-entry defaultValue={prefs.get(editing).tags.join(', ')} /></label>
          <p className="context">{tr('preset.tagHint')}</p>
          {!!editing.modules?.length && <p>{editing.modules.join(' · ')}</p>}
          <button type="submit" className="primary">{tr('common.save')}</button>
        </form>
      </Dialog>}
      {deleting?.stamp && deleting.generation === model.generation && deleting.presetEdits === model.presetEdits && (
        <Dialog tr={tr} title={tr('preset.deleteQuestion')} close={closeDelete} className="preset-delete-dialog">
          <p className="preset-delete-name"><Icon name="trash" />{deleting.name}</p>
          <p>{tr(deleting.id === model.presetFile ? 'preset.deleteActive' : 'preset.deleteHint')}</p>
          <div className="dialog-foot">
            <button type="button" data-action="cancel-delete" onClick={closeDelete}>{tr('common.cancel')}</button>
            <button type="button" data-action="confirm-delete" disabled={busy} onClick={() => {
              if (!deleting.stamp) return;
              send('deletePreset', { value: deleting.id, stamp: deleting.stamp,
                generation: deleting.generation, presetEdits: deleting.presetEdits });
              closeDelete();
            }}>{tr('preset.delete')}</button>
          </div>
        </Dialog>
      )}
      {model.presetsLoading && <p role="status">{tr('preset.loadingCatalog')}</p>}
      {model.presetsError && (
        <div className="empty-results">
          <p role="status">{tr('preset.catalogUnavailable')}</p>
          <button onClick={retry}>{tr('preset.retryCatalog')}</button>
        </div>
      )}
      {!model.presetsLoading && !model.presetsError && !!model.presetUnreadableFolders.length && (
        <div className="empty-results">
          <details>
            <summary>{tr('preset.unreadableFolders', { count: model.presetUnreadableFolders.length })}</summary>
            <ul>
              {model.presetUnreadableFolders.map((folder) => <li key={folder}>{folder}</li>)}
            </ul>
          </details>
          <button onClick={retry}>{tr('preset.retryCatalog')}</button>
        </div>
      )}
      {!model.presetsLoading && !model.presetsError && !presets.length && (
        <div className="empty-results">
          <h3>{tr('preset.noMatchingPresets')}</h3>
          {bank || query ? (
            <button
              onClick={() => {
                setQuery('');
                setBank('');
              }}>
              {tr('library.clearFilters')}
            </button>
          ) : (
            <p>
              {tr('preset.emptyLibraryHint')}
            </p>
          )}
        </div>
      )}
    </section>
  );
}
