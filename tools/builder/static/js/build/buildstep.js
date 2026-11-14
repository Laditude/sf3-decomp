// Step 4, "Build": where the image goes, the Build button (with the reasons it can't run yet) and the build log.

import { h, clear, icon, badgeFor } from '../dom.js';
import { store } from '../store.js';
import { output, build } from './summary.js';
import { mountLog } from './log.js';
import { clearToBuild } from './pause.js';

export function mountBuildStep(page) {
  const left = h('section', { class: 'panel wiz-left', 'aria-labelledby': 'bd-h1' });
  const logPane = h('section', { class: 'pane-log panel-log', 'aria-label': 'Build log' });
  page.append(h('div', { class: 'wiz-cols build-cols' }, left, h('section', { class: 'panel wiz-right log-panel', 'aria-label': 'Build log' }, logPane)));
  mountLog(logPane);

  function render() {
    const plan = store.currentPlan(), cat = store.catalog;
    if (!plan || !cat) return clear(left, h('p', { class: 'muted' }, 'Working out your build...'));
    const p = cat.items[plan.template];
    const running = store.job && store.job.status === 'running';
    clear(left,
      h('h3', { class: 'gold', id: 'bd-h1' }, 'Build the image'),
      h('div', { class: 'template-card' },
        h('div', { class: 'pname' }, icon('layers'), p.name, h('span', { style: { marginLeft: 'auto' } }, badgeFor(p.status))),
        h('div', { class: 'muted small' }, `${plan.on.length} changes on; built for ${cat.targets[plan.target].name.toLowerCase()}.`)),
      output(plan),
      h('div', { class: 'build-box' },
        h('button', { class: 'btn btn-primary btn-big', type: 'button', disabled: !plan.can_build || running, onclick: async () => { if (await clearToBuild()) build(store.currentPlan() || plan); } },
          running ? [h('span', { class: 'spinner' }), 'Building...'] : [icon('play'), p.status === 'planned' ? `${p.name} is planned` : 'Build']),
        plan.reasons.length ? h('ul', { class: 'reasons' }, plan.reasons.slice(0, 3).map(r => h('li', null, r)),
          plan.reasons.length > 3 ? h('li', { class: 'muted' }, `and ${plan.reasons.length - 3} more`) : null) :
          h('p', { class: 'muted small', style: { margin: 0 } }, 'Writes a .cue and its .bin tracks you can open in an emulator.')));
  }
  ['plan', 'job'].forEach(ev => store.on(ev, render));
  render();
  return { onShow: render };
}
