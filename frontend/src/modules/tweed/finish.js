export const finish = `
*,
*::after,
*::before {
  box-sizing: border-box;
}
[hidden] {
  display: none !important;
}
button {
  font: inherit;
  color: inherit;
  border: 0;
  background: transparent;
  cursor: pointer;
  padding: 0;
  touch-action: manipulation;
  -webkit-tap-highlight-color: transparent;
}
/* All hardware uses a single coordinate space per device. */
.device {
  position: relative;
  width: 100%;
  isolation: isolate;
  container-type: inline-size;
  user-select: none;
  -webkit-user-select: none;
  line-height: 1;
  color: #fff4dc;
  touch-action: pan-x pan-y;
  --shadow:0 .36cqw .24cqw #08040191;
}
.shell,
.print,
.rotor,
.device .part img,
.device .bolt img,
.device .layer {
  position: absolute;
  inset: 0;
  width: 100%;
  height: 100%;
  pointer-events: none;
}
.device img {
  max-width: none;
  pointer-events: none;
  -webkit-user-drag: none;
}
.enclosure {
  position: absolute;
  inset: 0;
  pointer-events: none;
  z-index: -1;
}
.shell .powder {
  filter: var(--coat,none);
}
.print {
  z-index: 1;
  overflow: visible;
  font-family: TCPanel, 'Arial Narrow', sans-serif;
  font-weight: 700;
}
.print text {
  dominant-baseline: central;
  text-anchor: middle;
  fill: currentColor;
  letter-spacing: 0.025em;
}
.device .control {
  display: block;
  color: inherit;
  appearance: none;
  border: 0;
  margin: 0;
  padding: 0;
  touch-action: none;
  z-index: 2;
  outline-offset: 1px;
  border-radius: 50%;
  overflow: visible;
}
.device .control > * {
  pointer-events: none;
}
.device .control.held[data-circular='true'] {
  cursor: grabbing;
}
.device .control[data-gripped='true']:focus-visible {
  outline: none;
  box-shadow: none;
}
.device .control:focus-visible:not(.held, [data-gripped='true']) {
  outline: 2px solid #ffc382;
  box-shadow: 0 0 0 4px #18110c91;
}
.part {
  position: absolute;
  display: block;
  overflow: hidden;
}
.amp {
  color: #fcf5e5;
}
.amp .print text {
  letter-spacing: 0.036em;
  paint-order: stroke;
  stroke-width: 1.7px;
  stroke: #2e1d1161;
  filter: drop-shadow(0 0.56px 0.68px #170e0885);
}
.amp .print .scale {
  letter-spacing: -0.03em;
}
.dial {
  cursor: ns-resize;
}
.dial .rotor {
  display: block;
  transform-origin: 50% 50%;
}
.lit-part {
  display: block;
  position: absolute;
  top: -25%;
  left: -25%;
  width: 150%;
  height: 150%;
  pointer-events: none;
}
.device .dial.held,
.device .lever:active {
  cursor: grabbing;
}
.full-bolt,
.mini-bolt {
  position: absolute;
  display: block;
  left: 50%;
  width: 87%;
  aspect-ratio: 1;
  top: 50%;
  transform: translate(-50%, -50%);
}
.mini-bolt {
  width: 93%;
}
.lens {
  pointer-events: none;
  z-index: 2;
  border-radius: 50%;
  filter: drop-shadow(0.035cqw 0.09cqw 0.065cqw #130904df) drop-shadow(0.21cqw 0.38cqw 0.25cqw #1506028c);
}
.lens .part {
  clip-path: ellipse(47% 47% at center);
}
.lens::after,
.lens::before {
  content: '';
  position: absolute;
  inset: 16%;
  border-radius: 100%;
  transition: opacity 55ms;
}
.lens::after {
  background: radial-gradient(
    circle at 54% 53%,
    #fff9c8 2%,
    #ffc77a 9%,
    #ff4a26ed 23%,
    #f90804ce 40%,
    #db0002a1 63%,
    transparent 71%
  );
  opacity: 0;
}
.lens.on::after {
  opacity: 1;
}
.indicator::before {
  z-index: 1;
  background: radial-gradient(ellipse at 36% 20%, #fff9de73 3%, transparent 25%);
  transform: rotate(-26deg);
}
.jewel .unlit {
  clip-path: circle(33.8% at 50% 49.8%);
  filter: brightness(0.34) saturate(0.83) contrast(1.11);
  transition: opacity 182ms ease-in;
}
.jewel .unlit::after {
  content: '';
  position: absolute;
  inset: 0;
  background: radial-gradient(circle at 54% 51%, #850816f2 4%, #92111aad 23%, transparent 38%);
}
.jewel.on .unlit {
  opacity: 0;
  transition: opacity 72ms ease-out;
}
.jewel::before {
  z-index: 1;
  inset: 17%;
  background: linear-gradient(134deg, #ffffffda, #ffe9e244);
  clip-path: polygon(10% 27%, 32% 14%, 46% 35%, 22% 43%);
  opacity: 0.37;
}
.jewel.on::before {
  opacity: 0.17;
}
.jewel::after {
  inset: 16%;
  background: radial-gradient(circle at 54% 52%, #fffadaac 2%, #ff952a46 29%, #f51d092e 58%, transparent 73%);
  box-shadow:
    0 0 0.3cqw #ff5212c4,
    0 0 0.93cqw #ff2606a8,
    0 0 1.9cqw #ff250b61,
    0 0.6cqw 3.6cqw #ff41002d;
  transition-duration: 172ms;
}
.jewel.on::after {
  transition-duration: 95ms;
}
.amp [data-key='power'] .full-bolt::after {
  content: '';
  position: absolute;
  inset: 7%;
  border-radius: 100%;
  opacity: 0;
  background: radial-gradient(ellipse at 101% 49%, #ff7041ab 0%, #ff2b1624 13%, transparent 36%);
  mix-blend-mode: screen;
  transition: opacity 146ms;
}
.amp:has(.jewel.on) [data-key='power'] .full-bolt::after {
  opacity: 0.53;
}
.jack .socket {
  position: absolute;
  left: -25%;
  top: -25%;
  width: 150%;
  height: 150%;
}
.bpm .bpm {
  clip-path: circle(48%);
}
.jack .inserted,
.jack .strain {
  position: absolute;
  inset: 0;
  pointer-events: none;
}
.jack .wire {
  position: absolute;
  filter: drop-shadow(0.15cqw 0.09cqw 0.13cqw #080300ae) drop-shadow(0.41cqw 0.5cqw 0.4cqw #14080187);
}
.jack .strain {
  filter: drop-shadow(0.12cqw 0.27cqw 0.11cqw #130903b8) drop-shadow(0.48cqw 0.6cqw 0.33cqw #160c0787);
}
.jack:not([aria-pressed='true']) .inserted {
  display: none;
}
.device .jack[aria-pressed='true'] {
  z-index: 3;
}
.jack.linked::after {
  content: '';
  position: absolute;
  inset: 2%;
  border-radius: 50%;
  background: conic-gradient(#90461c, #fcc464, #9c4814, #ffbf43, #ffde7f, #b44909, #ffdb8d, #90461c);
  mask: radial-gradient(closest-side, transparent 89%, #000 92%);
  box-shadow: 0 0 0.45cqw #d17013a8;
}
.pedal {
  --shadow:.35cqw .9cqw .65cqw #0803019a;
}
.pedal .print {
  color: #fff5e3;
}
.pedal .print text {
  paint-order: stroke;
  stroke: #2915041f;
  stroke-width: 1.3;
}
.pedal .print .scale {
  letter-spacing: 0.055em;
}
.pedal .print .brand-ink {
  letter-spacing: -0.045em;
  font-family: 'Segoe UI', Arial, sans-serif;
  font-weight: 750;
}
.pedal .print .name-ink {
  font-family: TCStamp, Arial, sans-serif;
  letter-spacing: 0.034em;
}
.pedal .mini-bolt::before {
  content: '';
  position: absolute;
  inset: 10%;
  border-radius: 50%;
  background: #130e0b;
  box-shadow: 0 0.2cqw 0.38cqw #0804038a;
}
.pedal .bpm {
  filter: drop-shadow(var(--shadow));
}
.pedal .indicator {
  filter: drop-shadow(0.08cqw 0.12cqw 0.09cqw #110600bd) drop-shadow(0.23cqw 0.48cqw 0.31cqw #0d040199);
}
.pedal .indicator::after {
  box-shadow:
    0 0 0.45cqw #ff4220c2,
    0 0 1.43cqw #fc17089e,
    0 0 3.6cqw #ff2a044f;
}
.delay .shell {
  --coat:hue-rotate(178deg) saturate(1.24) brightness(1.2);
}
.flanger .shell {
  --coat:hue-rotate(82deg) saturate(.99) brightness(1.16);
}
.opto .print {
  color: #201712;
}
.opto .pedal-logo {
  position: absolute;
  filter: brightness(0.1);
  opacity: 0.94;
  pointer-events: none;
}
.eq .shell {
  clip-path: polygon(
    4.9% 1.1%,
    39% 1.1%,
    40% 0.4%,
    60% 0.4%,
    61% 1.1%,
    95.1% 1.1%,
    95.1% 34.2%,
    100% 34.2%,
    100% 44%,
    95.4% 44%,
    95.4% 95.45%,
    58% 95.45%,
    58% 100%,
    42% 100%,
    42% 95.45%,
    4.6% 95.45%,
    4.6% 44%,
    0 44%,
    0 34.2%,
    4.9% 34.2%
  );
}
.eq .rail-plate {
  pointer-events: none;
  border-radius: 4%/6%;
  background:
    linear-gradient(112deg, #9aa9b125, transparent 58%, #e0e6ea09),
    linear-gradient(166deg, #99999918, transparent 50%);
  box-shadow:
    inset 0 0.2cqw 0.64cqw #0009,
    inset 0 -0.13cqw 0.28cqw #f3eadc34;
}
.eq .fader-track {
  border-radius: 8%/4%;
  cursor: ns-resize;
}
.eq .fader-track::before {
  position: absolute;
  content: '';
  top: 5%;
  bottom: 5%;
  width: 36%;
  left: 32%;
  border-radius: 100px;
  background: linear-gradient(90deg, #090908, #111113 37%, #08090a 56%, #171719 91%, #08090a);
  box-shadow:
    inset 0.16cqw 0.44cqw 0.54cqw #000,
    inset 0 0 0.31cqw #000,
    0 0.13cqw 0.13cqw #dfd6c477;
}
.eq .fader-track .cap {
  position: absolute;
  left: 11%;
  width: 78%;
  height: 26%;
  transform: translateY(-50%);
  pointer-events: auto;
  filter: brightness(var(--exposure));
}
.eq .fader-track:not(.held) .cap {
  transition:
    top 65ms ease-out,
    filter 65ms ease-out;
}
.eq .cap img {
  position: absolute;
  width: 229%;
  height: auto;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%);
}
.eq .pad {
  border-radius: 3%;
  overflow: hidden;
  transform-origin: 50% 0;
  z-index: 1;
  transition:
    transform 91ms cubic-bezier(0.18, 0.83, 0.32, 1.09),
    filter 65ms;
}
.eq .pad img {
  position: absolute;
  width: 110.118%;
  height: 161.538%;
  left: -5.059%;
  top: -54.71%;
}
.eq .pad.depressed {
  transition:
    transform 52ms cubic-bezier(0.36, 0.03, 0.64, 1),
    filter 52ms;
  transform: perspective(420cqw) rotateX(-3.2deg) scaleY(0.989);
  filter: brightness(0.94);
}
.eq .pad::after {
  content: '';
  pointer-events: none;
  position: absolute;
  inset: 0;
  border-radius: 3%;
  box-shadow: inset 0 0.27cqw 0.6cqw #5e4d3d0d;
  transition: box-shadow 95ms;
}
.eq .pad.depressed::after {
  box-shadow:
    inset 0 1.04cqw 1.34cqw #33241a45,
    inset 0 -0.91cqw 1.42cqw #44362c69;
}
.eq .indicator .part {
  clip-path: circle(43%);
}
.rack .bpm::before,
.rack .bpm::after {
  content: '';
  position: absolute;
  inset: 14%;
  z-index: 1;
  border-radius: 50%;
  transition:
    box-shadow 65ms,
    transform 65ms;
}
.rack .bpm::after {
  content: 'BPM';
  display: grid;
  place-items: center;
  font: 700 1.9cqw TCPanel;
  color: #d4cbba;
  text-shadow: 0 0.09cqw 0.15cqw #000;
}
.rack .bpm[aria-pressed='true']::after {
  color: #ffbd75;
  text-shadow:
    0 0 0.55cqw #ff6d00,
    0 0 1.16cqw #ff7024a4;
}
.rack .bpm[aria-pressed='true']::before {
  box-shadow:
    inset 0 0 0.22cqw #ff832ea3,
    0 0 0.63cqw #f8832944;
}
.rack .bpm.depressed::before {
  box-shadow: inset 0 0.55cqw 0.52cqw #000c;
  transform: scale(0.977);
}
.rack .bpm.depressed::after {
  transform: translateY(0.19cqw) scale(0.972);
}
.rack .display,
.rack .meter {
  background: linear-gradient(162deg, #221e1d, #100e0e 45%, #211914);
  border: 0.14cqw solid #100f0e;
  box-shadow:
    inset 0 0.44cqw 0.65cqw #000c,
    0 0.12cqw 0.08cqw #fff5,
    0 -0.09cqw 0.05cqw #111;
}
.rack .display {
  position: absolute;
  overflow: hidden;
  border-radius: 0.59cqw;
  pointer-events: none;
  z-index: 2;
}
.rack .display::after,
.rack .meter::after {
  content: '';
  position: absolute;
  inset: 0;
  border-radius: inherit;
  background:
    linear-gradient(172deg, rgba(244, 242, 231, 0.083), #fff1 42%, transparent 42.6%),
    linear-gradient(115deg, #fff1, transparent 23%, transparent 80%, #fff1);
  box-shadow:
    inset 0 0.07cqw 0.1cqw #ffffff1a,
    inset 0.06cqw 0.36cqw 0.55cqw #0009;
  pointer-events: none;
}
.rack .display .digits {
  position: absolute;
  inset: 0;
  clip-path: inset(50%);
  white-space: nowrap;
}
.rack .led-glass {
  width: 100%;
  height: 100%;
  position: absolute;
  inset: 0;
}
.rack .led-glass .lit {
  fill: #ffb263;
  filter: drop-shadow(0 0 3px #ff5a14d9);
}
.rack .led-glass .dark {
  fill: #462816;
  opacity: 0.49;
}
.rack .display small {
  position: absolute;
  bottom: 15%;
  right: 5.7%;
  font: 700 1.68cqw TCPanel;
  color: #ffa955;
  text-shadow: 0 0 0.44cqw #ff6813c4;
}
.rack .display.clocked small {
  font-size: 1.26cqw;
}
.rack .meter {
  display: flex;
  gap: 1.18%;
  align-items: center;
  padding: 0.36% 0.52%;
  border-radius: 0.34cqw;
  z-index: 3;
  touch-action: none;
}
.rack .meter span {
  height: 96%;
  flex: 1;
  pointer-events: none;
  border-radius: 0.09cqw;
  background: linear-gradient(#16261d, #293f30, #182c1f);
  box-shadow: inset 0 0.07cqw 0.14cqw #ffffff1c;
  --lit:#56e182;
  --hot:#baffab;
  position: relative;
}
.rack .meter span:nth-last-child(-n + 5) {
  background: linear-gradient(#39271b, #4e3922, #33241a);
  --lit:#f6871b;
  --hot:#ffdc88;
}
.rack .meter span:nth-last-child(-n + 2) {
  background: linear-gradient(#321b19, #512425, #361717);
  --lit:#f31b17;
  --hot:#ff7f46;
}
.rack .meter span::before {
  content: '';
  position: absolute;
  inset: 0;
  background: radial-gradient(ellipse,var(--hot),var(--lit));
  box-shadow: 0 0 .55cqw var(--lit);
  opacity: 0;
  transition: opacity 82ms ease-out var(--fade);
}
.rack .meter:active span::before,
.rack .meter span.hot::before,
.rack .meter span.signal::before {
  opacity: 1;
  transition: opacity 14ms;
}
@media (prefers-reduced-motion: reduce) {
  .device *,
  .device *::before,
  .device *::after {
    transition: none !important;
  }
}
`;
