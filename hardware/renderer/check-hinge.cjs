// Sample the browser's real transform and optical layers, then exercise the
// native button with pointer, touch, keyboard and reduced motion. Static PNGs only.
// node hardware/renderer/check-hinge.cjs metal-zone out/MT-2/MT-2.html ../QA/MtHinge
'use strict';
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const {pathToFileURL}=require('node:url');
const [slug,html,dest]=process.argv.slice(2);
const target=path.resolve(html),dir=path.resolve(dest);
fs.mkdirSync(dir,{recursive:true});
sharp.concurrency(1);
const record=(key,data)=>fs.writeFileSync(path.join(dir,key+'.json'),JSON.stringify(data,null,2)+'\n');
async function prepare(browser,w,h,scale=1,touch=false){
 const p=await browser.newPage({viewport:{width:w,height:h},locale:'ru-RU',hasTouch:touch,deviceScaleFactor:scale});
 const errors=[];
 p.setDefaultTimeout(5800);
 p.on('pageerror',e=>errors.push(String(e)));
 p.on('requestfailed',q=>errors.push(q.url().slice(0,84)));
 await p.route(/^https?:/,r=>r.abort());
 await p.goto(pathToFileURL(target).href);
 const face=p.locator('.hp-body[data-hardware-id="'+slug+'"]'),pad=face.locator('.hp-pad');
 await face.locator('.hp-projection[data-hinged]').waitFor();
 await p.waitForFunction(()=>[...document.querySelectorAll('.hp-body canvas')].every(e=>e.dataset.painted==='true'));
 await p.evaluate(async()=>{
    await document.fonts.ready;
    await Promise.all([...document.querySelectorAll('.hp-body image')].map(img=>{
      const copy=new Image();
      copy.src=img.href.baseVal;
      return copy.decode();
    }));
    window.actions=[];
    window.addEventListener('studio-edit',e=>window.actions.push(e.detail.action));
 });
 await p.waitForTimeout(295);
 const frame=await face.boundingBox();
 const b=await pad.boundingBox(),x=b.x+b.width*.5,y=b.y+b.height*.65;
 const geometry=async()=>face.evaluate(body=>{
   const cover=body.querySelector('.hp-leaf'),plate=cover.querySelector('svg');
   const origin=body.getBoundingClientRect();
   const box=e=>{
     const b=e.getBoundingClientRect();
     return [(b.x-origin.x)*1080/origin.width,(b.y-origin.y)*1856/origin.height,
       b.width*1080/origin.width,b.height*1856/origin.height];
   };
   const frozen={};
   for(const kind of ['sockets','hinge','thumbscrew','case','glass']){
      const nodes=body.querySelectorAll('[data-layer='+kind+']');
      frozen[kind]=[...nodes].map(box);
   }
   frozen.button=box(body.querySelector('.hp-pad'));
   const measure=(x,y)=>{
      // A subpixel probe measures the projected corners. No new layout boxes.
      const pt=document.createElementNS('http://www.w3.org/2000/svg','rect');
      pt.setAttribute('fill','none');
      for(const [k,v] of Object.entries({x,y,width:.02,height:.02}))pt.setAttribute(k,String(v));
      plate.append(pt);
      const pos=box(pt);
      pt.remove();
      return pos.slice(0,2);
   };
   const get=k=>body.querySelector('[data-layer='+k+']');
   const alpha=k=>Number(getComputedStyle(get(k)).opacity);
   return {frozen,layout:[cover.offsetWidth,cover.offsetHeight,cover.offsetTop,cover.offsetLeft],
      matrix:getComputedStyle(cover).transform,glint:alpha('raking'),seat:alpha('seat'),
      shadow:alpha('screw-shadow'),guide:box(get('bushing')),apron:box(get('apron')),
      axis:measure(75,678),right:measure(1005,678),toe:measure(540,1710),bottom:measure(1000,1710),
      pad:measure(540,1650),brand:measure(540,1156),label:measure(540,900),crown:measure(540,598)};
 });
 const shot=async n=>p.screenshot({clip:frame,path:path.join(dir,n+'.png')});
 const finish=async()=>{assert.deepEqual(errors,[]);await p.close()};
 return {p,pad,face,x,y,geometry,finish,shot};
}

