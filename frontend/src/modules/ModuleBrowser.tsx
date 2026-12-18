import { memo, useEffect, useMemo, useRef, useState, type PointerEvent } from 'react';
import { type Effect, type Model, type PickerMode, type Translate, send } from '../api';
import { formatDiagnostic } from '../i18n';
import { Dialog } from '../shared/Dialog';
import { Icon } from '../shared/Icon';
import { familyName } from './families';
import { DeviceImage } from './DeviceImage';
import { ChannelFork } from '../board/ChannelFork';
import './library.css';

const allChannels = 0;

export function filterModules(library: readonly Effect[], { query, family }: { query: string; family: string }, tr: Translate) {
  const needle = query.trim().toLocaleLowerCase();
  return library.filter(effect => {
    if (family && effect.family !== family) return false;
    if (!needle) return true;
    return [effect.name, effect.family, familyName(effect.family, tr), effect.collection, effect.description,
      effect.conversion && tr(effect.conversion === 'split' ? 'board.splitName' : 'board.sumName')]
      .join(' ').toLocaleLowerCase().includes(needle);
  });
}

type CardPointer = PointerEvent<HTMLButtonElement>;
type Placement = {
  active: boolean;
  dragged(): boolean;
  start(event: CardPointer, effect: Effect, lane: number, canScroll: boolean): void;
  move(event: CardPointer): void;
  finish(event: CardPointer): void;
};

