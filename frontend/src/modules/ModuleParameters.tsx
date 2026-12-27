import { useState } from 'react';
import { send, type ControlField, type Slot, type Translate } from '../api';
import { localizedLabel } from '../i18n';
import { FaderBank, Parameter } from './Controls';
import { ids as tweedIds } from './tweed/catalog';
import { cabinets, instruments } from './hardware/registry';

export function parameterGroups(slot: Slot, language: string, tr: Translate) {
  const fields = new Map(slot.fields.map((field) => [field.key, field]));
  const claimed = new Set<string>();
  const groups = (slot.panel?.sections ?? [])
    .map((group) => {
      const title = localizedLabel(group.title, language);
      const entries = group.controls.flatMap((key) => {
        const field = fields.get(key);
        if (!field || claimed.has(key)) return [];
        claimed.add(key);
        return [field];
      });
      return { title, entries, layout: group.layout };
    })
    .filter((group) => group.entries.length > 0);
  const rest = slot.fields.filter((field) => !claimed.has(field.key));
  if (rest.length)
    groups.push({
      title: groups.length ? tr('module.otherControls') : tr('common.controls'),
      layout: undefined,
      entries: rest
    });
  return groups;
}

export function ModuleParameters({ slot, tr, language, generation }: {
  slot: Slot; tr: Translate; language: string; generation: string;
}) {
  const [query, setQuery] = useState('');
  const [section, setSection] = useState(0);
  const groups = parameterGroups(slot, language, tr);
  const shown = groups[Math.min(section, groups.length - 1)];
  const term = query.trim().toLocaleLowerCase();
  const entries = term
    ? slot.fields.filter((field) =>
        (field.name + ' ' + (field.kind === 'control' ? field.unit : '') + ' ' + field.key).toLocaleLowerCase().includes(term)
      )
    : (shown?.entries ?? []);
  const faders = !term && shown?.layout === 'faders' &&
    entries.every((field): field is ControlField => field.kind === 'control' && !field.items)
    ? entries : [];
  const firstFader = faders[0];
  const showFaders = firstFader && firstFader.min < firstFader.max &&
    faders.every(({ min, max, unit }) => min === firstFader.min && max === firstFader.max && unit === firstFader.unit);
  const canReset = !tweedIds[slot.id] && !instruments.has(slot.id) && !cabinets.has(slot.id) &&
    slot.hasFactoryDefaults && !slot.parametersFailed && slot.parametersReady !== false;
  if (!slot.fields.length && slot.parametersFailed)
    return (
      <div className="tc-no-params" role="status">
        <p>{tr('module.preparationFailed')}</p>
        <button onClick={() => send('refresh')}>{tr('module.retryPreparation')}</button>
      </div>
    );
  if (!slot.fields.length)
    return (
      <p className="tc-no-params">
        {tr(slot.parametersReady === false ? 'module.loadingControls' : 'module.noControls')}
      </p>
    );
  return (
    <div className="tc-controls" aria-label={tr('module.moduleControls')}>
      {(canReset || groups.length > 1 || slot.fields.length > 12) && (
        <div className="tc-controls-toolbar">
          {groups.length > 1 && (
            <div className="tc-sections" role="group" aria-label={tr('module.panelSection')}>
              {groups.map((group, i) => (
                <button
                  key={i}
                  aria-pressed={!term && group === shown}
                  onClick={() => {
                    setQuery('');
                    setSection(i);
                  }}>
                  {group.title || tr('common.controls')}
                </button>
              ))}
            </div>
          )}
          {slot.fields.length > 12 && (
            <input
              type="search"
              aria-label={tr('module.searchControls')}
              placeholder={tr('module.searchControlsPlaceholder')}
              value={query}
              onChange={(e) => setQuery(e.target.value)}
            />
          )}
          {canReset && (
            <button type="button" data-action="reset-module"
              onClick={() => send('resetModule', { instance: slot.instance, generation })}>
              {tr('controls.restoreFactory')}
            </button>
          )}
        </div>
      )}
      {showFaders ? (
        <FaderBank slot={slot} generation={generation} fields={faders} name={shown.title || tr('module.faders')} tr={tr} />
      ) : entries.length ? (
        <div className="tc-parameter-bank">
          {entries.map((field) => (
            <Parameter key={field.key} slot={slot} generation={generation} field={field} tr={tr} />
          ))}
        </div>
      ) : (
        <p className="tc-no-params">
          {tr('module.noMatchingControls')}
        </p>
      )}
    </div>
  );
}
