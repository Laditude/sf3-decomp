// The Config tab (10 Dec 2026, OS3 "A)"): while PC is chosen, Config is not a step but a tab of its own (as Install and Profiles are), the same
// page as the Saturn flow's Config step (build/config.js) with its own header and footer. Hidden on the Saturn.

import { h, icon } from '../dom.js';
import { store } from '../store.js';
import { mountConfig } from '../build/config.js';
import { t } from '../wording.js';

export function mountConfigTab(view) {
  const count = h('div', { class: 'wiz-count' });
  const page = h('div', { class: 'wiz-page' });
  const part = mountConfig(page);
  view.append(
    h('header', { class: 'wiz-head' }, h('div', { class: 'wiz-mark' }, icon('sliders')), h('div', { class: 'wiz-titles' }, h('h2', { class: 'wiz-title' }, t('ui.steps.config_title')), count)),
    h('div', { class: 'wiz-pages' }, page),
    h('footer', { class: 'wiz-foot' }, h('div', { class: 'wiz-foot-left' }, part.left)));
  const setCount = () => { count.textContent = t('ui.config.tab_count', { name: (store.templateItem() || {}).name || '' }); };
  store.on('catalog', setCount);
  store.on('selection', setCount);
  setCount();
  return () => { setCount(); part.onShow(); };
}
