import { useState, useEffect, useCallback, useMemo, useRef } from 'react';
import { createRoot } from 'react-dom/client';
import { editor, send, empty } from './api';
import { createLiveFeed, useLive } from './api/liveFeed';
import { resolveLanguage, translator } from './i18n';
import './app.css';
import { Chain } from './board/Chain';
import { Icon } from './shared/Icon';
import { useBoardZoom } from './shared/useBoardZoom';
import type { Viewport } from '@xyflow/react';
import { InputStatus, Levels } from './shared/Levels';
import { Tempo } from './shared/Tempo';
import { Presets } from './pages/Presets';
import { Tuner } from './pages/Tuner';
import { Settings } from './pages/Settings';
import { PresetDialogs, usePresetDialogs } from './pages/PresetDialogs';
import type { Page } from './api/commands';
import { useEditorShortcuts } from './shared/useEditorShortcuts';
import { SignalHealth } from './shared/SignalHealth';
import { ProjectLinks } from './shared/ProjectLinks';
import { automaticChecks, saveChecks } from './shared/release';

function App() {
  const [{ model, snapshot }, setView] = useState({ model: empty, snapshot: empty }),
    [feed] = useState(createLiveFeed),
    [page, setPage] = useState<Page>('chain');
  const live = useLive(feed.status);
  const [unsupported, setUnsupported] = useState(false);
  const [requestedSlot, setRequestedSlot] = useState<string>();
  const [soundCheck, setSoundCheck] = useState(false);
  const [updates, setUpdates] = useState(automaticChecks);
  const { zoom, changeZoom } = useBoardZoom();
  const camera = useRef<{ view: Viewport; generation: string } | null>(null);
  const language = resolveLanguage(model.language);
  const tr = useMemo(() => translator(language), [language]);
  const presetDialogs = usePresetDialogs(model, tr);
  const { beginSave, leave } = presetDialogs;
  const go = useCallback((next: Page) => {
    setPage(next);
    send('page', { value: next });
  }, []);
  const openPresets = useCallback(() => go('presets'), [go]);
  const saveCopy = useCallback(() => beginSave(true), [beginSave]);
  const selectionHandled = useCallback(() => setRequestedSlot(undefined), []);
  const names = {
    chain: tr('nav.signalChain'),
    tuner: tr('nav.tuner'),
    settings: tr('nav.settings')
  } satisfies Record<Exclude<Page, 'presets'>, string>;
  useEffect(() => editor.open({
    model: (model, snapshot) => setView({ model, snapshot }),
    live: feed.publish, opened: () => go('chain'),
    incompatible: () => setUnsupported(true)
  }), [go, feed]);
  useEffect(() => {
    document.documentElement.lang = language;
  }, [language]);
  const openingCards = model.startingDevices && model.libraryReady
    ? model.chain.filter(slot => slot.iconUrl && !slot.localAudio).length : undefined;
  useEffect(() => {
    if (openingCards === undefined) return;
    let cancelled = false;
    // The Windows driver opens synchronously. Finish fetching the board first.
    // The host has its own deadline if the view is hidden or fails to load.
    const frame = () => new Promise<void>(resolve => requestAnimationFrame(() => resolve()));
    async function painted(expected: number) {
      // React Flow may commit its nodes one frame after the board itself.
      // An empty board, a local effect and a router need no factory art.
      for (let attempt = 0; attempt < 12; ++attempt) {
        await frame();
        if (cancelled) return;
        const cards = Array.from(document.querySelectorAll<HTMLImageElement>('.patch-face img'));
        if (cards.length < expected) continue;
        await Promise.allSettled(cards.map(card => card.decode()));
        await frame();
        break;
      }
      if (!cancelled) {
        performance.mark('tonecoil-board-painted');
        send('boardPainted');
      }
    }
    void painted(openingCards);
    return () => { cancelled = true; };
  }, [openingCards]);
  useEditorShortcuts(page, go, beginSave, model);
  const changeLanguage = (value: string) => {
    if (editor.available) send('language', { value });
    else setView(current => {
      const model = { ...current.model, language: value };
      return { model, snapshot: model };
    });
  };
  const title = model.preset || tr('preset.newPreset');
  const presetBar = useMemo(() => (
    <div className="title">
      <div>
        <div className="preset-nav" aria-busy={model.presetsLoading}>
          <button
            aria-label={tr('preset.previousPreset')}
            title={tr('preset.previousPreset')}
            onClick={() => leave({ action: 'step', value: '-1' })}>
            <Icon name="left" />
          </button>
          <h1>
            <button
              onClick={openPresets}
              title={tr('preset.openLibrary', { name: title })}>
              {title}
            </button>
          </h1>
          {model.dirty && <span className="edited">{tr('preset.edited')}</span>}
          <button
            aria-label={tr('preset.nextPreset')}
            title={tr('preset.nextPreset')}
            onClick={() => leave({ action: 'step', value: '1' })}>
            <Icon name="right" />
          </button>
        </div>
      </div>
      <div className="actions">
        <button
          onClick={() => leave({ action: 'new' })}
          aria-label={tr('preset.new')} title={tr('preset.newHint')}>
          <Icon name="newFile"/><span>{tr('preset.new')}</span>
        </button>
        <button
          className="primary"
          onClick={() => beginSave()}
          aria-label={tr('common.save')} title={tr('preset.saveHint')}>
          <Icon name="save"/><span>{tr('common.save')}</span>
        </button>
      </div>
    </div>
  ), [model, title, tr, leave, openPresets, beginSave]);
  if (unsupported || (editor.available && model === empty))
    return (
      <main className="app startup" role="status">
        {tr(unsupported ? 'status.incompatibleApi' : 'status.loading')}
      </main>
    );
  return (
    <div className="app">
      <header className="top">
        <nav>
          {(Object.keys(names) as (keyof typeof names)[]).map((p) => (
            <button key={p} data-page={p} title={names[p]} aria-label={names[p]} aria-current={page === p ? 'page' : undefined} onClick={() => go(p)}>
              <Icon name={p} /><span>{names[p]}</span>
            </button>
          ))}
        </nav>
        <Tempo bpm={live?.tempo ?? 120} tr={tr}/>
        <ProjectLinks tr={tr} installed={model.clientVersion} enabled={updates}/>
        <InputStatus live={live} tr={tr} standalone={model.standalone} />
      </header>
      <main className={page === 'chain' ? 'pedalboard-page' : undefined}>
        {page === 'presets' && presetBar}
        {page === 'chain' && (
          <Chain tr={tr} presetBar={presetBar} camera={camera} boardZoom={zoom}
            model={model} snapshot={snapshot}
            requestedSlot={requestedSlot} selectionHandled={selectionHandled}
          />
        )}
        {page === 'presets' && (
          <Presets model={model} tr={tr} open={() => leave({ action: 'openFile' })}
            load={(id) => leave({ action: 'load', value: id })} retry={() => send('retryCatalog')} />
        )}
        {page === 'tuner' && (
          <Tuner muted={live?.muted ?? false} silent={live?.silentTuning ?? false} tr={tr} />
        )}
        {page === 'settings' && (
          <Settings zoom={zoom} changeZoom={changeZoom} model={model} language={language} feed={feed} tr={tr}
            saveCopy={saveCopy} onCheckSound={() => setSoundCheck(true)}
            updates={updates} onUpdatesChange={value => { saveChecks(value); setUpdates(value); }}
            onLanguageChange={changeLanguage} />
        )}
      </main>
      <SignalHealth live={live} model={model} tr={tr} go={go} openSlot={setRequestedSlot}
        open={soundCheck} setOpen={setSoundCheck} />
      <Levels feed={feed} tr={tr} />
      <PresetDialogs dialogs={presetDialogs} model={model} tr={tr} />
    </div>
  );
}
createRoot(document.getElementById('root')!).render(<App />);
