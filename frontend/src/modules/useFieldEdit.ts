import { useState } from 'react';
import { send, type Field } from '../api';

// Two clicks can arrive before the host reports the first one. Keep the edit
// local to this field until the host replaces it with a fresh snapshot.
export function useFieldEdit<T extends Field>(source: T, instance: string, generation: string) {
  const [pending, setPending] = useState<{ source: T; value: number }>();
  const field = pending?.source === source ? { ...source, value: pending.value } : source;

  function update(value: number | null) {
    setPending(value === null ? undefined : { source, value });
    send(source.kind, { instance, generation, key: source.key, value });
  }

  return { field, update };
}
