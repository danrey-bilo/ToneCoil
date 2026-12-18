import type { EquipmentRect } from '../api';
import { EquipmentSprite } from './EquipmentSprite';

const vh4 = '185e9cde-535b-42ab-abd1-4fbdb52d4808';
const powerball = '88d927a0-e399-4a1d-ac68-0699eee85f02';

export function DialArtwork({ device, amount, frame }: {
  device?: string; amount: number; frame: EquipmentRect;
}) {
  if (device === vh4) {
    // The face and its reflection stay in place as the pointer moves through 157 poses.
    const pose = Math.round(amount * 156);
    const x = pose % 13 * 112;
    const y = Math.floor(pose / 13) * 112;
    return <svg aria-hidden="true" className="equipment-dial-photo vh4-grip"
      viewBox={[x, y + 2, 112, 112].join(' ')}>
      <image href="./vh4Dial.webp" width="1456" height="1456"/>
    </svg>;
  }
  if (device === powerball) {
    // The pointer extends above the circular base. Centre the shaft in the 110-unit cutout.
    return <svg aria-hidden="true" className="equipment-dial-photo powerball-grip" viewBox="-55 -55 110 110">
      <image href="./powerballDial.webp" width="256" height="256"
        transform="scale(.445) translate(-127.3 -138.2)"/>
    </svg>;
  }
  return <EquipmentSprite frame={frame} className="equipment-dial-photo"/>;
}
