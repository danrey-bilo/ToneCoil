import { useState } from 'react';
import { send, type Slot, type Translate } from '../api';
import { Dialog } from '../shared/Dialog';
import './recovery.css';

export function moduleLabel(slot: Slot, tr: Translate) {
  return slot.missing && slot.name === slot.id ? tr('recovery.unknownModule') : slot.name;
}

export function RestoreAudio({ tr }: { tr: Translate }) {
  return (
    <button className="tc-recovery-import" onClick={() => send('audio')}>
      {tr('recovery.importOriginalNamWav')}
    </button>
  );
}

export function MissingModules({ chain, tr }: { chain: Slot[]; tr: Translate }) {
  const [open, setOpen] = useState(false);
  const absent = new Map<string, { slot: Slot; positions: number[] }>();
  chain.forEach((slot, index) => {
    if (slot.missing) {
      const match = absent.get(slot.id);
      if (match) match.positions.push(index + 1);
      else absent.set(slot.id, { slot, positions: [index + 1] });
    }
  });
  if (!absent.size) return null;
  const missing = [...absent.values()];
  const audio = missing.some(({ slot }) => slot.localAudio);
  return (
    <div className="tc-dependencies">
      <button type="button" aria-haspopup="dialog" aria-expanded={open} onClick={() => setOpen(true)}>
        <span>
          {tr('recovery.missingCount', { count: missing.length })}
        </span>
        <span className="tc-restore-link">{tr('recovery.restore')}</span>
      </button>
      {open && <Dialog title={tr('recovery.missingModules')} tr={tr} className="recovery-dialog" close={() => setOpen(false)}>
      <div className="tc-recovery-body">
        <p>
          {tr('recovery.restoreModuleHint')}
        </p>
        <ul className="tc-dependency-list" aria-label={tr('recovery.missingModules')}>
          {missing.map(({ slot, positions }) => (
            <li key={slot.id}>
              <div>
                <strong>{moduleLabel(slot, tr)}</strong>
                <span>
                  {tr(positions.length > 1 ? 'recovery.slots' : 'recovery.slot', { positions: positions.join(', ') })}
                </span>
              </div>
              <input
                readOnly
                aria-label={tr('recovery.moduleId', { name: moduleLabel(slot, tr) })}
                value={slot.id}
                onFocus={(event) => event.currentTarget.select()}
              />
            </li>
          ))}
        </ul>
        {audio && (
          <p>
            {tr('recovery.restoreAudioHint')}
          </p>
        )}
        {audio && <RestoreAudio tr={tr} />}
      </div>
      </Dialog>}
    </div>
  );
}
