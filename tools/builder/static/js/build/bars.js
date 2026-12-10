// The RAM / storage threshold bars of the Mods step: four compact cells that follow every choice (they redraw when the
// plan does). Main memory, the 4 MB RAM cartridge, the save size (against the internal memory and the backup cartridge)
// and the disc image (against a 74 and an 80 minute CD-R). A bar is amber from 85 % of its limit and red over it.
// Under them the code space bars (mountCodeBars): each engine part's room for code, the same cells.

import { h, clear, fmtNum, pref } from '../dom.js';
import { store } from '../store.js';
import { withTip } from './common.js';
import { t } from '../wording.js';
import { isPC } from '../platform.js';

const AMBER = 0.85;
const CD74 = 650, CD80 = 703;                 // MiB: what a 74 and an 80 minute CD-R hold (docs/DISC_BUDGET.md)
const SPARE_RAM = 20480;                      // the Saturn's main memory that is free in every scene measured

export function fmtBytes(n) {
  if (typeof n !== 'number') return '?';
  if (n < 1024) return `${fmtNum(n)} B`;
  if (n < 1048576) return t('ui.bars.n_kb', { n: fmtNum(Math.round(n / 102.4) / 10) });
  return t('ui.bars.n_mb', { n: fmtNum(Math.round(n / 104857.6) / 10) });
}
const fmtMiB = n => t('ui.bars.n_mib', { n: fmtNum(Math.round(n)) });
// "25.8 / 28.9 KB": both in the unit of the limit, so the cell stays short
function ratio(v, max, est) {
  const [u, name] = max >= 1048576 ? [1048576, 'MB'] : max >= 1024 ? [1024, 'KB'] : [1, 'B'];
  const f = x => fmtNum(Math.round(x / u * 10) / 10);
  return `${est ? '~' : ''}${f(v)} / ${f(max)} ${name}`;
}
const miRatio = (v, max, est) => t('ui.bars.estimate_size_max_mib', { estimate: est ? '~' : '', size: fmtNum(Math.round(v)), max });

// one bar: VALUE of MAX, shown as a fraction of its width; a class says how near the limit it is
export function bar(value, max, label) {
  const f = typeof value === 'number' && max > 0 ? value / max : 0;
  const level = f > 1 ? 'over' : f >= AMBER ? 'near' : 'fine';
  return h('div', { class: 'tbar ' + level, role: 'meter', 'aria-label': label, 'aria-valuemin': 0, 'aria-valuemax': max, 'aria-valuenow': value ?? 0,
    'aria-valuetext': t('ui.bars.percent_percent_of_label', { percent: Math.round(f * 100), label }) }, h('span', { style: { width: Math.min(100, f * 100) + '%' } }));
}

// a cell: a title, then one or more rows [caption, value text, bar]; TIP is the plain line and the figures behind it
function cell(title, rows, tip, level) {
  const el = h('div', { class: 'tcell ' + (level || ''), tabindex: '0' },
    h('div', { class: 'tcell-title' }, title),
    rows.map(r => h('div', { class: 'tcell-row' + (r.dim ? ' dim' : '') },
      h('div', { class: 'tcell-top' }, h('span', { class: 'tcell-cap' }, r.cap), h('span', { class: 'tcell-val' }, r.val)),
      r.bar || null)));
  return withTip(el, tip[0], tip[1]);
}

const worst = (...fs) => { const m = Math.max(...fs.map(f => (typeof f === 'number' ? f : 0))); return m > 1 ? 'over' : m >= AMBER ? 'near' : 'fine'; };

