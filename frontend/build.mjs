import * as esbuild from 'esbuild';
import { mkdir, copyFile } from 'node:fs/promises';
import { isAbsolute, relative, resolve, sep } from 'node:path';

const dev = process.argv.includes('--serve');
await mkdir('dist', { recursive: true });
await copyFile('index.html', 'dist/index.html');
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
  bundle: true,
  loader: { '.webp': 'dataurl' },
  plugins: [sourceBoundary],
  outfile: 'dist/app.js',
  target: 'es2020',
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
