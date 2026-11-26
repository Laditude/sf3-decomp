"""Shining the Holy Ark's music for SF3Sync (docs/MUSIC_AUDIT.md 4), made from the player's StHA disc
(no game data in the repository).

    python -I stha.py OUT_DIR [--stha "Shining the Holy Ark (USA).bin"] [--first-id 0x48]

Every song of the disc's music banks (MUSIC00-05.MDT, JINGLE.SEQ; duplicates once) becomes a music
group of its own: a one-song SEQ bank and a TON holding only the voices and layers the song plays,
loaded into SF3's tone bank 2 (47,104 bytes). StHA's songs use its tone bank 0 (MUSIC00.TON, 23
voices), which SF3's bank 0 does not match, so their bank selects (CC 0x20, always 0) become 2
and their program changes the new TON's voice numbers; both are rewritten in place. Samples are
8-bit at half rate (low-pass [1 2 1]/4, every second sample; the base note +12 keeps the pitch);
loops shorter than SHORT_LOOP samples keep their rate (halving an odd loop detunes it), and a song
whose TON is still too large has its largest samples halved again until it fits.

MUSIC06.MDT is left out: its one song uses StHA's second tone bank (MUSIC01.TON), 127 KB at 8-bit.
StHA's DSP programs (the MDT headers) are not used: the songs play through SF3's delay effect.

OUT_DIR gets GS-9203/ (the mod folder: PREFIX + nn .SEQ / .TON, named to sort after every ported
and compiled scene file so no other file id moves), music.json (ids and files, for build_sf3x.py
--music) and report.txt."""
import os, sys, json, struct, hashlib, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
from iso import Iso
from seq import be16, bank_offsets, events, song_end, usage, timing, parse_ton, samples16

STHA = os.path.join(HERE, '..', '..', '..', 'Shining the Holy Ark (USA).bin')
SOURCES = ['MUSIC00.MDT', 'MUSIC01.MDT', 'MUSIC02.MDT', 'MUSIC03.MDT', 'MUSIC04.MDT', 'MUSIC05.MDT', 'JINGLE.SEQ']
MDT_BANK = 0xA80            # an MDT is a DSP program (0xA80 bytes) and then the SEQ bank
TONE_BANK = 'MUSIC00.TON'
TON_MAX, SEQ_MAX = 47104, 24576
PREFIX = '_ZZH'
SHORT_LOOP = 400
VOLUME = 100                # SF3's usual per-id volume (its table holds 90-115)


def shrink(vals, layer, times):
    """(values, loop start, loop end) halved `times` times: [1 2 1]/4 low-pass, then every second
    sample from the loop start's parity, so a loop keeps its place (a looping sample's filter wraps
    from the loop end to the loop start)"""
    lsa, lea = layer['lsa'], layer['lea']
    for _ in range(times):
        n = lea + 1
        loop = layer['lpctl'] != 0 and lsa < lea
        def x(i):
            if i < 0: return vals[0]
            if i > lea: return vals[lsa + (i - lea - 1) % (lea - lsa + 1)] if loop else vals[lea]
            return vals[i]
        ph = lsa & 1 if loop else 0
        vals = [(x(i - 1) + 2 * x(i) + x(i + 1)) >> 2 for i in range(ph, n, 2)]
        lsa, lea = (lsa - ph) >> 1, (lea - ph) >> 1
        lea = min(lea, len(vals) - 1)
    return vals, lsa, lea


def to8(vals):
    return bytes((max(-128, min(127, (v + 128) >> 8))) & 0xFF for v in vals)


def build_ton(ton, tdata, keys, extra=None):
    """TON for one song: the used programs as voices 0.. (sorted), each with the layers its keys
    reach. extra: {sample key: additional halvings} (the squeeze). -> (bytes, program map, notes)"""
    extra = extra or {}
    progs = sorted(p for p in keys if p is not None)
    pmap = {p: i for i, p in enumerate(progs)}
    voices, samples, sdata, notes = [], {}, [], []
    for p in progs:
        v = ton['voices'][p]
        ls = [l for l in v['layers'] if any(l['lo'] <= k <= l['hi'] for k in keys[p])]
        voices.append((v, ls))
    head = 2 * (4 + len(voices))
    voff = head + len(ton['tables'])
    vsize = sum(4 + 0x20 * len(ls) for v, ls in voices)
    pos = voff + vsize
    out_voices = b''
    for v, ls in voices:
        hdr = bytearray(v['hdr']); hdr[2] = (len(ls) - 1) & 0xFF
        out_voices += bytes(hdr)
        for l in ls:
            sk = (l['sa'], l['lsa'], l['lea'], l['lpctl'], l['pcm8'])
            loop_len = l['lea'] - l['lsa'] + 1
            times = 0 if (l['lpctl'] and loop_len < SHORT_LOOP) or l['base'] + 12 > 127 else 1
            times += extra.get(sk, 0)
            while times and l['base'] + 12 * times > 127: times -= 1
            if (sk, times) not in samples:
                vals, lsa, lea = shrink(samples16(tdata, l), l, times)
                data = to8(vals[:lea + 1])
                pos += pos & 1
                samples[(sk, times)] = (pos, lsa, lea)
                sdata.append((pos, data)); pos += len(data)
                if times != 1: notes.append(f'sample {l["sa"]:#x} ({l["lea"] + 1} samples): rate / {2 ** times}')
            sa, lsa, lea = samples[(sk, times)]
            r = bytearray(l['raw'])
            r0 = (be16(r, 2) & ~0x1F) | 0x10 | (sa >> 16 & 0xF)
            struct.pack_into('>HHHH', r, 2, r0, sa & 0xFFFF, lsa, lea)
            r[0x19] = l['base'] + 12 * times
            out_voices += bytes(r)
    offs = [head + o for o in ton['toff']]
    o = voff
    for v, ls in voices: offs.append(o); o += 4 + 0x20 * len(ls)
    out = bytearray(b''.join(struct.pack('>H', x) for x in offs) + ton['tables'] + out_voices)
    for p_, data in sdata:
        out += bytes(p_ - len(out)) + data
    return bytes(out), pmap, notes, samples


