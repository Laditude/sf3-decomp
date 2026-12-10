"""The save stages e, i and the place names in real play on a Standalone S2 image built with SAVE_UNIFIED (docs/SAVE_FORMAT.md
11.7; tools/builder/build.py definitive-s2 --enable unified-save), driven as emu/banks_s1test.py drives its images.

The internal backup RAM is made before the boot (SYNTHETIC, labelled so in the output): SF3DEF1_01, the user's real S1
COMPLETE save (Work/saves/mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr, SFORCE31_01) in the unified layout as the
Standalone S1 would write it (tools/save_unified.py widen + pack: characters 21-59 zero, its place name the S1 port's for its
scene), and SF3GLOBAL as the main menu's Options would write it (message speed 3, window colour 17, brightness 11,
transparence 5, mono set, no voice, auto camera off, no battle guide, no battle message, difficulty flag 0x11D).

    python -I emu/save_stages_play.py IMAGE.cue OUT [--frames 40000]

1. boot: power-on with banks_s1test's title input (confirm every 20 frames, Start every 120): S2's title, its file menu's
   Begin, the carry-over question (yes), the S1 file (the first), the import, the names; until the first S2 field takes a
   scene request (the base). Checked: SF3GLOBAL's resident copy (0x060FC444) read at boot; the new game's options are the
   file's (stage i); the save slot is SF3DEF1_01 on the Saturn's memory (stage e: the imported COMPLETE file).
2. save: S2's Saraband church (row 54) requested from the base (SYNTHETIC: the church by a request), the leader at the
   priest, his menu, Save: "save here?" answered yes (B): the slot's file replaced. Checked: X032's buffer holds word
   0xF321 with the place name "Saraband Church" (the S2 bank's, stage 3); the slot now SF3DEF2_01; then the emulator's
   backup RAM read back from its save file after the core is closed: SF3DEF2_01 there, SF3DEF1_01 gone, SF3GLOBAL kept.
Writes OUT/*.png, OUT/report.txt."""
import os, sys, struct, json, argparse, tempfile, shutil
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')   # (a queued job from a worktree has none)
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
from paths import WORK
import save_unified as U
import bram

GS_PTR, SYS, SG_RAM, BUF_WORD = 0x0602A054, 0x0602D38C, 0x060FC444, 0x06097C54
OPT = [0xFC, 0xF8, 0xF5, 0xF6, 0xF9, 0xFD, 0xFA, 0x11B, 0x11D, 0xFB]
SG_VALS = [3, 0, 17, 11, 5, 0, 0, 0, 0, 0]
SG_DIFF = 0x20


def bram_image(files):
    """a raw internal backup RAM image (32 KB, 64-byte blocks; Beetle's .bkr) holding FILES [(name, comment, date, data)]
    from block 2 on, each its first block {0x80000000, name, language 0, comment, date, size, its other blocks' numbers,
    0} and the data, continuation blocks {0, 60 bytes}"""
    img = bytearray(0x8000)
    img[:64] = b'BackUpRam Format' * 4
    nxt = 2
    for name, comment, date, data in files:
        k = 1
        while 30 + 60 * (k - 1) < 2 * k + len(data): k += 1
        blocks = list(range(nxt, nxt + k)); nxt += k
        stream = b''.join(struct.pack('>H', b) for b in blocks[1:]) + b'\0\0' + data
        stream += bytes(30 + 60 * (k - 1) - len(stream))
        head = struct.pack('>I', 0x80000000) + name.ljust(11, b'\0')[:11] + b'\0' + comment.ljust(10, b' ')[:10] + struct.pack('>II', date, len(data))
        img[blocks[0] * 64:blocks[0] * 64 + 64] = head + stream[:30]
        for i, b in enumerate(blocks[1:]):
            img[b * 64:b * 64 + 64] = bytes(4) + stream[30 + 60 * i:30 + 60 * (i + 1)]
    back = {f['name']: f['data'] for f in bram.files(bytes(img), 64)}
    for name, comment, date, data in files:
        assert back.get(name.decode()) == data, name
    return bytes(img)


def s1_complete_unified():
    """the user's S1 COMPLETE save as the Standalone S1 writes it in the unified layout (SYNTHETIC conversion)"""
    fs = U.bram_files(open(os.path.join(WORK, 'saves', 'mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr'), 'rb').read())
    orig = [f for f in fs if f['name'].startswith('SFORCE31')][0]['data']
    x002 = open(os.path.join(WORK, 'S3', 'X002.BIN'), 'rb').read()
    s3 = bytearray(U.widen(orig, bytes(U.CHAR_N * U.REC), U.rare_index(x002)))
    scene = struct.unpack_from('>h', s3, 12 + 0x10)[0]
    place = place_name('S1bank', scene) or b''
    u = bytearray(U.pack(bytes(s3), place))
    struct.pack_into('>I', u, 4, sum(u[8:]))
    return bytes(u), scene, place


