import { memo, useRef, useState, type CSSProperties, type ReactNode } from 'react';
import { send, type Slot, type Translate, type ControlField, type Field } from '../api';
import { ExactValue } from './ExactValue';
import { Rotary } from './Rotary';
import { useFieldEdit } from './useFieldEdit';
import { networkImage, liteNetworkImage } from './namArtwork';
import { ImpulsePreview } from './CategoryArt';
import { impulseFormat, modelName, type PedalKind } from './localAudio';
import './audio-pedal.css';

type PanelProps = { slot: Slot; tr: Translate; generation: string };

function Chassis({ kind, footswitch, model, output, mode, lite, peaks, format }: {
  kind: PedalKind; footswitch?: ReactNode; model: ReactNode; output?: ReactNode; mode?: ReactNode;
  lite?: boolean; peaks?: number[]; format?: string;
}) {
  return <span className={kind + '-chassis audio-chassis'}>
    <span className="audio-brand" aria-hidden="true"><em>{kind.toUpperCase()}</em> TONECOIL</span>
    <span className={kind + '-glass audio-glass'}>
      {model}
      {kind === 'ir' ? <>
        <ImpulsePreview peaks={peaks}/>
        {format && <span className="ir-format">{format}</span>}
      </> : <img className="nam-network" src={lite ? liteNetworkImage : networkImage} draggable={false} alt=""/>}
    </span>
    {output ?? <span className="audio-dial"><span className="parameter-dial"><i/></span></span>}
    {mode}
    <span className={kind + '-lamp audio-lamp'} aria-hidden="true"/>
    {footswitch}
    <span className="audio-bypass" aria-hidden="true">BYPASS</span>
  </span>;
}

export const AudioTile = memo(function AudioTile({ kind, device, className = '' }: {
  kind: PedalKind;
  device: Pick<Slot, 'name' | 'irPreview' | 'namMode' | 'namFormat' | 'pedalOutputDb'> & Partial<Pick<Slot, 'bypassed'>>;
  className?: string;
}) {
  const mode = device.namMode ?? (device.namFormat === 'A2' ? 'a2' : undefined);
  // The pedal's 270-degree sweep runs from -60 to +12 dB.
  const dial = { '--angle': (90 + (device.pedalOutputDb ?? 0) * 270 / 72) + 'deg' } as CSSProperties;
  return <span className={kind + '-tile audio-tile ' + className} style={dial} data-off={!!device.bypassed} aria-hidden="true">
    <Chassis kind={kind} peaks={device.irPreview}
      model={<span className="audio-model"><span>{modelName(device.name)}</span></span>}
      lite={mode === 'lite'}
      mode={mode && <span className="nam-switch" data-lite={mode === 'lite'}>
        <span className="nam-lever"><span className="nam-mount"/></span>
      </span>}/>
  </span>;
});

function Output({ slot, source, generation, tr }: PanelProps & { source: ControlField }) {
  const { field, update } = useFieldEdit(source, slot.instance, generation);
  const label = tr('nam.volume');
  const text = (value: number) => (value > 0 ? '+' : '') + value.toFixed(1).replace('.', tr('preference.decimalSeparator'));
  const local = { ...field, name: label };
  return <>
    <span className="audio-dial">
      <Rotary slot={slot} field={local} tr={tr} update={update} format={value => text(value) + ' dB'}/>
    </span>
    <span className="audio-readout">
      <span className="audio-output">{label}</span>
      <ExactValue field={local} text={text(field.value)} setValue={update} tr={tr}/>
    </span>
  </>;
}

type Mode = Extract<Field, { kind: 'choice' }>;

