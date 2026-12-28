import type { Design } from '../src/modules/hardware/design';
import { refFor, types, withChanges, type Change, type Group, type Value } from '../src/modules/hardware/layout';
import { finishes } from '../src/modules/hardware/materials';
import { instruments } from '../src/modules/hardware/registry';

export const drawings = new Map(Array.from(instruments.values(), d=>[d.slug,d]));
export const titles: Record<Group,string> = {
  controls:'Механика',plates:'Панели',print:'Надписи',lamps:'Индикаторы',fittings:'Крепёж и гнёзда'
};
export const dials=['crown','rail','paddle','spear','power-spear','vh-dial','mv-dial','mv-selector','ctw-knob','ts-drive','ts-level','ts-tone','tc-knob','jc-dial','hearth','jazz','jet','dielectric','ribbed','speed',
  'ocean','cream','radio','compact-grip','compact-level','compact-od','compact-mt','compact-dist','driver-cap','octave-bar','shimmer-knob','skirted','bar','band','inner','vintage','alloy','ebony','precision','bronze','honey'];
export type Property = {
  key: string; label:string; min?:number; max?:number; step?:number; options?:string[]; color?:boolean; text?:boolean
};

export function propsFor(design:Design, page:number, group:Group, index:number): Property[] {
  const part=design.pages[page][group][index];
  const [x,y,w,h]=design.pages[page].crop;
  const number=(key:string,label:string,min:number,max:number,step=1)=>({key,label,min,max,step});
  const list=(key:string,label:string,options:string[])=>({key,label,options});
  const axes=[number('x','Центр X',x,x+w,.5),number('y','Центр Y',y,y+h,.5)];
  if ('bounds' in part) return [
    list('metal','Материал',Object.keys(finishes)),number('grain','Фактура',0,2,.05),
    number('edge','Кромка',0,12,.25),number('radius','Скругление',0,Math.min(part.bounds[2],part.bounds[3])*.32,.5)
  ];
  if ('text' in part) return [{key:'text',label:'Надпись',text:true}, ...axes,
    number('size','Кегль',4,160,.5),{key:'color',label:'Краска',color:true},
    ...(part.width?[number('width','Длина',6,w)]:[])];
  if ('mounting' in part) return [...axes,number('d','Диаметр',2,180),
    list('color','Стекло',['red','green','amber','blue','violet','white']),
    list('mounting','Оправа',['pilot','diode','slot','jewel'])];
  if ('key' in part) {
    const limits = [number('w','Ширина',6,w),number('h','Высота',6,h)];
    if (part.type==='dial') {
      const models = part.concentric ? [part.dial!] : dials.filter(d=>d!=='band');
      return [...(part.concentric==='center'?[]:axes),list('dial','Ручка',models),
        ...(part.concentric?[]:[number('w','Диаметр',12,Math.min(w,h))]),
        number('arc','Угол, °',60,345)];
    }
    return [...axes,...limits];
  }
  return [...axes,number('d','Диаметр',2,190),list('type','Деталь',['screw','jack','nut','stud','iec','din'])];
}

export function asChange(module:string,page:number,group:Group,index:number):Change {
  const design=drawings.get(module);
  if (!design || !Number.isInteger(page) || !design.pages[page] || !types.includes(group) || !Number.isInteger(index))
    throw new Error('Виды и детали не совпадают');
  const ref=refFor(design.pages[page],group,index);
  if (!ref) throw new Error('Деталь отсутствует в чертеже');
  return {module,page,group,index,ref,set:{}};
}

