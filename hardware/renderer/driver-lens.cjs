// Exposed hemispherical indicator. The header, chip, epoxy cup and two
// softboxes are resolved before packaging. The editor only crossfades
// the two diffuse states; reflections are a fixed, transparent third layer.
const sharp=require('sharp');
const path=require('node:path');
const side=224,width=3*side,height=side*2;
const buffer=Buffer.alloc(width*height*4);
const {abs,sqrt,hypot,sin,cos,atan2,exp}=Math;
const sq=x=>x*x,gauss=x=>exp(-x*x);
const sat=x=>Math.min(1,Math.max(0,x));
const smooth=x=>sat(x)**2*(3-2*sat(x));
const mix=(a,b,t)=>a+(b-a)*t;
function pixel(plane,row,i,j,colors,opacity) {
 const k=4*((row*side+j)*width+plane*side+i);
 for(let c=0;c<3;c++)buffer[k+c]=Math.round(255*sat(colors[c]));
 buffer[k+3]=Math.round(255*sat(opacity));
}
function glass(row,octave){
 const first=row===0;
 const dye=first?(octave?[1,.801,.048]:[.024,.735,.343]):(octave?[.969,.035,.038]:[.947,.074,.022]);
 const dim=first?(octave?[.682,.571,.116]:[.017,.338,.151]):(octave?[.397,.011,.033]:[.453,.029,.022]);
 const core=first?(octave?[1,.996,.787]:[.665,1,.689]):(octave?[1,.699,.45]:[1,.74,.404]);
 for(let j=0;j<side;j++)for(let i=0;i<side;i++){
   const x=(i+.5)*2/side-1, y=(j+.5)*2/side-1;
   const a=atan2(x,y),r=hypot(x,y-.026);
   // Extend the clear rim beyond the visible circle. The final contour is a
   // single antialiased edge shared by all three passes at the display DPI.
   const edge=smooth((1.064-r)*30);if(!edge)continue;
   const v=y+.083,q=hypot(x,v);
   const z=sqrt(sat(1-sq(q/.84)));
   const dot=-(.51*x+.61*v)+.61*z;
   const rim=smooth((q-.775)*17);
   const grain=.0075*sin(i*25.55+j*464.3+6*cos(72*j+.237*i));
   const channel=.55+.19*cos(a*3-.61)+.14*sin(a*7.2+.63);
   const lead=((abs(x+.247)<.112||abs(x-.212)<.073)&&v>.139&&v<.722*q+.181)?.18:0;
   const cup=gauss(hypot(x+.037,v-.087)/.56);
   const wire=.25*gauss((v-.471+.19*x)/.035)*smooth((.39-abs(x))/.1);
   const diode=exp(-Math.pow((x+.03)/.183,4)-Math.pow((v-.053)/.163,4));
   const furnace=gauss(hypot(x+.03,v-.057)/.343);
   const inside=octave?.74+.16*channel+.17*dot+.33*(lead+wire):.58+.41*channel+.14*dot+lead+wire;
   const base=gauss((r-.871)/.068)*.34*smooth((y-.09)*3);
   const off=dim.map((c,k)=>
       grain+c*mix(inside*(.7+.28*cup-.09*diode),.096+base+.41*channel,rim)
       +.013+.069*gauss((q-.703)/.041)*channel+.034*diode);
   const on=dye.map((c,k)=>grain+.011+mix(
       c*(.79+.139*dot+.18*cup+.125*channel+.118*lead+.19*wire)+
       (core[k]-.67*c)*(.94*furnace+.11*diode),
       c*(.164+.24*channel+.43*base+.18*gauss((q-.856)/.061)),rim));
   const u=x*.84+v*.54,w=v*.84-x*.54;
   const key=exp(-Math.pow(abs((u+.483)/.186),2.6)-Math.pow((w+.176)/.117,4));
   const window=gauss(hypot(x+.033,v+.586)/.078);
   const kicker=gauss((q-.757)/.051)*gauss((a-1)/.49);
   const ground=gauss((q-.711)/.054)*gauss((a+.15)/.63);
   const halo=gauss(hypot(x+.39,v+.53)/.305);
   const spec=key*.848+window*.64+kicker*.65+ground*.36+.19*halo+
       (.115+.078*cos(a-.39))*gauss((r-.907)/.081)*channel+.29*gauss((q-.811)/.054)*smooth((-v+.36)*1.6);
   pixel(0,row,i,j,off,edge);
   pixel(1,row,i,j,on,edge);
   pixel(2,row,i,j,[1,.985,.947],edge*spec);
 }
}
const octave=process.argv.includes('--octave');
glass(0,octave);glass(1,octave);
sharp(buffer,{raw:{width,height,channels:4}}).webp({lossless:true,effort:5})
 .toFile(path.resolve(__dirname,'../art/stock/',octave?'octave-lens.webp':'driver-lens.webp'))
 .then(i=>console.log('Exposed LEDs',i.size))
 .catch(e=>{console.error(e);process.exitCode=1;});
