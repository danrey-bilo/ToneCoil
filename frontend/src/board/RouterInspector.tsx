import { type CSSProperties } from 'react';
import { send, type Model, type Slot, type Translate } from '../api';
import { Parameter } from '../modules/Controls';
import { pathColors } from './boardLayout';
import { letter } from './routing';

export function RouterInspector({ slot, model, tr }: { slot: Slot; model: Model; tr: Translate }) {
  const count = slot.width ?? 2;
  const mixer = slot.kind === 'mix';
  return <section className="tc-inspector patch-inspector">
    <header><span className="router-mark">{mixer ? count + ' → 1' : '1 → ' + count}</span>
      <h2>{slot.name}</h2></header>
    <p>{mixer ? tr('routing.mixerHint') :
      tr('routing.splitterHint')}</p>
    {!mixer && slot.minimumWidth !== undefined && <div className="split-width">
      <span>{tr('routing.numberOfPaths')}</span>
      <div role="group" aria-label={tr('routing.numberOfPaths')}>{([2, 3, 4] as const).map(width =>
        <button key={width} data-resize={width} aria-pressed={count === width} disabled={width < slot.minimumWidth!}
          onClick={() => send('wiring', {kind:'resize', to:slot.instance, width, generation:model.generation})}>{width}</button>)}</div>
      {slot.minimumWidth > 2 && <small>{tr('routing.resizeHint')}</small>}
    </div>}
    {mixer && <div className="tc-parameter-bank">{slot.fields.map((field,i) => {
      const feed = model.cables.find(c => c.to === slot.instance && c.inlet === i);
      const source = model.chain.find(s => s.instance === feed?.from);
      const label = !feed ? tr('cable.unconnected') : source?.kind === 'split' ? tr('routing.directSignal')
        : source?.name ?? tr('common.input');
      return <div key={field.key} style={{'--wire':pathColors[i]} as CSSProperties}>
        <Parameter slot={slot} generation={model.generation} field={{...field, name:letter(i) + ' · ' + label}} tr={tr}/>
      </div>;
    })}</div>}
  </section>;
}
