"""Extended characters phase 1, real play (cex2, 9 Dec 2026; docs/EXTENDED_CHARACTERS.md 4.1): emu/story_run.py's S3 story run from a new game
(the image's own start, the heroes' names kept, the battles AI-led: the run follows the game as a player would) with a recorder around it. Two
images are run the same way, one built without OPT_EXTENDED_CHARS and one with it, and `compare` sets the runs side by side.

    python -I emu/char_ext_play.py record OUT -- IMAGE s3 STORY_OUT [story_run.py's options: --frames N --campsel on ...]
    python -I emu/char_ext_play.py compare OFF_OUT ON_OUT [--text FILE]

record: every frame the game's logic memory is read (the 60 character records 0x06033BE0 x 0xB0, the monster records 0x060312A0 (0x0602BAA0 + 0xB0 x 0x80: cex2 started at 0x0602BAA0 and so recorded X002's own code, which differs between builds), the game state
0x06030C50 +0xA0, the event flags 0x06030FA0 x 512, the item byte-counter index 0x06036520 x 300) and its CRC kept when it changes (frame, CRC);
every SAMPLE frames the 4 MB cartridge (read from a serialized state, as rc_cast_probe.Cart) gives the read cache's header (hits +32, fills
+36, bytes served +40, bytes filled +44, the write point +4) and its entries (valid count), and the Extended characters' range (header
magic, the state's bytes that are not zero). The scene (banks_s1test.where) is logged at each change. Writes OUT/record.json.
compare: the sequence of distinct logic states of both runs (the run's CRCs in order) must be equal, or equal apart from timing (a state shown
a frame early or late: the same states in the same order is what is compared, as emu/lockstep.py does), up to the shorter run; the first
battle's frame in each; the cache's counters at the end of each (hits, fills, bytes served and filled, wraps of the write point, entries
valid), the same at each sample; and for the run with the switch: the header is the build's and the state is zero at the end (nothing selected
an id above 59). The decisive cache numbers: whether the fills ever wrap the ring and whether the hits differ.
All steps are the game's own play from a new game; nothing synthetic."""
import os, sys, json, struct, zlib, argparse, runpy
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
SAMPLE = 3000
LOGIC = [(0x06033BE0, 0xA50 * 4), (0x060312A0, 0x3C * 0xB0), (0x06030C50, 0x1A0), (0x06030FA0, 0x200), (0x06036520, 300)]
RC_HDR, RC_ENT, CHX = 0x22440000, 0x22440100, 0x227DC000


class Cart:
    """the 4 MB cartridge's bytes, read from one serialized state (the core offers no memory id for it). The state's copy is NOT one linear
    run: the high part (0x22700000 up: the characters' range, the free tail) lies 7 bytes later than the low part (cex3, 10 Dec 2026: the
    header of 'CHR1' was found 7 bytes in, from 3,000 frames on; cex2's single base read it as zero). Each part's base is found by an anchor
    the game itself wrote: the low part by the read cache's magic 'RCC1' at 0x22440000 (a candidate must have a write point inside the
    ring: the literal sits in work RAM too, which is where the first hit of cex2's search was, all the way to frame 27,000), the high part by
    the set-up's test words 0x12345678 at 0x227F0000 and 0x9ABCDEF0 at 0x227FFFFC (cart_map.h cart_setup). The words are stored as 16-bit
    little-endian words (the pair of bytes swapped), the pairs counted from each part's own base"""
    def __init__(self, h):
        d = h.state_bytes()
        self.d = d
        lo = hi = None
        for pat, swap in ((b'RCC1', False), (b'CR1C', True)):
            i = d.find(pat)
            while i >= 0 and lo is None:
                self.swap, self.lo, self.hi = swap, i - 0x40000, i - 0x40000
                if self.lo >= 0 and self.lo + 0x400000 <= len(d):
                    w = struct.unpack('>I', self.read(RC_HDR + 4, 4))[0]
                    if 0x22442000 <= w <= 0x227F0000: lo = self.lo
                i = d.find(pat, i + 1)
            if lo is not None:
                self.swap = swap; break
        if lo is None: raise LookupError('the cache magic is not in the state: cache not set up')
        self.lo = self.hi = lo
        a, b = ((bytes.fromhex('34127856'), bytes.fromhex('bc9af0de')) if self.swap
                 else (bytes.fromhex('12345678'), bytes.fromhex('9abcdef0')))
        i = d.find(a, lo + 0x3F0000 - 64, lo + 0x3F0000 + 64)
        while i >= 0:
            if d[i + 0xFFFC:i + 0x10000] == b:
                self.hi = i - 0x3F0000; break
            i = d.find(a, i + 1, lo + 0x3F0000 + 64)
        self.base = lo

    def read(self, addr, n):
        rel = addr & 0x3FFFFF
        b = self.hi if rel >= 0x300000 else self.lo
        if not self.swap: return self.d[b + rel:b + rel + n]
        a, e = rel & ~1, (rel + n + 1) & ~1
        raw = bytearray(self.d[b + a:b + e]); raw[0::2], raw[1::2] = raw[1::2], raw[0::2]
        return bytes(raw[rel - a:rel - a + n])


