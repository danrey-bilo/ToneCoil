// Export the same local panel drawing as a layered 8-bit RGB PSD.
// node hardware/renderer/drawings.cjs [slug[/side] ...] [--proof] [--resume]
const assert=require('node:assert/strict');
const fs=require('node:fs'),path=require('node:path');
const {pathToFileURL}=require('node:url');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const {readPsd,writePsdBuffer,initializeCanvas}=require('ag-psd');
const {prepareLayers}=require('./drawing-layers.cjs');
const root=path.resolve(__dirname,'../..');
const app=path.join(root,'out/Atelier/index.html');
const args=process.argv.slice(2);
const proof=args.includes('--proof');
const report=path.join(root,'out',proof?'psd-proofs':'drawings');
const width=proof?1080:2100,height=proof?840:1740;
const fixtures=path.join(root,'hardware/fixtures');
const panels=[];
for(const file of fs.readdirSync(fixtures).sort()){
 if(!file.endsWith('.json'))continue;
 const eq=JSON.parse(fs.readFileSync(path.join(fixtures,file),'utf8')).panel.equipment;
 const id=path.basename(file,'.json');
 if(eq.kind!=='cabinet')panels.push(id+'/front');
 if((eq.amp||eq).flip)panels.push(id+'/rear');
 if(['cabinet','combo'].includes(eq.kind))panels.push(id+'/mics');
}
panels.push('nam/front','ir/front');
assert.equal(panels.length,42);
const choose=args.filter(a=>!a.startsWith('--'));
const selected=panels.filter(s=>!choose.length || choose.some(c=>s===c || s.startsWith(c+'/')));
assert.ok(selected.length,'Unknown model or orientation');
const css='#root .mat>.equipment-viewport>.hp-combo[data-model=jazz-combo]{--magnified-width:2000px!important;}#root .hp-body[data-hardware-id=powerball] .hp-push-shell{will-change:opacity;}'+
 '#root .hp-face[data-drawing=jca100h]>[data-layer=screws]{will-change:opacity;}#root .hp-face[data-drawing=super-sonic]>:is([data-layer=chassis-straps],[data-layer=script]){will-change:opacity;}#root :is(.hp-combo[data-model=super-sonic],.hp-combo[data-model=jazz-combo],:is([data-baffle=satch-60],[data-baffle=satch-green],[data-baffle=hiwatt-cab],[data-baffle=mesa-cab])) :is(canvas.hp-connector,.hp-capsule){will-change:transform;}'+
 'html,body,#root,#root .atelier,#root .work-area,#root .stage,#root .mat{'+
 'background:transparent!important;display:block!important;position:static!important;padding:0!important;'+
 'margin:0!important;overflow:visible!important;border:0!important;outline:0!important;}'+
 '#root .main-head,#root .sub-head,#root .shelf,#root .properties,#root .desk-tools,#root .note{display:none!important;}'+
 '#root .stage{container-type:normal!important;}#root .mat{position:fixed!important;left:48px;top:48px;}'+
 '#root .mat>.equipment-viewport>.equipment-body {--magnified-width:min('+width+'px,calc('+height+'px * var(--art-ratio)))!important;}'+
 '#root .mat .tw-panel{--tw-size:min('+width+'px,calc('+height+'px * var(--tw-ratio)))!important;width:var(--tw-size);}'+
 '#root .mat .audio-panel{width:'+height*2/3+'px!important;}'+
 '#root .hp-face,#root .hp-baffle,#root .hp-combo,#root .tw-hardware,#root .equipment-body,#root .audio-panel{filter:none!important;}'+
 // Keep the glyph and grip masks at the same sample origin in isolated
 // passes and in the reference. These hints apply only to offline export.
 '#root .hp-body:is([data-hardware-id=tube-driver],[data-hardware-id=ultimate-octave],[data-hardware-id=shimmer]) :is(.hp-face>[data-layer],.hp-face :is([data-layer=rules],[data-layer=print],[data-layer=scales])>*,.hp-dial-hit,.hp-foot,.hp-lens){will-change:transform;}'+
 '#root .hp-body[data-compact=true] :is(.hp-face>[data-layer],.hp-face [data-layer=rules] path,.hp-dial-hit,.hp-lens){will-change:transform;}'+
 '#root .hp-body[data-hardware-id=mark-iii] .hp-skirt{will-change:transform;}'+
 '#root .hp-body[data-hardware-id=mark-iii] .hp-button-face,#root .hp-hanging>svg{will-change:transform;}'+
 '#root .hp-body[data-hardware-id=mark-iii] .hp-push-shell,#root .hp-body[data-hardware-id=mark-iii] .hp-button-travel canvas,#root .hp-combo[data-model=mark-iii] :is(canvas.hp-connector,.hp-capsule){will-change:transform;}'+
 '#root :is([data-baffle=satch-60],[data-baffle=satch-green],[data-baffle=hiwatt-cab],[data-baffle=mesa-cab]) .hp-lead canvas{will-change:transform;}'+
 '#root .hp-hanging>svg>[data-layer]{will-change:opacity;}'+
 '#root [data-sheet=keylight] .hp-push-shell{visibility:hidden!important;}#root [data-sheet=keylight] .hp-button-face{visibility:visible!important;}'+
 '#root [data-sheet=tube] .hp-toggle{visibility:hidden!important;}#root [data-sheet=tube] .hp-faceprint{visibility:visible!important;}'+
 '#root [data-sheet=ink] canvas{visibility:hidden!important;}'+
 '#root [data-sheet=cap] .hp-track{background:none!important;}#root [data-sheet=cap] .hp-track::before{visibility:hidden!important;}'+
 '#root .audio-dial{will-change:transform;}#root .separate-dial::before,#root .separate-dial::after{display:none;}'+
 '#root .mat *{animation:none!important;transition:none!important;outline:none!important;}';
