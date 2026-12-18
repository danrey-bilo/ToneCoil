import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { validateCatalog, validateDiagnosticAliases } from '../validate-catalog.mjs';

const fixture = {
  defaultLanguage: 'ru',
  languages: { en: 'English', ru: 'Русский', 'pt-BR': 'Português' },
  messages: {
    'test.greeting': { en: 'Hello {name}', ru: 'Привет, {name}' },
    'test.route': { en: '{from} to {to}', 'pt-BR': 'Em {to}, de {from}' },
    'native.prefix': { en: 'Could not open ', ru: 'Не удалось открыть ' }
  }
};

async function loadTranslator(catalog) {
  const bundle = await build({
    entryPoints: [fileURLToPath(new URL('../src/i18n/index.ts', import.meta.url))],
    bundle: true,
    format: 'esm',
    platform: 'node',
    write: false,
    plugins: catalog ? [{
      name: 'test-catalog',
      setup(builder) {
        builder.onLoad({ filter: /catalog\.json$/ }, () => ({
          contents: JSON.stringify(catalog), loader: 'json'
        }));
      }
    }] : []
  });
  return import('data:text/javascript;base64,' + Buffer.from(bundle.outputFiles[0].contents).toString('base64'));
}

test('the shipped catalog contains valid language columns and templates', () => {
  const catalog = JSON.parse(readFileSync(new URL('../src/i18n/catalog.json', import.meta.url), 'utf8'));
  validateCatalog(catalog);
  assert.equal(catalog.defaultLanguage, 'en');
  assert.equal(catalog.languages.ru, 'Русский');
  const aliases = JSON.parse(readFileSync(new URL('../src/i18n/legacy_diagnostics.json', import.meta.url), 'utf8'));
  validateDiagnosticAliases(catalog, aliases);
});

test('legacy diagnostics require message IDs and stable unique aliases', () => {
  validateDiagnosticAliases(fixture, { 'native.prefix': ['Original diagnostic '] });
  assert.throws(() => validateDiagnosticAliases(fixture, {}), /Missing diagnostic aliases/);
  assert.throws(() => validateDiagnosticAliases(fixture, { 'native.prefix': ['Same', 'Same'] }), /duplicate diagnostic alias/);
});

test('validation accepts extra languages, sparse rows and reordered placeholders', () => {
  validateCatalog(fixture);
});

test('validation rejects bad locale declarations and unregistered columns', () => {
  assert.throws(() => validateCatalog({ ...fixture, defaultLanguage: 'de' }), /Default language/);
  assert.throws(() => validateCatalog({ ...fixture, languages: { ru: 'Русский' } }), /Register English/);
  assert.throws(() => validateCatalog({ ...fixture, languages: { ...fixture.languages, 'de_de': 'Deutsch' } }),
    /language code/);
  assert.throws(() => validateCatalog({ ...fixture, languages: { ...fixture.languages, de: ' ' } }),
    /display name/);
  assert.throws(() => validateCatalog({ ...fixture, messages: { 'test.hello': { en: 'Hi', de: 'Hallo' } } }),
    /Unknown language column/);
});

test('validation rejects unstable IDs, missing English and invalid placeholders', () => {
  assert.throws(() => validateCatalog({ ...fixture, messages: { 'unstable key': { en: 'Hi' } } }), /message ID/);
  assert.throws(() => validateCatalog({ ...fixture, messages: { 'test.hello': { ru: 'Привет' } } }),
    /Missing English text/);
  assert.throws(() => validateCatalog({ ...fixture, messages: { 'test.hello': { en: 'Hi {name}', ru: 'Привет' } } }),
    /Placeholder names differ/);
  assert.throws(() => validateCatalog({ ...fixture, messages: { 'test.hello': { en: 'Hi { name }' } } }),
    /Malformed placeholder/);
});

test('the web editor uses the requested language and resolves unknown preferences', async () => {
  const { defaultLanguage, resolveLanguage, translator } = await loadTranslator();
  assert.equal(resolveLanguage('en'), 'en');
  assert.equal(resolveLanguage('not-a-language'), defaultLanguage);
  assert.equal(resolveLanguage('toString'), defaultLanguage);
  assert.equal(translator('en')('nav.signalChain'), 'Signal chain');
  assert.equal(translator('ru')('nav.signalChain'), 'Схема подключения');
});

test('the web editor falls back per cell and substitutes named values', async () => {
  const { resolveLanguage, translator } = await loadTranslator(fixture);
  const portuguese = translator('pt-BR');
  assert.equal(resolveLanguage('pt-BR'), 'pt-BR');
  assert.equal(portuguese('test.greeting', { name: '$&' }), 'Hello $&');
  assert.equal(portuguese('test.route', { from: 0, to: 'B' }), 'Em B, de 0');
  assert.equal(portuguese('test.route', { from: 'A' }), 'Em {to}, de A');
  assert.equal(portuguese('native.prefix'), 'Could not open ');
});

test('graph warnings translate their reason and preserve raw module errors', async () => {
  const { formatDiagnostic, translator } = await loadTranslator();
  const id = 'status.graphPreparationFailed';
  const detail = { id: 'native.wiring.feedbackLoop' };
  for (const language of ['en', 'ru']) {
    const tr = translator(language);
    assert.equal(formatDiagnostic({ id, detail }, tr), tr(id, { reason: tr(detail.id) }));
    const raw = 'Error from module: native.wiring.feedbackLoop';
    assert.equal(formatDiagnostic({ id, values: { reason: raw } }, tr), tr(id, { reason: raw }));
  }
});
