import { useCallback, useLayoutEffect, useReducer, useRef } from 'react';
import { send, type Field, type Slot } from '../../api';

type Edit = { value: number; source: Field; until: number };

// A model for one switch can arrive between two changes to another dial.
// Keep each outstanding edit until the matching host echo. The timeout makes
// the host authoritative again on rejection, quantization or an external edit.
export function usePanelEdits(slot: Slot, generation: string) {
  const { instance } = slot;
  const pending = useRef(new Map<string, Edit>());
  const [, refresh] = useReducer((n: number) => n + 1, 0);
  const write = useCallback((field: Field, value: number | null) => {
    if (value === null) pending.current.delete(field.key);
    else pending.current.set(field.key, { value, source: field, until: performance.now() + 580 });
    refresh();
    send(field.kind, { instance, generation, key: field.key, value });
  }, [instance, generation]);

  useLayoutEffect(() => {
    const edits = pending.current;
    return () => edits.clear();
  }, [instance, generation]);

  useLayoutEffect(() => {
    const edits = pending.current;
    if (!edits.size) return;
    let earliest = Infinity;
    const now = performance.now();
    for (const [key, edit] of edits) {
      const field = slot.fields.find(f => f.key === key);
      const ack = field && edit.source !== field &&
        Math.abs(field.value - edit.value) <= .000001 * Math.max(1, Math.abs(edit.value));
      if (!field || ack || edit.until <= now) edits.delete(key);
      else earliest = Math.min(earliest, edit.until);
    }
    if (!Number.isFinite(earliest)) return;
    const timer = window.setTimeout(refresh, Math.max(1, earliest - now + 1));
    return () => window.clearTimeout(timer);
  });

  if (!pending.current.size) return { effective: slot, write };
  const time = performance.now();
  const fields = slot.fields.map(field => {
    const edit = pending.current.get(field.key);
    return edit && time < edit.until ? { ...field, value: edit.value } : field;
  });
  return { effective: { ...slot, fields }, write };
}