def record(out, args):
    import libretro_host as LH
    os.makedirs(out, exist_ok=True)
    rec = dict(frames=0, states=[], samples=[], scenes=[], chx=None, errors=[], seeds=[], window=[])
    st = dict(last=None, f=0, cart=None)
    # cex4: --counter-rng F (SGL's random replaced by a call counter from frame F, emu/lockstep.py counter_rng: the nth call of a run draws the
    # same number whatever frame it falls in), --seed-every N (1ST's random seed 0x060FFF3C kept every N frames), --window A:B (the logic
    # bytes, zlib'd, kept at every change in frames A..B, with the seed): what the divergence of two runs is made of
    cr = wa = wb = se = pr = None
    rec['probe'] = []
    args = list(args)
    for opt in ('--counter-rng', '--seed-every', '--window', '--probe'):
        if opt in args:
            i = args.index(opt); v = args[i + 1]; del args[i:i + 2]
            if opt == '--counter-rng': cr = int(v)
            elif opt == '--seed-every': se = int(v)
            elif opt == '--probe': pr = tuple(int(x) for x in v.split(':'))
            else: wa, wb = (int(x) for x in v.split(':'))
    _run = LH.Host.run

    def sample(h):
        try:
            c = Cart(h)
            w = struct.unpack('>12I', c.read(RC_HDR, 48))
            ent = c.read(RC_ENT, 128 * 32)
            valid = sum(1 for i in range(128) if struct.unpack_from('>I', ent, i * 32 + 24)[0])
            s = dict(frame=st['f'], wp=w[1], hits=w[8], fills=w[9], served=w[10], filled=w[11], entries=valid)
            ch = c.read(CHX, 0x14000)
            s['chx_magic'] = struct.unpack_from('>I', ch, 0)[0]
            s['chx_nonzero'] = sum(1 for b in ch[64:17824] if b)
            rec['samples'].append(s)
        except LookupError as e:
            rec['errors'].append(str(e))

    def run(self, frames=1):
        for _ in range(frames):
            _run(self, 1)
            st['f'] += 1
            if cr is not None and st['f'] == cr:
                import lockstep
                lockstep.counter_rng(self)
            if pr and pr[0] <= st['f'] <= pr[1]:     # --probe A:B:STEP (cex4): the field menu byte every frame; work RAM-H 0x06000000-0x06100000 every STEP frames, kept as the words that changed since the sample before
                rec['probe'].append((st['f'], self.read(0x060304BB, 1)[0], None))
                if st['f'] % pr[2] == 0:
                    cur = self.read(0x06000000, 0x100000)
                    prev = st.get('prev')
                    if prev is not None:
                        ch = []
                        for o in range(0, 0x100000, 1024):
                            if cur[o:o + 1024] != prev[o:o + 1024]:
                                for w in range(o, o + 1024, 4):
                                    if cur[w:w + 4] != prev[w:w + 4]: ch.append((0x06000000 + w, int.from_bytes(cur[w:w + 4], 'big')))
                        rec.setdefault('pchg', []).append((st['f'], ch[:6000], len(ch)))
                    st['prev'] = cur
            if se and st['f'] % se == 0: rec['seeds'].append((st['f'], self.read(0x060FFF3C, 4).hex(), self.read(0x06029A18, 4).hex()))
            try:
                crc = 0
                for a, n in LOGIC: crc = zlib.crc32(self.read(a, n), crc)
            except Exception as e:
                crc = None
                if len(rec['errors']) < 5: rec['errors'].append('read: ' + str(e))
            if crc != st['last']:
                rec['states'].append((st['f'], crc)); st['last'] = crc
                if wa is not None and wa <= st['f'] <= wb:
                    rec['window'].append((st['f'], self.read(0x060FFF3C, 4).hex(), self.read(0x06029A18, 4).hex(),
                                          [zlib.compress(self.read(a, n)).hex() for a, n in LOGIC]))
            if st['f'] % SAMPLE == 0: sample(self)
    LH.Host.run = run
    sys.argv = ['story_run.py'] + args
    code = 0
    try:
        runpy.run_path(os.path.join(HERE, 'story_run.py'), run_name='__main__')
    except SystemExit as e:
        code = e.code or 0
    rec['frames'] = st['f']
    json.dump(rec, open(os.path.join(out, 'record.json'), 'w'))
    print(f'recorded {st["f"]} frames, {len(rec["states"])} logic states, {len(rec["samples"])} cache samples; story_run exit {code}', flush=True)
    return 0


