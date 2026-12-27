const fs=require('node:fs'),path=require('node:path');
const {chromium}=require('playwright-core');
const sharp=require('sharp');
const assert=require('node:assert/strict');
const source=path.resolve(process.argv[2]||path.join(__dirname,'../../out/Satch-Green/Satch-Green.html'));
const destination=path.resolve(process.argv[3]||path.join(__dirname,'../../out/atelier-checks/Green-cloth'));
fs.mkdirSync(destination,{recursive:true});
const record=[];
// Sample a horizontal band without labels and calculate the strongest
// periodic modulation of its average brightness between 2 and 20 pixels.
// Only compare prefiltered frames against the same physical raster.
async function ripple(bytes,b,k){
 const {data,info}=await sharp(bytes).removeAlpha().raw().toBuffer({resolveWithObject:true});
 const lo=Math.round((b.x+b.width*.103)*k),hi=Math.round((b.x+b.width*.897)*k);
 const y0=Math.round((b.y+b.height*.126)*k),y1=Math.round((b.y+b.height*.244)*k);
 const row=[];
 for(let i=lo;i<hi;i++){
  let v=0;
  for(let j=y0;j<y1;j++)v+=data[(j*info.width+i)*info.channels+1];
  row.push(v/(y1-y0));
 }
 const n=row.length,m=row.reduce((s,v)=>s+v,0)/n;
 let peak=0,period=0;
 for(let f=Math.ceil(n/20);f<n*.47;f++){
  let g=0,h=0;
  for(let i=0;i<n;i++){
   const arg=i*f*2*Math.PI/n;
   const val=(row[i]-m)*.5*(1-Math.cos(2*Math.PI*i/(n-1)));
   g+=val*Math.cos(arg);h+=val*Math.sin(arg);
  }
  const amp=4*Math.hypot(g,h)/n;
  if(peak<amp){peak=amp;period=n/f}
 }
 return {period:+period.toFixed(3),peak:+peak.toFixed(3),luminance:+m.toFixed(2),sample:[lo,y0,n,y1-y0]};
}
(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--disable-background-networking']});
 try{
 for(const k of [1,1.25,1.5,2]){
  const p=await browser.newPage({viewport:{width:390,height:840},deviceScaleFactor:k});
  const wait=ms=>p.waitForTimeout(ms??236);
  const el=s=>p.locator(s);
  p.setDefaultTimeout(4800);
  const errors=[];
  p.on('requestfailed',q=>errors.push(q.url().slice(0,120)));
  p.on('pageerror',e=>errors.push(e.message));
  await p.route(/^https?:/,r=>r.abort());
  await p.goto(require('node:url').pathToFileURL(source).href);
  await el('.hp-baffle .hp-cover').waitFor();
  await p.mouse.move(7,7);await wait(392);
  const rectifier=await el('.hp-recto').count()===1;
  const fourSizes=rectifier||await el('.hp-se4123').count()===1;
  const sourceName=rectifier?'recto-weave':fourSizes?'se-weave':'sg-cloth';
  const swatch=width=>sourceName+(fourSizes
    ? width<453?'-mini':width<781?'-small':width<1400?'-mid':''
    : width<513?'-small':'')+'.webp';
  const sourceKey=box=>{
    const w=box.width*k, h=box.height*k;
    const reduced=!fourSizes && w>=513 && w<=1070*.8 && h<=1050*.8;
    return '/factory/hardware/'+(reduced?'display/':'')+'stock/'+swatch(w);
  };
  for(const [width,height] of [[390,840],[750,405],[320,960],[498,721],[720,670],[1300,752],[390,840]]){
    await p.setViewportSize({width,height});await wait(314);
    const layer=el('.hp-baffle .hp-cover');
    const b=await layer.boundingBox(),cab=await el('.hp-baffle').boundingBox();
    assert.equal(await el('.hp-id-tape[data-folded=true]').count(),cab.width<540?2:0);
    const mode=await layer.evaluate(n=>Object.entries(window.proofAssets).find(([key,u])=>n.getAttribute('href')===u)?.[0]);
    assert.equal(mode,sourceKey(b));
    const low=b.width*k<(fourSizes?781:513);
    const tag=width+'x'+height+'-x'+k;
    const final=await p.screenshot({path:path.join(destination,tag+'.png')});
    const result=await ripple(final,b,k);
    let initial=result;
    if(low){
     await layer.evaluate((n,f)=>n.setAttribute('href',window.proofAssets['/factory/hardware/stock/'+f+'.webp']),sourceName);await wait(222);
     initial=await ripple(await p.screenshot({path:path.join(destination,tag+'-old.png')}),b,k);
     await layer.evaluate((n,m)=>n.setAttribute('href',window.proofAssets[m]),mode);
    }
    record.push({width,height,k,cloth:Math.round(b.width*k),low,initial,result});
    console.log(tag,Math.round(cab.width*k),low,initial.peak,result.peak,result.period);
  }
  await p.keyboard.press('z');await wait(358);
  const plate=el('.hp-baffle .hp-cover'),b=await plate.boundingBox();
  assert(await plate.evaluate((n,key)=>n.getAttribute('href')===window.proofAssets[key],sourceKey(b)));
  await p.keyboard.press('z');await wait(425);
  assert.deepEqual(errors,[]);
  await p.close();
 }
 fs.writeFileSync(path.join(destination,'stripes.json'),JSON.stringify(record,null,2));
 const filtered=record.filter(n=>n.low);
 assert(filtered.length&&filtered.length<record.length);
 for(const {result,initial} of filtered){
   assert(Math.abs(result.luminance-initial.luminance)<4,'exposure changed');
   assert(result.peak<2.1,'striping at small scale');
   assert(result.peak<initial.peak+.26,'filter increased the stripe contrast');
 }
 const sum=key=>filtered.reduce((s,n)=>s+n[key].peak,0);
 assert(sum('result')/sum('initial')<.62,'insufficient filtering');
 console.log('Compact weave',filtered.length,'of',record.length,'contrast ratio',sum('result')/sum('initial'));
 }finally{await browser.close()}
})().catch(err=>{console.error(err.stack?.slice(0,660));process.exitCode=1;})
