// The studio stores 97 projected reliefs in spindle coordinates. The higher
// frequency detail follows the continuous shaft angle. The view of the side,
// shadows and reflections is independently integrated between optical samples.
type Screen = CanvasRenderingContext2D;
type Plane = {ctx:Screen; image:HTMLImageElement; width:number; height:number; cols:number};
function plane(ctx:Screen,image:HTMLImageElement,cols:number):Plane{
 return {ctx,image,cols,width:ctx.canvas.width,height:ctx.canvas.height};
}
export function preparePitch(node:HTMLSpanElement){
 const screen=(s:string)=>node.querySelector<HTMLCanvasElement>(s)!.getContext('2d')!;
 const source=(id:string)=>node.querySelector<HTMLImageElement>('[data-atlas='+id+']')!;
 // All light separation is baked by the authoring tool. File-backed surfaces
 // can render these textures without reading from a browser canvas.
 return {
  node,
  rim:plane(screen('.ps-mould'),source('wing'),10),
  glints:plane(screen('.ps-glint'),source('shine'),10),
  slope:plane(screen('.ps-ao'),source('occlusion'),7),
  last:-1
 };
}
type Optics=ReturnType<typeof preparePitch>;
function blend(p:Plane,value:number){
 const {ctx,image,width:w,height:h,cols}=p;
 const lo=Math.floor(value),f=value-lo;
 function cell(i:number,t:number){
  ctx.globalAlpha=t;
  ctx.drawImage(image,i%cols*w,Math.floor(i/cols)*h,w,h,0,0,w,h);
 }
 ctx.clearRect(0,0,w,h);
 ctx.globalCompositeOperation='source-over';
 cell(lo,1-f);
 if(f>0){
  // Lighter interpolates premultiplied pixels without a dark ring at the lip.
  ctx.globalCompositeOperation='lighter';
  cell(lo+1,f);
 }
 ctx.globalAlpha=1;
 ctx.globalCompositeOperation='source-over';
}
export function paintPitch(plate:Optics,angle:number){
 const k=Math.max(0,Math.min(96,(angle+135)*96/270));
 if(k===plate.last)return;
 if(![plate.rim,plate.glints,plate.slope].every(p=>p.image.complete && p.image.naturalWidth))return;
 blend(plate.rim,k);
 blend(plate.slope,k/2);
 blend(plate.glints,k);
 plate.last=k;
 plate.node.dataset.ready='true';
 plate.node.dataset.phase=k.toFixed(5);
}
