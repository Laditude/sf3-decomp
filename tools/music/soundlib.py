"""The sound data of SF3 Scenario 3 and Shining the Holy Ark for the audio editor (tools/editor, /music): the discs'
sequence banks (SEQ) and tone banks (TON) listed, songs decoded to notes and controls, voices to their layers and
samples, and edited songs (recipes, music/*.json) built into a one-song SEQ bank and its own tone bank
(docs/MUSIC_AUDIT.md, "The audio editor"). Game data stays on the player's discs; a recipe only names its source
and the edits.

Song events (all measured on the game's driver, emu/quick_render.py, 2 Nov 2026): a note is 5 bytes {status: bit 6
gate + 0x100, low nibble channel; key; velocity; gate; step}; 0x88-0x8B before a note add 0x200 / 0x800 / 0x1000 /
0x2000 to its gate (and repeat: two 0x88 add 0x400), 0x8C-0x8F add 0x100 / 0x200 / 0x800 / 0x1000 to the step of the
event after them (any event); 0x81 {u16 offset from the data start, u8 count} replays count earlier
events; 0x82 {step} marks the loop: the music between the first and the second marker repeats; 0x83 ends;
Bx {control, value, step}, Ax {a, b, step}, Cx {program, step}, Dx {value, step}, Ex {pitch bend, step}. Steps are
ticks at the header's resolution (48 a beat in music), the tempo from its events {u32 ticks, u32 us a beat}; the
header's fourth word is the tempo event the loop resumes with."""
import os, sys, struct, hashlib, json, base64
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
from iso import Iso
import seq as S
import x5lib

STHA = os.path.join(ROOT, '..', 'Shining the Holy Ark (USA).bin')
DISCS = {'S3': x5lib.DISCS['S3'], 'StHA': STHA}
DISC_NAMES = {'S3': 'Shining Force III Scenario 3', 'StHA': 'Shining the Holy Ark'}
MDT_BANK = 0xA80                       # a Holy Ark MDT: a DSP program (0xA80 bytes), then a SEQ bank
SEQ_MAX, TON_MAX = 0x6000, 0xB800      # S3's sound RAM areas for a loaded group: SEQ bank 3, tone bank 2
SOUND_DAT_AT = 0x4E040                 # where SOUND.DAT lands in sound RAM (SOUND.ENV's area map)
RECIPES = os.path.join(ROOT, 'music')
# the prefix bytes' table, read from the 68000 drivers (SF3's 2.2.0 at 0x5542, Shining Wisdom's 1.28 at 0x502E; decomp/drv68k
# lv0_b.c seq_step): 0x88-0x8B add to the next note's gate, 0x8C-0x8F to the delay (time) before the event after them
GATE_EXT = {0x88: 0x200, 0x89: 0x800, 0x8A: 0x1000, 0x8B: 0x2000}
TIME_EXT = {0x8C: 0x100, 0x8D: 0x200, 0x8E: 0x800, 0x8F: 0x1000}
S1ST_GROUPS, S1ST_TONS = 0x06021558, 0x06021650   # 1ST (S3): per group {SEQ file id, TON index (99: none)}; TON ids
B1ST = 0x06004000


class Disc:
    def __init__(self, tag):
        self.tag, self.path = tag, DISCS[tag]
        self.iso = Iso(self.path)
        self.entries = list(self.iso.walk())
        self.byname = {e['name']: e for e in self.entries}
        self.byid = {e['dirindex']: e for e in self.entries}
        self._cache = {}

    def raw(self, name):
        if name not in self._cache:
            e = self.byname[name]
            self._cache[name] = self.iso.read(e['lba'], e['size'])
        return self._cache[name]


