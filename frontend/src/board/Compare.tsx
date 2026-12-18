import { useState } from 'react';
import { send, type Model, type Translate } from '../api';
import { Dialog } from '../shared/Dialog';
import { Icon } from '../shared/Icon';

export function Compare({ model, tr, saveCopy }: { model: Model; tr: Translate; saveCopy(): void }) {
  const [open, setOpen] = useState(false);
  const [confirm, setConfirm] = useState(false);
  const { comparison, generation, presetEdits } = model;
  const next = comparison === 'B' ? 'A' : 'B';
  const close = () => { setOpen(false); setConfirm(false); };
  const change = (value: 'A' | 'B' | 'keep') => send('compare', { value, generation, presetEdits });
  const switchLabel = tr('compare.switch', { side: next });
  return <>
    <div className="compare-tools">
      <button type="button" data-action="compare" aria-haspopup="dialog" onClick={() => setOpen(true)}>
        <b aria-hidden="true">A/B</b><span>{tr('compare.title')}</span><Icon name="right" />
      </button>
      {comparison && <button type="button" data-action="compare-switch"
        onClick={() => change(next)}>{switchLabel}</button>}
    </div>
    {open && <Dialog title={tr('compare.title')} tr={tr} close={close} className="compare-dialog">
      <p>{tr('compare.intro')}</p>
      <p className="context">{tr('compare.temporary')}</p>
      {comparison && <h3>{tr('compare.active', { side: comparison })}</h3>}
      <div className="dialog-foot">
        <button className="primary" data-action="compare-apply"
          onClick={() => { change(next); close(); }}>{comparison ? switchLabel : tr('compare.start')}</button>
        {comparison && <>
          <button onClick={() => { close(); saveCopy(); }}>{tr('preset.saveCopy')}</button>
          <button onClick={() => setConfirm(true)}>{tr('compare.keep', { side: comparison })}</button>
        </>}
      </div>
    </Dialog>}
    {confirm && comparison && <Dialog title={tr('compare.confirm')} tr={tr} close={() => setConfirm(false)}>
      <div className="dialog-foot">
        <button data-dialog-entry onClick={() => setConfirm(false)}>{tr('common.cancel')}</button>
        <button onClick={() => { change('keep'); close(); }}>{tr('compare.keep', { side: comparison })}</button>
      </div>
    </Dialog>}
  </>;
}
