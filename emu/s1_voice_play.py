"""S1's voice clips played on an image (26 Nov 2026). Space-2 trimmed S1's VOICE.DAT to the nine clips its scenes play and
rewrote their tables (docs/SCENARIO_BANKS.md 16.7, byte proof in the build); this checks in the emulator that the game
opens that file and plays a clip from it to its end.

    python -I emu/s1_voice_play.py IMAGE.cue START.state OUT_DIR [--row 49 --entry 4] [--cart none|4mb] [--frames 12000]

START: a field of S1's bank that takes a scene request (emu/own_start.py --scenario s1, on the all-in-one or the S1
Standalone). --row / --entry (default 49 / 4, X1S_RM02's room with the egg, actor 0xE: its talk handler 0x0605E178 calls
the scene's copy of s1_maro_h_06060638(-1); the others: 69/101/132 X1STRI_H, 116 X1RINJIN, 138 X1OBHONJ, 148 X1MARO_H) is
requested there, then every talk target of the room is talked to (emu/npc_visit.py)
until X039 opens a voice file (pcm_open 0x060C0140 sets PCM1_ACTIVE 0x06024600). Checked:
1. the open file (PCM1_FILE 0x060C7394, a GFS handle: one word the file's first sector + 150, the next its size) is an
   image record, and the room's clip table (nine sector offsets in the loaded scene file, found by the clips' spacing)
   reads, at each offset of that record, the original S1 disc's VOICE.DAT clip of the original table (1403 ... 1533)
   byte for byte: the header sector, the data, the pad sector;
2. the clip ends (PCM1_ACTIVE 0 again) after about one of the nine clips' lengths (the header's data length at its rate,
   8-bit mono 22,050 Hz; the nearest is the one played);
3. the game goes on: the talk's cutscene ends and the field loop idles again within 600 frames of the clip's end.
The audio level (mean |sample| a frame) before and while the clip plays is reported, not judged (the room's music plays
too). SYNTHETIC: the entry into the room (a request from another field) and the leader placed beside each target
(npc_visit's); the talk, the clip and its end are the game's. Writes OUT_DIR/report.txt; exit status 0 on PASS."""
import os, sys, struct, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
from paths import WORK
import banks_s1test as t
import npc_visit
from iso import Iso

ACTIVE, PFILE = 0x06024600, 0x060C7394
ORIG = (1403, 1414, 1431, 1450, 1459, 1476, 1493, 1512, 1533)       # S1 VOICE.DAT's clip table (every voice scene's)
S1_DISC = os.environ.get('SF3_S1_DISC') or os.path.join(WORK, '..', 'SF3Sync', 'MK-81383_V1.001.bin')


