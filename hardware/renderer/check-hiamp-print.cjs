// node hardware/renderer/check-hiamp-print.cjs out/Hiwatt-DR103/Hiwatt-DR103.html ../QA/HiPrint
// Each solid pixel is bounded by the radius of its furthest corner, even in
// the penumbra of a neighbour. Compare the entire swept disk with the ink
// bounds. Strictly more conservative than checking the handle at five stops.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const {chromium}=require('playwright-core');
const {pathToFileURL}=require('node:url');
const sharp=require('sharp');
const profiles=require('./finishes.json');
const digest=b=>require('node:crypto').createHash('sha256').update(b).digest('hex');
const root=path.resolve(__dirname,'../..');
const file=path.resolve(process.argv[2]),out=path.resolve(process.argv[3]);
const html=fs.readFileSync(file,'utf8');
const report={sha256:digest(html),assets:{},gaps:[]};
async function measure(id){
 const input=fs.readFileSync(path.resolve(root,'hardware/art/parts',id+'.webp'));
 assert(html.includes('data:image/webp;base64,'+input.toString('base64')),id+' stale');
 const {side:w,columns:n=8,shadow}=profiles[id];
 const plane=async buffer=>{
   const {data,info}=await sharp(buffer).ensureAlpha().extractChannel('alpha').raw().toBuffer({resolveWithObject:true});
   assert.equal(info.width,w*n);assert.equal(info.height,w*n);
   return data;
 };
 const pass=name=>plane(path.resolve(root,'out/hardware/passes',id,name+'.webp'));
 const solid=await pass('body'),shade=await pass('shadow'),actual=await plane(input);
 let worst=0;
 const radii=[];
 for(let i=0;i<n*n;i++){
   let square=0;
   for(let y=0;y<w;y++)for(let x=0;x<w;x++){
     const k=(y+Math.floor(i/n)*w)*n*w+(x+i%n*w);
     const alpha=solid[k]+Math.min(255,shadow*shade[k])*(1-solid[k]/255);
     worst=Math.max(worst,Math.abs(actual[k]-alpha));
     if(solid[k]<64)continue;
     const a=Math.abs(x+.5-w/2)+.5,b=Math.abs(y+.5-w/2)+.5;
     square=Math.max(square,a*a+b*b);
   }
   const radius=Math.sqrt(square)/w;
   assert(radius>.2&&radius<.49,id+' clipped or missing '+i);
   radii.push(radius);
 }
 assert(worst<3.1,id+' incorrect alpha '+worst);
 report.assets[id]={digest:digest(input),radii,worst};
}
function read(face){
 const b=face.getBoundingClientRect();
 const center=e=>{
  const r=e.getBoundingClientRect();
  return {x:r.x+r.width/2-b.x,y:r.y+r.height/2-b.y};
 };
 const all=s=>[...face.querySelectorAll(s)];
 const pieces=all('.hp-control').map(e=>{
   const part=e.querySelector('.hp-part'),s=getComputedStyle(part);
   const p=center(part),c=center(e);
   return {...p,key:e.dataset.parameter||'@power',id:part.dataset.part,w:parseFloat(s.width),drift:Math.hypot(p.x-c.x,p.y-c.y)};
 });
 for(const [i,s] of all('[data-layer=fasteners] > svg').entries()){
   const m=s.getScreenCTM(),v=s.viewBox.baseVal;
   const p=new DOMPoint(v.x+.5,v.y+.5).matrixTransform(m);
   pieces.push({x:p.x-b.x,y:p.y-b.y,id:'v3-socket',key:'Socket '+i,w:m.a,cell:v.x+3*v.y});
 }
 const lamp=face.querySelector('.hp-lens');
 pieces.push({...center(lamp),key:'Pilot',id:'lamp',w:lamp.getBoundingClientRect().width});
 const labels=all('[data-layer=print] > g, [data-layer=rules] path').map(e=>{
   const r=e.getBoundingClientRect(),m=e.getScreenCTM();
   const margin=Math.max(m.a,m.d)*parseFloat(getComputedStyle(e).strokeWidth)*.52;
   return {legend:e.dataset.legend||'bracket',x:r.x-b.x-margin,y:r.y-b.y-margin,w:r.width+margin*2,h:r.height+margin*2};
 });
 return {w:b.width,h:b.height,labels,pieces};
}
async function main(){
 fs.mkdirSync(out,{recursive:true});
 for(const id of ['paddle','hi-input','hi-toggle','v3-socket'])await measure(id);
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
 try{
   const page=await browser.newPage({viewport:{width:1700,height:940},reducedMotion:'reduce'});
   await page.route(/^https?:/,r=>r.abort());
   await page.goto(pathToFileURL(file).href);
   await page.addStyleTag({content:'.proof-stage .equipment-body[data-hardware-id=hiamp]{width:1600px!important}'});
   const face=page.locator('.hp-body[data-hardware-id=hiamp]');
   await face.locator('canvas[data-painted=true]').nth(8).waitFor({timeout:8000});
   await page.waitForTimeout(360);
   const g=report.geometry=await face.evaluate(read);
   assert.equal(g.w,1600);assert.equal(g.h,667);
   assert.equal(g.pieces.length,14);
   assert.equal(g.labels.length,18);
   assert(fs.readFileSync(file,'utf8').includes('вход BRIDGE или NORMAL.'),'Input help text');
   // Both input columns, their levels and the selector must agree.
   for(const name of ['NORMAL','BRIDGE']){
     assert.equal(g.labels.filter(l=>l.legend===name).length,3,name+' print count');
     assert.equal(await face.locator('[data-legend="'+name+'"] > path').count(),18,name+' glyph count');
   }
   assert.equal(g.pieces.filter(p=>p.id==='paddle').length,7);
   assert.equal(new Set(g.pieces.filter(p=>p.id==='v3-socket').map(p=>p.cell)).size,4);
   for(const p of g.pieces){
     assert(!p.drift||p.drift<.04,'drift '+p.key);
     const frames=report.assets[p.id]?.radii||[.5];
     p.radius=p.w*(p.cell==null?Math.max(...frames):frames[p.cell]);
     const gaps=g.labels.map(l=>{
       const dx=Math.max(0,l.x-p.x,p.x-l.x-l.w),dy=Math.max(0,l.y-p.y,p.y-l.y-l.h);
       return {key:p.key,gap:Math.hypot(dx,dy)-p.radius,label:l.legend};
     });
     report.gaps.push(gaps.sort((a,b)=>a.gap-b.gap)[0]);
   }
   console.table(report.gaps);
   for(const p of g.pieces)for(const q of g.pieces)if(p!==q)
     assert(Math.hypot(p.x-q.x,p.y-q.y)>p.radius+q.radius+1,p.key+' hits '+q.key);
   for(const item of report.gaps)assert(item.gap>=2,'Swept area too close to print '+JSON.stringify(item));
   await face.screenshot({path:path.join(out,'front-1x.png')});
   assert.equal(report.sha256,digest(fs.readFileSync(file)));
 }finally{await browser.close()}
}
main().catch(e=>{report.failure=e.stack;console.error(e);process.exitCode=1;}).finally(()=>{
 fs.writeFileSync(path.join(out,'clearance.json'),JSON.stringify(report,null,2));
});
