import { Range } from './Range';
import { send, type Translate } from '../api';
import { useLive, type LiveFeed, type Meters, type Status } from '../api/liveFeed';
import { clamp } from './clamp';

function Gain({ live, side, tr }: { live?: Meters; side: 0 | 1; tr: Translate }) {
  const decimal = tr('preference.decimalSeparator');
  const unit = tr('unit.decibels');
  const decibels = (value: number) => (value > 0 ? '+' : '') + value.toFixed(1).replace('.', decimal) + ' ' + unit;
  const name = side ? tr('common.output') : tr('common.input');
  const trim = (side ? live?.trimOut : live?.trimIn) ?? 0;
  const count = (side ? live?.outputs : live?.inputs) ?? 0;
  const clipped = side ? live?.clipOut : live?.clipIn;
  const initial = side ? live?.initialOutputDb ?? 0 : 0;
  const reset = () => { if (live) send('trim', { side, value: initial }); };
  const resetLabel = tr('levels.resetGain', { side: name, db: String(initial).replace('.', decimal) });
  return (
    <section className="gain" aria-label={name}>
      <b>{name}</b>
      <button className="clip" data-active={!!clipped} disabled={!clipped}
        onClick={() => send('clearClip', { side })}
        aria-label={'CLIP · ' + tr('levels.clearOverloadIndicator', { side: name })} title={tr('levels.resetClipHint')}>
        CLIP
      </button>
      <div className="gain-strip">
        <div className="meter-bank">
          {Array.from({ length: Math.max(1, count) }, (_, ch) => {
            const db = live?.peaks[side * 2 + ch] ?? -72;
            const peak = clamp(db, -72, 0);
            return (
              <div key={ch} className="meter-line" role="meter"
                aria-label={name + (ch ? ' R' : ' L')} aria-valuemin={-72} aria-valuemax={0}
                aria-valuenow={peak} aria-valuetext={db <= -72 ? '−∞ ' + unit : decibels(db)}>
                <i style={{ transform: 'scaleX(' + (-peak / 72) + ')' }} />
              </div>
            );
          })}
        </div>
        <Range name={tr('levels.gain', { side: name })} min={-60} max={12} step={0.1} value={trim}
          onGesture={value => send('trimGesture', { side, value })}
          valueText={decibels} onReset={reset} onChange={value => send('trim', { side, value })} />
      </div>
      <button className="gain-readout" title={resetLabel} aria-label={resetLabel + ' · ' + decibels(trim)}
        onClick={reset}>{decibels(trim)}</button>
    </section>
  );
}

export function InputStatus({ live, tr, standalone }: { live?: Status; tr: Translate; standalone?: boolean }) {
  const muted = live?.muted ?? false;
  const label = tr(muted ? 'levels.unmuteInput' : 'levels.muteInput');
  const hint = muted ? tr(standalone ? 'health.mutedApp' : 'health.muted')
    : tr(standalone ? 'levels.muteApp' : 'levels.muteExport');
  return (
    <div className="input-status">
      <button disabled={!live} data-action="mute" className="mute" aria-pressed={muted}
        onClick={() => send('mute', { value: !muted })} title={hint}
        aria-description={hint}>
        {label}
      </button>
    </div>
  );
}

export function Levels({ feed, tr }: { feed: LiveFeed; tr: Translate }) {
  const live = useLive(feed.meters);
  return (
    <footer className="monitor">
      <Gain live={live} side={0} tr={tr} />
      <Gain live={live} side={1} tr={tr} />
    </footer>
  );
}
