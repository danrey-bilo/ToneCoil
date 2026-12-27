// © 2026 Balochi Daniel · ToneCoil™
'use strict';

const $ = selector => document.querySelector(selector);
const $$ = selector => Array.from(document.querySelectorAll(selector));

function element(tag, className, text) {
  const node = document.createElement(tag);
  if (className) node.className = className;
  if (text) node.textContent = text;
  return node;
}

function icon(name) {
  const ns = 'http://www.w3.org/2000/svg';
  const svg = document.createElementNS(ns, 'svg');
  svg.setAttribute('class', 'icon ' + name);
  svg.setAttribute('aria-hidden', 'true');
  const use = document.createElementNS(ns, 'use');
  use.setAttribute('href', '#i-' + name);
  svg.append(use);
  return svg;
}

const gearById = new Map(modules.map(unit => [unit.id, unit]));
const presetMap = new Map(modules.map(unit => [unit.id, presets.filter(item => item.chain.includes(unit.id))]));
const collections = [...new Set(modules.map(unit => unit.collection))].sort();
const url = new URL(location.href);
const requested = url.searchParams.get('lang');
const preferred = navigator.languages.map(code => code.split('-')[0]);
const lang = [requested, ...preferred].find(code => Object.hasOwn(translations, code)) || 'en';
const t = translations[lang];

function localize() {
  document.documentElement.lang = lang;
  document.title = 'ToneCoil™ — ' + t.page;
  $$('[data-t]').forEach(node => { node.textContent = t[node.dataset.t]; });
  $$('[data-label]').forEach(node => { node.setAttribute('aria-label', t[node.dataset.label]); });
  const dir = lang === 'en' ? '' : lang + '/';
  $$('[data-guide]').forEach(link => {
    link.href = 'https://github.com/danrey-bilo/ToneCoil/blob/v0.9.5/docs/' + dir + 'guide.md';
  });
  const date = new Intl.DateTimeFormat(lang, { dateStyle: 'medium', timeZone: 'UTC' });
  $$('time').forEach(node => { node.textContent = date.format(new Date(node.dateTime)); });
  $('#query').placeholder = t.search;
  $('#language span').textContent = lang.toUpperCase();
  $('#language').setAttribute('aria-label', t.language + ' ' + lang.toUpperCase());
  const current = $('#languages a[lang="' + lang + '"]');
  current.setAttribute('aria-current', 'true');
  current.append(icon('check'));
  $('#languages').addEventListener('click', event => {
    const link = event.target.closest('a');
    if (!link) return;
    const target = new URL(location.href);
    target.searchParams.set('lang', link.lang);
    link.href = target;
  });
}

// Popovers use ordinary links and buttons so keyboard navigation works without a custom menu widget.
const toggles = [$('#language'), $('#filter'), $('#menu')];

function setPopover(button, open) {
  const panel = document.getElementById(button.getAttribute('aria-controls'));
  button.setAttribute('aria-expanded', String(open));
  if (button.id === 'menu') {
    panel.classList.toggle('open', open);
    button.replaceChildren(icon(open ? 'x' : 'menu'));
  } else panel.hidden = !open;
}

function closePopovers() {
  for (const button of toggles) {
    if (button.getAttribute('aria-expanded') === 'true') setPopover(button, false);
  }
}

function navigation() {
  for (const button of toggles) {
    button.addEventListener('click', event => {
      const open = button.getAttribute('aria-expanded') !== 'true';
      closePopovers();
      if (open) {
        setPopover(button, true);
        if (button.id === 'menu' && event.detail === 0) $('#navigation a').focus();
      }
    });
  }
  document.addEventListener('click', event => {
    if (!toggles.some(button => event.composedPath().includes(button))) closePopovers();
  });
  document.addEventListener('focusin', event => {
    for (const button of toggles) {
      const panel = document.getElementById(button.getAttribute('aria-controls'));
      if (button.getAttribute('aria-expanded') === 'true' &&
          !panel.contains(event.target) && !button.contains(event.target)) setPopover(button, false);
    }
  });
  document.addEventListener('keydown', event => {
    if (event.key !== 'Escape' || $('dialog[open]')) return;
    const button = toggles.find(node => node.getAttribute('aria-expanded') === 'true');
    if (button) {
      closePopovers();
      button.focus();
    } else if (!$('#refine').hidden) {
      event.preventDefault();
      toggleSearch(false);
    }
  });
  matchMedia('(max-width: 910px)').addEventListener('change', closePopovers);
}

