import type { Field, Translate } from '../../api';
import { unitText } from '../unitText';
import type { DialScale } from './design';

// A linear printed graduation may differ from the parameter's units. Never
// quantise to printed numbers or convert the value sent to the engine.
export function printedScale(field: Field, scale?: DialScale) {
  if (!scale?.size || !scale.steps || scale.ends || field.kind!=='control' || field.items) return;
  const {min,max}=field;
  const from=scale.from??0;
  if (max<=min || (min===from && max===from+scale.steps)) return;
  return (value:number)=>from+(value-min)*scale.steps/(max-min);
}

export function dialCaption(field: Field, scale: DialScale | undefined, tr: Translate) {
  const convert=printedScale(field,scale);
  if (!convert || field.kind!=='control') return;
  const decimal=tr('preference.decimalSeparator');
  const number=(n:number,digits:number)=>String(Number(n.toFixed(digits))).replace('.',decimal);
  return (value:number)=>tr('equipment.scaleValue',{
    mark:number(convert(value),2),
    parameter:[number(value,3),unitText(field.unit,tr)].filter(Boolean).join('\u00a0')
  });
}
