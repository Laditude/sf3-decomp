// The Config tab (10 Dec 2026, OS3 "A)"): while PC is chosen, Config is also a tab of its own (as Install and Profiles are), the same
// page as the wizard's Config step (build/config.js; a step on a PC card too since R7, 15 Dec 2026) with its own header and footer. Hidden on the Saturn.
// (CF2, the owner, 12 Dec 2026) The page's four buttons stand in the header, and Next at the bottom right goes back to Build: pcapp draws Next
// (the config.next point), as it keeps the profile it asks about.

import { h, icon } from '../dom.js';
import { store } from '../store.js';
import { mountConfig } from '../build/config.js';
import { staticPoint } from '../pcpoints.js';
import { t } from '../wording.js';

export function mountConfigTab(view) {
  const count = h('div', { class: 'wiz-count' });
  const page = h('div', { class: 'wiz-page' });
  const part = mountConfig(page);
  const next = h('div', { class: 'cfg-next' });
  const refreshNext = staticPoint(next, 'config.next');
  view.append(
    h('header', { class: 'wiz-head' }, h('div', { class: 'wiz-mark' }, icon('sliders')), h('div', { class: 'wiz-titles' }, h('h2', { class: 'wiz-title' }, t('ui.steps.config_title')), count), part.tools),
    h('div', { class: 'wiz-pages' }, page),
    h('footer', { class: 'wiz-foot' }, h('div', { class: 'wiz-foot-left' }, part.left), h('div', { class: 'wiz-foot-right' }, next)));
  const setCount = () => { count.textContent = t('ui.config.tab_count', { name: (store.templateItem() || {}).name || '' }); };
  store.on('catalog', setCount);
  store.on('selection', setCount);
  setCount();
  return () => { setCount(); refreshNext(); part.onShow(); };
}