function normalized(text) {
  return text.toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g, '')
    .replace(/×/g, 'x').replace(/[^a-z0-9а-яіїєґ]+/g, '');
}

const keywords = new Map(modules.map(unit => [
  unit.id,
  [unit.name, unit.collection, t[unit.kind], t[unit.family], unit.family, unit.id,
    ...presetMap.get(unit.id).map(item => item.name)].map(normalized).join(' ')
]));
const filters = { kind: 'all', collection: '', query: '', expanded: false };

function matches(unit) {
  if (filters.kind !== 'all' && filters.kind !== unit.kind) return false;
  if (filters.collection && filters.collection !== unit.collection) return false;
  const terms = filters.query.trim().split(/\s+/).map(normalized);
  return terms.every(term => keywords.get(unit.id).includes(term));
}

function card(unit, index) {
  const link = element('a', 'module');
  link.href = '#module/' + unit.id;
  link.dataset.id = unit.id;
  link.dataset.type = unit.kind;
  const picture = element('span', 'module-photo');
  const img = new Image();
  img.alt = '';
  img.loading = index < 4 ? 'eager' : 'lazy';
  img.decoding = 'async';
  img.src = 'assets/gear/' + unit.id + '.webp';
  picture.append(img);
  const caption = element('span', 'module-copy');
  const labels = element('span');
  labels.append(element('strong', '', unit.name), element('small', '', unit.collection));
  caption.append(labels, icon('external'));
  link.append(picture, caption);
  link.addEventListener('click', event => {
    if (event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
    event.preventDefault();
    openUnit(unit.id);
  });
  return link;
}

const cards = new Map();

function getCard(unit, index) {
  if (!cards.has(unit.id)) cards.set(unit.id, card(unit, index));
  return cards.get(unit.id);
}
const medium = matchMedia('(min-width: 701px) and (max-width: 910px)');
let visible = [];

function updateLibrary() {
  visible = modules.filter(matches);
  const rows = medium.matches ? 9 : 8;
  const narrowed = Boolean(filters.collection || filters.query.trim() || filters.kind !== 'all');
  const listed = narrowed || filters.expanded ? visible : visible.slice(0, rows);
  $('#grid').replaceChildren(...listed.map(getCard));
  $('#count').textContent = visible.length;
  $('.empty').hidden = visible.length > 0;
  $('#more').hidden = narrowed || visible.length <= rows;
  $('#more').setAttribute('aria-expanded', String(filters.expanded));
  $('#more span').textContent = filters.expanded ? t.less : t.more + ' (' + visible.length + ')';
  $$('[data-kind]').forEach(b => b.setAttribute('aria-pressed', String(b.dataset.kind === filters.kind)));
  $$('[data-collection]').forEach(button => {
    const active = button.dataset.collection === filters.collection;
    button.setAttribute('aria-pressed', String(active));
    button.querySelector('svg').style.visibility = active ? 'visible' : 'hidden';
  });
  $('#selection').hidden = !filters.collection;
  $('#chosen span').textContent = filters.collection;
  $('#filter').classList.toggle('active', Boolean(filters.collection));
}

function toggleSearch(open) {
  $('#refine').hidden = !open;
  $('#find').setAttribute('aria-expanded', String(open));
  if (open) $('#query').focus({ preventScroll: true });
  else {
    filters.query = $('#query').value = '';
    $('#find').focus({ preventScroll: true });
    updateLibrary();
  }
}

function clearFilters(expanded = false) {
  Object.assign(filters, { kind: 'all', collection: '', expanded, query: '' });
  $('#query').value = '';
  $('#refine').hidden = true;
  $('#find').setAttribute('aria-expanded', 'false');
  updateLibrary();
}

function setupLibrary() {
  $('#browse').onclick = () => clearFilters(true);
  for (const collection of ['', ...collections]) {
    const button = element('button', '', collection || t.collections);
    button.dataset.collection = collection;
    button.append(icon('check'));
    button.addEventListener('click', () => {
      filters.collection = collection;
      updateLibrary();
      $('#filter').focus({ preventScroll: true });
    });
    $('#collections').append(button);
  }
  $$('[data-kind]').forEach(button => button.addEventListener('click', () => {
    filters.kind = button.dataset.kind;
    if (filters.kind === 'all') filters.expanded = true;
    updateLibrary();
  }));
  $('#find').onclick = () => toggleSearch($('#refine').hidden);
  $('#close-search').onclick = () => toggleSearch(false);
  $('#query').oninput = event => {
    filters.query = event.target.value;
    updateLibrary();
  };
  $('#chosen').onclick = () => {
    filters.collection = '';
    updateLibrary();
  };
  $$('[data-reset]').forEach(button => button.addEventListener('click', () => {
    clearFilters();
    $('#find').focus({ preventScroll: true });
  }));
  $('#more').onclick = () => {
    const oldLength = $('#grid').children.length;
    filters.expanded = !filters.expanded;
    updateLibrary();
    if (filters.expanded) $('#grid').children[oldLength].focus({ preventScroll: true });
    else $('#library').scrollIntoView();
  };
  medium.addEventListener('change', updateLibrary);
  updateLibrary();
}

// A preset is displayed in signal order. Split and merge are routing nodes, not modules.
const showcase = $('#showcase');
let selected;
let currentPreset;
let browsing = [];
let lastFocus;

function showChain(preset) {
  currentPreset = preset;
  $('#track').value = preset.id;
  $('#track-name').textContent = preset.name;
  const items = [];
  for (const id of preset.chain) {
    const unit = gearById.get(id);
    const active = selected.id === id;
    const node = element(active ? 'div' : 'button', 'chain-item');
    const img = new Image();
    img.alt = '';
    img.src = 'assets/gear/' + id + '.webp';
    node.append(img, element('span', '', unit.name));
    if (active) node.setAttribute('aria-current', 'true');
    else node.onclick = () => {
      if (!browsing.includes(unit)) browsing = modules;
      viewUnit(unit, preset.id);
      showcase.querySelector('[data-close]').focus({ preventScroll: true });
    };
    if (items.length) items.push(icon('arrow'));
    items.push(node);
  }
  $('#routing').replaceChildren(...items);
}

function showFace(suffix) {
  const img = $('#big-photo img');
  img.alt = selected.name + (suffix ? ' — ' + t.panel : '');
  img.src = 'assets/details/' + selected.id + suffix + '.webp';
  $$('[data-face]').forEach(button => button.setAttribute('aria-pressed', String(suffix === button.dataset.face)));
}

function presetTotal(count) {
  const plural = new Intl.PluralRules(lang).select(count);
  const label = { one: t.preset, few: t.fewPresets, many: t.manyPresets }[plural] || t.presets;
  return count + ' ' + (lang === 'de' ? label : label.toLocaleLowerCase(lang));
}

function viewUnit(unit, presetId) {
  selected = unit;
  $('#position').textContent = (browsing.indexOf(unit) + 1) + ' / ' + browsing.length;
  $('.detail-buttons').hidden = browsing.length === 1;
  $('#detail-caption').textContent = unit.collection;
  $('#detail-title').textContent = unit.name;
  const family = unit.kind === 'pedal' ? t[unit.family] : t[unit.kind];
  $('#description').textContent = family + ' · ' + presetTotal(presetMap.get(unit.id).length);
  $('#faces').hidden = unit.kind !== 'combo';
  showFace('');
  const choices = presetMap.get(unit.id);
  $('#track').replaceChildren(...choices.map(item => new Option(item.name, item.id)));
  $('#track').disabled = choices.length === 1;
  showChain(choices.find(item => item.id === presetId) || choices[0]);
  showcase.scrollTop = 0;
  if (showcase.open) writeRoute(true);
}

function writeRoute(replace) {
  const hash = '#module/' + selected.id + '/' + currentPreset.id;
  const state = { fromLibrary: Boolean(history.state?.fromLibrary || !replace) };
  history[replace ? 'replaceState' : 'pushState'](state, '', hash);
}

function openUnit(id, presetId, fromLink = false) {
  const unit = gearById.get(id);
  if (!unit) return;
  lastFocus = document.activeElement;
  browsing = visible.includes(unit) ? visible : modules;
  const wasOpen = showcase.open;
  viewUnit(unit, presetId);
  if (!wasOpen) showcase.showModal();
  if (!fromLink && !wasOpen) writeRoute(false);
}

function followRoute() {
  const [, id, preset] = location.hash.match(/^#module\/([a-z0-9-]+)(?:\/([a-z0-9-]+))?$/) || [];
  if (gearById.has(id)) openUnit(id, preset, true);
  else if (showcase.open) showcase.close();
}

function step(direction) {
  const next = (browsing.indexOf(selected) + direction + browsing.length) % browsing.length;
  viewUnit(browsing[next]);
}

function zoom(img) {
  const box = $('#lightbox');
  const picture = box.querySelector('img');
  const area = picture.parentElement;
  area.setAttribute('aria-pressed', 'false');
  picture.alt = img.alt;
  picture.src = img.src;
  area.classList.remove('full');
  picture.style.removeProperty('width');
  box.showModal();
}

function setView(view) {
  const mixer = view === 'mixer';
  const picture = $('#shot img');
  picture.src = 'images/studio-' + lang + '-' + view + '.png';
  picture.alt = 'ToneCoil · ' + (mixer ? t.mics : t.board);
  $('#studio-title').textContent = mixer ? t.mixerTitle : t.studioTitle;
  $('.section-copy').textContent = mixer ? t.mixerCopy : t.studioCopy;
  $$('[data-shot]').forEach(b => b.setAttribute('aria-pressed', String(b.dataset.shot === view)));
}

function setupPreview() {
  // Avoid downloading a full application screenshot until it approaches the viewport.
  if (!('IntersectionObserver' in window)) {
    setView('board');
    return;
  }
  const observer = new IntersectionObserver(entries => {
    if (!entries.some(entry => entry.isIntersecting)) return;
    if (!$('#shot img').hasAttribute('src')) setView('board');
    observer.disconnect();
  }, { rootMargin: '350px' });
  observer.observe($('#shot'));
}

function toggleZoom(event) {
  const area = $('#lightbox>div');
  const photo = area.querySelector('img');
  const rect = photo.getBoundingClientRect();
  const scale = Math.min(rect.width / photo.naturalWidth, rect.height / photo.naturalHeight);
  if (!Number.isFinite(scale)) return;
  const full = !area.classList.contains('full');
  area.classList.toggle('full', full);
  area.setAttribute('aria-pressed', String(full));
  if (!full) {
    photo.style.removeProperty('width');
    return;
  }
  const x = event.detail ? event.clientX - rect.x - rect.width / 2 : 0;
  const y = event.detail ? event.clientY - rect.y - rect.height / 2 : 0;
  const newScale = Math.max(1, scale * 1.75);
  photo.style.width = Math.round(photo.naturalWidth * newScale) + 'px';
  area.scrollLeft = (area.scrollWidth - area.clientWidth) / 2 + x * newScale / scale;
  area.scrollTop = (area.scrollHeight - area.clientHeight) / 2 + y * newScale / scale;
}

function setupDialogs() {
  $$('[data-download]').forEach(link => link.addEventListener('click', event => {
    if (event.ctrlKey || event.metaKey || event.shiftKey) return;
    event.preventDefault();
    $('#downloads').showModal();
  }));
  $('#credits').onclick = () => $('#about').showModal();
  $$('[data-close]').forEach(b => { b.onclick = () => b.closest('dialog').close(); });
  $$('dialog').forEach(box => box.addEventListener('click', event => {
    if (event.target !== box) return;
    const bounds = box.getBoundingClientRect();
    if (event.clientX < bounds.left || event.clientX > bounds.right ||
        event.clientY < bounds.top || event.clientY > bounds.bottom) box.close();
  }));
  $$('[data-shot]').forEach(b => { b.onclick = () => setView(b.dataset.shot); });
  $('#shot').onclick = () => {
    if (!$('#shot img').hasAttribute('src')) setView('board');
    zoom($('#shot img'));
  };
  $('#big-photo').onclick = () => zoom($('#big-photo img'));
  $('#lightbox>div').onclick = event => {
    if (event.target.tagName !== 'IMG') $('#lightbox').close();
    else toggleZoom(event);
  };
  $('#lightbox>div').onkeydown = event => {
    if (event.key === 'Enter' || event.key === ' ') {
      event.preventDefault();
      $('#lightbox img').click();
    }
  };
  $('#back').onclick = () => step(-1);
  $('#forward').onclick = () => step(1);
  $$('[data-face]').forEach(b => { b.onclick = () => showFace(b.dataset.face); });
  $('#track').onchange = event => {
    showChain(presets.find(item => item.id === event.target.value));
    writeRoute(true);
  };
  showcase.addEventListener('keydown', event => {
    if (event.target.tagName === 'SELECT' || event.altKey || event.metaKey || event.ctrlKey) return;
    if (event.key === 'ArrowLeft') step(-1);
    if (event.key === 'ArrowRight') step(1);
  });
  showcase.addEventListener('close', () => {
    if (showcase.open) return;
    if (location.hash.startsWith('#module/')) {
      if (history.state?.fromLibrary) history.back();
      else {
        history.replaceState(null, '', '#library');
        $('#library').scrollIntoView();
      }
    }
    if (lastFocus?.isConnected) lastFocus.focus({ preventScroll: true });
  });
  window.addEventListener('hashchange', followRoute);
  setupPreview();
  followRoute();
}

localize();
navigation();
setupLibrary();
setupDialogs();
