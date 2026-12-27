// Offline front elevation for the 760 mm stereo combo, including its caster kit.
// Coordinates refer to the 1600 × 1328 drawing. No source photography is used.
// Run node hardware/renderer/jazz-stock.cjs (or pass just weave, shell, wheels).
const sharp=require('sharp');
const path=require('node:path');
const {imul,round,floor,abs,max,min,sin,cos,sqrt,exp,hypot}=Math;
const dir=path.join(__dirname,'../art/stock');
const tau=Math.PI*2;
const sq=x=>x*x;
const peak=(x,w)=>1/sq(1+sq(x/w));
const clamp=x=>max(0,min(1,x));
const cubic=x=>x*x*(3-2*x);
const ramp=(x,start,end)=>cubic(clamp((x-start)/(end-start)));
const byte=x=>max(0,min(255,round(x)));
function random(x,y,k=0){
  let b=imul(x,1589230827)^imul(y,749277113)^k;
  b=imul(b^(b>>>15),2053764773);
  b=imul(b^(b>>>12),1028472157);
  return ((b^(b>>>15))>>>0)/2147483648-1;
}
function noise(x,y,k){
  const u=floor(x),v=floor(y),a=cubic(x-u),b=cubic(y-v);
  return (random(u,v,k)*(1-a)+random(u+1,v,k)*a)*(1-b)
    +(random(u,v+1,k)*(1-a)+random(u+1,v+1,k)*a)*b;
}
function surface(w,h,scale=2){
  const width=w*scale,height=h*scale,data=Buffer.alloc(width*height*4);
  const image=()=>sharp(data,{raw:{width,height,channels:4}});
  function set(i,r,g,b,a=1){
    data[i]=byte(r);data[i+1]=byte(g);data[i+2]=byte(b);data[i+3]=byte(a*255);
  }
  function visit(pixel,x0=0,y0=0,x1=w,y1=h){
    const l=max(0,floor(x0*scale)),r=min(width,Math.ceil(x1*scale));
    const t=max(0,floor(y0*scale)),b=min(height,Math.ceil(y1*scale));
    for(let j=t;j<b;j++)for(let i=l;i<r;i++)
      pixel((i+.5)/scale,(j+.5)/scale,4*(j*width+i),i,j);
  }
  return {data,set,visit,image,width,height};
}
async function save(name,image,options={lossless:true}){
  const info=await image.webp({...options,effort:4}).toFile(path.join(dir,'jz-'+name+'.webp'));
  console.log(name,info.width,info.height,info.size);
}

