// The Settings tab: the emulator Play and "Jump to a battle or scene" start. Set once; saved with the builder's other
// settings. The builder ships no emulator, BIOS or core: you supply them.

import { h, clear, icon, toast } from '../dom.js';
import { api, pick } from '../api.js';
import { store } from '../store.js';

export function mountSettings(view) {
  const page = h('div', { class: 'page' });
  view.append(page);
  let info = null, em = { kind: '', path: '', core: '' }, detect = null;

  function render() {
    if (!info) return clear(page, h('p', { class: 'muted' }, 'Loading...'));
    const k = info.kinds[em.kind];
    const pathInput = (key, label, ph, kind) => h('label', { class: 'field' }, h('span', null, label),
      h('div', { class: 'path-row' },
        h('input', { class: 'input mono', id: 'em-' + key, value: em[key] || '', placeholder: ph, 'aria-label': label,
          onchange: e => { em[key] = e.target.value.trim(); save(); } }),
        h('button', { class: 'btn', type: 'button', onclick: async () => {
          try { const p = await pick(kind, em[key] || '', label); if (p) { em[key] = p; await save(); } } catch (e) { toast(e.message); }
        } }, 'Browse')));
    const probs = info.problems;
    clear(page,
      h('div', { class: 'page-head' }, h('div', null, h('h2', null, 'Settings'),
        h('p', { class: 'lead' }, 'The emulator the Play button and "Jump to a battle or scene" start. Set it once here. ' +
          'The builder doesn\'t come with an emulator, a Saturn BIOS or a core: get your own.'))),
      h('div', { class: 'card disc-card' },
        h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon('play')),
          h('div', null, h('h3', null, 'Emulator'), h('div', { class: 'sub' }, 'Used to test-play the images you build')),
          h('span', { class: 'badge ' + (!probs.length ? 'ok' : '') }, !probs.length ? 'Ready' : 'Not set up')),
        h('label', { class: 'field' }, h('span', null, 'Which emulator'),
          h('select', { class: 'input', id: 'em-kind', 'aria-label': 'Emulator', onchange: e => { em.kind = e.target.value; save(); } },
            h('option', { value: '' }, 'Choose...'),
            Object.entries(info.kinds).map(([id, v]) => h('option', { value: id, selected: id === em.kind }, v.name + (v.status === 'untested' ? ' (untested)' : ''))))),
        k ? [pathInput('path', `${k.exe}`, `Path to ${k.exe}`, 'exe'),
             k.core ? pathInput('core', 'Core (mednafen_saturn_libretro.dll)', 'Path to the Beetle Saturn core', 'file') : null,
             h('div', { class: 'msg note' }, k.note),
             h('div', { class: 'small' }, 'Command line: ', h('code', null, k.form),
               k.status === 'untested' ? h('span', { class: 'badge warn', style: { marginLeft: '8px' } }, 'Untested') : null)] : null,
        em.kind === 'retroarch' || !em.kind ? h('div', null,
          h('button', { class: 'btn', type: 'button', onclick: find }, icon('search'), 'Find RetroArch'),
          detect ? h('span', { class: 'small muted', style: { marginLeft: '10px' } }, detect) : null,
          h('p', { class: 'small muted' }, 'Looks only in RetroArch\'s usual places (Program Files, C:\\RetroArch, your user folders), never the whole disk.')) : null,
        probs.length && em.kind ? h('div', { class: 'msg bad' }, probs.join(' ')) : null));
  }

  async function find() {
    const r = await api.detectEmulator();
    if (!r.found) { detect = 'RetroArch wasn\'t found in its usual places: use Browse.'; return render(); }
    em = { kind: 'retroarch', path: r.path, core: r.core || em.core || '' };
    detect = r.core ? `Found it in ${r.folder}.` : `Found RetroArch in ${r.folder}, but not the Beetle Saturn core: install it from RetroArch\'s Online Updater, then Browse to it.`;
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
