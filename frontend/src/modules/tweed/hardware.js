import { loadHardwareFonts } from '../hardware/fonts';
// Tweed layouts keep their original print and use the shared motion and lighting.
import { HardwareLighting } from '../hardware/lighting';
import { bindLever } from '../hardware/detents';
import { bindSlider } from '../hardware/gesture';
import { finish } from './finish';
import { mountCasting } from './casting';
import registration from './parts.json';
const clamp = (x, lo, hi) => Math.min(hi, Math.max(lo, x));
const $ = (selector, root = document) => root.querySelector(selector);
const pct = n => n * 100 + '%';
const asset = path => '/factory/tweed-custom/' + path;

function node(tag, name, parent) {
  const el = document.createElement(tag);
  if (name) el.className = name;
  if (parent) parent.append(el);
  return el;
}

function photo(parent, file, css = '') {
  const img = node('img',css,parent);
  img.alt = '';
  img.draggable = false;
  img.src = asset(file);
  return img;
}

// Place a photographic part with its physical axis at the centre of its host.
function hardware(parent, type, span) {
  const [,x,y,w,h,ax,ay] = registration.parts[type];
  const {side} = registration;
  const clip = node('span','part '+type,parent);
  Object.assign(clip.style,{
    width:pct(w/span),height:pct(h/span),
    left:pct(.5+(x-ax)/span),top:pct(.5+(y-ay)/span)
  });
  const image = node('img','',clip);
  image.alt = '';
  image.draggable = false;
  image.src = '/factory/hardware/display/tweed/'+type+'.png';
  Object.assign(image.style,{width:pct(side/w),height:pct(side/h),left:pct(-x/w),top:pct(-y/h)});
  return clip;
}

const meters = {
  "compact": [
    {
      "text": "1/32",
      "index": 13
    },
    {
      "text": "1/16 T",
      "index": 11
    },
    {
      "text": "1/16",
      "index": 12
    },
    {
      "text": "1/8 T",
      "index": 8
    },
    {
      "text": "1/16 •",
      "index": 10
    },
    {
      "text": "1/8",
      "index": 9
    },
    {
      "text": "1/4 T",
      "index": 5
    },
    {
      "text": "1/8 •",
      "index": 7
    },
    {
      "text": "1/4",
      "index": 6
    },
    {
      "text": "1/2 T",
      "index": 2
    },
    {
      "text": "1/4 •",
      "index": 4
    },
    {
      "text": "1/2",
      "index": 3
    },
    {
      "text": "1/2 •",
      "index": 1
    },
    {
      "text": "1/1",
      "index": 0
    }
  ],
  "rack": [
    {
      "text": "1/32 T",
      "index": 2
    },
    {
      "text": "1/32",
      "index": 0
    },
    {
      "text": "1/16 T",
      "index": 5
    },
    {
      "text": "1/32 •",
      "index": 1
    },
    {
      "text": "1/16",
      "index": 3
    },
    {
      "text": "1/8 T",
      "index": 8
    },
    {
      "text": "1/16 •",
      "index": 4
    },
    {
      "text": "1/8",
      "index": 6
    },
    {
      "text": "1/4 T",
      "index": 11
    },
    {
      "text": "1/8 •",
      "index": 7
    },
    {
      "text": "1/4",
      "index": 9
    },
    {
      "text": "1/2 T",
      "index": 14
    },
    {
      "text": "1/4 •",
      "index": 10
    },
    {
      "text": "1/2",
      "index": 12
    },
    {
      "text": "1/1 T",
      "index": 17
    },
    {
      "text": "1/2 •",
      "index": 13
    },
    {
      "text": "1/1",
      "index": 15
    },
    {
      "text": "1/1 •",
      "index": 16
    }
  ]
};
const modeNames = ['ST','LR','MONO','LCR','DBL'];

