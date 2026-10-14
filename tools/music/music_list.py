"""Every music id SF3Sync can play, with its source, length and where the scenes use it
(docs/MUSIC_AUDIT.md). Read from the player's Scenario 3 disc; Shining the Holy Ark's ids from the
build's music.json (tools/music/stha.py); scenario-bank usage from the ports' scenes.json.

    python -I music_list.py OUT.csv [--work WORK]

Columns: id, kind (music / jingle / StHA music / StHA jingle), source (file #song; "resident" =
SOUND.DAT's bank), tone file (bank 2), volume, seconds (one pass), loop (start-end seconds), where
the scene tables use it (S3 rows with their location names; the S1, S2 and PD banks' scene files),
then two empty columns for a title and notes. Ids used only from scripts or battle tables show no
scene. The jingles (0x100-0x109) play through the effect queue."""
import os, sys, csv, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'disc')); sys.path.insert(0, os.path.join(HERE, '..', 'text'))
from iso import Iso
import x5lib
from seq import bank_offsets, timing

B1ST = 0x06004000
GROUPS, TONES, IDMAP, VOLUME = 0x06021558, 0x06021650, 0x06021680, 0x0602182C
N_GROUPS, N_TONES = 31, 12
SOUND_DAT = 0x4E040                     # SOUND.DAT's sound-RAM address: jingles (bank 1), resident songs (bank 2)
JINGLES, RESIDENT = 0x65680 - SOUND_DAT, 0x66BC0 - SOUND_DAT
SCENES = (0x57D0, 169)                  # S3 X002: scene table offset, rows (music = column 4)
LOCATION = 0x20A                        # S3 location names: 0x20A + row
MONSTER = 0x648                         # S3 monster names: 0x648 + monster
X007, PAIRS, PARTY = 0x06054500, 0x0605D6D4, 0x0605D714   # battle-turn music: 31 (monster, id) pairs; party 4 x 3
UNPROMOTED = {0x9214: 0x01, 0x9217: 0x01, 0x921A: 0x03}    # SF3Sync's party table (tools/fixes unpromoted_music)


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('out')
    ap.add_argument('--work', default='P:/Projects/Modding - SF3 Project/Work')
    a = ap.parse_args()
    iso = Iso(x5lib.DISCS['S3']); ent = list(iso.walk()); f = {e['name']: e for e in ent}; by = {e['dirindex']: e for e in ent}
    rd = lambda n: iso.read(f[n]['lba'], f[n]['size'])
    rdi = lambda i: iso.read(by[i]['lba'], by[i]['size'])
    fst, x002, sdat = rd('1ST.BIN'), rd('X002.BIN'), rd('SOUND.DAT')
    w32 = lambda addr: struct.unpack_from('>I', fst, addr - B1ST)[0]
    groups = [(w32(GROUPS + 8 * g), w32(GROUPS + 8 * g + 4)) for g in range(N_GROUPS)]
    tones = [w32(TONES + 4 * t) for t in range(N_TONES)]
    first = {}                                          # id -> (group, song), first group listing it
    p = IDMAP
    while (g := struct.unpack_from('>h', fst, p - B1ST)[0]) != -1:
        p += 2
        while (i := struct.unpack_from('>h', fst, p - B1ST)[0]) != -1:
            first.setdefault(i, (g, struct.unpack_from('>h', fst, p + 2 - B1ST)[0])); p += 4
        p += 2
    names = None
    for name, idx, data in x5lib.iter_x5('S3'):
        if name == 'X5SAMPLE.BIN': names = x5lib.X5(data, name).strings; break
    loc = lambda r: x5lib.codes_to_text(names[LOCATION + r]).rstrip('\0').strip() if names else f'row {r}'
    use = {}
    for r in range(SCENES[1]):
        m = struct.unpack_from('>8H', x002, SCENES[0] + 16 * r)[4]
        use.setdefault(m, {}).setdefault('S3', []).append(loc(r))
    for tag in ('S1', 'S2', 'PD'):
        pj = os.path.join(a.work, 'port', f'{tag}bank', 'scenes.json')
        if not os.path.exists(pj): continue
        rows = list(json.load(open(pj, encoding='utf-8'))['banks'].values())[0]['rows']
        for r in rows:
            if 'not ported' in r.get('note', ''): continue
            fn = r['note'].split('(')[-1].rstrip(')').replace('.BIN', '') if '(' in r['note'] else r['note']
            use.setdefault(int(r['music'], 16), {}).setdefault(tag, []).append(fn)
    x007 = bytearray(rd('X007.BIN'))
    for o, v in UNPROMOTED.items(): x007[o] = v
    mon = lambda m: x5lib.codes_to_text(names[MONSTER + m]).rstrip(chr(0)).strip() if names else f'monster {m:#x}'
    battle = {}
    for k in range(31):
        m, v = x007[PAIRS - X007 + 2 * k], x007[PAIRS - X007 + 2 * k + 1]
        battle.setdefault(v, []).append(mon(m))
    party = sorted(set(x007[PARTY - X007:PARTY - X007 + 12]))
    def note(mid):
        out = []
        if mid in party: out.append('battle: party turns')
        if mid == 0x05: out.append('battle: enemy turns (default)')
        if mid == 0x38: out.append('battle: character 58 (X007)')
        if mid in battle: out.append('battle: turns of ' + ', '.join(dict.fromkeys(battle[mid])))
        return '; '.join(out)
    def where(mid):
        u = use.get(mid, {}); out = []
        for tag in ('S3', 'S2', 'S1', 'PD'):
            if tag in u:
                xs = list(dict.fromkeys(u[tag]))
                out.append(f'{tag} {len(u[tag])}: ' + ', '.join(xs[:6]) + (f' +{len(xs) - 6}' if len(xs) > 6 else ''))
        return '; '.join(out)
    rows = []
    def song(bank, k):
        offs = bank_offsets(bank); secs, loop = timing(bank, offs[k])
        return round(secs, 1), (f'{loop[0]:.1f}-{loop[1]:.1f}' if loop else '')
    for mid in range(1, 0x48):
        if mid not in first: rows.append([f'0x{mid:02X}', 'music', 'not mapped', '', '', '', '', '', '', '']); continue
        g, k = first[mid]
        seqf, tone = groups[g]
        if g == 0: src, bank = f'resident #{k}', sdat[RESIDENT:]
        else: src, bank = f'{by[seqf]["name"].replace(".SEQ", "")} #{k}', rdi(seqf)
        try: secs, loop = song(bank, k)
        except (IndexError, struct.error, ValueError): secs, loop = '', 'song missing (MUSIC_AUDIT 5)'
        ton = by[tones[tone]]['name'].replace('.TON', '') if tone != 99 else ''
        rows.append([f'0x{mid:02X}', 'music', src, ton, fst[VOLUME - B1ST + mid], secs, loop, where(mid), '', note(mid)])
    for k in range(len(bank_offsets(sdat[JINGLES:]))):
        secs, loop = song(sdat[JINGLES:], k)
        rows.append([f'0x{0x100 + k:03X}', 'jingle', f'jingle #{k}', '', '', secs, loop, '', '', ''])
    mj = os.path.join(a.work, 'build', 'music', 'music.json')
    if os.path.exists(mj):
        for s in json.load(open(mj, encoding='utf-8'))['songs']:
            kind = 'StHA jingle' if s['where'][0].startswith('JINGLE') else 'StHA music'
            rows.append([f'0x{s["id"]:02X}', kind, ', '.join(s['where']).replace('.MDT', '').replace('.SEQ', ''),
                         s['ton'].replace('.TON', ''), s['volume'], s['seconds'],
                         f'{s["loop"][0]:.1f}-{s["loop"][1]:.1f}' if s['loop'] else '', '', '', ''])
    with open(a.out, 'w', encoding='utf-8', newline='') as fh:
        w = csv.writer(fh)
        w.writerow(['id', 'kind', 'source (file #song)', 'tone file', 'volume', 'seconds', 'loop (s)',
                    'used by scene rows', 'your title', 'notes'])
        w.writerows(rows)
    print(f'{len(rows)} ids -> {a.out}')


if __name__ == '__main__':
    main()
