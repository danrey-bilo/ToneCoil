import cards from './cards.json';

// The same factory image is used by the library, board, inspector and photo viewer.
export function cardArt(id: string) {
  if (!Object.prototype.hasOwnProperty.call(cards, id)) return undefined;
  const slug = cards[id as keyof typeof cards];
  return { slug, src: '/factory/hardware/cards/' + slug + '.webp' };
}
