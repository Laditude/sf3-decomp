// The Build tab: the tree (left), the details (middle), your build (right), the log (bottom). In a narrow window
// the details and your build share the middle, with a switch between them.

import { h, icon } from '../dom.js';
import { store } from '../store.js';
import { mountTree } from './tree.js';
import { mountDetails } from './details.js';
import { mountSummary } from './summary.js';
import { mountLog } from './log.js';

export function mountBuild(view) {
  const buttons = [];
  const setMode = summary => {
    view.classList.toggle('show-summary', summary);
    buttons.forEach(([d, s]) => { d.setAttribute('aria-pressed', String(!summary)); s.setAttribute('aria-pressed', String(summary)); });
  };
  const switcher = () => {
    const d = h('button', { class: 'btn btn-sm', type: 'button', onclick: () => setMode(false) }, 'Details');
    const s = h('button', { class: 'btn btn-sm', type: 'button', onclick: () => setMode(true) }, icon('play'), 'Your build');
    buttons.push([d, s]);
    return h('div', { class: 'narrow-switch' }, d, s);
  };
  const tree = h('aside', { class: 'pane pane-tree', 'aria-label': 'Templates and mods' });
  const details = h('section', { class: 'pane pane-details', 'aria-label': 'Details' }, switcher());
  const summary = h('aside', { class: 'pane pane-summary', 'aria-label': 'Your build' }, switcher());
  const log = h('section', { class: 'pane pane-log', 'aria-label': 'Build log' });
  view.append(tree, details, summary, log);
  mountTree(tree);
  mountDetails(details);
  mountSummary(summary);
  mountLog(log);
  setMode(false);
  store.on('selected', () => setMode(false));
}
