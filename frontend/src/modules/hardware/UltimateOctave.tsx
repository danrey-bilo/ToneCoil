import { SurfaceLayer } from './SurfaceLayer';
import type { Page } from './design';
import './ultimate-octave.css';

// One ink screen, with a second smaller hand on the maker's mark. The
// lower-case loops are drawn as strokes so there is no system font fallback.
function Script({ink}:{ink:string}) {
  return <g data-layer="script" transform="translate(405 532) scale(1.293 1.275)"
    fill="none" stroke={ink} strokeWidth="8.6" strokeLinejoin="round" strokeLinecap="round">
    <g data-lettering="Ultimate">
      <path d="M12 5C8 27 -3 79 17 81C38 85 48 39 52 5Q42 70 46 81L52 82"/>
      <path d="M56 69C95 38 92 3 82 4C71 6 65 78 79 81C95 84 114 57 125 23C119 54 110 86 122 83Q133 80 161 51C163 109 197 79 224 42L216 83C247 39 259 20 245 86Q272 33 279 68C282 92 292 86 316 64"/>
      <path d="M106 27L140 28M166 24l4-7" strokeWidth="10.6"/>
      <path d="M344 46C323 45 293 76 306 83C313 88 336 63 342 55Q327 118 380 36M387 14Q366 101 393 81C404 73 408 66 421 63C452 55 444 31 420 55C396 79 424 103 445 73M362 28L400 29"/>
    </g>
    <g transform="translate(509 0)" data-lettering="Octave">
      <path d="M22 6C2 45 -6 81 23 82C60 84 78 -1 39 7Q21 9 10 34"/>
      <path d="M72 66Q109 36 109 46C105 51 79 60 82 74C89 96 128 77 146 22Q125 103 148 85Q157 78 171 66M122 28H156"/>
      <path d="M199 46C178 45 149 76 162 83C170 89 190 64 198 55Q189 109 227 65L235 48Q229 123 265 47"/>
      <path d="M271 71C304 62 322 34 293 49C272 60 270 106 307 77L312 71"/>
    </g>
    <path d="M838 69H851M844 69V88M858 88V69L864 81L870 69V88" strokeWidth="4.3" strokeLinecap="square"/>
  </g>;
}

function Signature({ink}:{ink:string}) {
  return <g data-layer="badge" fill="none" stroke={ink}
    strokeLinejoin="round" strokeLinecap="round" transform="translate(736 909) scale(1.218 1.292)">
    <path strokeWidth="7.5" d="M3 16Q17 5 41 6Q41 29 7 55M10 37L41 29"/>
    <path strokeWidth="7.2" d="M50 32C34 55 40 61 66 32Q46 73 86 44C123 3 105 -4 88 22Q63 80 110 43C150 0 128 -3 114 23Q90 77 143 37L154 21Q118 82 165 49"/>
    <path strokeWidth="6.8" d="M141 32L161 28M185 34C176 24 152 58 170 57C187 56 194 24 181 34Q180 56 205 36M207 34L196 57C230 19 226 27 214 55Q220 63 241 44C273 24 243 20 237 45Q234 68 258 48"/>
  </g>;
}

const jacks=[
  '/factory/hardware/stock/octave-out.webp',
  '/factory/hardware/stock/octave-in.webp',
  '/factory/hardware/stock/octave-dc.webp'
];

export function UltimateOctave({page,prefix,fail}:{page:Page;prefix:string;fail():void}) {
  const ink='url(#'+prefix+'yellow)';
  return <>
    <defs>
      <pattern id={prefix+'yellow'} patternUnits="userSpaceOnUse" width="285" height="285">
        <rect width="285" height="285" fill={page.ink}/>
        <rect width="285" height="285" fill={'url(#'+prefix+'paint)'} opacity=".16"/>
      </pattern>
    </defs>
    {jacks.map((file,i)=>
      <image key={i} data-layer={i===2?'dc':'sockets'} href={file}
        x={[480,1102,1654][i]} y={0} width={186} height={72} onError={fail}/>)}
    <SurfaceLayer data-layer="case" href="/factory/hardware/stock/octave-case.webp" width={1920} height={1080} onError={fail}/>
    <Script ink={ink}/>
    <Signature ink={ink}/>
    <g data-layer="print" fill={ink}>{page.print.map(({ x,y,text,size,width,color },i)=>
      <text key={i} x={x} y={y+size*.339} fontSize={size}
        fill={color} textLength={width} lengthAdjust="spacingAndGlyphs">{text}</text>)}</g>
  </>;
}
