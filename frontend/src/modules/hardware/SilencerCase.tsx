import { Plate, type ErrorAction } from './BenchParts';

// Original vector tracing by letter geometry. No photograph is composited into the enclosure.
function Maker(){
  const ink:Record<string,string>={
    e:'M42 14L11 38Q19 53 40 51L39 53C8 58 -10 32 7 12Q18 0 30 4Q38 6 42 14Z M10 35L33 16C31 5 21 5 16 8Q5 14 10 35Z',
    l:'M1 -6L15 -18L14 -12V43Q14 54 24 48Q26 48 25 51Q8 61 8 44V-5L1 -3Z',
    c:'M37 1L41 16H39Q31 3 19 6Q2 10 11 31Q19 50 39 51V53C-1 54 -11 18 14 6Q21 2 34 4L35 1Z',
    t:'M1 4H10L21 -15L18 3H33L30 9H18V40Q18 53 30 48L32 51Q11 60 11 41V9H3Z',
    r:'M1 10L15 2V11Q27 -4 35 7L31 14Q23 3 15 16V50L22 51V53H2V51L8 50V11L1 13Z',
    o:'M1 25Q0 3 19 3Q40 3 43 28Q45 50 25 54Q3 56 1 25Z M9 27Q16 57 31 48Q43 40 31 18Q25 4 15 7Q5 10 9 27Z',
    h:'M0 -7L15 -17L14 10C36 -8 52 19 38 50L32 61Q41 35 28 14Q20 4 14 15V50L20 52V53H1V51L7 50V-7L0 -5Z',
    a:'M1 20L10 2Q32 0 35 13V46L41 53H18Q0 52 0 42Q-3 29 28 15C24 0 13 4 2 21Z M29 18Q4 30 7 43Q9 51 20 51H28Z',
    m:'M0 11L13 3V8Q24 -2 32 8Q53 -7 53 19V48L60 53H39L46 48V18Q46 1 34 11V48L40 53H21L27 48V18Q27 0 14 12V48L20 53H0L7 48V10L0 14Z',
    n:'M0 10L13 2V8Q36 -7 36 18V49L43 53H23L29 49V17Q29 1 14 12V49L20 53H0L7 49V10L1 13Z',
    i:'M1 11L14 3V49L20 53H1L7 49V11Z M6 -6A4.55 4.55 0 1 1 15 -6A4.55 4.55 0 1 1 6 -6',
    x:'M0 3H20L14 7L23 22L37 4H45L27 26L44 50L50 53H28L36 50L22 31L8 52H0L19 27L6 7Z',
    '-':'M0 29Q3 21 10 23Q17 26 24 22Q19 31 11 29Q5 27 0 30'
  };
  const xs=[0,42,60,101,135,166,196,243,268,312,351,387,438,482,522,541];
  return <g data-layer="maker" fill="#ecf1f8" fillRule="evenodd" transform="translate(181 1376) scale(1.075 1.06)">
    {[...'electro-harmonix'].map((l,i)=><path key={i} d={ink[l]} transform={'translate('+xs[i]+' 0)'}/>)}
  </g>;
}
function ModelName(){
 return <>
 <g data-layer="name" transform="translate(201 731)" stroke="#eff5f9" strokeWidth="5.05" strokeLinejoin="round" fill="none">
   <path d="M37 39V19A18 18 0 0 0 1 19V63Q1 81 18 81Q38 81 38 100V144A18.5 18.5 0 0 1 1 144V124 M91 24V163 M145 20V162H178 M249 2H217V162H249 M218 80H243 M294 163V1L333 163V1 M414 42V20A18 18 0 0 0 378 20V144A18 18 0 0 0 414 144V122 M492 2H458V162H492 M459 80H486 M535 163V2H552Q572 2 572 22V61Q572 82 553 82H536M553 82Q572 82 572 103V146Q572 160 575 163"/>
 </g>
 <text x="501" y="946" fontFamily="Century Gothic, Arial, sans-serif" fontSize="40" letterSpacing=".98" fontWeight="500" textAnchor="middle" fill="#e1e5eb" textLength="633" lengthAdjust="spacingAndGlyphs" data-layer="function">noise gate/effects loop</text>
 <Maker/>

 </>;
}
function Stripes(){
 return <g data-layer="rays" className="ehx-silver">
  <path d="M254 503L753 450L254 506Z M213 544L815 473L213 548Z M182 574L820 511V525L182 590Z M182 611L820 546V566L182 628Z M182 650L820 581V607L182 666Z M182 677L820 618V648L182 682Z M182 685L820 659V684Z M182 689H820V697Z"/>
  <path d="M182 958H820V965Z M182 967L820 972L182 998Z M182 1007L820 975L182 1035Z M182 1046L820 983V1004L182 1069Z M182 1082L820 1021V1038L182 1098Z M182 1116L820 1061V1072L182 1128Z M200 1157L817 1092L200 1160Z M241 1190L764 1138L241 1193Z"/>
 </g>
}
function Wordmark(){
 return <g transform="translate(310 683)" data-layer="medallion">
   <circle r="69" fill="#17181a"/><circle r="61.4" fill="#a8a6a4"/><circle r="40.4" fill="#191a1c"/>
   {[0,180].map(a=><path key={a} transform={'rotate('+a+')'} fill="#191a1d"
     d="M54.2 -3.4A54.3 54.3 0 0 0 -47 -27.3L-51.2 -29.8L-49.4 -11L-35.3 -22L-40.9 -24A47.3 47.3 0 0 1 47.2 -3.4Z"/>)}
   <path transform="rotate(-3.1)" d="M-27 -15H-11M-19 -15V16M-5 -16V16M6 -16V16M-5 0H6M27 -15H15V15H27M15 0H25" strokeWidth="3.15" fill="none" stroke="#f6f7fa"/>
 </g>
}
function Screen(){
 return <g data-layer="printing">
   <g data-layer="border" fill="none" stroke="#e8eff6" strokeWidth="5.6" strokeLinecap="butt">
     <path d="M150 539V104Q150 74 174 74H826Q851 74 851 100V503M851 648V780 M851 905V1448Q851 1477 825 1477H175Q150 1477 150 1451V916M150 652V763"/>
   </g>
   <Stripes/><Wordmark/><ModelName/>
   <g className="ehx-bold" data-layer="labels">
    {[[284,424,145,'RELEASE'],[720,424,135,'THRESH'],[501,634,209,'REDUCTION']].map(([x,y,w,t])=>
     <text key={t} className={t==='REDUCTION'?'ehx-contrast':undefined} x={x} y={y} fontSize={33} textLength={w} lengthAdjust="spacingAndGlyphs">{t}</text>)}
    {[[150,593,80,'SEND'],[150,839,128,'OUTPUT'],[851,577,116,'RETURN'],[851,840,94,'INPUT']].map(([x,y,w,t])=>
     <text key={t} transform={'translate('+x+' '+y+') rotate(-90)'} y="10" fontSize={31} textLength={w} lengthAdjust="spacingAndGlyphs">{t}</text>)}
   </g>
   <g data-layer="dc" transform="translate(520 142)" fill="none" stroke="#eff4fa" strokeWidth="5.5">
    <text className="ehx-bold" x="-54" y="11" fontSize="31" textLength="51" lengthAdjust="spacingAndGlyphs">9V</text>
    <path d="M24 -7A25 25 0 1 0 24 10M29 0H47M38 -9V9M11 0H25"/>
    <circle r="13" fill="#eaedf6" stroke="none"/><path d="M-7 0H7" stroke="#1b1b1b" strokeWidth="4.3"/>
   </g>
 </g>
}
export function SilencerCase({fail}:{fail:ErrorAction}){
 const pass=(id:string,x:number,y:number,w:number,h:number,layer=id)=><Plate id={'ehx-'+id} {...{x,y,w,h,fail,layer}}/>;
 return <>
   {pass('ports',0,451,1000,528,'sockets')}
   {pass('cast',85,10,838,1558,'case')}
   <Screen/>
   {pass('contact',85,10,838,1558,'contact-shadow')}
   {pass('posts',130,92,740,520,'ferrule')}
   {pass('bezel',458,640,84,84)}
   {pass('seat',374,958,256,268,'foot-nut')}
 </>;
}
