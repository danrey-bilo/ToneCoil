import { apiVersion, applyParameters, applySnapshot, empty, type EditorEvents, type Live, type Model } from './model';
import type { CommandArguments, CommandName } from './commands';

export interface EditorTransport {
  listen<K extends keyof EditorEvents>(name: K, callback: (data: EditorEvents[K]) => void): () => void;
  command(payload: Record<string, unknown>): void;
}

type Session = {
  model(value: Model): void;
  incompatible(received: number): void;
  live?(value: Live): void;
  opened?(value: string): void;
};

export function createEditor(transport?: EditorTransport) {
  function on<K extends keyof EditorEvents>(event: K, handle: (data: EditorEvents[K]) => void) {
    return transport?.listen(event, handle) ?? (() => {});
  }

  function send<Action extends CommandName>(action: Action, ...[payload]: CommandArguments<NoInfer<Action>>) {
    transport?.command({ ...payload, action });
  }

  function open(handlers: Session) {
    let model = empty;
    const releases = [on('model', snapshot => {
      if (snapshot.apiVersion !== apiVersion) {
        handlers.incompatible(snapshot.apiVersion);
        return;
      }
      model = applySnapshot(model, snapshot);
      handlers.model(model);
    })];
    releases.push(on('slotParameters', edit => {
      const next = applyParameters(model, edit);
      if (next === model) return;
      model = next;
      handlers.model(model);
    }));
    if (handlers.live) releases.push(on('live', handlers.live));
    if (handlers.opened) releases.push(on('opened', handlers.opened));
    send('ready');
    return () => { for (const unsubscribe of releases.splice(0)) unsubscribe(); };
  }

  return { available: !!transport, on, send, open };
}