initializeCanvas(()=>{throw Error('Use RGBA buffers');},(width,height)=>({width,height,data:new Uint8ClampedArray(width*height*4)}));
const imageData=async input=>{
 const {data,info}=await sharp(input).ensureAlpha().raw().toBuffer({resolveWithObject:true});
 return {width:info.width,height:info.height,data:new Uint8ClampedArray(data.buffer,data.byteOffset,data.length)};
};
const baseClip=b=>({x:Math.floor(b.x-40),y:Math.floor(b.y-40),width:Math.ceil(b.width)+80,height:Math.ceil(b.height)+80});
function intersect(whole,b){
 if(!b)return whole;
 const x=Math.min(whole.x+whole.width-1,Math.max(whole.x,Math.floor(b.x)));
 const y=Math.min(whole.y+whole.height-1,Math.max(whole.y,Math.floor(b.y)));
 return {x,y,width:Math.max(1,Math.min(whole.x+whole.width,Math.ceil(b.x+b.width))-x),
   height:Math.max(1,Math.min(whole.y+whole.height,Math.ceil(b.y+b.height))-y)};
}
function cut(a,clip,whole,name) {
 const w=a.width,h=a.height;
 let x=w,y=h,r=-1,b=-1;
 for(let j=0;j<h;j++)for(let i=0;i<w;i++){
   if(!a.data[4*(j*w+i)+3])continue;
   if(i<x)x=i;if(j<y)y=j;if(i>r)r=i;if(j>b)b=j;
 }
 if(r<0)return null;
 const width=r-x+1,height=b-y+1;
 const bytes=new Uint8ClampedArray(width*height*4);
 for(let j=y;j<=b;j++){
   const start=(j*w+x)*4;
   bytes.set(a.data.subarray(start,start+width*4),(j-y)*width*4);
 }
 const top=clip.y-whole.y+y,left=clip.x-whole.x+x;
 return {name,top,left,right:left+width,bottom:top+height,imageData:{width,height,data:bytes}};
}
// Test the PSD after reopening it. Recompose only its saved layer records,
// intentionally ignoring the flattened preview present in every PSD.
// When a transformed light is rendered by itself, the compositor can
// flatten it on a neighbouring sub-pixel. Bake the Screen contribution
// against the *same* rocker at the same pose, once lit and once unlit.
// Keep alpha on the soft fringe and never copy any pigment into the light.
function screenContribution(layer,base,lit){
  assert.equal(base.width,layer.width);assert.equal(base.height,layer.height);
  assert.equal(lit.width,layer.width);assert.equal(lit.height,layer.height);
  const a=layer.data,b=base.data,l=lit.data;
  for(let i=0;i<a.length;i+=4){
    if(b[i+3]!==255 || l[i+3]!==255)continue;
    if(!a[i+3] && Math.abs(b[i]-l[i])+Math.abs(b[i+1]-l[i+1])+Math.abs(b[i+2]-l[i+2])<=2)continue;
    const gain=c=>b[i+c]===255?0:Math.max(0,(l[i+c]-b[i+c])/(255-b[i+c]));
    const red=gain(0),green=gain(1),blue=gain(2);
    const alpha=Math.max(a[i+3],Math.ceil(255*Math.max(red,green,blue)));
    a[i+3]=alpha;
    if(!alpha)continue;
    const exposure=65025/alpha;
    a[i]=red*exposure;a[i+1]=green*exposure;a[i+2]=blue*exposure;
  }
}
function validate(bytes,expected){
 const doc=readPsd(bytes,{useImageData:true,skipThumbnail:true,skipCompositeImageData:true});
 assert.equal(expected.width,doc.width);assert.equal(expected.height,doc.height);
 const dest=new Float32Array(expected.data.length);
 let count=0;
 const paint=n=>{
   if(n.hidden)return;
   if(n.children){for(const c of n.children)paint(c);return;}
   const {data,width,height}=n.imageData;
   assert.ok(n.name&&data.length,'unnamed or empty layer');
   count++;
   for(let y=0;y<height;y++)for(let x=0;x<width;x++){
     const ix=4*(y*width+x),pos=4*((y+n.top)*doc.width+x+n.left);
     const alpha=data[ix+3]/255*(n.opacity??1);
     if(!alpha)continue;
     for(let k=0;k<3;k++){
       const rgb=data[ix+k];
       // premultiplied RGBA. A transparent layer in Screen mode keeps
       // the glass highlight separate from the light behind the glass.
       dest[pos+k]=rgb*alpha+dest[pos+k]*(1-alpha*(n.blendMode==='screen'?rgb/255:1));
     }
     dest[pos+3]=255*alpha+dest[pos+3]*(1-alpha);
   }
 };
 paint(doc);
 let sum=0,bad=0,large=0,worst=0,content=0;
 for(let i=0;i<dest.length;i+=4){
   const alpha=expected.data[i+3]/255;
   if(alpha+dest[i+3]>0)content++;
   let err=Math.abs(dest[i+3]-255*alpha);
   for(let c=0;c<3;c++)err=Math.max(err,Math.abs(dest[i+c]-alpha*expected.data[i+c]));
   sum+=err;if(err>8)bad++;if(err>40)large++;worst=Math.max(worst,err);
 }
 assert.ok(count>=4&&content>10000);
 return {count,content,mean:+(sum/content).toFixed(4),bad,large,worst:Math.round(worst)};
}
// An inverted vector cutout and the object it surrounds have complementary
// antialias coverage. Drawing the two independently at the same boundary
// otherwise leaves partially transparent pixels. Use the actual registered
// source at each pixel exactly once in the best-covered of the two regions.
function joinMasks(assembled,regions) {
  const dst=assembled.data;
  const samples=regions.map(region=>region.data);
  for(let i=0;i<dst.length;i+=4){
    let target=0;
    for(let n=1;n<samples.length;n++)if(samples[n][i+3]>samples[target][i+3])target=n;
    for(let n=0;n<samples.length;n++){
      const buf=samples[n];
      if(n!==target){buf[i+3]=0;continue;}
      for(let k=0;k<4;k++)buf[i+k]=dst[i+k];
    }
  }
}

