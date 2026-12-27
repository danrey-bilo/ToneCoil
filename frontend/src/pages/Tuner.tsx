import { memo, useEffect, useState, type CSSProperties } from 'react';
import { editor, send, type Translate } from '../api';
import { clamp } from '../shared/clamp';
import './tuner.css';

const tunings = {
  chromatic: { notes: [] },
  standard: { notes: [40, 45, 50, 55, 59, 64] },
  dropD: { notes: [38, 45, 50, 55, 59, 64] },
  halfDown: { notes: [39, 44, 49, 54, 58, 63] },
  wholeDown: { notes: [38, 43, 48, 53, 57, 62] },
  dadgad: { notes: [38, 45, 50, 55, 57, 62] }
};
const views = ['needle', 'bar'] as const;
type View = typeof views[number];
type Tuning = keyof typeof tunings;
type Preferences = { view: View; tuning: Tuning; reference: number };
const preferenceKey = 'tonecoil.tuner';
const references = Array.from({ length: 21 }, (_, index) => 430 + index);
const pitchTicks = Array.from({ length: 21 }, (_, index) => index * 5 - 50);
const noteNames = ['C', 'C♯', 'D', 'D♯', 'E', 'F', 'F♯', 'G', 'G♯', 'A', 'A♯', 'B'];
const note = (midi: number) => ({
  name: noteNames[((midi % 12) + 12) % 12],
  octave: Math.floor(midi / 12) - 1
});
const noteLabel = (midi: number) => { const { name, octave } = note(midi); return name + octave; };

function readPreferences(): Preferences {
  const defaults: Preferences = { view: 'needle', tuning: 'standard', reference: 440 };
  try {
    const saved = JSON.parse(localStorage.getItem(preferenceKey) ?? '{}') as Partial<Preferences>;
    if (saved.view && views.includes(saved.view)) defaults.view = saved.view;
    if (saved.tuning && Object.prototype.hasOwnProperty.call(tunings, saved.tuning)) defaults.tuning = saved.tuning;
    if (saved.reference && references.includes(saved.reference)) defaults.reference = saved.reference;
  } catch {
    // The WebView can disable storage for its local resource origin.
  }
  return defaults;
}

function PitchScale({ view, cents, tr }: { view: View; cents: number | null; tr: Translate }) {
  const value = cents === null ? 0 : clamp(cents, -50, 50);
  const style = {
    '--needle-angle': (value * 1.18) + 'deg',
    '--pitch-position': (value + 50) + '%'
  } as CSSProperties;
  return (
    <div className="tune-meter" data-view={view} data-reading={cents !== null} style={style} aria-hidden="true">
      {view === 'needle' && (
        <div className="tune-dial">
          {pitchTicks.map(tick => (
            <i key={tick} data-center={tick === 0} data-major={tick % 25 === 0}
              style={{ '--tick-angle': (tick * 1.18) + 'deg' } as CSSProperties} />
          ))}
          <span className="tune-pointer"><i /></span>
        </div>
      )}
      {view === 'bar' && (
        <div className="tune-bar">
          {pitchTicks.map(tick => {
            const lit = cents !== null && Math.abs(tick) <= Math.abs(value) + 2.5
              && (tick === 0 || Math.sign(tick) === Math.sign(value));
            return <i key={tick} data-center={tick === 0} data-lit={lit} />;
          })}
          <span className="tune-bar-cursor" />
        </div>
      )}
      <div className="tune-scale-labels">
        <span>{tr('tuner.flat')}</span><span>0 ct</span><span>{tr('tuner.sharp')}</span>
      </div>
    </div>
  );
}

