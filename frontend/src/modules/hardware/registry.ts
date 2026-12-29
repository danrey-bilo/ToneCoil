import m108 from './panels/mxr-m108';
import microAmp from './panels/mxr-micro-amp';
import cryBaby from './panels/dunlop-gcb95';
import hm2 from './panels/boss-hm2';
import pitchPedal from './panels/tonecoil-pitch-shifter';
import silencer from './panels/silencer';
import { cabinetStudies } from './cabinetStudies';
import type { Slot } from '../../api';
import type { Design } from './design';
import { withChanges } from './layout';
import { ds1 } from './panels/ds-1';
import { od1 } from './panels/compact';
import jvm410hjs from './panels/jvm410hjs';
import sj50 from './panels/sj50';
import tubeDriver from './panels/tube-driver';
import ultimateOctave from './panels/ultimate-octave';
import v3m from './panels/v3m';
import hiamp from './panels/hiamp';
import jca100h from './panels/jca100h';
import powerball from './panels/powerball';
import shimmer from './panels/shimmer';
import vh4 from './panels/vh4';
import markV from './panels/mark-v';
import tripleCrown from './panels/triple-crown';
import californiaTweed from './panels/california-tweed';
import ts9 from './panels/ibanez-ts9';
import markIIC from './panels/mark-iic-plus';
import markIii from './panels/mark-iii';
import metalZone from './panels/metal-zone';
import superSonic from './panels/super-sonic';
import jazzCombo from './panels/jazz-combo';

// Stable package identity is separate from localized labels, edition names,
// preset names and the user's library order. Layouts from other vendors
// can use their package descriptors without overriding factory designs.
export const instruments = new Map<string, Design>([
  ['e2b29e5c-33a0-41f0-9d54-dc749d371fe0', pitchPedal],
  ['e5c8acd3-3771-4df9-8d2e-ee33c8dd3d21', hm2],
  ['6482748e-9382-4ad6-b284-5c29ee50f2d7', cryBaby],
  ['77f0f320-cc4e-44be-9ffe-2f0b679434ae', microAmp],
  ['babadeaf-9c28-4641-8fa9-d7366a3238a2', m108],
  ['0455f997-43ca-4c9b-9269-286a19d10d48', silencer],
  ['67f25e2b-1c3f-40ff-9ad2-635d782416af', ds1],
  ['57c43635-a976-46e0-a5c1-ef843bbba616', jvm410hjs],
  ['fc48618d-3dc3-4d3a-9183-fa3362bd277d', od1],
  ['1e170e52-9ff7-40ff-995f-fab2cdef7cf5', sj50],
  ['be3bb897-6e7d-4d9a-ba58-8a034919dc3b', tubeDriver],
  ['84de10c4-22cf-4e69-9c2d-b7fbc7a8cea2', ultimateOctave],
  ['5558e374-6d37-4674-a05e-2e005830d24e', v3m],
  ['26fbbf20-f88e-46de-a76f-5aabd2c8fd8d', hiamp],
  ['913db945-c3a9-4e96-ad17-9c8d1053d913', jca100h],
  ['88d927a0-e399-4a1d-ac68-0699eee85f02', powerball],
  ['1520c0ae-a27f-4b36-a73f-942f9cd3e262', shimmer],
  ['185e9cde-535b-42ab-abd1-4fbdb52d4808', vh4],
  ['d31154a9-8b5f-4abf-b079-d2e728d2c564', markV],
  ['2ed4e896-6cf4-40ee-bc12-15f0c4d38b65', tripleCrown],
  ['d9aa41f9-4e51-4719-929c-251d07f2f276', californiaTweed],
  ['fa1de2e2-102b-4edf-b3b5-23ceaeddedf0', ts9],
  ['6e5c01fe-e1be-4e91-8657-74718ac8cb6e', markIIC],
  ['4af9d89a-c06b-4c8f-b137-af72bc58fded', markIii],
  ['1910832b-2b47-46ff-b14c-46ec168e50e6', metalZone],
  ['f4b89ab3-8ca6-44ee-b90b-a570040c8a3d', superSonic],
  ['0e5b27bd-927f-42ba-976a-7ac7a368c20b', jazzCombo],
]);

export const cabinets = new Map<string,string>([
  ['d3c3b223-59f0-5f4c-84e6-bf6f00b0e2a3', 'satch-60'],
  ['731c81dc-7cb5-5ce6-b218-34595969adc7', 'satch-green'],
  ['fcc87812-7411-5df6-a20f-6dca83ca767e', 'v3m-212'],
  ['b323d6f4-b013-5075-a95f-c2e501348ced', 'hiwatt-cab'],
  ['b679a441-726c-5dcb-b839-a02b2ccf9b21', 'mesa-cab'],
  ['4af9d89a-c06b-4c8f-b137-af72bc58fded', 'mark-iii'],
  ['f4b89ab3-8ca6-44ee-b90b-a570040c8a3d', 'super-sonic'],
  ['a0fa7c56-0772-4ddd-9320-c2ee254a3c4a', 'champ'],
  ['bf860ad9-cd8a-425b-8049-29211fce237a', 'deluxe'],
  ['6c421302-9602-4ee8-b94a-672aa24cdde4', 'pro'],
  ['4c9e667b-932a-42e3-a5d8-a9d9374c9959', 'twin'],
  ['0e5b27bd-927f-42ba-976a-7ac7a368c20b', 'jazz-combo'],
]);

for (const [slug, placement] of Object.entries(cabinetStudies)) cabinets.set(placement.id,slug);

export function drawingFor(slot: Slot | undefined) {
  if (!slot) return undefined;
  const design=instruments.get(slot.id);
  const model=slot.panel?.equipment;
  const amp=model?.kind==='combo' ? model.amp : model;
  if (!design || amp?.kind!=='amp' || !amp.anchors) return undefined;
  const anchors=new Set(design.pages.flatMap(p=>p.controls.map(c=>c.key)));
  const signed=Object.keys(amp.anchors);
  if (!signed.length || signed.some(key=>!anchors.has(key))) return undefined;
  for (const key of anchors) {
    if (!key.startsWith('@') && !Object.prototype.hasOwnProperty.call(amp.anchors,key)) return undefined;
  }
  return withChanges(design);
}
