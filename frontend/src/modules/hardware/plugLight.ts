import { axialCos, axialSin, type LeadPose } from './lead';
import { clamp } from '../../shared/clamp';

// Longitudinal section of a female microphone plug. The metal jaw passes
// under the microphone lip. Each bead on the relief has a small bevel.
type Stop=[x:number,r:number];
const shell:Stop[]=[
  [-3.35,8.35],[-2.65,8.6],[-.4,8.6],[0,9.52],[.35,9.85],
  [2,9.85],[2.43,9.62],[2.88,9.8],[5.3,9.8],[5.81,10.06],[6.3,10.2],
  [24.5,10.2],[25,10],[25.16,9.5],[25.65,9.75],[26.5,10.13],[28.42,10.13],
  [28.85,9.83],[29,9.2],[29.5,9.14],[30.1,10.5],[30.46,10.62],
  [34,10.62],[34.55,9.8],[36,9.8],[36.3,10.06],[44.5,10.06],
  [45.1,9.9],[45.7,9.16],[46,7.53],[46.9,7.4],[47.4,8.15],
  [48.35,8.15],[48.83,6.42],[49.75,6.42],[50.2,7.66],[51.55,7.57],
  [52,5.91],[52.75,5.91],[53.15,7.27],[54.44,7.22],[54.83,5.7],
  [55.78,5.7],[56.1,6.88],[57.38,6.85],[57.76,5.42],[58.6,5.42],
  [59.24,6.52],[61.5,6.49],[62.35,6.3],[62.81,5.73],[63,4.4]
];
const step=(u:number)=>Math.max(0,Math.min(1,u));
const spec=(v:number)=>Math.exp(-v*v);
const noise=(x:number,y:number)=>{
  const t=(Math.imul(x,1419817)+Math.imul(y,354596357))|0;
  return ((Math.imul(t^(t>>>11),124569875)>>>8)&1023)/1023-.5;
};

const density=4;
const frames=new WeakMap<HTMLCanvasElement,ImageData>();
function project(canvas:HTMLCanvasElement,width:number,height:number){
  const w=Math.ceil(width*density),h=Math.ceil(height*density);
  if(canvas.width!==w)canvas.width=w;
  if(canvas.height!==h)canvas.height=h;
  const target=canvas.getContext('2d')!;
  let frame=frames.get(canvas);
  if(!frame||frame.width!==w||frame.height!==h){
    frame=target.createImageData(w,h);
    frames.set(canvas,frame);
  }
  return {target,frame};
}

