// The screen is a stylised signal path. It doesn't need to read or copy the model weights.
function network(lite: boolean) {
  const columns = lite
    ? [[50, 1], [144, 3], [247, 4], [353, 4], [456, 3], [550, 1]]
    : [[50, 1], [116, 3], [188, 5], [261, 6], [339, 6], [412, 5], [484, 3], [550, 1]];
  const layers = columns.map(([x, count]) => Array.from({ length: count }, (_, i) =>
    ({ x, y: 90 + (i - (count - 1) / 2) * (count <= 4 ? 41 : count === 5 ? 31 : 27) })));
  const palette = ['#21f4dd', '#45f6f7', '#50ddff', '#85d8ff', '#fdd8a0', '#ffb84e', '#ff9841', '#ff8840'];
  const colors = layers.map((_, i) => palette[Math.round(i * 7 / (layers.length - 1))]);
  const paths: string[] = [], points: string[] = [];
  layers.forEach((layer, n) => layer.forEach(({ x, y }, i) => {
    const bright = (i + n) % 3 === 0;
    points.push(`<g transform="translate(${x} ${y})" fill="${colors[n]}">
      <circle r="13" opacity=".8" fill="url(#halo${n})"/>
      <circle r="${bright ? 5 : 4}" fill="#071622" stroke="${colors[n]}" stroke-width="1.25"/>
      <circle r="${bright ? 3.2 : 2.3}"/><circle r="1.2" fill="#fff"/></g>`);
    layers[n + 1]?.forEach(({ x: to, y: end }, j) => {
      const strong = Math.abs(y - end) < 16 || (i * 3 + j + n) % 5 === 0;
      const bend = n === 0 || n === layers.length - 2 ? 38 : 14;
      paths.push(`<path opacity="${strong ? .95 : .32}" stroke-width="${strong ? 1.65 : .95}"
        d="M${x} ${y}C${x + bend} ${y} ${to - bend} ${end} ${to} ${end}"/>`);
    });
  }));
  const gradients = colors.map((color, i) => `<radialGradient id="halo${i}">
    <stop stop-color="${color}"/><stop offset="1" stop-color="${color}" stop-opacity="0"/></radialGradient>`).join('');
  const traces = [0, 1].map(side => `<g transform="${side ? 'translate(600 0) scale(-1 1)' : ''}" stroke="${side ? palette[7] : palette[0]}">
    <path d="M0 90H50" stroke-width="2.5"/>
    <path d="M0 72H44L70 46H84M0 108H44L70 134H84M0 63H40L72 31H118L137 12H165M0 117H40L72 149H118L137 168H165" opacity=".44"/>
    <circle cx="84" cy="46" r="2"/><circle cx="84" cy="134" r="2"/>
    <circle cx="165" cy="12" r="2"/><circle cx="165" cy="168" r="2"/>
  </g>`).join('');
  const svg = `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 600 180" preserveAspectRatio="none">
    <defs>${gradients}
      <linearGradient id="signal" gradientUnits="userSpaceOnUse" x1="30" x2="570">
        ${colors.map((color, i) => `<stop offset="${i / 7}" stop-color="${color}"/>`).join('')}
      </linearGradient>
    </defs>
    <g fill="none" stroke="url(#signal)">${traces}${paths.join('')}</g>${points.join('')}</svg>`;
  return 'data:image/svg+xml,' + encodeURIComponent(svg);
}

export const networkImage = network(false);
export const liteNetworkImage = network(true);