class Library:
    """the discs present, their sound files and what each song's tone banks are"""
    def __init__(self):
        self.discs = {t: Disc(t) for t, p in DISCS.items() if os.path.exists(p)}
        self._area = None
        self._groups = None

    # ---- files ---------------------------------------------------------------------------------------------
    def area_map(self):
        """S3's sound RAM areas (SOUND.ENV + 0x7E00): [(kind, bank, address, size)], kind 0 tone, 1 sequence,
        2 DSP program, 3 DSP work, 4 PCM"""
        if self._area is None:
            m = self.discs['S3'].raw('SOUND.ENV')[0x7E00:]
            out = []
            for i in range(0, len(m), 8):
                if m[i] == 0xFF: break
                out.append((m[i] >> 4, m[i] & 15, int.from_bytes(m[i + 1:i + 4], 'big'), int.from_bytes(m[i + 5:i + 8], 'big')))
            self._area = out
        return self._area

    def groups(self):
        """S3's music groups from 1ST: [(group, SEQ file name or None (resident), TON file name or None)]"""
        if self._groups is None:
            d = self.discs['S3']; st = d.raw('1ST.BIN')
            rd = lambda a: struct.unpack_from('>I', st, a - B1ST)[0]
            out = []
            for g in range(64):
                sid, ti = rd(S1ST_GROUPS + 8 * g), rd(S1ST_GROUPS + 8 * g + 4)
                if sid > 0xFFFF or (g and sid == 0) or (ti != 99 and ti > 64): break
                seqf = d.byid[sid]['name'] if g and sid in d.byid else None
                tonf = d.byid[rd(S1ST_TONS + 4 * ti)]['name'] if ti != 99 else None
                out.append((g, seqf, tonf))
            self._groups = out
        return self._groups

    def files(self):
        """{disc: [{name, kind ('seq' / 'ton'), size, songs, voices, note}]}: every sequence and tone bank"""
        out = {}
        for tag, d in self.discs.items():
            fl = []
            if tag == 'S3':
                for kind, bank, addr, size in self.area_map():
                    if addr >= SOUND_DAT_AT and kind in (0, 1) and addr + size <= 0x6A800:
                        fl.append(dict(name=f'SOUND.DAT:{"tone" if kind == 0 else "seq"}{bank}', kind='ton' if kind == 0 else 'seq',
                                       note={(0, 1): 'tone bank 1: the effects', (1, 0): 'SEQ bank 0: the effects',
                                             (1, 1): 'SEQ bank 1: the jingles', (1, 2): 'SEQ bank 2: the resident songs (group 0)'}.get((kind, bank), '')))
                fl.append(dict(name='SOUND.TON', kind='ton', note='tone bank 0: the 16 voices every song shares'))
                grp = {}
                for g, sf, tf in self.groups():
                    if sf: grp.setdefault(sf, []).append((g, tf))
                for e in sorted(d.entries, key=lambda e: e['name']):
                    n = e['name']
                    if n.endswith('.SEQ'):
                        gs = grp.get(n, [])
                        fl.append(dict(name=n, kind='seq', note=', '.join(f'group {g}' + (f' with {t}' if t else '') for g, t in gs)))
                    elif n.endswith('.TON') and n != 'SOUND.TON':
                        fl.append(dict(name=n, kind='ton', note=''))
            else:
                for e in sorted(d.entries, key=lambda e: e['name']):
                    n = e['name']
                    if n.endswith('.MDT'): fl.append(dict(name=n, kind='seq', note='music bank (after a DSP program)'))
                    elif n.endswith('.SEQ'): fl.append(dict(name=n, kind='seq', note='jingles' if n.startswith('JINGLE') else 'effects' if n.startswith('SE') else ''))
                    elif n.endswith('.TON'): fl.append(dict(name=n, kind='ton', note=''))
            for f in fl:
                b = self.bank(tag, f['name'])
                f['size'] = len(b)
                if f['kind'] == 'seq': f['songs'] = S.be16(b, 0)
                else: f['voices'] = len(S.parse_ton(b)['voices'])
            out[tag] = fl
        return out

    def bank(self, tag, name):
        """a sequence or tone bank's bytes"""
        d = self.discs[tag]
        if name.startswith('SOUND.DAT:'):
            kind, bank = ('ton', 1) if 'tone' in name else ('seq', int(name[-1]))
            for k, b, addr, size in self.area_map():
                if k == (0 if kind == 'ton' else 1) and b == bank:
                    return d.raw('SOUND.DAT')[addr - SOUND_DAT_AT:addr - SOUND_DAT_AT + size]
            raise KeyError(name)
        raw = d.raw(name)
        return raw[MDT_BANK:] if name.endswith('.MDT') else raw

    def tone_banks(self, tag, name):
        """{bank: (disc, tone file)} the song's tone banks are on its own disc"""
        if tag == 'S3':
            out = {0: ('S3', 'SOUND.TON'), 1: ('S3', 'SOUND.DAT:tone1')}
            for g, sf, tf in self.groups():
                if sf == name and tf: out[2] = ('S3', tf); break
            return out
        return {0: (tag, 'MUSIC01.TON' if name == 'MUSIC06.MDT' else 'MUSIC00.TON'), 1: (tag, 'SE.TON')}


