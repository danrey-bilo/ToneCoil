import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { validateCatalog, validateCoverage, validateDiagnosticAliases } from '../validate-catalog.mjs';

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
  assert.equal(translator('uk')('nav.signalChain'), 'Схема підключення');
  assert.equal(translator('de')('nav.signalChain'), 'Signalkette');
  assert.equal(translator('fr')('nav.signalChain'), 'Chaîne du signal');
});

test('shipped locales cover the application, diagnostics and hardware', () => {
  const catalog = JSON.parse(readFileSync(new URL('../src/i18n/catalog.json', import.meta.url), 'utf8'));
  const devices = JSON.parse(readFileSync(new URL('../src/i18n/devices.json', import.meta.url), 'utf8'));
  validateCoverage(catalog, devices);
  assert.deepEqual(Object.keys(catalog.languages), ['en', 'ru', 'uk', 'de', 'fr']);
  delete devices.labels['Microphone B Level'].uk;
  assert.throws(() => validateCoverage(catalog, devices), /Microphone B Level.uk/);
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
  for (const language of ['en', 'ru', 'uk', 'de', 'fr']) {
    const tr = translator(language);
    assert.equal(formatDiagnostic({ id, detail }, tr), tr(id, { reason: tr(detail.id) }));
    const raw = 'Error from module: native.wiring.feedbackLoop';
    assert.equal(formatDiagnostic({ id, values: { reason: raw } }, tr), tr(id, { reason: raw }));
  }
});

test('hardware readouts follow the locale while faceplate modes and note divisions stay intact', async () => {
  const bundle = await build({
    stdin: {
      contents: "export * from './modules/tweed/text';export * from './modules/hardware/controlName';" +
                "export * from './modules/unitText';export * from './i18n';",
      resolveDir: fileURLToPath(new URL('../src/', import.meta.url))
    },
    bundle: true, format: 'esm', platform: 'node', write: false
  });
  const { translator, tweedText, switchPositions, unitText, controlName } = await import(
    'data:text/javascript;base64,' + Buffer.from(bundle.outputFiles[0].contents).toString('base64'));
  for (const language of ['en', 'ru', 'uk', 'de', 'fr']) {
    const tr = translator(language);
    const text = tweedText(tr, new Map([['volume','Volume'], ['division','BPMMeter']]), [
      {key:'Volume', name:'localized volume'}, {key:'BPMMeter', name:'localized note'}
    ]);
    assert.equal(text.label('volume', 'VOLUME'), 'localized volume');
    assert.equal(text.label('division', 'RATE'), 'localized note');
    assert.equal(text.label('power', 'Power'), tr('equipment.ampPower'));
    assert.equal(text.state('enabled', false), tr('board.bypassed'));
    assert.equal(text.input(2), tr('common.input') + ' 2');
    assert.equal(text.channel('MIC.'), tr('tweed.microphone'));
    assert.equal(text.channel('BRIGHT'), 'BRIGHT');
    assert.equal(text.amount('1/8 T'), '1/8 T');
    assert.equal(text.mode(3), tr('equipment.lcr'));
    for (const unit of ['ms', 'dB', 'Hz']) {
      const decimal = language === 'en' ? '.' : ',';
      assert.equal(text.amount('2.51 ' + unit), '2' + decimal + '51 ' + unitText(unit, tr));
    }
    assert.equal(unitText('%',tr), '%');
    assert.equal(unitText('custom',tr), 'custom');
    assert.equal(controlName('RHYTHM', 'Rhythm'), 'RHYTHM');
    assert.deepEqual(switchPositions({states:['NORMAL','BRIDGE']}, undefined, tr), ['NORMAL','BRIDGE']);
    assert.deepEqual(switchPositions({states:['OFF','ON']}, undefined, tr), [tr('controls.off'),tr('controls.on')]);
  }
});
