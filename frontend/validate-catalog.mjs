import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const messageId = /^[a-z][A-Za-z0-9]*(?:\.[a-z][A-Za-z0-9]*)+$/;
const placeholder = /\{([A-Za-z][A-Za-z0-9_]*)\}/g;
const fields = ['defaultLanguage', 'languages', 'messages'];
const isRecord = value => value !== null && typeof value === 'object' && !Array.isArray(value);
const hasText = value => typeof value === 'string' && value.trim().length > 0;

function requireValid(condition, message) {
  if (!condition) throw new Error(message);
}

function isCanonicalLanguage(code) {
  try {
    return Intl.getCanonicalLocales(code)[0] === code;
  } catch (error) {
    if (error instanceof RangeError) return false;
    throw error;
  }
}

function tokens(text, cell) {
  requireValid(!/[{}]/.test(text.replace(placeholder, '')), `Malformed placeholder in ${cell}`);
  return new Set(Array.from(text.matchAll(placeholder), match => match[1]));
}

export function validateCatalog(catalog) {
  requireValid(isRecord(catalog) && Object.keys(catalog).length === fields.length &&
    fields.every(field => Object.hasOwn(catalog, field)), 'Expected defaultLanguage, languages and messages');
  const { defaultLanguage, languages, messages } = catalog;
  requireValid(isRecord(languages) && Object.hasOwn(languages, 'en'), 'Register English (en) as the fallback language');
  for (const [code, label] of Object.entries(languages)) {
    requireValid(isCanonicalLanguage(code), `Invalid or noncanonical language code ${code}`);
    requireValid(hasText(label), `Missing display name for language ${code}`);
  }
  requireValid(typeof defaultLanguage === 'string' && Object.hasOwn(languages, defaultLanguage),
    'Default language must be registered in languages');
  requireValid(isRecord(messages) && Object.keys(messages).length > 0, 'Expected a nonempty messages table');
  for (const [id, row] of Object.entries(messages)) {
    requireValid(messageId.test(id), `Invalid message ID ${id}`);
    requireValid(isRecord(row) && Object.hasOwn(row, 'en') && hasText(row.en), `Missing English text for ${id}`);
    const expected = tokens(row.en, `${id}.en`);
    for (const [code, text] of Object.entries(row)) {
      const cell = `${id}.${code}`;
      requireValid(Object.hasOwn(languages, code), `Unknown language column ${cell}`);
      requireValid(hasText(text), `Empty translation in ${cell}`);
      const actual = tokens(text, cell);
      requireValid(actual.size === expected.size && [...actual].every(name => expected.has(name)),
        `Placeholder names differ from ${id}.en in ${cell}`);
    }
  }
}

// Sparse locale columns are useful during development. A shipping dictionary
// must cover every enabled language, including uncommon errors and devices.
export function validateCoverage(catalog, devices) {
  requireValid(isRecord(devices?.labels) && isRecord(devices?.descriptions), 'Missing device tables');
  const required = Object.keys(catalog.languages);
  const check = (entries, sourceCodes, table) => {
    requireValid(Object.keys(entries).length > 0, 'Empty ' + table);
    for (const [key, row] of Object.entries(entries)) {
      requireValid(hasText(key) && isRecord(row), 'Invalid row in ' + table);
      for (const code of required)
        if (!sourceCodes.includes(code)) requireValid(hasText(row[code]), 'Missing translation ' + table + '.' + key + '.' + code);
      for (const [code, text] of Object.entries(row)) {
        const name = table === 'descriptions' && code === 'name';
        requireValid((name || Object.hasOwn(catalog.languages, code)) && hasText(text), 'Invalid cell ' + table + '.' + key + '.' + code);
      }
    }
  };
  check(catalog.messages, [], 'messages');
  // Labels are keyed by the original English text. The signed packages
  // already supply English and Russian descriptions, with optional overrides.
  check(devices.labels, ['en'], 'labels');
  check(devices.descriptions, ['en', 'ru'], 'descriptions');
  for (const [id, row] of Object.entries(devices.descriptions)) {
    requireValid(/^[0-9a-f]{8}-(?:[0-9a-f]{4}-){3}[0-9a-f]{12}$/.test(id) && hasText(row.name), 'Invalid device ' + id);
  }
}

export function validateDiagnosticAliases(catalog, aliases) {
  requireValid(isRecord(aliases), 'Expected a diagnostic alias table');
  const nativeIds = Object.keys(catalog.messages).filter(id => id.startsWith('native.'));
  const seen = new Set();
  for (const id of nativeIds) {
    const originals = aliases[id];
    requireValid(Array.isArray(originals) && originals.length > 0, `Missing diagnostic aliases for ${id}`);
    for (const text of originals) {
      requireValid(hasText(text) && !seen.has(text), `Empty or duplicate diagnostic alias for ${id}`);
      seen.add(text);
    }
  }
  requireValid(Object.keys(aliases).length === nativeIds.length, 'Diagnostic aliases must reference native message IDs');
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try {
    const catalog = JSON.parse(readFileSync(new URL('./src/i18n/catalog.json', import.meta.url), 'utf8'));
    validateCatalog(catalog);
    const devices = JSON.parse(readFileSync(new URL('./src/i18n/devices.json', import.meta.url), 'utf8'));
    validateCoverage(catalog, devices);
    const aliases = JSON.parse(readFileSync(new URL('./src/i18n/legacy_diagnostics.json', import.meta.url), 'utf8'));
    validateDiagnosticAliases(catalog, aliases);
  } catch (error) {
    console.error(`Invalid translation catalog: ${error.message}`);
    process.exitCode = 1;
  }
}
