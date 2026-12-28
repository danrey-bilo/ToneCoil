// Check adjacent dial scales and typesetting in a real browser after the
// product fonts have loaded. Measure glyphs, not just label anchors.
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const {chromium}=require('playwright-core');
const {pathToFileURL}=require('node:url');
const root=path.resolve(__dirname,'../..');
const base=process.argv[2]||path.join(root,'out/Atelier');
const report=path.join(root,'out/atelier-checks/printing.json');
const ids=Object.keys(require('../controls.json')).sort();
const url=pathToFileURL(path.resolve(base,'index.html'));
async function main(){
 const browser=await chromium.launch({channel:process.env.TC_BROWSER??'chrome',headless:true,
   args:['--disable-background-networking']});
 const results=[];
 const errors=[];
 try{
  const page=await browser.newPage({viewport:{width:1600,height:910},deviceScaleFactor:1});
  page.setDefaultTimeout(18000);
  page.on('pageerror',err=>errors.push(String(err)));
  await page.goto(url.href+'#'+ids[0]);
  for(const id of ids){
    const [slug,side]=id.split('/');
    await page.locator('[data-entry="'+slug+'"]').click();
    if(side==='rear')await page.locator('button[data-side-tab=rear]').click();
    else if(await page.locator('button[data-side-tab=front]').count())
      await page.locator('button[data-side-tab=front]').click();
    await page.waitForTimeout(100);
    await page.evaluate(()=>document.fonts.ready);
    const info=await page.evaluate(()=>{
      const mat=document.querySelector('.mat');
      const host=mat.querySelector('.tw-hardware')?.shadowRoot||mat;
      const drawing=host.querySelector('svg.hp-face,svg.print');
      const texts=drawing?.querySelectorAll('[data-layer="scales"] text,[data-layer="print"] text,svg.print text')??[];
      const meter=document.createElement('canvas').getContext('2d');
      const rows=[];
      for(const text of texts){
        const b=text.getBoundingClientRect(),label=text.textContent.trim();
        if(!label||b.width<=0||b.height<=0)continue;
        const style=getComputedStyle(text);
        const matrix=text.getScreenCTM();
        const em=Number.parseFloat(style.fontSize)*Math.hypot(matrix.c,matrix.d);
        meter.font=style.fontStyle+' '+style.fontWeight+' 100px '+style.fontFamily;
        const metrics=meter.measureText(label);
        const height=(metrics.actualBoundingBoxAscent+metrics.actualBoundingBoxDescent)*em/100;
        const width=b.width*(metrics.actualBoundingBoxLeft+metrics.actualBoundingBoxRight)/Math.max(1,metrics.width);
        const middle=style.dominantBaseline==='central';
        const origin=new DOMPoint(text.x.baseVal[0].value,text.y.baseVal[0].value).matrixTransform(matrix);
        const x=b.x+b.width/2,y=middle?origin.y:origin.y+(metrics.actualBoundingBoxDescent-metrics.actualBoundingBoxAscent)*em/200;
        rows.push({label,em,x,y,width,height,scale:text.closest('[data-scale=fixed]')});
      }
      // Outlined lettering has no DOM text metrics. The vector contours
      // already describe its ink area, including overhang and italic tails.
      for(const path of drawing?.querySelectorAll('g[data-legend]')??[]){
        const b=path.getBoundingClientRect();
        if(!b.width||!b.height)continue;
        rows.push({label:path.dataset.legend,em:b.height,x:b.x+b.width/2,y:b.y+b.height/2,
          width:b.width,height:b.height,scale:path.closest('[data-scale=fixed]')});
      }
      const close=[];
      let adjacent=0,minGap=Infinity;
      for(let i=0;i<rows.length;i++)for(let j=i+1;j<rows.length;j++){
        const a=rows[i],b=rows[j];
        const dy=Math.abs(a.y-b.y)-(a.height+b.height)/2;
        const dx=Math.abs(a.x-b.x)-(a.width+b.width)/2;
        const em=Math.min(a.em,b.em);
        const otherScale=Boolean(a.scale && b.scale && a.scale!==b.scale);
        const horizontal=dy<-.22*em;
        if(otherScale&&horizontal){adjacent++;minGap=Math.min(minGap,dx/em);}
        if(horizontal&&dx<(otherScale?.52:.16)*em || (!horizontal&&dx<-.18*em&&dy<.06*em))
          close.push({a:a.label,b:b.label,left:Math.round(Math.min(a.x,b.x)),row:Math.round((a.y+b.y)*.5),
            x:+(dx/em).toFixed(2),y:+(dy/em).toFixed(2),otherScale});
      }
      return {labels:rows.length,adjacent,minGap:adjacent?+minGap.toFixed(3):null,close};
    });
    console.log(id,info.labels,info.adjacent,info.minGap,info.close.length);
    results.push({id,...info});
  }
 }finally{await browser.close();}
 fs.mkdirSync(path.dirname(report),{recursive:true});
 fs.writeFileSync(report,JSON.stringify(results,null,2)+'\n');
 const reviewed=['mark-iic-plus',...Object.keys(require('../../frontend/src/modules/hardware/studyLayers.json'))].sort();
 const draft=ids.filter(id=>reviewed.includes(id.split('/')[0]));
 assert.equal(ids.length-draft.length,28);
 const expected=reviewed.flatMap(id=>require('../fixtures/'+id+'.json').panel.sections
   .map((_,i)=>id+(i?'/rear':'/front')));
 assert.deepEqual(draft,expected);
 assert.deepEqual(errors,[]);
 assert.ok(results.every(t=>t.labels>0));
 const defects=results.flatMap(t=>t.close.map(pair=>({id:t.id,...pair})));
 console.log('Printing',results.reduce((a,t)=>a+t.labels,0),'labels');
 assert.deepEqual(defects,[],'Inspect adjacent ink, scale spacing or overlapping captions');
}
main().catch(e=>{console.error(e);process.exitCode=1;});
