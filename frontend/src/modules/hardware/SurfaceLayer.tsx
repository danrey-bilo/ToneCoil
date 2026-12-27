import { observePixelDensity } from './pixelDensity';
import { useLayoutEffect, useRef, type ComponentPropsWithoutRef } from 'react';
import { hardwareFile, hardwareName } from './hardwareFiles';
import displaySizes from './surfaceSizes.json';

type LayerProps = ComponentPropsWithoutRef<'image'> & {
  href: string;
  // A full-size pattern or shell lives in <defs>, where its client rect is empty.
  fitViewport?: boolean;
};
const levels: Record<string, number[]> = displaySizes;

export function surfaceFile(href: string, width: number, height: number) {
  const name = hardwareName(href);
  if (!name) return href;
  const size = levels[name];
  // Retain at least 1.25 source pixels per device pixel in both axes.
  if (!size || !(width > 0 && height > 0)) return href;
  // Below two pixels per thread pair the Green basketweave needs its
  // separately filtered sample. It has the same physical aperture and pitch.
  if (name === 'stock/sg-cloth' && width < 513 && height < 513)
    return hardwareFile('stock/sg-cloth-small');
  const fits = (x: number, y: number) => width <= x * .8 && height <= y * .8;
  if (size.length === 4 && fits(size[2], size[3])) return hardwareFile('display/' + name + '-small');
  return fits(size[0], size[1]) ? hardwareFile('display/' + name) : href;
}

// Each layer keeps the physical dimensions and position from its SVG.
// Avoid requesting the largest possible image before the first measurement.
export function SurfaceLayer({ href, fitViewport, onError, ...props }: LayerProps) {
  const ref = useRef<SVGImageElement>(null);
  const failed = useRef<string>(undefined);
  useLayoutEffect(() => {
    const image = ref.current;
    const viewport = image?.ownerSVGElement;
    if (!image || !viewport) return;
    const choose = () => {
      const rect = (fitViewport ? viewport : image).getBoundingClientRect();
      // Unmeasurable SVG references (e.g. a definition used by a strip)
      // must always have a valid source. surfaceFile then uses the master.
      const source = failed.current === href ? href
        : surfaceFile(href, rect.width * devicePixelRatio, rect.height * devicePixelRatio);
      if (source !== image.getAttribute('href')) image.setAttribute('href', source);
    };
    // Measure after the parent layout effects set the final panel scale.
    // Cached layers can then paint in the first frame on a quick reopen.
    let mounted = true;
    queueMicrotask(() => { if (mounted) choose(); });
    const observer = new ResizeObserver(choose);
    observer.observe(viewport);
    const stop = observePixelDensity(choose);
    return () => {
      mounted = false;
      observer.disconnect();
      stop();
    };
  }, [href, fitViewport]);
  return <image {...props} ref={ref} href={typeof document === 'undefined' ? href : undefined}
    onError={event => {
      const image = event.currentTarget;
      if (image.getAttribute('href') === href) return onError?.(event);
      failed.current = href;
      image.setAttribute('href', href);
    }}/>;
}
