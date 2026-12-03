"""The PD's Special Battles' combat stage (docs/PD_STANDALONE.md 9.7, branch pd-special-stage, 3 Dec 2026): which stage record
X014 chose and what the combat scene's VDP2 holds, on the PD Standalone image or on the ORIGINAL PD disc, so the two compare.

    python -I emu/pd_stage_test.py CUE SAVE.bkr OUT_DIR [--scene 4] [--frames 9000] [--label NAME]
    python -I emu/pd_stage_test.py --compare A.json B.json [--expect same|different]

From power-on (no cartridge) with SAVE as the backup RAM (the user's S3 COMPLETE save, as Work/pdstand/proof_2026-11-17:
SYNTHETIC, a Definitive S3 save stands in): Mode Select -> Special Battle -> the file pick -> the member selection -> "Are you
prepared?" Yes (pdnav's and req.py's steps). --scene other than 4 is a SYNTHETIC step (the hub's scene 4 replaced the frame it
appears, req.py: the scene loader loads that Special Battle whole; the game reaches the others by winning the ones before). Then
the party's units get the AI flag (+0x96) as emu/pd_combat_test.py does, and the run watches X014's BSS for the stage record
pointer (the Standalone's 0x0609D144; the PD's own data sits 0x234 higher: any word in the BSS window that points into the
record table counts). The first combat scene: +FRAMES_AFTER frames later a state is saved and measured in the state: game state
+0x18 (battle) and +0x1A (map), the stage record's index and key, VDP2's VRAM (per 64 KB page: SHA-1), CRAM, the registers.
OUT_DIR/stage.json holds them; --compare prints what is equal (pages, CRAM) between two runs."""
import os, sys, json, struct, argparse, hashlib, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD

GS_PTR = 0x0602A054
TABLES = {'image': (0x06099EDC, 0x0609D144), 'orig': (0x0609A110, 0x0609D144 + 0x234)}   # (record table, stage pointer)
BSS = (0x0609D000, 0x0609F000)
AFTER = 150


PHASES = (0x06033BE0, 0x06033B00)      # the character records' alignment (0xB0 each): the Standalone's (S3's) and the original PD's