// The white tracer threads alternate over and under a finer black leno mesh.
// Keep true holes. Both the reflected strips on the caps and the paper below
// the veil then stay registered with the openings at any microphone position.
async function weave(){
  const w=1482,h=842,cloth=surface(w,h,2);
  const pitchX=w/104.5,pitchY=h/65.25;
  cloth.visit((x,y,i,s,t)=>{
    const a=noise(x*.006,y*.012,54),b=noise(x*.01,y*.006,11);
    const sx=(x+.48*a+.115*noise(x*.11,y*.055,91))/pitchX+.73;
    const sy=(y+.48*b+.124*noise(x*.071,y*.086,61))/pitchY+.15;
    const u=sx-round(sx),v=sy-round(sy);
    const n=random(s,t,5),k=random(round(sx),round(sy),621);
    const p=sx*6+.089*sin(tau*sy*4)+.04*n,q=sy*6+.115*sin(tau*sx*3)+.04*n;
    const twist=cos(Math.PI*q)*cos(Math.PI*p);
    const dx=(p-round(p))*pitchX/6,dy=(q-round(q))*pitchY/6;
    const warp=1-ramp(abs(dx),.13,.651),weft=1-ramp(abs(dy),.115,.55);
    const alpha=1-(1-warp*.83)*(1-weft*.86);
    const glint=peak(dx+.18,.25)*(.5+twist*.5)+peak(dy+.14,.24)*(.5-twist*.5);
    const under=20+13*n+18*twist+91*glint+37*peak(dy+.16,.28);
    // Flat wound yarn. Stagger the twists along each axis and include the
    // shadow of the white strand where it climbs above the crossing.
    const rib=sin(tau*sy*3+.4*k),ribY=cos(tau*sx*3.5+.2*k);
    const bx=u*pitchX+.091*rib+.034*n,by=v*pitchY+.067*ribY+.037*n;
    const tx=1-ramp(abs(bx),.52+.08*rib,.99+.083*rib);
    const ty=1-ramp(abs(by),.38+.08*ribY,.87+.08*ribY);
    const bright=1-(1-tx)*(1-ty);
    const vx=200+34*rib+22*twist+27*k-33*bx+63*peak(bx+.23,.23);
    const vy=184+33*ribY-19*twist+22*k-38*by+72*peak(by+.22,.25);
    const sparkle=46*tx*ty+22*n;
    const shade=1-.53*max(peak(abs(bx)-.92,.55),peak(abs(by)-.86,.52));
    const blend=alpha*(1-bright)+bright;
    const light=1+.026*a+.022*b-.031*y/h+.018*cos(x*.011);
    const c=light*(under*shade*alpha*(1-bright)+((vx*tx+vy*ty)/max(.001,tx+ty)+sparkle)*bright)/max(.001,blend);
    cloth.set(i,c*.985,c+1,c*1.013+5,round(blend*5)/5);
  });
  // Independent prefiltered levels retain the same number of threads at
  // narrow widths. A single bilinear sample aliases the silver checks.
  for(const [suffix,width] of [['',2964],['-mid',1694],['-small',880],['-mini',452]]){
    await save('weave'+suffix,cloth.image().resize({width,kernel:'mitchell'}),
      {quality:suffix?85:87,alphaQuality:27,smartSubsample:true});
  }
}

// A pair of vertical softboxes reflected by each spun aluminium dust dome.
// Scale and offsets follow the same parts/silver12 frame as the paper cone.
async function caps(){
  for(const side of [-1,1]){
    const dome=surface(180,180,3);
    dome.visit((x,y,i,s,t)=>{
      const u=(x-90)/85.5,v=(y-90)/85.5,r=hypot(u,v);
      if(r>1.015)return;
      const a=side*.095;
      const lamp=(cx,cy,w,h)=>exp(-sq((u-cx)/w)-sq((v-cy)/h));
      const box=(cx,w,h)=>exp(-sq(sq((u*(1+.48*v*v)-cx)/w))-sq(sq(v/h)));
      const key=lamp(-.62-a*.48,.016,.29,.45)+.53*box(-.625-a*.48,.17,.245);
      const fill=lamp(.642-a*.48,-.012,.29,.44)+.42*box(.639-a*.48,.16,.25);
      const crown=lamp(-.1,-.695,.68,.235),floor=lamp(.13,.74,.62,.21);
      const rolled=16*peak(r-.92,.04)+36*peak(r-.983,.013)-29*peak(r-.953,.02);
      const metal=36+194*key+181*fill+74*crown+25*floor+rolled
        +10*noise(u*7,v*1.35,83)+3.5*sin(658*r)+random(s,t,49)*10-11*v;
      dome.set(i,metal*.989,metal+1,metal*1.025+3,1-ramp(r,.993,1.008));
    });
    await save(side<0?'cap-a':'cap-b',dome.image(),{quality:96,smartSubsample:true});
  }
}
function rounded(x,y,w,h,r){
  const a=abs(x)-w+r,b=abs(y)-h+r;
  return min(0,max(a,b))+hypot(max(0,a),max(0,b))-r;
}
// Embossed vinyl. A soft bevel carries a broken specular ridge, with much
// tighter creasing where the material turns in towards the inner return.
async function shell(){
  const skin=surface(1600,1186);
  skin.visit((x,y,i,u,v)=>{
    const X=x-800,Y=y-600.5;
    if(abs(X)<735&&abs(Y)<530)return;
    const ox=abs(X),oy=abs(Y),side=ox-oy>204;
    const a=noise(x*.015,y*.02,345),b=noise(x*.144,y*.143,128);
    const c=noise(.324*x+.2*b,.405*y+.11*a,618);
    const r=random(u,v,33);
    const outside=-rounded(X,Y,793,581,17)+.36*a+.1*b;
    const inner=rounded(X,Y,749,536,7)+.29*a+.16*b;
    if(outside<-.4||inner<-7) return;
    const top=side?X<0:Y<0;
    const light=top?1:.63;
    const crease=peak(c-.24,.147)-peak(c+.08,.16);
    const pebbles=6.9*crease+3.45*b+4.4*r+1.9*a;
    const radius=12.8+1.12*a+.54*c;
    const glint=peak(outside-radius,radius*.495);
    let tone=56+5*light+pebbles+glint*((side?23:14)*light+6*c)
      -44*(1-ramp(outside,-1,9))-(top?9:17)*peak(outside-4,2.4)
      -27*(1-ramp(inner,.1,5))+13*peak(inner-3.1,1.84)*(top?.46:1);
    tone+=side?2.5*sin(y*.006)+2.4*cos(y*.008):2.7*sin(x*.009);
    if(inner<1.6){
      const texture=12*b+12*r+11*crease;
      tone=20+texture*.72+22*peak(inner+.9,.52)-13*peak(inner+2.25,1.04)+8*peak(inner+4,1.7);
    }
    const alpha=ramp(outside,-.26,.3)*ramp(inner,-7,-6.2);
    skin.set(i,tone*.958,tone*.995,tone*1.091+1,alpha);
  });
  await save('shell',skin.image(),{quality:95,smartSubsample:true});
}


