import * as esbuild from 'esbuild';
import { mkdir, copyFile, readFile, writeFile } from 'node:fs/promises';
import { isAbsolute, relative, resolve, sep } from 'node:path';

const dev = process.argv.includes('--serve');
await mkdir('dist', { recursive: true });
// WebKitGTK can classify juce://juce.backend/ as binary and miss the HTML
// charset. A UTF-8 BOM also fixes the fallback encoding of the classic script.
const html = await readFile('index.html', 'utf8');
await writeFile('dist/index.html', html.startsWith('\uFEFF') ? html : '\uFEFF' + html);
const sourceRoots = [resolve('src'), resolve('node_modules')];
const sourceBoundary = {
  name: 'frontend-source-boundary',
  setup(build) {
    build.onLoad({ filter: /.*/, namespace: 'file' }, ({ path }) => {
      const allowed = sourceRoots.some(root => {
        const child = relative(root, path);
        return !isAbsolute(child) && child !== '..' && !child.startsWith('..' + sep);
      });
      if (!allowed) return { errors: [{ text: 'Frontend import escapes its source tree: ' + path }] };
    });
  }
};
const options = {
  entryPoints: ['src/main.tsx'],
  banner: process.env.TONECOIL_STUDIO_PREVIEW === 'ON'
    ? { js: 'if(typeof document!=="undefined")document.documentElement.dataset.tweedPreview="true";' } : {},
  bundle: true,
  // Keep the 400 KiB local pedal out of the initial stylesheet. The editor
  // requests each lossless original only when its matching selector is used.
  loader: { '.webp': 'file' },
  assetNames: '[name]',
  plugins: [sourceBoundary],
  outfile: 'dist/app.js',
  target: 'es2020',
  // Match index.html. Keep the multilingual catalog in UTF-8 instead of
  // expanding every Cyrillic letter to a six-character escape in both bundles.
  charset: 'utf8',
  minify: !dev,
  legalComments: 'inline',
  define: { 'process.env.NODE_ENV': JSON.stringify(dev ? 'development' : 'production') }
};
if (dev) {
  for (const dial of ['vh4Dial.webp', 'powerballDial.webp'])
    await copyFile('../collections/iron-horizon/artwork/' + dial, 'dist/' + dial);
  const ctx = await esbuild.context(options);
  await ctx.watch();
  const server = await ctx.serve({ servedir: 'dist', host: '127.0.0.1' });
  console.log(`http://127.0.0.1:${server.port}`);
} else {
  await Promise.all([
    esbuild.build(options),
    esbuild.build({ ...options, entryPoints: ['src/api/index.ts'], outfile: 'dist/tonecoil-api.js',
      format: 'iife', globalName: 'ToneCoil' })
  ]);
}
