"""S1's ending films on a Definitive Standalone S1 image (the film-ending-s1 item, 23 Nov 2026; docs/SCENARIO_BANKS.md 13.3).

    python -I emu/s1_ending_films.py IMAGE.cue BASE.state [--cart none|4mb] [--out DIR] [--entry N] [--frames N] [--cut-table]

BASE.state is a state of the image where the field takes a scene request (emu/banks_s1test.py boot, then base: a state
the game itself produced, the new game's first scenes played). The script requests X1ENDING (S1 scene 5, entry --entry)
as banks_s1test.request does: SYNTHETIC, the jump into the ending scene (the story's own way there is the last battle
and the scenes after it); what follows is the game's own code. Every frame it reads X1ENDING's clip index (0x060610DC),
the movie player's work area (X049: mode 0x0604F390, state 0x0604F39C, the opened file's handle 0x0604F3A4) and logs, per
clip: the table's file id and parameter, the frame the player started and ended, the handle's words matched against the
image's END<n> files (start sector / size), and screenshots in the middle of the clip. --cut-table writes -1 at the
table's first id after the scene loads: the item-off image's data (tools/decomp/banks_build.py end_table_link), to see the
ending skip its clips. Results: DIR/report.txt, DIR/clip_NN.png."""
import os, sys, struct, argparse, hashlib, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
import banks_s1test as t

IDX = 0x060610DC                  # X1ENDING's clip index
TABLE = 0x060610E4                # (file id, parameter) pairs
MVP_MODE, MVP_STATE, MVP_FILE = 0x0604F390, 0x0604F39C, 0x0604F3A4


def end_files(cue):
    import x5lib
    iso, files = x5lib.disc_files(x5lib.track1(cue))
    return {f['dirindex']: (f['name'], f['lba'], f['size']) for f in files}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('state')
    ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    ap.add_argument('--out', default=os.path.join(t.OUT, 'ending_films'))
    ap.add_argument('--entry', type=int, default=1)
    ap.add_argument('--scene', type=int, default=5)
    ap.add_argument('--frames', type=int, default=90000)
    ap.add_argument('--cut-table', action='store_true')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    files = end_files(a.image)
    h = t.host(a.image, a.cart)
    h.load_state(open(a.state, 'rb').read()); h.run(2)
    t.request(h, a.scene, a.entry)
    lines = [f'image {a.image}; base {a.state}; SYNTHETIC: scene {a.scene} entry {a.entry} requested from the base']
    cur, seen, last_scene, left, clip = -1, None, None, 0, None
    cuts = False
    clips = []
    for f in range(a.frames):
        h.buttons = set()
        h.run(1)
        w = t.where(h)
        if w and w[1] != last_scene:
            lines.append(f'frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]}'); print(lines[-1], flush=True)
            last_scene = w[1]
        if w and w[1] == a.scene:
            left = 0
            if a.cut_table and not cuts and h.r32(TABLE) not in (0, 0xFFFFFFFF) and h.r32(IDX) < 33:
                h.write(TABLE, b'\xFF\xFF\xFF\xFF'); cuts = True
                lines.append(f'frame {f}: table first id cut to -1 (the item-off data)')
        elif w and w[1] != a.scene and last_scene is not None and f > 60:
            left += 1
            if left > 600: break
        mode, state = h.r32(MVP_MODE), h.r16(MVP_STATE)
        if w and w[1] == a.scene:
            idx = h.r32(IDX)
            if idx != cur and 0 <= idx < 40:
                cur = idx
                fid, par = h.r32(TABLE + 8 * idx), h.r32(TABLE + 8 * idx + 4)
                clip = dict(idx=idx, id=fid, par=par, name=files.get(fid, ('?',))[0], call=f, start=None, end=None, shots=0)
                clips.append(clip)
            if clip and clip['start'] is None and mode == 1:
                clip['start'] = f
                hd = h.r32(MVP_FILE)
                words = [h.r32(hd + 4 * k) for k in range(12)] if 0x06000000 <= hd < 0x06100000 else []
                nm, lba, size = files.get(clip['id'], ('?', 0, 0))
                clip['handle'] = f'{hd:08X} ' + ' '.join(f'{x:08X}' for x in words)
                clip['handle_match'] = [k for k, x in enumerate(words) if x in (lba, size, size // 2048, lba + 150)]
            if clip and clip['start'] is not None and clip['end'] is None:
                age = f - clip['start']
                if age in (150, 400) and clip['shots'] < 2:
                    try: h.screenshot(os.path.join(a.out, f'clip_{clip["idx"]:02d}_{age}.png')); clip['shots'] += 1
                    except Exception: pass
                if mode == 3 or state == 2:
                    clip['end'] = f
    for c in clips:
        nm, lba, size = files.get(c['id'], ('?', 0, 0))
        lines.append(f'clip {c["idx"]:2d}: id {c["id"]:#x} param {c["par"]} = {nm} (lba {lba}, {size} bytes); called at {c["call"]}, '
                     f'player started {c["start"]}, ended {c["end"]}; handle {c.get("handle")} matches words {c.get("handle_match")}')
    lines.append(f'{len(clips)} table entries reached; {sum(1 for c in clips if c["end"])} clips played to their end; run ended at frame {f}: {t.where(h)}')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('\n'.join(lines[-8:]))


if __name__ == '__main__':
    main()
