// Step 3, "Review": everything the plan knows about the build before it is made: the template and what is on, the
// problems (with their fixes), the discs, the limits, the hardware verdict and the known issues. The detailed "what changed"
// report (cell by cell) is written beside the image by the build and isn't built yet: the step says so.

import { h, clear, icon, badgeFor } from '../dom.js';
import { store } from '../store.js';
import { changes, issue, meter, hardware, knownIssues } from './summary.js';
import { textLanguage, pcText } from './common.js';
import { t } from '../wording.js';

export function mountReview(page) {
  const left = h('section', { class: 'panel wiz-left', 'aria-labelledby': 'rv-h1' });
  const right = h('section', { class: 'panel wiz-right', 'aria-labelledby': 'rv-h2' });
  page.append(h('div', { class: 'wiz-cols link-cols' }, left, right));

  function render() {
    const plan = store.currentPlan(), cat = store.catalog;
    if (!plan || !cat) { clear(left, h('p', { class: 'muted' }, t('ui.common.working_out_your_build'))); clear(right); return; }
    const p = cat.items[plan.template], lang = textLanguage();
    clear(left,
      h('h3', { class: 'gold', id: 'rv-h1' }, t('ui.review.your_build')),
      h('div', { class: 'template-card' },
        h('div', { class: 'pname' }, icon('layers'), p.name, h('span', { style: { marginLeft: 'auto' } }, badgeFor(p.status))),
        h('div', { class: 'muted small' }, store.platform === 'pc' && pcText(p.id) ? pcText(p.id) : p.summary),
        h('div', { class: 'small' }, t('ui.review.built_for_target_saves_to_save', { target: cat.targets[plan.target].name.toLowerCase(), save_target: cat.save_targets[plan.save_target].name.toLowerCase(), language: lang.label }))),
      changes(plan, cat),
      h('div', { class: 'sum-block' }, h('h4', null, t('ui.review.discs')),
        plan.discs.map(d => h('div', { class: 'disc-row ' + (d.ok ? 'ok' : 'bad') }, icon(d.ok ? 'checkCircle' : 'xCircle'),
          h('div', null, h('div', null, d.name, d.form === 'translated' ? (' ' + t('ui.review.english_translation')) : ''), h('div', { class: 'what' }, d.ok ? d.game : d.why)))),
        plan.patch ? h('div', { class: 'disc-row ' + (plan.patch.ok ? 'ok' : 'bad') }, icon(plan.patch.ok ? 'checkCircle' : 'xCircle'),
          h('div', null, h('div', null, t('ui.common.translation_patch_folder')),
            h('div', { class: 'what' }, plan.patch.ok ? plan.patch.message : (plan.patch.missing.length ? t('ui.review.lacks_missing', { missing: plan.patch.missing.join(', ') }) : plan.patch.message)))) : null,
        h('a', { class: 'small', href: '#build/link' }, t('ui.review.change_the_discs'))),
      (plan.info || []).length ? h('div', { class: 'sum-block' }, h('h4', null, t('ui.review.the_rebuilt_game')),
        plan.info.map(x => h('div', { class: 'disc-row ' + (x.ok ? 'ok' : 'bad') }, icon(x.ok ? 'checkCircle' : 'xCircle'),
          h('div', null, x.label, h('div', { class: 'what' }, x.text))))) : null,
      h('div', { class: 'sum-block' }, h('h4', null, t('ui.review.change_report')),
        h('p', { class: 'small muted', style: { margin: 0 } }, t('ui.review.a_report_of_every_change_against'))));
    clear(right,
      h('h3', { class: 'gold', id: 'rv-h2' }, t('ui.review.checks')),
      plan.issues.length ? h('div', { class: 'sum-block' }, h('h4', null, t('ui.review.check_count', { count: plan.issues.length })), plan.issues.map(issue))
        : h('div', { class: 'issue info' }, icon('checkCircle'), h('div', null, t('ui.review.nothing_to_fix'))),
      plan.reasons.length ? h('div', { class: 'sum-block' }, h('h4', null, t('ui.review.why_it_can_t_be_built')), h('ul', { class: 'reasons' }, plan.reasons.map(r => h('li', null, r)))) : null,
      plan.limits.length ? h('div', { class: 'sum-block' }, h('h4', null, t('ui.review.limits_target', { target: cat.targets[plan.target].name })), plan.limits.map(meter), autoExt(plan)) : null,
      hardware(plan),
      knownIssues(plan));
  }
  // the Extensions are hidden from the Mods page: the ones that switched on are listed here with their reasons
  function autoExt(plan) {
    const ids = Object.keys(plan.auto || {});
    if (!ids.length) return null;
    return h('div', { class: 'small muted', style: { marginTop: '8px' } }, h('div', null, t('ui.review.switched_on_as_needed')),
      h('ul', { class: 'reasons' }, ids.map(id => h('li', null, `${(store.item(id) || {}).name || id}: ${plan.auto[id]}`))));
  }
  ['catalog', 'plan', 'discs', 'platform'].forEach(ev => store.on(ev, render));
  render();
  return { onShow: render };
}
