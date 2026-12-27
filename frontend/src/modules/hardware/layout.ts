import type { Design, Page } from './design';
import saved from './changes.json';

export const types = ['controls','plates','print','lamps','fittings'] as const;
export type Group = typeof types[number];
export type Value = string | number;
export type Change = {
  module: string;
  page: number;
  group: Group;
  index: number;
  ref: string;
  set: Record<string, Value>;
};

export function refFor(page: Page, group: Group, index: number) {
  const item = page[group][index];
  if (!item) return '';
  if ('key' in item) return [item.key,item.type,item.option ?? ''].join('/');
  if ('bounds' in item) return item.metal+'/'+item.bounds.join(',');
  const label = 'type' in item ? item.type : 'text' in item ? item.text : item.mounting;
  return label+'/'+item.x+','+item.y;
}

// A drawing never edits a signed panel descriptor. Variants change only the
// host artwork; the authoring CLI validates every changed property and range.
export function withChanges(original: Design, changes: readonly Change[] = saved as Change[]): Design {
  const relevant = changes.filter(c=>c.module===original.slug);
  if (!relevant.length) return original;
  const pages = original.pages.slice();
  for (const {page,group,index,ref,set} of relevant) {
    const source = original.pages[page];
    if (!source || !types.includes(group) || refFor(source,group,index)!==ref) continue;
    const items = pages[page][group].slice();
    const item = items[index];
    if (!item) continue;
    items[index] = {...item,...set};
    // A coaxial stack has one common axis even when editing only the rim.
    if ('concentric' in item && item.concentric) {
      const pair = item.concentric==='rim' ? index+1 : index-1;
      const other = items[pair];
      if (other && 'concentric' in other) items[pair] = {
        ...other, x: Number(set.x??item.x), y: Number(set.y??item.y)
      };
    }
    pages[page] = {...pages[page],[group]:items};
  }
  return {...original,pages};
}
