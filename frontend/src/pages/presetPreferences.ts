import { useEffect, useState } from 'react';
import type { Model } from '../api';

export type Preset = Model['presets'][number];
export type Preferences = { favorite: boolean; tags: string[] };
const prefix = 'tonecoil.preset.';
const defaults: Preferences = { favorite: false, tags: [] };

export function parseTags(value: string) {
  return [...new Set(value.split(',').map(part => part.trim().slice(0, 32)).filter(Boolean))].slice(0, 8);
}

export function matchesPreset(preset: Preset, prefs: Preferences, query: string, bank: string) {
  if (bank === ':favorites' ? !prefs.favorite : bank === ':mine' ? !preset.user : bank && preset.bank !== bank)
    return false;
  return [preset.name, preset.bank, ...prefs.tags, ...(preset.modules ?? [])]
    .join(' ').toLocaleLowerCase().includes(query.trim().toLocaleLowerCase());
}

function read() {
  const values = new Map<string, Preferences>();
  try {
    for (let i = 0; i < localStorage.length; i++) {
      const key = localStorage.key(i);
      if (!key?.startsWith(prefix)) continue;
      const raw = localStorage.getItem(key);
      if (!raw) continue;
      try {
        const data = JSON.parse(raw);
        if (typeof data?.favorite === 'boolean' && Array.isArray(data.tags) && data.tags.every((t: unknown) => typeof t === 'string'))
          values.set(key.slice(prefix.length), { favorite: data.favorite, tags: parseTags(data.tags.join(',')) });
      } catch { /* Ignore a malformed entry without losing the rest. */ }
    }
  } catch { /* The host may disable storage. */ }
  return values;
}

export function usePresetPreferences() {
  const [values, setValues] = useState(read);
  const [unsaved, setUnsaved] = useState(false);
  useEffect(() => {
    const changed = (event: StorageEvent) => {
      if (!event.key || event.key.startsWith(prefix)) setValues(read());
    };
    window.addEventListener('storage', changed);
    return () => window.removeEventListener('storage', changed);
  }, []);
  const get = (preset: Preset) => values.get(preset.preference ?? preset.id) ?? defaults;
  function set(preset: Preset, patch: Partial<Preferences>) {
    const next = { ...get(preset), ...patch };
    setValues(current => new Map(current).set(preset.preference ?? preset.id, next));
    if (!preset.preference) { setUnsaved(true); return; }
    try {
      const key = prefix + preset.preference;
      if (!next.favorite && !next.tags.length) localStorage.removeItem(key);
      else localStorage.setItem(key, JSON.stringify(next));
    } catch { setUnsaved(true); }
  }
  return { get, set, unsaved };
}
