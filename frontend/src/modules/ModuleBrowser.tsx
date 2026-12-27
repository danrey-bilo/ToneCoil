import { memo, useEffect, useMemo, useRef, useState, type PointerEvent } from 'react';
import { type Effect, type Model, type PickerMode, type Translate, send } from '../api';
import { formatDiagnostic } from '../i18n';
import { Dialog } from '../shared/Dialog';
import { Icon } from '../shared/Icon';
import { categoryCounts, categoryName, familyName, libraryCategory } from './families';
import { CategoryArt, ImpulsePreview } from './CategoryArt';
import { DeviceImage } from './DeviceImage';
import { AudioTile } from './AudioPedal';
import { audioPedal, impulseFormat, modelName, type PedalKind } from './localAudio';
import { ChannelFork } from '../board/ChannelFork';
import './library.css';

const allChannels = 0;

export function recentImport(items: readonly Effect[], family?: string) {
  return items.reduce((latest, item) => !family || item.family === family
    ? Math.max(latest, item.importedAt ?? 0) : latest, 0);
}

export function filterModules(library: readonly Effect[], { query, family }: { query: string; family: string }, tr: Translate) {
  const needle = query.trim().toLocaleLowerCase();
  return library.filter(effect => {
    if (family && libraryCategory(effect.family) !== family) return false;
    if (!needle) return true;
    return [effect.name, effect.family, familyName(effect.family, tr), effect.collection, effect.description,
      effect.namFormat === 'A2' ? 'A2 Lite' : effect.namFormat,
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

type BrowserProps = {
  model: Model;
  mode: PickerMode;
  placement?: Placement;
  audioPicker?: { kind: PedalKind; choose(id: string): void };
  close(): void;
  tr: Translate;
};

export const ModuleBrowser = memo(function ModuleBrowser(props: BrowserProps) {
  const { model, mode, placement, audioPicker, close, tr } = props;
  useEffect(() => {
    send('picker', { value: true });
    return () => send('picker', { value: false });
  }, []);
  const target = model.chain.find(slot => slot.instance === model.selected);
  const full = mode !== 'replace' && !!model.boardFull;
  const title = audioPicker ? tr(audioPicker.kind === 'ir' ? 'ir.chooseModel' : 'nam.chooseModel') : mode === 'add' ? tr('settings.library')
    : mode === 'replace' ? tr('library.replaceModule') : tr('library.addModule');
  const restricted = audioPicker?.kind;
  const [family, setFamily] = useState(restricted === 'ir' ? 'Impulse' : restricted === 'nam' ? 'Neural' : '');
  const [lastFamily, setLastFamily] = useState('');
  const [pendingImport, setPendingImport] = useState<{ family: string; since: number } | null>(null);
  const [batch, setBatch] = useState(0);
  const ready = model.libraryReady && model.pickerOpen;
  const noDevices = !model.library.some(item => !item.converter);

  const importAudio = (format: 'nam' | 'wav') => {
    const destination = format === 'nam' ? 'Neural' : 'Impulse';
    setPendingImport({ family: destination, since: recentImport(model.library, destination) });
    send('audio', { format });
  };
  // Only a new batch of the requested type should navigate away or reset the search.
  useEffect(() => {
    if (!pendingImport) return;
    const latest = recentImport(model.library, pendingImport.family);
    if (latest <= pendingImport.since) return;
    setBatch(latest);
    setFamily(pendingImport.family);
    setPendingImport(null);
  }, [model.library, pendingImport]);

  const back = () => {
    setLastFamily(family);
    setFamily('');
  };

  return (
    <Dialog bare tr={tr} title={title} close={close} className={'module-dialog' + (restricted ? ' ' + restricted + '-picker audio-picker' : '') + (placement?.active ? ' placing' : '')}>
      <section className="library-panel">
        <header>
          <h2><Icon name="library"/>{title}</h2>
          {!family ? <span className="library-hint">{tr('library.chooseCategory')}</span>
            : placement && <span className="library-hint">{tr('board.dragHint')}</span>}
          <button className="close-dialog" aria-label={tr('common.close')} onClick={close}>×</button>
        </header>
        {full && <p className="context" role="status">{tr('board.limitReached')}</p>}
        {!family && noDevices && ready && <p className="context">{tr('library.getStarted')}</p>}
        {typeof mode === 'object' && <p className="context">{mode.label}</p>}
        {!restricted && typeof mode === 'string' && mode !== 'add' && target && (
          <p className="context">
            {tr(mode === 'replace' ? 'library.replaceTarget' : 'library.insertTarget', { name: target.name })}
          </p>
        )}
        {family ? <LibraryShelf {...props} key={batch} family={family} batch={batch} back={back}/> :
          ready || model.library.length ? <Categories items={model.library} tr={tr} initial={lastFamily} open={setFamily}/> :
          <div className="empty-results" role="status">{tr('library.loadingLibrary')}</div>}
        <div className="dialog-foot">
          {restricted !== 'nam' && <button data-import="wav" onClick={() => importAudio('wav')}><Icon name="download"/>{tr('library.importIr')}</button>}
          {restricted !== 'ir' && <button data-import="nam" onClick={() => importAudio('nam')}><Icon name="download"/>{tr('library.importNam')}</button>}
        </div>
        {(!restricted || batch > 0 || pendingImport !== null) && model.status.length > 0 &&
          <p role="status">{model.status.map(message => formatDiagnostic(message, tr)).join(' ')}</p>}
      </section>
    </Dialog>
  );
});

function Categories({ items, tr, initial, open }: {
  items: readonly Effect[];
  tr: Translate;
  initial: string;
  open(category: string): void;
}) {
  const categories = useMemo(() => categoryCounts(items), [items]);
  const focus = useRef<HTMLButtonElement>(null);
  useEffect(() => { focus.current?.focus(); }, []);
  return <div className="library-categories" role="group" aria-label={tr('library.categories')}>
    {categories.map(([category, count]) => (
      <button key={category} className="library-category" data-family={category}
        ref={category === initial ? focus : undefined} onClick={() => open(category)}>
        <CategoryArt category={category}/>
        <span className="category-caption">
          <b>{categoryName(category, tr)}</b>
          <span className="library-count">{count}</span>
          <Icon name="right"/>
        </span>
      </button>
    ))}
  </div>;
}

export function LibraryShelf({ model, mode, placement, audioPicker, close, tr, family, batch, back }: BrowserProps & {
  family: string;
  batch: number;
  back(): void;
}) {
  const target = model.chain.find(slot => slot.instance === model.selected);
  const restricted = audioPicker?.kind;
  const activeLabel = tr(restricted === 'ir' ? 'ir.active' : 'nam.active');
  const full = mode !== 'replace' && !!model.boardFull;
  const [query, setQuery] = useState('');
  const search = useRef<HTMLInputElement>(null);
  const focusSearch = typeof window !== 'undefined' && window.matchMedia('(pointer: fine)').matches;
  useEffect(() => { if (focusSearch) search.current?.focus({ preventScroll: true }); }, [focusSearch]);
  const compatible = (e: Effect) => {
    if (full) return false;
    if (typeof mode === 'object') return true;
    if (mode === 'replace') return e.canReplace;
    return mode === 'insert' ? e.canInsert : e.canAppend;
  };
  const grid = useRef<HTMLDivElement>(null);
  const results = useMemo(() => {
    const items = restricted ? model.library.filter(item => audioPedal(item) === restricted) : model.library;
    const visible = filterModules(items, { query, family }, tr);
    if (!batch) return visible;
    return [...visible.filter(item => item.importedAt === batch), ...visible.filter(item => item.importedAt !== batch)];
  }, [model.library, restricted, query, family, batch, tr]);
  useEffect(() => {
    if (grid.current) grid.current.scrollTop = 0;
  }, [batch, query, family]);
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
      if (target && audioPicker) return audioPicker.choose(e.id);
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

  const impulse = family === 'Impulse';
  const group = family === 'Routing' ? 'routing' : impulse ? 'devices impulses' : 'devices';
  const emptyLabel = !model.libraryReady || !model.pickerOpen ? tr('library.loadingLibrary')
    : !query.trim() && family === 'Neural' ? tr('library.emptyNam')
    : !query.trim() && family === 'Impulse' ? tr('library.emptyIr') : tr('library.noMatchingModules');
  return <>
    <div className="browser-filters">
      {!restricted && <>
        <button className="library-back" onClick={back}><Icon name="left"/>{tr('library.categories')}</button>
        <h3>{categoryName(family, tr)} <span className="library-count">{results.length}</span></h3>
      </>}
      <label className="library-search">
        <Icon name="search"/>
        <input ref={search} type="search" data-dialog-entry={focusSearch || undefined}
          aria-label={tr('library.searchModules')} placeholder={tr('library.searchCategory')}
          value={query} onChange={event => setQuery(event.target.value)} />
      </label>
    </div>
    {results.length ? <div className="catalog module-results" ref={grid} data-scrollable={overflow}>
      <div className={'library-group ' + group}>
        <div className="library-cards">{results.map(effect => {
          const current = !!restricted && target?.id === effect.id;
          const pedal = audioPedal(effect);
          const unavailable = current || compatible(effect) === false;
          const category = familyName(effect.family, tr);
          const format = impulse ? impulseFormat(effect, tr) : effect.namFormat === 'A2' ? 'A2 / A2 Lite' : effect.namFormat;
          const note = current ? activeLabel : batch && batch === effect.importedAt ? tr('library.newImport') : '';
          const detail = effect.conversion ? tr(effect.conversion === 'split' ? 'routing.splitLevels' : 'routing.sumLevels')
            : [category, effect.collection].filter(Boolean).join(' · ');
          const art = placement || effect.thumbnail ? effect.iconUrl || effect.photoUrl : effect.photoUrl || effect.iconUrl;
          const label = placement && tr(unavailable ? 'board.dragOnly' : 'board.dragModule', { name: effect.name });
          return <button key={effect.id} className="library-item" data-module={effect.id}
            aria-current={current || undefined}
            data-library-id={placement && effect.id} disabled={full || !placement && unavailable}
            aria-label={label && impulse && format ? label + ' · ' + format : label}
            title={current ? activeLabel : label ?? (unavailable ? tr('library.unavailableAtThisPosition') : effect.description)}
            onPointerDown={placement && (event => {
              const canScroll = overflow && event.pointerType === 'touch' && !(event.target as Element).closest('.library-art');
              placement.start(event, effect, allChannels, canScroll);
            })}
            onPointerMove={placement?.move} onPointerUp={placement?.finish}
            onPointerCancel={placement?.finish} onLostPointerCapture={placement?.finish}
            onClick={event => { if (!event.detail || !placement?.dragged()) select(effect); }}>
            <span className="library-art">
              {placement && <span className="drag-grip"><Icon name="grip"/></span>}
              {impulse ? <ImpulsePreview peaks={effect.irPreview}/> :
                pedal ? <AudioTile kind={pedal} device={effect}/> :
                effect.conversion ? <ChannelFork conversion={effect.conversion}/> :
                art ? <DeviceImage id={effect.id} src={art} thumbnail={effect.thumbnail} /> :
                <span aria-hidden="true" className="module-initial">{category.slice(0, 2).toLocaleUpperCase()}</span>}
            </span>
            <span className="library-name">
              <b title={impulse ? effect.name : undefined}>{impulse ? modelName(effect.name) : effect.name}</b>
              <small>{[note, format].filter(Boolean).join(' · ') || detail}</small>
            </span>
            {placement && !unavailable && <Icon name="plus"/>}
          </button>;
        })}</div>
      </div>
    </div> : <div className="empty-results">
      <b role="status">{emptyLabel}</b>
      {query && <button onClick={() => { setQuery(''); search.current?.focus(); }}>{tr('library.clearSearch')}</button>}
    </div>}
  </>;
}