export const ModuleBrowser = memo(function ModuleBrowser({
  model,
  mode,
  placement,
  close,
  tr
}: {
  model: Model;
  mode: PickerMode;
  placement?: Placement;
  close(): void;
  tr: Translate;
}) {
  useEffect(() => {
    send('picker', { value: true });
    return () => send('picker', { value: false });
  }, []);
  const [query, setQuery] = useState(''),
    [family, setFamily] = useState('');
  const focusSearch = typeof window !== 'undefined' && window.matchMedia('(pointer: fine)').matches;
  const target = model.chain.find((slot) => slot.instance === model.selected);
  const full = mode !== 'replace' && !!model.boardFull;
  const title = mode === 'add' ? tr('settings.library')
    : mode === 'replace' ? tr('library.replaceModule') : tr('library.addModule');
  const items = model.library;
  const categories = useMemo(() => [...new Set(items.map(item => item.family))].sort(), [items]);
  const noDevices = !model.hasModules || (model.pickerOpen && !items.some(item => !item.converter));
  const compatible = (e: Effect) => {
    if (full) return false;
    if (typeof mode === 'object') return true;
    if (mode === 'replace') return e.canReplace;
    return mode === 'insert' ? e.canInsert : e.canAppend;
  };
  const results = useMemo(() => query || family ? filterModules(items, { query, family }, tr) : items,
    [items, query, family, tr]);
  const grid = useRef<HTMLDivElement>(null);
  const [overflow, setOverflow] = useState(false);
  useEffect(() => {
    const list = grid.current;
    if (!list) return;
    // Allow vertical drags from the entire card whenever there is nothing to scroll.
    const measure = () => setOverflow(list.scrollHeight > list.clientHeight);
    const observer = new ResizeObserver(measure);
    observer.observe(list);
    measure();
    return () => observer.disconnect();
  }, [results]);
  const select = (e: Effect) => {
    if (placement?.active || compatible(e) === false) return;
    if (typeof mode === 'object') {
      const { to, inlet, previous, previousPort } = mode;
      send('wiring', { to, inlet, previous, previousPort, kind: 'insert', value: e.id,
        generation: model.generation, presetEdits: model.presetEdits });
    } else if (mode === 'replace') {
      if (target) send('replace', { instance: target.instance, value: e.id, generation: model.generation, presetEdits: model.presetEdits });
    } else if (mode === 'add' || target) {
      send('add', {
        value: e.id,
        before: mode === 'insert' ? (target?.instance ?? '0') : '0',
        lane: allChannels,
        presetEdits: model.presetEdits,
        generation: model.generation
      });
    }
    close();
  };
  return (
    <Dialog bare tr={tr} title={title} close={close} className={'module-dialog' + (placement?.active ? ' placing' : '')}>
      <section className="library-panel">
        <header>
          <h2><Icon name="library"/>{title}</h2>
          {placement && <span className="library-hint">{tr('board.dragHint')}</span>}
          <button className="close-dialog" aria-label={tr('common.close')} onClick={close}>×</button>
        </header>
        {full && <p className="context" role="status">{tr('board.limitReached')}</p>}
        {noDevices && model.libraryReady && <p className="context">{tr('library.getStarted')}</p>}
        {typeof mode === 'object' && <p className="context">{mode.label}</p>}
        {typeof mode === 'string' && mode !== 'add' && target && (
          <p className="context">
            {tr(mode === 'replace' ? 'library.replaceTarget' : 'library.insertTarget', { name: target.name })}
          </p>
        )}
        <div className="browser-filters">
          <label className="library-search">
            <Icon name="search"/>
            <input type="search" data-dialog-entry={focusSearch || undefined}
              aria-label={tr('library.searchModules')} placeholder={tr('library.searchByNameOrType')}
              value={query} onChange={event => setQuery(event.target.value)} />
          </label>
          <select aria-label={tr('library.moduleType')} value={family} onChange={event => setFamily(event.target.value)}>
            <option value="">{tr('library.allTypes')}</option>
            {categories.map(f => <option key={f} value={f}>{familyName(f, tr)}</option>)}
          </select>
        </div>
        {results.length ? <div className="catalog module-results" ref={grid} data-scrollable={overflow}>
          {['devices', 'routing'].map(group => {
            const routing = group === 'routing';
            const rows = results.filter(e => (e.family === 'Routing') === routing);
            if (!rows.length) return null;
            return <div key={group} className={'library-group ' + group}>
              <h3>{tr(routing ? 'family.routing' : 'library.devices')} <span>{rows.length}</span></h3>
              <div className="library-cards">{rows.map(effect => {
                const unavailable = compatible(effect) === false;
                const category = familyName(effect.family, tr);
                const art = placement || effect.thumbnail ? effect.iconUrl || effect.photoUrl : effect.photoUrl || effect.iconUrl;
                const label = placement && tr(unavailable ? 'board.dragOnly' : 'board.dragModule', { name: effect.name });
                return <button key={effect.id} className="library-item" data-module={effect.id}
                  data-library-id={placement && effect.id} disabled={full || !placement && unavailable}
                  aria-label={label} title={label ?? (unavailable ? tr('library.unavailableAtThisPosition') : effect.description)}
                  onPointerDown={placement && (event => {
                    const canScroll = overflow && event.pointerType === 'touch' && !(event.target as Element).closest('.library-art');
                    placement.start(event, effect, allChannels, canScroll);
                  })}
                  onPointerMove={placement?.move} onPointerUp={placement?.finish}
                  onPointerCancel={placement?.finish} onLostPointerCapture={placement?.finish}
                  onClick={event => { if (!event.detail || !placement?.dragged()) select(effect); }}>
                  <span className="library-art">
                    {placement && <span className="drag-grip"><Icon name="grip"/></span>}
                    {effect.conversion ? <ChannelFork conversion={effect.conversion}/> : art ? <DeviceImage src={art} thumbnail={effect.thumbnail} /> :
                      <span aria-hidden="true" className="module-initial">{category.slice(0, 2).toLocaleUpperCase()}</span>}
                  </span>
                  <span className="library-name">
                    <b>{effect.name}</b>
                    <small>{effect.conversion ? tr(effect.conversion === 'split' ? 'routing.splitLevels' : 'routing.sumLevels') :
                      [category, effect.collection].filter(Boolean).join(' · ')}</small>
                  </span>
                  {placement && !unavailable && <Icon name="plus"/>}
                </button>;
              })}</div>
            </div>;
          })}
        </div> : <div className="empty-results">
          <b>{tr(model.libraryReady && model.pickerOpen ? 'library.noMatchingModules' : 'library.loadingLibrary')}</b>
          {(query || family) && <button onClick={() => { setFamily(''); setQuery(''); }}>{tr('library.clearFilters')}</button>}
        </div>}
        <div className="dialog-foot">
          <button onClick={() => send('audio')}>{tr('library.importNamWav')}</button>
        </div>
        {model.status.length > 0 && <p role="status">{model.status.map(message => formatDiagnostic(message, tr)).join(' ')}</p>}
      </section>
    </Dialog>
  );
});
