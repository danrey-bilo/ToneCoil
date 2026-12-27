// node hardware/renderer/check-v3m-print.cjs out/Carvin-V3M/Carvin-V3M.html ../QA/CvPrint1
// Body and index passes exclude the shadow. Coordinates on each side are
// local to its 1600 x 764 face. All reported distances are in those units.
const fs=require('node:fs');
const path=require('node:path');
const {pathToFileURL}=require('node:url');
const {createHash}=require('node:crypto');
const assert=require('node:assert/strict');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const profiles=require('./finishes.json');
const controls=require('../controls.json');
const root=path.resolve(__dirname,'../..');
const source=path.resolve(process.argv[2]||path.join(root,'out/Carvin-V3M/Carvin-V3M.html'));
const out=path.resolve(process.argv[3]);
const scale=4,top=400,width=1600*scale,height=320*scale;
const round=x=>+x.toFixed(3);
const digest=bytes=>createHash('sha256').update(bytes).digest('hex');
const report={file:source,sha256:digest(fs.readFileSync(source)),scale,assets:{},errors:[],warnings:[]};
const check=(condition,message)=>{if(!condition)report.errors.push(message);};
const closest=items=>items.reduce((a,b)=>a.gap<=b.gap?a:b);

// As in check-peavey-print, use the lower envelope of parabolas for
// squared Euclidean distance. Transform the fixed ink instead of the
// moving part so a short lever can find lettering outside its atlas tile.
// Retain the nearest ink pixel for diagnostics and subpixel projection.
function nearestInk(ink){
  const field=new Int32Array(ink.length);
  for(let y=0;y<height;y++){
    const row=y*width;
    let left=-2*width,right=3*width;
    for(let x=0;x<width;x++){
      if(ink[row+x])left=x;
      field[row+x]=left;
    }
    for(let x=width-1;x>=0;x--){
      if(ink[row+x])right=x;
      if(right-x<x-field[row+x])field[row+x]=right;
    }
  }
  const horizontal=Int16Array.from(field);
  const z=new Float64Array(height+1),v=new Int32Array(height);
  const f=new Float64Array(height),px=new Int32Array(height);
  for(let x=0;x<width;x++){
    let k=0;
    v[0]=0;z[0]=-Infinity;z[1]=Infinity;
    for(let y=0;y<height;y++){
      px[y]=field[y*width+x];
      f[y]=(x-px[y])**2+y*y;
      if(!y)continue;
      let cut=(f[y]-f[v[k]])/(2*(y-v[k]));
      while(cut<=z[k]){
        --k;cut=(f[y]-f[v[k]])/(2*(y-v[k]));
      }
      v[++k]=y;z[k]=cut;z[k+1]=Infinity;
    }
    k=0;
    for(let y=0;y<height;y++){
      while(z[k+1]<y)k++;
      field[y*width+x]=v[k]*width+px[v[k]];
    }
  }
  return {field,horizontal};
}

