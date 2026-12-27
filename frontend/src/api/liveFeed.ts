import { useSyncExternalStore } from 'react';
import type { Live } from './model';

// All three views see the same host frame. Keep the snapshot reference until
// one of the values used by that view changes, including while it is hidden.
function view<K extends keyof Live>(...keys: K[]) {
  let snapshot: Pick<Live, K> | undefined;
  const read = () => snapshot;
  const listeners = new Set<() => void>();
  const subscribe = (notify: () => void) => {
    listeners.add(notify);
    return () => { listeners.delete(notify); };
  };
  function update(frame: Live) {
    const previous = snapshot;
    if (previous && keys.every(key => {
      const current = frame[key], old = previous[key];
      if (current === old) return true;
      return Array.isArray(current) && Array.isArray(old) && current.length === old.length &&
        current.every((value, i) => value === old[i]);
    })) return;
    snapshot = frame;
    for (const notify of listeners) notify();
  }
  return { update, subscribe, read };
}

export function createLiveFeed() {
  const status = view('tempo', 'muted', 'silentTuning', 'fault', 'clipIn', 'clipOut');
  const meters = view('peaks', 'trimIn', 'trimOut', 'initialOutputDb', 'inputs', 'outputs', 'clipIn', 'clipOut');
  const stats = view('rate', 'dsp');
  return {
    status, meters, stats,
    publish(frame: Live) {
      status.update(frame);
      meters.update(frame);
      stats.update(frame);
    }
  };
}

export type LiveFeed = ReturnType<typeof createLiveFeed>;
export type Status = NonNullable<ReturnType<LiveFeed['status']['read']>>;
export type Meters = NonNullable<ReturnType<LiveFeed['meters']['read']>>;

export function useLive<T>({ subscribe, read }: {
  subscribe(notify: () => void): () => void;
  read(): T;
}) {
  return useSyncExternalStore(subscribe, read, read);
}
