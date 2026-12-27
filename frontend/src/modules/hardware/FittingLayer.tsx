import { useId, useState } from 'react';
import { hardwareFile } from './hardwareFiles';
import fittings from './fittings.json';

type Fittings = {
  source: keyof typeof fittings;
  width: number | string;
  height: number | string;
  x?: number | string;
  y?: number | string;
  transform?: string;
  clipPath?: string;
  // Skip fragments below the crop in the separate Jazz head view.
  visibleRows?: number;
  preserveAspectRatio?: string;
  onError?: () => void;
};

// Keep the original SVG coordinates and layer order. A single lossless atlas
// contains the isolated pieces at master resolution, with transparent guards.
// The editor can still show the full original if a packed image is missing.
export function FittingLayer({source, width, height, x, y, preserveAspectRatio, onError, visibleRows, ...layer}: Fittings) {
  const id = 'parts-' + useId().replace(/[^a-zA-Z0-9]/g, '');
  const [unavailable, setUnavailable] = useState('');
  const entry = fittings[source];
  const placement = {x, y, width, height, preserveAspectRatio};
  if (source === unavailable || typeof document === 'undefined')
    return <image {...layer} {...placement} href={hardwareFile('stock/' + source)} onError={onError}/>;
  return <g {...layer}>
    <svg {...placement} viewBox={`0 0 ${entry.width} ${entry.height}`}>
      <defs>
        <image id={id} width={entry.columns} height={entry.rows} preserveAspectRatio="none"
          href={hardwareFile('display/fittings/' + source)} onError={() => setUnavailable(source)}/>
      </defs>
      {entry.parts.map(({x,y,w,h,u,v}) => visibleRows !== undefined && y >= visibleRows ? null :
        <svg key={u + '/' + v} x={x} y={y} width={w} height={h} overflow="hidden" viewBox={`${u} ${v} ${w} ${h}`}>
          <use href={'#' + id}/>
        </svg>
      )}
    </svg>
  </g>;
}