// Read the actual browser geometry without using the drawing as a test
// oracle. Rotated bounding boxes do not give the unrotated canvas span.
function geometry(host){
  const box=host.getBoundingClientRect();
  const rect=e=>{
    const b=e.getBoundingClientRect();
    return {x:b.x-box.x+b.width/2,y:b.y-box.y+b.height/2,w:b.width,h:b.height};
  };
  const items=[...host.querySelectorAll('.hp-control')].map(e=>{
    const part=e.querySelector('.hp-part,img[data-layer=grip]');
    const dial=e.querySelector('.hp-dial');
    const bezel=e.querySelector('.hp-toggle,.hp-push-shell,span.hp-slide');
    const id=part.dataset.part||'v3-slide';
    const key=e.dataset.parameter||'@power';
    const role=e.classList.contains('hp-select')?' select':e.classList.contains('hp-override')?' override':'';
    const spec={id,key:key.replace('_CarvinV3M','')+role,reference:(dial?'dial ':'switch ')+key+role,
      ...rect(part),w:parseFloat(getComputedStyle(part).width),h:parseFloat(getComputedStyle(part).height),
      offset:Number(dial?.dataset.lightOffset||0),datum:Number(dial?.dataset.datum||0),base:rect(e)};
    if(bezel)spec.bezel=rect(bezel);
    if(id==='v3-slide'){
      const style=getComputedStyle(bezel);
      spec.travel=parseFloat(style.getPropertyValue('--hp-throw'))*spec.bezel.h/100;
      spec.pose=Number(style.getPropertyValue('--hp-slide'));
      spec.clipped=style.overflow==='hidden';
    }
    return spec;
  });
  const fixtures=[...host.querySelectorAll('[data-layer=fasteners] > *')].map((e,i)=>{
    const id={sockets:'v3-socket',din:'din5',iec:'mains',screws:'pv-screw'}[e.dataset.layer];
    const columns={'v3-socket':3,'pv-screw':2}[id];
    if(!columns)return {id,key:id+' '+i,...rect(e),frame:0};
    // Measure the clipped viewport, not the bounds of the underlying
    // 3x3 socket or 2x2 screw image. Each fitting may use a different cell.
    const image=e.querySelector('image'),v=e.viewBox?.baseVal;
    const atlas=window.proofAssets['/factory/hardware/parts/'+id+'.webp'];
    if(!v||v.width!==1||v.height!==1||![v.x,v.y].every(n=>Number.isInteger(n)&&n>=0&&n<columns)||
       getComputedStyle(e).overflow!=='hidden'||!atlas||image?.getAttribute('href')!==atlas||
       image.width.baseVal.value!==columns||image.height.baseVal.value!==columns)
      throw new Error('Invalid atlas or viewport for '+id+' '+i);
    const m=e.getScreenCTM();
    const p=new DOMPoint(v.x+v.width/2,v.y+v.height/2).matrixTransform(m);
    return {id,key:id+' '+i,x:p.x-box.x,y:p.y-box.y,w:v.width*m.a,h:v.height*m.d,frame:v.x+columns*v.y};
  });
  const lights=[...host.querySelectorAll('.hp-lamps > *')].map(rect);
  const drawing=host.querySelector('.hp-face');
  const scaleNodes=[...drawing.querySelectorAll('[data-scale=fixed]')];
  const scales=scaleNodes.map(g=>{
    const m=g.getScreenCTM();
    return {x:m.e-box.x,y:m.f-box.y,digits:[...g.querySelectorAll('text')].map(t=>({
      value:Number(t.textContent),x:+t.getAttribute('x'),y:+t.getAttribute('y')-.338*t.getAttribute('font-size')
    }))};
  });
  // Different groups separate nearly touching lettering. This allows two
  // distinct glyphs to be checked even when their bounding boxes overlap.
  const groups=[];
  const labels=[...drawing.querySelectorAll('[data-layer=scales] text,[data-layer=print] text,[data-layer=rules] path,[data-layer=marks] > svg')].map((e,i)=>{
    const type=e.closest('[data-layer]').dataset.layer;
    const {x,y,w,h}=rect(e);
    const area={l:Math.floor(x-w/2)-3,t:Math.floor(y-h/2)-3,r:Math.ceil(x+w/2)+3,b:Math.ceil(y+h/2)+3};
    let group=groups.findIndex(set=>set.every(b=>area.l>=b.r||area.r<=b.l||area.t>=b.b||area.b<=b.t));
    if(group<0){groups.push([]);group=groups.length-1;}
    groups[group].push(area);e.dataset.qaGroup=group;
    const dial=scaleNodes.indexOf(e.closest('[data-scale=fixed]'));
    return {i:i+1,type,dial,label:e.textContent.trim()||type+' '+i,x,y,area,group};
  });
  return {box:box.toJSON(),items,fixtures,lights,scales,labels,groups:groups.length};
}