// SVG blur and CSS drop-shadow use different rounding for fractional offsets.
// Measure the actual CSS cast in isolation, without the enclosure. For a
// translucent foreground F over shadow S, A = F + (1-F) S. Keep the SVG
// projection under the opaque centre so that the layer remains editable.
function shadowAlpha(shadow,contact,foreground) {
 const dst=shadow.data,combined=contact.data,mask=foreground.data;
 assert.equal(dst.length,combined.length);
 assert.equal(dst.length,mask.length);
 for(let i=3;i<dst.length;i+=4){
   const f=mask[i],c=combined[i],available=255-f;
   if(available<32)continue;
   const density=Math.min(255,Math.max(0,255*(c-f)/available));
   if(!dst[i] && density>0){
     dst[i-3]=8;dst[i-2]=4;dst[i-1]=4;
   }
   dst[i]=Math.round(density);
 }
}

// The mic rotates as a single unit. At the two shared silhouettes the
// browser antialiases *after* joining the XLR and tape to the body, while a
// PSD viewer blends separately sampled edges. Recover only the occluded
// fraction of the body's coverage using total=front+(1-front)*back.
// Keep the original material underneath fully opaque/removable fittings.
function registerMicEdge(body,joined,fittings){
  const dst=body.data,all=joined.data,top=fittings.data;
  assert.equal(dst.length,all.length);
  assert.equal(dst.length,top.length);
  for(let i=3;i<dst.length;i+=4){
    const t=top[i],b=dst[i];
    if(!b||b===255||!t||t>=249)continue;
    const visible=255-t,covered=all[i]-t;
    const delta=covered-visible*b/255;
    if(Math.abs(delta)<1.5)continue;
    dst[i]=Math.max(0,Math.min(255,Math.round(255*covered/visible)));
  }
}