class Surface {
  constructor(model, state, host, notify, text) {
    this.text = text;
    this.model = model;
    this.width = model.w;
    this.height = model.h;
    this.state = state;
    this.notify = notify;
    this.listeners = [];
    this.print = [];
    this.root = node('div','device '+model.kind+' '+model.id,host);
    this.root.dataset.id = model.id;
    this.root.style.aspectRatio = this.width+'/'+this.height;
    this.root.role = 'group';
    this.root.setAttribute('aria-label',model.name);
    const enclosure=node('div','enclosure',this.root);
    enclosure.dataset.layer='enclosure';
    mountCasting(enclosure,model,asset(model.body));
    this.lighting=new HardwareLighting();
    this.release=[];
  }
  // Coordinates use the unscaled faceplate. The light, print and shaft layers never share rotation.
  place(el,x,y,w,h=w) {
    Object.assign(el.style,{
      position:'absolute',left:pct((x-w/2)/this.width),top:pct((y-h/2)/this.height),
      width:pct(w/this.width),height:pct(h/this.height)
    });
    this.root.append(el);
    return el;
  }
  label(x,y,str,size,cls='',attrs='') {
    this.print.push(`<text class="${cls}" x="${x}" y="${y}" font-size="${size}" ${attrs}>${str}</text>`);
  }
  line(x1,y1,x2,y2,weight,cls='') {
    this.print.push(`<path class="${cls}" d="M${x1} ${y1}L${x2} ${y2}" stroke-width="${weight}" stroke="currentColor"/>`);
  }
  mount() {
    this.root.insertAdjacentHTML('beforeend',`<svg class="print" data-layer="print" aria-hidden="true" viewBox="0 0 ${this.width} ${this.height}" xmlns="http://www.w3.org/2000/svg">${this.print.join('')}</svg>`);
    this.refresh();
  }
  // Controls are rendered in mounting order. A fixed parameter needs no
  // redraw during an unrelated gesture. Dynamic bindings (tempo sync and
  // time subdivision) continue to read the complete state on every change.
  watch(key, render) {
    if (!key) {
      this.listeners.push(render);
      return;
    }
    let previous, mounted = false;
    this.listeners.push(state => {
      if (mounted && previous === state[key]) return;
      mounted = true;
      previous = state[key];
      render(state);
    });
  }
  refresh() { for (const fn of this.listeners) fn(this.state); }
  set(patch, hint='') {
    Object.assign(this.state,patch);
    this.refresh();
    this.notify(hint);
    this.root.dispatchEvent(new CustomEvent('tonecoil-change',{bubbles:true,detail:{
      model:this.model.id, changes:{...patch}
    }}));
  }
  key(key,label,cls,x,y,w,h=w) {
    const el = this.place(node('button','control '+cls),x,y,w,h);
    el.type='button';
    el.dataset.key=key;
    el.dataset.layer=cls==='dial'?'knob':cls==='fader-track'?'fader':cls==='jack'?'socket':cls==='pad'?'pedal':'switch';
    el.setAttribute('aria-label',label);
    el.addEventListener('dragstart',e=>e.preventDefault());
    // A quick tap after panning can lose its synthetic click on touch screens.
    // Only the switches and jacks use this path. Drags keep their pointer capture.
    if(['jack','foot','pad','bpm','meter'].includes(cls)){
      el.addEventListener('touchend',e=>{
        if(!e.cancelable||e.touches.length||e.changedTouches.length!==1)return;
        const point=e.changedTouches[0];
        e.preventDefault();
        if(el.contains(this.root.getRootNode().elementFromPoint(point.clientX,point.clientY)))el.click();
      },{passive:false});
    }
    return el;
  }
  press(key,label,cls,x,y,w,h=w) {
    label=this.text.label(key,label);
    const button=this.key(key,label,cls,x,y,w,h);
    button.addEventListener('click',()=>{
      const next=!this.state[key];
      const value=next && key==='sync'?this.model.notes[this.state.division]:this.text.state(key,next);
      this.set({[key]:next},label+' · '+value);
    });
    this.watch(key,s=>button.setAttribute('aria-pressed',String(!!s[key])));
    return button;
  }
  toggle(key,label,x,y,size,top,bottom,reverse=false,mini=false) {
    label=this.text.label(key,label);
    const el=this.key(key,label,'lever',x,y,size*1.35,size*1.61);
    const move=this.lighting.lever(el,mini);
    let held=false;
    this.release.push(bindLever(el,{
      read:()=>({value:Number(!!this.state[key]),count:2,top:reverse?0:1}),
      preview:n=>{
        held=n!==undefined;
        const tilt=n??Number(!!this.state[key]);
        move(reverse?1-tilt:tilt,held);
      },
      change:n=>{
        const text=n && key==='sync' ? this.model.notes[this.state.division]
          : key==='first' ? this.text.channel(n?top:bottom) : this.text.state(key,!!n);
        this.set({[key]:!!n},label+' · '+text);
      }
    }));
    this.watch(key,s=>{
      el.setAttribute('aria-pressed',String(!!s[key]));
      if(!held)move(!!s[key]!==reverse);
    });
    return el;
  }
  light(key,x,y,size,jewel=false){
    const lens=this.place(node('span',jewel?'lens jewel':'lens indicator'),x,y,size);
    lens.dataset.layer='indicators';
    hardware(lens,jewel?'pilot':'diode',jewel?560:420);
    if(jewel)hardware(lens,'pilot',560).classList.add('unlit');
    this.watch(key,s=>lens.classList.toggle('on',!!s[key]));
    return lens;
  }
  slider(key,label,cls,x,y,w,h,settings) {
    const button=this.key(key,this.text.label(key,label),cls,x,y,w,h);
    button.setAttribute('role','slider');
    button.setAttribute('aria-orientation','vertical');
    const config=typeof settings==='function' ? settings : ()=>settings;
    const current=()=>{
      const p=config(this.state);
      const id=p.key||key;
      return {...p,id,value:this.state[id]};
    };
    const valueText=({format,value,step,unit})=>this.text.amount(
      format?format(value):value.toFixed(step<.1?2:step<1?1:0)+(unit||''));
    const describe=()=>{
      const c=current();
      return this.text.label(c.id,label)+' · '+valueText(c);
    };
    // The hand can move a potentiometer or a fader between two displayed
    // values. Only publish the usual quantized parameter to the host.
    const travel={};
    const setTo=(raw,dragging=false)=>{
      const c=current();
      const value=+clamp(c.min+Math.round((raw-c.min)/c.step)*c.step,c.min,c.max).toFixed(5);
      if(dragging&&!c.cycle&&c.id===key)travel.position=clamp(raw,c.min,c.max);
      if (value!==c.value) this.set({[c.id]:value});
      else if(dragging)travel.draw?.();
    };
    this.watch(typeof settings==='function'?null:key,()=>{
      const cur=current();
      const name=this.text.label(cur.id,label);
      if(button.getAttribute('aria-label')!==name)button.setAttribute('aria-label',name);
      for (const [k,v] of Object.entries({min:cur.min,max:cur.max,now:cur.value,text:valueText(cur)}))
        if(button.getAttribute('aria-value'+k)!==String(v))button.setAttribute('aria-value'+k,String(v));
    });
    const restore=()=>{
      const c=current();
      setTo(this.defaults[c.id]);
    };
    this.release.push(bindSlider(button,{
      read:()=>{const c=current();return {...c,tick:c.tick||c.step,arc:cls==='dial'?(c.arc||270):undefined}},
      change:(value,dragging,raw)=>setTo(dragging?raw:value,dragging),
      reset:restore,
      describe:()=>this.notify(describe()),
      finish(){
        if(travel.position===undefined)return;
        travel.position=undefined;
        travel.draw?.(48);
      }
    }));
    return {button,current,travel};
  }
  dial(key,label,x,y,size,settings,style) {
    const {button,current,travel}=this.slider(key,label,'dial',x,y,size,size,settings);
    const rotor=node('span','rotor '+style,button);
    const dial=this.lighting.part(rotor,style);
    let lastId;
    travel.draw=duration=>{
      const c=current();
      const raw=c.id===key?travel.position:undefined;
      const fraction=((raw??c.value)-c.min)/(c.max-c.min);
      const angle=(fraction-.5)*(c.arc||270);
      const stepChange=c.cycle||lastId!==c.id||c.id==='division';
      dial.degrees(angle,raw!==undefined?0:duration,!!stepChange);
      lastId=c.id;
      if(button.dataset.angle!==angle.toFixed(3))button.dataset.angle=angle.toFixed(3);
    };
    this.watch(typeof settings==='function'?null:key,()=>travel.draw());
    return button;
  }
}

