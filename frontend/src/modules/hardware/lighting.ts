import { hardwareFile } from './hardwareFiles';
import rowSizes from './rowSizes.json';
import { acquire, release, AtlasRows } from './atlasCache';
import atlasSizes from './atlasSizes.json';
import { observePixelDensity } from './pixelDensity';
import { clamp } from '../../shared/clamp';
import { rotaryDuration, strokeSample, type Action } from './motion';

export type Dial = 'crown' | 'rail' | 'paddle' | 'spear' | 'vh-dial' | 'mv-dial' | 'mv-selector' | 'ctw-knob' | 'ts-drive' | 'ts-level' | 'ts-tone' | 'tc-knob' | 'jc-dial' | 'power-spear' | 'hearth' | 'jazz' | 'jet' |
  'dielectric' | 'ribbed' | 'speed' | 'ocean' | 'cream' | 'band' | 'inner' |
  'radio' | 'compact-grip' | 'compact-level' | 'compact-od' | 'compact-mt' | 'compact-dist' | 'driver-cap' | 'octave-bar' | 'shimmer-knob' | 'skirted' | 'bar' | 'vintage' | 'alloy' | 'ebony' | 'precision' | 'bronze' | 'honey';
export type ButtonCap = 'power-key' | 'pv-key' | 'key-ivory' | 'key-metal' | 'key-mode' | 'key-glass';
export type Part = Dial | ButtonCap | 'jet-toggle' | 'jet-input' | 'hi-toggle' | 'hi-input' | 'v3-toggle' | 'power-amber' | 'v3-power' | 'lever' | 'mark-toggle' | 'mark-power' | 'tc-power' | 'mini' | 'cross' | 'foot' | 'driver-foot' | 'octave-bypass' | 'octave-up' | 'shimmer-mode' | 'shimmer-bypass' | 'octave-voice' | 'rocker' | 'ruby' | 'jvm-power' | 'pv-power';

const tweed = new Set<Part>(['vintage', 'alloy', 'ebony', 'precision', 'bronze', 'honey','lever','mini','foot']);
const motion = typeof matchMedia === 'undefined' ? { matches: true } :
  matchMedia('(prefers-reduced-motion: reduce)');

export function optics(id: Part) {
  const button = id === 'power-key' || id === 'pv-key' || id === 'key-mode' || id === 'key-ivory' || id === 'key-glass' || id === 'key-metal';
  const plunger = id === 'foot' || id === 'driver-foot' || id === 'octave-bypass' || id === 'octave-up' ||
    id === 'shimmer-mode' || id === 'shimmer-bypass' || button;
  const rocker = id === 'power-amber' || id === 'v3-power' || id === 'rocker' || id === 'ruby' || id === 'jvm-power' || id === 'pv-power';
  const discrete = rocker || id === 'jet-toggle' || id === 'jet-input' || id === 'hi-toggle' || id === 'hi-input' || id === 'v3-toggle' || id === 'mark-toggle' || id === 'mark-power' || id === 'tc-power' || id === 'lever' || id === 'mini' || id === 'cross' || id === 'octave-voice';
  const turns = !discrete && !plunger;
  const fullTurn = turns;
  const columns = turns ? 8 : plunger ? 3 : 5;
  const file = (tweed.has(id) ? '/factory/tweed-custom/hardware/' : '/factory/hardware/parts/') + id + '.webp';
  return { file, columns, frames: columns * columns, fullTurn, discrete, turns, rocker, button };
}

// Atlases are in shaft coordinates. Interpolate the illumination only. The
// geometry turns continuously, so even small increments move the index exactly.
export function samplePose(value: number, layout: ReturnType<typeof optics>) {
  const { fullTurn, frames, discrete } = layout;
  const raw = fullTurn
    ? ((value % 1 + 1) % 1) * frames
    : clamp(value, 0, 1) * (frames - 1);
  const position = discrete ? Math.round(raw) : raw;
  const from = Math.floor(position);
  return { from: from % frames, to: (from + 1) % frames, blend: position - from };
}

