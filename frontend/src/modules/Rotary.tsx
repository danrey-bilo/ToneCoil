import { useLayoutEffect, useRef, useState, type CSSProperties, type ReactNode } from 'react';
import type { EquipmentPoint, EquipmentRect, Field, Slot, Translate } from '../api';
import { clamp } from '../shared/clamp';
import { frameSize } from './EquipmentSprite';
import { numericText } from './ExactValue';
import { unitText } from './unitText';
import { DialArtwork } from './DialArtwork';
import { bindSlider, type Range } from './hardware/gesture';

const knobAngle = (amount: number, modeSprite: boolean, reverse = false, sweep = 270) => {
  const angle = modeSprite ? (amount < .5 ? -37 + 74 * amount : 58 * (amount - .5)) : sweep * (amount - .5);
  return { '--angle': (reverse ? -angle : angle) + 'deg', '--offset': (0.5 - amount) * 80 + '%' } as CSSProperties;
};

type Appearance = {
  className: string;
  style?: CSSProperties;
  trim?: number;
  cancelOnEscape?: boolean;
  followTrack?: boolean;
  reverse?: boolean;
  disabled?: boolean;
  show?(value: string): void;
  paint(amount: number, dragging: boolean): ReactNode;
};

export function Rotary({ slot, field, point, frame, motion, sweep, update, tr, format, appearance }: {
  slot: Pick<Slot, 'instance' | 'id'>; field: Field; point?: EquipmentPoint; frame?: EquipmentRect; tr: Translate;
  update(value: number | null): void;
  motion?: 'dial' | 'counter' | 'fader';
  sweep?: number;
  format?(value: number): string;
  appearance?: Appearance;
}) {
  const choices = field.items;
  const { min, max, step } = field.kind === 'choice' ? { min: 0, max: field.items.length - 1, step: 1 } : field;
  const modeSprite = Boolean(frame && choices && !motion);
  const reversed = appearance?.reverse ?? (modeSprite && field.kind === 'choice');
  const position = (n: number) => reversed ? min + max - n : n;
  const [draft, setDraft] = useState<number>();
  const button = useRef<HTMLButtonElement>(null);
  const resetting = useRef(false);
  const value = position(field.value);
  // A reversed dial (e.g. Reduction) moves clockwise towards more attenuation.
  // Readouts and accessibility always report its actual processor value.
  const displayedValue = (v: number) => choices ? v : position(v);
  const describe = (raw: number) => {
    const v = displayedValue(raw);
    return choices ? choices[position(v)] : format?.(v) ??
      [numericText(v, tr), field.kind === 'control' ? unitText(field.unit, tr) : ''].filter(Boolean).join(' ');
  };
  const span = max - min;
  const amount = span ? clamp(((draft ?? value) - min) / span, 0, 1) : .5;
  const range: Range = {
    min, max, value, step, tick: choices ? 1 : undefined, cycle: !!choices, trim: appearance?.trim,
    cancelOnEscape:appearance?.cancelOnEscape,followTrack:appearance?.followTrack,
    arc: motion==='fader' || appearance?.trim ? undefined : sweep ?? 270
  };
  const binding = useRef({ range, describe, update, position, appearance });
  binding.current = { range, describe, update, position, appearance };
  useLayoutEffect(() => {
    if (!button.current) return;
    return bindSlider(button.current, {
      read: () => binding.current.range,
      change(next, dragging, raw) {
        const { range, position, update } = binding.current;
        if (dragging && !range.cycle) setDraft(raw);
        if (next === range.value) return;
        range.value = next;
        update(position(next));
      },
      describe() {
        resetting.current = false;
        const { range, appearance, describe } = binding.current;
        appearance?.show?.(field.name + ' · ' + describe(range.value));
      },
      reset() {
        setDraft(undefined);
        // A reset may recall a preset instead of the field's minimum.
        // Wait for the host to confirm the new value before displaying it.
        resetting.current = true;
        binding.current.appearance?.show?.('');
        binding.current.update(null);
      },
      finish() { setDraft(undefined); }
    });
  }, [field.key, field.name, slot.instance]);
  const text = describe(value);
  useLayoutEffect(() => {
    if (!resetting.current) return;
    resetting.current = false;
    if (button.current === document.activeElement)
      binding.current.appearance?.show?.(field.name + ' · ' + text);
  }, [value, field.name, text]);
  return <button type="button" ref={button} className={appearance?.className ??
      (point ? 'equipment-anchor equipment-dial' : 'parameter-dial')} data-parameter={field.key}
    data-photo={Boolean(frame || appearance)} data-motion={motion} data-detents={Boolean(choices)}
    disabled={appearance?.disabled}
    style={appearance?.style ?? {
      ...(point && { left: point[0] / 10 + '%', top: point[1] / 10 + '%' }),
      ...(motion && frame && frameSize(frame)), ...knobAngle(amount, modeSprite, motion === 'counter', sweep)
    }}
    role="slider" aria-orientation="vertical" aria-label={field.name} aria-valuemin={min} aria-valuemax={max}
    aria-valuenow={Number(displayedValue(value).toPrecision(10))}
    aria-valuetext={text}
    title={field.name + ' · ' + text + ' · ' + tr(range.arc?'equipment.turnDial':'equipment.dragUpOrDown')}>
    {appearance ? appearance.paint(amount, draft !== undefined)
      : frame ? <DialArtwork frame={frame} device={motion === 'dial' ? slot.id : undefined} amount={amount}/>
        : <i aria-hidden="true"/>}
  </button>;
}
