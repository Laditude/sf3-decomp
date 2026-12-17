// A mod's Options (its `settings` in the manifest): the form the Mods page's details panel and any other view shows.

import { h, icon } from '../dom.js';
import { store } from '../store.js';
import { pick } from '../api.js';
import { t, pcOver } from '../wording.js';
import { namesControl } from './names.js';

export function settingsForm(m) {
  const vals = store.modSettings[m.id] || {};
  const v = s => (s.id in vals ? vals[s.id] : s.default);
  const set = (s, x) => store.setSetting(m.id, s.id, x);
  // (17 Dec 2026, PC Native) an Option's help: on a PC card the PC's own text when it has one (launcher.over.item.<id>.setting.<id>.help)
  const help = s => { const o = pcOver(`item.${m.id}.setting.${s.id}.help`); return o !== undefined ? o : s.help; };
  const fields = m.settings.map(s => {
    const id = `set-${m.id}-${s.id}`;
    let control;
    if (s.type === 'bool') {
      control = h('label', { class: 'switch' }, h('input', { id, type: 'checkbox', checked: !!v(s), onchange: e => set(s, e.target.checked) }),
        h('span', { class: 'track' }), s.label);
      return h('div', { class: 'field' }, control, help(s) ? h('span', { class: 'help' }, help(s)) : null);
    }
    if (s.type === 'choice') {
      // (10 Dec 2026, notes row 8) every choice is a drop-down of the choices' own labels, whatever their number
      control = h('select', { id, class: 'input', onchange: e => set(s, e.target.value) },
        s.choices.map(c => h('option', { value: c.value, selected: v(s) === c.value, disabled: store.choiceAway(c) ? true : undefined }, c.label || String(c.value))));
      const away = s.choices.filter(c => store.choiceAway(c));        // (10 Dec 2026, jf1) a choice that needs a disc: greyed out, and the page says why
      if (away.length) return h('div', { class: 'field' }, h('label', { for: id }, s.label), control, help(s) ? h('span', { class: 'help' }, help(s)) : null,
        away.map(c => h('span', { class: 'help warn' }, t('ui.options.choice_needs_linked', { choice: c.label || String(c.value), link: t('ui.options.link_jp_original') }))));
    } else if (s.type === 'int' || s.type === 'seed') {
      const rg = ((store.plan && store.plan.setting_ranges || {})[m.id] || {})[s.id] || {};   // the template's narrower range
      const lo = rg.min !== undefined ? Math.max(rg.min, s.min ?? rg.min) : s.min, hi = rg.max !== undefined ? Math.min(rg.max, s.max ?? rg.max) : s.max;
      const inp = h('input', { id, class: 'input', type: 'number', value: v(s) ?? '', min: lo, max: hi, style: { maxWidth: '180px' },
        onchange: e => set(s, e.target.value === '' ? null : Number(e.target.value)) });
      control = s.type === 'seed' ? h('div', { class: 'row' }, inp, h('button', { class: 'btn', type: 'button', onclick: () => {
        const x = 1 + Math.floor(Math.random() * Math.min(s.max || 2147483647, 2147483646)); inp.value = x; set(s, x);
      } }, icon('shuffle'), t('ui.options.new_seed'))) : inp;
    } else if (s.type === 'names') {
      control = namesControl(m, s);
    } else if (s.type === 'folder') {
      const inp = h('input', { id, class: 'input mono', value: v(s) || '', onchange: e => set(s, e.target.value) });
      control = h('div', { class: 'row' }, h('div', { class: 'grow' }, inp), h('button', { class: 'btn', type: 'button', onclick: async () => {
        const p = await pick('folder', inp.value); if (p) { inp.value = p; set(s, p); }
      } }, t('ui.common.browse')));
    } else {
      control = h('input', { id, class: 'input', value: v(s) || '', onchange: e => set(s, e.target.value) });
    }
    return h('div', { class: 'field' }, h('label', { for: id }, s.label), control, help(s) ? h('span', { class: 'help' }, help(s)) : null);
  });
  return h('div', { class: 'settings-box' + (m.status === 'planned' ? ' disabled' : '') },
    m.status === 'planned' ? h('div', { class: 'callout planned' }, icon('info'), h('div', null, t('ui.options.these_options_are_kept_with_your'))) : null,
    fields);
}