function checkLayout(side,g){
  const rear=side==='rear',dials=g.items.filter(m=>m.id==='bar');
  assert.deepEqual(g.items.map(m=>m.reference).sort(),[...controls['v3m/'+side]].sort());
  assert.equal(g.items.length,rear?5:29);
  assert.equal(g.scales.length,rear?1:20);
  assert.equal(g.items.filter(m=>m.id==='v3-toggle').length,rear?0:8);
  assert.equal(g.labels.filter(t=>t.type==='print').length,rear?48:38);
  assert.equal(g.fixtures.length,rear?10:1);
  assert.equal(g.fixtures.filter(f=>f.id==='v3-socket').length,rear?6:1);
  assert.equal(g.fixtures.filter(f=>f.id==='pv-screw').length,rear?2:0);
  assert.equal(g.lights.length,rear?0:4);
  assert.equal(g.box.width,1600);assert.equal(g.box.height,764);
  for(const [i,dial] of dials.entries()){
    const s=g.scales[i],datum=rear?90:0;
    assert.equal(dial.datum,datum);
    assert(Math.hypot(s.x-dial.x,s.y-dial.y)<.06,'Offset scale '+dial.key);
    assert(Math.abs(dial.w-dial.h)<.05,'Elliptical dial '+dial.key);
    assert.deepEqual(s.digits.map(p=>p.value),rear?[0,10]:Array.from({length:11},(_,i)=>i));
    for(const [j,d] of s.digits.entries()){
      const target=datum-140+28*d.value;
      d.angle=round((Math.atan2(d.x,-d.y)*180/Math.PI+540-datum)%360-180+datum);
      assert(Math.abs(d.angle-target)<.005,'Wrong marking '+dial.key);
      if(j)assert(Math.abs(d.angle-s.digits[j-1].angle-(rear?280:28))<.005,'Scale step '+dial.key);
    }
  }
  if(rear){
    const slide=g.items.find(m=>m.id==='v3-slide');
    for(const [i,name] of ['50W','22W','7W'].entries()){
      const label=g.labels.find(t=>t.label===name);
      assert(Math.abs(slide.base.y+(i-1)*slide.travel/2-(label.y))<1.6,'Misaligned stop '+name);
    }
  }
}

// The front and rear knobs must follow the actual 0..10 parameter range
// and the rendered shaft, including the rear seam at +180 degrees.
async function checkTurns(host,side){
  const poses=await host.evaluate(async node=>{
    const buttons=[...node.querySelectorAll('.hp-control[role=slider]')];
    const turns=[];
    for(let i=0;i<=20;i++){
      for(const button of buttons)button.dispatchEvent(new KeyboardEvent('keydown',{
        key:i===0?'Home':i===20?'End':'PageUp',bubbles:true,cancelable:true
      }));
      await new Promise(requestAnimationFrame);
      turns.push(buttons.map(b=>{
        const part=b.querySelector('.hp-part'),canvas=part.querySelector('canvas'),v=+b.getAttribute('aria-valuenow');
        return {key:b.dataset.parameter,value:v,angle:parseFloat(part.style.transform.slice(7)),pose:+canvas.dataset.pose};
      }));
    }
    return turns;
  });
  for(const [i,step] of poses.entries())for(const p of step){
    const angle=(side==='rear'?90:0)-140+i*14;
    check(p.value===i/2&&Math.abs(p.angle-angle)<.002&&Math.abs((p.pose-.5)*360-angle)<.002,
      'Shaft angle '+p.key+' at '+i/2+' '+JSON.stringify(p));
  }
  return poses;
}

async function checkStops(host,g){
  const stops=await host.evaluate(async node=>{
    const data=[];
    for(const button of node.querySelectorAll('button[data-layer=switch]')){
      const positions=[];
      // The grip image is offset inside its carrier to retain the lower
      // bevel. Track the carrier here and use the actual image for ink.
      const guide=button.querySelector('span.hp-slide');
      const part=guide?guide.querySelector('[data-layer=keycap]'):button.querySelector('canvas');
      const multi=button.dataset.parameter?.startsWith('MultiSwitch')||!!guide;
      const push=button.classList.contains('hp-push');
      const keys=multi?['Home','ArrowDown','End','ArrowUp','Home']:['Home','End','Home'];
      if(push)keys.push(' ','release');
      for(const key of keys){
        const release=key==='release';
        button.dispatchEvent(new KeyboardEvent(release?'keyup':'keydown',{key:release?' ':key,bubbles:true,cancelable:true}));
        if(release)await new Promise(r=>setTimeout(r,12));
        await new Promise(requestAnimationFrame);
        const b=part.getBoundingClientRect(),h=node.getBoundingClientRect();
        const pose=guide?+guide.style.getPropertyValue('--hp-slide'):+part.dataset.pose;
        positions.push({key,pose,caption:button.getAttribute('aria-label'),x:b.x+b.width/2-h.x,y:b.y+b.height/2-h.y});
      }
      data.push(positions);
    }
    return data;
  });
  for(const [i,m] of g.items.filter(m=>m.id!=='bar').entries()){
    const slide=m.id==='v3-slide',multi=m.key.startsWith('MultiSwitch')||slide;
    const poses=multi?[1,.5,0,.5,1]:m.id==='key-ivory'?[.75,0,.75,1,.75]:[1,0,1];
    assert.deepEqual(stops[i].map(p=>p.pose),poses,m.key+' detents');
    for(const p of stops[i]){
      const y=m.base.y+(slide?(.5-p.pose)*m.travel:0);
      check(Math.hypot(m.base.x-p.x,y-p.y)<.06,m.key+' pivot drift '+JSON.stringify(p));
    }
  }
  return stops;
}

