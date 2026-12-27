import { BoardCard, lightCell, type CardProps } from './BoardCard';
import view from './peaveyCard.json';

const knobs=['Ch1_PreGain','Ch2_PreGain','Low','Mid','High','Ch1_PostGain','Ch2_PostGain','Resonance','Presence'] as const;

export function PeaveyCard({values,active,className,fail}:CardProps) {
  const read=(key:string)=>values[key+'_Peavey5150Satriani']??0;
  const lead=Boolean(read('Channel'));
  return <BoardCard name="sj50" width={view.width} height={view.height} layout={view.controls}
      className={className+' peavey-board-card'} fail={fail}>
    {cell=><>
      {active&&cell('Heaters',8)}
      {knobs.map(key=>{
        // The channel recalls three hidden tone values. Both gain pairs
        // and the controls on the power stage always keep their own axes.
        const eq=key==='Low'||key==='Mid'||key==='High';
        const value=read(eq?(lead?'Ch2_':'Ch1_')+key:key);
        const angle=(Math.max(0,Math.min(10,value))-5)*28;
        const x=1600*view.controls[key].point[0]/view.width;
        return cell(key,lightCell(angle+(x-754)*.021),angle);
      })}
      {cell('Channel',Number(lead))}
      {cell('Ch1_Bright',read('Ch1_Bright')?1:0)}
      {cell('Ch1_Crunch',read('Ch1_Crunch')?1:0)}
      {cell('Power',active?2:3)}
      {cell('Rhythm',active&&!lead?5:4)}
      {cell('Lead',active&&lead?7:6)}
      {cell('Active',active?5:4)}
      {cell('Pilot',active?7:6)}
    </>}
  </BoardCard>;
}
