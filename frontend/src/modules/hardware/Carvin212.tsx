import { memo, useId, type CSSProperties } from 'react';
import { Housing } from './Housing';
import type { Baffle } from './baffles';

// The 212V has one pressed front sheet, with solid margins and four screw
// clearances. Reuse the pre-assembly layers of the 0.9.4 illustration. Never
// lay a second mesh over an already perforated cabinet or tile the holes.
const stock='/factory/hardware/stock/212v/';
const width=1532, height=1027;
const X=(x:number)=>1000*x/width;
const Y=(y:number)=>1000*y/height;
const cones=[[437,487],[1091.5,487]];
const art={x:0,y:0,width:1000,height:1000,preserveAspectRatio:'none'};

export const Carvin212 = memo(function Carvin212({face,fail}: {face:Baffle;fail():void}){
  const prefix='c212-'+useId().replace(/[^a-zA-Z0-9]/g,'');
  const url=(suffix:string)=>'url(#'+prefix+suffix+')';
  const base='#'+prefix+'base';
  const opening={x:X(77),y:Y(96),width:X(1379),height:Y(835)};
  return <svg className="hp-baffle hp-212v" aria-hidden="true" data-inches={face.inches}
    data-fabric="steel" data-voice="GT12" viewBox="0 0 1000 1000" preserveAspectRatio="none"
    style={{'--cone-opacity':face.opacity} as CSSProperties}>
    <defs>
      <image id={prefix+'base'} width={width} height={height} href={stock+'carvin-open.png'} onError={fail}/>
      <clipPath id={prefix+'case'}>
        <path clipRule="evenodd" d="M0 0H1532V1027H0ZM78 97H1455V930H78Z"/>
      </clipPath>
      {cones.map(([cx,cy],i)=><pattern key={i} id={prefix+'driver'+i} patternUnits="objectBoundingBox"
        viewBox={[cx-310,cy-323,620,646].join(' ')} preserveAspectRatio="none" width="1" height="1">
        <use href={base}/>
      </pattern>)}
      <radialGradient id={prefix+'cloth'} cx=".48" cy=".45" r=".7">
        <stop stopColor="#181719"/><stop offset=".77" stopColor="#121112"/>
        <stop offset="1" stopColor="#060607"/>
      </radialGradient>
      <linearGradient id={prefix+'lip'} x1="0" x2="0" y1="0" y2="1">
        <stop stopColor="#000" stopOpacity=".83"/><stop offset=".05" stopColor="#000" stopOpacity="0"/>
        <stop offset=".97" stopColor="#000" stopOpacity="0"/><stop offset="1" stopColor="#000" stopOpacity=".36"/>
      </linearGradient>
    </defs>
    <g className="hp-aperture">
      <g data-layer="grille"><rect {...opening} fill={url('cloth')}/></g>
      <rect {...opening} className="hp-base" display="none" fill={url('cloth')}/>
      <g data-layer="cones" className="hp-speakers">
        {/* One photograph lookup per driver. The ellipse is both the
            silhouette and the exact boundary used by the geometry check. */}
        {face.drivers.map(([cx,cy,r],i)=><ellipse key={i} data-cone={i} cx={cx} cy={cy}
          rx={r} ry={r*face.ratio} fill={url('driver'+i)}/>)}
      </g>
      <g data-layer="recess"><rect {...opening} fill={url('lip')}/></g>
    </g>
    <g data-layer="enclosure">
      <Housing id={prefix+'zones'} slug={face.slug} crop={[0,0,1000,1000]} cabinet>
        <g transform={'scale('+X(1)+' '+Y(1)+')'}>
          <use href={base} clipPath={url('case')}/>
        </g>
      </Housing>
    </g>
    <image className="hp-cover" data-layer="weave" {...art} href={stock+'carvin-grille.png'} onError={fail}/>
    <image data-layer="badge" {...art} href={stock+'carvin-badge.png'} onError={fail}/>
  </svg>;
});
