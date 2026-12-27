import { BoardCard, lightCell, type CardProps } from './BoardCard';
import view from './vh4Card.json';

const knobs=(Object.keys(view.controls) as (keyof typeof view.controls)[]).flatMap(key=>{
  const item=view.controls[key];
  return 'arc' in item ? [{key,...item}] : [];
});
const bright=['Ch1Bright','Ch2Bright','Ch3Bright','Ch4Bright'] as const;
const channels=['Channel1','Channel2','Channel3','Channel4'] as const;

export function VH4Card({values,active,className,fail}:CardProps) {
  const read=(key:string)=>values[key+'_Diezel'] ?? 0;
  const selected=read('ChannelSwitch');
  const {controls}=view;
  return <BoardCard name="vh4" width={view.width} height={view.height} layout={controls}
      sheetHeight={view.sheetHeight} className={className+' vh4-board-card'} fail={fail}>
    {cell=><>
      {knobs.map(({key,arc,datum,lightOffset})=>{
        const value=Math.max(0,Math.min(10,read(key)));
        const angle=datum+(value/10-.5)*arc;
        return cell(key,lightCell(angle+lightOffset),angle);
      })}
      {bright.map(key=>cell(key,controls[key].frame+Number(!!read(key))))}
      {channels.map((key,i)=>cell(key,controls[key].frame+Number(active && selected===i)))}
      {cell('Power',controls.Power.frame+Number(active))}
    </>}
  </BoardCard>;
}
