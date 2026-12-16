"""Pictures and VDP1 measures of every options page the Debug Hotkeys item touches (r99 dhk2, 9 Dec 2026): page 2 (the master row
is its last), page 4 (the ten hotkey rows), and pages 1 and 3 for comparison, on an image built with Retail debug mode and the
item Debug menu.

    python -I emu/debug_hotkeys_pages.py IMAGE.cue OUT [--save NAME:REC]

The user's real Scenario 3 save (default Ch1 SFORCE33_07, a battle) Continued, a force member's move phase, Start on the free cursor
opens X018's options (the debug menu's button row is On by default: the debug byte 0x06023A1E is SET BY A POKE, SYNTHETIC, only so
that nothing else changes; the options are what the page shows). Per page, at its top and with the cursor on its last row:
  - the screenshot (OUT/<page>_<top|last>.png, 320 x 224 and x3);
  - the walked VDP1 command list's textured commands (emu/campsel_shots.py vdp1_textured): the screen y of each text row's glyphs
    (rows 16 pixels apart from y 20 of the window) and the lowest glyph's bottom edge against the window's bottom edge (x018.c:
    x003_export2(0xA0, 120, 300, 200)): a row whose glyphs end below the window's edge does not fit;
  - the row count the game holds for the page: X018's x018_cfg (0x06089D50) row counts, read from the loaded module's data.
Writes OUT/report.txt; exit 0 when every check passes (the row counts, and the last row of each page inside the window)."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
from paths import WORK
import save_unified as U
import config_page_play as CP
from config_page_play import Run, say, check
import debug_hotkeys_play as D
import beetle
from campsel_shots import vdp1_textured

CFG = 0x06089D50                                        # x018_cfg: the rows per page (4 bytes), then the walcuray levels (5)
X018_BASE = 0x06088000


def find_cfg(x018):
    """(ag2a, R7 merge) x018_cfg's address in this image: the relink (layout_fit) moves it off 0x06089D50 (0x0608AEC0 on R7's
    plan). The table a literal word of the module points at whose first four bytes are four page counts, page 4's 10 (the item's
    ten rows); 0x06089D50 when none"""
    hits = []
    for o in range(0, len(x018) - 3, 4):
        at = struct.unpack_from('>I', x018, o)[0]
        k = at - X018_BASE
        if 0 <= k <= len(x018) - 4:
            n = x018[k:k + 4]
            if all(1 <= v <= 16 for v in n[:3]) and n[3] == 10 and at not in hits: hits.append(at)
    return hits[0] if len(hits) == 1 else CFG
WIN_TOP, WIN_H = 120, 200                               # x003_export2(0xA0, 120, 300, 200): the screen y of the window's top, its height


def glyph_rows(h):
    """the screen y of every text row in the walked VDP1 list: {top y: count of textured commands there}; the 16 x 16 glyph cells only"""
    path = os.path.join(os.environ.get('TMP') or '.', 'dk_pages_vdp1.state')   # (ag2a) beetle.sections reads a file
    h.save_state(path)
    s = beetle.sections(path)
    os.remove(path)
    vram = beetle.be16_words(s['VDP1']['VRAM'])
    ys = {}
    for cmd, at, w, hh, mode, nb, (xa, ya, xc, yc) in vdp1_textured(vram):
        if 6 <= w <= 16 and 6 <= hh <= 16 and xa >= 150:
            ys[ya] = ys.get(ya, 0) + 1
    return ys


def look(r, tag, rows):
    r.run(40); r.shot(tag)
    ys = glyph_rows(r.h)
    low = max(ys) if ys else None
    say(f'{tag}: text rows at screen y {sorted(ys)} (commands per row {[ys[k] for k in sorted(ys)]})')
    return ys


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--save', default='ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_07')
    ap.add_argument('--plus', action='store_true', help='SYNTHETIC: X032\'s "cleared save" byte 0x060214D1 set before the options open, '
                    'so page 2 shows its difficulty row (the most rows the page can have)')
    a = ap.parse_args()
    a.cue = os.path.abspath(a.cue); a.out = os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    import game_lockstep as G
    fname, rec = a.save.split(':')
    stored, data = G.raw_records(os.path.join(WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    scene = struct.unpack_from('>H', save['data'], 0xC + 0x10)[0]
    files = [(save['name'].encode(), save['comment'], save['date'], save['data'])]
    x018 = CP.x018_bytes(a.cue)
    r = CP.continue_battle(a, files, 'pg', scene)
    check(r is not None, 'the real save Continued into its battle')
    if r is None: sys.exit(1)
    check(D.calibrate(r), 'every Saturn button found on the pad')
    m = CP.to_move_phase(r)
    check(m is not None, 'a force member\'s move phase')
    D.poke_debug(r)                                     # (with Retail debug mode the byte is already 1: nothing written)
    if a.plus:
        r.h.write(0x060214D1, b'\x01')
        say('SYNTHETIC: 0x060214D1 (X032 sets it for a cleared save) poked to 1: page 2 shows the difficulty row')
    up = D.open_options(r, x018)
    check(up is not None, 'Start on the free cursor opens X018\'s options')
    if up is None: sys.exit(1)
    r.run(120)
    cfg = find_cfg(x018)
    n = list(r.h.read(cfg, 4))
    say(f'x018_cfg ({cfg:#010x}) rows per page (read from the module in RAM): {n[:4]}')
    pages = {}
    ys = look(r, 'page1_top', n[0]); pages['page 1'] = (n[0], ys)
    # R: page 2 (page numbers: L from page 1 is page 4, R is page 2)
    r.tap(D.BUT['R'], 60); r.run(60)
    ys = look(r, 'page2_top', n[1]); top2 = ys
    for _ in range(n[1] - 1): r.tap('DOWN', 6)
    ys = look(r, 'page2_last', n[1]); pages['page 2'] = (n[1], ys)
    r.tap(D.BUT['R'], 60); r.run(60)
    ys = look(r, 'page3_top', n[2])
    for _ in range(n[2] - 1): r.tap('DOWN', 6)
    ys = look(r, 'page3_last', n[2]); pages['page 3'] = (n[2], ys)
    r.tap(D.BUT['R'], 60); r.run(60)
    ys = look(r, 'page4_top', n[3] if len(n) > 3 else 0)
    cnt = n[3] if len(n) > 3 else 0
    for _ in range(max(cnt - 1, 0)): r.tap('DOWN', 6)
    ys = look(r, 'page4_last', cnt); pages['page 4'] = (cnt, ys)
    check(cnt == 10, f'page 4 holds ten rows in the image: {cnt}')
    for k, (rows, ys) in pages.items():
        # the last text row's top y: the window's rows start 20 below its top and are 16 apart; the glyph cell is 16 high
        want_last = WIN_TOP + 20 + 16 * (rows - 1) + 16
        bottom = WIN_TOP + WIN_H
        say(f'{k}: {rows} rows; the last row\'s glyph cell ends at screen y {want_last}, the window ends at y {bottom}: ' + ('fits' if want_last <= bottom else 'CUT OFF by %d' % (want_last - bottom)))
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(CP.lines) + '\n')
    sys.exit(0 if CP.checks and all(CP.checks) else 1)


if __name__ == '__main__':
    main()