export const Tuner = memo(function Tuner({ muted, silent, tr }: { muted: boolean; silent: boolean; tr: Translate }) {
  const [preferences, setPreferences] = useState(readPreferences);
  const { view, tuning, reference } = preferences;
  const [frequency, setFrequency] = useState(0);
  const [stringIndex, selectString] = useState<number | null>(null);
  useEffect(() => editor.on('tuning', setFrequency), []);
  useEffect(() => {
    try { localStorage.setItem(preferenceKey, JSON.stringify(preferences)); } catch {}
  }, [preferences]);

  const notes = tunings[tuning].notes;
  const valid = !muted && Number.isFinite(frequency) && frequency > 0;
  const midi = valid ? 69 + 12 * Math.log2(frequency / reference) : null;
  const strings = notes.map((target, index) => ({ target, index }));
  const closest = midi === null ? null : strings.reduce<(typeof strings)[number] | null>((best, string) =>
    !best || Math.abs(string.target - midi) < Math.abs(best.target - midi) ? string : best, null);
  const targetString = stringIndex === null ? closest : strings[stringIndex];
  const target = targetString?.target ?? (midi === null ? null : Math.round(midi));
  const offset = midi === null || target === null ? null : (midi - target) * 100;
  const outside = offset !== null && Math.abs(offset) > 200 && notes.length > 0;
  const cents = outside ? null : offset;
  const inTune = cents !== null && Math.abs(cents) <= 3;
  const reading = midi === null ? null : note(Math.round(midi));
  const signedCents = cents === null ? '—' : (Math.round(cents) > 0 ? '+' : '') + Math.round(cents);
  const viewNames: Record<View, string> = {
    needle: tr('tuner.needle'), bar: tr('tuner.meter')
  };
  let feedback = tr('tuner.playOneString');
  if (muted) feedback = tr('tuner.inputMuted');
  else if (outside) feedback = stringIndex === null
    ? tr('tuner.playOpenString')
    : tr('tuner.checkString');
  else if (cents !== null) feedback = inTune ? tr('tuner.inTune')
    : cents < 0 ? tr('tuner.tuneUp') : tr('tuner.tuneDown');

  return (
    <section className="panel tuner" aria-label={tr('nav.tuner')} data-tuned={inTune}>
      <header className="tune-head">
        <h1>{tr('nav.tuner')}</h1>
        <div className="tune-views" role="group" aria-label={tr('tuner.displayType')}>
          {views.map(v => (
            <button type="button" key={v} data-tuner-view={v} aria-pressed={view === v}
              onClick={() => setPreferences(p => ({ ...p, view: v }))}>{viewNames[v]}</button>
          ))}
        </div>
        <button type="button" className="tune-silent" aria-pressed={silent}
          title={tr('tuner.silentTuningHint')}
          onClick={() => send('silentTuning', { value: !silent })}>
          <i aria-hidden="true" />{tr('tuner.silentTuning')}
        </button>
      </header>
      <div className="tune-display">
        <div className="tune-readout">
          <div className="tune-note" data-note={reading ? reading.name + reading.octave : undefined}>
            {reading ? <>{reading.name}<sub>{reading.octave}</sub></> : '—'}
          </div>
          <div className="tune-measurements">
            <output className="pitch-readout" aria-label={tr('tuner.measuredFrequency')}
              aria-live="off">{valid ? frequency.toFixed(1).replace('.', tr('preference.decimalSeparator')) : '—'} {tr('unit.hertz')}</output>
            <output className="tune-cents" aria-label={tr('tuner.pitchDeviationInCents')}
              aria-live="off">{signedCents} ct</output>
          </div>
        </div>
        <div className="tune-visual">
          <PitchScale view={view} cents={cents} tr={tr} />
          <div className="tune-feedback">
            <strong role="status">{feedback}</strong>
            {muted && <button className="tune-unmute" onClick={() => send('mute', { value: false })}>
              {tr('levels.unmuteInput')}
            </button>}
          </div>
        </div>
      </div>
      <div className="tune-options">
        <label>{tr('tuner.tuning')}
          <select value={tuning} onChange={event => {
            const next = event.target.value as Tuning;
            selectString(null);
            setPreferences(p => ({ ...p, tuning: next }));
          }}>
            {(Object.keys(tunings) as Tuning[]).map(id => <option value={id} key={id}>{tr(`tuner.${id}`)}</option>)}
          </select>
        </label>
        {notes.length > 0 && <div className="tune-strings" role="group" aria-label={tr('tuner.targetString')}>
          <button type="button" aria-pressed={stringIndex === null} onClick={() => selectString(null)}>
            {tr('tuner.auto')}
          </button>
          {strings.map(({ target: targetNote, index }) => (
            <button type="button" key={index} aria-pressed={stringIndex === index}
              data-detected={stringIndex === null && !outside && closest?.index === index && valid}
              title={tr('tuner.string', { number: notes.length - index })}
              onClick={() => selectString(index)}>
              <span>{notes.length - index}</span><b>{noteLabel(targetNote)}</b>
            </button>
          ))}
        </div>}
        <label>A4
          <select aria-label={tr('tuner.a4ReferencePitch')}
            value={reference} onChange={e => setPreferences(p => ({ ...p, reference: +e.target.value }))}>
            {references.map(hz => <option key={hz} value={hz}>{hz} Hz</option>)}
          </select>
        </label>
      </div>
    </section>
  );
});