def build_seq(d, so, pmap):
    """one-song SEQ bank: bank selects -> 2, programs renumbered (in place)"""
    end = song_end(d, so)
    body = bytearray(d[so:end])
    for p, b in events(d, so):
        q = p - so
        if b[0] & 0xF0 == 0xB0 and b[1] == 0x20: body[q + 2] = 2
        elif b[0] & 0xF0 == 0xC0: body[q + 1] = pmap[b[1]]
    return struct.pack('>HI', 1, 6) + bytes(body)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--stha', default=STHA)
    ap.add_argument('--first-id', type=lambda v: int(v, 0), default=0x48)
    a = ap.parse_args()
    iso = Iso(a.stha); files = {e['name']: e for e in iso.walk()}
    rd = lambda n: iso.read(files[n]['lba'], files[n]['size'])
    tdata = rd(TONE_BANK); ton = parse_ton(tdata)
    mod = os.path.join(a.out, 'GS-9203'); os.makedirs(mod, exist_ok=True)
    for f in os.listdir(mod):
        if f.startswith(PREFIX): os.remove(os.path.join(mod, f))
    songs, seen, report = [], {}, [f'Shining the Holy Ark music from {a.stha}: tone bank {TONE_BANK}, '
                                    f'{len(ton["voices"])} voices']
    for src in SOURCES:
        d = rd(src)
        if src.endswith('.MDT'): d = d[MDT_BANK:]
        for i, so in enumerate(bank_offsets(d)):
            end = song_end(d, so)
            h = hashlib.sha1(d[so:end]).hexdigest()
            if h in seen:
                songs[seen[h]]['where'].append(f'{src}#{i}'); continue
            seen[h] = len(songs)
            songs.append(dict(where=[f'{src}#{i}'], d=d, so=so))
    out, total = [], 0
    for k, s in enumerate(songs):
        d, so = s['d'], s['so']
        keys, banks = usage(d, so)
        if banks - {0}: raise SystemExit(f'{s["where"][0]}: tone banks {banks} (only bank 0 is converted)')
        extra = {}
        while True:
            tb, pmap, notes, used = build_ton(ton, tdata, keys, extra)
            if len(tb) <= TON_MAX: break
            # squeeze: halve the largest sample that can still go lower
            cand = sorted(((len(samples16(tdata, dict(sa=sk[0], lea=sk[2], pcm8=sk[4]))) >> t, sk)
                           for (sk, t) in used), reverse=True)
            for size, sk in cand:
                base = next(l['base'] for v in ton['voices'] for l in v['layers']
                            if (l['sa'], l['lsa'], l['lea'], l['lpctl'], l['pcm8']) == sk)
                if base + 12 * (2 + extra.get(sk, 0)) <= 127:
                    extra[sk] = extra.get(sk, 0) + 1; break
            else:
                raise SystemExit(f'{s["where"][0]}: TON {len(tb)} bytes, cannot shrink below {TON_MAX}')
        sb = build_seq(d, so, pmap)
        if len(sb) > SEQ_MAX: raise SystemExit(f'{s["where"][0]}: SEQ {len(sb)} bytes > {SEQ_MAX}')
        name = f'{PREFIX}{k + 1:02d}'
        open(os.path.join(mod, name + '.SEQ'), 'wb').write(sb)
        open(os.path.join(mod, name + '.TON'), 'wb').write(tb)
        secs, loop = timing(d, so)
        mid = a.first_id + k
        out.append(dict(id=mid, seq=name + '.SEQ', ton=name + '.TON', volume=VOLUME, where=s['where'],
                        seconds=round(secs, 1), loop=[round(x, 1) for x in loop] if loop else None,
                        programs=sorted(pmap), ton_bytes=len(tb), seq_bytes=len(sb)))
        total += len(tb) + len(sb)
        report.append(f'  {mid:#04x} {name} {",".join(s["where"]):34s} {secs:6.1f}s '
                      f'{"loop " + "-".join(f"{x:.1f}" for x in loop) if loop else "once":16s} programs '
                      f'{sorted(pmap)}: TON {len(tb)}, SEQ {len(sb)}' + ''.join(f'; {n}' for n in notes))
    if a.first_id + len(out) - 1 > 0xEC: raise SystemExit('music ids past 0xEC (0xED-0xEF: Unbroken Music's requests, options.h UM_OVER .. UM_END)')
    report.append(f'{len(out)} songs, ids {a.first_id:#04x}-{a.first_id + len(out) - 1:#04x}, {2 * len(out)} files, '
                  f'{total} bytes (MUSIC06.MDT left out: MUSIC01.TON voices, 127 KB at 8-bit)')
    json.dump(dict(first_id=a.first_id, prefix=PREFIX, songs=out), open(os.path.join(a.out, 'music.json'), 'w', encoding='utf-8'), indent=1)
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(report) + '\n')
    print('\n'.join(report))


if __name__ == '__main__':
    main()