# ---- songs -----------------------------------------------------------------------------------------------------
def tempo_map(d, so):
    """(resolution, [(start tick, us a beat, ticks)]): a tempo event holds for its ticks, the next one starts after it
    (CASTTEI, ENDING, PIANOL: the loop's tempo event starts where the loop does)"""
    res, nt = S.be16(d, so), S.be16(d, so + 2)
    tm, a = [], 0
    for i in range(nt):
        dt, us = struct.unpack_from('>II', d, so + 8 + 8 * i); tm.append((a, us, dt)); a += dt
    return res, tm or [(0, 500000, 0)]


def seconds(res, tm, tick):
    """the time of a tick (the last tempo holds on past the map's end)"""
    out = 0.0
    for k, (a, us, dt) in enumerate(tm):
        nxt = tm[k + 1][0] if k + 1 < len(tm) else None
        if nxt is None or tick < nxt:
            return out + (tick - a) * us / res / 1e6
        out += (nxt - a) * us / res / 1e6
    return out


def tempo_at(tm, tick):
    """the index of the tempo event holding at tick"""
    k = 0
    for i, (a, us, dt) in enumerate(tm):
        if a <= tick: k = i
    return k


def flat_events(d, so):
    """the song's events in play order with references expanded: [(tick, bytes, gate extension)] up to and with
    0x83 (gate extension: the 0x88-0x8B prefixes' sum, on the note they precede; the 0x8C-0x8F prefixes' sum goes
    into the step after the event that follows them; the prefixes themselves are dropped)"""
    base = so + S.be16(d, so + 4)
    out, t, ext, text = [], 0, [0], [0]
    def step(b):
        s = b[0]
        if s < 0x80: return b[4]
        if s == 0x82: return b[1]
        if s & 0xF0 in (0xB0, 0xA0): return b[3]
        if s & 0xF0 in (0xC0, 0xD0, 0xE0): return b[2]
        return 0
    def emit(p):
        nonlocal t
        b = d[p:p + S._len(d, p)]
        if b[0] in GATE_EXT: ext[0] += GATE_EXT[b[0]]; return
        if b[0] in TIME_EXT: text[0] += TIME_EXT[b[0]]; return
        out.append((t, bytes(b), ext[0] if b[0] < 0x80 else 0))
        if b[0] < 0x80: ext[0] = 0
        t += step(b) + text[0]; text[0] = 0
    p = base
    while True:
        s = d[p]
        if s == 0x81:
            q = base + S.be16(d, p + 1)
            for _ in range(d[p + 3]):
                emit(q); q += S._len(d, q)
            p += 4; continue
        emit(p)
        if s == 0x83: break
        p += S._len(d, p)
    return out


def song_info(d, so):
    """a song decoded for the editor: tempo, notes and controls per channel, programs, loop, length"""
    res, tm = tempo_map(d, so)
    ev = flat_events(d, so)
    notes, ctl, progs, bends, marks = [], [], [], [], []
    bank, prog = {}, {}
    used = {}
    for t, b, ext in ev:
        s = b[0]
        if s < 0x80:
            ch = s & 15
            gate = b[3] + (0x100 if s & 0x40 else 0) + ext
            key = (bank.get(ch, 0), prog.get(ch, 0))
            notes.append([t, ch, b[1], b[2], gate, key[0], key[1]])
            used.setdefault(key, set()).add(b[1])
        elif s == 0x82: marks.append(t)
        elif s == 0x83: end = t
        elif s & 0xF0 == 0xB0:
            ch = s & 15
            if b[1] == 0x20: bank[ch] = b[2]
            ctl.append([t, ch, b[1], b[2]])
        elif s & 0xF0 == 0xC0:
            prog[s & 15] = b[1]; progs.append([t, s & 15, b[1], bank.get(s & 15, 0)])
        elif s & 0xF0 == 0xE0: bends.append([t, s & 15, b[1]])
    loop = marks[:2] if len(marks) >= 2 else None
    end = max([end] + [n[0] + n[4] for n in notes])
    lt = S.be16(d, so + 6)
    return dict(resolution=res, tempo=tm, tempo_loop=(lt - 8) // 8 if lt >= 8 else 0, notes=notes, controls=ctl,
                programs=progs, bends=bends, loop=loop, end=end, seconds=seconds(res, tm, end),
                loop_seconds=[seconds(res, tm, x) for x in loop] if loop else None,
                instruments=[dict(bank=k[0], program=k[1], keys=sorted(v)) for k, v in sorted(used.items())],
                bytes=S.song_end(d, so) - so)


