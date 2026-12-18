import { useEffect } from 'react';
import type { Page } from '../api/commands';
import { send, type Model } from '../api';

export function useEditorShortcuts(page: Page, go: (page: Page) => void, beginSave: (copy: boolean) => void, model: Model) {
  const { generation, presetEdits, canUndo, canRedo } = model;
  useEffect(() => {
    const keyDown = (event: KeyboardEvent) => {
      if (
        event.defaultPrevented ||
        event.isComposing ||
        document.querySelector('dialog[open]') ||
        (event.target instanceof HTMLElement &&
          (event.target.isContentEditable || event.target.closest('input,textarea,select')))
      )
        return;
      if (event.key === 'Escape' && (page === 'presets' || page === 'tuner')) {
        go('chain');
        return;
      }
      if (page !== 'chain' || !(event.ctrlKey || event.metaKey) || event.altKey) return;
      const letter = event.key.toLowerCase();
      const key = /^[a-z]$/.test(letter) ? letter : event.code.replace(/^Key/, '').toLowerCase();
      if (key === 'o' && !event.shiftKey) {
        event.preventDefault();
        if (!event.repeat) go('presets');
      } else if (key === 's') {
        event.preventDefault();
        if (!event.repeat) beginSave(event.shiftKey);
      } else if (key === 'z' || key === 'y') {
        const redo = key === 'y' || event.shiftKey;
        if (!(redo ? canRedo : canUndo)) return;
        event.preventDefault();
        if (!event.repeat) send(redo ? 'redo' : 'undo', { generation, presetEdits });
      }
    };
    window.addEventListener('keydown', keyDown);
    return () => window.removeEventListener('keydown', keyDown);
  }, [page, beginSave, go, canUndo, canRedo, generation, presetEdits]);
}
