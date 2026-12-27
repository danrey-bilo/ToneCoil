import { POWER, dialStyle, instrument } from '../design';

const amp=instrument('v3m',1600,1528,'_CarvinV3M');
const ink='#f2efeb';
const front=amp.page(ink,[0,0,1600,764]);
const rear=amp.page(ink,[0,764,1600,764]);
front.data.focusSpan=[120,147];
rear.data.focusSpan=[134,152];
for(const side of [front,rear])side.data.illumination={
  enabled:amp.id('LedButton'),color:amp.id('LedColor')
};
front.control(POWER,'rocker',91,520,62,82,{plain:true,rocker:'v3-power',hintOnFocus:true,
  legend:'POWER',states:['OFF','ON']});
front.text(91,461,'POWER',16,61);
front.lamp(240,461,18,'green',{[front.id('BoostActive')]:1});
front.text(240,440,'BOOST',13.5,40);
const pot=dialStyle('bar',70.5,280,{radius:36.4,steps:10,size:13.6,length:0});
front.dial('Master',193,522,pot,{lightOffset:-5.5});
front.text(193,461,'MASTER',16,62);
front.dial('Reverb',193,653,pot,{lightOffset:-5.6});
front.text(193,591,'REVERB',16,62);
const toggle={lever:'v3-toggle',hintOnFocus:true} as const;
for(const [index,x] of [317,688,1059].entries()){
  const channel=3-index;
  front.text(x+123,441,String(channel),22,14);
  front.path('M'+(x-42)+' 449v-8h151M'+(x+288)+' 449v-8h-151',1.64);
  front.lamp(x+288,462,18,(['amber','red','blue'] as const)[index],{[front.id('Channel')]:channel-1});
  // The DSP volume/EQ banks are numbered left to right. The printed channel
  // numbers and their local voicing switches run in the opposite direction.
  for(const [j,label] of ['Presence','Volume','Gain','Bass','Mid','Treble'].entries()){
    const x0=x+(j%3)*123,y0=j<3?522:653;
    front.dial(label+(index+1),x0,y0,pot,{lightOffset:(x0-800)*.009});
    front.text(x0,y0-61,label==='Gain'?'DRIVE':label.toUpperCase(),16,
      [81,63,49,41,33,59][j]);
  }
  front.control('MultiSwitch'+channel,'lever',x+184.5,493,38,53,{...toggle,flip:true});
  front.text(x+184.5,461,index?'INTENSE':'BRIGHT',13,43);
  front.text(x+184.5,552,index?'THICK':'SOAK',12.4,index?32.8:28);
  front.control('EqX'+channel,'lever',x+61.5,625,38,53,toggle);
  front.text(x+61.5,592,'EQX',13.8,27);
}
front.control('Channel','override',1428,492,41,58,{...toggle,legend:'CH 3',states:['1','2','ON']});
front.control('Channel','select',1512,492,41,58,{...toggle,legend:'SELECT',states:['CH 1','CH 2','CH 3']});
front.text(1428,456,'CH 3',15.3,36);
front.text(1428,523,'SELECT',14.2,51);
front.text(1512,456,'CH 2',15.3,36);
front.text(1512,523,'CH 1',15.3,36);
front.path('M1490 456H1471V523M1457 523H1491',1.72);
front.metal('jack',1460,614,57);

