let loaded = false;
const faces = [
  ['TCPanel','/factory/tweed-custom/controls.woff2'],
  ['TCStamp','/factory/tweed-custom/title.woff2']
] as const;
export function loadHardwareFonts() {
  if (loaded || typeof FontFace === 'undefined') return;
  loaded = true;
  for (const [family, url] of faces) {
    const font = new FontFace(family, 'url("' + url + '")', {weight:'700'});
    document.fonts.add(font);
    void font.load().catch(() => document.fonts.delete(font));
  }
}
