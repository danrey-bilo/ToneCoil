import { useState, type CSSProperties } from 'react';
import { needsModuleRelease, send, type Model, type PickerMode, type Slot, type Translate } from '../api';
import { Dialog } from '../shared/Dialog';
import { ModuleParameters } from './ModuleParameters';
import { cabinets, instruments } from './hardware/registry';
import { cardArt } from './hardware/cardArt';
import { ids as tweedIds } from './tweed/catalog';
import { moduleLabel, RestoreAudio } from './ModuleRecovery';
import { familyName } from './families';
import './inspector.css';

const accentStyle = (slot: Slot) =>
  ({
    '--panel-accent': slot.accent ?? 'var(--tc-amber)'
  }) as CSSProperties;

export function ModuleInspector({
  slot,
  index,
  model,
  openPicker,
  tr
}: {
  slot: Slot;
  index: number;
  model: Model;
  openPicker(mode: PickerMode): void;
  tr: Translate;
}) {
  const [photoOpen, setPhotoOpen] = useState(false);
  const photo = cardArt(slot.id)?.src ?? slot.photoUrl;
  const issue = slot.revisionIssue;
  const needsRelease = needsModuleRelease(issue);
  const [revision, setRevision] = useState<string>();
  const target = { instance: slot.instance, generation: model.generation };
  // The combo's speaker view owns the mic choices. Capture IDs, room banks and
  // the measured coordinates are internal, even in the generic control list.
  const physical = cabinets.has(slot.id) || instruments.has(slot.id) || !!tweedIds[slot.id];
  const controls = cabinets.has(slot.id) && slot.panel?.equipment
    ? { ...slot, fields: slot.fields.filter(field =>
      !/^(?:cab\.profile|room\.capture|capture\.start|mic\.[ab](?:\.(?:[xy]|db))?)$/.test(field.key)) } : slot;
  const move = (offset: number) =>
    send('move', {
      instance: slot.instance,
      before: offset < 0 ? model.chain[index - 1].instance : (model.chain[index + 2]?.instance ?? '0'),
      generation: model.generation,
      presetEdits: model.presetEdits
    });
  return (
    <section
      className={slot.conversion ? 'tc-inspector tc-converter' : 'tc-inspector'}
      style={accentStyle(slot)}
      aria-label={tr('module.selectedModuleSettings')}>
      <div className="tc-inspector-head">
        {photo ? (
          <button
            className="tc-photo-button"
            title={tr('module.enlargeImage')}
            aria-label={tr('module.image', { name: slot.name })}
            onClick={() => setPhotoOpen(true)}>
            <img className="tc-unit-photo" src={photo} alt="" />
          </button>
        ) : (
          slot.iconUrl && <img className="tc-unit-photo" src={slot.iconUrl} alt="" />
        )}
        <div className="tc-unit-title">
          <small>
            {slot.conversion ? (slot.conversion === 'split' ? '1 → 2' : '2 → 1')
              : (familyName(slot.family, tr) || tr('common.module')) + ' · ' + (index + 1) + '/' + model.chain.length}
          </small>
          <h2>{moduleLabel(slot, tr)}</h2>
        </div>
        {slot.canBypass !== false && !physical && (
          <button
            className="tc-bypass"
            type="button"
            aria-pressed={slot.bypassed}
            aria-label={tr(slot.bypassed ? 'board.bypassed' : 'board.on') + ' · ' + tr('board.bypass', { name: moduleLabel(slot, tr) })}
            title={tr('module.bypassHint')}
            onClick={() => send('bypass', { ...target, value: !slot.bypassed })}>
            <span aria-hidden="true" />
            {slot.bypassed ? tr('board.bypassed') : tr('board.on')}
          </button>
        )}
      </div>
      {slot.description && <p className="tc-description">{slot.description}</p>}
      {issue && <details className="revision-info" open={needsRelease} data-warning={needsRelease}>
        <summary>{tr(needsRelease ? 'status.releaseMissing' : 'revision.details')}</summary>
        {!needsRelease && <p>{tr(issue.retained ? 'revision.retained' : 'status.releaseUnknown')}</p>}
        <div>{tr('revision.requested')} · <strong>{issue.expectedVersion || tr('revision.unknown')}</strong></div>
        <div>{tr('revision.local')} · <strong>{issue.installedVersion || tr('revision.none')}</strong></div>
        {(issue.expectedRevision || issue.installedRevision) && <details>
          <summary>{tr('revision.identifiers')}</summary>
          {issue.expectedRevision && <code>{tr('revision.requested')} · {issue.expectedRevision}</code>}
          {issue.installedRevision && <code>{tr('revision.local')} · {issue.installedRevision}</code>}
        </details>}
        {issue.installedRevision && issue.installedRevision !== issue.expectedRevision &&
          <button className={needsRelease ? undefined : 'primary'} data-action="use-installed"
          onClick={() => setRevision(issue.installedRevision)}>{tr('revision.use')}</button>}
        {revision && issue.installedRevision === revision && <Dialog tr={tr} title={tr('revision.use')}
          close={() => setRevision(undefined)}>
          <p>{slot.name} · {issue.installedVersion}</p>
          <p>{tr('revision.warning')}</p>
          <div className="dialog-foot">
            <button autoFocus onClick={() => setRevision(undefined)}>{tr('common.cancel')}</button>
            <button data-action="confirm-installed" onClick={() => {
              send('useInstalled', { ...target, revision, presetEdits: model.presetEdits });
              setRevision(undefined);
            }}>{tr('revision.use')}</button>
          </div>
        </Dialog>}
      </details>}
      {slot.missing || needsRelease ? (
        <div className="tc-selected-missing">
          <p>
            {slot.localAudio
              ? tr('module.restoreAudioHint')
              : tr(needsRelease ? 'module.restoreReleaseHint' : 'module.missingDeviceHint')}
          </p>
          <input
            readOnly
            value={slot.id}
            aria-label={tr('module.missingModuleId')}
            onFocus={(event) => event.currentTarget.select()}
          />
          {slot.localAudio && <RestoreAudio tr={tr} />}
        </div>
      ) : controls.fields.length || !controls.parametersReady || controls.parametersFailed ? (
          <ModuleParameters slot={controls} generation={model.generation} language={model.language} tr={tr} />
      ) : null}
      <div className="tc-edit-strip">
        {!model.patched && <div className="tc-position" role="group" aria-label={tr('module.chainPosition')}>
          <button
            aria-label={tr('module.moveEarlier')}
            title={tr('module.moveEarlier')}
            disabled={index === 0 || slot.canMoveLeft === false}
            onClick={() => move(-1)}>
            ←
          </button>
          <button
            aria-label={tr('module.moveLater')}
            title={tr('module.moveLater')}
            disabled={index === model.chain.length - 1 || slot.canMoveRight === false}
            onClick={() => move(1)}>
            →
          </button>
        </div>}
        <button disabled={model.boardFull} title={model.boardFull ? tr('board.limitReached') : undefined}
          onClick={() => openPicker('insert')}>{tr('module.insertBefore')}</button>
        {slot.canReplace !== false && (
          <button onClick={() => openPicker('replace')}>{tr('module.replace')}</button>
        )}
      </div>
      {(slot.canRoute || slot.canFeed || slot.canSplit) && (
        <details className="tc-routing">
          <summary>{tr('module.channelRouting')}</summary>
          <div className="tc-routing-options">
            {slot.canRoute && (
              <label>
                {tr('module.process')}
                <select value={slot.lane} onChange={(e) => send('lane', { ...target, value: Number(e.target.value) })}>
                  <option value="0">{tr('module.bothChannels')}</option>
                  <option value="1" disabled={slot.canRouteToSide === false}>{tr('routing.leftChannel')}</option>
                  <option value="2" disabled={slot.canRouteToSide === false}>{tr('routing.rightChannel')}</option>
                </select>
              </label>
            )}
            {slot.canFeed && (
              <label>
                {tr('module.inputSignal')}
                <select value={slot.feed} onChange={(e) => send('feed', { ...target, value: Number(e.target.value) })}>
                  {[
                    tr('module.fromModule'),
                    tr('module.passThrough'),
                    tr('module.left'),
                    tr('module.right'),
                    tr('module.sumStereo')
                  ].map((s, i) => (
                    <option key={i} value={i}>
                      {s}
                    </option>
                  ))}
                </select>
              </label>
            )}
            {slot.canSplit && (
              <button onClick={() => send('split', target)}>
                {tr('module.splitStereo')}
              </button>
            )}
          </div>
        </details>
      )}
      {photoOpen && photo && (
        <Dialog tr={tr} title={slot.name} close={() => setPhotoOpen(false)}>
          <img className="tc-large-photo" src={photo} alt={slot.name} />
        </Dialog>
      )}
    </section>
  );
}