// One shared longitudinal section. Preserve the brush marks and grooves in
// object space. Only the world-space key and its softbox move across them.
const stride=9;
// A ray projects each ring of the turned connector to an ellipse. Sweep
// from the microphone to the viewer, keeping the nearest visible station.
// There are only two camera angles and both tables are cached.
function endView(width:number,height:number){
  const values=new Float32Array(width*height).fill(-10);
  let stop=1;
  for(let n=0;n<=1328;n++){
    const x=-3.35+(63+3.35)*n/1328;
    while(stop<shell.length-1 && shell[stop][0]<x)stop++;
    const [xa,ra]=shell[stop-1], [xb,rb]=shell[stop];
    const radius=ra+(rb-ra)*(x-xa)/(xb-xa);
    const mid=66+(x-62)*axialCos;
    for(let j=0;j<height;j++){
      const y=(j+.5)/density-14.5;
      const latch=x>4 && x<18.4 && y<-.63*radius && y> -11.9+Math.abs(x-12)*.077;
      const r=latch?11.9:radius;
      if(Math.abs(y)>r)continue;
      const half=axialSin*Math.sqrt(r*r-y*y);
      const left=Math.max(0,Math.ceil((mid-half)*density-.5));
      const right=Math.min(width,Math.floor((mid+half)*density-.5)+1);
      if(right>left)values.fill(x,j*width+left,j*width+right);
    }
  }
  return values;
}
function machineShell(angled=false,bore=0){
  const width=70*density,height=29*density;
  const samples=new Float32Array(width*height*stride);
  const sweep=angled ? endView(width,height) : undefined;
  let count=0;
  for(let j=0;j<height;j++){
    const y=(j+.5)/density-14.5;
    const curve=Math.sqrt(Math.max(0,1-(y/10.4)**2));
    let cut=1;
    for(let i=0;i<width;i++){
      const index=(j*width+i)*4;
      const x=sweep?sweep[j*width+i]:(i+.5)/density-3.85+.9*curve;
      if(x<shell[0][0]||x>shell[shell.length-1][0])continue;
      if(sweep)while(cut>1 && shell[cut-1][0]>x)cut--;
      while(cut<shell.length-1 && shell[cut][0]<x)cut++;
      const [x0,r0]=shell[cut-1],[x1,r1]=shell[cut];
      const slope=(r1-r0)/(x1-x0);
      let r=r0+slope*(x-x0);
      const latch=x>4 && x<18.4 && y<-.63*r && y> -11.9+Math.abs(x-12)*.077;
      if(latch)r=11.9;
      if(Math.abs(y)>r+.3)continue;
      const u=clamp(y/r,-1,1),nz=Math.sqrt(1-u*u);
      const brush=noise(j,4)*2+noise(i,j);
      const metal=x<28.75;
      const knurl=x>=36.5&&x<44.8;
      const groove=knurl ? Math.sin(Math.asin(u)*25.5)*.09:0;
      const normal=u+.023*brush+groove;
      const axial=-slope*1.3;
      const inv=1/Math.sqrt(1+axial*axial);
      const grain=1+noise(i,j)*.1+noise(j,137)*.037;
      let base:number,keyGain:number,polish=0;
      if(latch){
        const ridge=x<8.7 ? 1 : Math.sin((x-8.7)*3.95);
        base=(52+43*ridge+58*spec((y+10.98)/.5)+36*spec((x-4.25)/.38))*
          (y> -8.13 ? .38:1);
        keyGain=0;
      }else if(metal) {
        const rolloff=1/(1+Math.abs(axial)*1.3);
        const ring=(x<0 || (x>25&&x<25.65))?.42:x<3?.69:1;
        const shadow=x<17 ? 1-.77*spec((y+5.88)/1.07)*step((x-3)/1.15):1;
        const factor=grain*ring*shadow*(.61+.39*step((x+3)/5.5));
        polish=factor*rolloff;
        base=factor*31+polish*(52*spec((normal-.83)/.085)+
          29*spec((normal-.18)/.21)-44*spec((normal-.52)/.196)+67*spec((normal+.89)/.09));
        keyGain=factor*65;
      }else{
        const notch=knurl ? .84+.16*Math.cos(Math.asin(u)*25.5):1;
        const lift=.61+step((r-5.8)/2.75)*.39;
        const factor=grain*notch*lift*((x>30.45&&x<34.1)?1.53:1);
        base=factor*(10+33*spec((normal+.47)/.145)*inv+6*spec((u-.71)/.09));
        keyGain=factor*(31+29*step(axial));
      }
      samples[count++]=index;
      samples[count++]=angled ? (axial*axialCos-nz*axialSin)*inv : axial*inv;
      samples[count++]=normal*inv;
      samples[count++]=.72*(angled ? axial*axialSin+nz*axialCos : nz)*inv;
      samples[count++]=base;
      samples[count++]=keyGain;
      samples[count++]=polish;
      samples[count++]=normal+.43-.09*axial;
      let coverage=step(.5+(r-Math.abs(y))*1.65);
      // A slanted socket has an annular grommet, not a closed end cap.
      // The cylindrical jacket is another layer and begins inside this hole.
      if(bore && Math.abs(y)<bore){
        const edge=66.54-(angled?axialSin:.065)*Math.sqrt(bore*bore-y*y);
        coverage*=step(.5+(edge-(i+.5)/density)*density);
      }
      samples[count++]=metal ? coverage:-coverage;
    }
  }
  return samples.slice(0,count);
}

// Sample the specular response at a resolution above the display's precision.
const fittings=new Map<number,Float32Array>();
const viewAngles=new WeakMap<HTMLCanvasElement,number>();
const cardLUT=Float32Array.from({length:4097},(_,i)=>{
  const u=(i-2048)/2048;
  return 102*spec(u/.19)+33*spec((u-.05)/.063);
});

export function lightPlug(outlet:HTMLCanvasElement,band:HTMLCanvasElement,pose:LeadPose,letter:string,folded=false){
  const ca=Math.cos(pose.angle),sa=Math.sin(pose.angle),sign=pose.sign;
  const a=-.52*ca-.43*sa,b=(.52*sa-.43*ca)*sign;
  const offset=.085*(sa*sign+ca);
  const {target,frame}=project(outlet,70,29);
  const data=frame.data;
  const angled=!!pose.axial;
  const profile=(angled?1:-1)*(1+(pose.bore??0));
  if(viewAngles.get(outlet)!==profile){
    data.fill(0);
    viewAngles.set(outlet,profile);
  }
  let plate=fittings.get(profile);
  if(!plate){
    plate=machineShell(angled,pose.bore);
    fittings.set(profile,plate);
  }
  for(let n=0;n<plate.length;n+=stride){
    const i=plate[n];
    const key=step(a*plate[n+1]+b*plate[n+2]+plate[n+3]);
    const cell=2048+Math.round(2048*(plate[n+7]+offset));
    const lum=plate[n+4]+plate[n+5]*key+plate[n+6]*(cell>=0&&cell<=4096?cardLUT[cell]:0);
    const coverage=plate[n+8], metal=coverage>0;
    data[i]=lum*(metal?1.044:.995);
    data[i+1]=lum;
    data[i+2]=lum*(metal?.92:1.027);
    data[i+3]=255*Math.abs(coverage);
  }
  target.putImageData(frame,0,0);
  if(folded)flagTape(band,pose,letter,offset);
  else wrapTape(band,pose,letter,offset);
}