export function mountBars(root) {
  function render() {
    const plan = store.currentPlan();
    if (!plan) return clear(root, h('div', { class: 'tcell' }, h('div', { class: 'tcell-title' }, t('ui.common.working_out_your_build'))));
    // PC (10 Dec 2026): the Saturn's memory, cartridge, save and disc bars go; the PC plan's own limits (characters, items, specials, spells:
    // the engine's) are drawn, each as one cell, from whatever limits the plan returns
    const pc = isPC();
    const SATURN = ['ram', 'cart', 'save', 'disc'];
    const L = Object.fromEntries(plan.limits.filter(l => !pc || !SATURN.includes(l.id)).map(l => [l.id, l]));
    const est = l => (l && l.estimate ? (t('ui.common.about') + ' ') : '');
    const cells = [];

    // main memory
    const ram = L.ram;
    if (ram) {
      const spare = SPARE_RAM, used = ram.value || 0;
      const cartOn = plan.target === 'cart';
      const mainMax = cartOn ? SPARE_RAM : ram.max;
      const mainUsed = cartOn ? Math.min(used, SPARE_RAM) : used;
      cells.push(cell(t('ui.bars.main_memory'), [{ cap: t('ui.bars.used'), val: ratio(mainUsed, mainMax, ram.estimate), bar: bar(mainUsed, mainMax, t('ui.bars.the_spare_main_memory')) }],
        [t('ui.bars.the_build_s_own_memory_use', { estimate: est(ram), used: fmtBytes(used), spare: fmtBytes(spare) }),
          `limits.ram: ${used} of ${ram.max} bytes${ram.estimate ? ' (estimate)' : ''}`], worst(mainUsed / mainMax)));
    }
    // the 4 MB RAM cartridge
    const cart = L.cart;
    if (cart) {
      const cartOn = plan.target === 'cart' && L.ram;
      const used = cartOn ? Math.max(0, (L.ram.value || 0) - SPARE_RAM) : 0, cmax = 4194304;
      cells.push(cell(t('ui.bars.ram_cartridge'), cartOn
        ? [{ cap: t('ui.bars.used'), val: ratio(used, cmax, L.ram.estimate), bar: bar(used, cmax, t('ui.bars.the_4_mb_ram_cartridge')) }]
        : [{ cap: cart.text || t('ui.bars.not_used'), val: plan.needs_cart ? t('ui.bars.needed') : t('ui.common.none'), bar: bar(plan.needs_cart ? 1 : 0, 1, t('ui.bars.whether_the_build_needs_the_ram')) }],
        [cart.text ? `${cart.text}.` : '', `target: ${plan.target}; needs_cart: ${!!plan.needs_cart}`], cartOn ? worst(used / cmax) : plan.needs_cart ? 'near' : 'fine'));
    }
    // the save size against the internal memory and the backup cartridge
    const save = L.save;
    if (save) {
      const sv = store.catalog.save_targets, v = save.value || 0, onInternal = plan.save_target === t('ui.bars.internal');
      cells.push(cell(t('ui.bars.save_size'), [
        { cap: t('ui.bars.internal'), val: ratio(v, sv.internal.bytes, save.estimate), bar: bar(v, sv.internal.bytes, t('ui.bars.the_internal_memory')), dim: !onInternal },
        { cap: t('ui.bars.backup_cart'), val: ratio(v, sv.external.bytes, save.estimate), bar: bar(v, sv.external.bytes, t('ui.bars.the_backup_cartridge')), dim: onInternal },
      ], [t('ui.bars.one_save_is_estimate_size_it', { estimate: est(save), size: fmtBytes(v), save_target: sv[plan.save_target].name.toLowerCase() }),
        `limits.save: ${v} bytes; internal ${sv.internal.bytes}, backup ${sv.external.bytes} (estimate)`],
        worst(v / (sv[plan.save_target].bytes || 1))));
    }
    // the disc image against a 74 and an 80 minute CD-R
    const disc = L.disc;
    if (disc) {
      const v = disc.value || 0;
      cells.push(cell(t('ui.bars.disc_image'), [
        { cap: '74 min', val: miRatio(v, CD74, disc.estimate), bar: bar(v, CD74, t('ui.bars.a_74_minute_cd_r')) },
        { cap: '80 min', val: miRatio(v, CD80, disc.estimate), bar: bar(v, CD80, t('ui.bars.an_80_minute_cd_r')) },
      ], [t('ui.bars.the_image_is_estimate_size_verdict', { estimate: est(disc), size: fmtMiB(v), verdict: v > CD80 ? t('ui.bars.too_big_for_a_cd_r') : v > CD74 ? t('ui.bars.fits_an_80_minute_cd_r') : t('ui.bars.fits_either_cd_r') }),
        `limits.disc: ${v} MiB of ${CD74} / ${CD80}${disc.estimate ? ' (estimate from docs/DISC_BUDGET.md)' : ''}`], worst(v / CD80)));
    }
    if (pc) for (const l of plan.limits) if (!SATURN.includes(l.id)) {
      const known = typeof l.value === 'number' && typeof l.max === 'number';
      const text = known ? (l.unit === 'bytes' ? ratio(l.value, l.max, l.estimate) : `${l.estimate ? '~' : ''}${fmtNum(l.value)} / ${fmtNum(l.max)}${l.unit ? ' ' + l.unit : ''}`) : (l.text || t('ui.summary.not_known_yet'));
      cells.push(cell(l.label || l.id, [{ cap: l.unit || '', val: text, bar: known ? bar(l.value, l.max, l.label || l.id) : null }],
        [l.note || '', `limits.${l.id}`], known ? worst(l.value / l.max) : 'fine'));
    }
    clear(root, cells);
    root.hidden = !cells.length;
  }
  ['plan', 'catalog', 'platform'].forEach(ev => store.on(ev, render));
  render();
}