TRANSIENT = 3


def align(A, B, k):
    """the two runs' state sequences laid side by side (difflib's longest matching blocks). A state that exists in one run only and stays at most
    k frames is a snapshot in the middle of a multi-frame computation: the boot's 60-record start-row loop runs frames 992-1003, a few records a
    frame, and a build with one more compare in x002_record ends a frame a few cycles earlier, so the record the frame boundary cuts through holds
    other partial values (cex4: record 8's stat at +0x16 is 15 in one build and 14 in the other at frame 994; the next frame both are the same).
    That is timing. A state that stays more than k frames in one run and has no partner in the other is a difference of values.
    Returns (matched, transient, lasting): lasting = [(A states, B states)] of every unmatched block that has a long state"""
    import difflib
    dur = lambda R: [(f, c, (R['states'][i + 1][0] if i + 1 < len(R['states']) else R['frames']) - f) for i, (f, c) in enumerate(R['states'])]
    da, db = dur(A), dur(B)
    sm = difflib.SequenceMatcher(None, [c for _, c, _ in da], [c for _, c, _ in db], autojunk=False)
    matched = sum(m.size for m in sm.get_matching_blocks())
    transient, lasting = 0, []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal': continue
        x, y = da[i1:i2], db[j1:j2]
        if max([d for _, _, d in x + y]) > k: lasting.append((x, y))
        else: transient += len(x) + len(y)
    return matched, transient, lasting, da, db