// The collar adheres to a slightly tapered barrel. Its fibre, soft cut edge
// and very thin contact shadow stay with it as the microphone moves.
function wrapTape(band:HTMLCanvasElement,pose:LeadPose,letter:string,offset:number){
  const h=pose.tape+3,sign=pose.sign;
  const pad=pose.axial?Math.ceil(axialSin*pose.tape/2+1):0;
  const wrap=project(band,21+pad,h);
  const film=wrap.frame.data;
  const color=letter==='A'?[233,203,153]:[159,202,188];
  const taper=pose.taper;
  for(let j=0;j<wrap.frame.height;j++){
    const y=(j+.5)/density-wrap.frame.height/(2*density)+.075;
    const grain=noise(j,35)*.015;
    const seam=noise(j>>1,72)*.084+noise(j,11)*.047;
    const roll=y/(pose.tape*.5);
    const bow=Math.sqrt(Math.max(0,1-roll*roll));
    const relief=pose.axial?pose.tape*.5*axialSin*bow:.85*bow+roll*.31;
    const glint=.088*spec((roll+.48+offset)/.24);
    for(let i=0;i<wrap.frame.width;i++){
      const x=((i+.5)/density-10.5-pad+relief)/(pose.axial?axialCos:1);
      const k=(j*wrap.frame.width+i)*4;
      const radius=.5*(pose.tape-x*taper);
      const rim=radius-Math.abs(y);
      const edge=9-Math.abs(x)+seam;
      const coverage=step(.5+rim*1.6);
      if(!coverage||edge<=-1.42){film[k+3]=0;continue;}
      const v=y/radius;
      const tape=step(.5+edge*1.34);
      const contact=.53*step((edge+1.42)/1.55)*(x>0?1:.66);
      const shade=1-.46*(v+.07)**2-.15*v+glint;
      const fibre=noise(i,j)*.107+grain+noise(i>>2,j>>1)*.025;
      const fold=1+.1*spec((edge-.34)/.31)-.065*spec((edge-.94)/.61);
      const light=(shade+fibre)*fold*(.75+.25*step(rim/1.26));
      const alpha=tape+contact*(1-tape);
      for(let c=0;c<3;c++)film[k+c]=(color[c]*light*tape+12*contact*(1-tape))/alpha;
      film[k+3]=255*alpha*coverage;
    }
  }
  const text=wrap.target;
  text.putImageData(wrap.frame,0,0);
  text.setTransform(density,0,0,density,0,0);
  text.translate(10.03+pad-(pose.axial?pose.tape*.48*axialSin:0),h/2);
  if(pose.axial)text.scale(.86,.95);
  if(sign<0)text.scale(-1,1);
  // The B sleeve hangs almost vertically. Turn its identification stamp
  // on the tape once, then let it move with the actual barrel.
  text.rotate(sign<0?-.12:.12-Math.PI/2);
  text.font='750 15px "Segoe UI",sans-serif';
  text.fillStyle='#25221e';
  text.textAlign='center';
  text.fillText(letter,0,5.1);
}

// When a wrapped letter is only three pixels high, fold the end of the
// same piece of tape outward. Keep the unprinted end flush with the barrel.
function flagTape(band:HTMLCanvasElement,pose:LeadPose,letter:string,offset:number){
  const {target,frame}=project(band,16,40);
  const a=letter==='A';
  const base=a?[238,204,154]:[166,214,199];
  const {data,width,height}=frame;
  for(let j=0;j<height;j++)for(let i=0;i<width;i++){
    const y=(j+.5)/density-20;
    const x=(i+.5)/density-8-.034*y;
    const brush=noise(i,j)*.074+noise(i>>2,j)*.03;
    const fold=spec((y-1.6)/.92);
    const edge=6.52+.09*noise(j,67)-Math.abs(x);
    const end=14.16-y+.28*noise(i>>1,482)+x*(a?.07:-.063);
    const root=y+2.52-.062*x;
    const alpha=step(.5+Math.min(root,end,edge)*3.2);
    const at=(j*width+i)*4;
    if(!alpha){data[at+3]=0;continue;}
    const lum=.961+brush-.32*fold+.086*spec((y+.73)/1.01)
      -.21*spec((root-.33)/.61)-.118*spec((end-.47)/.41)
      +.032*spec((x+1.23+offset)/2.21)+offset*.43;
    for(let n=0;n<3;n++)data[at+n]=base[n]*lum;
    data[at+3]=alpha*255;
  }
  target.putImageData(frame,0,0);
  target.setTransform(density,0,0,density,0,0);
  target.translate(8.27,8.35+20);
  if(pose.sign<0)target.scale(-1,1);
  target.rotate(pose.sign<0?-.086:.09-Math.PI/2);
  target.font='800 12px "Segoe UI",sans-serif';
  target.textAlign='center';
  target.fillStyle='#24201c';
  target.fillText(letter,0,4.14);
}
