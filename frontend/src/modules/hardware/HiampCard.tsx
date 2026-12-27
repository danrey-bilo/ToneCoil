import { BoardCard, lightCell, type CardProps } from './BoardCard';
import view from './hiampCard.json';

const knobs=(Object.keys(view.controls) as (keyof typeof view.controls)[]).flatMap(key=>{
  const item=view.controls[key];
  return 'arc' in item ? [{key,...item}] : [];
});

export function HiampCard({values,active,className,fail}:CardProps) {
  return <BoardCard name="hiamp" width={view.width} height={view.height} layout={view.controls}
      sheetHeight={view.sheetHeight} className={className+' hiamp-board-card'} fail={fail}>
    {cell=><>
      {cell('Pilot',active?5:4)}
      {knobs.map(({key,arc,datum,lightOffset})=>{
        const position=Math.max(0,Math.min(10,values[key+'_HiAmp']??0));
        const angle=datum+(position/10-.5)*arc;
        return cell(key,lightCell(angle+lightOffset),angle);
      })}
      {cell('Bright',values.Bright_HiAmp?1:0)}
      {cell('Power',active?3:2)}
    </>}
  </BoardCard>;
}
