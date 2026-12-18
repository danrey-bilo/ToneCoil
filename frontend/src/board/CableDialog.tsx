import { useState } from 'react';
import { type Model, type PickerMode, type PortTarget, type Translate, send } from '../api';
import type { CableEdit } from '../api/commands';
import { connectionAllowed, endpointName, inputCount, outputCount, letter, type CableIndex } from './routing';
import { Dialog } from '../shared/Dialog';
import { tileFaces } from './tiles';

export type CableMenu = { to: string; inlet: number };

export function CableDialog({ model, index, menu, close, openPicker, tr }: {
  model: Model; index: CableIndex; menu: CableMenu; close(): void; openPicker(mode: PickerMode): void; tr: Translate
}) {
  const sources = ['in', ...model.chain.map(s => s.instance)];
  const targets = [...model.chain.map(s => s.instance), 'out'];
  const slots = new Map(model.chain.map(s => [s.instance, s]));
  const names = new Map(tileFaces(model.chain).map(face =>
    [face.instance, face.ordinal ? face.name + ' · ' + face.ordinal : face.name]));
  const title = (id: string, port: number, input: boolean) => {
    const s = slots.get(id);
    return endpointName(id, tr, names.get(id)) + ((input ? inputCount(s) : outputCount(s)) > 1 ? ' · ' + letter(port) : '');
  };
  const [jack, setJack] = useState({ to: menu.to, inlet: menu.inlet });
  const old = index.incoming.get(jack.to)?.find(c => c.inlet === jack.inlet);
  const current = old ? old.from + ':' + old.outlet : '';
  const [source, setSource] = useState(current);
  const target: PortTarget = { ...jack, previous: old?.from ?? 'open', previousPort: old?.outlet ?? 0 };
  const description = old ? title(old.from, old.outlet, false) + ' → ' + title(jack.to, jack.inlet, true) : '';
  function edit(operation: CableEdit) {
    send('wiring', { ...target, ...operation, generation: model.generation, presetEdits: model.presetEdits });
    close();
  }
  const moving = slots.get(model.selected);
  return (
    <Dialog tr={tr} title={tr('cable.connectTitle')}
      close={close} className="patch-dialog">
      <fieldset className="patch-cable-form">
        <legend>{tr('cable.ports')}</legend>
        <label>{tr('cable.destinationInput')}
          <select value={jack.to + ':' + jack.inlet} onChange={event => {
            const [to, p] = event.target.value.split(':');
            const inlet = Number(p);
            setJack({ to, inlet });
            const c = index.incoming.get(to)?.find(w => w.inlet === inlet);
            setSource(c ? c.from + ':' + c.outlet : '');
          }}>{targets.flatMap(id => Array.from({ length: inputCount(slots.get(id)) }, (_, p) =>
            <option key={id + ':' + p} value={id + ':' + p}>{title(id, p, true)}</option>))}</select>
        </label>
        <label>{tr('cable.source')}
          <select value={source} onChange={e => setSource(e.target.value)}>
            <option value="">{tr('cable.unconnected')}</option>
            {sources.flatMap(id => Array.from({ length: outputCount(slots.get(id)) }, (_, p) =>
              <option key={id + ':' + p} value={id + ':' + p}
                disabled={!connectionAllowed(index, id, p, jack.to, jack.inlet)}>{title(id, p, false)}</option>))}
          </select>
        </label>
        <div className="cable-buttons">
          <button className="primary" data-action="connect-wire" disabled={!source || source === current}
            onClick={() => { const [from, p] = source.split(':'); edit({ kind: 'connect', from, outlet: Number(p) }); }}>
            {tr('cable.connect')}
          </button>
          {old && <button className="disconnect" onClick={() => edit({ kind: 'disconnect' })}>{tr('cable.disconnect')}</button>}
        </div>
      </fieldset>
      {old && source === current && <>
        <p className="cable-name">{description}</p>
        <button className="primary" data-action="wire-insert" onClick={() => {
          close(); openPicker({ ...target, label: description });
        }}>{tr('cable.insertModule')}</button>
        {moving && !moving.kind && moving.canBypass !== false &&
          moving.instance !== jack.to && moving.instance !== old.from && <button onClick={() =>
            edit({ kind: 'move', instance: moving.instance })}>{tr('cable.moveHere', { name: names.get(moving.instance) ?? moving.name })}</button>}
      </>}
    </Dialog>
  );
}