async function inkMask(page,g,side){
  const mask=new Uint16Array(width*height);
  const style=await page.addStyleTag({content:'.hp-body{background:black!important}.hp-face{filter:none!important}'+
    '.hp-body > :not(.hp-face),.hp-face > :not([data-layer=scales],[data-layer=print],[data-layer=rules],[data-layer=marks]){visibility:hidden!important}'+
    '.hp-face [data-layer]{opacity:1!important}.hp-face text,.hp-face [data-layer=marks]{fill:white!important}'+
    '.hp-face [data-layer=rules] path{stroke:white!important}.hp-face [data-layer=rules] path:not([fill=none]){fill:white!important}'});
  const bounds={x:g.box.x,y:g.box.y+top,width:1600,height:height/scale};
  const dots=new Map();
  for(let group=0;group<g.groups;group++){
    const hide=await page.addStyleTag({content:'[data-qa-group]:not([data-qa-group="'+group+'"]){visibility:hidden!important}'});
    const png=await page.screenshot({clip:bounds});
    await hide.evaluate(e=>e.remove());
    const raster=await sharp(png).greyscale().raw().toBuffer();
    assert.equal(raster.length,mask.length);
    for(const obj of g.labels.filter(l=>l.group===group)){
      const {l,t,r,b}=obj.area,edges=[];
      let x0=width,x1=0,y0=height,y1=0;
      assert(l>0&&r<1600&&t>top&&b<top+height/scale);
      for(let y=(t-top)*scale;y<(b-top)*scale;y++)for(let x=l*scale;x<r*scale;x++){
        const i=y*width+x;
        if(raster[i]<128)continue;
        const other=g.labels[mask[i]-1];
        if(other&&!(obj.type==='rules'&&other.type==='rules'))check(false,'Overlapping ink '+obj.label+' / '+other.label+' at '+x/scale+','+(top+y/scale));
        mask[i]=obj.i;
        x0=Math.min(x0,x);y0=Math.min(y0,y);x1=Math.max(x1,x);y1=Math.max(y1,y);
        if(raster[i-1]<128||raster[i+1]<128||raster[i-width]<128||raster[i+width]<128)edges.push(x,y);
      }
      assert(edges.length>8,'Empty print '+obj.label);
      obj.bounds={x0,x1,y0,y1};dots.set(obj.i,edges);
    }
  }
  await style.evaluate(e=>e.remove());
  const raster=Buffer.from(mask.map(a=>a?255:0));
  await sharp(raster,{raw:{width,height,channels:1}}).png().toFile(path.join(out,side+'-ink.png'));
  const pairs=[];
  for(const a of g.labels)for(const b of g.labels){
    if(b.i<=a.i||!['scales','print'].includes(a.type)&&!['scales','print'].includes(b.type))continue;
    const u=a.bounds,v=b.bounds;
    const dx=Math.max(u.x0-v.x1,v.x0-u.x1)-1,dy=Math.max(u.y0-v.y1,v.y0-u.y1)-1;
    if(Math.max(dx,dy)>12*scale)continue;
    let d=Infinity,at;
    const p=dots.get(a.i),q=dots.get(b.i);
    for(let i=0;i<p.length;i+=2)for(let j=0;j<q.length;j+=2){
      const n=(p[i]-q[j])**2+(p[i+1]-q[j+1])**2;
      if(n<d){d=n;at=[(p[i]+.5)/scale,top+(p[i+1]+.5)/scale];}
    }
    const gap=round((Math.sqrt(d)-1)/scale);
    const pair={a:a.label,b:b.label,at,gap};
    pairs.push(pair);
    const em=Math.min(u.y1-u.y0+1,v.y1-v.y0+1);
    const text=[a.type,b.type].every(v=>v==='scales'||v==='print');
    const adjacent=a.dial>=0&&b.dial>=0&&a.dial!==b.dial;
    if(gap<1||text&&(dy<-.22*em&&dx<(adjacent?.52:.16)*em||dx<-.18*em&&dy<.06*em))
      check(false,'Close lettering '+JSON.stringify(pair));
    else if(gap<2)report.warnings.push(pair);
  }
  return {mask,...nearestInk(mask),labels:g.labels,pairs:pairs.sort((a,b)=>a.gap-b.gap)};
}

