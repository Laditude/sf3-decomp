// Step 5, "Test-play": the image the last build made (Play, Jump to a battle or scene, Check it boots) and the images the
// builder has made before. The emulator is set in Settings.

import { h, clear, icon } from '../dom.js';
import { store } from '../store.js';
import { api } from '../api.js';
import { playButtons } from '../pages/testplay.js';

export function mountPlay(page) {
  const root = h('section', { class: 'panel wiz-one', 'aria-labelledby': 'pl-h1' });
  page.append(h('div', { class: 'wiz-cols one-col' }, root));
  let made = null;

  function render() {
    const j = store.job, img = j && j.status === 'done' && j.result && j.result.image;
    clear(root,
      h('h3', { class: 'gold', id: 'pl-h1' }, 'The image you just built'),
      img ? h('div', { class: 'sum-block' }, h('code', null, img), h('div', null, playButtons(img, { small: false })))
        : h('p', { class: 'muted' }, 'Nothing built in this session yet. Build an image in Step 4, or pick one the builder made earlier below.'),
      h('h3', { class: 'gold' }, 'Images the builder made'),
      made === null ? h('p', { class: 'muted' }, 'Looking...') :
        !made.length ? h('p', { class: 'muted' }, 'None yet.') :
        h('div', { class: 'table-wrap' }, h('table', { class: 'list' },
          h('thead', null, h('tr', null, h('th', null, 'Image'), h('th', null, 'Built'), h('th', null, 'Test-play'))),
          h('tbody', null, made.map(b => h('tr', null, h('td', null, b.image), h('td', null, (b.built || '').replace('T', ' ')), h('td', null, playButtons(b.image_path))))))),
      h('p', { class: 'small muted' }, icon('info'), ' The emulator these buttons start is set on the ', h('a', { href: '#settings' }, 'Settings'), ' tab.'));
  }
  async function load() { try { made = (await api.builds()).builds.filter(b => b.image_ok); } catch (e) { made = []; } render(); }
  store.on('job', j => { if (j && j.status === 'done') load(); });
  render();
  return { onShow: load };
}
