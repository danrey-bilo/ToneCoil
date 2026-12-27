import type { Effect, Translate } from '../api/model';

export type PedalKind = 'nam' | 'ir';
export const pedalSize = { width: 70, height: 105 };

export function modelName(name: string) {
  return name.replace(/^(?:NAM|IR)\s*·\s*/, '') || name;
}

export function audioPedal(effect?: Pick<Effect, 'id'> | null): PedalKind | undefined {
  if (effect?.id?.startsWith('local-nam-')) return 'nam';
  if (effect?.id?.startsWith('local-ir-')) return 'ir';
}

export function impulseFormat({ irChannels, irSeconds }: Effect, tr: Translate) {
  const channels = irChannels === 1 ? tr('board.monoDrop') : irChannels === 2 ? tr('board.stereo')
    : irChannels ? '×' + irChannels : '';
  const duration = !irSeconds ? '' : irSeconds < .1 ? Math.round(irSeconds * 1000) + ' ' + tr('unit.milliseconds')
    : irSeconds.toFixed(2).replace('.', tr('preference.decimalSeparator')) + ' ' + tr('unit.seconds');
  return [channels, duration].filter(Boolean).join(' · ');
}
