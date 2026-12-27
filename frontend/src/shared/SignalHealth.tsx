import { useEffect, useMemo, useRef, useState } from 'react';
import { editor, needsModuleRelease, send, type Model, type Page, type Translate } from '../api';
import type { Status } from '../api/liveFeed';
import { formatDiagnostic, type Diagnostic, type MessageId } from '../i18n';
import { Dialog } from './Dialog';
import { Icon } from './Icon';
import { ProjectSummary } from './ProjectSummary';
import './signal-health.css';

// A referenced file can require its own digest even when the visible controls are unchanged.
export function showDawBackupHint(model: Model, live?: Status) {
  return model.standalone === false && !!(model.presetFile || live?.muted || model.chain.some(slot => slot.version));
}

// Keep detailed diagnostics in the dialog. Only unresolved audio problems need
// a permanent place on the board, and their labels must not contain file paths.
const information = new Set<MessageId>([
  'status.processing', 'status.loading', 'status.releaseUnknown', 'revision.retained',
  'health.ready', 'health.pending', 'status.preview', 'status.importCancelled'
]);
function brief(message: Diagnostic | null): MessageId | undefined {
  if (!message) return;
  if ('text' in message) return message.text ? 'health.attention' : undefined;
  if (information.has(message.id)) return;
  switch (message.id) {
    case 'status.audioFilesImported':
      return 'health.importDone';
    case 'preset.exported':
    case 'preset.deleted':
      return message.id;
    case 'preset.sourceChanged':
    case 'preset.changedWhileOpening':
      return 'health.projectChange';
    case 'status.releaseMissing':
    case 'status.graphUnavailableModules':
    case 'status.graphRenderBlocked':
      return 'health.unavailable';
    default:
      return 'health.attention';
  }
}

function audioProblem(model: Model, live?: Status): MessageId | undefined {
  if (live?.fault) return 'health.checkModule';
  if (model.outputReady === false) return 'audio.noActiveOutput';
  const missing = model.chain.filter(slot => slot.missing || needsModuleRelease(slot.revisionIssue));
  if (model.libraryReady && missing.some(slot => !slot.bypassed)) return 'health.unavailable';
  for (const warning of model.audioWarnings ?? []) {
    const text = brief(warning);
    if (!text) continue;
    if (text !== 'health.unavailable') return 'health.audioStopped';
    if (!missing.length || missing.some(slot => !slot.bypassed)) return text;
  }
  if (live?.clipIn || live?.clipOut) return 'health.clipping';
}

function useOperationFeedback(model: Model) {
  const [feedback, setFeedback] = useState<MessageId>();
  const { notice, status, audioWarnings } = model;
  const { text, details } = useMemo(() => {
    const warnings = new Set(audioWarnings?.map(item => JSON.stringify(item)));
    const messages = [notice, ...status].filter(item => brief(item) && !warnings.has(JSON.stringify(item)));
    // Imports can report a partial count before the actual failure.
    const action = messages.find(item => brief(item) !== 'health.importDone') ?? messages[0];
    return { text: brief(action ?? null), details: action && JSON.stringify(action) };
  }, [notice, status, audioWarnings]);
  useEffect(() => {
    setFeedback(text);
    if (!text) return;
    const timer = window.setTimeout(() => setFeedback(undefined), 3000);
    return () => window.clearTimeout(timer);
  }, [text, details]);
  return feedback;
}

export function healthMessages(model: Model, live: Status | undefined, tr: Translate) {
  const missing = model.chain.filter(slot => slot.missing).length;
  const warnings = [
    live?.fault ? tr('status.bypassing', { slot: live.fault }) : '',
    ...(model.audioWarnings ?? []).map(message => formatDiagnostic(message, tr)),
    model.outputReady === false ? tr('audio.noActiveOutput') : '',
    live?.muted ? tr(model.standalone ? 'health.mutedApp' : 'health.muted') : '',
    live?.silentTuning ? tr('health.silent') : '',
    missing && model.libraryReady ? tr('health.missing', { count: missing }) : '',
    live?.clipIn || live?.clipOut ? tr('health.clipping') : ''
  ].filter(Boolean);
  const notices = [model.notice, ...model.status]
    .map(message => formatDiagnostic(message, tr));
  return { warning: !!audioProblem(model, live), messages: [...new Set([...warnings, ...notices].filter(Boolean))] };
}