// Polished cap fasteners have a blackened outer cup and a domed warm metal
// centre. Project a sliver of the adjacent rows over the four case edges.
async function studs(){
  const field=surface(1600,1192);
  function stud(cx,cy,angle,depth=1){
    const c=cos(angle),s=sin(angle);
    const shift=(cx-805)/798,tilt=(cy-602)/589;
    field.visit((x,y,i,u,v)=>{
      const dx=x-cx,dy=y-cy;
      const X=(c*dx+s*dy)/9.45,Y=(c*dy-s*dx)/(9.45*depth);
      const r=hypot(X,Y);
      if(r>1.034){
        if(depth<1)return;
        const shade=peak(hypot(dx-1.6,dy-2.7),10.9);
        field.set(i,5,4,8,shade*.88);
        return;
      }
      const grain=random(u,v,426)*6;
      const ref=clamp(.37-Y*.68-X*.237);
      let tone=12+9*ref+48*peak(r-.92,.064)*(1-ref)+49*peak(r-.805,.032)*ref;
      let amber=0;
      if(r<.735){
        const z=sqrt(max(0,1-sq(r/.735)));
        const nx=X/.735-.085*shift,ny=Y/.735-.054*tilt;
        const sky=peak(ny+.42,.72),bounce=peak(ny-.46,.149);
        const panel=(a,w,h)=>peak(nx-a,w)*peak(ny+.12,h);
        const lamp=panel(-.32,.427,.39)+panel(.42,.35,.389);
        const warm=exp(-sq((ny-.13)/.35)-sq(nx/.54));
        tone=25+51*sky+47*bounce+232*lamp+88*warm+131*peak(r-.61,.063)*ref+22*z;
        tone*=.36+.64*(1-ramp(r,.54,.697));
        amber=clamp(z-.11)*(.59+warm);
      }
      tone+=grain;
      field.set(i,tone*(1+.132*amber),tone,tone*(1-.216*amber)+3,ramp(r,1.04,.97));
    },cx-20,cy-20,cx+20,cy+20);
  }
  for(let i=0;i<11;i++){
    const x=159+i*128.1;
    stud(x,47.3+.82*sin(i*.88),0);
    stud(x-.45,1154.7+.95*sin(i*.98+2),0);
    stud(x+10.2,21.5,0,.68);
    stud(x-4,1178.8,Math.PI,.697);
  }
  for(let i=0;i<7;i++){
    const y=212.65+i*127.8;
    stud(34.85+1.08*cos(i*1.98),y,0);
    stud(1565.4+.98*sin(1.7*i),y+5.23,0);
    stud(10.2,y+5.2,-Math.PI/2,.757);
    stud(1589.7,y,Math.PI/2,.76);
  }
  await save('studs',field.image());
}