// A 50% coverage threshold is shared with the Peavey check. Keep every
// boundary pixel and interior samples so fully covered ink is also seen.
function samples(w,h,opaque){
  const points=[];
  let left=w,right=0,upper=h,lower=0,sum=0,n=0;
  for(let y=0;y<h;y++)for(let x=0;x<w;x++){
    if(!opaque(x,y))continue;
    left=Math.min(x,left);right=Math.max(x,right);upper=Math.min(y,upper);lower=Math.max(y,lower);sum+=y;n++;
    if(!x||!y||x===w-1||y===h-1||!(x%4||y%4)||!opaque(x-1,y)||!opaque(x+1,y)||!opaque(x,y-1)||!opaque(x,y+1))
      points.push((x+.5)/w-.5,(y+.5)/h-.5);
  }
  assert(n>0,'Missing body');
  return {points,w,h,left,right,upper,lower,centroid:round(sum/n)};
}

// Validate the embedded atlas against the local production copy, and
// the production alpha against the two saved passes used to compose it.
async function atlas(id,html){
  const {side:s,columns:n=8,tweed,shadow}=profiles[id];
  const file=path.join(root,tweed?'collections/tweed-custom/art/hardware':'hardware/art/parts',id+'.webp');
  const bytes=fs.readFileSync(file);
  assert(html.includes('data:image/webp;base64,'+bytes.toString('base64')),'Stale embedded asset '+id);
  async function alpha(file){
    const {info,data}=await sharp(file).ensureAlpha().extractChannel('alpha').raw().toBuffer({resolveWithObject:true});
    assert.equal(info.width,s*n);assert.equal(info.height,s*n);return data;
  }
  const pass=name=>alpha(path.join(root,'out/hardware/passes',id,name+'.webp'));
  const body=await pass('body'),shade=await pass('shadow'),actual=await alpha(bytes);
  const index=id==='bar'?await pass('index'):null;
  let maxError=0;
  for(let i=0;i<body.length;i++){
    const expected=body[i]+Math.min(255,shade[i]*shadow)*(1-body[i]/255);
    maxError=Math.max(maxError,Math.abs(actual[i]-expected));
  }
  const frames=[];
  for(let f=0;f<n*n;f++){
    const pos=(x,y)=>(Math.floor(f/n)*s+y)*s*n+(f%n)*s+x;
    const shape=samples(s,s,(x,y)=>body[pos(x,y)]>=128);
    assert(shape.left&&shape.upper&&shape.right<s-1&&shape.lower<s-1,'Cropped body '+id+' '+f);
    if(index){
      shape.index=samples(s,s,(x,y)=>index[pos(x,y)]>=128);
      const marker=shape.index;
      let sx=0,sy=0,count=0;
      for(let y=marker.upper;y<marker.upper+8;y++)for(let x=0;x<s;x++){
        if(index[pos(x,y)]<128)continue;
        sx+=x+.5-s/2;sy+=s/2-y-.5;count++;
      }
      shape.tipAngle=round(Math.atan2(sx,sy)*180/Math.PI);
      check(count>0&&Math.abs(shape.tipAngle)<14,'Pointer left its graduation sector '+f);
    }
    frames.push(shape);
  }
  report.assets[id]={sha256:digest(bytes),alphaError:round(maxError),frames:frames.map(({points,index,...rest})=>rest)};
  check(maxError<=3,id+' pass/atlas alpha difference '+round(maxError));
  return frames;
}

