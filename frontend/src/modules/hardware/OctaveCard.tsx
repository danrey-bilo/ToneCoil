import { BoardCard, lightCell, type CardProps } from './BoardCard';
import layout from './octaveCard.json';

export function OctaveCard({ values, active, className, fail }: CardProps) {
  return <BoardCard name="ultimate-octave" width={600} height={338} layout={layout} className={className} fail={fail}>
    {cell=><>
      {(['Level','Tone','Dist'] as const).map(key=>{
        const angle=(Math.min(10,Math.max(0,values[key]))-5)*27;
        return cell(key,lightCell(angle),angle);
      })}
      {cell('Fat',values.Fat?0:1)}
      {cell('amber',active?3:2)}
      {cell('red',active&&values.OctaveUp?5:4)}
    </>}
  </BoardCard>;
}