type RowSource = { side: number };
type AtlasSource = string | RowSource;
const rowCells: Partial<Record<Part, RowSource>> = rowSizes;
const displayCells: Partial<Record<Part, number>> = atlasSizes;

// The target already includes the canvas oversampling margin. Do not stretch
// a screen-size frame to cover zoom, a larger window or a higher-density monitor.
export function atlasSource(id: Part, target: number): AtlasSource {
  const size = displayCells[id];
  if (size && target > 0 && target <= size)
    return rowCells[id] ?? hardwareFile('display/' + id);
  // A row set without a smaller level is already at full resolution.
  if (!size && rowCells[id]) return rowCells[id];
  return optics(id).file;
}

// Match a nearby display level without upscaling it. At least 20% of
// headroom remains for subpixel rotation, otherwise load the original.
export function rasterEdge(id: Part, devicePixels: number) {
  const full = Math.ceil(devicePixels * .66) * 2;
  const level = displayCells[id];
  return level && devicePixels * 1.2 <= level ? Math.min(level, full) : full;
}

export class LitPart {
  private static mounted = new Set<LitPart>();
  private static stopWatching?: () => void;
  private static measuring = false;

  // A ResizeObserver first runs after the browser's animation callbacks.
  // Read a newly mounted group once after its parent layout is committed,
  // so even the first frame can reuse decoded dials on a quick reopen.
  private static measureNewParts() {
    LitPart.measuring = false;
    const pending: [LitPart][] = [];
    for (const part of LitPart.mounted)
      if (!part.visiblePixels) pending.push([part]);
    if (pending.length) LitPart.resizeGroup(pending);
  }

  private static refreshDensity() {
    LitPart.resizeGroup(Array.from(LitPart.mounted, part => [part] as const));
  }

  readonly canvas = document.createElement('canvas');
  readonly layout;
  private image?: HTMLImageElement;
  private rows?: AtlasRows;
  private asset?: AtlasSource;
  private originalOnly = false;
  private request = 0;
  private target = NaN;
  private animation = 0;
  private visiblePixels = 0;
  private raster = NaN;
  private lastEdge = 0;
  private closed = false;
  value = NaN;

  constructor(private parent: HTMLElement, private id: Part, private lightOffset = 0) {
    this.layout = optics(id);
    this.canvas.className = 'lit-part';
    this.canvas.width = this.canvas.height = 64;
    this.canvas.setAttribute('aria-hidden', 'true');
    this.canvas.dataset.hardware = id;
    this.canvas.dataset.layer = 'mechanism';
    parent.append(this.canvas);
    this.canvas.addEventListener('contextrestored',this.restore);
    LitPart.mounted.add(this);
    if (!LitPart.measuring) {
      LitPart.measuring = true;
      queueMicrotask(LitPart.measureNewParts);
    }
    LitPart.stopWatching ??= observePixelDensity(LitPart.refreshDensity);
  }

  static resizeGroup(entries: Iterable<readonly [LitPart, Pick<DOMRectReadOnly, 'width' | 'height'>?]>) {
    // All dials with the same finish share a decode, including panels with a
    // larger centre control. Read dimensions first so canvas writes cannot
    // force another layout between two measurements.
    const sizes = new Map<Part,number>();
    const visible: LitPart[] = [];
    for (const [part, rect] of entries) {
      const extent = rect ? Math.max(Math.round(rect.width), Math.round(rect.height))
        : Math.max(part.canvas.offsetWidth, part.canvas.offsetHeight);
      if (!extent || part.closed) continue;
      part.visiblePixels = rasterEdge(part.id, extent * window.devicePixelRatio);
      sizes.set(part.id, Math.max(sizes.get(part.id) ?? 0, part.visiblePixels));
      visible.push(part);
    }
    for (const part of visible) {
      const asset = part.originalOnly ? part.layout.file : atlasSource(part.id, sizes.get(part.id)!);
      if (part.asset !== asset) part.load(asset);
      else part.draw();
    }
  }

  resize(rect?: Pick<DOMRectReadOnly, 'width' | 'height'>) {
    LitPart.resizeGroup([[this, rect]]);
  }

