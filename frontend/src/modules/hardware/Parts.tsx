import { memo, useLayoutEffect, useRef, type CSSProperties, type ReactNode } from 'react';
import { PedalPart } from './MetalPedals';
import { slideSpan } from './motion';
import { LitPart, pressTravel, type ButtonCap, type Part } from './lighting';
import type { Color, Control } from './design';

const listeners = new WeakMap<Element, LitPart>();
let observer: ResizeObserver | undefined;

// Only the active editor holds decoded atlases. Resize all instances with a
// single observer, including when a host window changes its DPI.
export function PartView({ id, angle, lightOffset = 0, pose = 0, duration, stroke = false, selector = false, children }: {
  id: Part; angle?: number; lightOffset?: number; pose?: number; duration?: number; stroke?: boolean; selector?: boolean; children?: ReactNode;
}) {
  const root = useRef<HTMLSpanElement>(null);
  const model = useRef<LitPart | undefined>(undefined);
  const rest = useRef(pose);
  const pressed = useRef(false);
  rest.current = pose;
  useLayoutEffect(() => {
    const target = root.current;
    if (!target) return;
    const part = model.current = new LitPart(target,id,lightOffset);
    observer ??= new ResizeObserver(items => {
      const entries: [LitPart, DOMRectReadOnly][] = [];
      for (const item of items) {
        const part = listeners.get(item.target);
        if (part) entries.push([part, item.contentRect]);
      }
      LitPart.resizeGroup(entries);
    });
    listeners.set(target,part);
    observer.observe(target);
    const button = target.closest('button');
    const release = stroke && button ? pressTravel(button, down => {
      pressed.current = down;
      part.plunger(down, rest.current);
    }) : undefined;
    return () => {
      release?.();
      pressed.current = false;
      observer?.unobserve(target);
      listeners.delete(target);
      part.dispose();
      model.current = undefined;
    };
  },[id,stroke,lightOffset]);
  useLayoutEffect(() => {
    if (pressed.current) return;
    if (angle === undefined) model.current?.set(pose,duration);
    else model.current?.degrees(angle,duration,selector);
  },[id,angle,pose,duration,stroke,selector,lightOffset]);
  return <span aria-hidden="true" ref={root} className="hp-part" data-part={id}>{children}</span>;
}

export function Lens({ active, color, mounting = 'diode', style, wired }: {
  active: boolean; color: Color; mounting?: string; style?: CSSProperties; wired?: boolean;
}) {
  return <span aria-hidden="true" className="hp-lens" data-layer="glass" data-on={active}
    data-color={color} data-mount={mounting} data-wired={wired} style={style}>
    <span className="hp-bloom" data-layer="glow"/>
    <span className="hp-glass"><span data-layer="filament"/><span data-layer="reflection"/></span>
  </span>;
}

// A silk-screened skirt is mechanically locked to its shaft. The 12 o'clock
// reference is the white line printed on the fixed chassis. Use the same
// animated DOM transform as the cap so both agree even mid-gesture.
function Skirt({ arc, zero }: { arc: number; zero?: boolean }) {
  const ticks = zero ? 10 : 9;
  return <svg viewBox="-192 -192 384 384" data-layer="skirt" className="hp-skirt">
    {Array.from({length:ticks+1},(_,i)=>
      <g key={i} transform={'rotate('+arc*(.5-i/ticks)+')'}>
        <text y="-66.8" textAnchor="middle" fill="#efe9db" fontSize="23" textLength={i===ticks?24:12.9} lengthAdjust="spacingAndGlyphs">{zero?i:i+1}</text>
        {i<ticks && <path transform={'rotate('+(-arc/(2*ticks))+')'} d="M0 -79v5" strokeWidth="1.75" stroke="#cec5b3"/>}
      </g>)}
  </svg>;
}

