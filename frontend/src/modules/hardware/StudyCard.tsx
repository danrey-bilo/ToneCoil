import { BoardCard, lightCell, type CardProps } from './BoardCard';
import sheets from './studyCards.json';

type Part = {
  point:number[]; size:number; initial?:number; min?:number; max?:number;
  travel?:number; angle?:number; lightOffset?:number; datum?:number;
  frame?:number; count?:number; when?:Record<string,number>;
};
type Sheet = {width:number; height:number; sheetHeight:number; controls:Record<string,Part>};
const cards:Record<string, Sheet> = sheets;
export const hasStudyCard = (name:string) => Object.prototype.hasOwnProperty.call(cards,name);

// Each slot supplies its own values. The physical travel and the field
// range are independent: a bipolar graphic EQ is centred at zero.
export function StudyCard({ name, values, active, className, fail }: CardProps & { name:string }) {
  const {controls,width,height,sheetHeight}=cards[name];
  return <BoardCard name={name} width={width} height={height} layout={controls}
    sheetHeight={sheetHeight} className={className+' study-board-card'} fail={fail}>
    {cell => Object.entries(controls).map(([key,part])=>{
      const {frame=0,min=0,max=1}=part;
      if(part.when) {
        const on=active && Object.entries(part.when).every(([field,value])=>values[field]===value);
        return cell(key,frame+Number(on));
      }
      const value=key==='@power' ? Number(active) : values[key]??part.initial??min;
      const amount=Math.max(0,Math.min(1,(value-min)/(max-min)));
      if(part.angle) {
        const degrees=(part.datum??0)+(amount-.5)*part.angle;
        return cell(key,frame+lightCell(degrees+(part.lightOffset??0)),degrees);
      }
      if(part.travel)
        return <g key={key} transform={'translate(0 '+((.5-amount)*part.travel)+')'}>{cell(key,frame)}</g>;
      return cell(key,frame+Math.round(amount*((part.count??2)-1)));
    })}
  </BoardCard>;
}
