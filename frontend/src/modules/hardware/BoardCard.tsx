import type { ReactNode } from 'react';

export type CardProps = {
  values: Readonly<Record<string,number>>; active: boolean; className: string; fail(): void;
};
type Item = { point: number[]; size: number; span?: number; rows?: number };
type Cell<T> = (key:keyof T & string, index:number, degrees?:number)=>ReactNode;

// Each instance is a passive stack of small texture cells. Rotate the
// actual mark continuously in local coordinates. Only the light is rounded
// to one of 16 orientations. All instances use the same two image URLs.
export function BoardCard<T extends Record<string,Item>>({name,width,height,layout,sheetHeight=640,className,fail,children}: {
  name: string; width: number; height: number; layout: T; sheetHeight?: number;
  className: string; fail():void; children(cell: Cell<T>): ReactNode;
}) {
  const asset='/factory/hardware/views/'+name+'-';
  const cell:Cell<T>=(key,index,degrees)=>{
    const {size,point:[x,y],span=1,rows=1}=layout[key];
    const rotary=degrees!==undefined;
    const rect=rotary?[index%4*128,Math.floor(index/4)*128,128,128]:[index%8*64,512+Math.floor(index/8)*64,64*span,64*rows];
    return <g key={key} data-card-part={key} data-frame={index} transform={rotary?'rotate('+degrees+' '+x+' '+y+')':undefined}>
      <svg x={x-size*span/2} y={y-size*rows/2} width={size*span} height={size*rows} viewBox={rect.join(' ')} overflow="hidden">
        <image width="512" height={sheetHeight} href={asset+'sheet.webp'} onError={fail}/>
      </svg>
    </g>;
  };
  return <span aria-hidden="true" className={className+' board-card'}>
    <img data-card={name} src={asset+'base.webp'} alt="" draggable={false}
      style={{display:'block',width:'100%',height:'100%',objectFit:'contain'}} onError={fail}/>
    <svg viewBox={'0 0 '+width+' '+height} width="100%" height="100%" style={{position:'absolute',inset:0}}>
      {children(cell)}
    </svg>
  </span>;
}

export function lightCell(degrees:number) {
  return Math.round((.5+degrees/360)*16)%16;
}
