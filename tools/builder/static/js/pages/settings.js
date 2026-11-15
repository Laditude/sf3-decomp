// The Settings tab: the emulator Play and "Jump to a battle or scene" start. Set once; saved with the builder's other
// settings. The builder ships no emulator, BIOS or core: you supply them.

import { h, clear, icon, toast } from '../dom.js';
import { api, pick } from '../api.js';
import { store } from '../store.js';
import { t } from '../wording.js';

export function mountSettings(view) {
  const page = h('div', { class: 'page' });
  view.append(page);
  let info = null, em = { kind: '', path: '', core: '' }, detect = null;

  function render() {
    if (!info) return clear(page, h('p', { class: 'muted' }, t('ui.settings.loading')));
    const k = info.kinds[em.kind];
    const pathInput = (key, label, ph, kind) => h('label', { class: 'field' }, h('span', null, label),
      h('div', { class: 'path-row' },
        h('input', { class: 'input mono', id: 'em-' + key, value: em[key] || '', placeholder: ph, 'aria-label': label,
          onchange: e => { em[key] = e.target.value.trim(); save(); } }),
        h('button', { class: 'btn', type: 'button', onclick: async () => {
          try { const p = await pick(kind, em[key] || '', label); if (p) { em[key] = p; await save(); } } catch (e) { toast(e.message); }
        } }, t('ui.common.browse'))));
    const probs = info.problems;
    clear(page,
      h('div', { class: 'page-head' }, h('div', null, h('h2', null, t('ui.common.settings')),
        h('p', { class: 'lead' }, t('ui.settings.the_emulator_the_play_button_and')))),
      h('div', { class: 'card disc-card' },
        h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon('play')),
          h('div', null, h('h3', null, t('ui.settings.emulator')), h('div', { class: 'sub' }, t('ui.settings.used_to_test_play_the_images'))),
          h('span', { class: 'badge ' + (!probs.length ? 'ok' : '') }, !probs.length ? t('ui.common.ready') : t('ui.settings.not_set_up'))),
        h('label', { class: 'field' }, h('span', null, t('ui.settings.which_emulator')),
          h('select', { class: 'input', id: 'em-kind', 'aria-label': t('ui.settings.emulator'), onchange: e => { em.kind = e.target.value; save(); } },
            h('option', { value: '' }, t('ui.settings.choose')),
            Object.entries(info.kinds).map(([id, v]) => h('option', { value: id, selected: id === em.kind }, v.name + (v.status === 'untested' ? (' ' + t('ui.settings.untested')) : ''))))),
        k ? [pathInput('path', `${k.exe}`, t('ui.settings.path_to_exe', { exe: k.exe }), 'exe'),
             k.core ? pathInput('core', t('ui.settings.core_mednafen_saturn_libretro_dll'), t('ui.settings.path_to_the_beetle_saturn_core'), 'file') : null,
             h('div', { class: 'msg note' }, k.note),
             h('div', { class: 'small' }, (t('ui.settings.command_line') + ' '), h('code', null, k.form),
               k.status === 'untested' ? h('span', { class: 'badge warn', style: { marginLeft: '8px' } }, t('ui.settings.untested_2')) : null)] : null,
        em.kind === 'retroarch' || !em.kind ? h('div', null,
          h('button', { class: 'btn', type: 'button', onclick: find }, icon('search'), t('ui.settings.find_retroarch')),
          detect ? h('span', { class: 'small muted', style: { marginLeft: '10px' } }, detect) : null,
          h('p', { class: 'small muted' }, t('ui.settings.looks_only_in_retroarch_s_usual'))) : null,
        probs.length && em.kind ? h('div', { class: 'msg bad' }, probs.join(' ')) : null));
  }

  async function find() {
    const r = await api.detectEmulator();
    if (!r.found) { detect = t('ui.settings.retroarch_wasn_t_found_in_its'); return render(); }
    em = { kind: 'retroarch', path: r.path, core: r.core || em.core || '' };
    detect = r.core ? t('ui.settings.found_it_in_folder', { folder: r.folder }) : t('ui.settings.found_retroarch_in_folder_but_not', { folder: r.folder });
    await save();
  }

  async function save() {
    const s = await api.saveSettings({ emulator: em });
    store.settings = s;
    await refresh();
  }

  async function refresh() {
    try { info = await api.emulator(); em = Object.assign({ kind: '', path: '', core: '' }, info.emulator); }
    catch (e) { info = null; toast(e.message); }
    render();
  }
  render();
  return refresh;
}
