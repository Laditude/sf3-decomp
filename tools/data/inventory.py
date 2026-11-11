"""Inventory of every file on the four discs (docs/DATA_FORMATS.md): which format each file is, its size and SHA-1, and
whether the same bytes are on another disc.

    python -I tools/data/inventory.py            # all four discs -> Work/assets/inventory.csv, formats.csv

inventory.csv: one row per file per disc: disc, file, dirindex (the engine's file id: the directory index), lba, size,
format, sha1, identical_elsewhere (the other discs' files with the same bytes, `DISC:NAME`, space-separated).
formats.csv: per format and disc: files, bytes, and how many of them are byte-identical on another disc.

Reads the player's discs only; writes to Work/assets (nothing from the discs goes into the repository)."""
import os, re, sys, struct, hashlib, collections

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common                                                        # noqa: E402

OUT = os.path.join(common.PROJECT, 'Work', 'assets')

# (pattern on the file name, format id); the first match wins. The format ids are DATA_FORMATS.md's section names.
RULES = [
    (r'1ST\.BIN', 'boot'),
    (r'X0\d\d\.BIN', 'module'),
    (r'X1.+\.BIN', 'scene'),
    (r'X2ST\d+\.BIN', 'stage'),
    (r'X3.+\.BIN', 'effect_s12'),
    (r'X4EN\d+\.BIN', 'battle_bg_s1'),
    (r'X4(BLUE|SF\dWK)\.BIN', 'overlay_x4'),
    (r'X5.+\.BIN', 'text'),
    (r'X8PC\d+[A-HX]\.BIN', 'model_char'),
    (r'X8PC\d+\.BIN', 'model'),
    (r'X8AN\d+\.BIN', 'model_anim_s1'),
    (r'X9EFFDAT\.BIN', 'effect_table'),
    (r'X.+\.CHR', 'chr'),
    (r'(CB[EFPW]\d+|ENEMY|ENEMYS\d?)\.CHP', 'chp'),
    (r'FACE32[A-Z]?\.DAT', 'face32'),
    (r'FACE64[A-Z]\.DAT', 'face64'),
    (r'KAO\d+\.DAT', 'kao'),
    (r'.+\.MPD', 'mpd'),
    (r'.+\.CPK|EDCPK\.DAT', 'movie'),
    (r'.+\.SEQ', 'seq'),
    (r'.+\.TON', 'ton'),
    (r'SOUND\.ENV', 'sound_env'),
    (r'SOUND\.DAT', 'sound_dat'),
    (r'VOICE(EG)?\.DAT', 'voice'),
    (r'.+\.SPR', 'spr'),
    (r'(LOGO(BG|BLK|NEW)|NSLOGOS?|THREES?)\.BIN', 'picture_bin'),
    (r'MGCIRCLE\.BIN', 'mgcircle'),
    (r'BTLENKEI\.DAT', 'battle_bg'),
    (r'(ITEM|BOTAN)_CG\.DAT', 'icons'),
    (r'EFFECT\.BIN', 'effect'),
    (r'JIJIJANE\.DAT', 'jijijane'),
    (r'ILLUST\.ILD', 'illust'),
    (r'DEBUG\.FNT', 'font_debug'),
    (r'.+\.TXT', 'disc_text'),
    (r'CDDA\d+', 'cdda_stub'),
]
_RULES = [(re.compile(p + r'$'), f) for p, f in RULES]

# formats that hold processor code: SH-2 (modules, scenes, effect overlays: each starts with the 12-byte export stubs
# d001 402b 0009 0009 <address>) or the sound CPU's 68000 code (SOUND.ENV: the driver and its area map). Every other
# format is data (the scan below finds no function epilogue in any of their files).
CODE = {'boot': 'SH-2 code and its tables (1ST)', 'module': 'SH-2 code and tables, export stubs',
        'scene': 'SH-2 code and tables, header slots', 'effect_s12': 'SH-2 overlay, export stubs',
        'effect': 'SH-2 overlays (32 KB blocks, export stubs) linked against X014',
        'sound_env': '68000 sound driver + area map'}
# media the scan skips (big, and their own format says what they are)
NO_SCAN = {'movie', 'voice', 'cdda_stub'}