const svg=(w,h,s,content)=>Buffer.from('<svg xmlns="http://www.w3.org/2000/svg" width="'+w*s+'" height="'+h*s+'" viewBox="0 0 '+w+' '+h+'">'+content+'</svg>');
function gradient(id,colours,xy='1 0'){
  const [x,y]=xy.split(' ');
  return '<linearGradient id="'+id+'" x1="0" x2="'+x+'" y1="0" y2="'+y+'">'+colours.split(' ').map(value=>{
    const [offset,colour]=value.split(':');
    return '<stop offset="'+offset+'%" stop-color="#'+colour+'"/>';
  }).join('')+'</linearGradient>';
}
async function metal(name,w,h,body,grain=4,s=3){
  const p=surface(w,h,s);
  const buffer=await sharp(svg(w,h,s,body)).ensureAlpha().raw().toBuffer();
  p.visit((x,y,i,u,v)=>{
    if(!buffer[i+3])return;
    const bump=grain*(random(u,v,3)+.64*noise(x,y*.63,125)+.42*noise(x*.22,y*.26,77));
    p.set(i,buffer[i]+bump,buffer[i+1]+bump,buffer[i+2]+bump,buffer[i+3]/255);
  });
  await save(name,p.image(),{quality:97,smartSubsample:true});
}
async function corners(){
  // A shallow chamfer in the inside elbow keeps the pressed cap just shy
  // of the bright rails. Its shadow is offset towards the lower right.
  const path='M8 17Q10 10 21 10H84Q90 10 91 14L96 17V60Q96 65 91 65H68L57 76V100Q57 105 53 105H9Q3 105 3 98L1 92V26Q1 20 8 17Z';
  let guards='';
  for(const [x,y,s,t] of [[0,0,1,1],[1600,0,-1,1],[0,1200,1,-1],[1600,1200,-1,-1]]){
    guards+='<g transform="translate('+x+' '+y+') scale('+s+' '+t+')">'+
      '<path d="M92 20V60H67L53 74V102H9" transform="translate('+1.5*s+' '+2.6*t+')" fill="none" stroke-width="12" stroke="#060607" opacity=".33"/>'+
      '<path d="'+path+'" fill="url(#fold)" stroke="#0c0c0e" stroke-width="1.6"/>'+
      '<path d="M8 17H87L90 21V56Q90 60 86 60H66L52 74V98H9Z" fill="url(#body'+t+')" stroke="#101115" stroke-width="2.7"/>'+
      '<path d="M11 96V27Q10 20 17 20H86M11 96H49M49 73L65 57H87" stroke="#858991" stroke-opacity="'+(s>0?.48:.23)+'" fill="none" stroke-width="1.4"/>'+
      '<path d="M5 26V80M14 15H63" stroke="#9e9ea2" stroke-opacity=".46" fill="none" stroke-width="1.1"/>'+
      '<path d="M12 95H49V73L65 56H86V24" fill="none" stroke="#15161a" stroke-width="1.8" opacity=".67"/>'+
      '</g>';
  }
  const defs=gradient('fold','0:0c0c0e 4:474853 7:23242b 12:2b2d32 30:1b1b20 76:212124 92:353740 97:141519 100:343636')+
    gradient('body1','0:2b2d33 8:3b3d42 40:3e4047 85:37383f 100:2d2e33','.16 1')+
    gradient('body-1','0:222328 8:303038 53:393a41 87:383c44 100:333337','.15 1');
  await metal('corners',1600,1200,'<defs>'+defs+'</defs>'+guards,6.6,2);
}
async function handle(){
  const rubber=gradient('rubber','0:060608 6:2c2d30 20:18181c 33:191a1d 65:0e0e10 88:070708 100:27282c','0 1');
  await metal('strap',640,24,`<defs>${rubber}</defs>
    <path d="M96 8Q317 3 545 8L542 22Q318 19 95 22Z" fill="#060608"/>
    <path d="M95 7Q320 1.6 546 7L546 17Q320 13 95 17Z" fill="url(#rubber)" stroke="#08080a" stroke-width="1.7"/>
    <path d="M101 8Q307 3 544 8" stroke="#505255" stroke-width=".92" opacity=".72" fill="none"/>`,2.5);
  const black=gradient('grip','0:090a0d 9:36373e 15:121318 24:31333c 44:42444b 66:34353d 86:24252a 100:0c0c0f','0 1');
  const end=gradient('end','0:8f98a2 12:575965 18:474950 36:1a1b22 52:30333c 77:27292f 100:21222a');
  const shoes=[1,-1].map(s=>`<g transform="translate(${s>0?0:640} 0) scale(${s} 1)">
      <path d="M9 10Q11 2.8 18 2.8H116L124 3.2L127 21H6Z" fill="url(#grip)" stroke="#101013" stroke-width="2.2"/>
      <path d="M11 10L18 8H122L124 17H10Z" fill="url(#end)" opacity="${s>0?.95:.63}"/>
      <path d="M16 7L39 7.2M15 17H117" fill="none" stroke="#9ea7b0" stroke-opacity=".61"/>
      <path d="M22 4Q27 -3 37 4M83 4Q91 -2 100 4" stroke="#0c0c0e" fill="#31323a" stroke-width="1.4"/>
    </g>`).join('');
  await metal('shoes',640,24,'<defs>'+black+end+'</defs>'+shoes,2.4);
}


