"""The Campaign select's overlay (docs/BUILDER_GUIDE.md "Campaign select"; switch OPT_CAMPAIGN_SELECT; decomp/s3/campsel.c,
decomp/include/campsel.h): campsel.c compiled as the modules are (hybrid.py's flags), linked at 0x06078000 with its entry
first and the data block after the code, padded to CAMPSEL_CODE (32 KB: the part a scene loads), then the entries'
banners (tools/decomp/campsel_art.py: the user's 15 Nov 2026 mockup banners composed from the player's discs, the
Synchronology's from the user's art). The block holds the entries' names and info lines, written here from
tools/builder/text/wording.xlsx (keys game.campaign.<entry>.name / .info / .info_off), which entries are open on this
disc (`--open`) and which banner each shows. The file goes on the disc as an added file (decomp_image.py --add
_CAMPSEL.BIN=...; the builder takes its id, as the specials block's, and builds the title scene with -DCAMPSEL_FILE=id).

    python -I tools/decomp/campsel_build.py [--open scenario3,scenario1,...] [--out DIR] [--sync-art PNG|none] [--no-art]
                                            [--logo TAG=PATH]

--open names the entries a player can choose on the image being built: scenario1, scenario2, scenario3 (their banks'
new games), later synchronology, gaiden, challenge, options, extras; default scenario3 (the Scenario 3 image: one bank).
--sync-art: the Synchronology's 160 x 52 banner (default campsel_art.SYNC_ART, the developer's copy of the user's art;
none: its name). --no-art: no banners (every entry's name, as the first version). --logo TAG=PATH: a title picture the
build changed (banks_build.py title_logo_root: S3's with FIX_TITLE_COLUMN), read in place of that disc's LOGO.SPR.
DIR defaults to Work/decomp_build/S3/campsel: _CAMPSEL.BIN, campsel.map, campsel.txt, banners/<entry>.png (to look at)."""
import os, re, sys, shutil, struct, argparse, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'builder')]
import hybrid                                              # noqa: E402
from paths import WORK                                     # noqa: E402
import campsel_text                                        # noqa: E402
import campsel_art                                         # noqa: E402

BASE = 0x06078000
END = 0x06080000                                           # X013's start: the overlay and its block end below it
CODE = END - BASE                                          # campsel.h CAMPSEL_CODE: the code part, then the banners
BUF = 0x06079000                                           # campsel.c CS_BUF: the banners' read buffer, to END
MAGIC = 0x43534C32                                         # 'CSL2'
NO_BANNER = 0xFF
OUT = os.path.join(WORK, 'decomp_build', 'S3', 'campsel')
SRC = os.path.join(ROOT, 'decomp', 's3', 'campsel.c')
INC = os.path.join(ROOT, 'decomp', 'include')
ACT_BANK, ACT_OPTIONS, ACT_SYNC = 0x10, 0x20, 0x30           # campsel.h
# the list's order (the user, 20 Nov 2026: Synchronology at the top) and what each entry starts: the bank of a scenario's
# new game (0 S3, 1 S1, 2 S2), the Synchronology's room (S3's as the placeholder, 23 Nov 2026: open once its campaign is
# built), or nothing built yet (0)
ENTRIES = [('synchronology', ACT_SYNC), ('scenario1', ACT_BANK + 1), ('scenario2', ACT_BANK + 2), ('scenario3', ACT_BANK + 0),
           ('gaiden', 0), ('challenge', 0), ('options', ACT_OPTIONS), ('extras', 0)]


def text(entry, part):
    t = campsel_text.entry_text(entry)[part]
    if t == f'game.campaign.{entry}.{part}': sys.exit(f'campsel_build: no wording for game.campaign.{entry}.{part} (tools/builder/wording.py check)')
    if not all(32 <= ord(c) < 127 for c in t): sys.exit(f'campsel_build: game.campaign.{entry}.{part} is not plain ASCII (the engine font only)')
    return t


