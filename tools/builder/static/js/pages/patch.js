// The Patch an image tab (pass 1: a placeholder describing the planned mode). It lists the images the builder has
// made (their build records, beside each .cue in the output folder), which is what patching will start from.

import { h, clear, icon } from '../dom.js';
import { api } from '../api.js';
import { store } from '../store.js';

export function mountPatch(view) {
  const page = h('div', { class: 'page' });
  view.append(page);
  let builds = null;

  function render() {
    clear(page,
      h('div', { class: 'page-head' },
        h('div', null, h('h2', null, 'Patch an image ', h('span', { class: 'badge planned', style: { verticalAlign: '4px' } }, 'Planned')),
          h('p', { class: 'lead' }, 'Change the mods on an image the builder already made, without building it again from your discs. ' +
            'Your image stays as it is; the patched one is saved beside it.'))),
      h('div', { class: 'steps' },
        step('Choose an image', 'One the builder made. It keeps a note beside each image of what went into it.'),
        step('See what\'s in it', 'The template, the mods and their options, and the discs it came from.'),
        step('Add or remove mods', 'Mods that change the game\'s data (text, pictures, tables) can be patched in. Mods that change ' +
          'the game\'s code need a new build; the builder says which.'),
        step('Write the new image', 'Saved beside the old one, with its own note.')),
      h('div', { class: 'section-title' }, h('h3', null, 'Images the builder made'),
        builds ? h('span', { class: 'muted small' }, 'in ', h('code', null, builds.folder || '?')) : null),
      list());
  }

  function step(title, text) { return h('div', { class: 'step' }, h('h3', null, title), h('p', null, text)); }

  function list() {
    if (!builds) return h('p', { class: 'muted' }, 'Looking...');
    if (!builds.builds.length) return h('div', { class: 'callout' }, icon('info'), h('div', null,
      'None yet. Images you build in the Build tab show up here.'));
    const items = (store.catalog && store.catalog.items) || {};
    return h('div', { class: 'table-wrap' }, h('table', { class: 'list' },
      h('thead', null, h('tr', null, h('th', null, 'Image'), h('th', null, 'Template'), h('th', null, 'Built'), h('th', null, 'Changes'), h('th', null, ''))),
      h('tbody', null, builds.builds.map(b => h('tr', null,
        h('td', null, h('div', null, b.image), b.image_ok ? null : h('div', { class: 'small muted' }, 'The image is no longer there.')),
        h('td', null, b.template_name || b.template),
        h('td', null, (b.built || '').replace('T', ' ')),
        h('td', null, (b.mods || []).length ? `${b.mods.length}` : 'none'),
        h('td', { style: { textAlign: 'right', whiteSpace: 'nowrap' } },
          h('button', { class: 'btn btn-sm', type: 'button', onclick: () => api.reveal(b.image_path) }, icon('folderOpen'), 'Show'), ' ',
          h('button', { class: 'btn btn-sm', type: 'button', disabled: true, title: 'Planned' }, icon('patch'), 'Patch')))))));
  }

  async function refresh() { try { builds = await api.builds(); } catch (e) { builds = { builds: [] }; } render(); }
  store.on('job', j => { if (j && j.status === 'done') refresh(); });
  render();
  return refresh;
}
