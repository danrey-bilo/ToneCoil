import type { MessageId, Translate } from '../i18n';

const families: Partial<Record<string, MessageId>> = {
  Amp: 'family.amp',
  Cab: 'family.cabinet',
  Overdrive: 'family.overdrive',
  EQ: 'family.eq',
  Delay: 'family.delay',
  Reverb: 'family.reverb',
  Pitch: 'family.pitch',
  Routing: 'family.routing',
  Split: 'family.split',
  Mix: 'family.mix',
  Impulse: 'family.impulse',
  Neural: 'family.neural',
  Gate: 'family.gate',
  Distortion: 'family.distortion',
  Fuzz: 'family.fuzz',
  Chorus: 'family.chorus',
  Phaser: 'family.phaser',
  Dynamics: 'family.dynamics',
  Modulation: 'family.modulation',
  Room: 'family.room',
  Filter: 'family.filter',
  Effect: 'family.effect',
  Module: 'family.effect'
};
export function familyName(family: string, tr: Translate) {
  const id = Object.prototype.hasOwnProperty.call(families, family) ? families[family] : undefined;
  return id ? tr(id) : family;
}

const categoryOrder = ['Amp', 'Cab', 'Effect', 'Neural', 'Impulse', 'Routing'];

// Keep the original family for the device label and search inside a category.
export function libraryCategory(family: string) {
  if (!family) return 'Effect';
  if (family === 'Split' || family === 'Mix') return 'Routing';
  if (categoryOrder.includes(family) || !Object.prototype.hasOwnProperty.call(families, family)) return family;
  return 'Effect';
}

export function categoryName(category: string, tr: Translate) {
  if (category === 'Effect') return tr('library.pedals');
  if (category === 'Impulse') return tr('library.impulses');
  return familyName(category, tr);
}

export function categoryCounts(items: readonly { family: string }[]) {
  const counts = new Map(categoryOrder.map(name => [name, 0]));
  for (const item of items) {
    const category = libraryCategory(item.family);
    counts.set(category, (counts.get(category) ?? 0) + 1);
  }
  return [...counts].filter(([name, count]) => count > 0 || name === 'Neural' || name === 'Impulse');
}
