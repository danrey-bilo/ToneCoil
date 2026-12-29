import type { CardProps } from './BoardCard';
import artwork from './metalCards.json';

type Sheet = {
  width: number;
  height: number;
  controls: Record<string, { box: number[]; min: number; max: number; initial: number }>;
  led?: number[];
};

const cards: Record<string, Sheet> = artwork;
export const hasMetalCard = (name: string) => Object.prototype.hasOwnProperty.call(cards, name);

// Each sheet holds 33 samples of the physical control, from minimum to
// maximum, in a 6 x 6 grid. The LED is a separate layer tied to this slot.
export function MetalCard({ name, values, active, className, fail }: CardProps & { name: string }) {
  const { width, height, controls, led } = cards[name];
  const base = '/factory/hardware/views/' + name + '-';
  const size = ([x, y, w, h]: number[]) => ({
    x: x * width, y: y * height, width: w * width, height: h * height
  });

  return <span aria-hidden="true" className={className + ' board-card metal-board-card'}>
    <img data-card={name} src={base + 'base.webp'} alt="" draggable={false}
      style={{ display: 'block', width: '100%', height: '100%', objectFit: 'contain' }} onError={fail}/>
    <svg viewBox={'0 0 ' + width + ' ' + height} width="100%" height="100%"
      style={{ position: 'absolute', inset: 0 }}>
      {Object.entries(controls).map(([key, { box, min, max, initial }]) => {
        const amount = ((values[key] ?? initial) - min) / (max - min);
        const frame = Math.round(Math.max(0, Math.min(1, amount)) * 32);
        const view = [frame % 6, Math.floor(frame / 6), 1, 1].join(' ');
        return <svg key={key} data-card-part={key} data-frame={frame} {...size(box)}
          viewBox={view} overflow="hidden" preserveAspectRatio="none">
          <image href={base + key.toLowerCase() + '.webp'} width="6" height="6"
            preserveAspectRatio="none" onError={fail}/>
        </svg>;
      })}
      {led && <image data-card-part="@power" data-frame={Number(active)}
        href={base + 'led-' + Number(active) + '.webp'} {...size(led)}
        preserveAspectRatio="none" onError={fail}/>}
    </svg>
  </span>;
}