export const DialImage = memo(function DialImage({ spec, amount, dragging, selector }: {
  spec: Control; amount: number; dragging: boolean; selector?: boolean;
}) {
  if(spec.visual) return <PedalPart spec={spec} amount={amount} dragging={dragging}/>;
  if (spec.type === 'slider') return <span className="hp-track" data-moving={dragging} aria-hidden="true">
    <span className="cap" style={{ top:(.1+.8*(1-amount))*100+'%', '--hp-throw':amount } as CSSProperties} data-layer="fader">
      {spec.fader?<img className="hp-slider-photo" src="/factory/hardware/parts/mark-fader.webp"
        alt="" draggable={false}/> : <span className="hp-slider-cap"><span/></span>}
    </span>
  </span>;
  const degrees = (spec.datum ?? 0) + (amount - .5) * (spec.arc ?? 270);
  return <span className="hp-dial" data-dial={spec.dial}
    data-angle={degrees.toFixed(3)} data-light-offset={spec.lightOffset} data-datum={spec.datum} data-layer="knob" aria-hidden="true">
    <PartView id={spec.dial!} angle={degrees} lightOffset={spec.lightOffset} duration={dragging?0:undefined} selector={selector}>
      {spec.dial==='skirted' && <Skirt arc={spec.arc??270} zero={spec.skirtZero}/>}
    </PartView>
  </span>;
});

type Face = { state: number; lit: boolean; lamp: Color; spec: Control; dragging: boolean; label?: string };
export const ToggleImage = memo(function ToggleImage({ state, lit, lamp, spec, dragging, label }: Face) {
  if(spec.visual) return <PedalPart spec={spec} amount={state} dragging={dragging} label={label}/>;
  switch(spec.type) {
    case 'pad': return null; // artwork is the complete hinged lid in Faceplate
    case 'foot': return <PartView id={spec.foot??'foot'} stroke/>;
    case 'lever': case 'override': case 'select':
      return <span className="hp-shaft" data-axis={spec.horizontal?'horizontal':'vertical'}>
        <PartView id={spec.lever??(spec.horizontal?'cross':spec.type==='lever'&&spec.w>=37?'lever':'mini')} pose={state} duration={dragging?0:106}/>
      </span>;
    case 'slide':
      return <span className="hp-slide" data-moving={dragging} data-face={spec.face} style={{'--hp-slide':state,'--hp-throw':slideSpan*100+'%'} as CSSProperties} data-layer="guide">
        <span data-layer="keycap">{spec.ribbed
          ? <img data-layer="grip" src="/factory/hardware/parts/v3-slide.webp" alt="" draggable={false}/>
          : <span data-layer="grip"/>}</span>
      </span>;
    case 'rocker': case 'paddle':
      return <span className="hp-toggle" data-live={lit} data-red={!!spec.red} data-up={state>.5}
        data-layer="rocker" data-moving={dragging}>
        <span className="hp-keycap" data-layer="keycap">
          <PartView id={spec.rocker??(spec.red?'ruby':'rocker')} pose={state} duration={dragging?0:spec.rocker?148:112}>
            <span className="hp-faceprint">
              {spec.red && <span className="hp-lightpipe" data-layer="filament"/>}
              {spec.rocker==='power-amber' && <span className="pb-imprint" data-layer="keyprint"/>}
              {!spec.plain && <span className="hp-legend" data-layer="keyprint">{spec.stamp}</span>}
            </span>
          </PartView>
        </span>
      </span>;
    default: {
      const cap:ButtonCap = spec.face==='power-key' ? 'power-key' : spec.face==='pv-key' ? 'pv-key' : spec.face==='silver' ? 'key-metal' : spec.face==='ivory' ? 'key-ivory'
        : spec.face==='glass' ? 'key-glass' : 'key-mode';
      // Indicator keys return to the same height. A mechanically latching
      // switch has a second rest position below the edge of its bezel.
      const latched=spec.type==='push' && cap!=='key-mode' && state>0;
      return <span className="hp-push-shell" data-state={latched} data-face={spec.face} data-layer="bezel">
        <span className="hp-push-lip"/>
        <span className="hp-button-travel" data-layer="keycap">
          <PartView id={cap} pose={latched ? .75 : 0} duration={86} stroke>
            <span className="hp-button-face">
              {spec.stamp && <span className="hp-stamp" data-layer="keyprint">{spec.stamp}</span>}
              {(spec.accent || spec.type==='channel') && <Lens active={lit} color={lamp}/>}
            </span>
          </PartView>
        </span>
      </span>;
    }
  }
});
