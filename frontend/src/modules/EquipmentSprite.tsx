import type { EquipmentRect } from '../api';

// Per-parameter frames use the same normalized scale as the face they overlay.
export const frameSize = (frame: EquipmentRect) => ({
  width: frame[2] / 10 + '%', height: frame[3] / 10 + '%'
});

export function EquipmentSprite({ frame, className = '' }: { frame: EquipmentRect; className?: string }) {
  const [x, y, width, height] = frame;
  return <span aria-hidden="true" className={'equipment-sprite ' + className} style={{
    backgroundSize: (100000 / width) + '% ' + (100000 / height) + '%',
    backgroundPosition: (width === 1000 ? 0 : 100 * x / (1000 - width)) + '% '
      + (height === 1000 ? 0 : 100 * y / (1000 - height)) + '%'
  }}/>;
}
