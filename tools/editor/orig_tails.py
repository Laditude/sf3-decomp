"""Which scenes of an original disc can lead into a new battle (tools/editor/original.py put_table): a way in's warp
table moves to the top of the scene window (below 0x06068000), above the scene's variables. For each row: the room
there by the file's own pointers (the highest address its data points at) and, in Beetle, a canary: the scene entered
from the disc's Run in game state on the player's disc as Run in game enters it (S3: asked for from a town; PD: from
battle prep, original.enter_pd), its top 0x400 bytes filled with a pattern once it is in, then played 1,200 frames
(cutscene lines tapped through); a scene that writes there can't keep a table there.

    python -I tools/editor/orig_tails.py [--disc S3|PD] [--rows 0-168]     -> tools/editor/orig_scenes_<disc>.json

{row: {"file", "room" (bytes above the variables' top), "canary": "kept" | "written +0x..." | "left the scene
after N frames" | "not loaded", "frames"}}. The editor refuses a way in whose canary was written, and says when a
scene's canary ran short.
"""
import os, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
for d in ('tools/disc', 'tools/text', 'tools/editor', 'tools/scenes', 'emu'): sys.path.insert(0, os.path.join(ROOT, d))
CANARY = 0x400
PATTERN = bytes.fromhex('5AFEC0DE') * (CANARY // 4)


def room(x1):
    """bytes between the highest address the file's data points at (or its end) and the window's top"""
    import original
    B, END = original.SCENE_BASE, original.SCENE_END
    top = max([v for o in range(0, len(x1) - 3, 2) for v in [struct.unpack_from('>I', x1, o)[0]] if B <= v < END], default=B)
    return END - max(top, B + len(x1))


def main():
    import original, x5lib
    from libretro_host import Host
    from state_patch import load_blob
    ap = argparse.ArgumentParser(); ap.add_argument('--disc', default='S3'); ap.add_argument('--rows', default='')
    a = ap.parse_args()
    disc = a.disc
    src = original.Source(disc)
    lo, hi = (int(x) for x in a.rows.split('-')) if a.rows else (0, src.src.nrows() - 1)
    OUT = original.SCENES_JSON(disc)
    out = json.load(open(OUT)) if os.path.exists(OUT) else {}
    blob = load_blob(original.STATES[disc])
    cue = os.path.splitext(x5lib.DISCS[disc])[0] + '.cue'
    h = Host(); h.load_game(cue)
    END = original.SCENE_END
    entries = {}
    for n in range(src.src.nrows()):
        for e, s, en, g in src.words(n): entries.setdefault(s, en)
    for row in range(lo, hi + 1):
        name, x1 = src.file(row)
        if not x1 or struct.unpack_from('>I', x1, 0)[0] != 0xD001402B: continue
        r = {'file': name, 'room': room(x1)}
        h.load_state(blob); h.run(2)
        gs = h.r32(0x0602A054)
        req = lambda: h.r32(h.r32(0x0602A06C) + 4)
        head = x1[:64]
        here = lambda: struct.unpack('>h', h.read(gs + 0x10, 2))[0] == row and h.read(original.SCENE_BASE, 64) == head
        if disc == 'PD':
            original.enter_pd(h, row, entries.get(row, 1), 3000)
            for i in range(60):
                if here(): break
                h.run(10)
        else:
            h.write(gs + 0x10, struct.pack('>HH', row, entries.get(row, 0))); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
            for i in range(120):                      # taken, loaded, the scene's own code running
                h.run(10)
                if req() != 999 and here() and i > 30: break
        if not here():
            r['canary'] = 'not loaded'; out[str(row)] = r; print(row, name, r, flush=True); continue
        h.write(END - CANARY, PATTERN)
        frames, verdict = 0, 'kept'
        while frames < 1200:
            h.run(30); frames += 30
            if frames % 60 == 0 and h.read(gs + 0x350 + (0x116 >> 3), 1)[0] >> (0x116 & 7) & 1: h.hold('B', 4, 4); frames += 8
            if not here(): verdict = f'left the scene after {frames} frames'; break
            got = h.read(END - CANARY, CANARY)
            if got != PATTERN:
                k = next(i for i in range(CANARY) if got[i] != PATTERN[i])
                verdict = f'written +{CANARY - k:#x} below the top'; break
        r['canary'], r['frames'] = verdict, frames
        out[str(row)] = r
        print(row, name, r, flush=True)
        json.dump(out, open(OUT, 'w', newline='\n'), indent=1)
    json.dump(out, open(OUT, 'w', newline='\n'), indent=1)
    print(sum(1 for v in out.values() if v.get('canary') == 'kept'), 'kept of', len(out))


if __name__ == '__main__':
    main()