// ---- code space (16 Nov 2026): each engine part's room for code, like the bars above. The plan's code_space (catalog.py
// code_space, estimated from data/codespace.json) gives every part (1ST, the X modules, the libraries, an EFFECT.BIN
// block a switch touches): what the choices' code takes of the room the project's own C leaves free. The fullest four that
// the choices change are shown; a part with no room is red and its tip names what to turn off (the plan's warning for it);
// nothing is turned off for the player. (20 Nov 2026, the user: "Add it to part of an expanded display, along with other
// items that are lower probability of being useful to a person selecting mods, but they should still flag if filled.")
// Everything else - the other engine parts and the scene files the choices add code to (17 Nov 2026) - is in "More",
// collapsed by default; one of them that is full is named in a red line outside it, which opens it.
const CODE_FEW = 4;

function codeCell(u, plan) {
  const level = u.fits === false ? 'over' : u.fill >= AMBER ? 'near' : 'fine';
  const uid = u.code || u.id;                 // (a scene file's unit is DISC/NAME: its name shown)
  const issue = (plan.issues || []).find(x => x.codespace === u.id);
  const val = u.fits === false ? t('ui.codespace.no_room') : ratio(u.taken, u.spare, true);
  const by = (u.by || []).map(i => (store.item(i) || {}).name || i);
  const plain = u.fits === false ? (issue ? issue.text : t('ui.codespace.no_room_tip', { unit: uid, name: u.name }))
    : u.touched ? t('ui.codespace.cell_tip', { unit: uid, name: u.name, taken: fmtBytes(u.taken), spare: fmtBytes(u.spare),
        room: fmtBytes(u.room), largest: fmtBytes(u.largest ?? 0), by: by.join(', ') || t('ui.common.none') })
    : t('ui.codespace.cell_tip_untouched', { unit: uid, name: u.name, spare: fmtBytes(u.spare), room: fmtBytes(u.room) });
  const tech = `code_space.${u.id}${u.layout === 'relinked' ? ' (relinked)' : ''}: takes ${u.taken} of ${u.spare} spare bytes (room ${u.room}, free ${u.free}, largest ${u.largest ?? '?'})`
    + (u.switches.length ? `; switches ${u.switches.join(', ')}` : '') + (u.stuck.length ? `; no place for ${u.stuck.join(', ')}` : '')
    + (u.unknown && u.unknown.length ? `; not measured: ${u.unknown.join(', ')}` : '')
    + ((plan.code_space.stale || []).includes(u.id) ? '; measurement out of date (python -I tools/decomp/codespace.py)' : '')
    + ' (estimate)';
  const el = h('div', { class: 'tcell ' + level + (u.touched ? '' : ' untouched'), tabindex: '0', dataset: { unit: u.id } },
    h('div', { class: 'tcell-title' }, h('span', { class: 'tcode-id' }, uid), ' ', h('span', { class: 'tcode-name' }, u.name)),
    h('div', { class: 'tcell-row' },
      h('div', { class: 'tcell-top' }, h('span', { class: 'tcell-cap' }, t('ui.codespace.spare_used')), h('span', { class: 'tcell-val' }, val)),
      bar(u.fits === false ? Math.max(u.taken, u.spare + 1) : u.taken, u.spare || 1, t('ui.codespace.the_spare_room_of_unit', { unit: uid }))));
  return withTip(el, plain, tech);
}

