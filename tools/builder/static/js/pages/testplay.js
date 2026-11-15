// Test-play buttons for a finished image: Play (the player's emulator on the image), Jump to a battle or scene (a
// temporary test copy with the Debug menu on, and the scene list to pick from) and Check it boots (headless).
// Used by the Build tab's log and the Discs tab. The emulator is set in Settings.

import { h, clear, icon, toast } from '../dom.js';
import { api } from '../api.js';
import { go } from '../router.js';
import { t } from '../wording.js';

// the buttons for the image whose .cue is CUE
export function playButtons(cue, { small = true } = {}) {
  const cls = 'btn' + (small ? ' btn-sm' : '');
  const busy = (b, on) => { b.disabled = on; };
  const note = h('span', { class: 'small muted tp-note', role: 'status' });
  const run = async (btn, fn) => {
    busy(btn, true); note.textContent = '';
    try { await fn(); } catch (e) { note.textContent = e.message; } finally { busy(btn, false); }
  };
  const start = async (jump) => {
    note.textContent = jump ? t('ui.testplay.making_a_test_copy') : '';
    const r = await api.play(cue, jump);
    if (r.needs_settings) { toast(r.message); go('settings'); note.textContent = r.message; return; }
    note.textContent = r.message + (r.ok && r.status === 'untested' ? '' : '');
    if (r.ok && jump) sceneDialog(r);
  };
  const play = h('button', { class: cls + ' btn-primary', type: 'button', title: t('ui.testplay.start_your_emulator_with_this_image'),
    onclick: e => run(e.currentTarget, () => start(false)) }, icon('play'), t('ui.testplay.play'));
  const jump = h('button', { class: cls, type: 'button',
    title: t('ui.testplay.makes_a_temporary_copy_with_the'),
    onclick: e => run(e.currentTarget, () => start(true)) }, icon('route'), t('ui.testplay.jump_to_a_battle_or_scene'));
  const check = h('button', { class: cls, type: 'button', title: t('ui.testplay.starts_the_image_without_a_window'),
    onclick: e => run(e.currentTarget, async () => {
      note.textContent = t('ui.testplay.checking');
      const r = await api.bootCheck(cue);
      note.textContent = (r.passed ? (t('ui.testplay.boots') + ' ') : (t('ui.testplay.problem') + ' ')) + r.message;
      note.classList.toggle('bad', !r.passed);
    }) }, icon('checkCircle'), t('ui.testplay.check_it_boots'));
  return h('span', { class: 'tp-buttons' }, play, jump, check, note);
}

// the test copy's scene list: search by name, the number to pick in the debug list
async function sceneDialog(r) {
  const data = await api.scenes(r.discs || ['S3']);
  const q = h('input', { class: 'input', type: 'search', placeholder: t('ui.testplay.search_battle_14_barrand_saraband'), 'aria-label': t('ui.testplay.search_scenes') });
  const list = h('div', { class: 'table-wrap tp-scenes' });
  const d = h('dialog', { class: 'modal tp-dialog' },
    h('div', { class: 'mbody' },
      h('h3', null, t('ui.testplay.jump_to_a_battle_or_scene')),
      h('p', null, (t('ui.testplay.your_emulator_is_starting_a_test') + ' '),
        t('ui.testplay.it_lands_on_the_title_screen')),
      h('ol', { class: 'tp-steps' }, (r.how_to || data.how_to || []).map(t => h('li', null, t))),
      h('p', { class: 'small muted' }, t('ui.testplay.the_test_copy_is_temporary_it')),
      q, list),
    h('div', { class: 'mfoot' }, h('button', { class: 'btn btn-primary', type: 'button', onclick: () => d.close() }, t('ui.common.close'))));
  const draw = () => {
    const term = q.value.trim().toLowerCase();
    const rows = data.scenes.filter(s => !term || (s.label + ' ' + s.file + ' ' + s.scene + ' ' + s.hex).toLowerCase().includes(term));
    clear(list, rows.length ? h('table', { class: 'list' },
      h('thead', null, h('tr', null, h('th', null, t('ui.testplay.where')), h('th', null, t('ui.testplay.pick_this_number')), h('th', null, t('ui.testplay.scene_file')))),
      h('tbody', null, rows.slice(0, 300).map(s => h('tr', null,
        h('td', null, s.label), h('td', null, h('strong', null, String(s.scene)), ' ', h('span', { class: 'muted' }, `(${s.hex})`)),
        h('td', null, h('code', null, s.file)))))) : h('p', { class: 'muted' }, t('ui.common.nothing_matches')),
      rows.length > 300 ? h('p', { class: 'small muted' }, t('ui.testplay.showing_300_of_count_search_to', { count: rows.length })) : null);
  };
  q.addEventListener('input', draw);
  d.addEventListener('close', () => d.remove());
  draw();
  document.body.append(d);
  d.showModal();
  q.focus();
}
