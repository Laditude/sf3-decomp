// The Randomizer tab (pass 1: a placeholder). The randomizer today makes a randomized copy of an original disc; its
// character importer is a window of its own. The form shows the planned shape and is not active yet.

import { h, clear, icon, toast } from '../dom.js';
import { store } from '../store.js';
import { api } from '../api.js';
import { go } from '../router.js';
import { t } from '../wording.js';

export function mountRandomizer(view) {
  const page = h('div', { class: 'page' });
  view.append(page);

  function render() {
    const discs = (store.discs && store.discs.discs) || {};
    const ready = ['S1', 'S2', 'S3', 'PD'].filter(s => discs[s] && discs[s].state === 'ok');
    clear(page,
      h('div', { class: 'page-head' },
        h('div', null, h('h2', null, t('ui.randomizer.randomizer')),
          h('p', { class: 'lead' }, t('ui.randomizer.shuffle_the_cast_each_character_s')))),
      h('div', { class: 'grid-cards' },
        h('div', { class: 'card' },
          h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon('user')), h('h3', null, t('ui.randomizer.character_importer'))),
          h('p', null, t('ui.randomizer.bring_in_characters_from_outside_the')),
          h('div', { class: 'card-foot' }, h('button', { class: 'btn btn-primary', type: 'button', onclick: async () => {
            try { const r = await api.launch('importer'); toast(r.message); } catch (e) { toast(e.message); }
          } }, icon('external'), t('ui.randomizer.open_the_importer')), h('span', { class: 'small muted' }, t('ui.randomizer.opens_in_its_own_window')))),
        h('div', { class: 'card' },
          h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon('layers')), h('h3', null, t('ui.randomizer.in_builder_images')),
            h('span', { class: 'badge planned' }, t('ui.common.planned'))),
          h('p', null, t('ui.randomizer.the_randomizer_as_a_mod_of')),
          h('div', { class: 'card-foot' }, h('button', { class: 'btn', type: 'button', onclick: () => {
            go('build'); store.select({ type: 'item', id: 'character-randomizer' });
          } }, t('ui.randomizer.show_it_in_build'))))),
      h('div', { class: 'section-title' }, h('h3', null, t('ui.randomizer.make_a_randomized_disc')), h('span', { class: 'badge planned' }, t('ui.randomizer.planned_here'))),
      h('div', { class: 'card', style: { maxWidth: '720px' } },
        h('div', { class: 'callout info' }, icon('info'), h('div', null,
          t('ui.randomizer.this_form_is_the_planned_shape'))),
        h('fieldset', { disabled: true, style: { border: 0, padding: 0, margin: 0, display: 'grid', gap: '0' } },
          h('div', { class: 'field' }, h('label', null, t('ui.common.disc')),
            h('select', { class: 'input' }, ready.length ? ready.map(s => h('option', null, `${store.catalog.slots[s]}: ${discs[s].summary}`))
              : h('option', null, t('ui.randomizer.no_disc_found_yet_discs_tab')))),
          h('div', { class: 'field' }, h('span', { class: 'field-label' }, t('ui.randomizer.who_can_replace_whom')),
            h('div', { style: { display: 'grid', gap: '6px' } },
              [[t('ui.randomizer.anyone'), true], [t('ui.randomizer.someone_of_a_similar_class'), false], [t('ui.randomizer.someone_from_the_same_scenario'), false]].map(([t, c]) =>
                h('label', { class: 'check' }, h('input', { type: 'radio', name: 'rmode', checked: c }), t)))),
          h('div', { class: 'field' }, h('label', null, t('ui.randomizer.seed')), h('input', { class: 'input', type: 'number', placeholder: t('ui.randomizer.random'), style: { maxWidth: '180px' } }),
            h('span', { class: 'help' }, t('ui.randomizer.the_same_seed_and_choices_give'))),
          h('div', { class: 'field' }, h('span', { class: 'field-label' }, t('ui.randomizer.also_shuffle')),
            h('div', { class: 'row', style: { gap: '18px' } },
              h('label', { class: 'check' }, h('input', { type: 'checkbox', checked: true }), t('ui.common.items')),
              h('label', { class: 'check' }, h('input', { type: 'checkbox', checked: true }), t('ui.randomizer.enemies')))),
          h('div', null, h('button', { class: 'btn btn-primary', type: 'button' }, icon('shuffle'), t('ui.randomizer.make_the_randomized_disc'))))));
  }

  store.on('discs', render);
  render();
}