function clearance(ink,part,shape,angle=0){
  const c=Math.cos(angle*Math.PI/180),s=Math.sin(angle*Math.PI/180);
  const pts=shape.points;
  let d=Infinity,nearest,at,limit=Infinity;
  for(let i=0;i<pts.length;i+=2){
    const px=pts[i]*part.w,py=pts[i+1]*part.h;
    const x=(part.x+px*c-py*s)*scale,y=(part.y-top+px*s+py*c)*scale;
    const col=Math.floor(x),row=Math.floor(y),j=ink.field[row*width+col];
    let dist=(x-(j%width+.5))**2+(y-(Math.floor(j/width)+.5))**2;
    // At a fractional position the nearest pixel can change. Only points
    // within two half-diagonals of the best distance need an exact search.
    if(dist>limit)continue;
    let found=j;
    const radius=Math.sqrt(Math.min(d,dist));
    const neighbour=col+(x<col+.5?-1:1);
    for(let r=Math.ceil(y-.5-radius);r<=y-.5+radius;r++){
      const vertical=(r+.5-y)**2;
      const x0=ink.horizontal[r*width+col],x1=ink.horizontal[r*width+neighbour];
      const xx=Math.abs(x0+.5-x)<Math.abs(x1+.5-x)?x0:x1;
      const exact=vertical+(xx+.5-x)**2;
      if(exact<dist){dist=exact;found=r*width+xx;}
    }
    if(dist<d){
      d=dist;nearest=found;at=[round(x/scale),round(top+y/scale)];
      limit=(Math.sqrt(d)+Math.SQRT2)**2;
    }
  }
  const target=ink.labels[ink.mask[nearest]-1];
  assert(target,'Missing nearest ink '+part.key);
  // Subtract both pixel circumradii. This is intentionally more cautious
  // than the centre-to-centre measurement, especially for diagonal edges.
  const centres=Math.sqrt(d)/scale;
  const gap=centres-.5*Math.hypot(part.w/shape.w,part.h/shape.h)-Math.SQRT1_2/scale;
  return {gap:round(gap),centres:round(centres),at,ink:target.label,inkId:target.i,
    inkPoint:[(nearest%width+.5)/scale,top+(Math.floor(nearest/width)+.5)/scale]};
}

function scan(ink,part,frames){
  const {id,key}=part,scans=[];
  if(id==='bar'){
    const from=part.datum-140,to=part.datum+140;
    const angles=new Set(Array.from({length:281},(_,i)=>from+i));
    // Include the exact cell boundaries as well as both neighbours of
    // every division and the rear light wrap at 180 - lightOffset.
    for(let i=0;i<80;i++){
      const a=i*360/64-180-part.offset;
      if(a>=from&&a<=to)angles.add(a);
    }
    for(const angle of [...angles].sort((a,b)=>a-b)){
      const u=(angle+180+part.offset)*64/360;
      const pair=[...new Set([Math.floor(u)%64,Math.ceil(u)%64])];
      const body=closest(pair.map(frame=>({frame,...clearance(ink,part,frames[frame],angle)})));
      const tip=closest(pair.map(frame=>({frame,...clearance(ink,part,frames[frame].index,angle)})));
      scans.push({angle:round(angle),...body,tip});
    }
  }else if(id==='v3-slide'){
    for(let i=0;i<=64;i++){
      const pose=i/64;
      const moved={...part,y:part.y+(part.pose-pose)*part.travel};
      const shape=frames[0],guide=part.bezel;
      const bottom=moved.y+((shape.lower+1)/shape.h-.5)*moved.h;
      const upper=moved.y+(shape.upper/shape.h-.5)*moved.h;
      const outside=round(Math.max(0,guide.y-guide.h/2-upper,bottom-guide.y-guide.h/2));
      if(outside)report.warnings.push({key,pose,outside,clipped:part.clipped});
      // Retain the full, uncut solid for the more conservative ink gap.
      scans.push({pose,outside,...clearance(ink,moved,shape)});
    }
  }else{
    for(const frame of part.frame==null?frames.keys():[part.frame])
      scans.push({frame,...clearance(ink,part,frames[frame])});
  }
  const nearest=closest(scans);
  const result={id,key,nearest,scans};
  if(id==='bar')result.marker=closest(scans.map(s=>({angle:s.angle,...s.tip})));
  if(part.bezel){
    const shell=part.bezel;
    // Include the outer corners for a conservative bound on rounded rims.
    const shape=samples(Math.ceil(shell.w*scale),Math.ceil(shell.h*scale),()=>true);
    result.rim=clearance(ink,shell,shape);
  }
  for(const sample of [nearest,result.marker,result.rim].filter(Boolean)){
    if(sample.gap<1)check(false,'Insufficient clearance '+key+' '+JSON.stringify(sample));
    else if(sample.gap<2)report.warnings.push({key,...sample});
  }
  return result;
}