  private dropSource() {
    if (this.rows) this.rows.dispose();
    else if (typeof this.asset === 'string') release(this.asset);
    this.image = undefined;
    this.rows = undefined;
  }

  private load(asset: AtlasSource) {
    this.dropSource();
    this.asset = asset;
    const request = ++this.request;
    if (typeof asset !== 'string') {
      this.rows = new AtlasRows(this.id, asset.side, this.layout.columns,
        this.parent.closest('button, [role=slider]'), this.draw, () => {
          this.originalOnly = true;
          this.load(this.layout.file);
        });
      this.restore();
      return;
    }
    const { image, ready } = acquire(asset);
    // A rapid zoom in and out can request the same file twice before either
    // decode settles. Only the current request may draw or select a fallback.
    const current = () => !this.closed && request === this.request;
    const retry = () => {
      if (!current()) return;
      if (asset === this.layout.file) return this.failed();
      this.originalOnly = true;
      this.load(this.layout.file);
    };
    void ready.then(() => {
      if (!current()) return;
      if (!image.naturalWidth || image.naturalWidth !== image.naturalHeight ||
          image.naturalWidth % this.layout.columns) return retry();
      this.image = image;
      delete this.canvas.dataset.failed;
      this.restore();
    }, retry);
  }

  private failed = () => {
    this.canvas.dataset.failed = 'true';
  };

  private restore = () => {
    this.raster=NaN;
    this.draw();
  };

  private draw = () => {
    if (this.closed || !Number.isFinite(this.value)) return;
    const { columns } = this.layout;
    // The light over a long chassis reaches its far-end knobs from
    // slightly different directions. Never offset the shaft or scale.
    const { from, to, blend } = samplePose(this.value+this.lightOffset/360, this.layout);
    const source = this.rows ? this.rows.frame(from) : this.image;
    const next = this.rows && blend > 0 ? this.rows.frame(to) : source;
    // Both samples must be decoded. Retain the last light while a requested
    // row is in flight. Its completion will draw the current pose.
    if (!source?.complete || !next?.complete || !source.naturalWidth) return;
    const side = source.naturalWidth / columns;
    const edge = clamp(this.visiblePixels || side, 64, side);
    // A stroke often occupies the same atlas cell for several frames.
    // Avoid re-sampling it on small movements, exposure and duplicate resize.
    const pose=this.value.toFixed(7);
    if (this.canvas.dataset.pose!==pose) this.canvas.dataset.pose=pose;
    if (this.raster===from+blend && edge===this.lastEdge) return;
    if (this.canvas.width !== edge) this.canvas.width = this.canvas.height = edge;
    // Small mechanical surfaces do not need a large texture upload per frame.
    const ctx = this.canvas.getContext('2d', { willReadFrequently: true });
    if (!ctx) return this.failed();
    const frame = (image: HTMLImageElement, i: number) => ctx.drawImage(image, i % columns * side,
      this.rows ? 0 : Math.floor(i / columns) * side, side, side, 0, 0, edge, edge);
    ctx.clearRect(0, 0, edge, edge);
    ctx.imageSmoothingQuality = 'high';
    ctx.globalAlpha = 1 - blend;
    frame(source, from);
    // Adding premultiplied samples preserves the alpha of the penumbra and
    // avoids a flickering grey rim between successive illumination directions.
    if (blend > 0) {
      ctx.globalCompositeOperation = 'lighter';
      ctx.globalAlpha = blend;
      frame(next, to);
      ctx.globalCompositeOperation = 'source-over';
    }
    ctx.globalAlpha = 1;
    this.raster = from+blend;
    this.lastEdge = edge;
    if (!this.canvas.dataset.painted) this.canvas.dataset.painted = 'true';
  };

  // A committed power change moves the lamp as the shaft crosses centre.
  // Pointer previews have zero duration and never request a contact change.
  // No delayed command, timer or observer is attached to the audio path.
  private requestedContact?: boolean;