// All curves are in the same design coordinates as the control plate.
// The endpoints sit on the rounded top or bottom return of each enclosure.
const headRoutes={
  champ:{top:29,bottom:854,outputs:[1074,1447]},
  deluxe:{top:28,bottom:795,lower:[1590,1775],upper:[1520,1614],angle:[48,49],upAngle:[-99,-109]},
  pro:{top:12,bottom:712,lower:[1962,2095],upper:[1800,1945],angle:[47,50],upAngle:[-105,-103]},
  twin:{top:4,bottom:717,outputs:[1646,1884,1870,2100]}
};
const loomCache=new Map();
const radians=degrees=>degrees*Math.PI/180;
const cubic=(a,b,c,d,t)=>{
  const u=1-t;
  return u*u*u*a+3*u*u*t*b+3*u*t*t*c+t*t*t*d;
};

function leadPath(model,column,input,x,y,w) {
  const route=headRoutes[model],horizontal=!!route.outputs,bottom=horizontal||input===1;
  const angle=horizontal?(input===1?116:64):(bottom?route.angle:route.upAngle)[column];
  const dx=Math.cos(radians(angle)),dy=Math.sin(radians(angle));
  const r=w*.124;
  const endY=(bottom?route.bottom-r:route.top+r)-y;
  const endX=(horizontal?route.outputs[2*column+input-1]:(bottom?route.lower:route.upper)[column])-x;
  const first=w*.793,last=w*(bottom?1.26:2.08);
  const ax=dx*first,ay=dy*first,bx=dx*last,by=dy*last;
  const cx=endX+(bottom?(column?11:15):44)*(dx<0?-1:1);
  const cy=endY*.71;
  const points=[];
  for(let i=0;i<=42;i++)points.push([cubic(ax,bx,cx,endX,i/42),cubic(ay,by,cy,endY,i/42)]);
  return {curve:points,angle,r};
}

