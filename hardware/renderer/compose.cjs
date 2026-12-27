// Identical RGBA math in the light table and the offline texture compiler.
const clamp=x=>Math.max(0,Math.min(x,1));
const byte=x=>Math.round(clamp(x)*255);
function compose(planes,{index,shadow,highlight,tint}) {
  const [cast,body,print,light]=planes;
  const out=new Uint8ClampedArray(body.length);
  for(let i=0;i<out.length;i+=4) {
    const coverage=body[i+3]/255;
    const shade=clamp(cast[i+3]/255*shadow)*(1-coverage);
    const alpha=coverage+shade;
    if(alpha<1/510) continue;
    const marker=clamp(index*print[i+3]/255);
    const glow=highlight*(1-marker*.96);
    for(let c=0;c<3;c++) {
      const px=i+c;
      const base=clamp(body[px]*tint[c]/255);
      const lit=base+(1-base)*clamp(light[px]*glow/255);
      const value=lit+(print[px]/255-lit)*marker;
      out[px]=byte((coverage*value+shade*cast[px]/255)/alpha);
    }
    out[i+3]=byte(alpha);
  }
  return out;
}

module.exports={compose};
