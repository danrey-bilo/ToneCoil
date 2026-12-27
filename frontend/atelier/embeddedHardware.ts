// Bound only by compare.mjs. Keep normal panel logic for fitted parts,
// zoom and calibrated surface selection, even with no local web server.
import type { CSSProperties } from 'react';

declare global {
  interface Window { proofAssets: Record<string, string> }
}

const resources = window.proofAssets;
const root = '/factory/hardware/';
const names = new Map<string, string>();
for (const [file, url] of Object.entries(resources)) {
  if (file.startsWith(root) && file.endsWith('.webp')) names.set(url, file.slice(root.length, -5));
}

export function hardwareFile(name: string) {
  const file = root + name + '.webp';
  const url = resources[file];
  if (!url) throw new Error('Missing comparison image ' + file);
  return url;
}

export function mixerTextures(): CSSProperties {
  const image = (name: string) => 'url("' + hardwareFile(name) + '")';
  return {
    '--mic-paint': image('stock/paint'),
    '--mic-brushed': image('stock/brush'),
    '--mic-screw': image('parts/phillips')
  } as CSSProperties;
}

export function hardwareName(url: string) {
  return names.get(url);
}
