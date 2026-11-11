// The Editors tab: the project's editors as tabs inside the builder. Each editor is a page of the scene editor's own
// local server (started here with "Start editors"), shown in a frame under the tab bar. When the server isn't
// running the tab says so and offers the button. The editors planned for later are listed at the end of the bar.

import { h, clear, icon, toast, pref } from '../dom.js';
import { api } from '../api.js';

const EDITORS = [
  { id: 'scene-editor', icon: 'edit', name: 'Scenes', text: 'Towns, battles and cutscenes: the scenes the build compiles. Try a scene in the built-in emulator.' },
  { id: 'audio', icon: 'music', name: 'Audio', text: 'Listen to the game\'s music and voices, loop songs and samples, and make new songs from them.' },
  { id: 'campaign', icon: 'route', name: 'Campaign map', text: 'Every scene of a scenario and the ways between them.' },
  { id: 'maps', icon: 'map', name: 'Maps', text: 'Every map of the four discs, the scenes that use it, and new scenes on any of them.' },
  { id: 'monsters', icon: 'skull', name: 'Monsters', text: 'Every monster of the four discs, and the monster sets battles pick from.' },
];
const PLANNED = ['Items', 'Characters', 'Spells and specials', 'Models and sprites'];

export function mountEditors(view) {
  let tools = null;                    // /api/tools: {id: {available, running, url}}
  let current = pref.get('editor', 'scene-editor');
  let starting = false, pollTimer = null;
  if (!EDITORS.some(e => e.id === current)) current = 'scene-editor';

  const head = h('div', { class: 'ed-head' });
  const bar = h('div', { class: 'ed-tabs', role: 'tablist', 'aria-label': 'Editors' });
  const body = h('div', { class: 'ed-body' });
  const frame = h('iframe', { class: 'ed-frame', title: 'Editor', referrerpolicy: 'no-referrer' });
  view.append(head, bar, body);

  const running = () => !!(tools && tools['scene-editor'] && tools['scene-editor'].running);
  const info = () => EDITORS.find(e => e.id === current);

  function render() {
    const up = running();
    const ed = info();
    const t = tools && tools[ed.id];
    clear(head,
      h('div', { class: 'ed-title' }, h('h2', null, 'Editors'),
        h('span', { class: 'muted small' }, 'They open here. The packaged builder will include them, with no separate window to start.')),
      h('div', { class: 'actions' },
        tools ? h('span', { class: 'badge ' + (up ? 'ok' : starting ? 'warn' : '') }, up ? 'Editors running' : starting ? 'Starting...' : 'Editors not running') : null,
        up && t && t.url ? h('a', { class: 'btn', href: t.url, target: '_blank', rel: 'noopener' }, icon('external'), 'Open in its own window') : null,
        !up ? h('button', { class: 'btn btn-primary', type: 'button', disabled: starting, onclick: start },
          starting ? [h('span', { class: 'spinner' }), 'Starting...'] : [icon('play'), 'Start editors']) : null,
        h('button', { class: 'btn', type: 'button', onclick: refresh }, icon('refresh'), 'Check')));
    clear(bar,
      EDITORS.map(e => h('button', {
        class: 'ed-tab', type: 'button', role: 'tab', 'aria-selected': String(e.id === current),
        onclick: () => { current = e.id; pref.set('editor', current); render(); },
      }, icon(e.icon), e.name)),
      h('span', { class: 'ed-sep' }),
      PLANNED.map(n => h('span', { class: 'ed-tab planned', title: 'Planned' }, n, h('span', { class: 'pdot' }))));
    // the body: the editor's page when the server is up, else what to do
    if (up && t && t.available) {
      if (frame.dataset.src !== t.url) { frame.dataset.src = t.url; frame.src = t.url; }
      if (frame.parentNode !== body) clear(body, frame);
    } else {
      clear(body, h('div', { class: 'ed-empty' },
        h('div', { class: 'card' },
          h('div', { class: 'card-head' }, h('div', { class: 'card-icon' }, icon(ed.icon)), h('h3', null, ed.name)),
          h('p', null, ed.text),
          tools && t && !t.available ? h('p', { class: 'muted' }, 'This editor isn\'t part of this copy of the builder.') :
            h('p', { class: 'muted' }, starting ? 'Starting the editors. This takes a few seconds; the page appears here when they are ready.' :
              'The editors are separate programs that run on your computer. Start them and they appear here, as tabs of the builder.'),
          h('div', { class: 'card-foot' },
            h('button', { class: 'btn btn-primary', type: 'button', disabled: starting || (tools && t && !t.available), onclick: start },
              starting ? [h('span', { class: 'spinner' }), 'Starting...'] : [icon('play'), 'Start editors']),
            h('span', { class: 'small muted' }, 'A console window opens for them. Keep it open while you use the editors.')))));
      frame.dataset.src = '';
    }
  }

  async function start() {
    starting = true; render();
    try {
      const r = await api.launch('scene-editor', false);
      if (!r.ok) { starting = false; toast(r.message || 'The editors could not start.'); render(); return; }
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
