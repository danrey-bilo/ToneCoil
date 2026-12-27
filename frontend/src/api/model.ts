import { defaultLanguage } from '../i18n/catalog.json';
import type { Diagnostic, MessageId } from '../i18n';
import type { PortTarget, PresetNavigation } from './commands';

export type { Translate } from '../i18n';
export type { PortTarget } from './commands';
type ParameterValue = { key: string; name: string; value: number };
export type ControlField = ParameterValue & {
  kind: 'control';
  min: number;
  max: number;
  step: number;
  unit: string;
  items?: string[];
};
type ChoiceField = ParameterValue & {
  kind: 'choice';
  items: string[];
  captureItems?: string[];
};
export type Field = ControlField | ChoiceField;
export type SlotParametersUpdate = {
  instance: string;
  generation: string;
  presetEdits: string;
  fields: Field[];
  dirty?: boolean;
  canUndo?: boolean;
  canRedo?: boolean;
};
export type EquipmentPoint = [number, number];
export type EquipmentRect = [number, number, number, number];
export type EquipmentPart = { sprites?: Record<string, EquipmentRect> } & (
  | {
    kind: 'amp'; anchors: Record<string, EquipmentPoint>; power: EquipmentPoint;
    flip?: { back: EquipmentRect; front: EquipmentRect };
    indicators?: [EquipmentPoint, EquipmentPoint, EquipmentPoint];
  }
  | {
    kind: 'cabinet'; area: EquipmentRect; profileKey: string;
    micKeys: [string, string]; profileMics: [number, number][]; profileMicDb10?: [number, number][];
    speakerCircles?: [EquipmentRect, EquipmentRect];
  }
);
export type EquipmentPresentation = EquipmentPart | {
  kind: 'combo';
  amp: Extract<EquipmentPart, { kind: 'amp' }>;
  cabinet: Extract<EquipmentPart, { kind: 'cabinet' }>;
  cabinetCropTop: number;
};
type ModulePanel = {
  schema: 1;
  accent?: string;
  equipment?: EquipmentPresentation;
  sections: { layout?: 'controls' | 'faders'; title: Record<string, string | undefined>; controls: string[] }[];
};
export type Tile = { width: number; height: number };
export type Effect = {
  importedAt?: number;
  irPreview?: number[];
  irChannels?: number;
  irSeconds?: number;
  namFormat?: 'A2' | 'Full/Lite' | 'WaveNet' | 'LSTM';
  tile?: Tile;
  converter?: boolean;
  conversion?: 'split' | 'sum';
  id: string;
  name: string;
  family: string;
  collection?: string;
  description?: string;
  photoUrl?: string;
  iconUrl?: string;
  thumbnail?: {
    front: string;
    crop: number;
    amp: Extract<EquipmentPart, { kind: 'amp' }>;
    sprites?: string;
  };
  canAppendSide?: boolean;
  canInsertSide?: boolean;
  canAppend?: boolean;
  canInsert?: boolean;
  canReplace?: boolean;
};
export type Cable = { from: string; outlet: number; to: string; inlet: number; lane?: number };
export type PickerMode = 'add' | 'insert' | 'replace' | (PortTarget & { label: string });
export type Slot = Effect & {
  namMode?: 'a2' | 'lite';
  pedalOutputDb?: number;
  version?: string;
  hasFactoryDefaults?: boolean;
  boardValues?: Readonly<Record<string, number>>;
  playing?: boolean;
  revisionIssue?: {
    legacy: boolean; retained?: boolean; expectedVersion: string; installedVersion: string;
    expectedRevision: string; installedRevision: string;
  };
  accent?: string;
  panel?: ModulePanel;
  equipmentUrl?: string;
  equipmentSpritesUrl?: string;
  cabinetUrl?: string;
  cabinetSpritesUrl?: string;
  kind?: 'split' | 'mix';
  width?: number;
  minimumWidth?: number;
  instance: string;
  lane: number;
  feed: number;
  bypassed: boolean;
  localAudio: boolean;
  fields: Field[];
  canBypass: boolean;
  canRoute: boolean;
  canRouteToSide?: boolean;
  canSplit: boolean;
  canFeed: boolean;
  canMoveLeft: boolean;
  canMoveRight: boolean;
  parametersReady: boolean;
  parametersFailed?: boolean;
  missing: boolean;
};
// Older presets have no release pin. A retained release is already available to this project.
export function needsModuleRelease(issue: Slot['revisionIssue']) {
  return !!issue && !issue.legacy && !issue.retained;
}

