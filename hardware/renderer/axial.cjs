// Orthographic studio camera for the end-address microphones.
// Use the project side atlases as albedo/finish maps for swept profiles.
// The plugged end is closer to the viewer. Keep the diaphragm on the
// measured acoustic coordinate, even when the stand changes sides.
const sharp=require('sharp');
const path=require('node:path');
const assert=require('node:assert/strict');
const out=path.join(__dirname,'../art/stock');
const maps=path.join(__dirname,'../art/mics');
const tweed=path.join(__dirname,'../../collections/tweed-custom/art/mics');
const {abs,floor,max,min,round,pow,sqrt}=Math;
const sat=x=>min(1,max(0,x));
const ease=x=>sat(x)*sat(x)*(3-2*sat(x));
const mix=(a,b,k)=>a+(b-a)*k;
const settings=[
 // id, atlas root, diaphragm, lip, depth profile, exponent
 ['dynamic-57',tweed,.103,247,1,2.035],
 ['vintage-dynamic-20',maps,.149,296,1,2.015],
 ['condenser-84',maps,.103,250,1,2],
 ['dynamic-421',maps,.155,294,.785,2.84],
 ['dynamic-441',maps,.126,319,.816,4.22]
];
const cos=.74,sin=sqrt(1-cos*cos);
async function bake([name,root,axis,barrel,depth,sides]){
 const {data:tex,info:{width:w,height:h}}=await sharp(path.join(root,name+'.webp'))
   .ensureAlpha().raw().toBuffer({resolveWithObject:true});
 assert.equal(w,348);
 assert.equal(h,140);
 const pivot=axis*w,d=5;
 const rgba=Buffer.alloc(w*h*d*d*4);
 const zmap=new Float32Array(w*h*d*d).fill(-1e6);
 const stride=w*d;
 const shape=[];
 for(let i=0;i<w;i++){
   let lo=h,hi=0;
   for(let j=0;j<h;j++){
     const a=tex[4*(j*w+i)+3];
     if(a<31)continue;
     lo=min(lo,j+1-a/255);
     hi=max(hi,j+a/255);
   }
   shape.push({r:max(0,(hi-lo)*.5),cy:hi>lo?(lo+hi)*.5:70});
 }
 const at=(u,k)=>{
   const a=floor(u),f=u-a;
   return mix(shape[a][k],shape[a+1][k],f);
 };
 // Rasterise the near half and the curved back edge. Forward coverage
 // is interpolated per scanline with a z test for the shoulder lip.
 for(let j=0;j<h*d;j++){
   const y=(j+.5)/d;
   let prev;
   for(let n=16*d;n<=(barrel+2)*d;n++){
     const u=n/d,r=at(u,'r'),cy=at(u,'cy');
     const Y=y-cy;
     if(!r||abs(Y)>r){prev=undefined;continue;}
     const q=Y/r;
     const flat=ease((barrel-u)/24);
     const p=mix(2,sides,flat),b=mix(1,depth,flat);
     const Z=b*r*pow(1-pow(abs(q),p),1/p);
     const x=pivot+(u+.5-pivot)*cos-Z*sin;
     const z=(u+.5-pivot)*sin+Z*cos;
     const X=x*d-.5;
     if(prev){
       const left=max(0,Math.ceil(min(X,prev.X))),right=min(stride-1,floor(max(X,prev.X)));
       for(let i=left;i<=right;i++){
         const t=sat((i-prev.X)/(X-prev.X||1));
         const pos=j*stride+i,dist=mix(prev.z,z,t);
         if(dist<=zmap[pos])continue;
         zmap[pos]=dist;
         const sx=u-(1-t)/d;
         const sy=y-.5-.17*q*b*(1-q*q);
         const ix=floor(sx),iy=floor(sy);
         const fx=sx-ix,fy=sy-iy;
         const o=4*(iy*w+ix);
         const sample=k=>mix(mix(tex[o+k],tex[o+k+4],fx),mix(tex[o+k+4*w],tex[o+k+4*w+4],fx),fy);
         const roll=sat((at(sx-.29,'r')-at(sx+.29,'r'))/.67);
         const gain=1+.049*cos*q-.043*flat-.107*roll+.08*pow(abs(q),9);
         for(let c=0;c<3;c++)rgba[4*pos+c]=min(255,round(sample(c)*gain+roll*4));
         rgba[4*pos+3]=255;
       }
     }
     prev={X,z};
   }
   // The metal connector overlaps this ferrule. Fill its recessed end
   // face so even its silhouette stays machined at very large scale.
   const lip=barrel+2,edge=at(lip,'r'),dy=y-at(lip,'cy');
   if(abs(dy)<edge&&prev){
     const x0=pivot+(lip+.5-pivot)*cos;
     const span=sqrt(edge*edge-dy*dy)*sin;
     const low=round((x0-span)*d),high=round((x0+span)*d);
     for(let i=low;i<=high;i++){
       const x=(i+.5)/d;
       const pos=j*stride+i;
       const r=sqrt(((x-x0)/sin)**2+dy*dy)/edge;
       const v=27+66*ease((r-.78)/.17)-29*ease((r-.955)*21)+11*(x-x0)/edge;
       rgba[4*pos]=round(v*1.065);
       rgba[4*pos+1]=round(v);
       rgba[4*pos+2]=round(v*.924);
       rgba[4*pos+3]=255;
     }
   }
 }
 const target=path.join(out,'axial-'+name+'.webp');
 const info=await sharp(rgba,{raw:{width:w*d,height:h*d,channels:4}}).resize(w*2,h*2)
   .webp({quality:96,alphaQuality:100,effort:5}).toFile(target);
 console.log(name,info.size);
}
(async()=>{
 const requested=process.argv.slice(2);
 assert(requested.every(name=>settings.some(([id])=>id===name)),'Unknown axial microphone');
 for(const cfg of settings)if(!requested.length||requested.includes(cfg[0]))await bake(cfg);
})().catch(err=>{console.error(err);process.exitCode=1;});
