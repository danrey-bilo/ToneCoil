import type { Field, Translate } from '../../api';
import { unitText } from '../unitText';

// The plate and the LED display keep the manufacturer's lettering. Use
// translated parameter names in the readout and accessible controls.
export function tweedText(tr: Translate, bindings: ReadonlyMap<string, string>, fields: readonly Field[]) {
  const names = new Map(fields.map(field => [field.key, field.name]));
  const label = (role: string, fallback: string) => {
    switch (role) {
      case 'enabled': return tr('equipment.effect');
      case 'power': return tr('equipment.ampPower');
      case 'bridge': return tr('equipment.bridgeInputs');
      case 'test': return tr('equipment.ledTest');
      default: return names.get(bindings.get(role) ?? '') || fallback;
    }
  };
  const decimal = tr('preference.decimalSeparator');
  const db = tr('unit.decibels');
  const modes = [tr('board.stereo'), tr('equipment.pingPong'), tr('board.monoDrop'),
                 tr('equipment.lcr'), tr('equipment.doubler')];
  const channel = (name: string) => {
    if (name === 'INST.' || name === 'INSTRUMENTS') return tr('equipment.instrument');
    if (name === 'MIC.') return tr('tweed.microphone');
    return name; // Bright / Normal are the actual channel names.
  };
  return {
    label, channel,
    meter: tr('common.output') + ' · ' + tr('equipment.ledTest'),
    input: (index: number) => tr('common.input') + ' ' + index,
    state(role: string, enabled: boolean) {
      if (!enabled && role === 'enabled') return tr('board.bypassed');
      return tr(enabled ? 'controls.on' : 'controls.off');
    },
    mode: (index: number) => modes[index],
    amount(text: string) {
      return text.replace('.', decimal).replace(/ (Hz|ms|dB)$/, (_, unit) => ' ' + unitText(unit, tr));
    },
    levelRange: '−12 … +12 ' + db
  };
}