def classify(name):
    for rx, fmt in _RULES:
        if rx.match(name): return fmt
    return 'unknown'


def code_scan(b):
    """(SH-2 epilogues: lds.l @r15+,pr followed within 5 words by rts; 68000 epilogues: rts after movem.l (sp)+ or
    unlk): function ends; data shows none (checked on every data file of the four discs)"""
    def words_at(o, k): return struct.unpack_from(f'>{k}H', b, o) if 0 <= o and o + 2 * k <= len(b) else ()
    sh = m68 = 0
    for m in _SH_END.finditer(b):
        o = m.start()
        if o % 2 == 0 and 0x000B in words_at(o + 2, 5): sh += 1
    for m in _M68_END.finditer(b):
        o = m.start()
        if o % 2 == 0 and (0x4CDF in words_at(o - 8, 4) or 0x4E5E in words_at(o - 6, 3)): m68 += 1
    return sh, m68


_SH_END, _M68_END = re.compile(re.escape(b'\x4f\x26')), re.compile(re.escape(b'\x4e\x75'))


def walk(tag):
    d = common.disc(tag)
    rows = []
    for name, e in sorted(d.files.items(), key=lambda kv: kv[1]['dirindex']):
        data = d.iso.read(e['lba'], e['size']) if e['size'] else b''
        fmt = classify(name)
        sh, m68 = code_scan(data) if fmt not in NO_SCAN else ('', '')
        content = 'mixed' if fmt in CODE else 'data'
        if content == 'data' and ((sh or 0) >= 2 or (m68 or 0) >= 2): content = 'check'
        rows.append(dict(disc=tag, file=name, dirindex=e['dirindex'], lba=e['lba'], size=e['size'],
                         format=fmt, content=content, code_evidence=CODE.get(fmt, ''),
                         sh2_epilogues=sh, m68k_epilogues=m68, sha1=hashlib.sha1(data).hexdigest()))
    return rows


def main():
    os.makedirs(OUT, exist_ok=True)
    rows = []
    for tag in common.TAGS:
        rows += walk(tag)
    by_sha = collections.defaultdict(list)
    for r in rows: by_sha[r['sha1']].append(r)
    for r in rows:
        r['identical_elsewhere'] = ' '.join(f"{o['disc']}:{o['file']}" for o in by_sha[r['sha1']]
                                            if o['disc'] != r['disc'] and r['size'])
    head = ['disc', 'file', 'dirindex', 'lba', 'size', 'format', 'content', 'code_evidence', 'sh2_epilogues',
            'm68k_epilogues', 'sha1', 'identical_elsewhere']
    common.write_csv(os.path.join(OUT, 'inventory.csv'), head, rows)
    summ = collections.OrderedDict()
    for fmt in [f for _, f in RULES] + ['unknown']:
        for tag in common.TAGS:
            rs = [r for r in rows if r['format'] == fmt and r['disc'] == tag]
            if not rs: continue
            summ[(fmt, tag)] = dict(format=fmt, disc=tag, files=len(rs), bytes=sum(r['size'] for r in rs),
                                    identical_elsewhere=sum(1 for r in rs if r['identical_elsewhere']),
                                    identical_bytes=sum(r['size'] for r in rs if r['identical_elsewhere']),
                                    content=' '.join(sorted({r['content'] for r in rs})),
                                    sh2_epilogues=sum(r['sh2_epilogues'] or 0 for r in rs),
                                    m68k_epilogues=sum(r['m68k_epilogues'] or 0 for r in rs))
    common.write_csv(os.path.join(OUT, 'formats.csv'),
                     ['format', 'disc', 'files', 'bytes', 'identical_elsewhere', 'identical_bytes', 'content',
                      'sh2_epilogues', 'm68k_epilogues'], summ.values())
    print(f'{len(rows)} files -> {OUT}')
    for (fmt, tag), s in summ.items():
        print(f"{fmt:14} {tag}  {s['files']:4}  {s['bytes']:11,}  same elsewhere {s['identical_elsewhere']:4}  "
              f"{s['content']:6} sh2 {s['sh2_epilogues']} 68k {s['m68k_epilogues']}")


if __name__ == '__main__':
    main()
