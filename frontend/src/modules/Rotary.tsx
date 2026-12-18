import { useRef, useState, type CSSProperties, type PointerEvent } from 'react';
import type { EquipmentPoint, EquipmentRect, Field, Slot, Translate } from '../api';
import { clamp } from '../shared/clamp';
import { useDoubleClickReset } from '../shared/useDoubleClickReset';
import { snapControl } from './controlValue';
import { frameSize } from './EquipmentSprite';
import { DialArtwork } from './DialArtwork';

const knobAngle = (amount: number, modeSprite: boolean, reverse = false, sweep = 270) => {
  const angle = modeSprite ? (amount < .5 ? -37 + 74 * amount : 58 * (amount - .5)) : sweep * (amount - .5);
  return { '--angle': (reverse ? -angle : angle) + 'deg', '--offset': (0.5 - amount) * 80 + '%' } as CSSProperties;
};
const amountText = (value: number) => String(Number(value.toFixed(3)));

type Drive = { pointer: number; lastY: number; value: number; sent: number };

export function Rotary({ slot, field, point, frame, motion, sweep, update, tr, format }: {
  slot: Slot; field: Field; point?: EquipmentPoint; frame?: EquipmentRect; tr: Translate;
  update(value: number | null): void;
  motion?: 'dial' | 'counter' | 'fader';
  sweep?: number;
  format?(value: number): string;
}) {
  const choices = field.items;
  const { min, max, step } = field.kind === 'choice' ? { min: 0, max: field.items.length - 1, step: 1 } : field;
  // The mode sprite uses a counterclockwise choice scale. Plain dials follow the descriptor.
  const modeSprite = Boolean(frame && choices && !motion);
  const reversed = modeSprite && field.kind === 'choice';
  const [draft, setDraft] = useState<number | null>(null);
  const drag = useRef<Drive | null>(null);
  const keyboard = useRef<{ key: string; value: number } | null>(null);
  const reset = useDoubleClickReset('clientY', () => update(null));
  const choiceIndex = (position: number) => reversed ? max - position : position;
  const setPosition = (position: number) => update(choiceIndex(position));
  const value = draft ?? choiceIndex(field.value);
  const text = choices ? choices[choiceIndex(value)] : format?.(value) ??
    [amountText(value), field.kind === 'control' ? field.unit : ''].filter(Boolean).join(' ');
  const span = max - min;
  const amount = span ? clamp((value - min) / span, 0, 1) : .5;
  function finishKeyboard() {
    if (!keyboard.current) return;
    keyboard.current = null;
    setDraft(null);
  }

  function start(event: PointerEvent<HTMLButtonElement>) {
    if (event.button !== 0 || !event.isPrimary || drag.current) return;
    finishKeyboard();
    event.currentTarget.focus({ preventScroll: true });
    event.currentTarget.setPointerCapture(event.pointerId);
    drag.current = { pointer: event.pointerId, lastY: event.clientY, value, sent: value };
    setDraft(value);
  }

  function move(event: PointerEvent<HTMLButtonElement>) {
    const active = drag.current;
    if (!active || active.pointer !== event.pointerId) return;
    const travel = choices ? (event.shiftKey ? 240 : 66) : (event.shiftKey ? 1000 : 210);
    active.value = clamp(active.value + (active.lastY - event.clientY) * span / travel, min, max);
    active.lastY = event.clientY;
    const updated = snapControl(active.value, min, max, step);
    if (updated === active.sent) return;
    active.sent = updated;
    setDraft(updated);
    setPosition(updated);
  }

  function finish(event: PointerEvent<HTMLButtonElement>) {
    if (drag.current?.pointer !== event.pointerId) return;
    drag.current = null;
    setDraft(null);
  }

  return <button type="button" className={point ? "equipment-anchor equipment-dial" : "parameter-dial"} data-parameter={field.key}
    data-photo={Boolean(frame)} data-motion={motion} data-detents={Boolean(choices)}
    style={{ ...(point && { left: point[0] / 10 + '%', top: point[1] / 10 + '%' }),
      ...(motion && frame && frameSize(frame)), ...knobAngle(amount, modeSprite, motion === 'counter', sweep) }}
    role="slider" aria-label={field.name} aria-valuemin={min} aria-valuemax={max}
    aria-valuenow={Number(value.toPrecision(10))}
    aria-valuetext={text}
    title={field.name + ' · ' + text + ' · ' + tr('equipment.dragUpOrDown')}
    onPointerDown={start} onPointerMove={move}
    onPointerUp={finish} onPointerCancel={finish} onLostPointerCapture={finish}
    {...reset}
    onBlur={finishKeyboard}
    onKeyUp={event => { if (keyboard.current?.key === event.key) finishKeyboard(); }}
    onKeyDown={event => {
      if (drag.current) return;
      const current = keyboard.current?.value ?? value;
      const increment = choices ? 1 : event.shiftKey ? step || span / 1000 : Math.max(step, span / 100);
      let next: number;
      switch (event.key) {
        case 'ArrowUp': case 'ArrowRight': next = current + increment; break;
        case 'ArrowDown': case 'ArrowLeft': next = current - increment; break;
        case 'PageUp': next = current + 10 * increment; break;
        case 'PageDown': next = current - 10 * increment; break;
        case 'Home': next = min; break;
        case 'End': next = max; break;
        default: return;
      }
      event.preventDefault();
      const updated = snapControl(next, min, max, step);
      if (updated === current) return;
      keyboard.current = { key: event.key, value: updated };
      setDraft(updated);
      setPosition(updated);
    }}>
    {frame ? <DialArtwork frame={frame} device={motion === 'dial' ? slot.id : undefined} amount={amount}/>
      : <i aria-hidden="true"/>}
  </button>;
}
