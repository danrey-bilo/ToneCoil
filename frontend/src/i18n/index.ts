import catalog from './catalog.json';

export type MessageId = keyof typeof catalog.messages;
type Values = Record<string, string | number>;
export type Translate = (id: MessageId, values?: Values) => string;
export type Diagnostic = ({ id: MessageId; values?: Values; detail?: Diagnostic } | { text: string }) & { context?: string };

export function formatDiagnostic(message: Diagnostic | null | undefined, tr: Translate): string {
  if (!message) return '';
  const text = 'id' in message
    ? tr(message.id, message.detail ? { ...message.values, reason: formatDiagnostic(message.detail, tr) } : message.values)
    : message.text;
  return message.context ? message.context + ' · ' + text : text;
}

type TranslationRow = Readonly<Record<string, string | undefined>>;

export const defaultLanguage = catalog.defaultLanguage;
export const languages = Object.entries(catalog.languages);

function hasOwn(value: object, key: string) {
  return Object.prototype.hasOwnProperty.call(value, key);
}

export function resolveLanguage(language: string) {
  return hasOwn(catalog.languages, language) ? language : defaultLanguage;
}

export function translator(language: string): Translate {
  const locale = resolveLanguage(language);
  return (id, values) => {
    const row: TranslationRow | undefined = hasOwn(catalog.messages, id) ? catalog.messages[id] : undefined;
    const message = row?.[locale] || row?.en || id;
    return values ? message.replace(/\{([A-Za-z][A-Za-z0-9_]*)\}/g,
      (placeholder, key: string) => (hasOwn(values, key) ? String(values[key]) : placeholder)) : message;
  };
}

export function localizedLabel(labels: TranslationRow, language: string) {
  return (hasOwn(labels, language) ? labels[language] : undefined) || labels.en || labels.ru;
}