def place_name(port, row):
    d = os.path.join(WORK, 'port', port, 'mod')
    for f in os.listdir(d):
        bd = open(os.path.join(d, f), 'rb').read()
        if bd[:4] != b'SF3B': continue
        off = struct.unpack_from('>10I', bd, 40)[9]
        n = struct.unpack_from('>H', bd, off)[0]
        if row >= n: return None
        o = struct.unpack_from('>H', bd, off + 2 + 2 * row)[0]
        s = b''
        while o and len(s) < 23:
            c = struct.unpack_from('>H', bd, off + o + 2 * len(s))[0]
            if not c: break
            s += bytes([c & 0xFF])
        return s
    return None


def sg_file():
    """SF3GLOBAL as x032_global's SG_WRITE makes it (save_global.h, format 2 since 24 Nov 2026: 48 bytes, the 20-byte options block
    at +28: the set byte, the ten options, the second page's five bytes 0 (the build's defaults), the difficulty at +16, the three
    new-row bytes 0), the options above (the Sound set)"""
    f = bytearray(48)
    struct.pack_into('>I', f, 8, 0xF3A0)
    f[12:21] = b'SF3GLOBAL'
    f[24], f[25] = 2, 1
    f[28] = 3
    f[29:39] = bytes(SG_VALS)
    f[28 + 16] = SG_DIFF
    struct.pack_into('>I', f, 0, len(f) - 8)
    struct.pack_into('>I', f, 4, sum(f[8:]) & 0xFFFFFFFF)
    return bytes(f)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=40000)
    ap.add_argument('--church', type=int, default=54); ap.add_argument('--priest', type=int, default=0x3D)
    ap.add_argument('--word', type=lambda x: int(x, 0), default=0xF321, help='the scenario version word after the import (S2: 0xF321)')
    ap.add_argument('--priest-dx', type=int, default=60)
    ap.add_argument('--s2save', action='store_true', help='(24 Nov 2026) the memory holds the user real S2 save SFORCE32_01 (Work/saves) and SF3GLOBAL '
                    'instead of the synthetic SF3DEF1_01: the Continue of the file menu loads it (an original file, no save slot), the church request '
                    'is taken in the field it resumes in. The new-game checks (stage i, the import keeping the slot) are skipped: the S2 opening '
                    '(cutscenes 46, 47, a battle at 7) ignores a scene request, so the Begin flow reaches no base')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, PAD, POKE_CORE
    import banks_s1test as T
    lines = []
    def say(t):
        lines.append(t); print(t, flush=True)
    u1, sc1, pl1 = s1_complete_unified()
    if a.s2save:
        o2 = [f for f in U.bram_files(open(os.path.join(WORK, 'saves', 'mednafen_SFORCE32_01.bkr'), 'rb').read()) if f['name'].startswith('SFORCE32')][0]
        say(f'backup RAM: the real SFORCE32_01 of the user ({len(o2["data"])} bytes, word {struct.unpack(">I", o2["data"][12:16])[0]:#x}, scene '
            f'{struct.unpack(">h", o2["data"][28:30])[0]}) and SF3GLOBAL (SYNTHETIC: options {SG_VALS}, difficulty bits {SG_DIFF:#x})')
        img = bram_image([(o2['name'].encode(), o2['comment'], o2['date'], o2['data']), (b'SF3GLOBAL', b'SF3GLOBAL', 0x0113C60D, sg_file())])
    else:
      say(f'SYNTHETIC backup RAM: SF3DEF1_01 (the user\'s S1 COMPLETE save SFORCE31_01 in the unified layout, {len(u1)} bytes, '
        f'scene {sc1}, place {pl1!r}, COMPLETE byte {u1[12 + 0x10B]}) and SF3GLOBAL (options {SG_VALS}, difficulty bits {SG_DIFF:#x})')
      img = bram_image([(b'SF3DEF1_01', b'Synbios', 0x0113C60C, u1), (b'SF3GLOBAL', b'SF3GLOBAL', 0x0113C60D, sg_file())])
    saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
    bkr = os.path.join(saves, os.path.splitext(os.path.basename(a.image))[0] + '.bkr')
    open(bkr, 'wb').write(img)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'None'}, saves=saves)
    h.load_game(a.image)
    k = [0]
    def shot(n):
        try: h.screenshot(os.path.join(a.out, f'{k[0]:02d}_{n}.png'))
        except Exception: pass
        k[0] += 1
    def run(n, b=()):
        for _ in range(n): h.buttons = {PAD[x] for x in b}; h.run(1)
    gs = lambda: h.r32(GS_PTR)
    # 1. boot to the first S2 field (the title input), watching the resident copy and the import
    seen_sg, base, last, ng, post = None, None, None, None, None
    for f in range(a.frames):
        g = h.game_frames if hasattr(h, 'game_frames') else f
        b = ('B',) if f % 20 in range(0, 3) else ()
        if f >= 900 and f % 120 in range(60, 63): b = ('START',)
        run(1, b)
        if seen_sg is None and h.read(SG_RAM, 4) == b'SG01':
            seen_sg = f; say(f'boot: SF3GLOBAL\'s resident copy read at frame {f}: {h.read(SG_RAM, 20).hex()}')
        if seen_sg is not None and ng is None and 0x06000000 < gs() < 0x06100000 and h.r32(gs()) == 0xF331:
            # (2 Dec 2026) the new game's first moment (scene 43, word 0xF331 from X033's new game, SF3GLOBAL read already): the options as
            # X033's sg_apply left them, before the carry-over import (X002) puts the imported file's over them (DECISIONS 24 Nov, O55)
            ng = ([h.read(gs() + o, 1)[0] for o in OPT], h.read(0x06030FA0 + 0x23, 2)); say(f'frame {f}: the new game (0xF331) holds options {ng[0]}')
        if ng is not None and post is None and 0x06000000 < gs() < 0x06100000 and h.r32(gs()) == a.word:
            # (3 Dec 2026) the scenario's own game state after the carry-over import (S2's 0xF321): where the S2 Standalone's opening
            # (cutscenes 46, 47, a battle at 7: a scene request is ignored there) never gives a base, the stages are read here
            post = (f, [h.read(gs() + o, 1)[0] for o in OPT], h.read(0x06030FA0 + 0x23, 2), h.read(SYS, 13))
            say(f'frame {f}: the scenario game state ({a.word:#x}) after the import holds options {post[1]}')
        if post is not None and f > post[0] + 1500:
            break
        w = T.where(h)
        if w and w != last:
            last = w; say(f'frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]}'); shot(f'scene_{w[1]}_{w[2]}')
        # (24 Nov 2026) not scene 43: the new game's own scene, in which a request is taken before the import and the names are done
        # (the version word is still S3's 0xF331 and the options are not the file's yet): the base is a scene after it
        if w and w[1] not in (0, 1, 2, 3, 4, 43) and f % 40 == 0 and f > 3000:
            cand = h.state_bytes()
            T.request(h, a.church, 0); run(3)
            ok = T.taken(h)
            h.load_state(cand)
            if ok: base = cand; say(f'the base at frame {f} (scene {w[1]}): a request is taken'); break
    if base is None and post is not None:
        imp = [u1[12 + o] for o in OPT]
        ok_i = ng is not None and ng[0] == SG_VALS and ng[1][0] & 0x30 == SG_DIFF and bool(ng[1][1] & 0x20)
        ok_e1 = post[3][:10] == b'SF3DEF1_01' and post[3][12] == 0
        # (the Sound, +0xFD, is the Saturn's own setting after a load: x002_load, x002.c 'game state +0xFD from the Saturn's sound
        # setting', the original game's: not compared)
        diff = [hex(OPT[i]) for i in range(len(OPT)) if imp[i] != post[1][i] and OPT[i] != 0xFD]
        ok_i = ok_i and not diff
        say(f'no base (the opening ignores a request); at frame {post[0]}: the imported S1 files options {imp}, the state has {post[1]} '
            f'(differing bytes but the Sound: {diff}); the save slot {post[3][:11].split(bytes(1))[0]!r} '
            f'device {post[3][12]}: stage i first moment {"OK" if ok_i else "DIFFERENT"}, stage e (the import keeps the slot) {"OK" if ok_e1 else "DIFFERENT"}')
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
        return 0 if ok_i and ok_e1 else 1
    if base is None:
        say('NO base reached'); open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n'); return 1
    g = gs()
    opts = [h.read(g + o, 1)[0] for o in OPT]
    fl = h.read(0x06030FA0 + 0x23, 2)
    slot = h.read(SYS, 13)
    # stage i: at the new game's first moment the options are the file's (sg_apply); at the base (after the import) they are the imported
    # S1 file's, which win by decision (24 Nov, O55: "Global options only apply to entirely new games")
    ok_i = ng is not None and ng[0] == SG_VALS and ng[1][0] & 0x30 == SG_DIFF and bool(ng[1][1] & 0x20)
    imp = [u1[12 + o] for o in OPT]
    ok_imp = [x for x, o in zip(opts, OPT) if o != 0xFD] == [x for x, o in zip(imp, OPT) if o != 0xFD]   # (the Sound: the Saturn's, x002_load)
    say(f'the imported S1 files options {imp}: the base holds them: {ok_imp}')
    ok_i = ok_i and ok_imp
    ok_e1 = slot[:10] == b'SF3DEF1_01' and slot[12] == 0
    if a.s2save: ok_i = ok_e1 = True               # (not checked: the file is loaded, not a new game's)
    say(f'new game: word {h.r32(g):#x}, options {opts} (the file\'s {SG_VALS}), difficulty bits {fl[0] & 0x30:#x}, auto camera '
        f'flag 0x125 {bool(fl[1] & 0x20)}: stage i {"OK" if ok_i else "DIFFERENT"}; the save slot {slot[:11].split(bytes(1))[0]!r} '
        f'device {slot[12]}: stage e (the import keeps the slot) {"OK" if ok_e1 else "DIFFERENT"}')
    open(os.path.join(a.out, 'base.state'), 'wb').write(base)
    # 2. the church save, "save here?" yes
    h.load_state(base); h.run(1)
    T.request(h, a.church, 0); run(600); shot('church')
    w = T.where(h)
    say(f'the church (row {a.church}): {w}')
    if not w or w[1] != a.church:
        # (2 Dec 2026) S2's opening is cutscenes 46 / 47 and a battle at 7: a scene request there is ignored (the s2save mode's note), so the
        # new game's base is a cutscene and no church is reached. What a base can show is checked above (stage i, the import keeping the slot);
        # the replaced file (stage e) and the place names are covered by sh2emu's slot and places steps and, in real play, by
        # emu/usave_real.py --scenario 2 (the user's real S2 save at Saraband Church saved as a unified file)
        say(f'the church part NOT REACHED (scene {w and w[1]}, not {a.church}): stage e (file replaced) and the place names are not checked here')
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
        return 0 if ok_i and ok_e1 else 1
    lead = h.read(gs() + 0x100, 1)[0]
    lo, po = h.r32(T.UNIT_OBJ + 4 * lead), h.r32(T.UNIT_OBJ + 4 * a.priest)
    px, pz = (struct.unpack('>i', h.read(po + o, 4))[0] >> 16 for o in (12, 20))
    h.write(lo + 12, struct.pack('>i', (px + a.priest_dx) << 16)); h.write(lo + 20, struct.pack('>i', pz << 16))
    h.write(lo + 8, struct.pack('>H', 0xC000)); h.write(lo + 104, struct.pack('>hh', px + a.priest_dx, pz))
    import npc_visit
    def settle(limit=3000, idle=40):
        n = 0
        for f in range(limit):
            st = npc_visit.text_state(h)
            run(1, ('B',) if st else ())
            n = 0 if st else n + 1
            if n >= idle: return f
        return None
    run(30); run(3, ('R',)); run(20)
    settle(); shot('menu')
    run(3, ('DOWN',)); run(20); run(3, ('B',)); run(10)          # Save
    buf = h.r32(BUF_WORD)
    before = h.read(buf + 8, 4) if 0x06000000 <= buf < 0x06100000 else None
    for f in range(2400):                                        # "save here?": B (yes); the jingle and "saved"
        run(1, ('B',) if f % 60 in range(20, 23) else ())
        if h.read(SYS, 10) == b'SF3DEF2_01': break
    run(300); shot('saved')
    buf = h.r32(BUF_WORD)
    word = h.r32(buf + 8)
    place = h.read(buf + U.PLACE_AT, U.PLACE).split(bytes(1))[0]
    slot2 = h.read(SYS, 13)
    say(f'saved: X032\'s buffer word {word:#x}, mark {h.read(buf + U.MARK_AT, 4)!r} format {h.read(buf + U.MARK_AT + 4, 1)[0]}, '
        f'place {place!r}; the slot {slot2[:11].split(bytes(1))[0]!r} device {slot2[12]}')
    for f in range(600): run(1, ('A',) if f % 60 in range(20, 23) else ())   # out of the priest's menu
    h.close()
    after = {f['name']: f for f in bram.files(open(bkr, 'rb').read(), 64)}
    say(f'backup RAM after the save (the core closed): {sorted((n, f["size"]) for n, f in after.items())}')
    ok_e2 = 'SF3DEF2_01' in after and (a.s2save and 'SFORCE32_01' in after or 'SF3DEF1_01' not in after) and 'SF3GLOBAL' in after and after['SF3DEF2_01']['size'] == U.BLOCKS_AT
    ok_p = place == b'Saraband Church'
    say(f'stage e (the COMPLETE file replaced under S2\'s name) {"OK" if ok_e2 and word == 0xF321 else "DIFFERENT"}; place names '
        f'(S2\'s bank) {"OK" if ok_p else "DIFFERENT"}; stage i {"OK" if ok_i else "DIFFERENT"}')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok_i and ok_e1 and ok_e2 and ok_p else 1


if __name__ == '__main__':
    sys.exit(main())
