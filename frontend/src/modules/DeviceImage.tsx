import { isCabinetStudy } from './hardware/cabinetStudies';
import './hardware/cabinet-card.css';
import { memo, useState, type CSSProperties } from 'react';
import { JetCard } from './hardware/JetCard';
import { PowerballCard } from './hardware/PowerballCard';
import { hasMetalCard, MetalCard } from './hardware/MetalCard';
import { hasStudyCard, StudyCard } from './hardware/StudyCard';
import { MarkIICCard } from './hardware/MarkIICCard';
import { VH4Card } from './hardware/VH4Card';
import { JazzCard } from './hardware/JazzCard';
import { HiampCard } from './hardware/HiampCard';
import { PeaveyCard } from './hardware/PeaveyCard';
import { V3MCard } from './hardware/V3MCard';
import { JVMCard } from './hardware/JVMCard';
import { ShimmerCard } from './hardware/ShimmerCard';
import { OctaveCard } from './hardware/OctaveCard';
import type { Effect, EquipmentPoint, EquipmentRect, Slot } from '../api';
import { EquipmentSprite } from './EquipmentSprite';
import { cardArt } from './hardware/cardArt';

type Props = { id: string; src: string; thumbnail?: Effect['thumbnail']; className?: string;
  boardValues?: Slot['boardValues']; bypassed?: boolean; instance?: Slot['instance'] };

// Keep the full device in the same proportions in the library, board and drag preview.
export const DeviceImage = memo(function DeviceImage({ id, src, thumbnail, className = '', boardValues, bypassed, instance }: Props) {
  const [unavailable, setUnavailable] = useState<string>();
  const art = cardArt(id);
  // If a board animation fails, keep the static card of the same design.
  const card = art?.slug;
  if (card === 'jazz-combo' && boardValues && unavailable !== id) {
    return <JazzCard className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card && hasMetalCard(card) && boardValues && unavailable !== id) {
    return <MetalCard name={card} className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card && hasStudyCard(card) && boardValues && unavailable !== id) {
    return <StudyCard name={card} className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card === 'mark-iic-plus' && boardValues && unavailable !== id) {
    return <MarkIICCard className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card === 'vh4' && boardValues && unavailable !== id) {
    return <VH4Card className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card === 'powerball' && boardValues && unavailable !== id) {
    return <PowerballCard className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card === 'jca100h' && boardValues && unavailable !== id) {
    return <JetCard className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card === 'hiamp' && boardValues && unavailable !== id) {
    return <HiampCard className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card === 'v3m' && boardValues && unavailable !== id) {
    return <V3MCard className={className} values={boardValues} active={!bypassed} instance={instance} fail={() => setUnavailable(id)}/>;
  }
  if (card === 'sj50' && boardValues && unavailable !== id) {
    return <PeaveyCard className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card === 'jvm410hjs' && boardValues && unavailable !== id) {
    return <JVMCard className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card === 'shimmer' && boardValues && unavailable !== id) {
    return <ShimmerCard className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (card === 'ultimate-octave' && boardValues && unavailable !== id) {
    return <OctaveCard className={className} values={boardValues} active={!bypassed} fail={() => setUnavailable(id)}/>;
  }
  if (art)
    return <img className={className} data-card={art.slug} data-cabinet-study={isCabinetStudy(art.slug)||undefined} src={art.src}
      alt="" loading={instance ? 'eager' : 'lazy'} decoding="async" draggable={false}/>;
  return <PackageImage instance={instance} src={src} thumbnail={thumbnail} className={className}/>;
});

function PackageImage({ src, thumbnail, instance, className = '' }: Omit<Props, 'id'>) {
  const [ratio, setRatio] = useState(4 / 3);
  if (!thumbnail) return <img className={className} src={src} alt="" draggable={false} loading={instance ? 'eager' : 'lazy'}/>;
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
      <img src={src} alt="" draggable={false} loading={instance ? 'eager' : 'lazy'} onLoad={event => {
        const { naturalWidth, naturalHeight } = event.currentTarget;
        if (naturalHeight) setRatio(naturalWidth / naturalHeight);
      }}/>
      <span className="device-front" style={{ height: crop / 10 + '%' }}>
        <span className="device-panel" style={{ height: amp.flip ? '200%' : '100%' }}>
          <img src={front} alt="" draggable={false} loading={instance ? 'eager' : 'lazy'}/>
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