# ---- voices ----------------------------------------------------------------------------------------------------
def layer_info(L):
    r = L['raw']
    reg4, reg5, reg6 = struct.unpack_from('>HHH', r, 0x0A)
    return dict(lo=L['lo'], hi=L['hi'], base=L['base'], fine=struct.unpack_from('b', r, 0x1A)[0],
                loop=L['lpctl'], start=L['lsa'], end=L['lea'], length=L['lea'] + 1, pcm8=L['pcm8'],
                ar=reg4 & 31, d1r=reg4 >> 6 & 31, dl=reg5 >> 5 & 31, d2r=reg4 >> 11 & 31, rr=reg5 & 31,
                krs=reg5 >> 10 & 15, tl=reg6 & 255, disdl=r[0x18] >> 5 & 7, dipan=r[0x18] & 31, sa=L['sa'])


def ton_info(d):
    t = S.parse_ton(d)
    return [dict(header=v['hdr'].hex(), layers=[layer_info(L) for L in v['layers']]) for v in t['voices']]


def sample_pcm(d, voice, layer):
    """a layer's sample as signed 16-bit little-endian bytes (for the browser)"""
    t = S.parse_ton(d)
    L = t['voices'][voice]['layers'][layer]
    v = S.samples16(d, L)
    return struct.pack(f'<{len(v)}h', *v)


# ---- edits -----------------------------------------------------------------------------------------------------
def voice_ref(r):
    return (r['disc'], r['file'], int(r['voice']))


