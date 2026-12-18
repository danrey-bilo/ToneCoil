import { useEffect, useState } from 'react';
import type { EquipmentPoint, EquipmentRect, Field, Slot } from '../api';
import { useFieldEdit } from './useFieldEdit';
import { EquipmentSprite, frameSize } from './EquipmentSprite';

type Frames = Record<string, EquipmentRect>;
type Part = 'select' | 'override' | 'mode';

export function hasLever(frames: Frames, key: string, field: Field) {
  const count = field.items?.length;
  if (!count || count < 2 || !Number.isInteger(field.value) || field.value < 0 || field.value >= count)
    return false;
  const override = count === 3 && frames['override.' + key];
  return field.items!.every((_, i) => (override && i === 2) || frames['lever.' + i + '.' + key]);
}

export function EquipmentLever({ name, field: source, point, frames, slot, generation, selectors }: {
  name: string; field: Field; point: EquipmentPoint; frames: Frames;
  slot: Slot; generation: string; selectors?: Map<string, number>;
}) {
  const { field, update } = useFieldEdit(source, slot.instance, generation);
  const items = field.items!;
  const secondary = items.length === 3 && frames['override.' + name];
  const reversed = Boolean(frames['reverse.' + name]);
  // One three-way DSP parameter can have two physical two-way switches. While
  // channel 3 is active the other switch arms the channel to return to.
  const owner = slot.instance + '/' + field.key;
  const [stored, setStored] = useState(() => selectors?.get(owner) ?? 0);
  const channel3 = field.value === 2;
  useEffect(() => {
    if (secondary && !channel3) {
      selectors?.set(owner, field.value);
      setStored(field.value);
    }
  }, [secondary, channel3, selectors, owner, field.value]);
  const choose = (value: number) => {
    if (value !== field.value) update(value);
  };

  function lever(part: Part, at: EquipmentPoint, value: number, label: string, change: (index: number) => void) {
    const frame = frames['lever.' + value + '.' + name];
    const count = part === 'mode' ? items.length : 2;
    const direction = count === 2 || reversed ? -1 : 1;
    const top = direction === 1 ? 0 : count - 1;
    return <button type="button" className="equipment-anchor equipment-rocker"
      data-photo="true" data-parameter={field.key} data-lever={part} data-position={value}
      data-tall={reversed} data-value={field.value} title={label} aria-label={label}
      aria-pressed={count === 2 ? value === 1 : undefined}
      style={{ left: at[0] / 10 + '%', top: at[1] / 10 + '%', ...frameSize(frame) }}
      onClick={() => change((value + direction + count) % count)}
      onKeyDown={event => {
        let next: number;
        switch (event.key) {
          case 'ArrowUp': next = value - direction; break;
          case 'ArrowDown': next = value + direction; break;
          case 'Home': next = top; break;
          case 'End': next = count - 1 - top; break;
          default: return;
        }
        event.preventDefault();
        if (next !== value && next >= 0 && next < count) change(next);
      }}>
      <EquipmentSprite frame={frame} className="equipment-overlay"/>
    </button>;
  }

  if (!secondary) return lever('mode', point, field.value, field.name + ' · ' + items[field.value], choose);
  const selected = channel3 ? stored : field.value;
  const left: EquipmentPoint = [secondary[0] + secondary[2] / 2, secondary[1] + secondary[3] / 2];
  return <>
    {lever('override', left, Number(channel3), items[2] + ' / SELECT · ' + (channel3 ? items[2] : 'SELECT'),
      on => choose(on ? 2 : selected))}
    {lever('select', point, selected, items[1] + ' / ' + items[0] + ' · ' + items[selected],
      index => {
        selectors?.set(owner, index);
        setStored(index);
        if (!channel3) choose(index);
      })}
  </>;
}