def clip_span(iso, lba):
    """(sectors, data length, sample rate) of the clip whose header sector is at lba: header, data, one pad sector. The
    header: u32 data length, u32 channels (1), u32 bits (8), the rate as an 80-bit float (AIFF's: 0x400DAC44... = 22,050 Hz)"""
    hd = iso.read(lba, 22)
    n = struct.unpack('>I', hd[:4])[0]
    e, m = struct.unpack('>HQ', hd[12:22])
    return 2 + (n + 2047) // 2048, n, m * 2.0 ** ((e & 0x7FFF) - 16383 - 63)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cue'); ap.add_argument('start'); ap.add_argument('out')
    ap.add_argument('--row', type=int, default=49); ap.add_argument('--entry', type=int, default=4)
    ap.add_argument('--cart', default='4mb', choices=('none', '4mb'))
    ap.add_argument('--frames', type=int, default=12000)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    lines = []
    def say(s):
        lines.append(s); print(s, flush=True)
    def done(ok):
        say('PASS' if ok else 'FAIL')
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
        sys.exit(0 if ok else 1)
    img = Iso(os.path.splitext(a.cue)[0] + ' (Track 1).bin')
    recs = list(img.walk())
    orig = Iso(S1_DISC)
    ov = next(e for e in orig.walk() if e['name'] == 'VOICE.DAT')
    from libretro_host import Host, POKE_CORE, PAD
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': t.CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_'), audio=True)
    h.load_game(a.cue)
    h.load_state(open(a.start, 'rb').read()); h.run(2)
    for f in range(0, 2000, 20):                     # the request, at the first frame the field takes one (own_start's way)
        cand = h.state_bytes()
        t.request(h, a.row, a.entry); h.buttons = set(); h.run(3)
        if t.taken(h): break
        h.load_state(cand); h.buttons = {PAD['B']}; h.run(3); h.buttons = set(); h.run(17)
    else:
        say('no frame where the field takes a request'); done(False)
    say(f'SYNTHETIC: row {a.row} entry {a.entry} requested {f} frames after {os.path.basename(a.start)}')
    st, clip, level, inroom, table = npc_visit.Visit(), None, [], None, None
    h.audio = []
    for f in range(a.frames):
        npc_visit.step(h, f, st)
        h.run(1)
        w = t.where(h)
        if inroom is None and w and w[1] == a.row:
            inroom = f; say(f'frame {f}: in row {a.row} (table {w[0]:08X})')
        pcm = b''.join(h.audio); h.audio = []
        if pcm:
            s = struct.unpack(f'<{len(pcm) // 2}h', pcm)
            level.append((f, sum(abs(x) for x in s) / len(s)))
        act = h.read(ACTIVE, 1)[0]
        if clip is None and act and inroom is not None:
            hd = h.r32(PFILE)
            words = [h.r32(hd + 4 * k) for k in range(32)] if 0x06000000 <= hd < 0x06100000 else []
            ram = h.read(0x0605E000, 0x12000)
            clip = dict(start=f, handle=hd, words=words, ram=ram, talks=len(st.log))
            say(f'frame {f}: X039 opened a voice file (handle {hd:08X}: ' + ' '.join(f'{x:X}' for x in words[:16]) + ')')
        if clip is not None and 'end' not in clip and not act:
            clip['end'] = f
            say(f'frame {f}: the clip ended ({f - clip["start"]} frames)')
        if clip is not None and 'end' in clip and not clip.get('idle') and npc_visit.is_idle(h): clip['idle'] = f
        if clip is not None and 'end' in clip and (clip.get('idle') or f - clip['end'] >= 600): break
    h.screenshot(os.path.join(a.out, 'end.png'))
    if clip is None:
        say(f'no voice clip opened in {a.frames} frames (in the room from frame {inroom}); visits: {st.summary()}'); done(False)
    ok = True
    # 1. the file and the clips
    rec = None
    for k in range(len(clip['words']) - 1):
        for e in recs:
            if clip['words'][k] == e['lba'] + 150 and clip['words'][k + 1] == e['size']: rec = e; break
        if rec: break
    if not rec:
        say('the handle names no record of the image (first sector + 150, size)'); done(False)
    say(f'the open file: {rec["name"]} (id {rec["dirindex"]}, sector {rec["lba"]}, {rec["size"]} bytes)')
    d = [ORIG[i + 1] - ORIG[i] for i in range(8)]
    ws = struct.unpack(f'>{len(clip["ram"]) // 4}I', clip['ram'])
    base = next((i for i in range(len(ws) - 8) if ws[i] < 0x10000 and all(ws[i + j + 1] - ws[i + j] == d[j] for j in range(8))), None)
    if base is None:
        say('no clip table (nine offsets spaced as the original\'s) in the loaded scene file'); done(False)
    tab = ws[base:base + 9]
    say(f'the room\'s clip table at {0x0605E000 + 4 * base:08X}: ' + ', '.join(map(str, tab)))
    want = []
    for k in range(9):
        span, n, rate = clip_span(orig, ov['lba'] + ORIG[k])
        same = img.read(rec['lba'] + tab[k], span * 2048) == orig.read(ov['lba'] + ORIG[k], span * 2048)
        want.append(n / rate * 59.94)
        ok &= same
        say(f'  clip {k}: offset {tab[k]} on the image, {ORIG[k]} on the S1 disc, {span} sectors, {n} bytes at {rate:.0f} Hz '
            f'({want[-1]:.0f} frames): ' + ('the same bytes' if same else 'DIFFERENT'))
    # 2. the clip's end and length
    if 'end' not in clip:
        say('the clip never ended'); done(False)
    frames = clip['end'] - clip['start']
    k = min(range(9), key=lambda i: abs(want[i] - frames))
    fit = 0.85 * want[k] - 10 <= frames <= 1.15 * want[k] + 30
    ok &= fit
    say(f'played {frames} frames (X039 open to close): nearest clip {k}, {want[k]:.0f} frames of data' + ('' if fit else ' (OUT OF RANGE)'))
    # 3. the field goes on: the talk's cutscene ends after the clip's wait (export 2) and the field loop idles again
    say(f'after the clip: the field idle again ' + (f'{clip["idle"] - clip["end"]} frames after its end' if clip.get('idle') else 'NOT within 600 frames'))
    ok &= bool(clip.get('idle'))
    before = [v for fr, v in level if clip['start'] - 120 <= fr < clip['start']]
    during = [v for fr, v in level if clip['start'] <= fr < clip['end']]
    say(f'audio, mean |sample| a frame: {sum(before) / max(1, len(before)):.0f} in the 2 s before, {sum(during) / max(1, len(during)):.0f} while it played')
    say('visits: ' + str(st.summary()))
    done(ok)


if __name__ == '__main__':
    main()