  private contact(position: number) {
    if (!Number.isFinite(position) || (position >= .5) !== this.requestedContact) return;
    const value = String(this.requestedContact);
    if (this.parent.dataset.contact !== value) this.parent.dataset.contact = value;
  }

  private paint(position: number) {
    if (this.closed || this.value === position) return;
    if (this.rows && Number.isFinite(this.value)) this.rows.warm();
    this.value = position;
    if (this.requestedContact !== undefined) this.contact(position);
    if (this.layout.turns) {
      const degrees = (position - .5) * 360;
      this.parent.style.transform = 'rotate(' + degrees + 'deg)';
    } else if (this.layout.button) {
      // The glass and printing stay on the face even during a partial press.
      const mode=this.canvas.dataset.hardware==='key-mode';
      const square=this.canvas.dataset.hardware==='pv-key';
      const rise=square ? -.243*(113-101*position) : mode ? -.235*(74-63*position) : -.178*(54-49.5*position);
      const h=mode?111:212;
      this.parent.style.setProperty('--hp-rise',(100*rise/h).toFixed(3)+'%');
      this.parent.style.setProperty('--hp-inset',(1-(square?.094:mode?.076:.127)*position).toFixed(4));
    } else if (this.layout.rocker) {
      // Project the cap decoration from the same pivot as fittings.h.
      const tilt=(Math.round(position*24)/24-.5)*.535;
      this.parent.style.setProperty('--hp-rise',(-100*39*Math.sin(tilt)/238).toFixed(3)+'%');
      this.parent.style.setProperty('--hp-foreshorten',Math.cos(tilt).toFixed(4));
    }
    this.draw();
  }

  plunger(down: boolean, rest = 0) {
    // Leave room for several displacement samples at 60 Hz. This stroke is
    // visual only, the control's click and engine write do not wait for it.
    this.set(down ? 1 : rest, down ? 56 : 84);
  }

  degrees(angle: number, duration?: number, selector = false) {
    const travel=Number.isFinite(this.value) ? Math.abs((this.value-.5)*360-angle) : 0;
    this.set(.5 + angle / 360, duration??rotaryDuration(travel,selector),selector?'selector':'pot');
  }

  set(position: number, duration = 0, mode?: Action) {
    if (this.closed || !Number.isFinite(position)) return;
    if (duration && this.layout.discrete && (this.canvas.dataset.hardware === 'v3-toggle' || this.canvas.dataset.hardware === 'jet-toggle' || this.canvas.dataset.hardware === 'hi-toggle' || this.canvas.dataset.hardware === 'power-amber' || this.canvas.dataset.hardware === 'v3-power' || this.canvas.dataset.hardware === 'mark-power' || this.canvas.dataset.hardware === 'tc-power' || this.canvas.dataset.hardware === 'jvm-power')) {
      this.requestedContact = position >= .5;
      this.contact(this.value);
    }
    if (this.target===position && (duration>0 || this.value===position)) return;
    this.target = position;
    cancelAnimationFrame(this.animation);
    if (!duration || !Number.isFinite(this.value) || motion.matches) {
      this.paint(position);
      return;
    }
    const start = this.value, since = performance.now();
    const action = mode ?? ((this.canvas.dataset.hardware==='power-amber'||this.canvas.dataset.hardware==='v3-power'||this.canvas.dataset.hardware==='jvm-power'||this.canvas.dataset.hardware==='pv-power')?'rocker':this.layout.discrete?'lever':position>start?'press':'return');
    let progress = 0;
    const update = (now: number) => {
      if (!this.canvas.isConnected) return;
      const t = (now - since) / duration;
      progress = strokeSample(action,t,progress);
      const settled = t>=1 && progress===1;
      this.paint(settled ? position : start + (position - start) * progress);
      if (!settled) this.animation = requestAnimationFrame(update);
    };
    this.animation = requestAnimationFrame(update);
  }

  dispose() {
    if (this.closed) return;
    this.closed = true;
    LitPart.mounted.delete(this);
    if (!LitPart.mounted.size) {
      LitPart.stopWatching?.();
      LitPart.stopWatching = undefined;
    }
    cancelAnimationFrame(this.animation);
    this.dropSource();
    this.canvas.removeEventListener('contextrestored',this.restore);
    this.canvas.width = this.canvas.height = 0;
    this.canvas.remove();
  }
}

