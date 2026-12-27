import type { Field } from '../../api';

function sameStrings(a?: string[], b?: string[]) {
  return a === b || (a !== undefined && b !== undefined &&
    a.length === b.length && a.every((value, i) => value === b[i]));
}

// The host publishes all fields together. Compare only at the drawing
// boundary. The edit hooks use fresh object identities to acknowledge changes.
export function sameControlState(a?: Field, b?: Field) {
  if (a === b) return true;
  if (!a || !b || a.key !== b.key || a.name !== b.name ||
      a.value !== b.value || !sameStrings(a.items, b.items)) return false;
  if (a.kind === 'choice') return b.kind === 'choice' && sameStrings(a.captureItems, b.captureItems);
  return b.kind === 'control' && a.min === b.min && a.max === b.max &&
    a.step === b.step && a.unit === b.unit;
}
