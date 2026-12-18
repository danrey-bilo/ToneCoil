import { useLayoutEffect, useRef, useState } from 'react';
import type { ControlField, Translate } from '../api';
import { snapControl } from './controlValue';

export function numericText(value: number, tr: Translate) {
  const compact = Math.abs(value) < .001 ? value.toPrecision(3) : value.toFixed(3);
  return String(Number(compact)).replace('.', tr('preference.decimalSeparator'));
}

export function ExactValue({
  field,
  text,
  setValue,
  tr
}: {
  field: ControlField;
  text: string;
  setValue(value: number): void;
  tr: Translate;
}) {
  const [draft, setDraft] = useState<string | null>(null);
  const cancelled = useRef(false);
  const initial = useRef('');
  const editor = useRef<HTMLInputElement>(null);
  const editing = draft !== null;
  const exact = String(field.value).replace('.', tr('preference.decimalSeparator'));
  const shown = draft ?? text;
  // Select after React swaps the compact preview for the original value.
  useLayoutEffect(() => {
    if (editing) editor.current?.select();
  }, [editing]);
  function commit() {
    const input = (draft ?? '').trim().replace(tr('preference.decimalSeparator'), '.').replace(',', '.');
    const digits = field.unit === '%' ? input.replace(/%$/, '').trim() : input;
    const typed = Number(digits);
    if (!cancelled.current && draft !== initial.current && digits && Number.isFinite(typed)) {
      const next = snapControl(typed, field.min, field.max, field.step);
      if (next !== field.value) setValue(next);
    }
    cancelled.current = false;
    setDraft(null);
  }
  return (
    <span className="tc-value">
      <input
        ref={editor}
        type="text"
        inputMode="decimal"
        aria-label={
          tr('controls.exactValue', { name: [field.name, field.unit].filter(Boolean).join(', ') })
        }
        title={
          [exact, field.unit].filter(Boolean).join(' ') +
          ' · ' +
          tr('controls.enterValue')
        }
        value={shown}
        style={{ width: Math.max(4, Math.min(26, shown.length + 1)) + 'ch' }}
        onFocus={() => {
          initial.current = exact;
          setDraft(initial.current);
        }}
        onChange={(e) => setDraft(e.target.value)}
        onKeyDown={(e) => {
          if (e.key === 'Enter' || e.key === 'Escape') {
            e.preventDefault();
            e.stopPropagation();
            cancelled.current = e.key === 'Escape';
            e.currentTarget.blur();
          }
        }}
        onBlur={commit}
      />
      {field.unit && <span>{field.unit}</span>}
    </span>
  );
}
