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
