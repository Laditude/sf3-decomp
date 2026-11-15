// The Editors tab: the project's editors as tabs inside the builder. Each editor is a page of the scene editor's own
// local server (started here with "Start editors"), shown in a frame under the tab bar. When the server isn't
// running the tab says so and offers the button. The editors planned for later are listed at the end of the bar.

import { h, clear, icon, toast, pref } from '../dom.js';
import { api } from '../api.js';
import { t } from '../wording.js';

const EDITORS = [
  { id: 'scene-editor', icon: 'edit', name: t('ui.editors.scenes'), text: t('ui.editors.towns_battles_and_cutscenes_the_scenes') },
  { id: 'audio', icon: 'music', name: t('ui.editors.audio'), text: t('ui.editors.listen_to_the_game_s_music') },
  { id: 'campaign', icon: 'route', name: t('ui.editors.campaign_map'), text: t('ui.editors.every_scene_of_a_scenario_and') },
  { id: 'maps', icon: 'map', name: t('ui.editors.maps'), text: t('ui.editors.every_map_of_the_four_discs') },
  { id: 'monsters', icon: 'skull', name: t('ui.editors.monsters'), text: t('ui.editors.every_monster_of_the_four_discs') },
];
const PLANNED = [t('ui.common.items'), t('ui.editors.characters'), t('ui.editors.spells_and_specials'), t('ui.editors.models_and_sprites')];

export function mountEditors(view) {
  let tools = null;                    // /api/tools: {id: {available, running, url}}
  let current = pref.get('editor', 'scene-editor');
  let starting = false, pollTimer = null;
  if (!EDITORS.some(e => e.id === current)) current = 'scene-editor';

  const head = h('div', { class: 'ed-head' });
  const bar = h('div', { class: 'ed-tabs', role: 'tablist', 'aria-label': t('ui.editors.editors') });
  const body = h('div', { class: 'ed-body' });
  const frame = h('iframe', { class: 'ed-frame', title: t('ui.editors.editor'), referrerpolicy: 'no-referrer' });
  view.append(head, bar, body);

  const running = () => !!(tools && tools['scene-editor'] && tools['scene-editor'].running);
  const info = () => EDITORS.find(e => e.id === current);

  function render() {
    const up = running();
    const ed = info();
    const tool = tools && tools[ed.id];
    clear(head,
      h('div', { class: 'ed-title' }, h('h2', null, t('ui.editors.editors')),
        h('span', { class: 'muted small' }, t('ui.editors.they_open_here_the_packaged_builder'))),
      h('div', { class: 'actions' },
        tools ? h('span', { class: 'badge ' + (up ? 'ok' : starting ? 'warn' : '') }, up ? t('ui.editors.editors_running') : starting ? t('ui.editors.starting') : t('ui.editors.editors_not_running')) : null,
        up && tool && tool.url ? h('a', { class: 'btn', href: tool.url, target: '_blank', rel: 'noopener' }, icon('external'), t('ui.editors.open_in_its_own_window')) : null,
        !up ? h('button', { class: 'btn btn-primary', type: 'button', disabled: starting, onclick: start },
          starting ? [h('span', { class: 'spinner' }), t('ui.editors.starting')] : [icon('play'), t('ui.editors.start_editors')]) : null,
        h('button', { class: 'btn', type: 'button', onclick: refresh }, icon('refresh'), t('ui.editors.check'))));
    clear(bar,
      EDITORS.map(e => h('button', {
        class: 'ed-tab', type: 'button', role: 'tab', 'aria-selected': String(e.id === current),
        onclick: () => { current = e.id; pref.set('editor', current); render(); },
      }, icon(e.icon), e.name)),
      h('span', { class: 'ed-sep' }),
      PLANNED.map(n => h('span', { class: 'ed-tab planned', title: t('ui.common.planned') }, n, h('span', { class: 'pdot' }))));
    // the body: the editor's page when the server is up, else what to do
    if (up && tool && tool.available) {
      if (frame.dataset.src !== tool.url) { frame.dataset.src = tool.url; frame.src = tool.url; }
      if (frame.parentNode !== body) clear(body, frame);
    } else {
      clear(body, h('div', { class: 'ed-empty' },
        h('div', { class: 'card' },
          h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon(ed.icon)), h('h3', null, ed.name)),
          h('p', null, ed.text),
          tools && tool && !tool.available ? h('p', { class: 'muted' }, t('ui.editors.this_editor_isn_t_part_of')) :
            h('p', { class: 'muted' }, starting ? t('ui.editors.starting_the_editors_this_takes_a') :
              t('ui.editors.the_editors_are_separate_programs_that')),
          h('div', { class: 'card-foot' },
            h('button', { class: 'btn btn-primary', type: 'button', disabled: starting || (tools && tool && !tool.available), onclick: start },
              starting ? [h('span', { class: 'spinner' }), t('ui.editors.starting')] : [icon('play'), t('ui.editors.start_editors')]),
            h('span', { class: 'small muted' }, t('ui.editors.a_console_window_opens_for_them'))))));
      frame.dataset.src = '';
    }
  }

  async function start() {
    starting = true; render();
    try {
      const r = await api.launch('scene-editor', false);
      if (!r.ok) { starting = false; toast(r.message || t('ui.editors.the_editors_could_not_start')); render(); return; }
    } catch (e) { starting = false; toast(e.message); render(); return; }
    clearInterval(pollTimer);
    let tries = 0;
    pollTimer = setInterval(async () => {
      tries++;
      await refresh('quiet');
      if (running() || tries > 60) { clearInterval(pollTimer); starting = false; render(); }
    }, 1500);
  }

  async function refresh(quiet) {
    try { tools = await api.tools(); } catch (e) { tools = null; }
    if (running()) starting = false;
    if (quiet !== 'quiet') render();
  }

  render();
  return refresh;
}