async function motion(browser){
 const {face,p,pad,x,y,geometry,finish,shot}=await prepare(browser,1460,1420,1.5);
 const base=await geometry();
 assert.equal(base.frozen.hinge.length,2);
 assert.equal(base.frozen.sockets.length,2);
 assert.equal(base.frozen.thumbscrew.length,1);
 assert.equal(base.matrix,'matrix(0.5, 0, 0, 0.5, 0, 0)');
 const saved=await shot('01-open');
 // Hold CSS time at reference positions independent of machine or monitor speed.
 const sweep=async down=>{
   const track=await pad.evaluate((element,on)=>{
     const assembly=element.closest('.hp-body').querySelector('.hp-projection');
     element.classList.toggle('depressed',on);
     const motions=assembly.getAnimations({subtree:true});
     window.stops=motions;
     return motions.map(a=>{
        a.pause();
        a.currentTime=0;
        return [a.effect.target.dataset.layer,a.transitionProperty,a.effect.getTiming().duration];
     });
   },down);
   assert(track.length>=6,JSON.stringify(track));
   assert(track.every(([,change])=>change==='transform'||change==='opacity'));
   assert(track.every(([, ,duration])=>duration===track[0][2]),JSON.stringify(track));
   const samples=[];
   for(let i=0;i<=24;i++){
      await p.evaluate(t=>{for(const a of window.stops)a.currentTime=a.effect.getTiming().duration*t},i/24);
      const row=await geometry();
      assert.deepEqual(row.frozen,base.frozen,'A fixed item moved');
      assert.deepEqual(row.layout,base.layout,'The pedal was resized');
      if(down && i===9)await shot('02-approach');
      if(down && i===16)await shot('03-contact');
      if(!down && i===7)await shot('05-return');
      const prev=samples.at(-1),sign=down?1:-1;
      if(prev){
        for(const key of ['pad','toe','label','brand','axis','right','crown','apron','guide'])
           assert((row[key][1]-prev[key][1])*sign>=-.012,key+' recoil '+i);
        assert((row.glint-prev.glint)*sign>=-.00001,'reflection reversed');
        assert((row.seat-prev.seat)*sign<=.00001,'stray contact shadow');
      }
      samples.push(row);
   }
   await p.evaluate(()=>{for(const a of window.stops)a.finish();delete window.stops});
   await p.waitForTimeout(92);
   return {track,samples};
 };
 const entering=await sweep(true);
 const down=await geometry(),stopped=await shot('04-stop');
 const leaving=await sweep(false);
 const up=await geometry(),back=await shot('06-rest');
 const rise=k=>down[k][1]-base[k][1];
 record('geometry',{base,down,up,entering,leaving});
 const strength=[];
 for(const [x,y,a,b] of [[152,637,305,118],[185,772,471,93],[357,834,574,154],[266,1367,467,202]]){
   const region=async image=>{
     const {width:w,height:h}=await sharp(image).metadata();
     const patch=await sharp(image).extract({left:Math.floor(w*x/1080),top:Math.floor(h*y/1856),
       width:Math.floor(w*a/1080),height:Math.floor(h*b/1856)}).png().toBuffer();
     return (await sharp(patch).stats()).sharpness;
   };
   const idle=await region(saved),pressed=await region(stopped),ratio=pressed/idle;
   assert(ratio>.8&&ratio<1.3,'focus at '+x+','+y+': '+ratio);
   strength.push({x,y,a,b,idle,pressed,ratio});
 }
 record('detail',strength);
 assert.deepEqual(base,up);
 assert.equal(await p.evaluate(()=>window.actions.length),0);
 assert(rise('crown')>0&&rise('crown')<2.8);
 assert(rise('axis')>3&&rise('axis')<5);
 assert(Math.abs(down.axis[0]-base.axis[0])<.045);
 assert(Math.abs(down.right[0]-base.right[0])<.045);
 assert(rise('toe')>12&&rise('toe')<18);
 assert(rise('axis')<rise('label')&&rise('label')<rise('brand')&&rise('brand')<rise('pad')&&rise('pad')<rise('toe'));
 assert(base.bottom[0]-down.bottom[0]>3.6 && base.bottom[0]-down.bottom[0]<5.7);
 assert(down.guide[1]-base.guide[1]>5&&down.guide[1]-base.guide[1]<10);
 assert(down.apron[1]-base.apron[1]<rise('toe')-3);
 assert(down.glint>.95&&base.glint<.1&&base.seat>.92&&down.seat<.65);
 assert(entering.track[0][2]>44&&entering.track[0][2]<92);
 assert(leaving.track[0][2]>entering.track[0][2]&&leaving.track[0][2]<190);
 const same=async(a,b,label)=>{
   const lhs=await sharp(a).raw().toBuffer(),rhs=await sharp(b).raw().toBuffer();
   let peak=0,n=0;
   for(let i=0;i<lhs.length;i++) if(lhs[i]!==rhs[i]){
     peak=Math.max(peak,Math.abs(lhs[i]-rhs[i]));
     n++;
   }
   console.log(label,n,'channels, peak',peak);
   assert(lhs.equals(rhs),'Pixels differ at '+label);
 };
 await same(saved,back,'stop after return');
 const pieces={left:[21,628,41,194],right:[1018,628,41,194],crown:[104,39,862,517],cap:[450,1766,180,76]};
 const {width:w,height:h}=await sharp(saved).metadata();
 for(const [part,[u,v,a,b]]of Object.entries(pieces)){
   const box={left:Math.round(w*u/1080),top:Math.round(h*v/1856),width:Math.floor(w*a/1080),height:Math.floor(h*b/1856)};
   const region=buf=>sharp(buf).extract(box).png().toBuffer();
   await same(await region(saved),await region(stopped),part);
 }
 console.log(slug,'registered',rise('axis'),rise('toe'),entering.track,leaving.track[0][2]);
 await p.mouse.move(x,y);await p.mouse.down();await p.waitForTimeout(197);
 const actual=await geometry();
 assert.deepEqual(actual,down);
 await p.mouse.up();await p.waitForTimeout(272);
 assert.deepEqual(await geometry(),base);
 await finish();
}

