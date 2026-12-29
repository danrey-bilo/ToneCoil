/** Raised-corner 1970s MXR block mark, drawn as registration-safe outlines. */
export function MxrMark({x,y,w,ink}:{x:number;y:number;w:number;ink:string}){
 const k=w/360;
 return <g transform={'translate('+x+' '+y+') scale('+k+')'} fill={ink} data-layer="maker">
  <rect x="7.5" y="7.5" width="345" height="128" rx="26.4" fill="none" stroke={ink} strokeWidth="14.6"/>
  <path d="M37 104V40H66L86 74 105 40H134V104H113V66L92 104H79L58 66V104Z"/>
  <path d="M140 40H168L183 60 200 40H226L198 71 226 104H201L183 83 165 104H140L168 71Z"/>
  <path fillRule="evenodd" d="M232 104V40H301Q323 40 323 56V64Q323 73 313 76Q323 78 323 88V104H300V92Q300 86 293 86H254V104ZM254 57V70H295Q301 70 301 64Q301 57 295 57Z"/>
 </g>;
}