def block(open_, banner_of=None, art_bytes=0):
    """the data block (campsel.h): magic, count, the art's offset and size, 12-byte rows (open, action, banner, 0, name,
    info, off, 0), then the strings. BANNER_OF: {entry: its banner's number in the art}"""
    banner_of = banner_of or {}
    strs, at = bytearray(), {}
    head = 16 + 12 * len(ENTRIES)
    def put(s):
        if s not in at:
            at[s] = head + len(strs)
            strs.extend(s.encode('ascii') + b'\0')
        return at[s]
    rows = []
    for name, act in ENTRIES:
        rows.append((1 if name in open_ else 0, act, banner_of.get(name, NO_BANNER), 0, put(text(name, 'name')),
                     put(text(name, 'info')), put(text(name, 'info_off')), 0))
    out = (struct.pack('>IIII', MAGIC, len(ENTRIES), CODE if art_bytes else 0, art_bytes)
           + b''.join(struct.pack('>BBBBHHHH', *r) for r in rows) + bytes(strs))
    return out + bytes(-len(out) % 4)


def art(sync_art, out, logos=None):
    """the banners (campsel_art.py) in the list's order: ({entry: number}, the art's bytes padded to whole sectors, report
    lines); each banner also written to OUT/banners/<entry>.png. LOGOS: campsel_art.banners'"""
    import pngio
    rep = []
    made = campsel_art.banners(sync_art, rep, logos)
    order = [n for n, _ in ENTRIES if n in made]
    data = b''.join(campsel_art.words(made[n]) for n in order)
    os.makedirs(os.path.join(out, 'banners'), exist_ok=True)
    for n in order:
        pngio.write(os.path.join(out, 'banners', n + '.png'), campsel_art.W, campsel_art.H,
                    [tuple(campsel_art.E[v] for v in p) for row in made[n] for p in row])
    return {n: k for k, n in enumerate(order)}, data + bytes(-len(data) % 2048), rep


def hybrid_free_record(out, name):
    """(data-only) the layout record's text of OUT/NAME (dataonly.py: SF3_LAYOUT; OUT relative to BANKS_DIR)"""
    import json, gzip
    p = os.environ.get('SF3_LAYOUT')
    rel = os.path.relpath(os.path.abspath(out), os.path.abspath(os.environ['BANKS_DIR'])).replace(os.sep, '/') + '/' + name
    with (gzip.open if p.endswith('.gz') else open)(p, 'rt', encoding='utf-8') as f: rec = json.load(f)
    if rel not in rec['files']: sys.exit(f'data-only: the layout record has no {rel}')
    return rec['files'][rel]


def build(open_, out, sync_art=campsel_art.SYNC_ART, with_art=True, logos=None):
    os.makedirs(out, exist_ok=True)
    banner_of, art_data, art_rep = art(sync_art, out, logos) if with_art else ({}, b'', ['no banners (--no-art)'])
    if os.environ.get('SF3_DATA_ONLY') == '1':             # (dataonly.py) no compile: zeros for the code, the block at the recorded place
        nm = hybrid_free_record(out, 'campsel.map')
        syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in nm.splitlines()) if len(p) == 3}
        data = bytearray(syms['_cs_file_end'] - BASE)
        blk = block(open_, banner_of, len(art_data))
        data[syms['_cs_block'] - BASE:syms['_cs_block'] - BASE + len(blk)] = blk
        open(os.path.join(out, 'campsel.map'), 'w', encoding='utf-8', newline=chr(10)).write(nm)
        return _finish(open_, out, bytes(data), syms, banner_of, art_data, art_rep)
    tmp = os.path.join(WORK, 'tmp')
    os.makedirs(tmp, exist_ok=True)
    work = tempfile.mkdtemp(prefix='campsel_', dir=tmp)
    try:
        obj, so, s, ld, elf, binf = (os.path.join(work, n) for n in
                                     ('campsel.o', 'head.o', 'head.s', 'campsel.ld', 'campsel.elf', 'campsel.bin'))
        flags = list(hybrid.CFLAGS)
        if '-DOPT_CAMPAIGN_SELECT=1' not in flags: flags.append('-DOPT_CAMPAIGN_SELECT=1')
        hybrid.run([hybrid.tool('gcc'), *flags, '-I', INC, '-c', SRC, '-o', obj])
        open(os.path.join(work, 'block.bin'), 'wb').write(block(open_, banner_of, len(art_data)))
        open(s, 'w', encoding='utf-8', newline='\n').write('\n'.join([
            '\t.section .head,"ax"', '\t.align 2', '\t.global _cs_entry', '_cs_entry:',
            '\tmov.l\t1f,r0', '\tjmp\t@r0', '\tnop', '\t.align 2', '1:\t.long\t_cs_main',
            '\t.section .block,"a"', '\t.align 2', '\t.global _cs_block', '_cs_block:', '\t.incbin "block.bin"',
            '\t.align 2', '']))
        cwd = os.getcwd()
        os.chdir(work)                                     # .incbin finds block.bin here (the paths have spaces)
        try:
            hybrid.run([hybrid.tool('as'), '-big', '-o', so, s])
        finally:
            os.chdir(cwd)
        lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        lds += ['SECTIONS {', f'  . = 0x{BASE:08X};', '  .head : { KEEP(*(.head)) }', '  .text : { *(.text*) }',
                '  .rodata : { *(.rodata*) }', '  .data : { *(.data*) }', '  .block : { KEEP(*(.block)) }',
                '  _cs_file_end = .;', '  .bss (NOLOAD) : { _cs_bss = .; *(.bss*) *(COMMON) . = ALIGN(4); _cs_bss_end = .; }',
                '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(lds) + '\n')
        hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, so, obj])
        nm = hybrid.run([hybrid.tool('nm'), '-n', elf])
        und = re.findall(r'^\s+U\s+(\S+)$', nm, re.M)
        if und: sys.exit(f'the Campaign select names undefined symbols: {und}')
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-R', '.bss', elf, binf])
        syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in nm.splitlines()) if len(p) == 3}
        open(os.path.join(out, 'campsel.map'), 'w', encoding='utf-8', newline='\n').write(nm)
        data = open(binf, 'rb').read()
    finally:
        shutil.rmtree(work, ignore_errors=True)
    return _finish(open_, out, data, syms, banner_of, art_data, art_rep)