function ModeSwitch({ slot, source, generation, tr }: PanelProps & { source: Mode }) {
  const { field, update } = useFieldEdit(source, slot.instance, generation);
  const lite = field.value === 1;
  const drag = useRef<{ id: number; y: number; direction?: boolean } | undefined>(undefined);
  const skipClick = useRef(false);
  const [preview, setPreview] = useState<boolean>();
  const label = (index: number) => field.items[index] === 'Full' ? tr('nam.full') : field.items[index];
  return <span className="nam-switch" data-lite={preview ?? lite}>
    <span aria-hidden="true">{label(0)}</span>
    <button className="nam-lever" type="button" data-parameter={field.key} role="switch"
      aria-label={label(1)} aria-checked={lite} title={tr('nam.switch', { name: label(lite ? 0 : 1) })}
      onPointerDown={event => {
        if (!event.isPrimary || event.button !== 0) return;
        skipClick.current = false;
        drag.current = { id: event.pointerId, y: event.clientY };
        event.currentTarget.setPointerCapture(event.pointerId);
      }}
      onPointerMove={event => {
        const start = drag.current;
        if (!start || event.pointerId !== start.id) return;
        const delta = event.clientY - start.y;
        const nearStart = Math.abs(delta) < 5;
        if (nearStart && start.direction === undefined) return;
        start.direction = nearStart ? lite : delta > 0;
        setPreview(start.direction);
      }}
      onPointerUp={event => {
        const start = drag.current;
        if (!start || event.pointerId !== start.id) return;
        drag.current = undefined;
        setPreview(undefined);
        if (start.direction === undefined) return;
        skipClick.current = true;
        if (start.direction !== lite) update(start.direction ? 1 : 0);
      }}
      onLostPointerCapture={event => {
        if (drag.current?.id !== event.pointerId) return;
        drag.current = undefined;
        setPreview(undefined);
      }}
      onClick={event => {
        if (!skipClick.current || !event.detail) update(lite ? 0 : 1);
        skipClick.current = false;
      }}
      onKeyDown={event => {
        if (event.key !== 'ArrowUp' && event.key !== 'ArrowDown') return;
        event.preventDefault();
        const value = event.key === 'ArrowUp' ? 0 : 1;
        if (value !== field.value) update(value);
      }}><span aria-hidden="true" className="nam-mount"/></button>
    <span aria-hidden="true">{label(1)}</span>
  </span>;
}

export function AudioPanel({ kind, slot, tr, generation, changeModel, magnified }: PanelProps & {
  kind: PedalKind; changeModel(): void; magnified?: boolean;
}) {
  const level = slot.fields.find((field): field is ControlField => field.kind === 'control' && field.key === 'output_db');
  const mode = kind === 'nam' ? slot.fields.find((field): field is Mode =>
    field.kind === 'choice' && field.key === 'nam_mode' && field.items.length === 2) : undefined;
  const name = modelName(slot.name);
  const props = { slot, generation, tr };
  return <div className={kind + '-panel audio-panel'} data-off={slot.bypassed} data-magnified={!!magnified}>
    <Chassis kind={kind} peaks={slot.irPreview} format={kind === 'ir' ? impulseFormat(slot, tr) : undefined} model={
      <button type="button" className={kind + '-model audio-model'} aria-haspopup="dialog" title={name}
        aria-label={tr(kind === 'ir' ? 'ir.changeModel' : 'nam.changeModel', { name })} onClick={changeModel}>
        <span>{name}</span><svg viewBox="0 0 20 12" aria-hidden="true">
          <path d="M2 2L10 10L18 2" stroke="currentColor" fill="none" strokeWidth="2.3" strokeLinecap="round"/>
        </svg>
      </button>
    } output={level ? <Output {...props} source={level}/> :
      <span className="audio-loading" role="status">{tr('module.loadingControls')}</span>}
      mode={mode && <ModeSwitch {...props} source={mode}/>} lite={mode?.value === 1}
      footswitch={
        <button type="button" className={kind + '-power audio-power'} aria-label={tr('board.bypass', { name })} aria-pressed={slot.bypassed}
          title={tr(slot.bypassed ? 'board.bypassed' : 'board.on')} disabled={slot.canBypass === false}
          onClick={() => send('bypass', { instance: slot.instance, generation, value: !slot.bypassed })}/>
      }
    />
  </div>;
}
