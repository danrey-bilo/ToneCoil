import { useLayoutEffect, useRef, type CSSProperties } from 'react';
import { EquipmentSprite } from './EquipmentSprite';
import type { EquipmentRect } from '../api';

export type MicrophoneOption = { value: number; label: string; image?: EquipmentRect; photo?: string; selected: boolean };

export function MicrophoneChooser({ at, title, options, choose, dismiss, spriteSheet }: {
  at: { x: number; y: number }; title: string; options: MicrophoneOption[];
  choose(value: number): void; dismiss(restoreFocus: boolean): void; spriteSheet?: string;
}) {
  const ref = useRef<HTMLDivElement>(null);
  const close = useRef(dismiss);
  close.current = dismiss;
  useLayoutEffect(() => {
    const menu = ref.current;
    if (!menu) return;
    const { width, height } = menu.getBoundingClientRect();
    menu.style.left = Math.max(8, Math.min(at.x + 7, window.innerWidth - width - 8)) + 'px';
    menu.style.top = Math.max(8, at.y + height + 12 > window.innerHeight ? at.y - height - 7 : at.y + 7) + 'px';
    (menu.querySelector<HTMLElement>('[aria-checked="true"]') ?? menu.querySelector('button'))?.focus({ preventScroll: true });
    const outside = (event: PointerEvent) => {
      if (event.target instanceof Node && !menu.contains(event.target)) close.current(false);
    };
    const resized = () => close.current(false);
    window.addEventListener('pointerdown', outside, true);
    window.addEventListener('resize', resized);
    return () => {
      window.removeEventListener('pointerdown', outside, true);
      window.removeEventListener('resize', resized);
    };
  }, [at]);
  return <div ref={ref} className="equipment-mic-menu" role="menu" aria-label={title}
    style={spriteSheet ? { '--equipment-sprites': 'url("' + spriteSheet + '")' } as CSSProperties : undefined}
    onKeyDown={event => {
      if (event.key === 'Escape') {
        event.preventDefault();
        event.stopPropagation();
        dismiss(true);
        return;
      }
      if (!['ArrowDown', 'ArrowUp', 'Home', 'End'].includes(event.key)) return;
      event.preventDefault();
      const items = Array.from(event.currentTarget.querySelectorAll('button'));
      const index = items.findIndex(item => item === document.activeElement);
      const next = event.key === 'Home' ? 0 : event.key === 'End' ? items.length - 1 :
        (index + (event.key === 'ArrowDown' ? 1 : -1) + items.length) % items.length;
      items[next]?.focus();
    }}>
    {options.map(option => <button key={option.value} type="button" role="menuitemradio"
      aria-checked={option.selected} onClick={() => choose(option.value)}>
      {option.image && <EquipmentSprite frame={option.image}/>}
      {option.photo && <img alt="" src={option.photo} width="47" height="19" draggable={false}/>}
      {option.label}
      {option.selected && <span className="equipment-mic-menu-check" aria-hidden="true">✓</span>}
    </button>)}
  </div>;
}
