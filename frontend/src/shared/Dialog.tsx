import { useEffect, useId, useRef, type ReactNode } from 'react';
import type { Translate } from '../i18n';

export function Dialog({
  title,
  tr,
  children,
  close,
  className = '',
  bare = false
}: {
  title: string;
  tr: Translate;
  children: ReactNode;
  close(): void;
  className?: string;
  bare?: boolean;
}) {
  const backdropDown = useRef(false);
  const ref = useRef<HTMLDialogElement>(null),
    id = useId();
  useEffect(() => {
    const dialog = ref.current;
    const previous = document.activeElement;
    if (dialog && !dialog.open) {
      dialog.showModal();
      dialog.querySelector<HTMLElement>('[data-dialog-entry]')?.focus({ preventScroll: true });
    }
    return () => {
      dialog?.close();
      if (previous instanceof HTMLElement && previous.isConnected) previous.focus();
    };
  }, []);
  return (
    <dialog
      ref={ref}
      className={className}
      aria-labelledby={bare ? undefined : id}
      aria-label={bare ? title : undefined}
      onPointerDown={bare ? e => { backdropDown.current = e.button === 0 && e.target === e.currentTarget; } : undefined}
      onPointerCancel={bare ? () => { backdropDown.current = false; } : undefined}
      onClick={bare ? e => {
        if (backdropDown.current && e.target === e.currentTarget) close();
        backdropDown.current = false;
      } : undefined}
      onCancel={(e) => {
        e.preventDefault();
        close();
      }}>
      {!bare && <header>
        <h2 id={id}>{title}</h2>
        <button
          type="button"
          className="close-dialog"
          aria-label={tr('common.close')}
          onClick={close}>
          ×
        </button>
      </header>}
      {children}
    </dialog>
  );
}