const steel='#ced0d1';
function keyline(x:number,y:number,w:number,h:number) {
  rear.path('M'+(x+10)+' '+(y+764)+'h'+(w-20)+'q10 0 10 10v'+(h-20)+'q0 10 -10 10h-'+
    (w-20)+'q-10 0 -10 -10v-'+(h-20)+'q0 -10 10 -10Z',1.84,steel);
}
const info=(x:number,y:number,text:string,size:number,w?:number)=>rear.text(x,764+y,text,size,w,'thin',steel);
const jack=(x:number,y:number)=>rear.metal('jack',x,y+764,58.4);
for(const [i,x] of [211,400,596,789,1009,859,715,569].entries())info(x,438,'V'+(i+1),13.3);
rear.line(104,1230,170,1230,1.1,steel);
info(311,458,'WARNING  •  DO NOT OPERATE AMP WITHOUT SPEAKER LOAD',13.8,416);
for(const [x,w] of [[104,188],[302,103],[415,100],[525,222]])keyline(x,473,w,214);
keyline(757,473,133,78);
keyline(757,560,133,127);
info(199,489,'SPEAKER OUTPUTS',13,127);
jack(198,535);
info(198,585,'PARALLEL',12.9,71);
jack(198,636);
info(353,521,'LINE OUT',13.3,65);
info(353,541,'CABINET',13.1,62);
info(353,557,'VOICED',13.1,57);
jack(353,609);
info(465,487,'EFF LOOP',13.4,68);
info(465,505,'SEND',13.6,42);
jack(465,547);
info(465,596,'RETURN',13.2,61);
jack(465,639);
info(636,487,'FOOT SWITCHES',13.5,112);
info(691,506,'FS44(L)',12.6,52);
rear.metal('din',691,1314,66.1);
rear.line(651,1365,731,1365,1,steel);
info(691,593,'NOT FOR MIDI',12,82);
jack(691,636.5);
info(691,676.6,'FS22',12.3,36);
info(591,510,'BOOST LEVEL',13.3,93);
// The shaft faces right at noon. Its zero is at the upper left and ten
// at the lower left. Rotation, end numerals and arrowheads use one centre.
const boost=dialStyle('bar',81,280,{radius:53.8,steps:10,size:13.4,length:0,ends:['0','10']});
rear.dial('Boost',591,1337,boost,{datum:90,legend:'BOOST LEVEL',lightOffset:-1.9});
rear.path('M553 1308Q568 1289 591 1289l-9-3M591 1289l-8 3M591 1386Q567 1386 553 1366l2 9M553 1366l8 5',1.6,steel);
rear.control('BoostActive','push',563,1417,35,35,{face:'ivory',legend:'BOOST',states:['OFF','ON'],hintOnFocus:true});
info(612,653,'BOOST',12.85,45);
for (const [i,key] of ['LedButton','LedColor'].entries()) {
  const x=798+i*51;
  info(x,487,i?'BLUE':'LEDs',13.5,i?35:34);
  rear.control(key,'push',x,1277,32.4,32.4,{face:'ivory',flip:i===1,hintOnFocus:true,
    legend:i?'COLOR':'LEDs',states:i?['BLUE','RED']:['OFF','ON']});
  info(x,539,i?'RED':'OFF',12.9);
}
info(823,574,'POWER MODE',14.3,105);
rear.control('Power','slide',792,1396,31.5,88,{ribbed:true,hintOnFocus:true,legend:'POWER MODE'});
for(const [i,name] of ['50W','22W','7W'].entries())info(851,603.84+i*28.16,name,14.4,undefined);
info(953,457,'CAUTION',13.5,63);
rear.line(922,1229,984,1229,1,steel);
info(953,476,'HOT TUBES !',13.6,82);
for(const [i,name] of ['PREAMP TUBES:','12AX7','V1 – V4','POWER TUBES:','EL84','V5 – V8'].entries())
  info(953,507+16*i+(i>=3?9:0),name,12.95);
for(const [i,name] of ['NOTE: REBIAS AMP','WHEN CHANGING','POWER TUBES OR','FAILURE MAY RESULT'].entries())
  info(958,621+15*i,name,11.8,[101,95,98,113][i]);
rear.metal('iec',1176,1360,120);
for (const x of [1093,1259]) rear.metal('screw',x,1360,31);
info(1176,511,'3A FUSE  SLO BLOW  5x20mm',11.9,181);
info(1176,684,'~50 or 60Hz     60VA',13.4,147);
info(1438,462,'MADE IN THE',11.5,82);
info(1438,486,'USA',25.4,62);
for(const x of [1399,1479])rear.path('M'+x+' 1328l-29 52h58Z',2,steel);
rear.text(1399,1361,'!',29);
rear.path('M1480 1342l-11 19h10l-4 11 13-17h-10Z',1.4,steel,steel);
export default amp.design;