// Orthographic cylinder sweep. Nearest points give the round silhouette
// and longitudinal coordinates for the interlaced cotton overbraid.
function wovenLead({curve,r}) {
  const scale=3;
  const x0=Math.floor(Math.min(...curve.map(p=>p[0]))-r-1);
  const y0=Math.floor(Math.min(...curve.map(p=>p[1]))-r-1);
  const width=Math.ceil(Math.max(...curve.map(p=>p[0]))-x0+r+1);
  const height=Math.ceil(Math.max(...curve.map(p=>p[1]))-y0+r+1);
  const canvas=document.createElement('canvas');
  const w=canvas.width=scale*width,h=canvas.height=scale*height;
  const ctx=canvas.getContext('2d');
  const data=ctx.createImageData(w,h);
  const nearest=new Float32Array(w*h).fill(Infinity);
  const surface=new Float32Array(w*h*3);
  const margin=r+.5;
  let length=0;
  for(let j=1;j<curve.length;j++){
    const [x,y]=curve[j-1],[x1,y1]=curve[j];
    const ux=x1-x,uy=y1-y,n=Math.hypot(ux,uy);
    const xMin=Math.max(0,Math.floor((Math.min(x,x1)-x0-margin)*scale));
    const xMax=Math.min(w,Math.ceil((Math.max(x,x1)-x0+margin)*scale));
    const yMin=Math.max(0,Math.floor((Math.min(y,y1)-y0-margin)*scale));
    const yMax=Math.min(h,Math.ceil((Math.max(y,y1)-y0+margin)*scale));
    for(let row=yMin;row<yMax;row++)for(let col=xMin;col<xMax;col++){
      const vx=(col+.5)/scale+x0-x,vy=(row+.5)/scale+y0-y;
      const t=clamp((ux*vx+uy*vy)/(n*n),0,1);
      const dx=vx-ux*t,dy=vy-uy*t,d2=dx*dx+dy*dy,i=row*w+col;
      if(d2>=nearest[i]||d2>margin*margin)continue;
      nearest[i]=d2;
      surface[i*3]=dx/r;
      surface[i*3+1]=dy/r;
      surface[i*3+2]=length+t*n;
    }
    length+=n;
  }
  for(let i=0;i<w*h;i++){
    const d=Math.sqrt(nearest[i])/r;
    if(d>1.02)continue;
    const nx=surface[i*3],ny=surface[i*3+1],along=surface[i*3+2];
    const nz=Math.sqrt(Math.max(0,1-d*d)),across=Math.atan2(nx,nz)*r;
    const key=Math.max(0,-nx*.54-ny*.6+nz*.59);
    const glint=Math.max(0,-nx*.43-ny*.29+nz*.854);
    const thread=Math.sin(2.4*along+1.97*across)*Math.sin(2.4*along-1.97*across);
    const weave=.5+.5*thread;
    const fleck=Math.max(0,Math.cos(along*1.17+across*1.26))**7;
    const seed=Math.imul(i^0x7b8c2f,0x45d9f3b);
    const grain=((seed^(seed>>>16))&255)/255-.5;
    const tucked=clamp((length-along+r*.86)/(r*3),.12,1);
    const lit=(13+23*key+34*glint**17+6*grain+key*(weave*19-9))*tucked;
    const cotton=fleck*(8+weave*18)*tucked;
    data.data.set([lit+cotton,lit*.977+cotton*.79,lit*.944+cotton*.49,255*clamp((1-d)*r*scale+.5,0,1)],i*4);
  }
  ctx.putImageData(data,0,0);
  return {x0,y0,width,height,url:canvas.toDataURL()};
}

function jackLead(ui,button,column,input,x,y,w) {
  const key=ui.model.id+'-'+column+'-'+input;
  const route=leadPath(ui.model.id,column,input,x,y,w);
  const plug=node('span','inserted',button);
  const strain=node('span','strain',plug);
  strain.dataset.layer='plug';
  strain.style.transform='rotate('+route.angle+'deg)';
  hardware(strain,'plug',508);
  let wire;
  return connected=>{
    if(!connected || wire)return;
    if(!loomCache.has(key))loomCache.set(key,wovenLead(route));
    const {x0,y0,width,height,url}=loomCache.get(key);
    wire=node('img','wire');
    wire.dataset.layer='cable';
    wire.alt='';
    wire.draggable=false;
    Object.assign(wire.style,{left:pct(.5+x0/w),top:pct(.5+y0/w),width:pct(width/w),height:pct(height/w)});
    wire.src=url;
    plug.prepend(wire);
  };
}

const heads = [
  {
    id:'champ', title:'Champ', body:'small.png', w:1774, h:887,
    knobs:[['volume','VOLUME',834]], power:451, lamp:619, channel:1033, jacks:[1258],pitch:152,
    inputs:['INSTRUMENTS']
  },
  {
    id:'deluxe',title:'Deluxe',body:'deluxe-deck.png',w:1903,h:826,
    knobs:[['tone','TONE',588],['instrument','INST. VOL',830],['mic','MIC. VOL',1072]],
    power:256,lamp:396,bridge:1251,channel:1392,jacks:[1530,1664],
    inputs:['INST.','MIC.']
  },
  {
    id:'pro',title:'Pro-Amp',w:2172,h:724,
    knobs:[['presence','PRESENCE',513],['bass','BASS',745],['treble','TREBLE',977],
           ['instrument','INST. VOL',1209],['mic','MIC. VOL',1441]],
    power:197,lamp:342,channel:1752,bridge:1610,jacks:[1885,2012],
    inputs:['INST.','MIC.']
  },
  {
    id:'twin',title:'Twin-Amp',body:'twin-deck.png',w:2172,h:724,
    knobs:[['presence','PRESENCE',510],['bass','BASS',736],['treble','TREBLE',962],
           ['bright','VOL. BRIGHT',1188],['normal','VOL. NORMAL',1414]],
    power:197,lamp:340,channel:1592,jacks:[1775,1977],pitch:99,
    inputs:['BRIGHT','NORMAL']
  }
].map(head=>({
  body:'chassis.png', ...head, kind:'amp',name:'Fender ’57 Custom '+head.title,
  render:buildHead
}));

