// The pieces of the Review and Build steps: the limits' meters, the hardware verdict, the known issues, the changes
// that are on, the problems with their fixes, where the image goes, and the build itself.

import { h, icon, fmtNum, toast, confirmBox } from '../dom.js';
import { store } from '../store.js';
import { api, pick } from '../api.js';
import { watchJob } from './log.js';

// the fold state survives the page redrawing on every choice
const folds = {};
function fold(key, summary, ...kids) {
  return h('details', { class: 'fold', open: !!folds[key], ontoggle: e => { folds[key] = e.target.open; } },
    h('summary', null, summary), kids);
}

// "Runs on a Saturn with: ..." or "Emulator only, because: ...", one line, and the reasons in a fold
export function hardware(plan) {
  const hw = plan.hardware;
  if (!hw) return null;
  return h('div', { class: 'sum-block hw' },
    h('h4', null, 'On a real Saturn'),
    h('div', { class: 'issue ' + (hw.runs ? 'info' : 'warn'), 'data-hw': hw.runs ? 'runs' : 'emulator' },
      icon(hw.runs ? 'checkCircle' : 'alert'), h('div', null, hw.line)),
    fold('hw', 'Details', h('div', { class: 'fold-body' }, hw.details.map(d =>
      h('div', { class: 'fold-row ' + d.level }, h('b', null, d.label), h('span', null, d.text)))),
      h('div', { class: 'muted small' }, 'Worked out from the limits above; no hardware testing is behind it.')));
}

// the original bugs this build still has and what its mods say they bring
export function knownIssues(plan) {
  const k = plan.known_issues;
  if (!k) return null;
  const orig = k.original || [], mods = k.mods || [];
  const label = `Known issues: ${orig.length} original bug${orig.length === 1 ? '' : 's'}` + (mods.length ? `, ${mods.length} from mods` : '');
  const order = ['left', 'parked', 'candidate', 'fixed-by-option'];
  const names = { left: 'Kept as the original', parked: 'Parked', candidate: 'Known, no fix built yet', 'fixed-by-option': 'Fix is turned off' };
  return h('div', { class: 'sum-block known' },
    h('h4', null, 'Known issues'),
    fold('known', label, h('div', { class: 'fold-body' },
      mods.length ? h('div', { class: 'fold-group' }, h('div', { class: 'fold-title' }, 'From the mods you chose'),
        mods.map(x => h('div', { class: 'fold-row' }, h('b', null, x.name), h('span', null, x.text)))) : null,
      order.map(st => {
        const rows = orig.filter(x => x.status === st);
        return rows.length ? h('div', { class: 'fold-group' }, h('div', { class: 'fold-title' }, `${names[st]} (${rows.length})`),
          rows.map(x => h('div', { class: 'fold-row', title: x.notes || '' }, h('span', null, x.title)))) : null;
      }),
      !orig.length && !mods.length ? h('p', { class: 'muted small' }, 'None known.') : null)));
}

export function changes(plan, cat) {
  const groups = {};
  for (const id of plan.on) { const g = cat.items[id].category[0] || 'Other'; groups[g] = (groups[g] || 0) + 1; }
  const n = plan.on.length;
  return h('div', { class: 'sum-block' },
    h('h4', null, `Changes on: ${n}`),
    n ? h('div', { class: 'groups' }, Object.entries(groups).map(([g, k]) => h('div', { class: 'g' },
      h('a', { href: '#build/mods', onclick: e => { e.preventDefault(); store.select({ type: 'folder', path: [g] }); location.hash = '#build/mods'; } }, g), h('b', null, k)))) :
      h('p', { class: 'muted small', style: { margin: 0 } }, store.accepts() ? 'None yet: tick mods in the Mods step.' : 'None: this template keeps the original game.'),
    plan.planned.length ? h('p', { class: 'muted small', style: { margin: 0 } }, `${plan.planned.length} of them planned.`) : null,
    plan.built_in && plan.built_in.length && store.accepts() ? h('p', { class: 'muted small', style: { margin: 0 } },
      `${plan.built_in.length} patcher items are already built into the engine.`) : null);
}

export function issue(x) {
  const fix = x.fix && (x.fix.enable ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.toggle(x.fix.enable, true) }, 'Turn on')
    : x.fix.save_target ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setSaveTarget(x.fix.save_target) },
        'Use ' + store.catalog.save_targets[x.fix.save_target].name.toLowerCase())
    : x.fix.target ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setTarget(x.fix.target) },
        'Use ' + store.catalog.targets[x.fix.target].name)
    : x.fix.disable ? h('button', { class: 'btn btn-sm', type: 'button', title: 'Turn off ' + ((store.item(x.fix.disable) || {}).name || ''),
        onclick: () => store.toggle(x.fix.disable, false) }, 'Turn off') : null);
  return h('div', { class: 'issue ' + (x.level === 'bad' ? 'bad' : x.level === 'warn' ? 'warn' : 'info') },
    icon(x.level === 'bad' || x.level === 'warn' ? 'alert' : 'info'), h('div', null, x.text), fix);
}

export function meter(l) {
  const about = l.estimate ? 'about ' : '';
  if (l.text !== undefined && l.value === undefined) {
    return h('div', { class: 'meter text' }, h('div', { class: 'mtop' }, h('span', null, l.label), h('span', { class: 'mval' }, l.text)),
      l.note ? h('div', { class: 'mnote' }, l.note) : null);
  }
  const v = l.value, mx = l.max, unit = l.unit ? ' ' + l.unit : '';
  const pct = typeof v === 'number' && typeof mx === 'number' && mx > 0 ? Math.min(100, (v / mx) * 100) : 0;
  return h('div', { class: 'meter' + (l.over ? ' over' : '') },
    h('div', { class: 'mtop' }, h('span', null, l.label),
      h('span', { class: 'mval' }, v === null || v === undefined ? 'not known yet' :
        [about, h('b', null, fmtNum(v)), typeof mx === 'number' ? ` of ${fmtNum(mx)}` : '', unit])),
    typeof mx === 'number' ? h('div', { class: 'bar', role: 'meter', 'aria-valuenow': v ?? 0, 'aria-valuemax': mx, 'aria-label': l.label }, h('span', { style: { width: pct + '%' } })) : null,
    l.note ? h('div', { class: 'mnote' }, l.note) : null);
}

export function output(plan) {
  const inp = h('input', { class: 'input mono', value: plan.output_dir || '', 'aria-label': 'Folder for the finished image',
    onchange: e => store.saveSettings({ output_dir: e.target.value.trim() }) });
  return h('div', { class: 'sum-block' },
    h('h4', null, 'Save the image to'),
    h('div', { class: 'row' }, h('div', { class: 'grow' }, inp),
      h('button', { class: 'btn', type: 'button', onclick: async () => {
        try { const p = await pick('folder', inp.value, 'Where should the builder save the disc image?'); if (p) store.saveSettings({ output_dir: p }); }
        catch (e) { toast(e.message); }
      } }, 'Browse')),
    plan.output_name ? h('div', { class: 'muted small' }, `As "${plan.output_name}.cue"`, plan.output_exists ? ' (one is already there: building replaces it)' : '') : null);
}

export async function build(plan) {
  let r = await api.build(store.selection(), false);
  if (r.exists) {
    if (!await confirmBox('Replace the image?', `"${plan.output_name}" is already in that folder. Building again replaces it.`, 'Replace')) return;
    r = await api.build(store.selection(), true);
  }
  if (!r.ok) { toast((r.reasons || ['The build could not start.'])[0]); return; }
  store.job = r.job;
  store.emit('job', r.job);
  watchJob(true);
}
