// Registration masks in original drawing pixels. Metal, handle, fastening,
// rubber and connector pixels always sample the ungraded photograph. No copy
// of a moving part or its lettering is left beneath a separately animated lid.
const panels = {
  champ:'M320 770V612Q320 505 435 505H1320Q1440 505 1440 612V770Z',
  deluxe:'M155 744V513Q155 386 283 386H1620Q1747 386 1747 513V744Z',
  pro:'M98 670V493Q98 356 229 356H1940Q2070 356 2070 493V670Z',
  twin:'M86 677V472Q86 350 211 350H1960Q2086 350 2086 475V677Z'
};
const ring=(x,y,r)=>'M'+(x-r)+' '+y+'a'+r+' '+r+' 0 1 1 '+r*2+' 0a'+r+' '+r+' 0 1 1 -'+r*2+' 0Z';
const circles=(r,...pairs)=>pairs.map(([x,y])=>ring(x,y,r)).join('');
const box=(x,y,w,h)=>'M'+x+' '+y+'h'+w+'v'+h+'h-'+w+'Z';
const sockets=(w,x,y,h)=>box(0,y,x,h)+box(w-x,y,x,h);
const sea={
  fasteners:circles(36,[151,83],[872,83],[151,1449],[871,1449]),
  sockets:sockets(1024,79,430,197)
};
const masks={
  champ:{
    fasteners:circles(34,[150,286],[1623,287],[202,626],[1571,626]),
    handle:'M313 225H366V140H462V220Q898 47 1313 220V139H1410V220H1456V382H1410V459H1305V373Q897 261 464 373V460H364V384H313Z'
  },
  deluxe:{
    fasteners:circles(30,[221,295],[1685,295]),
    handle:'M516 200H550V130H640V193Q947 73 1259 193V130H1345V196H1380V313H1346V366H1259V308Q956 228 639 308V365H550V313H516Z'
  },
  pro:{
    fasteners:circles(31,[121,284],[2051,284]),
    handle:'M585 142H625V67H726V142Q1086 -1 1440 142V68H1543V142H1589V284H1543V337H1443V267Q1086 190 726 267V337H625V284H585Z'
  },
  twin:{
    fasteners:circles(25,[282,247],[474,247],[1697,247],[1893,247]),
    handle:'M730 155H757V98H842V149Q1085 95 1324 149V98H1403V155H1438V253H1403V307H1324V249Q1086 203 841 249V307H757V253H730Z'
  },
  chorus:sea, delay:sea, flanger:sea,
  opto:{sockets:sockets(1024,77,489,223),rubber:box(94,1063,835,407)},
  rack:{sockets:sockets(1484,53,112,720),fasteners:circles(26,[108,88],[1378,88],[108,967],[1378,967])},
  eq:{sockets:sockets(936,46,581,167),metal:box(79,50,778,484)}
};

export function mountCasting(parent,model,url) {
  const {w,h,id}=model;
  const fixed={...masks[id]};
  if (panels[id])fixed.metal=panels[id];
  const ns='http://www.w3.org/2000/svg';
  function svg(root,tag,attributes){
    const el=document.createElementNS(ns,tag);
    for(const [key,value] of Object.entries(attributes))el.setAttribute(key,value);
    root.append(el);
    return el;
  }
  const surface=svg(parent,'svg',{'aria-hidden':'true',viewBox:'0 0 '+w+' '+h,class:'shell'});
  const defs=svg(surface,'defs',{});
  const base=box(0,0,w,h)+Object.values(fixed).join('')+(id==='eq'?box(49,573,838,1020):'');
  svg(defs,'image',{id:'casting',width:w,height:h,preserveAspectRatio:'none',href:url});
  const slice=(name,path,paint=false)=>{
    const key='mask-'+name;
    const mask=svg(defs,'clipPath',{id:key});
    svg(mask,'path',{d:path,'clip-rule':'evenodd'});
    const part=svg(surface,'g',{'data-layer':name,'clip-path':'url(#'+key+')'});
    svg(part,'use',{href:'#casting',class:paint?'powder':'ungraded'});
  };
  slice('finish',base,true);
  for(const [key,d] of Object.entries(fixed))slice(key,d);
  if(id==='eq')svg(surface,'rect',{x:47,y:570,width:842,height:1031,rx:22,fill:'#291c14','data-layer':'hinge'});
  if(panels[id])svg(surface,'path',{d:panels[id],fill:'#160f0b',opacity:id==='twin'||id==='deluxe'?.33:.23,'data-layer':'reflection'});
}
