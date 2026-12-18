import type { EquipmentRect, Field, Slot } from '../api';

// The signed panel's section order, not the current DSP enumeration order,
// identifies shared controls. A channel can redirect a knob or gate switch,
// disable an option, or cycle its own mode when reselected.
export function equipmentBindings(slot: Slot, frames: Record<string, EquipmentRect> | undefined) {
  const fields = new Map(slot.fields.map(field => [field.key, field]));
  const ordered = slot.panel?.sections.flatMap(section => section.controls) ?? [];
  const bound = new Map<string, Field>();
  const cycling = new Map<string, { field: Field; frame: EquipmentRect }>();
  const disabled = new Set<string>();
  const fieldAt = (index: number) => fields.get(ordered[index]);
  for (const [name, frame] of Object.entries(frames ?? {})) {
    if (!/^(bind|enable|cycle)(\.\d+){3,}$/.test(name)) continue;
    const [source, target, ...terms] = name.slice(name.indexOf('.') + 1).split('.').map(Number);
    const anchor = ordered[source];
    if (!anchor) continue;
    if (name.startsWith('cycle.')) {
      const mode = fieldAt(terms[0]);
      if (terms.length === 2 && mode?.items?.length && mode.value === terms[1])
        cycling.set(target + '.' + anchor, { field: mode, frame });
      continue;
    }
    const field = fieldAt(target);
    if (!field) continue;
    if (name.startsWith('enable.')) {
      if (!terms.includes(field.value)) disabled.add(anchor);
    } else if (terms.length % 2 === 0 && terms.every((n, i) =>
      i % 2 !== 0 || fieldAt(n)?.value === terms[i + 1])) {
      bound.set(anchor, field);
    }
  }
  return { fields, bound, cycling, disabled };
}
