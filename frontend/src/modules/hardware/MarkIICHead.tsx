import { hardwareFile } from './hardwareFiles';
import plates from './markIICLayers.json';
import './mark-iic-plus.css';

type Props = { rear: boolean; leads?: boolean; powered: boolean; fail(): void };

const cables = new Set(['input-lead', 'speaker-pair', 'mains-lead']);
const fuseLetters = Array.from('FUSE • FUSE • ');

// Each pass was rendered from a single short chassis. Cables are in front
// of the printed edge, with the part wrapping round the side occluded.
export function MarkIICHead({ rear, leads = false, powered, fail }: Props) {
  const view = rear ? plates.rear : plates.front;
  return <g transform={rear ? 'translate(0 960)' : undefined}>
    {view.map(({layer, file, x, y, w, h}) => cables.has(layer) === leads &&
      <image key={file} data-layer={layer} data-warm={layer==='heaters' ? powered : undefined}
        x={x} y={y} width={w} height={h} href={hardwareFile('stock/'+file)} onError={fail}/>)}
    {rear && !leads && <>
      <g data-layer="fuse-ink" transform="translate(435 270)" fill="#e1d6bb">
        {fuseLetters.map((ch, i) => <text key={i} fontSize={10.8} fontFamily="Arial, sans-serif"
          fontWeight="bold" transform={'rotate('+(i*360/fuseLetters.length-57)+')'}
          textAnchor="middle" y={-15.35}>{ch}</text>)}
      </g>
      <g data-layer="factory-mark" stroke="#181411" fill="none" strokeLinecap="round">
        <path d="M215 204 Q232 200 246 197 M227 186 Q229 202 233 215" strokeWidth="5.3" opacity=".8"/>
        <path d="M215 202 Q234 198 245 197 M226 186 Q229 201 231 214" strokeWidth="1.46" opacity=".84"/>
      </g>
    </>}
  </g>;
}
