import type { Dial } from './lighting';

export type Metal = 'satin' | 'gold' | 'nickel' | 'iron' | 'graphite' | 'brushed-black' | 'blued-steel' | 'indigo' | 'rubber' | 'cream' |
  'green' | 'black' | 'signal' | 'saffron' | 'orange' | 'bronze';
export type Color = 'red' | 'green' | 'amber' | 'blue' | 'violet' | 'white';
export type Box = [x: number, y: number, width: number, height: number];
export type Conditions = Record<string, number>;
export type DialScale = {
  radius: number; steps: number; size?: number; from?: number; every?: number;
  length?: number; arcOnly?: boolean; ends?: [string, string]; bold?: boolean; omitEnds?: boolean;
};
type Item = { x: number; y: number };
export type Label = Item & { text: string; size: number; width?: number; color?: string; style?: string };
type Line = { path: string; width: number; color?: string; fill?: string };
type Chassis = { bounds: Box; metal: Metal; radius: number; edge: number; grain: number };
type Hardware = Item & { d: number; type: 'screw' | 'jack' | 'nut' | 'stud' | 'iec' | 'din' };
type Transfer = {
  crop: Box; place: Box; outline?: string;
  ink?: 'light' | 'dark' | 'etched' | 'raw' | 'carbon' | 'orange' | 'yellow';
};
type Bulb = Item & {
  d: number; color: Color; when: Conditions; mounting: 'pilot' | 'diode' | 'slot' | 'jewel';
  otherwise?: Color; independent?: boolean;
  choice?: { key: string; option: number; area: Box };
};
type Glow = { rect: Box; sprite: string; when: Conditions };
export type KeyType = 'dial' | 'slider' | 'lever' | 'slide' | 'paddle' | 'rocker' |
  'push' | 'channel' | 'foot' | 'pad' | 'override' | 'select';
export type Control = Item & {
  key: string; type: KeyType; w: number; h: number; dial?: Dial; arc?: number; datum?: number;
  scale?: DialScale; legend?: string; legendByField?: Record<string, string>; hintOnFocus?: boolean;
  concentric?: 'rim' | 'center';
  option?: number; flip?: boolean; horizontal?: boolean; ribbed?: boolean; rocker?: 'jvm-power' | 'pv-power' | 'v3-power' | 'power-amber'; lightOffset?: number; red?: boolean; plain?: boolean;
  accent?: Color; face?: 'power-key' | 'ivory' | 'pv-key' | 'dark' | 'silver' | 'glass'; stamp?: string; lever?: 'jet-input' | 'jet-toggle' | 'hi-input' | 'hi-toggle' | 'v3-toggle' | 'mark-toggle' | 'mark-power' | 'tc-power' | 'octave-voice';
  skirtZero?: boolean;
  singlePress?: boolean;
  // Part variant for the painted control and its mechanism.
  visual?:string;
  filmedTread?: boolean;
  cancelOnEscape?: boolean;
  followTrack?: boolean;
  relativeSlide?: boolean;
  touchRelease?: boolean;
  fader?: 'mark-fader'; foot?: 'driver-foot' | 'octave-bypass' | 'octave-up' | 'shimmer-mode' | 'shimmer-bypass'; states?: readonly string[];
};
type ControlStyle = Partial<Omit<Control, 'x' | 'y' | 'key' | 'type' | 'w' | 'h'>>;
export type DialStyle = ControlStyle & { knob: Dial; diameter: number; sweep: number };
export type Hinge = { plate:number; marks:number; print:number; lines:number };
export type Page = {
  illumination?: { enabled: string; color: string };
  focusSpan?: readonly [number, number];
  shellWidth?:number; shellBounds?:Box; shellStrip?:{ shape:string; offset:number }; hinge?:Hinge;
  cleanRail?:{ source:Box; target:Box; feather:number; exposure:number };
  crop: Box; ink: string; plates: Chassis[]; lines: Line[]; print: Label[];
  fittings: Hardware[]; marks: Transfer[]; lamps: Bulb[]; glows: Glow[]; controls: Control[];
};
export type Design = { slug: string; width: number; height: number; pages: Page[] };

