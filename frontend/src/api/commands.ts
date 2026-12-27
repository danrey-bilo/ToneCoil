export type Page = 'chain' | 'presets' | 'tuner' | 'settings';

type Version = { generation: string; presetEdits: string };
export type PresetIntent =
  | { action: 'new' | 'openFile'; value?: '' }
  | { action: 'load'; value: string }
  | { action: 'step'; value: '-1' | '1' };
export type PresetNavigation = PresetIntent & Version;

type OnPreset = { generation: string };
type SlotTarget = { instance: string; generation?: string; presetEdits?: string };
type ParameterTarget = SlotTarget & { key: string };
type ParameterPair = ParameterTarget & { secondKey: string };
type Side = 0 | 1;
type PathCount = 2 | 3 | 4;

export type PortTarget = { to: string; inlet: number; previous: string; previousPort: number };
export type CableEdit =
  | { kind: 'connect'; from: string; outlet: number }
  | { kind: 'disconnect' }
  | { kind: 'move'; instance: string };
type WiringCommand = OnPreset & { presetEdits?: string } & (
  | (PortTarget & (CableEdit | { kind: 'insert'; value: string }))
  | { kind: 'resize'; to: string; width: PathCount }
  | { kind: 'remove'; to: 'out'; instance: string }
);

type DeviceCommand =
  | { key: 'type' | 'input' | 'output'; value: string }
  | { key: 'rate' | 'buffer' | 'inPorts' | 'outPorts'; value: number }
  | { key: 'test' | 'panel' };

type CommandPayloads = {
  ready: undefined;
  boardPainted: undefined;
  page: { value: Page };
  openProject: { value: 'repository' | 'release' };
  picker: { value: boolean };
  language: { value: string };
  device: DeviceCommand;
  clearClip: { side: Side };
  trim: { side: Side; value: number };
  mute: { value: boolean };
  silentTuning: { value: boolean };
  new: Version;
  load: Version & { value: string };
  deletePreset: Version & { value: string; stamp: string };
  step: Version & { value: '-1' | '1' };
  openFile: Version;
  save: OnPreset & { value: string; copy: boolean; after: PresetNavigation | null };
  retryCatalog: undefined;
  undo: Version;
  redo: Version;
  compare: Version & { value: 'A' | 'B' | 'keep' };
  reloadPreset: Version;
  exportPreset: Version;
  useInstalled: Version & { instance: string; revision: string };
  retryGraph: Version;
  trimGesture: { side: Side; value: boolean };
  tempo: { value: number };
  tapTempo: undefined;
  audio: { format: 'nam' | 'wav' } | undefined;
  audioFolder: undefined;
  refresh: undefined;
  add: OnPreset & { presetEdits?: string; value: string; before: string; lane: number };
  wiring: WiringCommand;
  inspect: SlotTarget;
  remove: SlotTarget;
  replace: OnPreset & { instance: string; value: string; presetEdits?: string };
  move: SlotTarget & { before: string; lane?: number };
  lane: SlotTarget & { value: number };
  feed: SlotTarget & { value: number };
  split: SlotTarget;
  bypass: SlotTarget & { value: boolean };
  resetModule: OnPreset & { instance: string };
  choice: ParameterTarget & { value: number | null };
  control: ParameterTarget & { value: number | null };
  controlPair: ParameterPair & OnPreset & { value: [number, number] };
  previewControlPair: ParameterPair & OnPreset & { value: [number, number] };
  endControlPreview: ParameterPair;
};

export type CommandName = keyof CommandPayloads;
export type CommandArguments<Action extends CommandName> =
  [CommandPayloads[Action]] extends [undefined] ? [] :
  undefined extends CommandPayloads[Action] ? [payload?: CommandPayloads[Action]] : [payload: CommandPayloads[Action]];
