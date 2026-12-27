const latest = 'https://api.github.com/repos/danrey-bilo/ToneCoil/releases/latest';
const cacheKey = 'tonecoil.release';
const preferenceKey = 'tonecoil.checkUpdates';
const day = 24 * 60 * 60 * 1000;
const retry = 15 * 60 * 1000;

function read(key: string) {
  try { return localStorage.getItem(key); } catch { return null; }
}

function write(key: string, value: string) {
  try { localStorage.setItem(key, value); } catch { /* Some hosts disable persistent browser storage. */ }
}

export function automaticChecks() {
  if (typeof document !== 'undefined' && document.documentElement.dataset.tweedPreview)
    return read(preferenceKey) === 'on';
  return read(preferenceKey) !== 'off';
}

export function saveChecks(enabled: boolean) {
  write(preferenceKey, enabled ? 'on' : 'off');
}

function stableVersion(tag: unknown): string | undefined {
  if (typeof tag !== 'string') return;
  const version = tag.replace(/^v/, '');
  const parts = version.split('.');
  if (parts.length === 3 && parts.every(part => /^(0|[1-9]\d{0,6})$/.test(part))) return version;
}

export function newerVersion(installed: string, tag: unknown) {
  const local = stableVersion(installed);
  const remote = stableVersion(tag);
  if (!local || !remote) return;
  const current = local.split('.').map(Number);
  const offered = remote.split('.').map(Number);
  for (let i = 0; i < 3; i++) {
    if (offered[i] !== current[i]) return offered[i] > current[i] ? remote : undefined;
  }
}

// Share one small cache between editor windows. Never accept links from a response.
export async function checkRelease(installed: string, signal: AbortSignal) {
  if (!stableVersion(installed)) return;
  const now = Date.now();
  try {
    const saved = JSON.parse(read(cacheKey) || 'null');
    if (saved && saved.time <= now && now - saved.time < (saved.tag ? day : retry))
      return newerVersion(installed, saved.tag);
  } catch { /* Ignore incomplete cache entries. */ }

  write(cacheKey, JSON.stringify({ time: now }));
  try {
    const response = await fetch(latest, {
      signal, credentials: 'omit', redirect: 'error', referrerPolicy: 'no-referrer',
      headers: { Accept: 'application/vnd.github+json' }
    });
    if (!response.ok) return;
    const release = await response.json();
    if (signal.aborted || release?.draft !== false || release?.prerelease !== false) return;
    const tag = stableVersion(release.tag_name);
    if (!tag) return;
    write(cacheKey, JSON.stringify({ time: now, tag }));
    return newerVersion(installed, tag);
  } catch {
    // The local rig is fully usable if GitHub cannot be reached.
    return;
  }
}
