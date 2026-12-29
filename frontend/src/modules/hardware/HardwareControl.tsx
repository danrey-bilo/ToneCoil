import { memo } from 'react';
import type { Field, Slot, Translate } from '../../api';
import { Rotary } from '../Rotary';
import { controlName } from './controlName';
import { sameControlState } from './controlState';
import type { Box, Control } from './design';
import { dialCaption } from './graduation';
import { DialImage } from './Parts';
import { Switch } from './Switch';

type Panel = {
  slot: Pick<Slot, 'instance' | 'id' | 'name' | 'bypassed'>;
  crop: Box;
  tr: Translate;
  write(field: Field, value: number | null): void;
  bypass(): void;
  show(info: string): void;
  selectors?: Map<string, number>;
};
type Props = {
  panel: Panel;
  spec: Control;
  field?: Field;
  linked?: Field;
  disabled: boolean;
};

// Retain the mounted gesture handlers, canvases and labels of stationary
// parts. Switching channels can rebind either the main or linked field.
export const HardwareControl = memo(function HardwareControl({ panel, spec, field, linked, disabled }: Props) {
  const { slot, tr, write, show, bypass, selectors, crop } = panel;
  const [left, top, width, height] = crop;
  const { type, x, y, w, h } = spec;
  const style = {
    left: (x - w / 2 - left) / width * 100 + '%',
    top: (y - h / 2 - top) / height * 100 + '%',
    width: w / width * 100 + '%', height: h / height * 100 + '%'
  };
  if (type !== 'dial' && type !== 'slider')
    return <Switch slot={slot} tr={tr} spec={spec} field={field} style={style} linked={linked}
      update={write} show={show} bypass={bypass} disabled={disabled} selectors={selectors}/>;
  if (!field) return null;
  const label = spec.legendByField?.[field.key] ?? spec.legend;
  return <Rotary field={label ? { ...field, name: controlName(label, field.name) } : field}
    slot={slot} tr={tr} format={dialCaption(field, spec.scale, tr)}
    motion={type === 'dial' ? 'dial' : 'fader'} sweep={spec.arc}
    update={value => write(field, value)} appearance={{
      className: 'hp-control hp-' + type + '-hit' + (spec.concentric ? ' hp-' + spec.concentric : ''),
      style, disabled, followTrack:spec.followTrack, cancelOnEscape:spec.cancelOnEscape, reverse: spec.flip, trim: type === 'slider' && !spec.relativeSlide ? .1 : undefined, show,
      paint: (amount, dragging) => <DialImage spec={spec} amount={amount} dragging={dragging} selector={!!field.items}/>
    }}/>;
}, (a, b) => a.panel === b.panel && a.spec === b.spec && a.disabled === b.disabled &&
    sameControlState(a.field, b.field) && sameControlState(a.linked, b.linked));
