const paths = {
  download: 'M12 3v12m-5-5 5 5 5-5M4 16v4h16v-4',
  external: 'M13 4h7v7M20 4 9 15M9 5H4v15h15v-5',
  close: 'M5 5l14 14M19 5 5 19',
  inspect: 'M2 12Q12 -3 22 12Q12 27 2 12ZM15 12a3 3 0 1 1-6 0 3 3 0 0 1 6 0',
  magnify: 'M17 10a7 7 0 1 1-14 0 7 7 0 1 1 14 0m-2 5 6 6M7 10h6m-3-3v6',
  fit: 'M3 9h6V3m6 0v6h6M3 15h6v6m6 0v-6h6',
  star: 'm12 3 2.8 5.7 6.2.9-4.5 4.4 1.1 6.2-5.6-3-5.6 3L7.5 14 3 9.6l6.2-.9Z',
  tag: 'M3 3h8l10 10-8 8L3 11zM8 7a1 1 0 1 0 0 2a1 1 0 1 0 0-2',
  undo: 'M8 4 3 9l5 5M3 9h11a6 6 0 0 1 0 12h-2',
  redo: 'm16 4 5 5-5 5m5-5H10a6 6 0 0 0 0 12h2',
  trash: 'M3 6h18M9 6V3h6v3M5 6l1 15h12l1-15M10 10v7m4-7v7',
  chain: 'M2 12h3m5 0h4m5 0h3M5 8h5v8H5zM14 8h5v8h-5z',
  tuner: 'M5 19a10 10 0 1 1 14 0M12 5v2M5.5 9l1.5 1M18.5 9L17 10M12 16l3-7M14 17a2 2 0 1 1-4 0 2 2 0 0 1 4 0',
  micLevels: 'M6 3V8M6 13V21M18 3V12M18 17V21M3 8H9V13H3ZM15 12H21V17H15Z',
  settings: 'M5 3v6m0 4v8M3 9h4v4H3zM12 3v12m0 4v2m-2-6h4v4h-4zM19 3v3m0 4v11m-2-15h4v4h-4z',
  audio: 'M3 9h4l5-4v14l-5-4H3zM16 9a5 5 0 0 1 0 6M19 5a10 10 0 0 1 0 14',
  library: 'M4 4v16M9 4v16M14 5l5 15M3 4h2M8 4h2M3 20h2M8 20h2',
  split: 'M3 12h5c4 0 4-7 8-7h5m-4-4 4 4-4 4M8 12c4 0 4 7 8 7h5m-4-4 4 4-4 4',
  connect: 'M2 8h5V5l4 4-4 4v-3H2zM22 16h-5v-3l-4 4 4 4v-3h5z',
  newFile: 'M6 3h8l5 5v13H5V3h1m8 0v5h5m-7 3v7m-3.5-3.5h7',
  save: 'M4 3h12l5 5v13H3V3zM8 3v6h8V3M7 21v-8h10v8',
  left: 'm15 5-7 7 7 7',
  right: 'm9 5 7 7-7 7',
  up: 'm5 15 7-7 7 7',
  down: 'm5 9 7 7 7-7',
  plus: 'M5 12h14M12 5v14',
  minus: 'M5 12h14',
  power: 'M12 2v10M6 5a9 9 0 1 0 12 0',
  grip: 'M8 5h.2M8 12h.2M8 19h.2M15 5h.2M15 12h.2M15 19h.2',
  search: 'M17 10a7 7 0 1 1-14 0 7 7 0 1 1 14 0m-2 5 6 6',
  expand: 'M3 9V3h6m6 0h6v6m0 6v6h-6M9 21H3v-6'
};

export function Icon({ name }: { name: keyof typeof paths }) {
  return <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor"
    strokeWidth={name === 'grip' ? 3 : 1.8} strokeLinecap="round" strokeLinejoin="round" aria-hidden="true">
    <path d={paths[name]} />
  </svg>;
}
