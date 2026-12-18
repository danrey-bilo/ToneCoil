import { createEditor } from './client';
import type { EditorEvents } from './model';

export * from './model';
export * from './client';
export type * from './commands';

interface WebViewHost {
  addEventListener<K extends keyof EditorEvents>(name: K, callback: (data: EditorEvents[K]) => void): [string, number];
  removeEventListener(handle: [string, number]): void;
  emitEvent(name: 'command', data: Record<string, unknown>): void;
}
declare global {
  interface Window { __JUCE__?: { backend: WebViewHost } }
}

const host = typeof window !== 'undefined' ? window.__JUCE__?.backend : undefined;
export const editor = createEditor(host && {
  listen(event, callback) {
    const handle = host.addEventListener(event, callback);
    return () => host.removeEventListener(handle);
  },
  command(message) { host.emitEvent('command', message); }
});
export const { send } = editor;
