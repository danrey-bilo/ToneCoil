import type { Metal } from './design';

// Dark return, edge scatter, broad key, mid-tone, bounce, unlit return.
type Finish = { colors: string[]; relief: number; stock: 'brush' | 'paint' };
export const finishes: Record<Metal, Finish> = {
  satin:    { colors: ['#9f9e99','#c5c6c6','#e8e7e2','#c0c1bf','#dddedf','#aaa9a8'], stock:'brush',relief:.27 },
  gold:     { colors: ['#936c36','#ca9e54','#f4d396','#d2ab67','#e9c482','#a3783b'], stock:'brush',relief:.52 },
  nickel:   { colors: ['#7a746e','#b6b0a7','#f2eae0','#aaa39e','#d1c9c1','#746e69'], stock:'brush',relief:.65 },
  bronze:   { colors: ['#725538','#ac8759','#d6b486','#9a7954','#b99970','#72573d'], stock:'brush',relief:.49 },
  iron:     { colors: ['#4f4e4b','#a5a4a0','#d3d4d1','#969794','#bdbfbe','#73726f'], stock:'brush',relief:.52 },
  graphite: { colors: ['#131313','#222223','#302f2e','#201f20','#252528','#141414'], stock:'brush',relief:.21 },
  'blued-steel': { colors: ['#13191f','#232932','#484c50','#293138','#41474e','#191d22'], stock:'brush',relief:.34 },
  'brushed-black': { colors: ['#201e1c','#333230','#4b4a47','#333434','#393a3a','#21211f'], stock:'brush',relief:.35 },
  indigo:   { colors: ['#1a2127','#2f3b44','#404955','#313b46','#36424c','#21282f'], stock:'brush',relief:.26 },
  rubber:   { colors: ['#100f11','#181719','#212022','#19181b','#1f1d20','#100f10'], stock:'paint',relief:.19 },
  black:    { colors: ['#101010','#1b1b1c','#222223','#18191a','#1b1a1b','#101011'], stock:'paint',relief:.20 },
  cream:    { colors: ['#c5b69a','#ebe2c9','#f9f1dc','#ede4d0','#f4eddd','#bfb49d'], stock:'paint',relief:.35 },
  green:    { colors: ['#06272a','#0d3a3b','#1b4c49','#0d3838','#113c3a','#08292c'], stock:'paint',relief:.28 },
  signal:   { colors: ['#381309','#6e260d','#a12b04','#531004','#862308','#3d0c03'], stock:'paint',relief:.12 },
  saffron:  { colors: ['#b17308','#eca708','#ffda1b','#ffbc00','#ffcf01','#c78406'], stock:'paint',relief:.32 },
  orange:   { colors: ['#ac4003','#ea5b02','#ff8c09','#f76503','#ff8206','#b54202'], stock:'paint',relief:.3 }
};