async function main(){
  fs.mkdirSync(out,{recursive:true});
  const assets={},html=fs.readFileSync(source,'utf8');
  for(const id of ['bar','v3-toggle','v3-power','key-ivory','v3-slide','v3-socket','din5','pv-screw','mains']){
    assets[id]=await atlas(id,html);
    console.log(id,assets[id].length,'frames, alpha error',report.assets[id].alphaError);
  }
  const browser=await chromium.launch({channel:process.env.TC_BROWSER??'chrome',headless:true,
    args:['--disable-background-networking']});
  try{
    const page=await browser.newPage({viewport:{width:1700,height:940},deviceScaleFactor:scale,reducedMotion:'reduce'});
    page.setDefaultTimeout(15000);
    page.on('pageerror',err=>report.errors.push(err.message));
    await page.route(/^https?:/,r=>r.abort());
    await page.goto(pathToFileURL(source).href);
    await page.addStyleTag({content:'.proof-stage .equipment-body[data-hardware-id=v3m]{width:1600px!important}'});
    for(const side of ['front','rear']){
      if(side==='rear')await page.keyboard.press('r');
      const host=page.locator('.proof-stage .hp-body[data-hardware-id=v3m][data-side='+side+']');
      await host.locator('.hp-control canvas[data-painted=true]').nth(side==='front'?28:3).waitFor();
      await page.evaluate(()=>document.fonts.ready);
      await page.waitForTimeout(300);
      const g=await host.evaluate(geometry);
      checkLayout(side,g);
      const ink=await inkMask(page,g,side);
      const turns=await checkTurns(host,side);
      const stops=await checkStops(host,g);
      if(side==='rear'){
        const slide=host.locator('button.hp-slide');
        for(const [key,name] of [['Home','50W'],['ArrowDown','22W'],['End','7W']]){
          await slide.evaluate((e,key)=>e.dispatchEvent(new KeyboardEvent('keydown',{key,bubbles:true,cancelable:true})),key);
          await page.waitForTimeout(100);
          await page.screenshot({clip:{x:g.box.x+746,y:g.box.y+550,width:154,height:145},
            path:path.join(out,'mode-'+name+'.png')});
        }
      }
      const rows=[...g.items,...g.fixtures].map(p=>scan(ink,p,assets[p.id]));
      for(const [i,lamp] of g.lights.entries()){
        const part={id:'lens',key:'lens '+i,...lamp};
        const lens=samples(72,72,(x,y)=>Math.hypot(x-35.5,y-35.5)<=36);
        rows.push(scan(ink,part,[lens]));
      }
      report[side]={geometry:g,turns,stops,pairs:ink.pairs,rows};
      fs.writeFileSync(path.join(out,side+'.json'),JSON.stringify(report[side],null,2));
      console.log(side,'closest print',ink.pairs.slice(0,5));
      for(const r of rows)console.log(r.key,r.nearest.gap,r.nearest.ink,'at',r.nearest.at,
        'angle / frame / pose',r.nearest.angle??r.nearest.frame??r.nearest.pose,
        r.rim?'rim '+r.rim.gap:r.marker?'marker '+r.marker.gap:'');
    }
    await page.close();
    // Keep an unmodified density-1 view for checking the thinnest rule.
    const normal=await browser.newPage({viewport:{width:1700,height:940},deviceScaleFactor:1});
    await normal.goto(pathToFileURL(source).href);
    await normal.addStyleTag({content:'.proof-stage .equipment-body[data-hardware-id=v3m]{width:1600px!important}'});
    await normal.keyboard.press('r');
    const rear=normal.locator('.hp-body[data-hardware-id=v3m][data-side=rear]');
    await rear.locator('canvas[data-painted=true]').nth(3).waitFor();
    await normal.evaluate(()=>document.fonts.ready);
    await normal.waitForTimeout(460);
    await rear.screenshot({path:path.join(out,'rear-1x.png')});
    check(report.sha256===digest(fs.readFileSync(source)),'HTML changed during scan');
  }finally{await browser.close();}
  console.log('Warnings',report.warnings);
  assert.deepEqual(report.errors,[]);
  console.log('Carvin V3M print and solid masks verified',report.sha256);
}
main().catch(e=>{console.error(e);process.exitCode=1;}).finally(()=>{
  const {front,rear,...summary}=report;
  for(const [side,data] of Object.entries({front,rear}))if(data)
    summary[side]={pairs:data.pairs.slice(0,10),rows:data.rows.map(({scans,...r})=>({...r,poses:scans.length}))};
  fs.writeFileSync(path.join(out,'clearance.json'),JSON.stringify(summary,null,2));
});
