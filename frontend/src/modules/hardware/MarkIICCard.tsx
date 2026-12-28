import { BoardCard, lightCell, type CardProps } from './BoardCard';
import layer from './markIICCard.json';

const pots = ['Volume','Treble','Bass','Middle','Master','LeadDrive','LeadMaster'] as const;
const modes = ['Bright1','TrebleShift','BassShift','Deep','Lead','Bright2'] as const;
const bands = ['Band80Hz','Band240Hz','Band750Hz','Band2200Hz','Band6600Hz'] as const;

// At board size only a base and a shared sprite sheet are needed. The
// underlying dial, mode and GEQ values belong to the individual slot.
export function MarkIICCard({values,active,className,fail}:CardProps) {
  const read = (key:string) => values[key+'_MesaMarkIICPlus'] ?? 0;
  const amount = (key:string) => Math.min(1,Math.max(0,read(key)/10));
  const controls = layer.controls;
  return <BoardCard name="mark-iic-plus" width={layer.width} height={layer.height}
    layout={controls} sheetHeight={layer.sheetHeight} className={className+' mark-iic-board-card'} fail={fail}>
    {cell => <>
      {pots.map(key=>{
        const angle=(amount(key)-.5)*276;
        return cell(key,lightCell(angle+controls[key].lightOffset),angle);
      })}
      {modes.map(key=>cell(key,controls[key].frame+Number(active && !!read(key))))}
      {bands.map(key=><g key={key} transform={'translate(0 '+((.5-amount(key))*layer.throw)+')'}>
        {cell(key,controls[key].frame)}
      </g>)}
      {cell('Power',controls.Power.frame+Number(active))}
      {cell('Eq',controls.Eq.frame+Number(!!read('Eq')))}
      {active && cell('Jewel',controls.Jewel.frame)}
    </>}
  </BoardCard>;
}
