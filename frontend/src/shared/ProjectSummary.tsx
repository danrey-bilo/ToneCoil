import { needsModuleRelease, type Model, type Live, type Translate } from '../api';
import { moduleLabel } from '../modules/ModuleRecovery';

export function ProjectSummary({ model, live, tr, openSlot }: {
  model: Model; live?: Pick<Live, 'fault'>; tr: Translate; openSlot(instance: string): void;
}) {
  if (!model.chain.length) return null;
  return <details open={!!live?.fault || model.chain.some(slot => slot.missing || needsModuleRelease(slot.revisionIssue))}>
    <summary>{tr('health.dependencies')} · {model.chain.length}</summary>
    <p>{tr('health.signalFlow')}</p>
    <div className="health-slots">
      {model.chain.map((slot, index) => {
        const label = moduleLabel(slot, tr);
        const issue = slot.revisionIssue;
        const state = slot.bypassed ? tr('board.bypassed') : slot.missing ? tr('board.missing') :
          issue?.retained ? tr('revision.retained') : issue?.legacy ? tr('status.releaseUnknown') :
          issue ? tr('status.releaseMissing') : slot.localAudio ? tr('installed.local') :
          slot.version && slot.playing ? tr('health.playingVersion', { version: slot.version }) : slot.version;
        return <button key={slot.instance} data-action="inspect-slot" onClick={() => openSlot(slot.instance)}
          aria-label={tr('health.openSlot', { name: label }) + ' · ' + (index + 1)}
          aria-description={state} data-fault={live?.fault === index + 1}>
          <span>{index + 1} · {label}</span>
          <small>{state}</small>
        </button>;
      })}
    </div>
  </details>;
}
