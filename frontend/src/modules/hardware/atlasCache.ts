import { hardwareFile } from './hardwareFiles';

type Atlas = { image: HTMLImageElement; ready: Promise<void>; users: number; expire?: number };
const active = new Map<string, Atlas>();

export function acquire(file: string) {
  let asset = active.get(file) ?? forget(file);
  if (!asset) {
    const image = new Image();
    image.decoding = 'async';
    image.src = file;
    // One asynchronous decode for all controls sharing an atlas. In particular
    // don't start a second, synchronous decode when the first load event fires.
    const ready = image.decode ? image.decode() : new Promise<void>((resolve, reject) => {
      image.onload = () => resolve();
      image.onerror = reject;
    });
    asset = { image, ready, users: 0 };
  }
  if (!asset.users) active.set(file, asset);
  asset.users++;
  return asset;
}

// Reopening the controls or undoing zoom can reuse the same decoded
// image for a short time. Only unreferenced images count toward this bound.
const recent = new Map<string, Atlas>();
const recentLimit = 24 * 1024 * 1024;
const footprint = (asset: Atlas) => asset.image.naturalWidth * asset.image.naturalHeight * 4;
let recentBytes = 0;
function forget(file: string) {
  const asset = recent.get(file);
  if (!asset) return;
  recent.delete(file);
  recentBytes -= footprint(asset);
  window.clearTimeout(asset.expire);
  return asset;
}

export function release(file: string) {
  const asset = active.get(file);
  if (!asset || --asset.users > 0) return;
  active.delete(file);
  const bytes = footprint(asset);
  if (!asset.image.complete || !bytes || bytes > recentLimit) return;
  for (const key of recent.keys()) {
    if (recentBytes + bytes <= recentLimit) break;
    forget(key);
  }
  recentBytes += bytes;
  recent.set(file, asset);
  asset.expire = window.setTimeout(() => forget(file), 2500);
}

// Each row retains the calibrated resolution of its atlas level. Keep the
// samples for the current light and a nearby row at rest. Hover, focus or
// movement requests the rest once. All matching dials share those images.
export class AtlasRows {
  private loaded = new Map<number, HTMLImageElement>();
  private requested = new Map<number, string>();
  private active = true;
  private warmed = false;
  private rowAtRest = -1;

  constructor(private id: string, private side: number, private columns: number,
              private target: Element | null, private draw: () => void, private fallback: () => void) {
    target?.addEventListener('pointerenter', this.warm);
    target?.addEventListener('focus', this.warm);
  }

  private need(row: number) {
    if (this.requested.has(row)) return;
    const file = hardwareFile('display/rows/' + this.id + '-' + row);
    this.requested.set(row, file);
    const { image, ready } = acquire(file);
    void ready.then(() => {
      if (!this.active) return;
      if (!image.complete || image.naturalWidth !== this.side * this.columns ||
          image.naturalHeight !== this.side) return this.fallback();
      this.loaded.set(row, image);
      this.draw();
    }, () => { if (this.active) this.fallback(); });
  }

  frame(index: number) {
    const row = Math.floor(index / this.columns);
    const image = this.loaded.get(row);
    if (!image) this.need(row);
    if (this.rowAtRest < 0) {
      this.rowAtRest = row;
      // The first fast pointer step can cross a row boundary before hover
      // decoding completes. Pin the nearer row while the dial is at rest.
      const offset = index % this.columns < this.columns / 2 ? -1 : 1;
      this.need((row + offset + this.columns) % this.columns);
    }
    return image;
  }

  warm = () => {
    if (this.warmed || !this.active) return;
    this.warmed = true;
    const start = Math.max(0, this.rowAtRest);
    for (let distance = 0; distance <= this.columns / 2; ++distance) {
      this.need((start + distance) % this.columns);
      this.need((start - distance + this.columns) % this.columns);
    }
  };

  dispose() {
    this.active = false;
    this.target?.removeEventListener('pointerenter', this.warm);
    this.target?.removeEventListener('focus', this.warm);
    for (const file of this.requested.values()) release(file);
    this.requested.clear();
    this.loaded.clear();
  }
}
