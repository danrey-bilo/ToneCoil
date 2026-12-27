// Paths are relative to hardware/art. The editor and the local workshop
// use the same names. A one-file comparison supplies its own URL mapping.
const root = '/factory/hardware/';

export function hardwareFile(name: string) {
  return root + name + '.webp';
}

export function hardwareName(url: string) {
  return url.startsWith(root) && url.endsWith('.webp') ? url.slice(root.length, -5) : undefined;
}