// Keep only distinct messages in memory while this editor and language are active.
function useRecent(messages: string[], language: string) {
  const [history, setHistory] = useState<string[]>([]);
  const last = useRef<string[]>([]);
  useEffect(() => { setHistory([]); last.current = []; }, [language]);
  useEffect(() => {
    const added = messages.filter(text => !last.current.includes(text));
    if (added.length) setHistory(old => [...new Set([...added, ...old])].slice(0, 16));
    last.current = messages;
  }, [messages]);
  return history.filter(text => !messages.includes(text));
}

export function SignalHealth({ live, model, tr, go, openSlot, open, setOpen }: {
  live?: Status; model: Model; tr: Translate; go(page: Page): void;
  openSlot(instance: string): void;
  open: boolean; setOpen(value: boolean): void;
}) {
  const problem = audioProblem(model, live);
  const feedback = useOperationFeedback(model);
  const { messages } = healthMessages(model, live, tr);
  const history = useRecent(messages, model.language);
  const starter = !model.chain.length && !model.hasModules;
  const fallback = tr(!editor.available ? 'status.preview' : starter ? 'health.titleNew'
    : model.audioReady === false ? 'health.pending' : 'health.ready');
  const navigate = (page: Page) => { setOpen(false); go(page); };
  const recommendBackup = showDawBackupHint(model, live);
  const backup = recommendBackup ? tr('preset.dawCopy') : '';
  return <>
    {problem && <button className="signal-strip" data-action="signal-alert" data-warning="true"
      aria-haspopup="dialog" onClick={() => setOpen(true)}>
      <Icon name="audio" />
      <span className="status" role="status">{tr(problem)}</span>
      <strong>{tr('health.titleShort')}</strong><Icon name="right"/>
    </button>}
    {!problem && feedback && !open && <button type="button" className="signal-feedback"
      aria-haspopup="dialog" onClick={() => setOpen(true)}>
      <span role="status">{tr(feedback)}</span><Icon name="right" />
    </button>}
    {open && <Dialog title={tr('health.title')} close={() => setOpen(false)} tr={tr} className="signal-dialog">
      {!messages.length && <p role="status">{fallback}</p>}
      <dl>
        <div><dt>{tr('health.playing')}</dt><dd>{model.playingPreset || (model.audioReady ? tr('preset.newPreset') : '—')}</dd></div>
        <div><dt>{tr('health.latency')}</dt>
          <dd>{model.latencySamples === undefined ? '—' : tr('health.samples', { count: model.latencySamples })}</dd></div>
        <div><dt>{tr('health.memory')}</dt>
          <dd>{model.graphBytes === undefined ? '—' : (model.graphBytes / 1048576).toFixed(1).replace('.', tr('preference.decimalSeparator')) + ' MiB'}</dd></div>
      </dl>
      {messages.length > 0 && <ul className="signal-notices" aria-live="polite">
        {messages.map(text => <li key={text}>{text}</li>)}
      </ul>}
      {recommendBackup && <p className="context" data-action="daw-backup">{backup}</p>}
      <div className="tools">
        {live?.muted && <button className="primary" onClick={() => send('mute', { value: false })}>
          {tr('levels.unmuteInput')}</button>}
        {live?.silentTuning && <button onClick={() => navigate('tuner')}>{tr('nav.tuner')}</button>}
        {(!!live?.fault || !!model.audioWarnings?.length || model.audioReady === false) &&
          <button data-action="retry-graph" onClick={() => send('retryGraph', {
            generation: model.generation, presetEdits: model.presetEdits
          })}>{tr('health.retry')}</button>}
      </div>
      <ProjectSummary model={model} live={live} tr={tr} openSlot={id => { navigate('chain'); openSlot(id); }} />
      <h3>{tr('health.help')}</h3>
      <ol>
        <li><b>{tr(model.standalone ? 'audio.audioDevice' : 'health.host')}</b>
          <p>{tr(model.standalone ? 'health.inputApp' : 'health.inputHost')}</p></li>
        <li><b>{tr('health.levels')}</b><p>{tr('health.signal')}</p></li>
        <li><b>{tr('health.modules')}</b><p>{tr(model.hasModules ? 'health.effects' : 'library.getStarted')}</p></li>
      </ol>
      <div className="tools">
        <button onClick={() => navigate('settings')}><Icon name="settings"/>{tr('nav.settings')}</button>
        <button onClick={() => navigate('chain')}><Icon name="chain"/>{tr('nav.signalChain')}</button>
      </div>
      {history.length > 0 && <details>
        <summary>{tr('health.history')}</summary>
        <ul>{history.map(row => <li key={row}>{row}</li>)}</ul>
      </details>}
    </Dialog>}
  </>;
}
