import { memo, useRef, useState, type KeyboardEvent, type PointerEvent } from 'react';
import { send, type Translate } from '../api';
import { clamp } from './clamp';
import './tempo.css';

const minimumBpm = 20;
const maximumBpm = 400;

function parseBpm(text: string) {
  return Number(text.trim().replace(',', '.'));
}

function roundBpm(value: number) {
  return Math.round(value * 100) / 100;
}

export const Tempo = memo(function Tempo({ bpm, tr }: { bpm: number; tr: Translate }) {
  const [draft, setDraft] = useState<string>();
  const input = useRef<HTMLInputElement>(null);
  const cancelled = useRef(false);
  const title = tr('tempo.bpm');
  const tap = tr('tempo.tap');
  const decimal = tr('preference.decimalSeparator');

  function display(value: number) {
    return String(Number(value.toFixed(2))).replace('.', decimal);
  }

  function commit(text: string) {
    const value = parseBpm(text);
    if (!cancelled.current && draft !== undefined && value >= minimumBpm && value <= maximumBpm)
      send('tempo', { value: roundBpm(value) });
    cancelled.current = false;
    setDraft(undefined);
  }

  function handleKeyDown(event: KeyboardEvent<HTMLInputElement>) {
    const { key } = event;
    if (key === 'Escape' || key === 'Enter') {
      event.stopPropagation();
      event.preventDefault();
      cancelled.current = key === 'Escape';
      event.currentTarget.blur();
      return;
    }
    if (key !== 'ArrowUp' && key !== 'ArrowDown') return;
    event.preventDefault();
    event.stopPropagation();
    const start = parseBpm(event.currentTarget.value) || bpm;
    const step = event.shiftKey ? 0.1 : 1;
    const next = key === 'ArrowUp' ? start + step : start - step;
    const value = clamp(roundBpm(next), minimumBpm, maximumBpm);
    setDraft(display(value));
    send('tempo', { value });
  }

  function handleTap(event: PointerEvent<HTMLButtonElement>) {
    if (!event.isPrimary || event.button !== 0) return;
    // Commit the typed tempo before the first tap starts a new timing sequence.
    if (draft !== undefined) input.current?.blur();
    send('tapTempo');
  }

  return <div className="engine-tempo" role="group" aria-label={title}>
    <label title={title}>
      <svg aria-hidden="true" width="17" height="18" viewBox="0 0 20 20" fill="none" stroke="currentColor"
        strokeWidth="1.6" strokeLinecap="round" strokeLinejoin="round">
        <path d="M5 17 8 3h4l3 14zm-1 0h12M6.5 11h7M10 15l7-10m-3 2 2 1.5"/>
      </svg>
      <input ref={input} type="text" inputMode="decimal" autoComplete="off" spellCheck={false} aria-label={title}
        role="spinbutton" aria-valuemin={minimumBpm} aria-valuemax={maximumBpm} aria-valuenow={bpm}
        data-action="tempo" maxLength={6} value={draft ?? display(bpm)}
        onFocus={event => {
          cancelled.current = false;
          event.currentTarget.select();
        }}
        onChange={event => setDraft(event.currentTarget.value)}
        onBlur={event => commit(event.currentTarget.value)}
        onKeyDown={handleKeyDown}/>
      <span>BPM</span>
    </label>
    <button type="button" data-action="tap-tempo" aria-label={tap} title={tap}
      onPointerDown={handleTap}
      onClick={event => { if (event.detail === 0) send('tapTempo'); }}>TAP</button>
  </div>;
});
