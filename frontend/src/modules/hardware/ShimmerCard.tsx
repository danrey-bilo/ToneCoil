import { BoardCard, lightCell, type CardProps } from './BoardCard';
import view from './shimmerCard.json';

// Control ranges are the signed semitones, lower decay limit and four
// percentages in the distributed Iron Horizon package.
const dials=[
  ['Decay',10,100],['Size',0,100],['Shift',-12,12],
  ['Modulation',0,100],['ModRate',0,100],['Mix',0,100]
] as const;

export function ShimmerCard({ values, active, className, fail }: CardProps) {
  return <BoardCard name="shimmer" width={view.width} height={view.height} layout={view.controls} className={className+' shimmer-board-card'} fail={fail}>
    {cell=><>
      {dials.map(([key,min,max])=>{
        const amount=Math.max(0,Math.min(1,(values[key]-min)/(max-min)));
        const angle=(amount-.5)*276;
        return cell(key,lightCell(angle),angle);
      })}
      {cell('mode',values.Mode?1:0)}
      {cell('amber',active?2:3)}
    </>}
  </BoardCard>;
}
