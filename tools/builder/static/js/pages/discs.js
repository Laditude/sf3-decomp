// The Discs tab: the player's four discs and the translation's patch folder. Each scenario slot takes either the
// English translation's image or the original disc. A disc is checked by its identity (which game and scenario,
// product code, version, and whether it's the translation's image), not its name. Today this only identifies the
// discs; building from original discs comes later.

import { h, clear, icon, toast } from '../dom.js';
import { store } from '../store.js';
import { api, pick } from '../api.js';
import { playButtons } from './testplay.js';

const EXPECT = {
  S1: 'the US release, MK-81383 version 1.001',
  S2: 'the Japanese disc, GS-9188 version 2.000',
  S3: 'the Japanese disc, GS-9203 version 1.001',
  PD: 'the Japanese disc, 6106979 version 1.000',
};

export function mountDiscs(view) {
  const page = h('div', { class: 'page' });
  view.append(page);
  let scan = null;           // the last "find discs" result
  let made = null;           // the images the builder made (their build records)

  function render() {
    const d = store.discs;
    if (!d || !store.catalog) return clear(page, h('p', { class: 'muted' }, 'Checking your discs...'));
    const ready = Object.values(d.discs).filter(x => x.state === 'ok').length;
    clear(page,
      h('div', { class: 'page-head' },
        h('div', null, h('h2', null, 'Your discs'),
          h('p', { class: 'lead' }, 'The builder reads the game from your own discs: nothing from Sega comes with it. Each slot takes either ' +
            'the English translation\'s image of that disc or the original disc (Scenario 1: the original US disc). Point it at a disc ' +
            'image (.cue, .bin or .iso); it is checked by what it is, not its file name.'),
          h('p', { class: 'small muted', style: { maxWidth: '70ch', margin: '6px 0 0' } },
            'For now the builder only identifies the discs. Building from the original Japanese discs comes later; it will take the English ' +
            'text (and the engine changes it needs) from the translation\'s patch folder when it is linked.')),
        h('div', { class: 'actions' }, h('span', { class: 'badge ' + (ready === 4 ? 'ok' : 'warn') }, `${ready} of 4 found`),
          h('button', { class: 'btn', type: 'button', onclick: refresh }, icon('refresh'), 'Check again'))),
      h('div', { class: 'grid-cards' }, ['S1', 'S2', 'S3', 'PD'].map(s => discCard(s, d.discs[s])), patchCard(d.patch)),
      h('div', { class: 'section-title' }, h('h3', null, 'Find discs in a folder')),
      scanBox(),
      h('div', { class: 'section-title' }, h('h3', null, 'Images the builder made')),
      madeList());
    // long paths: show their end (the file's name)
    requestAnimationFrame(() => page.querySelectorAll('.path-row .input').forEach(i => { i.scrollLeft = i.scrollWidth; }));
  }

  function madeList() {
    if (!made) return h('p', { class: 'muted' }, 'Looking...');
    const rows = made.builds.filter(b => b.image_ok);
    if (!rows.length) return h('p', { class: 'muted' }, 'None yet. Images you build in the Build tab show up here, with Play and Jump to a battle or scene.');
    return h('div', { class: 'table-wrap' }, h('table', { class: 'list' },
      h('thead', null, h('tr', null, h('th', null, 'Image'), h('th', null, 'Built'), h('th', null, 'Test-play'))),
      h('tbody', null, rows.map(b => h('tr', null, h('td', null, b.image), h('td', null, (b.built || '').replace('T', ' ')),
        h('td', null, playButtons(b.image_path)))))));
  }

  function needList(l) { return !l.length ? 'nothing yet' : l.length > 4 ? l.slice(0, 3).join(', ') + ` and ${l.length - 3} more` : l.join(', '); }

  function neededBy(slot) {
    return Object.values(store.catalog.items).filter(m => m.kind === 'template' && (m.discs || []).includes(slot)).map(m => m.name);
  }

  function discCard(slot, r) {
    const inp = h('input', { class: 'input mono', value: r.path && r.path !== '.' ? r.path : '', placeholder: 'Path to the .cue, .bin or .iso',
      'aria-label': store.catalog.slots[slot] + ' disc image', onchange: e => setDisc(slot, e.target.value.trim()) });
    const st = r.state === 'ok' ? ['ok', 'Ready'] : r.state === 'missing' ? ['bad', r.path && r.path !== '.' ? 'Not found' : 'Not chosen'] :
      r.state === 'other-version' ? ['warn', 'Other version'] : ['bad', 'Not this disc'];
    const wrongSlot = r.state === 'ok' && r.slot !== slot;
    const isDefault = r.default && r.path && r.default.toLowerCase() === r.path.toLowerCase();
    return h('div', { class: 'card disc-card' },
      h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon('disc')),
        h('div', null, h('h3', null, store.catalog.slots[slot]), h('div', { class: 'sub' }, 'Either the original disc (', EXPECT[slot], ') or the translation\'s English image of it')),
        h('span', { class: 'badge ' + (wrongSlot ? 'bad' : st[0]) }, wrongSlot ? 'Another scenario' : st[1])),
      h('div', { class: 'path-row' }, h('div', { class: 'grow', style: { flex: 1, minWidth: 0 } }, inp),
        h('button', { class: 'btn', type: 'button', onclick: async () => {
          try { const p = await pick('disc', inp.value, `Choose your ${store.catalog.slots[slot]} disc image`); if (p) setDisc(slot, p); }
          catch (e) { toast(e.message); }
        } }, 'Browse')),
      r.default && !isDefault ? h('div', null, h('button', { class: 'btn btn-sm btn-ghost', type: 'button', onclick: () => setDisc(slot, '') }, icon('refresh'), 'Use the project\'s copy')) : null,
      r.product ? h('div', { class: 'ident' }, h('dl', { class: 'kv' },
        h('dt', null, 'What it is'), h('dd', null, r.game || r.title),
        h('dt', null, 'Product code'), h('dd', null, r.product),
        h('dt', null, 'Version'), h('dd', null, (r.version || '').replace(/^V/i, '')),
        h('dt', null, 'Which form'), h('dd', null, r.translated ? 'The English translation\'s image' : r.region === 'USA' ? 'Original disc (US)' : 'Original disc (Japanese)'),
        h('dt', null, 'Language'), h('dd', null, r.translated ? `English (translation ${r.translation_version})` : r.region === 'USA' ? 'English' : 'Japanese'),
        h('dt', null, 'Size'), h('dd', null, `${r.mib} MiB (${Math.floor(r.minutes)} of the 80 minutes a disc holds)`),
        r.build ? [h('dt', null, 'Made by'), h('dd', null, 'this builder')] : null)) : null,
      r.build && r.state === 'ok' && r.cue ? h('div', { class: 'tp-row' }, playButtons(r.cue)) : null,
      r.state === 'ok' && !r.translated && r.region === 'Japan' ? h('div', { class: 'msg note' },
        'An original Japanese disc: unless the English translation is linked (below), it builds in Japanese. Identified only for now.') : null,
      r.message ? h('div', { class: 'msg ' + (r.state === 'ok' ? 'warn' : 'bad') }, r.message) :
        wrongSlot ? h('div', { class: 'msg bad' }, `This is ${store.catalog.slots[r.slot]}, not ${store.catalog.slots[slot]}.`) : null,
      h('div', { class: 'needed' }, 'Needed by: ', needList(neededBy(slot))));
  }

  function patchCard(p) {
    const tp = Object.values(store.catalog.items).filter(m => m.source && m.source.type === 'translation-patcher');
    const has = new Set(p.items || []);
    const found = tp.filter(m => has.has(m.source.item)).length;
    const inp = h('input', { class: 'input mono', value: p.path && p.path !== '.' ? p.path : '', placeholder: 'The patcher\'s Patches folder',
      'aria-label': 'Translation patch folder', onchange: e => setPatch(e.target.value.trim()) });
    return h('div', { class: 'card disc-card' },
      h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon('folder')),
        h('div', null, h('h3', null, 'Translation patch folder'), h('div', { class: 'sub' }, 'The SF3 Translation Project\'s "Patches" folder. Linking it gives the build the English text and the engine changes the text needs; nothing else from the patcher is used.')),
        h('span', { class: 'badge ' + (p.state === 'ok' ? 'ok' : p.state === 'missing' && !p.path ? '' : 'bad') },
          p.state === 'ok' ? 'Ready' : p.path && p.path !== '.' ? 'Not found' : 'Not chosen')),
      h('div', { class: 'path-row' }, h('div', { style: { flex: 1, minWidth: 0 } }, inp),
        h('button', { class: 'btn', type: 'button', onclick: async () => {
          try { const x = await pick('folder', inp.value, 'Choose the translation\'s Patches folder'); if (x) setPatch(x); }
          catch (e) { toast(e.message); }
        } }, 'Browse')),
      p.state === 'ok' ? h('div', { class: 'ident' }, h('dl', { class: 'kv' },
        h('dt', null, 'Patch items'), h('dd', null, String(p.items.length)),
        h('dt', null, 'Used'), h('dd', null, 'the English text and the engine changes it needs only'))) :
        h('div', { class: 'msg ' + (p.path ? 'bad' : '') }, p.message),
      h('div', { class: 'msg note' }, 'Your own download: the builder never supplies the translation\'s text or art. The English translation items (Text and art) need it. Get it from the SF3 Translation Project\'s own download page.'),
      h('p', { class: 'small muted' }, 'The patcher program itself isn\'t needed: the builder reads the folders.'));
  }

  function scanBox() {
    const start = store.settings.scan_dir || folderOf(store.discs.discs.S3 && store.discs.discs.S3.path) || '';
    const inp = h('input', { class: 'input mono', value: start, placeholder: 'A folder with your disc images', 'aria-label': 'Folder to look in' });
    const go = async () => {
      const folder = inp.value.trim();
      if (!folder) return toast('Choose a folder first.');
      scan = { busy: true, folder };
      render();
      try { scan = await api.scan(folder); store.saveSettings({ scan_dir: folder }); }
      catch (e) { scan = { error: e.message, images: [] }; }
      render();
    };
    inp.addEventListener('keydown', e => { if (e.key === 'Enter') go(); });
    return h('div', { class: 'scan-box' },
      h('p', { class: 'muted', style: { margin: 0 } }, 'The builder looks through a folder (and the folders in it) and tells you which images are which.'),
      h('div', { class: 'row' }, h('div', { class: 'grow' }, inp),
        h('button', { class: 'btn', type: 'button', onclick: async () => { try { const p = await pick('folder', inp.value); if (p) inp.value = p; } catch (e) { toast(e.message); } } }, 'Browse'),
        h('button', { class: 'btn btn-primary', type: 'button', onclick: go }, icon('search'), 'Find discs')),
      scan ? scanResults() : null);
  }

  function scanResults() {
    if (scan.busy) return h('p', { class: 'muted' }, h('span', { class: 'spinner' }), ' Looking...');
    if (scan.error) return h('p', { class: 'msg bad' }, scan.error);
    const imgs = scan.images.filter(i => i.slot || i.state !== 'unknown');
    const others = scan.images.length - imgs.length;
    if (!imgs.length) return h('p', { class: 'muted' }, 'No Shining Force III disc images found there.');
    const cur = store.discs.discs;
    return h('div', null, h('div', { class: 'table-wrap' }, h('table', { class: 'list' },
      h('thead', null, h('tr', null, h('th', null, 'What it is'), h('th', null, 'File'), h('th', null, ''))),
      h('tbody', null, imgs.map(i => {
        const inUse = i.slot && cur[i.slot] && cur[i.slot].path && cur[i.slot].path.toLowerCase() === i.path.toLowerCase();
        return h('tr', null,
          h('td', null, h('div', null, i.state === 'ok' ? icon('checkCircle') : icon('alert'), ' ', i.summary),
            i.state !== 'ok' && i.message ? h('div', { class: 'small muted' }, i.message) : null),
          h('td', null, h('code', null, i.path.slice(scan.folder.length).replace(/^[\\/]/, ''))),
          h('td', { style: { whiteSpace: 'nowrap', textAlign: 'right' } }, i.slot && i.state === 'ok' ? (inUse ? h('span', { class: 'badge ok' }, 'In use') :
            h('button', { class: 'btn btn-sm', type: 'button', onclick: () => setDisc(i.slot, i.path) }, `Use for ${store.catalog.slots[i.slot]}`)) : null));
      })))),
      others ? h('p', { class: 'small muted', style: { marginTop: '8px' } }, `${others} other Saturn image${others === 1 ? '' : 's'} there (not Shining Force III).`) : null,
      scan.truncated ? h('p', { class: 'small muted' }, 'Stopped after 400 files: choose a smaller folder to see the rest.') : null);
  }

  async function setDisc(slot, path) {
    const discs = Object.assign({}, store.settings.discs || {}, { [slot]: path });
    await store.saveSettings({ discs });
    await refresh();
    const r = store.discs.discs[slot];
    toast(r.state === 'ok' ? `${store.catalog.slots[slot]}: ${r.summary}` : `${store.catalog.slots[slot]}: ${r.message || r.summary}`);
  }

  async function setPatch(path) {
    await store.saveSettings({ patch_folder: path });
    await refresh();
  }

  async function refresh() { await store.refreshDiscs(); store.refreshPlan(true); }

  store.on('discs', render);
  store.on('job', j => { if (j && j.status === 'done') loadMade(); });
  async function loadMade() { try { made = await api.builds(); } catch (e) { made = { builds: [] }; } render(); }
  loadMade();
  render();
}

function folderOf(p) { return p ? p.replace(/[\\/][^\\/]*$/, '') : ''; }
