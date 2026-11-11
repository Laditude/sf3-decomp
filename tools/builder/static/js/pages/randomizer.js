// The Randomizer tab (pass 1: a placeholder). The randomizer today makes a randomized copy of an original disc; its
// character importer is a window of its own. The form shows the planned shape and is not active yet.

import { h, clear, icon, toast } from '../dom.js';
import { store } from '../store.js';
import { api } from '../api.js';
import { go } from '../router.js';

export function mountRandomizer(view) {
  const page = h('div', { class: 'page' });
  view.append(page);

  function render() {
    const discs = (store.discs && store.discs.discs) || {};
    const ready = ['S1', 'S2', 'S3', 'PD'].filter(s => discs[s] && discs[s].state === 'ok');
    clear(page,
      h('div', { class: 'page-head' },
        h('div', null, h('h2', null, 'Randomizer'),
          h('p', { class: 'lead' }, 'Shuffle the cast: each character\'s place in the story goes to someone drawn from pools you choose, and ' +
            'items and enemies can be shuffled too. Newcomers play the replaced character\'s part everywhere, with their own name, ' +
            'sprites and combat models.'))),
      h('div', { class: 'grid-cards' },
        h('div', { class: 'card' },
          h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon('user')), h('h3', null, 'Character importer')),
          h('p', null, 'Bring in characters from outside the disc (Shining the Holy Ark, Shining Force 1 and 2, your own) as character ' +
            'packs: point it at their portraits, sprites and models, and it checks every file.'),
          h('div', { class: 'card-foot' }, h('button', { class: 'btn btn-primary', type: 'button', onclick: async () => {
            try { const r = await api.launch('importer'); toast(r.message); } catch (e) { toast(e.message); }
          } }, icon('external'), 'Open the importer'), h('span', { class: 'small muted' }, 'Opens in its own window.'))),
        h('div', { class: 'card' },
          h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon('layers')), h('h3', null, 'In builder images'),
            h('span', { class: 'badge planned' }, 'Planned')),
          h('p', null, 'The randomizer as a mod of a builder image, with its settings beside the other mods.'),
          h('div', { class: 'card-foot' }, h('button', { class: 'btn', type: 'button', onclick: () => {
            go('build'); store.select({ type: 'item', id: 'character-randomizer' });
          } }, 'Show it in Build')))),
      h('div', { class: 'section-title' }, h('h3', null, 'Make a randomized disc'), h('span', { class: 'badge planned' }, 'Planned here')),
      h('div', { class: 'card', style: { maxWidth: '720px' } },
        h('div', { class: 'callout info' }, icon('info'), h('div', null,
          'This form is the planned shape. Until it works here, the project\'s randomize tool makes randomized discs (docs/RANDOMIZER.md).')),
        h('fieldset', { disabled: true, style: { border: 0, padding: 0, margin: 0, display: 'grid', gap: '0' } },
          h('div', { class: 'field' }, h('label', null, 'Disc'),
            h('select', { class: 'input' }, ready.length ? ready.map(s => h('option', null, `${store.catalog.slots[s]}: ${discs[s].summary}`))
              : h('option', null, 'No disc found yet (Discs tab)'))),
          h('div', { class: 'field' }, h('span', { class: 'field-label' }, 'Who can replace whom'),
            h('div', { style: { display: 'grid', gap: '6px' } },
              [['Anyone', true], ['Someone of a similar class', false], ['Someone from the same scenario', false]].map(([t, c]) =>
                h('label', { class: 'check' }, h('input', { type: 'radio', name: 'rmode', checked: c }), t)))),
          h('div', { class: 'field' }, h('label', null, 'Seed'), h('input', { class: 'input', type: 'number', placeholder: 'Random', style: { maxWidth: '180px' } }),
            h('span', { class: 'help' }, 'The same seed and choices give the same disc.')),
          h('div', { class: 'field' }, h('span', { class: 'field-label' }, 'Also shuffle'),
            h('div', { class: 'row', style: { gap: '18px' } },
              h('label', { class: 'check' }, h('input', { type: 'checkbox', checked: true }), 'Items'),
              h('label', { class: 'check' }, h('input', { type: 'checkbox', checked: true }), 'Enemies'))),
          h('div', null, h('button', { class: 'btn btn-primary', type: 'button' }, icon('shuffle'), 'Make the randomized disc')))));
  }

  store.on('discs', render);
  render();
}
