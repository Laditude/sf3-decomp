// Step 3, "Review": everything the plan knows about the build before it is made: the template and what is on, the
// problems (with their fixes), the discs, the limits, the hardware verdict and the known issues. The detailed "what changed"
// report (cell by cell) is written beside the image by the build and isn't built yet: the step says so.

import { h, clear, icon, badgeFor } from '../dom.js';
import { store } from '../store.js';
import { changes, issue, meter, hardware, knownIssues } from './summary.js';
import { textLanguage } from './common.js';

export function mountReview(page) {
  const left = h('section', { class: 'panel wiz-left', 'aria-labelledby': 'rv-h1' });
  const right = h('section', { class: 'panel wiz-right', 'aria-labelledby': 'rv-h2' });
  page.append(h('div', { class: 'wiz-cols link-cols' }, left, right));

  function render() {
    const plan = store.currentPlan(), cat = store.catalog;
    if (!plan || !cat) { clear(left, h('p', { class: 'muted' }, 'Working out your build...')); clear(right); return; }
    const p = cat.items[plan.template], lang = textLanguage();
    clear(left,
      h('h3', { class: 'gold', id: 'rv-h1' }, 'Your build'),
      h('div', { class: 'template-card' },
        h('div', { class: 'pname' }, icon('layers'), p.name, h('span', { style: { marginLeft: 'auto' } }, badgeFor(p.status))),
        h('div', { class: 'muted small' }, p.summary),
        h('div', { class: 'small' }, `Built for ${cat.targets[plan.target].name.toLowerCase()}; saves to ${cat.save_targets[plan.save_target].name.toLowerCase()}; text in ${lang.label}.`)),
      changes(plan, cat),
      h('div', { class: 'sum-block' }, h('h4', null, 'Discs'),
        plan.discs.map(d => h('div', { class: 'disc-row ' + (d.ok ? 'ok' : 'bad') }, icon(d.ok ? 'checkCircle' : 'xCircle'),
          h('div', null, h('div', null, d.name, d.form === 'translated' ? ' (English translation)' : ''), h('div', { class: 'what' }, d.ok ? d.game : d.why)))),
        plan.patch ? h('div', { class: 'disc-row ' + (plan.patch.ok ? 'ok' : 'bad') }, icon(plan.patch.ok ? 'checkCircle' : 'xCircle'),
          h('div', null, h('div', null, 'Translation patch folder'),
            h('div', { class: 'what' }, plan.patch.ok ? plan.patch.message : (plan.patch.missing.length ? 'Lacks ' + plan.patch.missing.join(', ') : plan.patch.message)))) : null,
        h('a', { class: 'small', href: '#build/link' }, 'Change the discs')),
      (plan.info || []).length ? h('div', { class: 'sum-block' }, h('h4', null, 'The rebuilt game'),
        plan.info.map(x => h('div', { class: 'disc-row ' + (x.ok ? 'ok' : 'bad') }, icon(x.ok ? 'checkCircle' : 'xCircle'),
          h('div', null, x.label, h('div', { class: 'what' }, x.text))))) : null,
      h('div', { class: 'sum-block' }, h('h4', null, 'Change report'),
        h('p', { class: 'small muted', style: { margin: 0 } }, 'A report of every change against the original game, with the details folded away, is planned: the build will write it beside the image. It isn\'t built yet.')));
    clear(right,
      h('h3', { class: 'gold', id: 'rv-h2' }, 'Checks'),
      plan.issues.length ? h('div', { class: 'sum-block' }, h('h4', null, `Check: ${plan.issues.length}`), plan.issues.map(issue))
        : h('div', { class: 'issue info' }, icon('checkCircle'), h('div', null, 'Nothing to fix.')),
      plan.reasons.length ? h('div', { class: 'sum-block' }, h('h4', null, 'Why it can\'t be built yet'), h('ul', { class: 'reasons' }, plan.reasons.map(r => h('li', null, r)))) : null,
      plan.limits.length ? h('div', { class: 'sum-block' }, h('h4', null, `Limits: ${cat.targets[plan.target].name}`), plan.limits.map(meter), autoExt(plan)) : null,
      hardware(plan),
      knownIssues(plan));
  }
  // the Extensions are hidden from the Mods step: the ones that switched on are listed here with their reasons
  function autoExt(plan) {
    const ids = Object.keys(plan.auto || {});
    if (!ids.length) return null;
    return h('div', { class: 'small muted', style: { marginTop: '8px' } }, h('div', null, 'Switched on as needed:'),
      h('ul', { class: 'reasons' }, ids.map(id => h('li', null, `${(store.item(id) || {}).name || id}: ${plan.auto[id]}`))));
  }
  ['catalog', 'plan', 'discs'].forEach(ev => store.on(ev, render));
  render();
  return { onShow: render };
}