// The forward wheel is turned out, showing part of the rear tyre in the
// gap. The fork tapers toward the rivet. Each side picks up different bands
// from the black cabinet floor, wall and bright reflector in front of it.
async function wheels(){
  const defs=gradient('tyre','0:101115 8:33353b 19:494b52 25:2c2d33 29:1f2025 40:232429 73:222429 100:18191d','0 1')+
    gradient('rim','0:2c3037 10:16171d 19:27292d 40:0e0e12 60:111115 82:282931 100:313139','.5 .94')+
    gradient('hub','0:151a21 12:98abba 22:e0e6ea 32:586878 40:3c4047 55:afbfc8 67:ffffff 73:566371 85:b9cad4 100:45515f','.94 .22')+
    gradient('bearing','0:202a31 8:0e1318 24:576e7a 32:d5dee5 39:445766 46:15191e 55:415767 64:b4c3ce 73:ffffff 79:1d2534 88:4b616a 95:c1d4e5 100:344754','0 1')+
    gradient('wash','0:31393e 13:13181e 25:cbdcec 29:647380 39:1d2933 62:2f414c 76:d3e6ee 87:242730 95:677581 100:0c121a')+
    gradient('press','0:4d5a61 11:adc1c9 20:333b43 34:e3edfa 47:4d5d68 55:121c28 63:9db2c5 89:475059 100:182028')+
    gradient('nickel1','0:a4b4c6 8:efffff 12:56626c 18:94a2af 28:8a9eb2 42:aab8c5 50:b1c3d6 54:dee3e9 59:8695a3 67:363f4b 78:8fa1b4 86:a5b8c5 100:151922','.97 -.19')+
    gradient('nickel-1','0:344453 8:cadcea 12:f6fcff 21:8a9aaa 30:93a7b5 39:586371 45:e4f4ff 53:e7edf5 57:c3ccda 63:343e48 78:70808e 88:9db2bf 100:323d44','.93 .12');
  const sides=[1,-1].map(s=>`<g transform="translate(${s>0?0:1600} 0) scale(${s} 1)">
    <path d="M66 2L69 25L108 26L114 3" fill="url(#rim)" stroke="#0c0d0f" stroke-width="2"/>
    <path d="M132 2L141 25L219 28L229 3" fill="#06070a"/>
    <ellipse cx="198" cy="50" rx="26" ry="43" fill="#101113"/>
    <ellipse cx="189" cy="51" rx="28" ry="43" fill="#141518"/>
    <path d="M139 8Q182 11 216 7L211 21L163 30H144Z" fill="#0b1014"/>
    <path d="M142 6Q179 9 212 6L211 27Q181 37 140 27Z" fill="url(#bearing)" stroke="#0a1013" stroke-width="1.8"/>
    <path d="M143 12Q175 16 210 12V24Q177 31 140 24Z" fill="url(#wash)" opacity=".49"/>
    <path d="M142 16Q179 23 211 15M140 25Q176 33 212 24" fill="none" stroke="#ebfaff" stroke-width="1.3"/>
    <path d="M139 20Q178 26 211 19" fill="none" stroke="#0d131b" stroke-width="3"/>
    <path d="M120 45L122 36Q124 32 141 29L190 31L167 84L120 79Z" fill="#14181d"/>
    <path d="M121 71V39Q122 34 136 33L156 32L153 103L122 97Z" fill="url(#press)" stroke="#282c32" stroke-width="2"/>
    <g transform="rotate(10 149 101)">
      <path d="M140 48L164 47L159 151L133 152C87 150 88 55 140 48Z" fill="url(#tyre)" stroke="#111115" stroke-width="2"/>
      <path d="M159 48C114 53 114 149 159 151M151 49C105 53 105 145 150 151" fill="none" stroke="#08080a" stroke-opacity=".56" stroke-width="1.2"/>
      <ellipse cx="163" cy="99" rx="36" ry="52" fill="url(#rim)" stroke="#15151b" stroke-width="1.8"/>
      <ellipse cx="163" cy="99" rx="34" ry="49" fill="#1e1f24" stroke="#44484e" stroke-width="1"/>
      <ellipse cx="164" cy="98" rx="27" ry="38" fill="#121318" stroke="#383b40" stroke-width="1.6"/>
      <ellipse cx="164" cy="99" rx="24" ry="34" fill="url(#rim)" stroke="#070809" stroke-width="2"/>
      <ellipse cx="164" cy="100" rx="18" ry="27" fill="#111216" stroke="#27292d" stroke-width="2.4"/>
      <ellipse cx="163" cy="99" rx="14" ry="20" fill="url(#hub)" stroke="#060609" stroke-width="1.8"/>
      <path d="M142 56Q130 68 129 94M149 72Q141 83 142 104" fill="none" stroke="#8f9499" stroke-opacity=".62" stroke-width="1.4"/>
    </g>
    <path d="M124 37Q153 38 155 43L157 99Q157 116 171 116Q179 116 184 105L213 42Q220 29 207 25Q188 31 140 28Z" fill="url(#nickel${s})" stroke="#22262b" stroke-width="1.8"/>
    <path d="M187 40Q185 34 207 30Q213 30 211 36L187 88Z" fill="url(#press)" opacity=".84"/>
    <path d="M132 35Q164 36 162 44L162 97Q162 113 173 110L179 106M181 38L185 91" fill="none" stroke="#f1fbff" stroke-width="1.25"/>
    <path d="M183 95L208 41M158 44L159 97" fill="none" stroke="#263949" stroke-width="1.4"/>
    <path d="M135 31Q174 38 211 27M186 39L204 34" fill="none" stroke="#f7fcff" stroke-width="1.1"/>
    <ellipse cx="169" cy="98" rx="6.8" ry="10.6" fill="url(#hub)" stroke="#485866" stroke-width=".92"/>
    <ellipse cx="170" cy="98" rx="4.85" ry="8.5" fill="url(#bearing)" stroke="#edf7ff" stroke-width="1.2"/>
    <path d="M168 92Q170 89 173 93L173 100" fill="none" stroke="#ffffff" stroke-width="1.3"/>
  </g>`).join('');
  await metal('wheels',1600,154,'<defs>'+defs+'</defs>'+sides,6.9);
}
async function run(){
  const selection=process.argv.slice(2);
  for(const draw of [shell,studs,handle,corners,wheels,caps,weave])
    if(!selection.length||selection.includes(draw.name))await draw();
}
run().catch(error=>{console.error(error);process.exitCode=1;});