def party_records(h):
    """addresses of the player-side units on the field whose AI flag is still 0. The character records sit at 0x06033BE0 + 0xB0 n
    in the Standalone; the original PD keeps them at 0x06033B00 + 0xB0 n (Tiger 0x060332C0, Dantares 0x06033370 in Special
    Battle 1: measured 3 Dec 2026 in a state of the original disc, the party is those two), so both alignments are scanned from
    0x06031000 to 0x06036000 and a record counts when its name starts 'Aa' (a name, not code) and +0x99 = 1, +0x97 = 0"""
    out = []
    for ph in PHASES:
        a = ph - 0xB0 * ((ph - 0x06031000) // 0xB0)
        while a < 0x06036000:
            r = h.read(a, 0xB0)
            if 65 <= r[0] <= 90 and 97 <= r[1] <= 122 and r[0x99] == 1 and r[0x97] == 0 and r[0x96] == 0: out.append(a)
            a += 0xB0
    return out


def vdp2_of(state):
    import beetle
    s = beetle.sections(state)['VDP2']
    vram, cram, regs = s['VRAM'], s['CRAM'], s['RawRegs']
    return vram, cram, regs


def measure(h, state):
    gs = h.r32(GS_PTR)
    d = dict(scene=[h.r16(gs + 0x10), h.r16(gs + 0x12)], battle=h.r16(gs + 0x18), map=h.r16(gs + 0x1A))
    vram, cram, regs = vdp2_of(state)
    d['vram_pages'] = [hashlib.sha1(vram[k:k + 0x10000]).hexdigest()[:16] for k in range(0, len(vram), 0x10000)]
    d['cram'] = hashlib.sha1(cram).hexdigest()[:16]
    d['cram_first16'] = [struct.unpack_from('<H', cram, 2 * k)[0] for k in range(16)]
    d['regs'] = hashlib.sha1(regs).hexdigest()[:16]
    return d


def record_ptr(h):
    """(address, index, key, stage, entry) of the stage record the BSS names, or None"""
    ram = h.read(BSS[0], BSS[1] - BSS[0])
    for t, _ in TABLES.values():
        for o in range(0, len(ram) - 3, 4):
            v = struct.unpack_from('>I', ram, o)[0]
            if t <= v < t + 16 * 11 and v % 16 == t % 16:
                rec = h.read(v, 16)
                k, st, w2 = struct.unpack_from('>3I', rec)
                return dict(var=BSS[0] + o, record=v, index=(v - t) // 16, key=k, stage_file=st, backdrop_entry=w2 >> 16 & 0xFFFF,
                            table=t)
    return None


def compare(a, b, expect=None):
    A, B = json.load(open(a)), json.load(open(b))
    same = [i for i, (x, y) in enumerate(zip(A['vram_pages'], B['vram_pages'])) if x == y]
    diff = [i for i in range(len(A['vram_pages'])) if i not in same]
    print(f'A {A.get("label")}: battle {A["battle"]:#x} map {A["map"]:#x} record {A["record"]}')
    print(f'B {B.get("label")}: battle {B["battle"]:#x} map {B["map"]:#x} record {B["record"]}')
    print(f'VDP2 VRAM 64 KB pages equal: {same}; different: {diff}; CRAM {"equal" if A["cram"] == B["cram"] else "DIFFERENT"}')
    nz = [i for i in range(len(A['vram_pages'])) if A['vram_pages'][i] != A['vram_pages'][-1] or i == 0]
    ok = not diff and A['cram'] == B['cram']
    print('RESULT ' + ('SAME stage' if ok else 'DIFFERENT'))
    if expect: sys.exit(0 if ok == (expect == 'same') else 1)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cue', nargs='?'); ap.add_argument('save', nargs='?'); ap.add_argument('out', nargs='?')
    ap.add_argument('--scene', type=int, default=4); ap.add_argument('--frames', type=int, default=9000)
    ap.add_argument('--label', default=''); ap.add_argument('--compare', nargs=2); ap.add_argument('--expect')
    a = ap.parse_args()
    if a.compare: return compare(*a.compare, expect=a.expect)
    os.makedirs(a.out, exist_ok=True)
    saves = os.path.join(a.out, 'saves'); shutil.rmtree(saves, ignore_errors=True); os.makedirs(saves)
    stem = os.path.splitext(os.path.basename(a.cue))[0]
    shutil.copy(a.save, os.path.join(saves, stem + '.bkr'))
    h = Host(saves=saves.replace('\\', '/'), options={'beetle_saturn_cart': 'None'})
    h.load_game(a.cue.replace('\\', '/'))
    frame = [0]

    def run(n, b=()):
        h.buttons = set(PAD[x] for x in b)
        for _ in range(n): h.run(1); frame[0] += 1
        h.buttons = set()

    def tap(b, n=1):
        for _ in range(n): run(4, (b,)); run(8)

    def scene():
        gs = h.r32(GS_PTR)
        return (h.r16(gs + 0x10), h.r16(gs + 0x12)) if 0x06000000 <= gs < 0x06100000 else None

    run(1000)
    for k in range(5): tap('START'); run(240 if k < 4 else 360)
    tap('RIGHT'); run(20); tap('RIGHT'); run(20); tap('B'); run(600)
    for i in range(14): tap('B'); run(50)
    print('at the member selection, frame', frame[0], 'scene', scene(), flush=True)
    gs = h.r32(GS_PTR)
    tap('A'); run(300); tap('B')                          # cancel, "Are you prepared...?" Yes (req.py)
    for f in range(1200):
        run(1)
        if h.r16(gs + 0x10) == 4:
            print(f'frame {frame[0]}: the hub set scene 4' + (f'; replaced by {a.scene} (SYNTHETIC)' if a.scene != 4 else ''), flush=True)
            if a.scene != 4: h.write(gs + 0x10, struct.pack('>H', a.scene))
            break
    else:
        print('RESULT FAIL: the hub never set scene 4'); sys.exit(1)
    run(1200 - f); tap('B', 3); run(900)
    print('on the battle map: scene', scene(), 'battle', hex(h.r16(gs + 0x18)), 'map', hex(h.r16(gs + 0x1A)), flush=True)
    h.save_state(os.path.join(a.out, 'map.state'))
    seen = None
    for f in range(a.frames):
        h.buttons = {PAD['A']} if f % 20 in range(10, 14) else set()
        h.run(1); frame[0] += 1
        if f % 30 == 0:
            for r in party_records(h): h.write(r + 0x96, b'\x01')
        if f % 10 == 0 and not seen:
            seen = record_ptr(h)
            if seen: print(f'frame {frame[0]}: stage record chosen {seen}', flush=True); first = f
        if seen and f - first == AFTER:
            p = os.path.join(a.out, 'combat.state'); h.save_state(p)
            d = measure(h, p)
            d.update(label=a.label or stem, record=seen, frame=frame[0], scene_arg=a.scene)
            json.dump(d, open(os.path.join(a.out, 'stage.json'), 'w'), indent=1)
            h.screenshot(os.path.join(a.out, 'combat.png'))
            print(json.dumps(d))
            print('RESULT MEASURED')
            h.close(); return
    h.screenshot(os.path.join(a.out, 'fail.png')); h.save_state(os.path.join(a.out, 'fail.state'))
    print('RESULT FAIL: no combat scene (no stage record pointer) in', a.frames, 'frames'); sys.exit(1)


if __name__ == '__main__':
    main()