def compare(a, b, text, settle=TRANSIENT):
    A, B = (json.load(open(os.path.join(d, 'record.json'))) for d in (a, b))
    out = []
    say = lambda t: (out.append(t), print(t, flush=True))
    ok = True
    sa, sb = [c for _, c in A['states']], [c for _, c in B['states']]
    n = min(len(sa), len(sb))
    first = next((i for i in range(n) if sa[i] != sb[i]), None)
    matched, transient, lasting, da, db = align(A, B, settle)
    say(f'run A (switch off): {A["frames"]} frames, {len(sa)} distinct logic states; run B (switch on): {B["frames"]} frames, {len(sb)} states')
    if first is None:
        say(f'PASS the logic states (records 0-59, monsters, game state, flags, byte counters) are the same {n} states in the same order in both runs'
            + (f' (A has {len(sa) - n} more at the end: it ran further)' if len(sa) > n else f' (B has {len(sb) - n} more)' if len(sb) > n else ''))
    else:
        say(f'the sequences first differ at state {first} (A frame {A["states"][first][0]}, B frame {B["states"][first][0]}): compared as aligned sequences below')
        if not lasting:
            say(f'PASS aligned: {matched} states match in order; {transient} states in one run only, none lasting more than {settle} frames (snapshots in the middle of a '
                f'multi-frame computation: timing)')
        else:
            ok = False
            x, y = lasting[0]
            say(f'FAIL aligned: {matched} states match in order, {transient} transient ones are in one run only, and {len(lasting)} stretches have a state that lasts more than {settle} frames in one run only; '
                f'the first: A frames {[(f, d) for f, _, d in x[:4]]} (frame, frames it lasts), B frames {[(f, d) for f, _, d in y[:4]]}')
    for tag, R in (('A', A), ('B', B)):
        s = R['samples']
        if not s: say(f'run {tag}: no cache samples (the cartridge was not read)'); continue
        wraps = sum(1 for i in range(1, len(s)) if s[i]['wp'] < s[i - 1]['wp'])
        e = s[-1]
        say(f'run {tag} cache at frame {e["frame"]}: hits {e["hits"]}, fills {e["fills"]}, bytes served {e["served"]}, bytes filled {e["filled"]}, '
            f'write point {e["wp"]:08X} (ring {0x22442000:08X}-{0x227F0000 if tag == "A" else 0x227DC000:08X}), wraps seen {wraps}, entries valid {e["entries"]}')
    if A['samples'] and B['samples']:
        m = min(len(A['samples']), len(B['samples']))
        say('frame        A hits/fills/filled          B hits/fills/filled')
        for i in range(0, m, max(1, m // 12)):
            x, y = A['samples'][i], B['samples'][i]
            say(f'{x["frame"]:>7} {x["hits"]:>8}/{x["fills"]:>5}/{x["filled"]:>10}   {y["hits"]:>8}/{y["fills"]:>5}/{y["filled"]:>10}')
        x, y = A['samples'][m - 1], B['samples'][m - 1]
        same = (x['hits'], x['fills'], x['served'], x['filled']) == (y['hits'], y['fills'], y['served'], y['filled'])
        say(('PASS' if same else 'DIFFERS') + f' the cache counters at the last common sample (frame {x["frame"]}): hits {x["hits"]} / {y["hits"]}, fills {x["fills"]} / {y["fills"]}')
    if A['samples'] and B['samples']:
        m = min(len(A['samples']), len(B['samples']))
        x, y = A['samples'][m - 1], B['samples'][m - 1]
        say(f'read cache at the last common sample (frame {x["frame"]}), B minus A: hits {y["hits"] - x["hits"]:+d}, fills {y["fills"] - x["fills"]:+d} '
            f'(the loads the smaller ring adds when positive), bytes filled {y["filled"] - x["filled"]:+d}, bytes served {y["served"] - x["served"]:+d}')
        say(f'  A: the ring has {x["entries"]} entries, B {y["entries"]}; the ring is {0x227F0000 - 0x22442000} bytes in A, {0x227DC000 - 0x22442000} in B (-{0x227F0000 - 0x227DC000})')
        if first is not None:
            f0 = min(A['states'][first][0], B['states'][first][0])
            k = max([i for i in range(m) if A['samples'][i]['frame'] <= f0] or [0])
            u, v = A['samples'][k], B['samples'][k]
            say(f'  before the first logic difference (frame {f0}), at the sample of frame {u["frame"]}: hits {u["hits"]} / {v["hits"]}, fills {u["fills"]} / {v["fills"]}, '
                f'bytes filled {u["filled"]} / {v["filled"]}')
        d = [(A['samples'][i]['frame'], B['samples'][i]['fills'] - A['samples'][i]['fills']) for i in range(m)]
        say('  fills B minus A by sample: ' + ' '.join(f'{f // 1000}k:{n:+d}' for f, n in d[::max(1, m // 16)]))
    sb_ = B['samples']
    if sb_:
        e = sb_[-1]
        good = all(s['chx_magic'] == 0x43485231 for s in sb_[1:]) and all(s['chx_nonzero'] == 0 for s in sb_)
        say(('PASS' if good else 'FAIL') + f' run B: the Extended characters\' header is the build\'s (magic {e["chx_magic"]:08X}) at every sample after the first and the state (+64..+17,823) is zero at every sample ({e["chx_nonzero"]} bytes at the end): nothing selects an id above 59')
        ok = ok and good
    say('PASS' if ok else 'FAIL')
    if text: open(text, 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('mode', choices=('record', 'compare'))
    ap.add_argument('out'); ap.add_argument('rest', nargs=argparse.REMAINDER)
    a = ap.parse_args()
    if a.mode == 'record':
        sys.exit(record(a.out, [x for x in a.rest if x != '--']))
    r = [x for x in a.rest if x != '--']
    t = r[r.index('--text') + 1] if '--text' in r else None
    k = int(r[r.index('--settle') + 1]) if '--settle' in r else TRANSIENT
    sys.exit(compare(a.out, r[0], t, k))
