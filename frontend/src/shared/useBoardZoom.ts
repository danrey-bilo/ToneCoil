import { useState } from 'react';
import { zoomSetting } from '../board/viewport';

const key = 'tonecoil.boardZoom';

export function useBoardZoom() {
  const [zoom, setZoom] = useState(() => {
    try {
      return zoomSetting(Number(localStorage.getItem(key)));
    } catch {
      return 1;
    }
  });

  function changeZoom(value: number) {
    const next = zoomSetting(value);
    setZoom(next);
    try {
      localStorage.setItem(key, String(next));
    } catch {
      // Hosts may disable persistent storage. The current editor still retains its zoom.
    }
  }

  return { zoom, changeZoom };
}
