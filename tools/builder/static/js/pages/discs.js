// The Discs tab: the player's four discs and the translation's patch folder. Each scenario slot takes either the
// English translation's image or the original disc. A disc is checked by its identity (which game and scenario,
// product code, version, and whether it's the translation's image), not its name. Today this only identifies the
// discs; building from original discs comes later.

import { h, clear, icon, toast } from '../dom.js';
import { store } from '../store.js';
import { api, pick } from '../api.js';
import { playButtons } from './testplay.js';
import { sectionShown } from '../platform.js';
import { t } from '../wording.js';

const EXPECT = {
  S1: t('ui.common.the_us_release_mk_81383_version'),
  S2: t('ui.common.the_japanese_disc_gs_9188_version'),
  S3: t('ui.common.the_japanese_disc_gs_9203_version'),
  PD: t('ui.common.the_japanese_disc_6106979_version_1'),
};

export function mountDiscs(view) {
  const page = h('div', { class: 'page' });
  view.append(page);
  let scan = null;           // the last "find discs" result
  let made = null;           // the images the builder made (their build records)

  function render() {
    const d = store.discs;
    if (!d || !store.catalog) return clear(page, h('p', { class: 'muted' }, t('ui.discs.checking_your_discs')));
    const ready = Object.values(d.discs).filter(x => x.state === 'ok').length;
    clear(page,
      h('div', { class: 'page-head' },
        h('div', null, h('h2', null, t('ui.discs.your_discs')),
          h('p', { class: 'lead' }, t('ui.discs.the_builder_reads_the_game_from')),
          h('p', { class: 'small muted', style: { maxWidth: '70ch', margin: '6px 0 0' } },
            t('ui.discs.for_now_the_builder_only_identifies'))),
        h('div', { class: 'actions' }, h('span', { class: 'badge ' + (ready === 4 ? 'ok' : 'warn') }, t('ui.discs.ready_of_4_found', { ready })),
          h('button', { class: 'btn', type: 'button', onclick: refresh }, icon('refresh'), t('ui.discs.check_again')))),
      h('div', { class: 'grid-cards' }, ['S1', 'S2', 'S3', 'PD'].map(s => discCard(s, d.discs[s])), patchCard(d.patch)),
      h('div', { class: 'section-title' }, h('h3', null, t('ui.discs.find_discs_in_a_folder'))),
      scanBox(),
      h('div', { class: 'section-title' }, h('h3', null, t('ui.common.images_the_builder_made'))),
      madeList());
    // long paths: show their end (the file's name)
    requestAnimationFrame(() => page.querySelectorAll('.path-row .input').forEach(i => { i.scrollLeft = i.scrollWidth; }));
  }

  function madeList() {
    if (!made) return h('p', { class: 'muted' }, t('ui.common.looking'));
    const rows = made.builds.filter(b => b.image_ok);
    if (!rows.length) return h('p', { class: 'muted' }, t('ui.discs.none_yet_images_you_build_in'));
    return h('div', { class: 'table-wrap' }, h('table', { class: 'list' },
      h('thead', null, h('tr', null, h('th', null, t('ui.common.image')), h('th', null, t('ui.common.built')), sectionShown('play') ? h('th', null, t('ui.common.test_play')) : null)),
      h('tbody', null, rows.map(b => h('tr', null, h('td', null, b.image), h('td', null, (b.built || '').replace('T', ' ')),
        sectionShown('play') ? h('td', null, playButtons(b.image_path)) : null)))));
  }

  function needList(l) { return !l.length ? t('ui.discs.nothing_yet') : l.length > 4 ? l.slice(0, 3).join(', ') + (' ' + t('ui.discs.and_more_more', { more: l.length - 3 })) : l.join(', '); }

  function neededBy(slot) {
    return Object.values(store.catalog.items).filter(m => m.kind === 'template' && (m.discs || []).includes(slot)).map(m => m.name);
  }

  function discCard(slot, r) {
    const inp = h('input', { class: 'input mono', value: r.path && r.path !== '.' ? r.path : '', placeholder: t('ui.common.path_to_the_cue_bin_or'),
      'aria-label': store.catalog.slots[slot] + (' ' + t('ui.discs.disc_image')), onchange: e => setDisc(slot, e.target.value.trim()) });
    const st = r.state === 'ok' ? ['ok', t('ui.common.ready')] : r.state === 'missing' ? ['bad', r.path && r.path !== '.' ? t('ui.discs.not_found') : t('ui.discs.not_chosen')] :
      r.state === 'other-version' ? ['warn', t('ui.discs.other_version')] : ['bad', t('ui.discs.not_this_disc')];
    const wrongSlot = r.state === 'ok' && r.slot !== slot;
    const isDefault = r.default && r.path && r.default.toLowerCase() === r.path.toLowerCase();
    return h('div', { class: 'card disc-card' },
      h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon('disc')),
        h('div', null, h('h3', null, store.catalog.slots[slot]), h('div', { class: 'sub' }, t('ui.discs.either_the_original_disc'), EXPECT[slot], t('ui.discs.or_the_translation_s_english_image'))),
        h('span', { class: 'badge ' + (wrongSlot ? 'bad' : st[0]) }, wrongSlot ? t('ui.discs.another_scenario') : st[1])),
      h('div', { class: 'path-row' }, h('div', { class: 'grow', style: { flex: 1, minWidth: 0 } }, inp),
        h('button', { class: 'btn', type: 'button', onclick: async () => {
          try { const p = await pick('disc', inp.value, t('ui.discs.choose_your_slot_disc_image', { slot: store.catalog.slots[slot] })); if (p) setDisc(slot, p); }
          catch (e) { toast(e.message); }
        } }, t('ui.common.browse'))),
      r.default && !isDefault ? h('div', null, h('button', { class: 'btn btn-sm btn-ghost', type: 'button', onclick: () => setDisc(slot, '') }, icon('refresh'), t('ui.discs.use_the_project_s_copy'))) : null,
      r.product ? h('div', { class: 'ident' }, h('dl', { class: 'kv' },
        h('dt', null, t('ui.discs.what_it_is')), h('dd', null, r.game || r.title),
        h('dt', null, t('ui.discs.product_code')), h('dd', null, r.product),
        h('dt', null, t('ui.discs.version')), h('dd', null, (r.version || '').replace(/^V/i, '')),
        h('dt', null, t('ui.discs.which_form')), h('dd', null, r.translated ? t('ui.discs.the_english_translation_s_image') : r.region === 'USA' ? t('ui.discs.original_disc_us') : t('ui.discs.original_disc_japanese')),
        h('dt', null, t('ui.discs.language')), h('dd', null, r.translated ? t('ui.discs.english_translation_translation_version', { translation_version: r.translation_version }) : r.region === 'USA' ? t('ui.common.english') : t('ui.common.japanese')),
        h('dt', null, t('ui.discs.size')), h('dd', null, t('ui.discs.mib_mib_minutes_of_the_80', { mib: r.mib, minutes: Math.floor(r.minutes) })),
        r.build ? [h('dt', null, t('ui.discs.made_by')), h('dd', null, t('ui.discs.this_builder'))] : null)) : null,
      r.build && r.state === 'ok' && r.cue && sectionShown('play') ? h('div', { class: 'tp-row' }, playButtons(r.cue)) : null,
      r.state === 'ok' && !r.translated && r.region === 'Japan' ? h('div', { class: 'msg note' },
        t('ui.discs.an_original_japanese_disc_unless_the')) : null,
      r.message ? h('div', { class: 'msg ' + (r.state === 'ok' ? 'warn' : 'bad') }, r.message) :
        wrongSlot ? h('div', { class: 'msg bad' }, t('ui.discs.this_is_found_not_slot', { found: store.catalog.slots[r.slot], slot: store.catalog.slots[slot] })) : null,
      h('div', { class: 'needed' }, (t('ui.discs.needed_by') + ' '), needList(neededBy(slot))));
  }

  function patchCard(p) {
    const tp = Object.values(store.catalog.items).filter(m => m.source && m.source.type === 'translation-patcher');
    const has = new Set(p.items || []);
    const found = tp.filter(m => has.has(m.source.item)).length;
    const inp = h('input', { class: 'input mono', value: p.path && p.path !== '.' ? p.path : '', placeholder: t('ui.common.the_patcher_s_patches_folder'),
      'aria-label': t('ui.common.translation_patch_folder'), onchange: e => setPatch(e.target.value.trim()) });
    return h('div', { class: 'card disc-card' },
      h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon('folder')),
        h('div', null, h('h3', null, t('ui.common.translation_patch_folder')), h('div', { class: 'sub' }, t('ui.discs.the_sf3_translation_project_s_patches'))),
        h('span', { class: 'badge ' + (p.state === 'ok' ? 'ok' : p.state === 'missing' && !p.path ? '' : 'bad') },
          p.state === 'ok' ? t('ui.common.ready') : p.path && p.path !== '.' ? t('ui.discs.not_found') : t('ui.discs.not_chosen'))),
      h('div', { class: 'path-row' }, h('div', { style: { flex: 1, minWidth: 0 } }, inp),
        h('button', { class: 'btn', type: 'button', onclick: async () => {
          try { const x = await pick('folder', inp.value, t('ui.common.choose_the_translation_s_patches_folder')); if (x) setPatch(x); }
          catch (e) { toast(e.message); }
        } }, t('ui.common.browse'))),
      p.state === 'ok' ? h('div', { class: 'ident' }, h('dl', { class: 'kv' },
        h('dt', null, t('ui.discs.patch_items')), h('dd', null, String(p.items.length)),
        h('dt', null, t('ui.discs.used')), h('dd', null, t('ui.discs.the_english_text_and_the_engine')))) :
        h('div', { class: 'msg ' + (p.path ? 'bad' : '') }, p.message),
      h('div', { class: 'msg note' }, t('ui.discs.your_own_download_the_builder_never')),
      h('p', { class: 'small muted' }, t('ui.discs.the_patcher_program_itself_isn_t')));
  }

  function scanBox() {
    const start = store.settings.scan_dir || folderOf(store.discs.discs.S3 && store.discs.discs.S3.path) || '';
    const inp = h('input', { class: 'input mono', value: start, placeholder: t('ui.discs.a_folder_with_your_disc_images'), 'aria-label': t('ui.discs.folder_to_look_in') });
    const go = async () => {
      const folder = inp.value.trim();
      if (!folder) return toast(t('ui.discs.choose_a_folder_first'));
      scan = { busy: true, folder };
      render();
      try { scan = await api.scan(folder); store.saveSettings({ scan_dir: folder }); }
      catch (e) { scan = { error: e.message, images: [] }; }
      render();
    };
    inp.addEventListener('keydown', e => { if (e.key === 'Enter') go(); });
    return h('div', { class: 'scan-box' },
      h('p', { class: 'muted', style: { margin: 0 } }, t('ui.discs.the_builder_looks_through_a_folder')),
      h('div', { class: 'row' }, h('div', { class: 'grow' }, inp),
        h('button', { class: 'btn', type: 'button', onclick: async () => { try { const p = await pick('folder', inp.value); if (p) inp.value = p; } catch (e) { toast(e.message); } } }, t('ui.common.browse')),
        h('button', { class: 'btn btn-primary', type: 'button', onclick: go }, icon('search'), t('ui.discs.find_discs'))),
      scan ? scanResults() : null);
  }

  function scanResults() {
    if (scan.busy) return h('p', { class: 'muted' }, h('span', { class: 'spinner' }), (' ' + t('ui.common.looking')));
    if (scan.error) return h('p', { class: 'msg bad' }, scan.error);
    const imgs = scan.images.filter(i => i.slot || i.state !== 'unknown');
    const others = scan.images.length - imgs.length;
    if (!imgs.length) return h('p', { class: 'muted' }, t('ui.discs.no_shining_force_iii_disc_images'));
    const cur = store.discs.discs;
    return h('div', null, h('div', { class: 'table-wrap' }, h('table', { class: 'list' },
      h('thead', null, h('tr', null, h('th', null, t('ui.discs.what_it_is')), h('th', null, t('ui.common.file')), h('th', null, ''))),
      h('tbody', null, imgs.map(i => {
        const inUse = i.slot && cur[i.slot] && cur[i.slot].path && cur[i.slot].path.toLowerCase() === i.path.toLowerCase();
        return h('tr', null,
          h('td', null, h('div', null, i.state === 'ok' ? icon('checkCircle') : icon('alert'), ' ', i.summary),
            i.state !== 'ok' && i.message ? h('div', { class: 'small muted' }, i.message) : null),
          h('td', null, h('code', null, i.path.slice(scan.folder.length).replace(/^[\\/]/, ''))),
          h('td', { style: { whiteSpace: 'nowrap', textAlign: 'right' } }, i.slot && i.state === 'ok' ? (inUse ? h('span', { class: 'badge ok' }, t('ui.discs.in_use')) :
            h('button', { class: 'btn btn-sm', type: 'button', onclick: () => setDisc(i.slot, i.path) }, t('ui.discs.use_for_slot', { slot: store.catalog.slots[i.slot] }))) : null));
      })))),
      others ? h('p', { class: 'small muted', style: { marginTop: '8px' } }, t(others === 1 ? 'ui.discs.others_other_saturn_images_there_not_one' : 'ui.discs.others_other_saturn_images_there_not', { others })) : null,
      scan.truncated ? h('p', { class: 'small muted' }, t('ui.discs.stopped_after_400_files_choose_a')) : null);
  }

  async function setDisc(slot, path) {
    const r = await store.setDisc(slot, path);
    toast(r.state === 'ok' ? `${store.catalog.slots[slot]}: ${r.summary}` : `${store.catalog.slots[slot]}: ${r.message || r.summary}`);
  }

  async function setPatch(path) { await store.setPatch(path); }

  async function refresh() { await store.refreshDiscs(); store.refreshPlan(true); }

  store.on('discs', render);
  store.on('job', j => { if (j && j.status === 'done') loadMade(); });
  async function loadMade() { try { made = await api.builds(); } catch (e) { made = { builds: [] }; } render(); }
  loadMade();
  render();
}

function folderOf(p) { return p ? p.replace(/[\\/][^\\/]*$/, '') : ''; }
