import { needsModuleRelease, type Effect, type Slot } from '../api/model';
import type { CableIndex } from './routing';

export type SlotFace = Pick<Slot, 'id' | 'namMode' | 'pedalOutputDb' | 'irPreview' | 'instance' | 'name' | 'family' | 'kind' | 'conversion' | 'width' | 'lane' |
  'bypassed' | 'missing' | 'accent' | 'tile' | 'thumbnail' | 'boardValues'> & {
    releaseMissing: boolean;
    art?: string; label: string; ordinal?: number; position: number;
  };

export function tileLabel({ name, collection }: Effect) {
  const prefix = collection && collection + ' ';
  return prefix && name.startsWith(prefix) ? name.slice(prefix.length).trim() || name : name;
}

export function tileFaces(chain: readonly Slot[], cables?: CableIndex): SlotFace[] {
  const names = new Map<string, Set<string>>();
  const counts = new Map<string, number>();
  const labels = chain.map(slot => {
    const { name } = slot;
    const label = tileLabel(slot);
    if (!names.has(label)) names.set(label, new Set());
    names.get(label)!.add(name);
    counts.set(name, (counts.get(name) ?? 0) + 1);
    return label;
  });
  const seen = new Map<string, number>();
  return chain.map(({ id, namMode, irPreview, instance, name, family, kind, conversion, width, lane, bypassed, missing, iconUrl, accent, tile, thumbnail, revisionIssue }, index) => {
    const label = labels[index];
    const ordinal = (seen.get(name) ?? 0) + 1;
    seen.set(name, ordinal);
    // A stored side assignment is dormant while the preceding split is absent.
    const activeLane = cables?.incoming.get(instance)?.[0]?.lane === 0 ? 0 : lane;
    const slot = chain[index];
    const trim = slot.localAudio && slot.fields?.find(field => field.key === 'output_db');
    return { id, namMode, irPreview, instance, name, family, kind, conversion, width, lane: activeLane, bypassed, missing, art: iconUrl, accent, tile, thumbnail,
      boardValues: slot.boardValues,
      pedalOutputDb: trim ? trim.value : slot.pedalOutputDb,
      releaseMissing: needsModuleRelease(revisionIssue),
      position: index + 1,
      label: names.get(label)!.size > 1 ? name : label, ordinal: counts.get(name)! > 1 ? ordinal : undefined };
  });
}
