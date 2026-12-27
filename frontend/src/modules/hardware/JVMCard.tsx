import { BoardCard, lightCell, type CardProps } from './BoardCard';
import view from './jvmCard.json';

const channels=['Clean','Crunch','OD1','OD2'] as const;
const selectors=['Mode0','Mode1','Mode2','Mode3'] as const;
const colours=['Green','Orange','Red'] as const;
const staticKeys=new Set<string>([...selectors,'Power','GateOn','MidShift','Master2']);
const knobs=(Object.keys(view.controls) as (keyof typeof view.controls)[]).filter(k=>!staticKeys.has(k));

export function JVMCard({values,active,className,fail}:CardProps) {
  const read=(key:string)=>values[key+'_MarshallJVMSatriani']??0;
  const mode=read('Mode');
  const channel=channels[mode];
  const colour=read(channel+'_Mode');
  const master=read(channel+'_MasterType');
  const gate=read(channel+'_'+colours[colour]+'_GateOn');
  const shift=mode>=2?read(channel+'_MidShift'):0;
  return <BoardCard name="jvm410hjs" width={view.width} height={view.height} layout={view.controls}
      className={className+' jvm-board-card'} fail={fail}>
    {cell=><>
      {knobs.map(key=>{
        // Resonance and Presence share the physical knob pair across the
        // two masters. The two master volume knobs are always independent.
        const param=master && (key==='Master1_Reso'||key==='Master1_Presence')
          ? key.replace('Master1_','Master2_'):key;
        const angle=(Math.max(0,Math.min(10,read(param)))-5)*30;
        const [x,y]=view.controls[key].point;
        const light=(1600*x/view.width-881)*.016+(y*662/view.height<481?-1.35:1.35);
        return cell(key,lightCell(angle+light),angle);
      })}
      {selectors.map((key,i)=>cell(key,active && mode===i ? colour+1:0))}
      {cell('Power',active?4:5)}
      {cell('Master2',active&&master?3:0)}
      {cell('GateOn',active&&gate?3:0)}
      {cell('MidShift',active&&shift?3:0)}
    </>}
  </BoardCard>;
}