export function checked(c:Change): Change {
  if (!c || typeof c!=='object' || Array.isArray(c) || !c.set || typeof c.set!=='object' || Array.isArray(c.set))
    throw new Error('В файле отсутствуют свойства детали');
  const original=asChange(c.module,c.page,c.group,c.index);
  if (original.ref!==c.ref) throw new Error('Исходная деталь изменилась. Откройте актуальный чертёж.');
  const design=drawings.get(c.module)!;
  const props=propsFor(design,c.page,c.group,c.index);
  const target=design.pages[c.page][c.group][c.index];
  const pot='key' in target && target.type==='dial';
  for (const [k,v] of Object.entries(c.set)) {
    if (k==='h' && pot && c.set.w===v) continue;
    const rule=props.find(p=>p.key===k);
    if (!rule) throw new Error('Поле не относится к оформлению');
    const valid=rule.text ? typeof v==='string' && v.length<=80 && !/[\u0000-\u001f]/.test(v)
      : rule.color ? typeof v==='string' && /^#[0-9a-f]{6}$/i.test(v)
      : rule.options ? typeof v==='string' && rule.options.includes(v)
      : typeof v==='number' && Number.isFinite(v) && v>=rule.min! && v<=rule.max!;
    if (!valid) throw new Error('Недопустимое значение «'+rule.label+'»');
    original.set[k]=v;
    if (pot && k==='w') original.set.h=v;
  }
  return original;
}

export const address = (c:Change)=>[c.module,c.page,c.group,c.index].join('/');
export const same = (a:Change,b:Change)=>address(a)===address(b);

export function decode(file:unknown):Change[] {
  if (typeof file!=='object' || !file || !('format' in file) || file.format!=='tonecoil-art/1' ||
    !('changes' in file) || !Array.isArray(file.changes) || file.changes.length>4096)
    throw new Error('Нужен файл правок ToneCoil');
  const changes=file.changes.map(checked);
  if(new Set(changes.map(address)).size!==changes.length)throw new Error('Две версии одной детали');
  return changes;
}
export function merge(previous:Change[],incoming:Change[]){
  const updates=new Map(previous.map(c=>[address(c),c]));
  for (const c of incoming){
    const base=updates.get(address(c));
    updates.set(address(c),{...c,set:{...base?.set,...c.set}});
  }
  return Array.from(updates.values());
}
export function inspect(changes:Change[]){
  const issues:string[]=[];
  for(const entry of new Set(changes.map(c=>c.module))){
    const design=withChanges(drawings.get(entry)!,changes);
    for(const page of design.pages){
      const [x,y,w,h]=page.crop;
      const boxes=[...page.controls,...page.lamps,...page.fittings].map(item => {
        if ('key' in item) return item;
        const isLamp='mounting' in item;
        return {key:isLamp?'Лампа':item.type, x:item.x,y:item.y,w:item.d,
          h:isLamp && item.mounting==='slot'?item.d*.61:item.d,concentric:undefined};
      });
      for(const [i,item] of boxes.entries()){
        if (item.x-item.w/2<x || item.y-item.h/2<y || item.x+item.w/2>x+w || item.y+item.h/2>y+h)
          issues.push(entry+' · '+item.key+' выходит за пределы панели');
        for(const [j,other] of boxes.slice(i+1).entries()){
          // Only the two elements of the *same* coaxial control may overlap.
          if (j===0 && item.concentric==='rim' && other.concentric==='center'
            && item.x===other.x && item.y===other.y) continue;
          // The corner of a round pot's CSS box has no material or hit target.
          const dx=Math.abs(item.x-other.x),dy=Math.abs(item.y-other.y);
          const circles='type' in item && item.type==='dial' && item.h===item.w &&
            'type' in other && other.type==='dial' && other.h===other.w;
          if (circles ? Math.hypot(dx,dy)*2<item.w+other.w :
              dx*2<item.w+other.w && dy*2<item.h+other.h)
            issues.push(entry+' · '+item.key+' перекрывает '+other.key);
        }
      }
    }
  }
  return issues;
}

export function readValue(design:Design, c:Change, prop:Property):Value {
  const part = design.pages[c.page][c.group][c.index] as unknown as Record<string,Value>;
  return part[prop.key] ?? (prop.key==='color'? design.pages[c.page].ink : prop.key==='arc'?270:0);
}
