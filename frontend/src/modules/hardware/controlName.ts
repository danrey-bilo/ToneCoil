import type { Field, Translate } from '../../api';
import type { Control } from './design';

// Use the labels printed on this particular model as landmarks. The field
// description in the user's language explains the processor behind it.
export function controlName(legend: string | undefined, name: string) {
  if (!legend || !name || legend.toUpperCase() === name.toUpperCase()) return legend || name;
  return legend + ' · ' + name;
}

export function switchPositions(spec: Control, field: Field | undefined, tr: Translate) {
  if (!spec.states) return field?.items;
  return spec.states.map((state, index) => {
    switch (state) {
      case 'ON': return tr('controls.on');
      case 'OFF': return tr('controls.off');
      case 'BLUE':
      case 'RED': return field?.items?.[index] ?? state;
      case 'CH 1':
      case 'CH 2':
      case 'CH 3': return tr('equipment.channelNumber', { n: index + 1 });
      default: return state; // E.g. NORMAL / BRIDGE and RHYTHM / LEAD.
    }
  });
}
