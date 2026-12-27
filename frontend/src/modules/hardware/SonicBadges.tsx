import { memo } from 'react';

// Screen artwork is defined in its own local space. The two rows share
// one S punch. The connector below the first row is part of the last r.
const scriptS='M28 9C31 1 11-2 4 7C-6 21 29 18 28 32C28 46 2 47 1 36C1 31 8 29 14 31';
export const SonicScript=memo(function SonicScript(){
  return <g data-layer="script" aria-label="Super-Sonic" fill="none" stroke="currentColor"
    strokeLinecap="round" strokeLinejoin="round" transform="translate(842 159.5) scale(.96 .79)">
    <g transform="rotate(-18) skewX(-22)" strokeWidth="5.6">
      <path d={scriptS} strokeWidth="6.65"/>
      <path d="M37 18L36 36C36 49 55 42 57 30L58 17L57 37C57 47 67 39 69 35
        M70 18L67 52M70 29C74 13 92 13 92 25C92 39 79 48 69 37
        M91 37C95 39 101 36 102 34M104 30C126 34 130 16 117 16C100 16 95 43 112 43C126 43 132 32 132 21
        M132 21C130 18 132 14 136 14Q140 14 138 19L148 18C146 27 142 34 146 39C152 44 157 36 165 36C179 36 175 51 157 51
        C136 51 127 39 96 50"/>
    </g>
    <g transform="translate(94 26) rotate(-18) skewX(-22) scale(.871 .881)" strokeWidth="5.5">
      <path d={scriptS} strokeWidth="6.6"/>
      <path d="M-15 25L-8 25" strokeWidth="6.25" strokeLinecap="butt"/>
      <path d="M58 25C58 12 38 14 36 30C33 50 58 45 58 25C63 28 70 21 71 18
        M71 18L70 41L71 32C73 18 93 9 92 26L91 37C91 47 104 39 106 31
        M107 18L106 36C106 50 121 37 122 30M142 20C131 10 119 23 122 35C124 48 142 44 149 35"/>
      <path d="M107.5 8L107.7 6.5" strokeWidth="7.5"/>
      <path d="M146 12H152M149 12V18M155 18V12L158 16L161 12V18" strokeWidth="1.48" strokeLinecap="square"/>
    </g>
  </g>;
});

// Domed chrome lettering, recessed enamel tail and four retaining screws
// are independent of the weave. The rib below the name follows the die.
const badge=[
  'M12 146C-6 147 1 109 11 93C16 82 29 67 41 63C58 56 68 75 73 98L82 81C86 73 95 78 92 85L76 122C83 157 86 199 83 224C82 239 62 241 61 227L64 157L57 169C53 176 43 170 46 163L62 124C58 100 52 76 43 80C34 87 28 103 25 120C31 136 25 147 12 146Z',
  'M97 130C74 125 82 103 111 90C118 87 122 95 115 99C88 114 88 125 110 112C120 106 124 113 118 120C95 148 109 160 123 135L135 113L135 129C122 168 84 166 97 130Z',
  'M126 146L135 79C136 72 143 72 145 79L151 108L155 66C156 61 163 60 163 66L157 125C156 131 149 133 147 127L141 101L136 141Z',
  'M180 51L181 21C181 14 191 13 191 20L190 87Q190 98 201 78L204 84Q194 109 182 103C166 129 157 101 163 72Q168 55 180 51ZM180 61C170 61 165 111 176 98C183 90 181 69 180 61Z',
  'M205 61C188 53 198 38 223 25Q231 22 230 30Q199 48 211 51L228 41Q234 41 231 48C209 75 216 90 228 66L237 46L236 66C225 101 193 100 205 61Z',
  'M229 6Q236 -3 242 4L249 11L262 8Q268 7 267 14L264 33Q262 47 274 30L277 27L283 32C265 66 250 60 254 35L257 21L247 24L238 74L229 80L236 21L228 14Q225 8 229 6Z'
].join('');
export const SonicBadge=memo(function SonicBadge({id}:{id:string}){
  const u=(name:string)=>'url(#'+id+name+')';
  const sign='#'+id+'raised';
  return <g data-layer="badge" transform="translate(86 31) scale(.816 .789)">
    <defs>
      <path id={id+'raised'} d={badge} fillRule="nonzero"/>
      <linearGradient id={id+'bright'} x1=".07" y1=".03" x2=".49" y2=".917">
        <stop stopColor="#fdfcf9"/><stop offset=".18" stopColor="#938e88"/>
        <stop offset=".25" stopColor="#f2f2ef"/><stop offset=".37" stopColor="#d7d5ce"/>
        <stop offset=".452" stopColor="#f6f7f5"/><stop offset=".49" stopColor="#b6b5b2"/>
        <stop offset=".52" stopColor="#a5a29e"/><stop offset=".55" stopColor="#bbb9b6"/>
        <stop offset=".66" stopColor="#edece7"/><stop offset=".8" stopColor="#fffefb"/>
        <stop offset="1" stopColor="#8b8b89"/>
      </linearGradient>
      <linearGradient id={id+'rim'} x1=".1" y1=".01" x2=".9" y2=".43">
        <stop stopColor="#554f4a"/><stop offset=".24" stopColor="#aeada6"/>
        <stop offset=".31" stopColor="#fbfbfa"/><stop offset=".68" stopColor="#6c6862"/>
        <stop offset="1" stopColor="#343335"/>
      </linearGradient>
      <filter id={id+'soft'} x="-14%" y="-14%" width="135%" height="135%">
        <feGaussianBlur stdDeviation="3.1"/>
      </filter>
    </defs>
    <g fill="#070608" stroke="#080707" strokeWidth="6" transform="translate(3 6)" opacity=".91" filter={u('soft')}>
      <path d="M35 199L283 39L288 50L31 239Z"/><use href={sign}/>
    </g>
    <g strokeLinejoin="round">
      <path d="M35 199L283 39L288 50L31 239Z" stroke={u('rim')} fill="#151416" strokeWidth="5"/>
      <path d="M35 199L283 39L288 50L31 239Z" stroke="#dbd9d3" fill="#121113" strokeWidth="2.1"/>
      <use href={sign} transform="translate(1 2.8)" fill="#201e1c" stroke="#242222" strokeWidth="2.3"/>
      <use href={sign} transform="translate(0 1.15)" fill="#69675e" stroke={u('rim')} strokeWidth="2.15"/>
      <use href={sign} fill={u('bright')} stroke="#e1dfdd" strokeWidth="1.3" paintOrder="stroke fill"/>
      <use href={sign} fill={u('brushing')} opacity=".12"/>
    </g>
    {[ [44,71],[72,194],[236,10],[283,42] ].map(([x,y],i)=><g key={x} transform={'translate('+x+' '+y+')'}>
      <circle r={i===3?10.6:6.67} fill={u('bright')} stroke="#787570" strokeWidth="1.24"/>
      {i===3 ? <g fill="#4a4947" stroke="#52514e" strokeWidth="1.25">
        <circle r="7.5" fill="none"/>
        <path d="M-2.8 4V-4H.4C3.9-4 3.9.4.4.4H-2.8M.3.4L3.1 4" fill="none" strokeWidth="1.8"/>
      </g> : <svg x="-8.6" y="-8.6" width="17.2" height="17.2" viewBox={(i%2)+' '+(i>>1)+' 1 1'} overflow="hidden">
        <image href="/factory/hardware/parts/phillips.webp" width="2" height="2"/>
      </svg>}
    </g>)}
  </g>;
});