function buildHead(ui) {
  const m=ui.model;
  const champ=m.id==='champ',deluxe=m.id==='deluxe';
  const y=champ?625:(deluxe?554:499);
  const row=champ?735:(deluxe?697:630);
  const top=champ?547:(deluxe?437:401);
  const legend=champ?30:28;
  const lever=(id,label,x,a,b,reverse=false)=>{
    ui.label(x,top,a,legend);
    ui.label(x,row,b,legend);
    ui.toggle(id,label,x,y,champ?93:90,a,b,reverse);
  };
  lever('power','Power',m.power,'OFF','ON',true);
  ui.light('power',m.lamp,y,champ?94:104,true);

  const radius=champ?94:(deluxe?97:92);
  const arc=264;
  for (const [key,label,x] of m.knobs) {
    for(let i=0;i<12;i++){
      const a=(-arc/2+i*arc/11)*Math.PI/180;
      ui.label(x+radius*Math.sin(a),y-radius*Math.cos(a),i+1,deluxe?29:26,'scale');
    }
    ui.label(x,row,label,legend);
    ui.dial(key,label,x,y,champ?147:(deluxe?154:144),{min:1,max:12,step:.01,tick:.25,arc},'vintage');
  }
  if(deluxe) lever('bridge','Bridge',m.bridge,'BRIDGE','SINGLE');
  if(champ) {
    const sw=ui.key('input','Input 1 / 2','lever',m.channel,y,125,155);
    const move=ui.lighting.lever(sw,false);
    let held=false;
    ui.label(m.channel,top,'2',legend);
    ui.label(m.channel,row,'1',legend);
    ui.release.push(bindLever(sw,{
      read:()=>({value:ui.state.input-1,count:2,top:1}),
      preview:value=>{
        held=value!==undefined;
        move(value??(ui.state.input-1),held);
      },
      change:value=>ui.set({input:value+1},ui.text.input(value+1))
    }));
    ui.watch('input',s=>{
      sw.setAttribute('aria-pressed',String(s.input===2));
      sw.setAttribute('aria-label',ui.text.input(s.input));
      if(!held)move(s.input===2);
    });
  } else {
    lever('first','Channel',m.channel,...m.inputs);
    if(!deluxe && m.bridge)lever('bridge','Bridge',m.bridge,'BRIDGE','SINGLE');
  }
  const numbers=(m.jacks[0]+(m.jacks[1]??m.jacks[0]))/2;
  for(const input of [2,1]){
    const cy=m.pitch?y:y+(input===2?-55:55);
    if(!m.pitch)ui.label(numbers,cy,input,legend);
    m.jacks.forEach((center,i)=>{
      const x=center+(m.pitch||0)*(input-1.5);
      if(m.pitch)ui.label(x,top,input,legend);
      const label=ui.text.channel(m.inputs[i])+' '+input;
      const size=champ?88:m.pitch?80:87;
      const button=ui.key('jack-'+i+'-'+input,label,'jack',x,cy,size);
      photo(button,'hardware/jack.webp','socket');
      const showLead=jackLead(ui,button,i,input,x,cy,size);
      button.addEventListener('click',()=>{
        ui.set(champ?{input}:{input,first:i===0},label);
      });
      ui.listeners.push(s=>{
        const chosen=s.input===input&&(champ||s.first===(i===0));
        if(button.getAttribute('aria-pressed')!==String(chosen)){
          showLead(chosen);
          button.setAttribute('aria-pressed',String(chosen));
        }
        button.classList.toggle('linked',!!s.bridge && s.input===input&&!chosen);
      });
    });
  }
  m.jacks.forEach((x,i)=>{
    ui.label(x,row,m.inputs[i],25);
  });
}

