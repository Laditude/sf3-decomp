export const version = 1;
// the stub's page module: every point says its name; config.pc draws its rows in its own markup (a stand-in for pcapp's), marks the page's cursor row
// (ctx.selected) and moves it on a click (ctx.select)
export function mount(point, element, ctx) {
  if (point !== 'config.pc') { element.textContent = 'stub ' + point; return; }
  for (const r of ctx.rows) {
    const el = document.createElement('div');
    el.className = 'stubrow' + (ctx.selected === r.key ? ' sel' : '');
    el.dataset.key = r.key;
    el.textContent = 'stub row ' + r.label;
    el.style.cssText = 'padding:6px;border-bottom:1px solid #888;' + (ctx.selected === r.key ? 'background:#fc0;color:#000' : '');
    el.onclick = () => ctx.select(r.key);
    element.append(el);
  }
}
