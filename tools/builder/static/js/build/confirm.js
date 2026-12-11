// The build confirmation: a pop-up shown before every build. It sums up what the build needs (target, 4 MB cartridge,
// save size and where saves go, spare RAM, disc space; the same figures the bars show) and lists the mods in use by
// section. Resolves true to build, false to go back.

import { h } from '../dom.js';
import { store } from '../store.js';
import { fmtBytes } from './bars.js';
import { t } from '../wording.js';
import { isPC } from '../platform.js';
import { point } from '../pcpoints.js';

const NAME_ORDER = (a, b) => a.localeCompare(b);

// the mods the plan has on, by the section the tree shows them under (the template's own part is left to its name)
export function modsInUse(plan, cat) {
  const groups = new Map();
  for (const id of plan.on) {
    const m = cat.items[id];
    if (!m || m.kind !== 'mod' || m.extension) continue;
    const g = (m.category && m.category[0]) || t('ui.summary.other');
    if (!groups.has(g)) groups.set(g, []);
    groups.get(g).push(m.name || id);
  }
  return [...groups.entries()].sort((a, b) => NAME_ORDER(a[0], b[0])).map(([g, names]) => [g, names.sort(NAME_ORDER)]);
}

// the rows of the requirements: [label, value]
export function requirements(plan, cat) {
  const L = Object.fromEntries((plan.limits || []).map(l => [l.id, l]));
  const about = l => (l && l.estimate ? t('ui.common.about') + ' ' : '');
  const target = cat.targets[plan.target] || { name: plan.target };
  const rows = [[t('ui.build.confirm.target'), target.name]];
  rows.push([t('ui.build.confirm.ram_cartridge'), plan.needs_cart ? t('ui.build.confirm.needed') : t('ui.build.confirm.not_needed')]);
  const sv = cat.save_targets && cat.save_targets[plan.save_target];
  if (L.save) rows.push([t('ui.build.confirm.save_size'), t('ui.build.confirm.size_saved_to', { size: about(L.save) + fmtBytes(L.save.value || 0), where: (sv ? sv.name : plan.save_target).toLowerCase() })]);
  if (L.ram) rows.push([t('ui.build.confirm.spare_ram'), t('ui.build.confirm.used_of_spare', { used: about(L.ram) + fmtBytes(L.ram.value || 0), spare: fmtBytes(20480) })]);
  if (L.disc) rows.push([t('ui.build.confirm.disc_space'), t('ui.build.confirm.size_mib', { size: about(L.disc) + Math.round(L.disc.value || 0) })]);
  const cs = plan.code_space;                 // the code space bars' verdict (an estimate: the build checks for itself)
  if (cs && cs.layout === 'relinked' && !cs.measured) rows.push([t('ui.build.confirm.code_space'), t('ui.build.confirm.code_space_at_build')]);
  else if (cs && cs.measured) {
    const full = cs.units.filter(u => u.fits === false).map(u => u.id);
    rows.push([t('ui.build.confirm.code_space'), full.length ? t('ui.build.confirm.code_space_full', { units: full.join(', ') }) : t('ui.build.confirm.code_space_fits')]);
  }
  return rows;
}

export function confirmBuild(plan) {
  const cat = store.catalog;
  return new Promise(resolve => {
    const groups = modsInUse(plan, cat);
    const count = groups.reduce((n, g) => n + g[1].length, 0);
    const d = h('dialog', { class: 'modal confirm-build', 'aria-labelledby': 'cb-h' },
      h('div', { class: 'mbody' },
        h('h3', { id: 'cb-h' }, t('ui.build.confirm.title')),
        h('p', { class: 'muted small' }, t('ui.build.confirm.intro', { template: cat.items[plan.template].name })),
        h('h4', null, t('ui.build.confirm.requirements')),
        // PC: the module's own rows (this PC, the profile, the saves folder) take the place of the Saturn rows
        isPC() ? point('confirm.rows', { plan }) : h('dl', { class: 'cb-req', 'data-cb': 'requirements' }, requirements(plan, cat).map(([k, v]) => [h('dt', null, k), h('dd', null, v)])),
        h('h4', null, t('ui.build.confirm.mods_in_use', { count })),
        h('div', { class: 'cb-mods', 'data-cb': 'mods', tabindex: '0' },
          groups.length ? groups.map(([g, names]) => h('div', { class: 'cb-group' }, h('div', { class: 'cb-gname' }, `${g} (${names.length})`), h('div', { class: 'cb-names' }, names.join(', ')))) :
            h('p', { class: 'muted small' }, t('ui.build.confirm.no_mods'))),
      ),
      h('div', { class: 'mfoot' },
        h('button', { class: 'btn', type: 'button', 'data-cb': 'back', onclick: () => d.close('no') }, t('ui.build.confirm.back')),
        h('button', { class: 'btn btn-primary', type: 'button', 'data-cb': 'go', onclick: () => d.close('yes') }, t('ui.build.confirm.build'))));
    d.addEventListener('close', () => { resolve(d.returnValue === 'yes'); d.remove(); });
    document.body.append(d);
    d.showModal();
  });
}
