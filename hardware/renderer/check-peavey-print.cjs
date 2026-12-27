// Compare the projected silhouette (never the shadow) to actual ink pixels
// from the active drawing. Distances are in faceplate units at 1600 px wide.
// Each interpolated pose uses the union of the two source coverage masks.
const sharp=require('sharp');
const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');
const profiles=require('./finishes.json');
const root=path.resolve(__dirname,'../..');
const s=profiles.rail.side;
const round=n=>+n.toFixed(3);
function distanceField(body,frame){
  const area=new Float32Array(s*s);
  const at=(x,y)=>(y+(frame>>3)*s)*s*8+x+(frame&7)*s;
  for(let y=0;y<s;y++){
    let d=2*s;
    for(let x=0;x<s;x++){
      d=body[at(x,y)]>=128?0:d+1;
      area[y*s+x]=d;
    }
    d=2*s;
    for(let x=s-1;x>=0;x--){
      d=Math.min(area[y*s+x],d+1);
      area[y*s+x]=d*d;
    }
  }
  // Squared Euclidean distance using the lower envelope of parabolas.
  const z=new Float64Array(s+1),v=new Int32Array(s),f=new Float64Array(s);
  for(let x=0;x<s;x++){
    for(let y=0;y<s;y++)f[y]=area[y*s+x]+y*y;
    let k=0;
    v[0]=0;z[0]=-Infinity;z[1]=Infinity;
    for(let y=1;y<s;y++){
      let cut=(f[y]-f[v[k]])/(2*(y-v[k]));
      while(cut<=z[k]){
        --k;cut=(f[y]-f[v[k]])/(2*(y-v[k]));
      }
      v[++k]=y;z[k]=cut;z[k+1]=Infinity;
    }
    k=0;
    for(let y=0;y<s;y++){
      while(z[k+1]<y)k++;
      area[y*s+x]=Math.sqrt(f[v[k]]+y*y-2*v[k]*y);
    }
  }
  return area;
}
async function inspect(out,{clip,width,centres,span}){
  const pixels=await sharp(path.join(out,'ink.png')).greyscale().raw().toBuffer({resolveWithObject:true});
  const body=await sharp(path.join(root,'out/hardware/passes/rail/body.webp')).extractChannel('alpha').raw().toBuffer();
  const fields=Array.from({length:64},(_,i)=>distanceField(body,i));
  const summary=[];
  const k=pixels.info.width/width,step=s/span;
  for(const [cx,cy] of centres){
    const ink=[];
    for(let y=0;y<pixels.info.height;y++){
      const dy=clip[1]+(y+.5)/k-cy;
      for(let x=Math.floor((cx-48-clip[0])*k);x<(cx+48-clip[0])*k;x++){
        if(pixels.data[y*pixels.info.width+x]<128)continue;
        const dx=clip[0]+(x+.5)/k-cx;
        if(dx*dx+dy*dy<48*48)ink.push([dx,dy]);
      }
    }
    assert(ink.length>=340,'Scale ink missing '+cx+' '+ink.length);
    const scans=[];
    for(let angle=-140;angle<=140;angle++){
      const u=(angle+180+(Math.round(cx)-754)*.021)*64/360;
      const a=fields[Math.floor(u)%64],b=fields[Math.ceil(u)%64];
      const co=Math.cos(angle*Math.PI/180)*step,si=Math.sin(angle*Math.PI/180)*step;
      let gap=Infinity,closest;
      for(const [x,y] of ink){
        const index=Math.floor(y*co-x*si+s/2)*s+Math.floor(x*co+y*si+s/2);
        const d=Math.min(a[index],b[index]);
        if(d<gap){gap=d;closest=[round(cx+x),round(cy+y)];}
      }
      scans.push({angle,closest,gap:round(gap/step)});
    }
    const nearest=scans.reduce((a,b)=>a.gap<=b.gap?a:b);
    summary.push({cx,cy,count:ink.length,nearest,scans});
  }
  fs.writeFileSync(path.join(out,'clearance.json'),JSON.stringify(summary,null,2));
  console.log('Clearance',summary.map(i=>[i.cx,i.nearest.angle,i.nearest.gap]));
  assert.equal(summary.length,9);
  assert(summary.every(r=>r.nearest.gap>=2.64),'Check clearance');
}
module.exports=inspect;
