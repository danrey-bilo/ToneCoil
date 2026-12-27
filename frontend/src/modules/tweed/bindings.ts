import { initial } from './catalog';
import { divisionsFor, type Device, type Settings } from './hardware';

// Front-panel order and signal routing were measured per amplifier.
// In the Pro and Twin, channel 1 is the left-hand pair of jacks.
const keys: Record<string, string> = {
  volume: 'Volume', tone: 'Tone', bass: 'Bass', treble: 'Treble', presence: 'Presence',
  instrument: 'InstVol', mic: 'MicVol', normal: 'VolNormal', bright: 'VolBright',
  first: 'Input', input: 'jack', bridge: 'Bridge',
  rate: 'Rate', depth: 'Depth', level: 'Level', feedback: 'Feedback', mode: 'Mode',
  sync: 'BPMSync', division: 'BPMMeter', delay: 'Delay', delayTime: 'DelayTime',
  filter: 'Filter', mix: 'Mix', band0: 'Band100', band1: 'Band200', band2: 'Band400',
  band3: 'Band800', band4: 'Band1600', band5: 'Band3200', band6: 'Band6400'
};
const modes = [1,3,0,4,2];
const binary = ['bridge','sync'];
export function mapping(model: Device) {
  const values = initial[model.id];
  const roles = { ...keys };
  if (model.id === 'pro') Object.assign(roles,{ instrument:'VolInst',mic:'VolMic' });
  if (model.id === 'champ') { delete roles.first; roles.input = 'Input'; }
  if (model.id === 'rack') roles.level = 'OutLevel';
  const map = new Map<string,string>();
  for (const [ui,prefix] of Object.entries(roles)) {
    const key = Object.keys(values).find(name => name.split('_')[0] === prefix);
    if (key) map.set(ui,key);
  }
  return map;
}

export function asNative(id: string, key: string, value: number | boolean) {
  if (key === 'mode') return modes[+value];
  if (key === 'first') return Number(Boolean(value) !== (id === 'deluxe'));
  if (key === 'input' && id === 'champ') return +value - 1;
  if (key === 'division') return divisionsFor(id)[+value].index;
  return +value;
}

export function asPanel(model: Device, map: Map<string, string>, fields: Record<string, number>, bypassed: boolean) {
  const state: Settings = {};
  for (const [key,name] of map) {
    const value = fields[name] ?? initial[model.id][name];
    if (key === 'mode') state[key] = modes.indexOf(Math.round(value));
    else if (key === 'division') state[key] = divisionsFor(model.id).findIndex(note => note.index === Math.round(value));
    else if (key === 'first') state[key] = (value >= .5) !== (model.id === 'deluxe');
    else if (key === 'input' && model.id === 'champ') state[key] = Math.round(value) + 1;
    else if (binary.includes(key)) state[key] = value >= .5;
    else state[key] = value;
  }
  if (model.kind === 'amp') state.power = !bypassed;
  if (model.kind === 'pedal') state.enabled = !bypassed;
  return state;
}
