import { BoardCard, lightCell, type CardProps } from './BoardCard';
import view from './jetCard.json';

const knobs=(Object.keys(view.controls) as (keyof typeof view.controls)[]).flatMap(key=>{
  const item=view.controls[key];
  return 'arc' in item ? [{key,...item}] : [];
});

export function JetCard({values,active,className,fail}:CardProps) {
  return <BoardCard name="jca100h" width={view.width} height={view.height} layout={view.controls}
      sheetHeight={view.sheetHeight} className={className+' jet-board-card'} fail={fail}>
    {cell=><>
      {cell('Pilot',active?5:4)}
      {knobs.map(({key,arc,datum,lightOffset})=>{
        // The NORMAL face uses the same 0–9 interval as the package.
        const position=Math.max(0,Math.min(9,values[key+'_JCA100']??0));
        const angle=datum+(position/9-.5)*arc;
        return cell(key,lightCell(angle+lightOffset),angle);
      })}
      {cell('OverdriveNormal',values.OverdriveNormal_JCA100?1:0)}
      {cell('Power',active?3:2)}
    </>}
  </BoardCard>;
}
