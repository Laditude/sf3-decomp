// The pieces of the Review and Build steps: the limits' meters, the hardware verdict, the known issues, the changes
// that are on, the problems with their fixes, where the image goes, and the build itself.

import { h, icon, fmtNum, toast, confirmBox } from '../dom.js';
import { store } from '../store.js';
import { api, pick } from '../api.js';
import { watchJob } from './log.js';
import { t } from '../wording.js';
import { isPC } from '../platform.js';

// the fold state survives the page redrawing on every choice
const folds = {};
function fold(key, summary, ...kids) {
  return h('details', { class: 'fold', open: !!folds[key], ontoggle: e => { folds[key] = e.target.open; } },
    h('summary', null, summary), kids);
}

// "Runs on a Saturn with: ..." or "Emulator only, because: ...", one line, and the reasons in a fold
export function hardware(plan) {
  const hw = plan.hardware;
  if (!hw || isPC()) return null;                     // PC: no real-Saturn verdict
  return h('div', { class: 'sum-block hw' },
    h('h4', null, t('ui.summary.on_a_real_saturn')),
    h('div', { class: 'issue ' + (hw.runs ? 'info' : 'warn'), 'data-hw': hw.runs ? 'runs' : 'emulator' },
      icon(hw.runs ? 'checkCircle' : 'alert'), h('div', null, hw.line)),
    fold('hw', t('ui.summary.details'), h('div', { class: 'fold-body' }, hw.details.map(d =>
      h('div', { class: 'fold-row ' + d.level }, h('b', null, d.label), h('span', null, d.text)))),
      h('div', { class: 'muted small' }, t('ui.summary.worked_out_from_the_limits_above'))));
}

// the original bugs this build still has and what its mods say they bring
export function knownIssues(plan) {
  const k = plan.known_issues;
  if (!k) return null;
  const orig = k.original || [], mods = k.mods || [];
  const label = t(orig.length === 1 ? 'ui.summary.known_issues_count_original_bugs_mods_one' : 'ui.summary.known_issues_count_original_bugs_mods', { count: orig.length, mods_note: (mods.length ? t('ui.summary.count_from_mods', { count: mods.length }) : '') });
  const order = ['left', 'parked', 'candidate', 'fixed-by-option'];
  const names = { left: t('ui.summary.kept_as_the_original'), parked: t('ui.summary.parked'), candidate: t('ui.summary.known_no_fix_built_yet'), 'fixed-by-option': t('ui.summary.fix_is_turned_off') };
  return h('div', { class: 'sum-block known' },
    h('h4', null, t('ui.summary.known_issues')),
    fold('known', label, h('div', { class: 'fold-body' },
      mods.length ? h('div', { class: 'fold-group' }, h('div', { class: 'fold-title' }, t('ui.summary.from_the_mods_you_chose')),
        mods.map(x => h('div', { class: 'fold-row' }, h('b', null, x.name), h('span', null, x.text)))) : null,
      order.map(st => {
        const rows = orig.filter(x => x.status === st);
        return rows.length ? h('div', { class: 'fold-group' }, h('div', { class: 'fold-title' }, `${names[st]} (${rows.length})`),
          rows.map(x => h('div', { class: 'fold-row', title: x.notes || '' }, h('span', null, x.title)))) : null;
      }),
      !orig.length && !mods.length ? h('p', { class: 'muted small' }, t('ui.summary.none_known')) : null)));
}

export function changes(plan, cat) {
  const groups = {};
  for (const id of plan.on) { const g = cat.items[id].category[0] || t('ui.summary.other'); groups[g] = (groups[g] || 0) + 1; }
  const n = plan.on.length;
  return h('div', { class: 'sum-block' },
    h('h4', null, t('ui.summary.changes_on_n', { n })),
    n ? h('div', { class: 'groups' }, Object.entries(groups).map(([g, k]) => h('div', { class: 'g' },
      h('a', { href: '#build/mods', onclick: e => { e.preventDefault(); store.select({ type: 'folder', path: [g] }); location.hash = '#build/mods'; } }, g), h('b', null, k)))) :
      h('p', { class: 'muted small', style: { margin: 0 } }, store.accepts() ? t('ui.summary.none_yet_tick_mods_in_the') : t('ui.summary.none_this_template_keeps_the_original')),
    plan.planned.length ? h('p', { class: 'muted small', style: { margin: 0 } }, t('ui.summary.count_of_them_planned', { count: plan.planned.length })) : null,
    plan.built_in && plan.built_in.length && store.accepts() ? h('p', { class: 'muted small', style: { margin: 0 } },
      t('ui.summary.count_patcher_items_are_already_built', { count: plan.built_in.length })) : null);
}

