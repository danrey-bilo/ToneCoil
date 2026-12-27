// Inspect the compressed parts separately from the grille. Unproject each
// radius at its own depth, including the offset of the upper dust covers.
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict');
const sharp=require('sharp');
const root=path.resolve(__dirname,'../..');
const out=path.resolve(process.argv[2]||path.join(root,'out/hardware/mesa-v30'));
const size=1152,unit=size/384,mid=size/2,mm=320/309;
const views=['nw','se','ne','sw'],tiles=[],report=[];
const round=x=>+x.toFixed(3);
const mean=a=>a.reduce((s,n)=>s+n,0)/a.length;
const radial=Array.from({length:1440},(_,i)=>(i+.5)*Math.PI*2/1440);
const degrees=Math.PI/180;
const depth=r=>3.6+57.7*Math.pow(r/119,1.35);
const pivot=71.4+18*mm;
async function check(id){
  const part='mesa-v30-'+id, file=path.join(root,'hardware/art/parts',part+'.webp');
  const body=await sharp(path.join(root,'out/hardware/passes',part,'body.webp')).ensureAlpha().raw().toBuffer();
  const pixels=await sharp(file).ensureAlpha().raw().toBuffer();
  assert.equal(pixels.length,size*size*4);
  assert.equal(body.length,pixels.length);
  const tilt=id[0]==='n'?12*degrees:0, c=Math.cos(tilt),s=Math.sin(tilt);
  const yShift=z=>s*(pivot-z);
  const luminance=i=>pixels[i]*.2126+pixels[i+1]*.7152+pixels[i+2]*.0722;
  const level=(r,t,z=depth(r))=>{
    const x=Math.floor(mid+unit*r*Math.sin(t));
    const y=Math.floor(mid+unit*(yShift(z)-c*r*Math.cos(t)));
    return luminance(4*(y*size+x));
  };
  let gap=0,bleed=0,hot=0,peak=0;
  for(let y=0;y<size;y++)for(let x=0;x<size;x++){
    const i=4*(size*y+x),dx=(x+.5-mid)/unit,dy=(y+.5-mid)/unit;
    // The gasket projects further up than the metal on the tilted pair.
    const r=Math.hypot(dx,(dy-yShift(63))/c);
    const gasket=Math.hypot(dx,(dy-yShift(71.4))/c);
    if(r<159.3&&body[i+3]!==255)gap++;
    if(r>160.7&&gasket>159.5&&body[i+3]!==0)bleed++;
    // The sealing compound can reflect a narrow white strip. Bare
    // metal in this area is also bright in the unlit pigment pass.
    if(r<145){
      peak=Math.max(peak,luminance(i));
      if(body[i]>118||luminance(i)>195)hot++;
    }
  }
  const levels=Array.from({length:117},(_,r)=>mean(radial.map(t=>level(r,t))));
  const rings=levels.map((_,i)=>i).filter(i=>i>68&&i<115&&levels[i]>=levels[i-1]&&levels[i]>levels[i+1]);
  const cap=mean(radial.map(t=>level(20,t,depth(31)+7)));
  const paper=mean(levels.slice(51,66));
  const leadAngles=id[1]==='w'?[39,127]:[-141,-53];
  const leads=leadAngles.map(a=>{
    const trace=t=>mean(Array.from({length:9},(_,j)=>level(35+j,t*degrees)));
    const flank=mean([trace(a-9),trace(a+9)]);
    const dark=Math.min(...Array.from({length:13},(_,j)=>trace(a+(j-6)*.5)));
    return round(flank-dark);
  });
  // Recover the centre of the seam from the rendered pixels, independently
  // of the geometric projection. The darkest top and bottom points bound it.
  const seam=sign=>Array.from({length:111},(_,j)=>{
    const y=mid+sign*(j+35);
    const value=mean(Array.from({length:23},(_,k)=>luminance(4*(y*size+mid+k-11))));
    return {y,value};
  }).reduce((a,b)=>a.value<b.value?a:b).y;
  const top=seam(-1),bottom=seam(1);
  const shift=(bottom+top+1)/2-mid,capMM=round((bottom-top)/(unit*mm*c));
  const expected=round(yShift(depth(31)+1)*unit);
  report.push({part,bytes:fs.statSync(file).size,gap,bleed,hot,peak:round(peak),shift,expected,capMM,
    cap:round(cap),paper:round(paper),rings,leads});
  const tile=await sharp(file).resize(576).flatten({background:'#262423'}).png().toBuffer();
  tiles.push({input:tile,left:id[1]==='w'?0:576,top:id[0]==='n'?0:576});
}
(async()=>{
  fs.mkdirSync(out,{recursive:true});
  for(const id of views)await check(id);
  console.log(report);
  fs.writeFileSync(path.join(out,'mesa-v30.json'),JSON.stringify(report,null,2)+'\n');
  await sharp({create:{width:size,height:size,channels:3,background:'#262423'}}).composite(tiles).png()
    .toFile(path.join(out,'mesa-v30.png'));
  for(const row of report){
    assert(row.gap===0&&row.bleed===0&&row.hot===0,row.part+' rim');
    assert(Math.abs(row.expected-row.shift)<3&&Math.abs(row.capMM-60)<3,row.part+' dust cap');
    assert(row.rings.length===8&&row.paper>row.cap&&row.leads.every(x=>x>8),row.part+' cone');
  }
})().catch(err=>{console.error(err);process.exitCode=1;});