// Seven independently emissive bars per numeral, with a separate diagonal
// for the subdivision slash. The glass, mask and unit legends remain fixed.
const numberBars=['abcdef','bc','abdeg','abcdg','bcfg','acdfg','acdefg','abc','abcdefg','abcdfg'];
const bars={
  a:'M7 1h32l4 4-5 5H8L3 5Z',
  b:'M41 8l4-3v32l-4 4-5-5V13Z',
  c:'M41 43l4 4v32l-4-3-5-5V48Z',
  d:'M8 74h30l5 5-4 4H7l-4-4Z',
  e:'M5 43l5 5v23l-5 5-4 3V47Z',
  f:'M1 5l4 3 5 5v23l-5 5-4-4Z',
  g:'M10 38h26l4 4-5 4H11l-5-4Z'
};
function amberDisplay(ui,x,y) {
  const panel=ui.place(node('div','display'),x,y,350,137);
  const digits=node('span','digits',panel),units=node('small','units',panel);
  panel.insertAdjacentHTML('beforeend','<svg aria-hidden="true" class="led-glass" viewBox="0 0 350 137"></svg>');
  const glass=$('.led-glass',panel);
  let previous;
  ui.listeners.push(s=>{
    const value=s.sync?ui.model.notes[s.division]:String(Math.round(s.delayTime)).padStart(4,'0');
    if(value===previous)return;
    previous=value;
    digits.textContent=value;
    units.textContent=s.sync?'SYNC':'ms';
    panel.classList.toggle('clocked',s.sync);
    const [main,suffix]=value.split(' ');
    const width=main.length*59;
    const origin=28+(236-width)/2;
    const glyphs=Array.from(main,(digit,i)=>{
      const position='translate('+(origin+59*i)+' 27) skewX(-5)';
      if(digit==='/')return '<path class="lit" transform="'+position+'" d="M37 1h9L10 83H1Z"/>';
      const lit=numberBars[Number(digit)];
      const marks=Object.entries(bars).map(([id,path])=>
        '<path class="'+(lit.includes(id)?'lit':'dark')+'" d="'+path+'"/>').join('');
      return '<g transform="'+position+'">'+marks+'</g>';
    });
    if(suffix==='T')glyphs.push('<path class="lit" d="M283 30h32v7h-12v26h-8V37h-12Z"/>');
    if(suffix==='•')glyphs.push('<circle cx="298" cy="50" r="8" class="lit"/>');
    glass.innerHTML=glyphs.join('');
  });
}

const standard = {min:0,max:10,step:.01,tick:.25};
const physicalRate = (lo,hi) => ({...standard,format:v=>(lo+(hi-lo)*Math.pow(v/10,1/.3)).toFixed(2)+' Hz'});
const rate = physicalRate(.1,5);
const time = {min:1,max:2000,step:1,tick:10,unit:' ms'};
const percent = {min:0,max:100,step:.1,tick:2,unit:'%'};
const divisionRange = list => ({key:'division',min:0,max:list.length-1,step:1,format:v=>list[v].text});
const divisions = divisionRange(meters.compact);
const syncRange = range => s=>s.sync?divisions:range;
const bands = ['100','200','400','800','1.6k','3.2k','6.4k','Level'];
const pedals = [
  {
    id:'eq',name:'BOSS GE-7 Equalizer',w:936,h:1680,body:'equalizer.png',
    render:graphic
  },
  {
    id:'chorus',name:'ToneCoil Chorus',short:'Chorus',render:compact,cap:'honey',
    dials:[['rate','RATE',syncRange(rate)],['depth','DEPTH',standard],['level','LEVEL',standard]]
  },
  {
    id:'delay',name:'ToneCoil Delay',short:'Delay',render:compact,cap:'alloy',
    dials:[['delay','DELAY',syncRange(time)],['feedback','FEEDBACK',percent],['level','LEVEL',standard]]
  },
  {
    id:'rack',name:'ToneCoil T-RackS Digital Delay',w:1484,h:1060,body:'rack.png',
    render:digital
  },
  {
    id:'flanger',name:'ToneCoil Flanger',short:'Flanger',render:compact,cap:'ebony',
    dials:[['rate','RATE',syncRange(physicalRate(.1,20))],['depth','DEPTH',standard],['feedback','FEEDBACK',standard],['level','LEVEL',standard]]
  },
  {
    id:'opto',name:'Fender Opto-Tremolo',w:1024,h:1536,body:'opto.png',
    render:tremolo
  }
].map(p=>({kind:'pedal',w:1024,h:1536,body:'sea.png',...p}));

function foot(ui,x,y,size,ledX,ledY,ledSize) {
  const button=ui.press('enabled','Effect','foot',x,y,size);
  ui.lighting.foot(button);
  ui.light('enabled',ledX,ledY,ledSize);
}

function dialTicks(ui,x,y,size,steps=10) {
  const r=size*.442;
  for(let i=0;i<=steps*2;i++) {
    const theta=(-135+270*i/(steps*2))*Math.PI/180;
    const a=Math.sin(theta),b=-Math.cos(theta);
    const outer=r+size*(i%2 ? .025 : .051);
    ui.line(x+a*r,y+b*r,x+a*outer,y+b*outer,size*(i%2 ? .009 : .014),'tick');
  }
}