// Audio latches on a native click. Only the mechanical plunger follows the
// pressure, including a short hold at the bottom of a very fast key stroke.
export function pressTravel(button: HTMLElement, actuate: (down: boolean) => void = () => {}, stroke?:Element|null) {
  let downAt: number | undefined, timer = 0, pending = 0;
  const listeners: (() => void)[] = [];
  function listen<K extends keyof HTMLElementEventMap>(type: K, callback: (event: HTMLElementEventMap[K]) => void) {
    button.addEventListener(type, callback);
    listeners.push(() => button.removeEventListener(type, callback));
  }
  function press() {
    clearTimeout(timer);
    cancelAnimationFrame(pending);
    downAt = performance.now();
    button.classList.add('depressed');
    actuate(true);
  }
  function release() {
    if (downAt === undefined) return;
    const hold = motion.matches ? 0 : Math.max(0, 76 - (performance.now() - downAt));
    downAt = undefined;
    const finish = () => {
      button.classList.remove('depressed');
      actuate(false);
    };
    // A cold SVG can be promoted one or two frames after a short click.
    // Wait for this press transition to reach its physical end stop. The
    // extra frame lets the compositor present the stop before release.
    if (!stroke || motion.matches) {
      timer = window.setTimeout(finish,hold);
      return;
    }
    function atStop(){
      if(motion.matches || !button.classList.contains('depressed') ||
         !stroke?.isConnected || document.hidden){
        finish();
        return;
      }
      const moving=stroke.getAnimations().some(a=>a instanceof CSSTransition && a.transitionProperty==='transform' && (a.playState==='running' || a.pending));
      pending=requestAnimationFrame(moving ? atStop : finish);
    }
    timer = window.setTimeout(()=>{pending=requestAnimationFrame(atStop)},hold);
  }
  listen('pointerdown', e => { if (e.button === 0 && e.isPrimary) press(); });
  for (const type of ['pointerup', 'pointerleave', 'pointercancel', 'lostpointercapture', 'blur'] as const)
    listen(type, release);
  listen('keydown', e => { if (!e.repeat && ['Enter', ' '].includes(e.key)) press(); });
  listen('keyup', e => { if (['Enter', ' '].includes(e.key)) release(); });
  listen('click', () => { if (!button.classList.contains('depressed')) { press(); release(); } });
  return () => {
    clearTimeout(timer);
    cancelAnimationFrame(pending);
    button.classList.remove('depressed');
    for (const stop of listeners) stop();
  };
}

// Adapter for surfaces assembled without React. All mechanics use LitPart.
export class HardwareLighting {
  private parts: LitPart[] = [];
  private release: (() => void)[] = [];

  part(parent: HTMLElement, id: Part) {
    const part = new LitPart(parent, id);
    part.canvas.dataset.part = String(this.parts.length);
    this.parts.push(part);
    return part;
  }
  lever(button: HTMLElement, mini: boolean) {
    const collar = document.createElement('span');
    collar.className = mini ? 'mini-bolt' : 'full-bolt';
    button.append(collar);
    const part = this.part(collar, mini ? 'mini' : 'lever');
    return (raised: boolean | number, held = false) => {
      const tilt=Number(raised);
      collar.dataset.up = String(tilt>=.5);
      part.set(tilt,held?0:106);
    };
  }
  foot(button: HTMLElement) {
    const part = this.part(button, 'foot');
    part.set(0);
    this.press(button, down => part.plunger(down));
  }
  press(button: HTMLElement, actuate?: (down: boolean) => void) {
    this.release.push(pressTravel(button, actuate));
  }
  resize() { LitPart.resizeGroup(this.parts.map(part => [part] as const)); }
  dispose() {
    for (const stop of this.release) stop();
    for (const part of this.parts) part.dispose();
    this.release = [];
    this.parts = [];
  }
}