def encode(events, res, tm, tempo_loop, loop):
    """a one-song SEQ bank from flat events [(tick, bytes, gate)]: no references, each note's gate written back as
    the status's bit 6 and 0x88/0x89 prefixes, the loop markers at loop = [start, end] ticks (None: no loop; the
    song ends at its 0x83; 'keep': the markers where they are, among the events of their ticks), the tempo events as
    they were and the loop's tempo event tempo_loop. A moved marker goes before the events of its tick: those at the
    start repeat, those at the end are skipped (the jump comes first)"""
    keep = loop == 'keep'
    body = [(t, b, g) for t, b, g in events if b[0] != 0x83 and (keep or b[0] != 0x82)]
    end = next((t for t, b, g in events if b[0] == 0x83), body[-1][0] if body else 0)
    items = [(t, 1, i, b, g) for i, (t, b, g) in enumerate(body)]
    if loop and not keep:
        s, e = int(loop[0]), int(loop[1])
        if not 0 <= s <= e <= end: raise ValueError(f'loop {s}-{e} outside the song (0-{end})')
        items += [(s, 0, 0, bytes([0x82, 0]), 0), (e, 0, 1, bytes([0x82, 0]), 0)]
    items.sort(key=lambda x: (x[0], x[1], x[2]))          # a marker before the events of its tick
    items.append((end, 2, 0, bytes([0x83]), 0))
    out, bank = bytearray(), {}
    for k, (t, _, _, b, g) in enumerate(items):
        s = b[0]
        if s == 0x83:
            out += bytes([0x83]); break
        dt = items[k + 1][0] - t
        if dt < 0: raise ValueError(f'events out of order at {t}')
        step = min(dt, 255)
        if s < 0x80:
            gate = b[3] + (0x100 if s & 0x40 else 0) + g           # the note's whole gate (g: its prefixes')
            rest = gate & ~0x1FF
            out += bytes([0x89]) * (rest // 0x800) + bytes([0x88]) * (rest % 0x800 // 0x200)
            out += bytes([(s & 0xBF) | (0x40 if gate & 0x100 else 0), b[1], b[2], gate & 0xFF, step])
        elif s == 0x82: out += bytes([0x82, step])
        else:
            out += bytes(b[:-1]) + bytes([step])
            if s & 0xF0 == 0xB0 and b[1] == 0x20: bank[s & 15] = b[2]
        dt -= step
        while dt:                                     # a longer rest: channel 0's bank select again (it only
            step = min(dt, 255)                       # takes effect at a program change), carrying the rest
            out += bytes([0xB0, 0x20, bank.get(0, 0), step]); dt -= step
    nt = len(tm)
    head = struct.pack('>HHHH', res, nt, 8 + 8 * nt, 8 + 8 * max(0, min(tempo_loop, nt - 1)))
    head += b''.join(struct.pack('>II', dt, us) for a, us, dt in tm)
    return struct.pack('>HI', 1, 6) + head + bytes(out)


# ---- building a recipe -----------------------------------------------------------------------------------------
# a recipe (music/<name>.json):
#   {"name": ..., "id": "0x80" (optional), "volume": 100,
#    "source": {"disc": "S3" | "StHA", "file": "COMMON1.SEQ" | "MUSIC00.MDT" | "SOUND.DAT:seq2", "song": 0},
#    "instruments": [{"bank": 0, "program": 5, "voice": {"disc", "file", "voice"}}],      instruments swapped
#    "loop": "keep" | null | [start tick, end tick],
#    "spacing": 1.3 (optional: the events' ticks times this, the notes' gates unchanged: the song written flat),
#    "sample_loops": [{"voice": {"disc", "file", "voice"}, "layer": 0, "start": s, "end": e, "mode": 0-3}]}
# The song's own tone banks (Library.tone_banks) give each (bank, program) its voice; voices of S3's SOUND.TON stay
# on tone bank 0 (resident) unless a sample loop of theirs changes; every other voice goes into the song's own TON,
# tone bank 2, its layers those the song's keys reach.
LAYER_VEL, LAYER_PEG, LAYER_PLFO = 0x1D, 0x1E, 0x1F    # a layer's velocity, PEG and PLFO table numbers
TABLE_SIZES = (18, 10, 10, 4)                          # mixer, velocity, PEG, PLFO entries (bytes)
SHORT_LOOP = 400                                       # loops this short keep their rate (stha.py)


def shrink(vals, lsa, lea, looping, times):
    """(values, loop start, loop end) at half the rate `times` times ([1 2 1]/4 low-pass, every second sample from the
    loop start's parity; stha.py)"""
    for _ in range(times):
        n = lea + 1
        loop = looping and lsa < lea
        def x(i):
            if i < 0: return vals[0]
            if i > lea: return vals[lsa + (i - lea - 1) % (lea - lsa + 1)] if loop else vals[lea]
            return vals[i]
        ph = lsa & 1 if loop else 0
        vals = [(x(i - 1) + 2 * x(i) + x(i + 1)) >> 2 for i in range(ph, n, 2)]
        lsa, lea = (lsa - ph) >> 1, (lea - ph) >> 1
        lea = min(lea, len(vals) - 1)
    return vals, lsa, lea


def build_ton(lib, voices, loops=None, bits=16, halve=None):
    """a tone bank of the voices [(ref (disc, file, voice), keys or None: every layer)] in that order. loops: {(ref,
    layer): (start, end, mode)}; bits: 16 (as the source) or 8; halve: {(ref, layer): times}. Tables: the first
    file's mixers; every file's velocity, PEG and PLFO tables one after another, the layers' numbers moved with
    them. -> (bytes, [notes])"""
    loops, halve = loops or {}, halve or {}
    files = []
    for ref, keys in voices:
        if ref[:2] not in files: files.append(ref[:2])
    parsed = {f: (lib.bank(*f), S.parse_ton(lib.bank(*f))) for f in files}
    def split(t):
        o, tb = t['toff'], t['tables']
        return tb[o[0]:o[1]], tb[o[1]:o[2]], tb[o[2]:o[3]], tb[o[3]:]
    mix = split(parsed[files[0]][1])[0]
    vel = peg = plfo = b''; base = {}
    for f in files:
        m, v, p, l = split(parsed[f][1])
        base[f] = (len(vel) // 10, len(peg) // 10, len(plfo) // 4)
        vel += v; peg += p; plfo += l
    tables = mix + vel + peg + plfo
    toff = [0, len(mix), len(mix) + len(vel), len(mix) + len(vel) + len(peg)]
    chosen = []
    for ref, keys in voices:
        d, t = parsed[ref[:2]]
        v = t['voices'][ref[2]]
        ls = [(k, L) for k, L in enumerate(v['layers']) if keys is None or any(L['lo'] <= x <= L['hi'] for x in keys)]
        chosen.append((ref, v, ls or list(enumerate(v['layers']))[:1]))
    head = 2 * (4 + len(chosen))
    pos = head + len(tables) + sum(4 + 0x20 * len(ls) for _, _, ls in chosen)
    out_voices, sdata, samples, notes = b'', [], {}, []
    for ref, v, ls in chosen:
        hdr = bytearray(v['hdr']); hdr[2] = (len(ls) - 1) & 0xFF
        out_voices += bytes(hdr)
        bv, bp, bl = base[ref[:2]]
        d = parsed[ref[:2]][0]
        for k, L in ls:
            lpctl, lsa, lea = L['lpctl'], L['lsa'], L['lea']
            if (ref, k) in loops:
                s, e, mode = loops[(ref, k)]
                lea = max(0, min(int(e), L['lea'])); lsa = max(0, min(int(s), lea)); lpctl = int(mode) & 3
            times = halve.get((ref, k), 0)
            sk = (ref[:2], L['sa'], L['pcm8'], L['lea'], lsa, lea, lpctl, times, bits)
            if sk not in samples:
                vals = S.samples16(d, L)
                vals, nsa, nea = shrink(vals, lsa, lea, lpctl != 0, times)
                vals = vals[:nea + 1]
                if bits == 8: data = bytes((max(-128, min(127, (x + 128) >> 8))) & 0xFF for x in vals)
                else: data = struct.pack(f'>{len(vals)}h', *vals)
                pos += pos & 1
                samples[sk] = (pos, nsa, nea)
                sdata.append((pos, data)); pos += len(data)
            sa, nsa, nea = samples[sk]
            r = bytearray(L['raw'])
            r0 = (S.be16(r, 2) & ~0x7F) | (lpctl << 5) | (0x10 if bits == 8 else 0) | (sa >> 16 & 0xF)
            struct.pack_into('>HHHH', r, 2, r0, sa & 0xFFFF, nsa, nea)
            if times:
                r[0x19] = min(127, L['base'] + 12 * times)
            r[LAYER_VEL] = (r[LAYER_VEL] + bv) & 0xFF
            r[LAYER_PEG] = (r[LAYER_PEG] + bp) & 0xFF
            r[LAYER_PLFO] = (r[LAYER_PLFO] + bl) & 0xFF
            out_voices += bytes(r)
    offs = [head + o for o in toff]
    o = head + len(tables)
    for ref, v, ls in chosen: offs.append(o); o += 4 + 0x20 * len(ls)
    out = bytearray(b''.join(struct.pack('>H', x) for x in offs) + tables + out_voices)
    for p_, data in sdata:
        out += bytes(p_ - len(out)) + data
    return bytes(out), [(sk, samples[sk]) for sk in samples]


def _step_of(b):
    s = b[0]
    if s < 0x80: return b[4]
    if s == 0x82: return b[1]
    if s & 0xF0 in (0xB0, 0xA0): return b[3]
    if s & 0xF0 in (0xC0, 0xD0, 0xE0): return b[2]
    return 0


def edit_stream(d, so, newp, loop):
    """the song edited in its own byte stream, references kept: program changes and the bank selects before them
    rewritten by newp {(bank, program): (bank, program)}, the loop markers moved (loop: 'keep', None or [start, end]
    ticks; a marker goes before the events of its tick). None when an edit would fall inside a block a reference
    replays (its replays would change too) or a channel plays with no program change of its own: then the caller
    flattens the song (encode)"""
    base = so + S.be16(d, so + 4)
    items, p = [], base                                # top-level events: [pos, bytes]
    while True:
        n = S._len(d, p); items.append([p, bytearray(d[p:p + n])])
        if d[p] == 0x83: break
        p += n
    if any(b[0] in TIME_EXT for _, b in items): return None   # a time prefix moves the ticks the markers count in
    idx = {it[0]: k for k, it in enumerate(items)}
    covered, refs = set(), {}
    for k, (p, b) in enumerate(items):
        if b[0] == 0x81:
            t = idx.get(base + S.be16(b, 1))
            if t is None: return None
            refs[k] = t
            covered.update(range(t, t + b[3]))
    # play the song: ticks of the top-level items, the patches program changes and bank selects need
    ticks, tick, bank, ccpos, patch, progd, mbank = [], 0, {}, {}, {}, set(), {}
    def run(k, top):
        nonlocal tick
        b = items[k][1]; s = b[0]
        if s == 0x82 and top: mbank[k] = bank.get(0, 0)
        if s & 0xF0 == 0xB0 and b[1] == 0x20: bank[s & 15] = b[2]; ccpos[s & 15] = k
        elif s & 0xF0 == 0xC0:
            ch = s & 15
            progd.add(ch)
            nb, np_ = newp.get((bank.get(ch, 0), b[1]), (bank.get(ch, 0), b[1]))
            for key, val in (((k, 1), np_),) + ((((ccpos[ch], 2), nb),) if ch in ccpos else ()):
                if patch.setdefault(key, val) != val: raise ValueError
            if ch not in ccpos and nb != bank.get(ch, 0): raise ValueError
        elif s < 0x80 and (s & 15) not in progd and newp.get((0, 0), (0, 0)) != (0, 0): raise ValueError
        tick += _step_of(b)
    try:
        for k, (p, b) in enumerate(items):
            ticks.append(tick)
            if b[0] == 0x81:
                for j in range(refs[k], refs[k] + b[3]): run(j, False)
            else: run(k, True)
    except ValueError:
        return None
    for (k, off), val in patch.items(): items[k][1][off] = val
    if loop != 'keep':
        # the old markers out (their steps onto the event before), then the new ones in
        for k in [k for k, (p, b) in enumerate(items) if b[0] == 0x82][::-1]:
            dt = items[k][1][1]
            if k in covered or k == 0: return None
            prev = items[k - 1][1]
            if dt and (k - 1 in covered or prev[0] in (0x81, 0x83) or prev[0] in GATE_EXT or _step_of(prev) + dt > 255):
                # its step can't go onto the event before: channel 0's bank select again carries it (a bank
                # select only takes effect at a program change)
                items[k][1] = bytearray([0xB0, 0x20, mbank.get(k, 0), dt]); continue
            if dt: prev[-1 if prev[0] >= 0x80 else 4] += dt
            del items[k]; del ticks[k]
            covered = {c - (c > k) for c in covered}; refs = {kk - (kk > k): t - (t > k) for kk, t in refs.items()}
        if loop:
            for mark in sorted(int(x) for x in loop)[::-1]:
                k = next((k for k, t in enumerate(ticks) if t >= mark), len(items) - 1)
                if ticks[k] > mark:                    # inside the step of the event before: split it
                    j = k - 1
                    b = items[j][1]
                    if j in covered or b[0] in (0x81, 0x83): return None
                    st = _step_of(b); first = mark - ticks[j]
                    b[-1 if b[0] >= 0x80 else 4] = first
                    items.insert(k, [None, bytearray([0x82, st - first])]); ticks.insert(k, mark)
                else:
                    if k in covered and k - 1 in covered and any(t <= k - 1 and k < t + items[r][1][3] for r, t in refs.items()):
                        return None                    # between two events one reference replays
                    items.insert(k, [None, bytearray([0x82, 0])]); ticks.insert(k, mark)
                covered = {c + (c >= k) for c in covered}; refs = {kk + (kk >= k): t + (t >= k) for kk, t in refs.items()}
    out, pos = bytearray(), []
    for p, b in items:
        pos.append(len(out)); out += b
    for k, t in refs.items():
        struct.pack_into('>H', out, pos[k] + 1, pos[t])
    head = bytearray(d[so:base])
    return bytes(head) + bytes(out)


def fit_ton(lib, voices, loops=None):
    """build_ton at the best quality that fits tone bank 2: 16-bit, else 8-bit, else 8-bit with the largest samples
    at half rate (again and again; loops under SHORT_LOOP samples and notes past 127 keep theirs). -> (bytes, notes)"""
    if not voices: return None, []
    tb, _ = build_ton(lib, voices, loops, 16)
    if len(tb) <= TON_MAX: return tb, []
    halve, notes = {}, ['samples as 8-bit']
    while True:
        tb, used = build_ton(lib, voices, loops, 8, halve)
        if len(tb) <= TON_MAX: return tb, notes
        cands = []
        for ref, keys in voices:
            for k, L in enumerate(S.parse_ton(lib.bank(*ref[:2]))['voices'][ref[2]]['layers']):
                t = halve.get((ref, k), 0)
                if L['base'] + 12 * (t + 1) > 127: continue
                if L['lpctl'] and L['lea'] - L['lsa'] < SHORT_LOOP and t == 0: continue
                cands.append(((L['lea'] + 1) >> t, ref, k))
        if not cands: raise ValueError(f'the tone bank is {len(tb)} bytes and cannot shrink to {TON_MAX}')
        size, ref, k = max(cands)
        halve[(ref, k)] = halve.get((ref, k), 0) + 1
        notes.append(f'{ref[1]} voice {ref[2]} layer {k}: rate / {2 ** halve[(ref, k)]}')


def build_song(lib, recipe):
    """a recipe built: (one-song SEQ bank, its TON or None, report). The TON holds every voice not resident in S3's
    SOUND.TON; bank selects and program changes are rewritten to them (a bank select before every program change)"""
    src = recipe['source']
    tag, name, song = src['disc'], src['file'], int(src.get('song', 0))
    d = lib.bank(tag, name)
    so = S.bank_offsets(d)[song]
    res, tm = tempo_map(d, so)
    ev = flat_events(d, so)
    sp = float(recipe.get('spacing', 1) or 1)          # the gaps between events stretched (the notes' own gates stay)
    if sp != 1:
        if sp < 0.25 or sp > 4: raise ValueError('spacing: between 0.25 and 4')
        ev = [(round(t * sp), b, g) for t, b, g in ev]
        tm = [(round(a * sp), us, round(dt * sp)) for a, us, dt in tm]
    banks = lib.tone_banks(tag, name)
    swaps = {(int(x['bank']), int(x['program'])): voice_ref(x['voice']) for x in recipe.get('instruments', [])}
    loops = {(voice_ref(x['voice']), int(x['layer'])): (x['start'], x['end'], x.get('mode', 1))
             for x in recipe.get('sample_loops', [])}
    looped = {r for r, k in loops}
    # the instruments the song plays: (bank latched at the program change, program) -> keys
    bank, cur, used = {}, {}, {}
    for t, b, g in ev:
        s = b[0]
        if s & 0xF0 == 0xB0 and b[1] == 0x20: bank[s & 15] = b[2]
        elif s & 0xF0 == 0xC0: cur[s & 15] = (bank.get(s & 15, 0), b[1])
        elif s < 0x80: used.setdefault(cur.get(s & 15, (0, 0)), set()).add(b[1])
    plan, order = {}, []
    for k in sorted(used):
        ref = swaps.get(k)
        if ref is None:
            if k[0] not in banks: raise ValueError(f'tone bank {k[0]} of {name} has no file')
            ref = banks[k[0]] + (k[1],)
        resident = ref[:2] == ('S3', 'SOUND.TON') and ref not in looped
        plan[k] = (ref, resident)
        if not resident and ref not in order: order.append(ref)
    keys = {}
    for k, (ref, resident) in plan.items():
        if not resident: keys.setdefault(ref, set()).update(used[k])
    newp = {k: ((0, ref[2]) if resident else (2, order.index(ref))) for k, (ref, resident) in plan.items()}
    # rewrite (for the flattened song): each bank select gets the bank its next program change needs (it keeps its
    # place and step); a program change with no bank select of its own gets one; so does a channel that plays
    # before any program change
    nxt, pend = {}, {}                                 # bank select index -> the program change it serves
    for k, (t, b, g) in enumerate(ev):
        s = b[0]
        if s & 0xF0 == 0xB0 and b[1] == 0x20: pend[s & 15] = k
        elif s & 0xF0 == 0xC0 and (s & 15) in pend: nxt[pend.pop(s & 15)] = k
    served = set(nxt.values())
    out, bank, seen = [], {}, set()
    for k, (t, b, g) in enumerate(ev):
        s = b[0]
        if s & 0xF0 == 0xB0 and b[1] == 0x20:
            bank[s & 15] = b[2]
            if k in nxt:
                nb = newp.get((b[2], ev[nxt[k]][1][1]), (b[2], ev[nxt[k]][1][1]))[0]
                b = bytes([b[0], 0x20, nb, b[3]])
            out.append((t, b, g)); continue
        if s & 0xF0 == 0xC0:
            nb, np_ = newp.get((bank.get(s & 15, 0), b[1]), (bank.get(s & 15, 0), b[1]))
            if k not in served: out.append((t, bytes([0xB0 | (s & 15), 0x20, nb, 0]), 0))
            out.append((t, bytes([s, np_, b[2]]), 0)); seen.add(s & 15); continue
        if s < 0x80 and (s & 15) not in seen:
            nb, np_ = newp.get((0, 0), (0, 0))
            out.append((t, bytes([0xB0 | (s & 15), 0x20, nb, 0]), 0)); out.append((t, bytes([0xC0 | (s & 15), np_, 0]), 0))
            seen.add(s & 15)
        out.append((t, b, g))
    lp = recipe.get('loop', 'keep')
    lt = (S.be16(d, so + 6) - 8) // 8
    if lp not in ('keep', None): lt = tempo_at(tm, int(lp[0]))
    body = edit_stream(d, so, newp, lp) if sp == 1 else None   # in place, references kept, if it can be (a stretched song is written flat)
    if body is not None:
        body = body[:6] + struct.pack('>H', 8 + 8 * max(0, min(lt, len(tm) - 1))) + body[8:]
        seqb = struct.pack('>HI', 1, 6) + body
    else:
        seqb = encode(out, res, tm, lt, lp)
    if len(seqb) > SEQ_MAX: raise ValueError(f'the song is {len(seqb)} bytes (at most {SEQ_MAX})')
    tonb, notes = fit_ton(lib, [(r, sorted(keys[r])) for r in order], loops)
    rep = dict(seq_bytes=len(seqb), ton_bytes=len(tonb) if tonb else 0, notes=notes,
               voices=[dict(disc=r[0], file=r[1], voice=r[2], bank=2, program=i) for i, r in enumerate(order)],
               resident=sorted({plan[k][0][2] for k in plan if plan[k][1]}))
    return seqb, tonb, rep


def recipes():
    """music/*.json: {name: recipe}"""
    out = {}
    if os.path.isdir(RECIPES):
        for f in sorted(os.listdir(RECIPES)):
            if f.endswith('.json'):
                out[f[:-5]] = json.load(open(os.path.join(RECIPES, f), encoding='utf-8'))
    return out