def _finish(open_, out, data, syms, banner_of, art_data, art_rep):
    if syms.get('_cs_entry') != BASE: sys.exit('the entry is not at the overlay\'s start')
    if len(data) != syms['_cs_file_end'] - BASE: sys.exit('the file is not the sections laid out')
    if syms['_cs_bss_end'] > END or syms['_cs_file_end'] > END: sys.exit('the Campaign select does not fit below X013')
    if syms['_cs_file_end'] > BUF: sys.exit(f'the Campaign select\'s code and block reach its read buffer ({BUF:08X}, campsel.c CS_BUF)')
    if syms['_cs_bss_end'] != syms['_cs_bss']: sys.exit('the Campaign select has state: it keeps none')
    code = len(data)
    data += bytes(CODE - len(data))                        # the code part: CAMPSEL_CODE bytes, whole sectors
    data += art_data
    open(os.path.join(out, '_CAMPSEL.BIN'), 'wb').write(data)
    rep = (f'campsel: {len(data)} bytes, code {code} at {BASE:08X} (entry {syms["_cs_entry"]:08X}, main '
           f'{syms["_cs_main"]:08X}) in its {CODE}-byte part, then {len(banner_of)} banners ({len(art_data)} bytes: '
           f'{", ".join(n for n, _ in ENTRIES if n in banner_of) or "none"}); open: {", ".join(sorted(open_)) or "none"}')
    open(os.path.join(out, 'campsel.txt'), 'w', encoding='utf-8', newline='\n').write(
        rep + '\n' + ''.join('  ' + ln + '\n' for ln in art_rep))
    print(rep)
    return os.path.join(out, '_CAMPSEL.BIN')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--open', default='scenario3', help='NAME,NAME: the entries a player can choose')
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--sync-art', default=campsel_art.SYNC_ART, help='the Synchronology\'s 160 x 52 banner (PNG; none: '
                                                                     'its name)')
    ap.add_argument('--no-art', action='store_true', help='no banners: every entry\'s name')
    ap.add_argument('--logo', action='append', default=[], help='TAG=PATH: a title picture the build changed, the banner\'s '
                                                                  'source in place of that disc\'s LOGO.SPR (S3=..., FIX_TITLE_COLUMN)')
    o = ap.parse_args()
    names = {n for n, _ in ENTRIES}
    open_ = {x for x in o.open.split(',') if x}
    if open_ - names: sys.exit(f'--open: unknown {sorted(open_ - names)}; entries: {sorted(names)}')
    logos = {}
    for x in o.logo:
        tag, _, p = x.partition('=')
        if not tag or not os.path.isfile(p): sys.exit(f'--logo {x}: TAG=PATH of an existing file')
        logos[tag] = p
    build(open_, o.out, None if o.sync_art == 'none' else o.sync_art, not o.no_art, logos)


if __name__ == '__main__':
    main()
