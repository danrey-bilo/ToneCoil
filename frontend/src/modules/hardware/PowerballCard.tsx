import { BoardCard, lightCell, type CardProps } from './BoardCard';
import view from './powerballCard.json';

const knobs=(Object.keys(view.controls) as (keyof typeof view.controls)[]).flatMap(key=>{
  const item=view.controls[key];
  return 'arc' in item ? [{key,...item}] : [];
});
const switches=['Bright','Bottom','LoLeadBottom','HiLeadBottom','OpenFocused','Channel','LoHiGain'] as const;
const indicators=['Clean','Crunch','LoLead','HiLead'] as const;

export function PowerballCard({values,active,className,fail}:CardProps) {
  const read=(key:string)=>values[key+'_GermanGain'] ?? 0;
  const selected=2*read('Channel')+read('LoHiGain');
  const {controls}=view;
  return <BoardCard name="powerball" width={view.width} height={view.height} layout={controls}
      sheetHeight={view.sheetHeight} className={className+' powerball-board-card'} fail={fail}>
    {cell=><>
      {active && cell('Valves',controls.Valves.frame)}
      {indicators.map((key,i)=>cell(key,controls[key].frame+Number(active && selected===i)))}
      {knobs.map(({key,arc,datum,lightOffset})=>{
        const value=Math.max(0,Math.min(10,read(key)));
        const angle=datum+(value/10-.5)*arc;
        return cell(key,lightCell(angle+lightOffset),angle);
      })}
      {switches.map(key=>cell(key,controls[key].frame+Number(!!read(key))))}
      {cell('Power',controls.Power.frame+Number(active))}
    </>}
  </BoardCard>;
}
