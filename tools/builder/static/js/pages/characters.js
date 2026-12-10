// The Characters tab (10 Dec 2026, notes row 6: "Rename Characters isn't an actual mod, it should be an optional tab"). It edits the
// names the Rename characters setting always held ({character id: name}, item rename-characters, setting names), so the names are saved
// with the choice, checked by the plan and written into the build as before. The item is no longer a row of the Mods tree: the plan
// switches it on by itself as soon as a name is set (catalog.plan, RENAME_ITEM).

import { h, clear, icon } from '../dom.js';
import { store } from '../store.js';
import { renderNames } from '../build/names.js';
import { t } from '../wording.js';

const ITEM = 'rename-characters';

export function mountCharacters(view) {
  const page = h('div', { class: 'page' });
  view.append(page);
  let drawn = '';

  // drawn again when the choice's template changes (the scenarios it holds are the characters the list shows)
  async function render() {
    const m = store.item(ITEM), s = m && (m.settings || []).find(x => x.type === 'names');
    if (!m || !s) { clear(page, h('div', { class: 'callout bad' }, icon('alert'), h('div', null, t('ui.rename.unavailable')))); return; }
    if (drawn === store.template) return;
    drawn = store.template;
    const body = h('div', { class: 'names-body' }, h('p', null, t('ui.rename.loading')));
    clear(page, h('div', { class: 'page-head' }, h('div', null, h('h2', null, t('ui.characters.title')), h('p', { class: 'lead' }, t('ui.characters.lead')))), body);
    await renderNames(body, m, s, true);
  }
  store.on('catalog', () => { drawn = ''; });
  return render;
}
