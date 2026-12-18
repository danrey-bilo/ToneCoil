import { useEffect, useRef, useState } from 'react';
import { useDoubleClickReset } from './useDoubleClickReset';

type RangeProps = {
  value: number;
  min: number;
  max: number;
  step: number;
  name: string;
  valueText?: string | ((value: number) => string);
  vertical?: boolean;
  onChange(v: number): void;
  onReset?(): void;
  onGesture?(active: boolean): void;
};

// Keep the local value under the pointer while live snapshots arrive.
export function Range({
  value,
  min,
  max,
  step,
  name,
  valueText,
  vertical,
  onChange,
  onReset,
  onGesture
}: RangeProps) {
  const [draft, setDraft] = useState<number | null>(null);
  const editing = useRef(false);
  const activeGesture = useRef<RangeProps['onGesture']>(undefined);
  const reset = useDoubleClickReset(vertical ? 'clientY' : 'clientX', onReset);
  useEffect(() => () => activeGesture.current?.(false), []);
  function begin() {
    if (editing.current) return;
    editing.current = true;
    activeGesture.current = onGesture;
    onGesture?.(true);
    setDraft(value);
  }
  function end() {
    if (!editing.current) return;
    editing.current = false;
    activeGesture.current?.(false);
    activeGesture.current = undefined;
    setDraft(null);
  }
  const current = draft ?? value;
  const input = (
    <input
      type="range"
      aria-label={name}
      aria-valuetext={typeof valueText === 'function' ? valueText(current) : valueText}
      aria-orientation={vertical ? 'vertical' : undefined}
      min={min}
      max={max}
      step={step > 0 ? step : 'any'}
      value={current}
      onPointerDown={(e) => {
        if (e.button === 0) {
          e.currentTarget.setPointerCapture(e.pointerId);
          begin();
        }
      }}
      onPointerUp={end}
      onPointerCancel={end}
      onLostPointerCapture={end}
      onBlur={end}
      onKeyDown={(e) => {
        if (
          ['ArrowLeft', 'ArrowRight', 'ArrowUp', 'ArrowDown', 'Home', 'End', 'PageUp', 'PageDown'].includes(
            e.key
          )
        )
          begin();
      }}
      onKeyUp={end}
      {...reset}
      onChange={(e) => {
        const next = e.target.valueAsNumber;
        if (editing.current) setDraft(next);
        onChange(next);
      }}
    />
  );
  if (!vertical) return input;
  return (
    <div className="tc-fader-lane">
      <div className="tc-fader-rail" aria-hidden="true">
        <i style={{ top: `${100 * (max - current) / (max - min)}%` }} />
      </div>
      {input}
    </div>
  );
}
