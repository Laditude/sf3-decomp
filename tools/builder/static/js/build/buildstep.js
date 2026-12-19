// Step 4, "Build": where the image goes, the Build button (with the reasons it can't run yet) and the build log.

import { h, clear, icon, badgeFor } from '../dom.js';
import { store } from '../store.js';
import { output, build } from './summary.js';
import { mountLog } from './log.js';
import { clearToBuild } from './pause.js';
import { confirmBuild } from './confirm.js';
import { t } from '../wording.js';
import { isPC, tabShown } from '../platform.js';
import { point } from '../pcpoints.js';

export function mountBuildStep(page) {
  const left = h('section', { class: 'panel wiz-left', 'aria-labelledby': 'bd-h1' });
  const logPane = h('section', { class: 'pane-log panel-log', 'aria-label': t('ui.common.build_log') });
  page.append(h('div', { class: 'wiz-cols build-cols' }, left, h('section', { class: 'panel wiz-right log-panel', 'aria-label': t('ui.common.build_log') }, logPane)));
  mountLog(logPane);

  function render() {
    const plan = store.currentPlan(), cat = store.catalog;
    if (!plan || !cat) return clear(left, h('p', { class: 'muted' }, t('ui.common.working_out_your_build')));
    const p = cat.items[plan.template];
    const running = store.job && store.job.status === 'running';
    const options = [['characters', 'user'], ['randomizer', 'shuffle']].filter(([tab]) => tabShown(tab));      // (both hidden for now: platform.js UNFINISHED)
    clear(left,
      h('h3', { class: 'gold', id: 'bd-h1' }, t('ui.build.build_the_image')),
      h('div', { class: 'template-card' },
        h('div', { class: 'pname' }, icon('layers'), p.name, h('span', { style: { marginLeft: 'auto' } }, badgeFor(p.status))),
        h('div', { class: 'muted small' }, t('ui.build.count_changes_on_built_for_target', { count: plan.on.length, target: cat.targets[plan.target].name.toLowerCase() }))),
      isPC() ? null : output(plan),                 // (11 Dec 2026, PC Native F4) the PC has no output folder: pcapp's panel shows the profile and its saves folder
      // (10 Dec 2026, the owner, OS1) Characters and Randomizer are tabs, linked here as options before the build
      !options.length ? null : h('div', { class: 'sum-block build-options' },
        h('h4', null, t(isPC() ? 'ui.build.options_head_pc' : 'ui.build.options_head')),
        h('p', { class: 'muted small', style: { margin: '0 0 6px' } }, t(isPC() ? 'ui.build.options_lead_pc' : 'ui.build.options_lead')),
        h('div', { class: 'build-option-links' },
          options.map(([tab, ic]) => h('a', { class: 'btn btn-sm', href: '#' + tab, 'data-opt': tab }, icon(ic), t('ui.nav.' + tab))))),
      h('div', { class: 'build-box' },
        isPC() ? point('build.launch', { plan, clearToBuild, confirmBuild, running }) : h('button', { class: 'btn btn-primary btn-big', type: 'button', disabled: !plan.can_build || running, onclick: async () => { if (await clearToBuild() && await confirmBuild(store.currentPlan() || plan)) build(store.currentPlan() || plan); } },
          running ? [h('span', { class: 'spinner' }), t('ui.build.building')] : [icon('play'), p.status === 'planned' ? t('ui.build.name_is_planned', { name: p.name }) : t('ui.common.build')]),
        plan.reasons.length ? h('ul', { class: 'reasons' }, plan.reasons.slice(0, 3).map(r => h('li', null, r)),
          plan.reasons.length > 3 ? h('li', { class: 'muted' }, t('ui.build.and_more_more', { more: plan.reasons.length - 3 })) : null) :
          isPC() ? null : h('p', { class: 'muted small', style: { margin: 0 } }, t('ui.build.writes_a_cue_and_its_bin'))));
  }
  ['plan', 'job', 'platform'].forEach(ev => store.on(ev, render));
  render();
  return { onShow: render };
}
