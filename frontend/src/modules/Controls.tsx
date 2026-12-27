import { useId } from 'react';
import type { Slot, ControlField, Field, Translate } from '../api';
import { Range } from '../shared/Range';
import { ChoiceControl } from './ChoiceControl';
import { ExactValue, numericText } from './ExactValue';
import { Rotary } from './Rotary';
import { unitText as displayUnit } from './unitText';
import { useFieldEdit } from './useFieldEdit';
import './controls.css';

function Fader({ field: source, instance, generation, unit, tr }: {
  field: ControlField; instance: string; generation: string; unit: string; tr: Translate;
}) {
  const { field, update } = useFieldEdit(source, instance, generation);
  const reset = () => update(null);
  const text = (value: number) => (field.min < 0 && value > 0 ? '+' : '') + numericText(value, tr);
  return (
    <div className="tc-fader-strip" data-parameter={field.key}>
      <div className="tc-fader-caption">
        <span title={field.name}>{field.name}</span>
        <button type="button" className="tc-fader-reset"
          aria-label={tr('controls.reset', { name: field.name })}
          title={tr('controls.restoreDefaultValue')} onClick={reset}>↺</button>
      </div>
      <Range vertical name={field.name} value={field.value} min={field.min} max={field.max} step={field.step}
        valueText={(value) => [text(value), unit].filter(Boolean).join(' ')}
        onChange={update} onReset={reset} />
      <ExactValue field={{ ...field, unit }} text={text(field.value)} setValue={update} tr={tr} />
    </div>
  );
}

export function FaderBank({
  slot, fields, name, tr, generation
}: { slot: Slot; fields: ControlField[]; name: string; tr: Translate; generation: string }) {
  const { min, max, unit } = fields[0];
  const unitText = displayUnit(unit, tr);
  const ticks = Array.from({ length: 5 }, (_, i) => ({
    top: `${i * 25}%`,
    value: Number((max - i * (max - min) / 4).toPrecision(6))
  }));
  return (
    <div className="tc-fader-scroll" role="group" aria-label={name}>
      <div className="tc-fader-bank" style={{
        gridTemplateColumns: `34px repeat(${fields.length}, minmax(68px, 1fr))`,
        minWidth: 50 + fields.length * 68
      }}>
        <div className="tc-fader-gridlines" aria-hidden="true">
          {ticks.map(({ top, value }) => <i key={top} style={{ top }} data-zero={value === 0} />)}
        </div>
        <div className="tc-fader-scale" aria-hidden="true">
          <span>{unitText}</span>
          <div className="tc-fader-marks">
            {ticks.map(({ top, value }) => (
              <span key={top} style={{ top }} data-zero={value === 0}>
                {value > 0 ? '+' : ''}{String(value).replace('.', tr('preference.decimalSeparator'))}
              </span>
            ))}
          </div>
        </div>
        {fields.map((field) => (
          <Fader key={field.key} field={field} instance={slot.instance} generation={generation} unit={unitText} tr={tr}/>
        ))}
      </div>
    </div>
  );
}

export function Parameter({ slot, field: source, tr, generation }: {
  slot: Slot; field: Field; tr: Translate; generation: string;
}) {
  const { field, update } = useFieldEdit(source, slot.instance, generation);
  const id = useId();
  const reset = () => update(null);
  const control = field.kind === 'control' && !field.items ? field : null;
  const toggle = control?.min === 0 && control.max === 1 && control.step === 1;
  const percent = control?.min === 0 && control.max === 1 && !control.unit && control.step > 0 && control.step < 1;
  const display = control && (percent
    ? { ...control, max: 100, step: control.step * 100, value: control.value * 100, unit: '%' }
    : { ...control, unit: displayUnit(control.unit, tr) });
  const displayText = (value: number) => display
    ? numericText(percent ? value * 100 : value, tr)
    : '';
  const text = displayText(field.value);
  const format = (value: number) => [displayText(value), display?.unit].filter(Boolean).join(' ');
  const applyNumber = (value: number) => update(percent ? value / 100 : value);
  const hardware = slot.panel?.equipment;
  const equipment = hardware?.kind === 'combo' ? hardware.cabinet : hardware;
  let items = field.items;
  let override = false;
  if (equipment?.kind === 'cabinet' && items) {
    const microphone = equipment.micKeys.indexOf(field.key);
    if (microphone >= 0) {
      const profile = slot.fields.find(item => item.key === equipment.profileKey)?.value ?? 0;
      const inherited = equipment.profileMics[profile]?.[microphone] ?? 1;
      items = [tr('cabinet.useProfile', { name: items[inherited] ?? tr('cabinet.off') }), ...items.slice(1)];
      override = field.value !== 0;
    }
  }
  return (
    <div className="tc-parameter" data-parameter={field.key}>
      <div className="tc-param-head">
        <span id={id} title={field.name}>{field.name}</span>
        <button
          type="button"
          className="tc-reset"
          title={tr('controls.restoreDefaultValue')}
          aria-label={tr('controls.reset', { name: field.name })}
          onClick={reset}>
          ↺
        </button>
      </div>
      {items ? (
        <>
          <ChoiceControl field={field} items={items} label={id} update={update} tr={tr} />
          {override && <small>{tr('cabinet.override')}</small>}
        </>
      ) : toggle ? (
        <button
          className="tc-switch"
          type="button"
          role="switch"
          aria-checked={field.value >= 0.5}
          aria-labelledby={id}
          onClick={() => update(field.value >= 0.5 ? 0 : 1)}>
          <b aria-hidden="true" />
          {field.value >= 0.5 ? tr('controls.on') : tr('controls.off')}
        </button>
      ) : display && (
        <div className="tc-param-value" data-wide-readout={text.length + display.unit.length > 12}>
          {!slot.kind ? <Rotary slot={slot} update={update} field={field} tr={tr} format={format} /> : <Range
            name={field.name}
            valueText={format(field.value)}
            value={display.value}
            min={display.min}
            max={display.max}
            step={display.step}
            onReset={reset}
            onChange={applyNumber}
          />}
          {slot.conversion && <output className="tc-gain-ratio">
            ×{(10 ** (field.value / 20)).toFixed(3).replace('.', tr('preference.decimalSeparator'))}
          </output>}
          <ExactValue field={display} text={text} setValue={applyNumber} tr={tr} />
        </div>
      )}
    </div>
  );
}
