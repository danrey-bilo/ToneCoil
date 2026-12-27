// Separate the actual product drawing into independent, transparent renders.
// No screenshots of the desktop, input events, live profiles or DSP needed.
function prepareLayers(){
 const mat=document.querySelector('.mat');
 const parts=[];
 const names={
  'pb-spill':'Отсвет ламп на решётке','handle-shadow':'Тень ручки переноса','handle-screws':'Винты ручки',
  buckle:'Скобы ручки','chassis-straps':'Крепления шасси',script:'Надпись модели',aperture:'Вырез и тень',enclosure:'Корпус',case:'Основа',finish:'Обивка и эмаль',handle:'Ручка переноса',shield:'Поле логотипа',
  vent:'Вентиляция',cloth:'Ткань или сетка',corners:'Уголки',feet:'Опоры',wheels:'Колёса',
  'heat-sink':'Радиатор',fuse:'Предохранитель','mains-lead':'Ввод кабеля','top-rail':'Верхний кант',
  ferrule:'Гайка потенциометра',thumbscrew:'Винт крышки',fasteners:'Крепёж',screws:'Винт',sockets:'Разъём',dc:'Питание 9 В',socket:'Вход',
  din:'Разъём FS44L',iec:'Питание IEC',metal:'Панель',texture:'Фактура',edge:'Кромка',rules:'Линии',
  marks:'Деколь',print:'Надписи',scales:'Шкалы',indicators:'Лампа',valves:'Подсветка ламп','valve-bay':'Лампы и трансформаторы','mesh-cast':'Тень перфорации',
  'joint-contact':'Тень под шарниром',apron:'Торец крышки',bushing:'Направляющая винта',raking:'Отражение при наклоне','screw-shadow':'Тень винта','cap-cast':'Тень головки под педалью',
  emboss:'Тиснение',seat:'Посадочное место',pedal:'Крышка',rubber:'Накладка',hinge:'Петли',reflection:'Отражение',
  'caster-cups':'Верхние опорные чашки','script-shadow':'Тень логотипа',piping:'Белый кант','badge-shadow':'Тень таблички','badge-ink':'Печать на табличке',plug:'Штекер',badge:'Шильдик',grille:'Панель динамиков',cones:'Динамик',fold:'Изгиб',
  'power-cord':'Сетевой кабель','speaker-lead':'Витая пара динамика','speaker-plug':'Угловой штекер',
  'speaker-mount':'Винты динамика','baffle-grain':'Фактура щита',
  eyelets:'Крепления решётки','lower-guards':'Нижние накладки',weave:'Защитная ткань','cloth-shadow':'Просветы над динамиками',recess:'Внутренняя тень',cable:'Кабель',glass:'Линза',readout:'Дисплей',
  model:'Модель',amplifier:'Усилитель',tread:'Крышка',foot:'Футсвитч',knob:'Ручка',dial:'Ручка',
  fader:'Фейдер',slider:'Фейдер',lever:'Тумблер',push:'Кнопка',channel:'Канал',rocker:'Клавиша',
  switch:'Переключатель',slide:'Переключатель',grip:'Насечка',
  control:'Переключатель',meter:'Индикатор',pad:'Накладка',bpm:'Синхронизация',jack:'Вход',toggle:'Тумблер',
  contact:'Контакт',key:'Кнопка',plunger:'Кнопка',rotary:'Ручка',test:'Проверка',power:'Питание',
  override:'Выбор канала',select:'Выбор канала',seal:'Оттенок',position:'Корпус микрофона'
 };
 const label=(key)=>names[key]||key;
 const nodes=new Set();
 const small=(target,ratio=1.5)=>{
   const b=target.getBoundingClientRect();
   const margin=Math.max(16,Math.max(b.width,b.height)*ratio);
   return {x:b.x-margin,y:b.y-margin,width:b.width+2*margin,height:b.height+2*margin};
 };
 function add(el,group,name,clip,extra={}){
  if(!el)return;
  parts.push({el,group,name,clip,...extra});
  nodes.add(el);
 }
 function housing(el,group){
   const zones=[...el.querySelectorAll('path[data-zone]')];
   if(!zones.length){add(el,group,'Корпус');return;}
   // Expose an independently clipped copy of the clean metal patch just
   // once. The shared photo is resolved a single time by the browser.
   const copy=el.querySelector(':scope > g[mask]');
   if(copy)add(copy,group,'Поверхность под кабелем',undefined,{parent:el});
   // The reference matte lets the writer lock common vector boundaries
   // to the same subpixel, without painting both sides of the seam.
   add(el,group,'',undefined,{partition:zones.length});
   zones.forEach(zone=>add(el,group,label(zone.dataset.zone),undefined,{zones,zone}));
 }
 function fittings(el,group){
   [...el.children].forEach((item,i)=>add(item,group,label(item.dataset.layer||'fasteners')+' '+(i+1),small(item,.3)));
 }
 function texts(el,group){
   const letters=[...el.querySelectorAll(':scope > text')];
   if(!letters.length){add(el,group,label('print'));return;}
   const paths=[...el.children].filter(c=>c.tagName!=='text');
   paths.forEach((v,i)=>add(v,group,'Линия '+(i+1),small(v,.1)));
   letters.forEach(v=>add(v,group,v.textContent.trim()||'Надпись',small(v,.15)));
 }
 function face(svg,title){
   for(const node of svg.children){
    const type=node.dataset.layer;
    if(node.hasAttribute('data-material')){
      if(['mark-iii','super-sonic'].includes(svg.dataset.drawing)){
        // Separate the translucent bevel from the outline. Their antialias
        // samples belong to different layers in a transparent PSD.
        const edge=node.querySelector('[data-layer=edge]');
        if(edge && edge.hasAttribute('stroke')){
          const lip=edge.cloneNode(false);
          lip.removeAttribute('stroke');lip.removeAttribute('stroke-width');
          lip.dataset.layer='Свет на фаске';
          edge.setAttribute('fill','none');edge.before(lip);
        }
      }
      for(const c of node.children)add(c,title,label(c.dataset.layer)+' · '+node.dataset.material);
    }
    else if(type==='enclosure')housing(node,title);
    else if(svg.dataset.drawing==='v3m' && type==='valves') {
      for(const valve of node.children)add(valve,'Лампы',valve.dataset.valve+' · '+(+valve.dataset.valve.slice(1)>4?'EL84':'12AX7'));
    }
    else if(svg.dataset.drawing==='v3m' && type==='handle') {
      for(const child of node.children)add(child,'Переносная ручка',label(child.dataset.layer));
    }
    else if(type==='cloth' && svg.dataset.drawing==='sj50'){
      for(const child of node.children)add(child,'Защитная решётка',
        child.dataset.layer==='perforation'?'Перфорированная сталь':label(child.dataset.layer));
    }
    else if(type==='cloth-shadow' && svg.dataset.drawing==='sj50')add(node,title,'Затенение кромок проёма');
    else if(type==='print' && ['tube-driver','ultimate-octave','shimmer','hiamp'].includes(svg.dataset.drawing)){
      for(const printed of node.children)add(printed,title+' • надписи',
        printed.dataset.legend||printed.textContent.trim(),small(printed,.14));
    }
    else if(type==='print')texts(node,title+' • надписи');
    else if(type==='rules' && ['mark-iii','super-sonic','ds-1','od-1','metal-zone','tube-driver','shimmer','jvm410hjs','sj50','v3m','hiamp','jca100h','powerball','vh4','jazz-combo'].includes(svg.dataset.drawing)){
      [...node.children].forEach((child,i)=>add(child,title+' • разметка',(child.nodeName==='g'?'Кант ':'Риска ')+(i+1)));
    }
    else if(type==='marks' && svg.dataset.drawing==='powerball'){
      [...node.children].forEach((child,i)=>add(child,title+' • разметка',i?'6L6GC':'Tube Amp'));
    }
    else if(type==='marks' && svg.dataset.drawing==='jvm410hjs'){
      for(const child of node.children)add(child,title+' • разметка',child.dataset.layer==='shield'?'Марка Marshall':'Номер модели и подпись');
    }
    else if(type==='marks'||type==='scales'){
      [...node.children].forEach((child,i)=>add(child,title+' • разметка',label(type)+' '+(i+1)));
    }
    else if((type==='buckle'||type==='handle-screws')&&svg.dataset.drawing==='super-sonic'){
      [...node.children].forEach((piece,index)=>add(piece,title,label(type)+(index?' · справа':' · слева'),small(piece,.16)));
    }
    else if(type==='fasteners')fittings(node,title+' • крепёж');
    else if(type)add(node,title,label(type));
   }
 }
 function control(button,group){
   const p=(button.dataset.parameter||button.dataset.key||button.getAttribute('aria-label')||'').trim();
   const kind=button.getAttribute('role')==='slider'?button.matches('.hp-slider-hit,.fader-track')?'fader':'knob'
     :button.className.match(/hp-control hp-([a-z]+)(?: |$)/)?.[1]||button.className.replace(/^control /,'').split(' ')[0]||button.dataset.layer||'switch';
   const alt=button.dataset.option;
   const name=label(kind)+' · '+p.replace(/_([a-zA-Z0-9]+)$/,'')+(alt!==undefined?' · '+(+alt+1):'');
   if(kind==='foot' && button.closest('.hp-body[data-hardware-id=shimmer]')){
     // Use the reference viewport for the resampled metal rim. Clipping
     // before rasterisation changes one line of pixels in the final PSD.
     add(button,group,name);
     return;
   }
   if(button.closest('.hp-body:is([data-hardware-id=sj50],[data-hardware-id=v3m],[data-hardware-id=hiamp],[data-hardware-id=jca100h],[data-hardware-id=powerball],[data-hardware-id=vh4])')){
     add(button,group,kind==='override'?'Тумблер CH 3':kind==='select'?'Тумблер CH 1 / CH 2':name);
     return;
   }
   if(button.closest('.hp-body[data-hardware-id=jvm410hjs]')){
     const light=button.querySelector('.hp-push-shell .hp-button-face');
     // Keep the entire height of the fractional canvas and the soft cast
     // at this native scale. WebView can round cropped clip rects inward.
     add(button,group,name);
     if(light)add(light,group,'Линза · '+name,null,{parent:button,sheet:'keylight'});
     const filament=button.querySelector('[data-part=jvm-power] .hp-faceprint');
     if(filament)add(filament,group,'Питание · свечение',null,{parent:button,sheet:'tube',blendMode:'screen'});
     return;
   }
   if(button.closest('.hp-body[data-hardware-id=mark-iii]')){
     if(kind==='lever'){
       add(button,group,name);
       return;
     }
     const light=button.querySelector('.hp-push-shell .hp-button-face');
     if(light){
       add(button,group,name);
       add(light,group,'Линза · '+p.split('_')[0],null,{parent:button,sheet:'keylight'});
       return;
     }
     const dial=button.querySelector('.hp-skirt');
     const fader=button.querySelector('.hp-track .cap');
     if(dial||fader){
       add(button,group,(fader?'Прорезь · '+p:name),small(button,1.05));
       add(dial||fader,group,(dial?'Цифры · '+p:name),small(button,1.05),{parent:button,sheet:dial?'ink':'cap'});
       return;
     }
   }
   add(button,group,name,kind==='socket'||kind==='jack'||kind==='fader'?null:small(button,1.05));
 }
 function head(section){
   const prefix='Шасси';
   face(section.querySelector(':scope > .hp-face'),prefix);
   const cords=section.querySelector(':scope > .hp-hanging > svg');
   if(cords)face(cords,'Разъёмы и кабели');
   const moving=section.querySelector(':scope > .hp-projection');
   if(moving){
     for(const c of moving.children){
       if(c.matches('.hp-leaf'))face(c.querySelector('svg'),'Крышка');
       else if(c.matches('.hp-keeper'))face(c,'Крепление крышки');
       else add(c,'Крышка',label(c.dataset.layer));
     }
   }
   for(const c of section.querySelectorAll(':scope > .hp-valves'))add(c,'Подсветка','Лампы за решёткой');
   for(const [i,lamp] of [...section.querySelectorAll(':scope > .hp-lamps > *')].entries())
     add(lamp,'Подсветка','Лампа '+(i+1),small(lamp,2.4));
   const keys=[...section.querySelectorAll(':scope > button.hp-control')];
   keys.sort((a,b)=>(parseInt(getComputedStyle(a).zIndex)||0)-(parseInt(getComputedStyle(b).zIndex)||0));
   for(const b of keys)control(b,'Управление');
 }
 function baffle(section){
   const b=section.querySelector('.hp-baffle');
   for(const n of b.querySelectorAll('[data-layer]')){
      if(n.closest('defs')||n.closest('[data-layer=enclosure]')!==null&&n.dataset.layer!=='enclosure')continue;
      const t=n.dataset.layer;
      if(t==='enclosure')housing(n,'Кабинет');
      else if(t==='aperture' && b.matches('.hp-s60,.hp-sg,.hp-se4123')){
        [...n.children].forEach((item,i)=>add(item,'Динамики','Кромка и тень выреза '+(i+1),small(item,.1)));
      }
      else if(t==='eyelets'||t==='lower-guards'){
        [...n.children].forEach((piece,i)=>add(piece,'Кабинет',label(t)+' '+(i+1),small(piece,.6)));
      }
      else if(t==='speaker-mount'){
        const opacity=Number(getComputedStyle(n).opacity);
        n.style.setProperty('opacity','1','important');
        [...n.children].forEach((bolt,i)=>add(bolt,'Динамики','Винт корзины '+(i+1),small(bolt,.12),{opacity}));
      }
      else if(t==='cones'){
        const opacity=Number(getComputedStyle(n).opacity);
        n.style.setProperty('opacity','1','important');
        [...n.children].forEach((driver,i)=>add(driver,'Динамики',(n.classList.contains('hp-speakers')?'Диффузор ':'Колпачок ')+(i+1),small(driver,.06),{opacity}));
      } else add(n,'Кабинет',t==='weave'&&b.dataset.fabric==='steel'?'Перфорированная сталь':label(t));
   }
 }
 // Mirror CSS drop-shadow in local microphone coordinates and leave the
 // source out of the last merge. The PSD then has a complete independent
 // shadow under the barrel, the identification wrap and the connector.
 function projectShadow(head,key){
   const regs=[...getComputedStyle(head).filter.matchAll(/drop-shadow\((rgba?\([^)]+\)) ([-.0-9]+)px ([-.0-9]+)px ([-.0-9]+)px\)/g)];
   if(regs.length!==2)throw Error('Missing shadow configuration on '+key);
   const id='head-cast-'+key;
   const node=document.createElementNS('http://www.w3.org/2000/svg','svg');
   node.style.cssText='position:absolute;width:0;height:0;pointer-events:none';
   let markup='<defs><filter id="'+id+'" x="-120%" y="-120%" width="340%" height="340%" color-interpolation-filters="sRGB">';
   regs.forEach(([,color,x,y,blur],i)=>{
     markup+='<feGaussianBlur in="'+(i?'ambient':'SourceAlpha')+'" stdDeviation="'+blur+'" />'+
       '<feOffset dx="'+x+'" dy="'+y+'" result="fall'+i+'"/>'+
       '<feFlood flood-color="'+color+'"/><feComposite in2="fall'+i+'" operator="in" result="cast'+i+'"/>';
     if(!i)markup+='<feMerge result="ambient"><feMergeNode in="cast0"/><feMergeNode in="SourceGraphic"/></feMerge>';
   });
   node.innerHTML=markup+'<feMerge><feMergeNode in="cast1"/><feMergeNode in="cast0"/></feMerge></filter></defs>';
   document.body.appendChild(node);
   head.dataset.neutral=getComputedStyle(head).filter.replace(/rgba?\([^)]+\)/g,'rgba(0,0,0,0)');
   head.style.setProperty('filter',head.dataset.neutral,'important');
   return 'url(#'+id+')';
 }
 function microphones(){
   for(const c of mat.querySelectorAll('.hp-cable')){
     const letter=c.dataset.lead||'';
     if(c.matches('.hp-lead')){
       const group='Кабель '+letter;
       for(const piece of c.children){
         const name=piece.dataset.layer==='sheath'?'Резиновая оболочка':'Падающая тень';
         add(piece,group,name,mat.querySelector('.hp-combo[data-model=mark-iii],[data-baffle=satch-60],[data-baffle=satch-green],[data-baffle=hiwatt-cab],[data-baffle=mesa-cab],[data-baffle=jazz-combo]')?null:small(piece,.14));
       }
     }else add(c,'Микрофоны','Кабель '+letter);
   }
   for(const mic of mat.querySelectorAll('.hp-rig,.hp-add')){
     const letter=mic.dataset.mic;
     if(!mic.querySelector('canvas.hp-connector[data-layer=connector]')){
       add(mic,'Микрофоны',(mic.matches('.hp-add')?'Выбор ':'Микрофон ')+letter);
       continue;
     }
     const group='Микрофон '+letter;
     const head=mic.querySelector('.hp-mic-head');
     const items=[...head.children].filter(c=>c.dataset.layer!=='axis');
     const clip=mat.querySelector('.hp-combo[data-model=mark-iii],[data-baffle=satch-60],[data-baffle=satch-green],[data-baffle=hiwatt-cab],[data-baffle=mesa-cab],[data-baffle=jazz-combo]')?null:small(head,.73);
     const exposure=mic.closest('.hp-combo[data-model=super-sonic],[data-baffle=satch-60],[data-baffle=satch-green],[data-baffle=hiwatt-cab],[data-baffle=mesa-cab],[data-baffle=jazz-combo]')?getComputedStyle(head).filter:undefined;
     const filter=projectShadow(head,letter);
     const register=!!mic.closest('[data-baffle=satch-60],[data-baffle=satch-green],[data-baffle=hiwatt-cab],[data-baffle=mesa-cab],[data-baffle=jazz-combo]');
     parts.push({el:head,items,group,clip,name:'Падающая тень',head,filter,exposure,register});
     const title={connector:'Штекер XLR',collar:'Маркировка '+letter,microphone:mic.dataset.capsule};
     for(const c of items)add(c,group,title[c.dataset.layer]||label(c.dataset.layer),clip);
   }
 }
 function tweed(shadow){
   const device=shadow.querySelector('.device');
   const sorted=[...device.children].sort((a,b)=>(parseInt(getComputedStyle(a).zIndex)||0)-(parseInt(getComputedStyle(b).zIndex)||0));
   for(const n of sorted){
     if(n.matches('.enclosure')){
       const pieces=[...n.querySelectorAll('.shell > g[data-layer]')];
       if(pieces.length>1)parts.push({el:pieces[0],items:pieces,group:'Шасси',name:'',partition:pieces.length});
       for(const region of n.querySelectorAll('.shell > [data-layer]'))add(region,'Шасси',label(region.dataset.layer));
     }else if(n.matches('svg.print')){
       const divisions=[...n.children].filter(c=>c.matches('.scale,path'));
       const captions=[...n.children].filter(c=>!divisions.includes(c));
       if(divisions.length)multiple(divisions,'Печать','Риски и шкалы');
       captions.forEach(c=>add(c,'Печать',c.textContent.trim()||'Обозначение',small(c,.2)));
     }else if(n.matches('button')){
       control(n,'Управление');
     }else{
       add(n,'Детали',label(n.dataset.layer||({'rail-plate':'Поле фейдеров','pedal-logo':'Шильдик',display:'Дисплей'}[n.classList[0]]||n.className)));
     }
   }
 }
 function multiple(entries,group,name){
   if(!entries.length)return;
   parts.push({el:entries[0],items:entries,group,name});
   entries.forEach(el=>nodes.add(el));
 }
 const shadow=mat.querySelector('.tw-hardware')?.shadowRoot;
 const audio=mat.querySelector('.audio-chassis');
 if(shadow) tweed(shadow);
 else if(audio){
   for(const e of [...audio.children]){
     const layer=e.dataset.layer;
     if(e.matches('.audio-dial')){
       const scale=e.cloneNode(false);
       e.replaceWith(scale);
       scale.after(e);
       e.classList.add('separate-dial');
       add(e,'Педаль','Ручка');
       add(scale,'Педаль','Шкала');
     }else add(e,'Педаль',layer?label(layer):'Значение');
   }
 }else{
   const speaker=mat.querySelector('[data-baffle]');
   const body=mat.querySelector('[data-hardware-id]');
   if(speaker)baffle(speaker);
   if(body)head(body);
   if(speaker)microphones();
 }
 const sources=Array.from(nodes).map(n=>({n,opacity:n.style.getPropertyValue('opacity'),priority:n.style.getPropertyPriority('opacity')}));
 let live=[],last;
 const off=n=>n.style.setProperty('opacity','0','important');
 const enable=n=>{
   const original=sources.find(record=>record.n===n);
   if(original.opacity)n.style.setProperty('opacity',original.opacity,original.priority);
   else n.style.removeProperty('opacity');
 };
 function toggle(index,mode){
   live.forEach(off);
   if(last?.sheet)last.parent.removeAttribute('data-sheet');
   if(last?.head)last.head.style.setProperty('filter',last.head.dataset.neutral,'important');
   if(last?.zones)for(const z of last.zones)z.style.removeProperty('display');
   const r=parts[index];last=r;
   live=[];
   if(!r)return;
   if(r.sheet && mode!=='lit')r.parent.dataset.sheet=r.sheet;
   if(r.head){
     const effect=mode==='contact'?r.exposure:(mode==='alpha'||mode==='fittings')?r.head.dataset.neutral:r.filter;
     r.head.style.setProperty('filter',effect,'important');
   }
   if(r.zones){
     for(const z of r.zones)if(z!==r.zone)z.style.setProperty('display','none','important');
   }
   if(r.parent)live.push(r.parent);
   live.push(...(mode==='fittings'?r.items.slice(1):r.items||[r.el]));
   for(const n of live)enable(n);
 }
 sources.forEach(src=>off(src.n));
 window.exportLayer=toggle;
 return parts.map(({group,name,clip,partition,opacity,exposure,register,blendMode})=>({group,name,clip,partition,opacity,register,blendMode,cast:!!exposure}));
}
module.exports={prepareLayers};
