import { useState, type CSSProperties } from 'react';
import type { Effect, EquipmentPoint, EquipmentRect } from '../api';
import { EquipmentSprite } from './EquipmentSprite';

type Props = { src: string; thumbnail?: Effect['thumbnail']; className?: string };

// Keep the full device in the same proportions in the library, board and drag preview.
export function DeviceImage({ src, thumbnail, className = '' }: Props) {
  const [ratio, setRatio] = useState(4 / 3);
  if (!thumbnail) return <img className={className} src={src} alt="" draggable={false} loading="lazy"/>;
  const { amp, front, sprites, crop } = thumbnail;
  const frames = sprites && amp.sprites ? amp.sprites : {};
  const part = (at: EquipmentPoint, frame?: EquipmentRect, size = 4) => frame && (
    <span key={at.join()} className="device-part" style={{ left: at[0] / 10 + '%', top: at[1] / 10 + '%',
      width: size + '%', aspectRatio: frame[2] / frame[3] }}>
      <EquipmentSprite frame={frame} />
    </span>
  );
  return <span aria-hidden="true" className={'device-combo ' + className} style={{
    '--device-ratio': ratio, '--equipment-sprites': sprites ? 'url("' + sprites + '")' : undefined
  } as CSSProperties}>
    <span className="device-shell">
      <img src={src} alt="" draggable={false} loading="lazy" onLoad={event => {
        const { naturalWidth, naturalHeight } = event.currentTarget;
        if (naturalHeight) setRatio(naturalWidth / naturalHeight);
      }}/>
      <span className="device-front" style={{ height: crop / 10 + '%' }}>
        <span className="device-panel" style={{ height: amp.flip ? '200%' : '100%' }}>
          <img src={front} alt="" draggable={false} loading="lazy"/>
          {Object.entries(amp.anchors).map(([key, at]) => {
            const rocker = amp.indicators && Math.abs(amp.indicators[1][0] - at[0]) < 15;
            const frame = frames['dial.' + key] ?? frames['on.' + key] ?? (rocker ? frames.bright : frames.knob);
            return part(at, frame, rocker ? 1.8 : 3.4);
          })}
          {part(amp.power, frames.powerOn ?? frames.power, 2.8)}
          {amp.indicators && part(amp.indicators[0], frames.pilotOn ?? frames.lamp, 2.1)}
        </span>
      </span>
    </span>
  </span>;
}