export function issue(x) {
  const fix = x.fix && (x.fix.enable ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.toggle(x.fix.enable, true) }, t('ui.summary.turn_on'))
    : x.fix.save_target ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setSaveTarget(x.fix.save_target) },
        t('ui.summary.use_save_target', { save_target: store.catalog.save_targets[x.fix.save_target].name.toLowerCase() }))
    : x.fix.target ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setTarget(x.fix.target) },
        t('ui.summary.use_target', { target: store.catalog.targets[x.fix.target].name }))
    : x.fix.disable ? h('button', { class: 'btn btn-sm', type: 'button', title: t('ui.summary.turn_off_disabled_name', { disabled_name: ((store.item(x.fix.disable) || {}).name || '') }),
        onclick: () => store.toggle(x.fix.disable, false) }, t('ui.summary.turn_off')) : null);
  return h('div', { class: 'issue ' + (x.level === 'bad' ? 'bad' : x.level === 'warn' ? 'warn' : 'info') },
    icon(x.level === 'bad' || x.level === 'warn' ? 'alert' : 'info'), h('div', null, x.text), fix);
}

export function meter(l) {
  const about = l.estimate ? (t('ui.common.about') + ' ') : '';
  if (l.text !== undefined && l.value === undefined) {
    return h('div', { class: 'meter text' }, h('div', { class: 'mtop' }, h('span', null, l.label), h('span', { class: 'mval' }, l.text)),
      l.note ? h('div', { class: 'mnote' }, l.note) : null);
  }
  const v = l.value, mx = l.max, unit = l.unit ? ' ' + l.unit : '';
  const pct = typeof v === 'number' && typeof mx === 'number' && mx > 0 ? Math.min(100, (v / mx) * 100) : 0;
  return h('div', { class: 'meter' + (l.over ? ' over' : '') },
    h('div', { class: 'mtop' }, h('span', null, l.label),
      h('span', { class: 'mval' }, v === null || v === undefined ? t('ui.summary.not_known_yet') :
        [about, h('b', null, fmtNum(v)), typeof mx === 'number' ? (' ' + t('ui.summary.of_max', { max: fmtNum(mx) })) : '', unit])),
    typeof mx === 'number' ? h('div', { class: 'bar', role: 'meter', 'aria-valuenow': v ?? 0, 'aria-valuemax': mx, 'aria-label': l.label }, h('span', { style: { width: pct + '%' } })) : null,
    l.note ? h('div', { class: 'mnote' }, l.note) : null);
}

export function output(plan) {
  const inp = h('input', { class: 'input mono', value: plan.output_dir || '', 'aria-label': t('ui.summary.folder_for_the_finished_image'),
    onchange: e => store.saveSettings({ output_dir: e.target.value.trim() }) });
  return h('div', { class: 'sum-block' },
    h('h4', null, t('ui.summary.save_the_image_to')),
    h('div', { class: 'row' }, h('div', { class: 'grow' }, inp),
      h('button', { class: 'btn', type: 'button', onclick: async () => {
        try { const p = await pick('folder', inp.value, t('ui.common.where_should_the_builder_save_the')); if (p) store.saveSettings({ output_dir: p }); }
        catch (e) { toast(e.message); }
      } }, t('ui.common.browse'))),
    plan.output_name ? h('div', { class: 'muted small' }, t('ui.summary.as_output_name_cue', { output_name: plan.output_name }), plan.output_exists ? (' ' + t('ui.summary.one_is_already_there_building_replaces')) : '') : null);
}

export async function build(plan) {
  let r = await api.build(store.selection(), false);
  if (r.exists && !isPC()) {
    if (!await confirmBox(t('ui.summary.replace_the_image'), t('ui.summary.output_name_is_already_in_that', { output_name: plan.output_name }), t('ui.summary.replace'))) return;
    r = await api.build(store.selection(), true);
  }
  if (!r.ok) { toast((r.reasons || [t('ui.summary.the_build_could_not_start')])[0]); return; }
  store.job = r.job;
  store.emit('job', r.job);
  watchJob(true);
}
