// A window can move between monitors without changing its CSS dimensions.
// Share a single matchMedia subscription across the open panel, including
// the Tweed shadow root. Recheck after host resize/focus in embedded views
// that notify the host before the browser updates devicePixelRatio.
const observers = new Set<() => void>();
let media: MediaQueryList | undefined;
let density = 0;
let frame = 0;

function watch() {
  media?.removeEventListener('change', schedule);
  density = window.devicePixelRatio;
  media = window.matchMedia('(resolution: ' + density + 'dppx)');
  media.addEventListener('change', schedule);
}

function schedule() {
  if (frame) return;
  frame = window.requestAnimationFrame(() => {
    frame = 0;
    if (window.devicePixelRatio === density) return;
    watch();
    for (const update of observers) update();
  });
}

export function observePixelDensity(update: () => void) {
  if (typeof window === 'undefined' || !window.matchMedia) return () => {};
  if (!observers.size) {
    watch();
    window.addEventListener('resize', schedule);
    window.addEventListener('focus', schedule);
    document.documentElement.addEventListener('pointerenter', schedule);
  }
  observers.add(update);
  return () => {
    if (!observers.delete(update) || observers.size) return;
    media?.removeEventListener('change', schedule);
    media = undefined;
    window.removeEventListener('resize', schedule);
    window.removeEventListener('focus', schedule);
    document.documentElement.removeEventListener('pointerenter', schedule);
    if (frame) window.cancelAnimationFrame(frame);
    frame = 0;
  };
}
