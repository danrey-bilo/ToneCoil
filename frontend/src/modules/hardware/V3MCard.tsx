import { createContext, useContext, useSyncExternalStore } from 'react';
import { BoardCard, lightCell, type CardProps } from './BoardCard';
import view from './v3mCard.json';

// SELECT is a physical latch. With CH 3 engaged the editor can move it
// without writing a parameter. Observe the editor's existing per-preset
// selection map so the card and drag copies see that same latch.
export class BoardSelectors extends Map<string, number> {
  private readonly listeners = new Set<() => void>();
  constructor() { super(); }
  subscribe = (notify: () => void) => {
    this.listeners.add(notify);
    return () => { this.listeners.delete(notify); };
  };
  override set(owner: string, value: number) {
    if (this.get(owner) === value) return this;
    super.set(owner, value);
    for (const notify of this.listeners) notify();
    return this;
  }
}
export const SelectorContext = createContext<BoardSelectors | null>(null);
const noSubscription = () => () => {};
const knobs = (Object.keys(view.controls) as (keyof typeof view.controls)[]).flatMap(key => {
  const item = view.controls[key];
  return 'lightOffset' in item ? [{key, offset:item.lightOffset}] : [];
});
const modes = ['MultiSwitch3','MultiSwitch2','MultiSwitch1'] as const;
const eq = ['EqX3','EqX2','EqX1'] as const;

export function V3MCard({instance,values,active,className,fail}:CardProps & {instance?:string}) {
  const read = (key:string) => values[key+'_CarvinV3M'] ?? 0;
  const channel = read('Channel');
  const selectors = useContext(SelectorContext);
  const readSelect = () => channel===2 ? selectors?.get(instance+'/Channel_CarvinV3M') ?? 0 : channel;
  const subscribe = channel===2 && selectors ? selectors.subscribe : noSubscription;
  const selected = useSyncExternalStore(subscribe,readSelect,readSelect);
  const bay = !read('LedButton') ? 16 : read('LedColor') ? 48 : 32;
  return <BoardCard name="v3m" width={view.width} height={view.height} layout={view.controls}
      sheetHeight={view.sheetHeight} className={className+' v3m-board-card'} fail={fail}>
    {cell=><>
      {active && cell('Bay',bay)}
      {cell('BoostActive',active && read('BoostActive') ? 6 : 5)}
      {cell('Channel3',active && channel===2 ? 8 : 7)}
      {cell('Channel2',active && channel===1 ? 10 : 9)}
      {cell('Channel1',active && channel===0 ? 12 : 11)}
      {cell('Power',active ? 4 : 3)}
      {knobs.map(({key,offset})=>{
        const angle=(Math.max(0,Math.min(10,read(key)))-5)*28;
        return cell(key,lightCell(angle+offset),angle);
      })}
      {modes.map(key=>cell(key,2-read(key)))}
      {eq.map(key=>cell(key,read(key) ? 2 : 0))}
      {cell('Override',channel===2 ? 2 : 0)}
      {cell('Select',selected ? 2 : 0)}
    </>}
  </BoardCard>;
}
