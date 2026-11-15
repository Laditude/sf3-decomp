// The Patch an image tab (pass 1: a placeholder describing the planned mode). It lists the images the builder has
// made (their build records, beside each .cue in the output folder), which is what patching will start from.

import { h, clear, icon } from '../dom.js';
import { api } from '../api.js';
import { store } from '../store.js';
import { t } from '../wording.js';

export function mountPatch(view) {
  const page = h('div', { class: 'page' });
  view.append(page);
  let builds = null;

  function render() {
    clear(page,
      h('div', { class: 'page-head' },
        h('div', null, h('h2', null, (t('ui.patch.patch_an_image') + ' '), h('span', { class: 'badge planned', style: { verticalAlign: '4px' } }, t('ui.common.planned'))),
          h('p', { class: 'lead' }, t('ui.patch.change_the_mods_on_an_image')))),
      h('div', { class: 'steps' },
        step(t('ui.patch.choose_an_image'), t('ui.patch.one_the_builder_made_it_keeps')),
        step(t('ui.patch.see_what_s_in_it'), t('ui.patch.the_template_the_mods_and_their')),
        step(t('ui.patch.add_or_remove_mods'), t('ui.patch.mods_that_change_the_game_s')),
        step(t('ui.patch.write_the_new_image'), t('ui.patch.saved_beside_the_old_one_with'))),
      h('div', { class: 'section-title' }, h('h3', null, t('ui.common.images_the_builder_made')),
        builds ? h('span', { class: 'muted small' }, (t('ui.patch.in') + ' '), h('code', null, builds.folder || '?')) : null),
      list());
  }

  function step(title, text) { return h('div', { class: 'step' }, h('h3', null, title), h('p', null, text)); }

  function list() {
    if (!builds) return h('p', { class: 'muted' }, t('ui.common.looking'));
    if (!builds.builds.length) return h('div', { class: 'callout' }, icon('info'), h('div', null,
      t('ui.patch.none_yet_images_you_build_in')));
    const items = (store.catalog && store.catalog.items) || {};
    return h('div', { class: 'table-wrap' }, h('table', { class: 'list' },
      h('thead', null, h('tr', null, h('th', null, t('ui.common.image')), h('th', null, t('ui.common.template')), h('th', null, t('ui.common.built')), h('th', null, t('ui.patch.changes')), h('th', null, ''))),
      h('tbody', null, builds.builds.map(b => h('tr', null,
        h('td', null, h('div', null, b.image), b.image_ok ? null : h('div', { class: 'small muted' }, t('ui.patch.the_image_is_no_longer_there'))),
        h('td', null, b.template_name || b.template),
        h('td', null, (b.built || '').replace('T', ' ')),
        h('td', null, (b.mods || []).length ? `${b.mods.length}` : t('ui.common.none')),
        h('td', { style: { textAlign: 'right', whiteSpace: 'nowrap' } },
          h('button', { class: 'btn btn-sm', type: 'button', onclick: () => api.reveal(b.image_path) }, icon('folderOpen'), t('ui.common.show')), ' ',
          h('button', { class: 'btn btn-sm', type: 'button', disabled: true, title: t('ui.common.planned') }, icon('patch'), t('ui.patch.patch'))))))));
  }

  async function refresh() { try { builds = await api.builds(); } catch (e) { builds = { builds: [] }; } render(); }
  store.on('job', j => { if (j && j.status === 'done') refresh(); });
  render();
  return refresh;
}