// Each printed motif follows a different modulation or echo pattern.
function screenPrint(ui) {
  const id=ui.model.id;
  const left=id==='delay'?348:(id==='flanger'?275:290);
  const c=id==='delay'?'#ffbf74':(id==='flanger'?'#e1b5ff':'#8becdc');
  const top=1047;
  for(const sign of [1,-1]){
    const x=sign===1?150:874;
    for(let i=-2;i<=2;i++){
      const len=left-150;
      let path='';
      for(let j=0;j<=len;j+=2){
        const t=j/len;
        const phase=id==='flanger'?t*3.13:(id==='chorus'?t*6.28:0);
        const line=id==='delay'?i*17:Math.cos(phase)*i*20+Math.sin(phase)*10;
        path+=(j?'L':'M')+(x+sign*j)+' '+(top+line).toFixed(2);
      }
      ui.print.push(`<path d="${path}" fill="none" stroke="${c}" stroke-width="5.2" opacity="${id==='delay'?(1-Math.abs(i)*.27):.96}"/>`);
    }
  }
  ui.label(512,1043,ui.model.short.toUpperCase(),id==='flanger'?109:115,'name-ink');
  ui.line(153,1157,871,1157,3);
  ui.label(512,91,'ToneCoil',54,'brand-ink');
  ui.line(242,94,363,94,4);
  ui.line(661,94,782,94,4);
}

function syncSwitch(ui,x,y,small=false) {
  ui.toggle('sync','BPM Sync',x,y,small?85:106,'On','Off',false,true);
  ui.label(x,y+(small?85:164),'BPM SYNC',small?33:42,'scale');
}

function compact(ui) {
  const m=ui.model,flange=m.id==='flanger';
  screenPrint(ui);
  m.dials.forEach(([key,label,settings],i)=>{
    const x=i%2?705:319;
    const y=i<2?321:724;
    const size=321;
    dialTicks(ui,x,y,size);
    ui.label(x,y+168,label,44,'scale');
    ui.dial(key,label,x,y,size,settings,m.cap);
  });
  if(flange) syncSwitch(ui,758,1312,true);
  else syncSwitch(ui,705,728);
  foot(ui,512,1316,215,265,1316,67);
}

function tremolo(ui) {
  ui.place(photo(null,'fender-script.svg','pedal-logo'),512,240,433,162);
  ui.line(175,387,849,387,4);
  for(const [x,key,label,settings] of [[311,'rate','RATE',syncRange(physicalRate(.5,10))],[713,'depth','DEPTH',standard]]){
    dialTicks(ui,x,613,356);
    ui.dial(key,label,x,613,356,settings,'bronze');
    ui.label(x,810,label,53,'scale');
  }
  ui.label(512,951,'OPTO-TREMOLO',98,'name-ink');
  foot(ui,512,1268,228,275,1268,72);
  ui.toggle('sync','BPM Sync',757,1231,93,'On','Off',false,true);
  ui.label(757,1364,'BPM SYNC',35,'scale','style="fill:#ffe6bb"');
}

function graphic(ui) {
  const xs=[166,254,342,430,518,606,694,791];
  const cy=316,travel=270,h=382;
  ui.place(node('span','rail-plate'),468,290,764,470);
  for(let step=-3;step<=3;step++){
    const y=cy+step*45;
    for(let i=0;i<6;i++)ui.line(xs[i]+28,y,xs[i+1]-28,y,step===0?5:3);
    if(step%3!==0)ui.line(118,y,126,y,4);
    ui.line(833,y,840,y,step%3?4:8);
  }
  ui.label(113,cy-135,'+15',24);
  ui.label(116,cy,'0',26);
  ui.label(113,cy+135,'−15',24);
  ui.line(741,181,741,451,4);
  ui.light('enabled',741,111,40);
  bands.forEach((name,i)=>{
    const x=xs[i];
    ui.label(x,89,name,29,'band');
    ui.print.push(`<path d="M${x+35} 111H${x-42}l30 25" stroke="currentColor" stroke-width="3.5" fill="none"/>`);
    const caption=i===7?'Level (±12 dB)':name.endsWith('k')?name.slice(0,-1)+' kHz':name+' Hz';
    const id=i===7?'level':'band'+i;
    const {button,travel:slide}=ui.slider(id,caption,'fader-track',x,cy,81,h,{
      min:i===7?-12:-15,max:i===7?12:15,step:.1,tick:.5,trim:(1-travel/h)/2,format:v=>(v>0?'+':'')+v.toFixed(1)+' dB'
    });
    if(i===7)button.title=ui.text.label(id,caption)+' · '+ui.text.levelRange;
    const handle=node('span','cap',button);
    photo(handle,'hardware/fader.webp');
    slide.draw=()=>{
      const position=(slide.position??ui.state[id])/(i===7?24:30);
      handle.style.top=pct(.5-position*travel/h);
      handle.style.setProperty('--exposure',(.978+.087*position-.028*i/7).toFixed(4));
    };
    ui.watch(id,slide.draw);
  });
  // Only the moving treadle receives the press. The faders and CHECK window stay still.
  const pad=ui.press('enabled','CHECK · Equalizer','pad',468,1089,850,1040);
  photo(pad,'equalizer.png');
  ui.lighting.press(pad);
}