async function input(browser,w,h,touch=false,reduced=false){
 const env=await prepare(browser,w,h,1,touch);
 const {p,pad,x,y,geometry,finish}=env;
 await p.emulateMedia({reducedMotion:reduced?'reduce':'no-preference'});
 const base=await geometry(),state=await pad.getAttribute('aria-pressed');
 const events=[];
 const check=async(n,key)=>{
    await p.waitForTimeout(273);
    assert.deepEqual(await geometry(),base,key);
    assert.deepEqual(await p.evaluate(()=>window.actions),Array(n).fill('bypass'),key);
    assert.equal(await pad.getAttribute('aria-pressed'),String((state==='true')!==(n%2===1)),key);
    assert.equal(await p.evaluate(()=>document.querySelector('.hp-projection').getAnimations({subtree:true}).length),0);
    events.push([key,n]);
 };
 if(touch){
    const cdp=await p.context().newCDPSession(p);
    const tap=type=>cdp.send('Input.dispatchTouchEvent',{type,touchPoints:type==='touchStart'?[{x,y,id:0}]:[]});
    await tap('touchStart');await p.waitForTimeout(124);
    assert.notEqual((await geometry()).matrix,base.matrix);
    await tap('touchCancel');await check(0,'touch cancel');
    await p.touchscreen.tap(x,y);await check(1,'first tap');
    await p.touchscreen.tap(x,y);await check(2,'second tap');
 }else{
    await p.mouse.move(x,y);await p.mouse.down();await p.waitForTimeout(reduced?17:150);
    assert.notEqual((await geometry()).matrix,base.matrix);
    if(reduced)assert.equal(await p.evaluate(()=>document.querySelector('.hp-projection').getAnimations({subtree:true}).length),0);
    assert.equal(await pad.getAttribute('aria-pressed'),state);
    await p.mouse.move(2,2);await p.mouse.up();await check(0,'release outside');
    await p.mouse.click(x,y,{button:'right'});await check(0,'right button');
    await pad.focus();await p.keyboard.down('Space');await p.waitForTimeout(120);
    assert.notEqual((await geometry()).matrix,base.matrix);
    await pad.evaluate(b=>b.blur());await p.keyboard.up('Space');await check(0,'blur');
    await pad.press('Space');await check(1,'space');
    await p.keyboard.down('Enter');await p.keyboard.down('Enter');await p.keyboard.up('Enter');await check(2,'enter repeat');
    for(let i=0;i<6;i++)await p.mouse.click(x,y,{delay:21});
    await check(8,'six clicks');
    await pad.dispatchEvent('click');await check(9,'assistive click');
    await pad.click();await check(10,'restored');
 }
 await finish();
 return {w,h,touch,reduced,events};
}
// A tenth of a pixel of wobble on either screw is visible against the hard
// silhouette. Measure after the browser has actually rasterised each DPI.
async function register(browser,w,h,scale){
 const {p,x,y,pad,geometry,finish,shot}=await prepare(browser,w,h,scale);
 const id='dpi-'+w+'-'+Math.round(100*scale)+'-';
 const base=await geometry();
 const zones=async()=>pad.evaluate(node=>{
    const rect=node.closest('.hp-body').getBoundingClientRect();
    const points={leftPin:[55,678],rightPin:[1025,678],leftJack:[57,768],
       rightJack:[1023,768],cap:[540,1788],indicator:[540,128],top:[540,563],
       output:[335,690],input:[787,690],label:[550,956],badge:[484,1225],
       rubberLeft:[173,1501],rubberRight:[885,1501],toe:[540,1670]};
    return Object.fromEntries(Object.entries(points).map(([name,[a,b]])=>{
       const item=document.elementFromPoint(rect.x+a*rect.width/1080,rect.y+b*rect.height/1856);
       return [name,node.contains(item)];
    }));
 });
 const targets=await zones();
 assert.deepEqual(Object.keys(targets).filter(k=>targets[k]),
    ['output','input','label','badge','rubberLeft','rubberRight','toe'],'zones '+id);
 await p.mouse.move(x,y);
 const open=await shot(id+'open');
 await p.mouse.down();await p.waitForTimeout(217);
 const below=await geometry();
 assert.deepEqual(await zones(),targets,'changing target '+id);
 const held=await shot(id+'pressed');
 assert.deepEqual(below.frozen,base.frozen);
 assert.deepEqual(below.layout,base.layout);
 assert.equal(await p.evaluate(()=>window.actions.length),0);
 await p.mouse.move(2,2);
 await p.mouse.up();await p.waitForTimeout(314);
 await p.mouse.move(x,y);await p.waitForTimeout(90);
 const end=await geometry(),released=await shot(id+'return');
 assert.deepEqual(end,base);
 assert.equal(await p.evaluate(()=>window.actions.length),0);
 const decode=file=>sharp(file).removeAlpha().raw().toBuffer({resolveWithObject:true});
 const {data:a,info}=await decode(open),{data:b}=await decode(held),{data:c}=await decode(released);
 const {width:W,height:H}=info;
 assert(a.equals(c),'rebound '+id);
 assert(!a.equals(b),'no stroke '+id);
 const counts={};
 for(const [part,[x1,y1,x2,y2]]of Object.entries({
      left:[23,634,63,814],right:[1017,634,1057,814],thumb:[463,1776,617,1836],
      lens:[448,76,632,194],controls:[116,53,964,533],rubber:[218,1588,866,1676]})){
   let fixed=0,delta=0,peak=0;
   for(let j=Math.ceil(H*y1/1856); j<Math.floor(H*y2/1856); j++){
      for(let i=Math.ceil(W*x1/1080); i<Math.floor(W*x2/1080); i++){
         const pos=(j*W+i)*3;
         const diff=Math.max(...[0,1,2].map(ch=>Math.abs(a[pos+ch]-b[pos+ch])));
         if(diff>0)delta++;
         else fixed++;
         peak=Math.max(peak,diff);
      }
   }
   counts[part]={fixed,delta,peak};
   if(part==='rubber')assert(delta>0,'unmoved '+id+part);
   else assert.equal(delta,0,'stationary '+id+part+' peak='+peak);
 }
 await finish();
 // A browser may sample an idle plane twice and the rotated one only once.
 // This is easiest to see on the big, dark model name in a small window.
 const patch={left:Math.floor(W*.12),top:Math.floor(H*.46),
              width:Math.floor(W*.75),height:Math.floor(H*.12)};
 const detail=async buf=>(await sharp(await sharp(buf).extract(patch).png().toBuffer()).stats()).sharpness;
 const first=await detail(open),last=await detail(held);
 const ratio=last/first;
 console.log(id+'script',first.toFixed(3),last.toFixed(3),ratio.toFixed(3));
 const limit=W<300?1.18:1.30;
 assert(ratio>1/limit && ratio<limit,id+' lettering: '+ratio);
 return {w,h,scale,W,H,targets,counts,print:{first,last,ratio}};
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking','--disable-gpu-rasterization']});
  try{
    await motion(browser);
    const logs=[];
    for(const args of [[1192,836],[390,824,true],[862,616,false,true]]){
       logs.push(await input(browser,...args));
       console.log(args.join(','),'OK');
    }
    record('inputs',logs);
    const scaleLog=[];
    for (const [w,h,s] of [[320,550,1],[1366,768,1.25],[1090,740,1.5],[1920,1080,1.75],[1440,1018,2]]) {
      scaleLog.push(await register(browser,w,h,s));
      console.log(w,h,s,'registered');
    }
    record('dpi',scaleLog);
  }finally{await browser.close()}
})().catch(err=>{console.error(err.stack?.slice(0,1100));process.exitCode=1});
