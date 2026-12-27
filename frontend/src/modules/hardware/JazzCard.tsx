import { BoardCard, lightCell, type CardProps } from './BoardCard';
import view from './jazzCard.json';

const knobs=(Object.keys(view.controls) as (keyof typeof view.controls)[]).flatMap(key=>{
  const item=view.controls[key];
  return 'arc' in item ? [{key,...item}] : [];
});

export function JazzCard({values,active,className,fail}:CardProps) {
  const {controls}=view;
  return <BoardCard name="jazz-combo" width={view.width} height={view.height} layout={controls}
      sheetHeight={view.sheetHeight} className={className+' jazz-board-card'} fail={fail}>
    {cell=><>
      {knobs.map(({key,arc,datum,lightOffset})=>{
        // The three-position selector has a negative sweep in the atlas.
        const range=key==='VibChr'?2:10;
        const value=Math.max(0,Math.min(range,values[key+'_Roland120']??0));
        const angle=datum+(value/range-.5)*arc;
        return cell(key,lightCell(angle+lightOffset),angle);
      })}
      {cell('Bright',controls.Bright.frame+Number(!!values.Bright_Roland120))}
      {cell('Pilot',controls.Pilot.frame+Number(active))}
      {cell('Power',controls.Power.frame+Number(active))}
    </>}
  </BoardCard>;
}
