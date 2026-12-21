import { networkImage } from './namArtwork';

function Amp() {
  return <>
    <path d="M92 15v-3q0-5 5-5h26q5 0 5 5v3M35 83v5h15v-5m120 0v5h15v-5" strokeWidth="3" />
    <rect x="22" y="15" width="176" height="68" rx="8" />
    <rect x="29" y="22" width="162" height="36" rx="3" strokeOpacity=".6" />
    <path d="M33 35h49m56 0h49M33 40h49m56 0h49M33 45h49m56 0h49" opacity=".32"/>
    <path d="M92 40h9l5-8 7 16 5-8h10" strokeWidth="2.4" fill="none"/>
    <path d="M30 63h160v14H30z" fill="currentColor" fillOpacity=".15" strokeOpacity=".65"/>
    <circle cx="40" cy="70" r="3" fill="currentColor"/>
    <path d="M50 67v6m6-6v6" strokeWidth="2.5"/>
    {[60, -35, 40, -55, 75, 0, 30].map((angle, i) =>
      <g key={i} transform={'translate(' + (74 + 14 * i) + ' 70) rotate(' + angle + ')'}>
        <circle r="4.3"/><path d="M0-4v3"/>
      </g>)}
    <circle cx="180" cy="70" r="3.3"/>
  </>;
}

function Cabinet() {
  return <>
    <rect x="59" y="4" width="102" height="86" rx="6"/>
    <rect x="65" y="10" width="90" height="74" rx="2" strokeOpacity=".5"/>
    {[89, 131].map(x => [30, 64].map(y =>
      <g transform={'translate(' + x + ' ' + y + ')'} key={x + '-' + y}>
        <circle r="15"/><circle r="11.5" strokeOpacity=".53"/>
        <circle r="5" fill="currentColor" fillOpacity=".27"/>
      </g>))}
    <path d="M71 92h9m60 0h9" strokeWidth="3"/>
  </>;
}

function Pedals() {
  return <>{[-1, 1, 0].map(side =>
    <g key={side} transform={'translate(' + (110 + side * 55) + ' 48) rotate(' + side * 9 + ')'}
      opacity={side ? .75 : 1}>
      <rect x="-24" y="-38" width="48" height="76" rx="5"/>
      {[-12, 0, 12].map(x => <g key={x} transform={'translate(' + x + ' -26)'}>
        <circle r="4.3"/><path d="M-1-4v3"/>
      </g>)}
      <circle cy="-12" r="2" fill="currentColor"/>
      <rect x="-19" y="-4" width="38" height="36" rx="3" fill="currentColor" fillOpacity=".12"/>
      <path d="M-14 3h28m-28 4h28" strokeOpacity=".54"/>
      <circle cy="20" r="7"/><circle cy="20" r="3.6" strokeOpacity=".6"/>
    </g>)}</>;
}

const impulse = [1, 1, 2, 1, 3, 5, 43, 21, 33, 39, 20, 6, 32, 24, 14, 23, 8, 18, 19, 9, 15, 11, 6,
  14, 10, 4, 8, 5, 9, 11, 5, 3, 7, 4, 5, 2, 7, 5, 8, 3, 5, 3, 1, 5, 4, 2, 4, 1, 2, 1, 1];

function Waveform({ peaks }: { peaks?: number[] }) {
  const heights = peaks?.length
    ? peaks.map(peak => Number.isFinite(peak) ? Math.round(43 * Math.min(1, Math.max(0, peak))) : 0)
    : impulse;
  const step = 200 / Math.max(heights.length - 1, 1);
  const bars = heights.map((h, i) => `M${Math.round(10 + i * step)} ${48 - h}v${h * 2}`).join('');
  return <path strokeWidth="2.5" d={bars}/>;
}

export function ImpulsePreview({ peaks }: { peaks?: number[] }) {
  const showWave = peaks?.some(peak => Number.isFinite(peak) && peak > 0);
  return <span className="ir-preview" aria-hidden="true">
    <svg viewBox="0 0 220 96" preserveAspectRatio="none" fill="none" stroke="currentColor" strokeLinecap="round">
      <path d="M0 48H220" strokeOpacity=".4"/>
      {showWave && <Waveform peaks={peaks}/>}
    </svg>
  </span>;
}

function signal(category: string) {
  switch (category) {
    case 'Amp': return <Amp/>;
    case 'Cab': return <Cabinet/>;
    case 'Effect': return <Pedals/>;
    case 'Impulse': return <Waveform/>;
    case 'Routing': return <g strokeWidth="2.6">
      <path d="M12 48h36c28 0 23-29 48-29h29c25 0 20 29 48 29h35" fill="none"/>
      <path d="M48 48c28 0 23 29 48 29h29c25 0 20-29 48-29" stroke="#ffb468" fill="none"/>
      <circle cx="48" cy="48" r="7"/><circle cx="173" cy="48" r="7"/>
      <rect x="97" y="7" width="27" height="24" rx="5"/>
      <rect x="97" y="65" width="27" height="24" rx="5" stroke="#ffb468"/>
      <path d="M107 13l7 6-7 6m0 46l7 6-7 6" stroke="#ecf1f3"/>
    </g>;
    default: return <>{[67, 110, 153].map((x, i) =>
      <g key={x}><path d={`M${x} 12v72`}/><rect x={x - 11} y={[27, 55, 16][i]} width="22" height="16" rx="3"/></g>)}</>;
  }
}

export function CategoryArt({ category }: { category: string }) {
  return <span className="category-art" aria-hidden="true">
    {category === 'Neural' ? <img src={networkImage} draggable={false} alt=""/> :
      <svg viewBox="0 0 220 96" fill="#192026" stroke="currentColor" strokeWidth="1.8"
        strokeLinecap="round" strokeLinejoin="round">{signal(category)}</svg>}
  </span>;
}