async function draw(browser,item){
 const key=item.replace('/','-');
 const dest=path.join(report,key);
 if(args.includes('--resume')&&['.json','.psd','.png'].every(suffix=>fs.existsSync(dest+suffix)))return;
 // At 2x the shadow of each punched cell falls on its native pixel grid.
 // This also preserves legibility of the small 5150 latch silhouettes.
 const panelWidth=!proof&&(item==='sj50/front'||item==='hiamp/front'||item==='jca100h/front'||item.startsWith('v3m/'))?3200:width;
 const style=panelWidth===width?css:css+'#root .mat>.equipment-viewport>.equipment-body{--magnified-width:'+panelWidth+'px!important;}';
 const page=await browser.newPage({viewport:{width:panelWidth+96,height:height+96},deviceScaleFactor:1,locale:'ru-RU',reducedMotion:'reduce'});
 try {
   page.setDefaultTimeout(25000);
   const failures=[];
   page.on('pageerror',err=>failures.push(err.message));
   await page.route(/https?:\/\//,r=>r.abort());
   await page.goto(pathToFileURL(app).href+'#'+item);
   await page.addStyleTag({content:style});
   const art=page.locator('.mat>.equipment-viewport>.equipment-body,.mat>.tw-panel,.mat>.audio-panel');
   await art.waitFor();
   await page.evaluate(()=>document.fonts.ready);
   await page.waitForFunction(()=>{
     const main=document.querySelector('.mat');
     const sheet=main.querySelector('.tw-hardware')?.shadowRoot||main;
     return [...sheet.querySelectorAll('canvas[data-hardware]')].every(c=>c.dataset.painted==='true'&&!c.dataset.failed);
   });
   await page.mouse.move(0,0);
   await page.waitForTimeout(380);
   const whole=baseClip(await art.boundingBox());
   if(await page.locator('.hp-hanging').count())whole.height+=Math.ceil(whole.width*.185);
   if(await page.locator('.hp-lead').count())whole.height=Math.min(height+96-whole.y,whole.height+Math.ceil(whole.width*.095));
   assert.ok(whole.x>=0&&whole.y>=0&&whole.width+whole.x<=panelWidth+96&&whole.height+whole.y<=height+96,'Bad art size '+JSON.stringify(whole));
   const shot=clip=>page.screenshot({clip,omitBackground:true,timeout:25000});
   const merged=await shot(whole);
   const expected=await imageData(merged);
   const definitions=await page.evaluate(prepareLayers);
   const empty=await shot(whole);
   const e=await imageData(empty);
   let missed=0;
   for(let i=3;i<e.data.length;i+=4) if(e.data[i]>0)missed++;
   if(missed>0){
     fs.writeFileSync(dest+'-unmapped.png',empty);
     console.warn(key,missed,'visible pixels left without a layer');
   }
   const children=[],layers=[];
   let current;
   const pending=[];
   const render=async(index,bounds,mode)=>{
     await page.evaluate(([index,mode])=>window.exportLayer(index,mode),[index,mode]);
     return imageData(await shot(bounds));
   };
   for(const [index,{group,name,clip,partition,opacity,cast,register,blendMode}] of definitions.entries()){
     if(partition){
       const combined=await render(index,whole);
       for(let j=1;j<=partition;j++)pending.push(await render(index+j,whole));
       joinMasks(combined,pending);
       continue;
     }
     const bounded=intersect(whole,clip);
     const rendered=pending.length?pending.shift():await render(index,bounded);
     if(blendMode==='screen'){
       assert(!clip && index && !definitions[index-1].clip,'The light must follow its uncropped fixture');
       screenContribution(rendered,await render(index-1,bounded),await render(index,bounded,'lit'));
     }
     if(cast){
       const joined=await render(index,bounded,'alpha');
       shadowAlpha(rendered,await render(index,bounded,'contact'),joined);
       if(register){
         assert(!clip && !definitions[index+1].clip && !pending.length);
         const capsule=await render(index+1,bounded);
         registerMicEdge(capsule,joined,await render(index,bounded,'fittings'));
         pending.push(capsule);
       }
     }
     const layer=cut(rendered,bounded,whole,name);
     if(!layer)continue;
     if(opacity!=null)layer.opacity=opacity;
     if(blendMode)layer.blendMode=blendMode;
     if(current?.name!==group){
       current={name:group,children:[],opened:false};children.push(current);
     }
     current.children.push(layer);
     layers.push({group,name,opacity,blendMode,left:layer.left,top:layer.top,width:layer.imageData.width,height:layer.imageData.height});
   }
   assert.deepEqual(failures,[]);
   const doc={width:expected.width,height:expected.height,imageData:expected,children};
   const bytes=writePsdBuffer(doc,{noBackground:true,generateThumbnail:false,trimImageData:false});
   const stats=validate(bytes,expected);
   assert.equal(stats.count,layers.length);
   const meta={item,width:doc.width,height:doc.height,missed,stats};
   console.log(JSON.stringify(meta));
   fs.writeFileSync(dest+'.psd',bytes);
   fs.writeFileSync(dest+'.png',merged);
   fs.writeFileSync(dest+'.json',JSON.stringify({...meta,layers},null,2)+'\n');
 } finally {await page.close();}
}
async function main(){
 fs.mkdirSync(report,{recursive:true});
 // A transparent sheet has no fixed LCD background. Use the same software
 // raster for the reference and for each isolated layer in every batch.
 const browser=await chromium.launch({channel:'chrome',headless:true,
   args:['--disable-background-networking','--disable-gpu','--disable-lcd-text']});
 try {
   for(const item of selected)await draw(browser,item);
 } finally {await browser.close();}
}
main().catch(e=>{console.error(e);process.exitCode=1;});