export type RoutingNode = {
  row: number;
  column: number;
  lane: number;
  off: boolean;
  missing: boolean;
  stereoIn: boolean;
  stereoOut: boolean;
} & ({ name: string; nameId?: never } | { nameId: MessageId; name?: never });
export type Routing = {
  nodes: RoutingNode[];
  edges: { from: number; to: number; outPin: number; inPin: number; path: number }[];
};

export type Device = {
  types: string[];
  type: string;
  inputs?: string[];
  outputs?: string[];
  separate?: boolean;
  input: string;
  output: string;
  outputReady?: boolean;
  rates?: number[];
  buffers?: number[];
  rate?: number;
  buffer?: number;
  panel?: boolean;
  inPorts?: { name: string; active: boolean }[];
  outPorts?: { name: string; active: boolean }[];
};
export type Model = {
  apiVersion: number;
  map: Routing | null;
  patched: boolean;
  monoMonitor?: boolean;
  cables: Cable[];
  library: Effect[];
  libraryReady: boolean;
  hasModules: boolean;
  pickerOpen: boolean;
  boardFull?: boolean;
  canUndo?: boolean;
  canRedo?: boolean;
  comparison?: '' | 'A' | 'B';
  clientVersion?: string;
  standalone?: boolean;
  startingDevices?: boolean;
  outputReady?: boolean;
  audioWarnings?: Diagnostic[];
  audioReady?: boolean;
  graphBytes?: number;
  latencySamples?: number;
  playingPreset?: string;
  chain: Slot[];
  presets: { id: string; bank: string; user: boolean; name: string; stamp?: string; preference?: string; modules?: string[] }[];
  presetsLoading: boolean;
  presetsError: boolean;
  presetUnreadableFolders: string[];
  selected: string;
  preset: string;
  presetFile: string;
  factoryPreset: boolean;
  generation: string;
  presetEdits: string;
  dirty: boolean;
  language: string;
  languageSaveFailed?: boolean;
  device: Device | null;
  status: Diagnostic[];
  notice: Diagnostic | null;
};
export type Live = {
  peaks: number[];
  inputs: number;
  outputs: number;
  clipIn: boolean;
  clipOut: boolean;
  dsp: number;
  rate: number;
  muted: boolean;
  silentTuning: boolean;
  fault: number;
  trimIn: number;
  tempo?: number;
  trimOut: number;
  initialOutputDb: number;
};
// An omitted library reuses the last rows. An empty array explicitly clears them.
export type ModelSnapshot = Omit<Model, 'library'> & { library?: Effect[] };
export function applySnapshot(previous: Model, snapshot: ModelSnapshot): Model {
  return { ...snapshot, library: snapshot.library ?? previous.library };
}

// Fast dial updates arrive before the full snapshot. Advance the command version with the
// displayed value so an immediate Undo cannot carry the previous edit count.
export function applyParameters(model: Model, edit: SlotParametersUpdate): Model {
  if (edit.generation !== model.generation || edit.instance !== model.selected
    || BigInt(edit.presetEdits) <= BigInt(model.presetEdits)) return model;
  const index = model.chain.findIndex(slot => slot.instance === edit.instance);
  if (index < 0) return model;
  const chain = model.chain.slice();
  chain[index] = { ...chain[index], fields: edit.fields };
  return { ...model, chain, presetEdits: edit.presetEdits, dirty: edit.dirty ?? model.dirty,
    canUndo: edit.canUndo ?? model.canUndo, canRedo: edit.canRedo ?? model.canRedo };
}
export type EditorEvents = {
  model: ModelSnapshot;
  slotParameters: SlotParametersUpdate;
  live: Live;
  tuning: number;
  opened: string;
  confirmPresetNavigation: PresetNavigation;
};
export const apiVersion = 1;
export const empty: Model = {
  apiVersion,
  map: { nodes: [], edges: [] },
  patched: false,
  cables: [{ from: 'in', outlet: 0, to: 'out', inlet: 0 }],
  library: [],
  libraryReady: false,
  hasModules: false,
  pickerOpen: false,
  chain: [],
  presets: [],
  presetsLoading: false,
  presetsError: false,
  presetUnreadableFolders: [],
  selected: '0',
  preset: '',
  presetFile: '',
  factoryPreset: false,
  generation: '0',
  presetEdits: '0',
  dirty: false,
  language: defaultLanguage,
  device: null,
  status: [],
  notice: null
};