export const POWER = '@power';
export const JADE = '#53f1a4';
export const CHALK = '#f5efde';
export const CHARCOAL = '#181614';

// Coordinates are the native engineering drawing, in pixels. Controls use
// shaft centres. Bounds and crops use their upper-left corner. No callback or
// script from a module package is ever interpreted as an artwork directive.
export function instrument(slug: string, width: number, height: number, suffix = '') {
  const pages: Page[] = [];
  const design: Design = { slug, width, height, pages };
  const id = (name: string) => name.startsWith('@') ? name : name + suffix;
  function page(ink = CHALK, crop: Box = [0, 0, width, height]) {
    const data: Page = {
      crop, ink, plates: [], lines: [], print: [], fittings: [], marks: [], lamps: [], glows: [], controls: []
    };
    pages.push(data);
    const plate = (bounds: Box, metal: Metal, radius = 4, edge = 2, grain = 1) =>
      data.plates.push({ bounds, metal, radius, edge, grain });
    const text = (x: number, y: number, value: string, size: number, width?: number, style?: string, color?: string) =>
      data.print.push({ x, y, text: value, size, width, style, color });
    const path = (d: string, width = 1.5, color?: string, fill?: string) => data.lines.push({ path: d, width, color, fill });
    const line = (x: number, y: number, u: number, v: number, w = 1.5, color?: string) =>
      path('M' + x + ' ' + y + 'L' + u + ' ' + v, w, color);
    const rule = (x: number, y: number, w: number, name: string, size: number, labelWidth: number) => {
      line(x - w / 2, y, x - labelWidth / 2 - 7, y);
      line(x + w / 2, y, x + labelWidth / 2 + 7, y);
      text(x, y, name, size, labelWidth);
    };
    const transfer = (crop: Box, ink: Transfer['ink'] = 'raw', place: Box = crop, outline?: string) =>
      data.marks.push({ crop, place, ink, outline });
    const metal = (type: Hardware['type'], x: number, y: number, d: number) => data.fittings.push({ type, x, y, d });
    const lamp = (x: number, y: number, d: number, color: Color, when: Conditions = {},
      mounting: Bulb['mounting'] = 'diode', otherwise?: Color, independent = false) =>
      data.lamps.push({ x, y, d, color, when, mounting, otherwise, independent });
    // The hit area also covers the printed legend. The indicator and the
    // shortcut use the same choice on the existing physical selector.
    const choiceLamp = (x: number, y: number, d: number, color: Color, name: string, option: number, area: Box) => {
      const key = id(name);
      data.lamps.push({ x, y, d, color, mounting: 'diode', when: { [key]: option }, choice: { key, option, area } });
    };
    const glow = (rect: Box, sprite: string, when: Conditions) => data.glows.push({ rect, sprite, when });
    const control = (key: string, type: KeyType, x: number, y: number, w: number, h = w, style: ControlStyle = {}) =>
      data.controls.push({ key:id(key), type, x, y, w, h, ...style });
    const dial = (key: string, x: number, y: number, profile: DialStyle, style: ControlStyle = {}) => {
      const { diameter: d, knob, sweep, ...rest } = profile;
      control(key, 'dial', x, y, d, d, { dial: knob, arc: sweep, ...rest, ...style });
    };
    // Subsequent artwork belongs to the moving lid. Jacks, hinge, indicator,
    // input plate, power inlet and thumbscrew stay attached to the casting.
    const tread = () => {
      const [x,y,w,h]=[75,596.5,930,1121];
      data.hinge={plate:data.plates.length,marks:data.marks.length,print:data.print.length,
        lines:data.lines.length};
      control(POWER,'pad',x+w/2,y+h/2,w,h);
    };
    return { data, plate, text, line, path, rule, transfer, metal, lamp, choiceLamp, glow, control, dial, id, tread };
  }
  return { design, page, id };
}
export type Drawing = ReturnType<ReturnType<typeof instrument>['page']>;
export function dialStyle(knob: Dial, diameter: number, sweep: number, scale?: DialScale): DialStyle {
  return { knob, diameter, sweep, scale };
}
