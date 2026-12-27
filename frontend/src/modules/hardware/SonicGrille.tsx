import { memo, useId, type CSSProperties } from 'react';
import { driverRect, type Baffle } from './baffles';
import { Housing } from './Housing';
import { SonicBadge } from './SonicBadges';
import './super-sonic.css';

const W=1254, H=704;
const physical='scale('+1000/W+' '+1000/H+')';
const opening='M51.5 -2H1202V612Q1202 618 1196 618H57Q51.5 618 51.5 612Z';
// The single Vintage 30 is mounted behind a baffle. Its gasket, frame and
// screw heads are behind wood. Only the 283 mm circular cutout is visible.
export const SonicGrille=memo(function SonicGrille({face,art,fail}:{
  face:Baffle; art:string; fail():void;
}){
  const id='ss-'+useId().replace(/[^a-zA-Z0-9]/g,'');
  const u=(name:string)=>'url(#'+id+name+')';
  const base='#'+id+'source';
  const [cx,cy,r]=face.drivers[0];
  const radius=r*283/309*W/1000;
  const hole={cx:cx*W/1000,cy:cy*H/1000,r:radius};
  return <svg className="hp-baffle hp-sonic" viewBox="0 0 1000 1000" preserveAspectRatio="none" aria-hidden="true"
    data-fabric="silver" data-voice={face.voice} data-inches={face.inches}
    style={{'--cone-opacity':face.opacity} as CSSProperties}>
    <defs>
      <image id={id+'source'} width="1254" height="798" href={art} onError={fail}/>
      <clipPath id={id+'shell'}><path clipRule="evenodd" d={'M0 0H1254V666H1185V660H70V666H0Z'+opening}/></clipPath>
      <clipPath id={id+'cloth'}><path d={opening}/></clipPath>
      <clipPath id={id+'cutout'}><circle {...hole}/></clipPath>
      <pattern id={id+'brushing'} patternUnits="userSpaceOnUse" width="207" height="192" viewBox="0 0 512 512">
        <image href="/factory/hardware/stock/brush.webp" width="512" height="512"/>
      </pattern>
      <pattern id={id+'panel'} patternUnits="userSpaceOnUse" width="359" height="359" viewBox="0 0 512 512">
        <image href="/factory/hardware/stock/paint.webp" width="512" height="512"/>
      </pattern>
      <linearGradient id={id+'fold'} x1=".1" y1="0" x2=".8" y2="1">
        <stop stopColor="#0d0d0d"/><stop offset=".29" stopColor="#1c1c1c"/>
        <stop offset=".79" stopColor="#4a4442"/><stop offset="1" stopColor="#24231f"/>
      </linearGradient>
      <radialGradient id={id+'well'} cy=".52" r=".516">
        <stop offset=".8" stopColor="#010103" stopOpacity="0"/>
        <stop offset=".93" stopColor="#040404" stopOpacity=".29"/>
        <stop offset=".976" stopColor="#040404" stopOpacity=".54"/>
        <stop offset="1" stopColor="#020203" stopOpacity=".92"/>
      </radialGradient>
      <linearGradient id={id+'shade'} x1="0" x2="0" y1="0" y2="1">
        <stop stopColor="#020304" stopOpacity=".86"/><stop offset=".014" stopColor="#020303" stopOpacity=".33"/>
        <stop offset=".048" stopColor="#060606" stopOpacity=".045"/><stop offset=".19" stopColor="#090907" stopOpacity="0"/>
        <stop offset=".92" stopColor="#070707" stopOpacity=".055"/><stop offset=".99" stopColor="#040303" stopOpacity=".195"/>
        <stop offset="1" stopColor="#020202" stopOpacity=".58"/>
      </linearGradient>
      <linearGradient id={id+'edges'}>
        <stop stopColor="#060606" stopOpacity=".83"/><stop offset=".006" stopColor="#070707" stopOpacity=".26"/>
        <stop offset=".024" stopColor="#0c0b09" stopOpacity=".068"/><stop offset=".11" stopColor="#1a180f" stopOpacity="0"/>
        <stop offset=".92" stopColor="#060606" stopOpacity="0"/><stop offset=".992" stopColor="#050404" stopOpacity=".16"/>
        <stop offset="1" stopColor="#060606" stopOpacity=".82"/>
      </linearGradient>
    </defs>
    <g transform={physical}>
      <g data-layer="feet">
        {[88,1166].map(x=><image key={x} x={x-33} y="654" width="66" height="24"
          href="/factory/hardware/stock/sonic-boot.webp" onError={fail}/>)}
      </g>
      <g data-layer="enclosure" clipPath={u('shell')}>
        <Housing id={id+'areas'} slug={face.slug} crop={[0,0,W,H]} cabinet>
          <use href={base} transform={'scale(1 '+H/798+')'}/>
        </Housing>
      </g>
      <g className="hp-aperture" clipPath={u('cloth')}>
        <g data-layer="grille">
          <rect x="51" width="1152" height="619" fill="#222222"/>
          <rect x="51" width="1152" height="619" fill={u('panel')} opacity=".58"/>
          <circle {...hole} fill="#090807" stroke="#131212" strokeWidth="4.3"/>
        </g>
        <g clipPath={u('cutout')}>
          <g transform={'scale('+W/1000+' '+H/1000+')'} data-layer="cones" className="hp-speakers">
            <image data-cone="0" {...driverRect(face,face.drivers[0])} preserveAspectRatio="none"
              href="/factory/hardware/parts/vintage30.webp" onError={fail}/>
          </g>
          <g data-layer="aperture">
            <circle {...hole} fill={u('well')}/>
            <circle {...hole} cy={hole.cy+4} fill="none" stroke="#0a0908" strokeWidth="10"/>
            <circle {...hole} fill="none" stroke={u('fold')} strokeWidth="5.6"/>
            <circle {...hole} fill="none" stroke={u('panel')} strokeWidth="5.55" opacity=".273"/>
          </g>
        </g>
        {/* One continuous tinsel sheet. No seams, repeated tile or second
            cloth in the top fragment. The grille has its own exposure. */}
        <image className="hp-cover" data-layer="weave" x="50" y="-1" width="1154" height="621"
          preserveAspectRatio="none" href="/factory/hardware/stock/sonic-silver.webp" opacity=".955" onError={fail}/>
        <g data-layer="recess">
          <rect x="51" width="1152" height="619" fill={u('shade')}/>
          <rect x="51" width="1152" height="619" fill={u('edges')}/>
        </g>
      </g>
      <SonicBadge id={id}/>
    </g>
  </svg>;
});
