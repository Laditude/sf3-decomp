"""S1's and S2's ending scenes in the Synchronology (4 Dec 2026; the owner, 20 Nov: "Only S3 ending FMV would be played during
Synchronology campaign"; docs/SYNC_BATTLES.md "Choices the plan doesn't settle" 8).

    python -I emu/sync_ending_check.py IMAGE.cue OUT --s1-state STATE --s2-state STATE [--frames 60000] [--static-only]

Static: the image's directory: every X1ENDING file and film file (CPK, EDCPK) with its id and size; S1's built X1ENDING clip
table (0x060610E4, 32 pairs: a first id of -1 = no clip) and S2's (0x06061498: pairs of (start sector, end mark) into file 0x78,
read by X049; S2's own disc has EDCPK.DAT at id 0x78).
Dynamic (SYNTHETIC: the jump to the ending scene, from a field state the game produced, as emu/s1_ending_films.py; what follows
is the game's own code): STATE of emu/sync_run.py's run in the bank's field (S1: switch_03.state; S2: switch_02.state): the scene
(5 in S1, 6 in S2) requested; every frame the movie player's work area (X049: mode 0x0604F390, state 0x0604F39C) is read; the
report lists each start of the player (mode 1) with its file handle's words, and the frame the scene was left. PASS when no clip
started in either ending. Writes OUT/report.txt."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
for _d in ('disc', 'text', 'data'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
import banks_s1test as T

MVP_MODE, MVP_STATE, MVP_FILE = 0x0604F390, 0x0604F39C, 0x0604F3A4
S1_TABLE, S2_TABLE = 0x060610E4, 0x06061498
BASE = 0x0605E000


def static(cue, say):
    import x5lib
    from iso import Iso
    iso, files = x5lib.disc_files(x5lib.track1(cue))
    say(f'image {cue}: {len(files)} directory entries')
    ok = True
    for f in files:
        n = f['name'].upper()
        if n.endswith('CPK') or n.startswith('EDCPK') or 'X1ENDING' in n or n.endswith('END.DAT'):
            say(f'  id {f["dirindex"]:#06x} {f["name"]} {f["size"]:,} bytes (lba {f["lba"]})')
    for f in files:
        if 'X1ENDING' not in f['name'].upper(): continue
        d = iso.read(f['lba'], f['size'])
        for nm, at in (('S1 layout', S1_TABLE), ('S2 layout', S2_TABLE)):
            o = at - BASE
            if o + 16 <= len(d):
                say(f'  {f["name"]} {nm} at {at:08X}: ' + ' '.join(f'{x:08X}' for x in struct.unpack_from('>6I', d, o)))
    return ok


def ending(cue, state, scene, bank, frames, out, tag, say, cart='none'):
    h = T.host(cue, cart)
    h.load_state(open(state, 'rb').read()); h.run(2)
    T.request(h, scene, 1)
    say(f'{tag}: SYNTHETIC: scene {scene} entry 1 requested from {os.path.basename(state)} (bank {bank})')
    starts, last, left, seen = [], None, 0, False
    prev_mode = 0
    f = 0
    for f in range(frames):
        h.buttons = set(); h.run(1)
        w = T.where(h)
        if w and w[1] != last:
            say(f'  frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]}'); last = w[1]
        if w and w[1] == scene: seen = True; left = 0
        elif seen and w and w[1] != scene:
            left += 1
            if left > 300: break
        mode = h.r32(MVP_MODE)
        if mode == 1 and prev_mode != 1:
            hd = h.r32(MVP_FILE)
            words = [h.r32(hd + 4 * k) for k in range(8)] if 0x06000000 <= hd < 0x06100000 else []
            starts.append(f)
            say(f'  frame {f}: the movie player started (handle {hd:08X}: ' + ' '.join(f'{x:08X}' for x in words) + ')')
            try: h.screenshot(os.path.join(out, f'{tag}_clip_{f}.png'))
            except Exception: pass
        prev_mode = mode
        if f % 10000 == 0 and f:
            try: h.screenshot(os.path.join(out, f'{tag}_{f}.png'))
            except Exception: pass
    say(f'{tag}: scene {scene} left after {f} frames; {len(starts)} starts of the movie player; now {T.where(h)}')
    return starts, seen, f


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--s1-state'); ap.add_argument('--s2-state')
    ap.add_argument('--frames', type=int, default=60000)
    ap.add_argument('--static-only', action='store_true')
    a = ap.parse_args()
    cue = a.image if a.image.endswith('.cue') else a.image + '.cue'
    os.makedirs(a.out, exist_ok=True)
    lines = []

    def say(t):
        lines.append(t); print(t, flush=True)
    static(cue, say)
    ok = True
    if not a.static_only:
        for tag, st, sc, bk in (('S1', a.s1_state, 5, 1), ('S2', a.s2_state, 6, 2)):
            if not st: continue
            starts, seen, f = ending(cue, st, sc, bk, a.frames, a.out, tag, say)
            good = seen and not starts and f < a.frames - 1
            say(('ok    ' if good else 'FAIL  ') + f'{tag}\'s ending scene {sc} ran ({seen}), left after {f} frames, with no film ({len(starts)} starts)')
            ok = ok and good
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