function digital(ui) {
  ui.label(267,107,'ToneCoil',53,'brand-ink');
  ui.line(417,110,807,110,3);
  ui.label(1088,105,'T-RackS DIGITAL DELAY',51,'name-ink');
  const position=[286,325];
  const arc=220;
  for (let i=0;i<5;i++){
    const a=(i/4-.5)*arc*Math.PI/180;
    ui.label(position[0]+141*Math.sin(a),position[1]-141*Math.cos(a),modeNames[i],32,'scale');
  }
  ui.dial('mode','MODE',...position,230,{
    min:0,max:4,step:1,cycle:true,arc,format:n=>modeNames[n]+' · '+ui.text.mode(n)
  },'precision');
  ui.label(286,464,'MODE',37);
  dialTicks(ui,647,325,246);
  ui.dial('delayTime','DELAY TIME',647,325,246,s=>s.sync?divisionRange(meters.rack):time,'precision');
  ui.label(647,464,'DELAY TIME',37);

  amberDisplay(ui,996,326);
  const sync=ui.press('sync','BPM Sync','bpm',1275,325,141);
  hardware(sync,'bpm',583);
  ui.lighting.press(sync);
  const upper=[['feedback','FEEDBACK',percent],['filter','FILTER',{min:20,max:20000,step:1,tick:100,unit:' Hz'}],
    ['mix','MIX',percent],['level','LEVEL',standard]];
  upper.forEach(([key,text,range],i)=>{
    const x=242+i*330;
    dialTicks(ui,x,629,235);
    ui.dial(key,text,x,629,235,range,'precision');
    ui.label(x,770,text,36);
  });
  ui.line(129,822,1355,822,2.4);
  ui.label(208,917,'OUTPUT',30,'scale');
  const meter=ui.key('test',ui.text.meter,'meter',579,917,545,61);
  meter.title='ToneCoil · '+ui.text.meter;
  for(let i=0;i<18;i++)node('span','segment',meter).style.setProperty('--fade',(17-i)*7+'ms');
  meter.addEventListener('click',()=>{
    ui.notify(ui.text.meter);
    const lights=meter.querySelectorAll('span');
    for(const light of lights)light.classList.add('hot');
    clearTimeout(meter.timer);
    meter.timer=setTimeout(()=>lights.forEach(el=>el.classList.remove('hot')),403);
  });
  foot(ui,1153,909,143,1005,912,49);
  ui.label(1303,912,'BYPASS',29);
}

export const models = [...heads,...pedals].map(model=>({
  ...model,notes:meters[model.id==='rack'?'rack':'compact'].map(m=>m.text)
}));
export function divisionsFor(id) { return meters[id==='rack'?'rack':'compact']; }
// Keep the physical control tree alive while native snapshots update the slot.
export function mountSurface(host,model,state,defaults,handlers) {
  loadHardwareFonts();
  const root=host.shadowRoot || host.attachShadow({mode:'open'});
  const style=node('style','',root);
  style.textContent=finish;
  const ui=new Surface(model,{...defaults,...state},root,handlers.hint,handlers.text);
  ui.defaults=defaults;
  // Snapshots may contain the preceding turn of a dial. Never let a delayed
  // echo rewind another control while a new gesture is being acknowledged.
  const pending=new Map(), latest={...state};
  let recover=0;
  function apply(next) {
    let dirty=false;
    for(const [k,v] of Object.entries(next)){
      latest[k]=v;
      if(pending.has(k)){
        const requested=pending.get(k);
        if(requested!==v && !(typeof v==='number' && Math.abs(requested-v)<1e-6))continue;
        pending.delete(k);
      }
      const current=ui.state[k];
      if(current!==v){ui.state[k]=v;dirty=true}
    }
    if(dirty)ui.refresh();
  }
  ui.root.addEventListener('tonecoil-change',event=>{
    const changes=event.detail.changes;
    for(const [key,value] of Object.entries(changes)){
      pending.set(key,value);
    }
    if(pending.size){
      clearTimeout(recover);
      // Reconcile rejected edits with the latest engine state on idle.
      recover=setTimeout(()=>{
        if(!pending.size)return;
        const restore=Object.fromEntries([...pending.keys()].map(k=>[k,latest[k]]));
        pending.clear();
        apply(restore);
      },450);
    }
    handlers.change(changes);
  });
  model.render(ui);
  ui.mount();
  const observer=new ResizeObserver(()=>ui.lighting.resize());
  observer.observe(ui.root);
  const lights=Array.from(ui.root.querySelectorAll('.segment'));
  let shown=-1;
  const cleanup=()=>{
    observer.disconnect();
    clearTimeout(recover);
    for (const stop of ui.release)stop();
    ui.lighting.dispose();
    clearTimeout(ui.root.querySelector('.meter')?.timer);
    root.replaceChildren();
  };
  return {
    apply,
    meter(db){
      const amount=ui.state.enabled ? Math.max(0,Math.min(18,Math.ceil(18+db/3))) : 0;
      if(amount===shown)return;
      shown=amount;
      lights.forEach((lamp,i)=>lamp.classList.toggle('signal',i<amount));
    },
    cleanup
  };
}
