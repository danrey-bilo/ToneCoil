import type { Translate } from '../api';

// Only translate display units. Presets, parameter IDs and the numerical
// value sent to the processor always use the unit in the descriptor.
export function unitText(unit: string, tr: Translate) {
  switch (unit) {
    case 'dB': return tr('unit.decibels');
    case 'Hz': return tr('unit.hertz');
    case 'kHz': return tr('unit.kilohertz');
    case 'ms': return tr('unit.milliseconds');
    case 's': return tr('unit.seconds');
    case 'st': return tr('unit.semitones');
    default: return unit;
  }
}
