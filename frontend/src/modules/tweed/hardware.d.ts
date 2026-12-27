export type Settings = Record<string, number | boolean>;
export type Surface = { apply(state: Settings): void; meter(db: number): void; cleanup(): void };
export type Device = {
  id: string; kind: 'amp' | 'pedal'; w: number; h: number;
};
export const models: Device[];
export function divisionsFor(id: string): { text: string; index: number }[];
export function mountSurface(host: HTMLElement, model: Device, state: Settings, defaults: Settings, handlers: {
  text: ReturnType<typeof import('./text').tweedText>;
  hint(label: string): void;
  change(changes: Settings): void;
}): Surface;