export function mountCodeBars(root) {
  let more = pref.get('codeMore', false);         // "More": collapsed by default (20 Nov 2026)
  function render() {
    const plan = store.currentPlan();
    const cs = plan && plan.code_space;
    if (!cs || isPC()) return clear(root);                  // PC: no Saturn code space
    // a template whose engine is laid out afresh (Definitive Standalone S1 / S2: the relink; 16 Nov 2026): the bars are
    // the relinked layout's estimate (data/codespace_relinked.json); without that measurement, no bars: the build checks
    // each part's room and names what to turn off
    const relinked = cs.layout === 'relinked';
    if (relinked && !cs.measured) return clear(root, h('div', { class: 'tcode-head' }, h('span', { class: 'tcell-title' }, t('ui.codespace.code_space')),
      withTip(h('span', { class: 'small muted', tabindex: '0' }, t('ui.codespace.relinked')), t('ui.codespace.relinked_tip'),
        "plan.code_space.layout 'relinked' (recipes.layouts): tools/decomp/relink_modules.py's ROOM check at build time")));
    if (!cs.measured) return clear(root, h('div', { class: 'tcode-head' }, h('span', { class: 'tcell-title' }, t('ui.codespace.code_space')),
      h('span', { class: 'small muted' }, t('ui.codespace.not_measured'))));
    const units = cs.units.filter(u => u.kind !== 'scene'), scenes = cs.units.filter(u => u.kind === 'scene');
    const touched = units.filter(u => u.touched), over = units.filter(u => u.fits === false);
    const shown = touched.slice(0, CODE_FEW), rest = units.filter(u => !shown.includes(u));
    const full = u => u.fits === false || (typeof u.fill === 'number' && u.fill >= 1);
    const hidden = [...rest, ...scenes].filter(full);        // full parts in "More": flagged outside it
    const sOver = scenes.filter(u => u.fits === false);
    const note = over.length ? t(over.length === 1 ? 'ui.codespace.n_parts_full_one' : 'ui.codespace.n_parts_full', { count: over.length })
      : touched.length ? t(touched.length === 1 ? 'ui.codespace.n_parts_changed_one' : 'ui.codespace.n_parts_changed', { count: touched.length })
      : t('ui.codespace.nothing_changed');
    const stale = (cs.stale || []).length;
    const toggle = () => { more = !more; pref.set('codeMore', more); render(); };
    const names = hidden.map(u => u.code || u.id);
    clear(root,
      h('div', { class: 'tcode-head' },
        h('span', { class: 'tcell-title' }, t('ui.codespace.code_space')),
        withTip(h('span', { class: 'small tcode-note ' + (over.length ? 'tcode-bad' : 'muted'), tabindex: '0' }, note),
          t(relinked ? 'ui.codespace.relinked_estimate_note' : 'ui.codespace.estimate_note'),
          relinked ? `data/codespace_relinked.json, measured ${cs.made || '?'} (tools/decomp/codespace.py --relinked); 1ST and the effect blocks packed`
            : `data/codespace.json, measured ${cs.made || '?'} (tools/decomp/codespace.py); the plan's code_space`),
        stale ? withTip(h('span', { class: 'badge warn small', tabindex: '0' }, t('ui.codespace.out_of_date')),
          t('ui.codespace.out_of_date_tip', { count: stale }), `stale: ${cs.stale.join(', ')}; python -I tools/decomp/codespace.py`) : null,
        rest.length + scenes.length ? withTip(h('button', { class: 'linkbtn small', type: 'button', 'aria-expanded': String(more), onclick: toggle },
          more ? t('ui.codespace.more_close') : t('ui.codespace.more_open', { count: rest.length + scenes.length })),
          t('ui.codespace.more_tip'), `code_space: ${rest.length} other parts, ${scenes.length} scene files (pref codeMore)`) : null),
      // a full part inside "More" is named here, open or not (the user: "they should still flag if filled")
      hidden.length ? withTip(h('button', { class: 'linkbtn small tcode-flag', type: 'button', onclick: () => { if (!more) toggle(); } },
        hidden.length === 1 ? t('ui.codespace.more_full_one', { names: names[0] }) : t('ui.codespace.more_full', { count: hidden.length, names: names.join(', ') })),
        t('ui.codespace.more_full_tip'), `code_space units in More with fits false or fill >= 1: ${names.join(', ')}`) : null,
      shown.length ? h('div', { class: 'tbars tcode-cells' }, shown.map(u => codeCell(u, plan))) : null,
      more ? h('div', { class: 'tcode-more' },
        rest.length ? h('div', { class: 'tcode-head tcode-sub' }, h('span', { class: 'tcell-title' }, t('ui.codespace.other_parts'))) : null,
        rest.length ? h('div', { class: 'tbars tcode-cells' }, rest.map(u => codeCell(u, plan))) : null,
        scenes.length ? h('div', { class: 'tcode-head tcode-sub' },
          h('span', { class: 'tcell-title' }, t('ui.codespace.scene_files')),
          withTip(h('span', { class: 'small tcode-note ' + (sOver.length ? 'tcode-bad' : 'muted'), tabindex: '0' },
            sOver.length ? t(sOver.length === 1 ? 'ui.codespace.n_scenes_full_one' : 'ui.codespace.n_scenes_full', { count: sOver.length })
              : t(scenes.length === 1 ? 'ui.codespace.n_scenes_changed_one' : 'ui.codespace.n_scenes_changed', { count: scenes.length })),
            t('ui.codespace.scene_files_tip'), `the plan's code_space units of kind 'scene' (touched only; data/codespace.json, tools/decomp/codespace.py DISC/NAME)`)) : null,
        scenes.length ? h('div', { class: 'tbars tcode-cells' }, scenes.map(u => codeCell(u, plan))) : null) : null);
  }
  ['plan', 'catalog', 'platform'].forEach(ev => store.on(ev, render));
  render();
}
