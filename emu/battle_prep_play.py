"""The battle preparation screen in play (OPT_BATTLE_PREP, steps 1-2; decomp/include/battle_prep.h), on an all-in-one image,
in Beetle: one of the user's real saves continued into its battle, the screen checked in a saved state (VDP2's registers,
colours and bitmap against the build's _BPREP.BIN; the portrait grid in VDP1's command list and textures against the force
in memory and the FACE32 file the overlay read), played with an input script and left, the registers and colours checked
put back, the force and the pick list it wrote and the deployment checked against the driver's own model of the rules, and
the battle from its deployment onwards recorded for a lockstep against another run (`compare`).

    python -I emu/battle_prep_play.py run IMAGE.cue OUT --bram SAVES.bin --file NAME [--bprep DIR] [--hold-start]
                                      [--fresh-battle] [--script TOKENS | --auto | --auto4] [--all-in-force]
                                      [--after N] [--frames N] [--cart none|4mb]
    python -I emu/battle_prep_play.py compare OUT_A OUT_B

run: the boot is emu/reserves_play.py's (the title, the Campaign select's Scenario 3, Gabriel's room's Continue, the file,
which loads in its own bank). The battle's load is watched each frame:
  - load: the first frame the loaded game state shows the save's scene (every mark below counts from it);
  - code: the overlay's table ('BPRP' at BPREP_BASE + BPREP_CODE_BYTES - 0x100): X002 has read the file's first part;
  - shown: SGL's register copy (0x060FFCC0) has NBG0 on beside NBG1 alone (BGON 0x0101 | NBG1's 0x0202): the picture is
    set up (or BGON NBG1's alone: no picture);
  - up: the fade in is over (colour offset A 0): the screen is fully shown. A state and a screenshot are saved; VDP2's
    registers, CRAM palette 5 and bank B1 against the picture of --bprep DIR's _BPREP.BIN; the grid (`grid`): the
    driver's model of the force (game state +0x102's members in id order, the limit counted from the battle's table in
    memory as X012 counts it, the opening choice: active members with HP up to the limit, with RESERVES_ALWAYS (the image's
    switches) after the level fit; the locks: the leader and Gracia, with RESERVES_ALWAYS every hero) against VDP1's command
    list: a 32 x 32 sprite at each member's cell with a face, colour word 0x2100 when chosen and 0x2200 (palette 2, the faded
    copy) when not, its texture the member's FACE32 picture (entry 4 id + class tier, word-LZSS, of the file the overlay read
    at 0x06080000), and CRAM palette 1 the file's colours, palette 2 the same at half brightness;
  - then the script (--script, or --auto: one made from the force: the leader refused, a chosen member taken out, a reserve
    member chosen, an over-choice that opens the prompt (answered No), a member taken out and chosen again (to the end of
    the pick order), Start and Yes; without either: Start and C, left as it opened). Tokens, each held 2 frames and 6 free:
    L R U D (the pad), A B C S (Saturn A, B, C, Start), CHK (the grid against the model now), W1 / W2 (X003's open windows:
    the grid's alone / the prompt over it). The model plays each token by the rules the user gave (BP1-BP5, BP16, BP22);
  - left: SGL's register copy equal to the copy the overlay saved as it began (saved_regs, by DIR's bprep.map), palettes 1, 2
    and 5 equal to saved_cram: everything put back; the force's nibbles and BPREP_PICKS as the model says (unchanged and no
    list when the choice is the opening one; else the chosen active, the rest of the force in the reserve, the pick order);
  - set_in: X015's first bytes (0x0609D800) changed: the battle set, queued after the screen, is in;
  - deploy: the characters' +0x99 set (x012_battle_deploy): the deployed list and the logic memory; each deployed member's
    cell (record +0x7C, +0x7E) the table's usable force slots' cells in the model's order (BP22: the picks first in their
    order, then the id order).
  Input: B every 60 frames from the load until the overlay is read or the battle set is in (the file menu's last box), none
  while the screen is up, B every 20 frames from the set or the screen's end (the battle's opening lines), in every run alike.
--hold-start: Start held from the load to the deployment (BP6: the screen skipped; the overlay's table never read).
--fresh-battle: SYNTHETIC, a save made during a battle (flag 0x109 set: it would resume, no deployment, no screen) started
  over: the flag cleared the moment the game state shows the save's scene (as reserves_play.py --fresh-battle).
--all-in-force: SYNTHETIC, every character 0-59 not in the force put into its reserve at the load (a force of 60: eight
  rows, for BPS15's scrolling).
Step 4 (28 Nov 2026: the storage bar, two-press swaps BPS9 / BPS10, passing BP19, round 49's counts): the model keeps the
depot (its counts read as x002_count lays them out), its kinds as X026 lists them, the bar's page and cell, the pick and
passing, and plays the user's rules (a worn slot takes only what the member may wear there; the depot refuses key items,
broken items and a full kind; cursed or stuck pieces stay on; 0x100 is not passed to another member; a full bag gives one of
its items in exchange) on its own copy of the records. Tokens LS / RS (Saturn L / R: the bar's pages); BAR (the bar's page
in the state: each cell's icon against ITEM_CG and, for a count above 1, its small digits under it, none for 1); MARK (the
pick's marks: the giver's portrait box, the picked item's box or, with no X003 cursor free, its blink); REC also compares
the depot's counts. --auto4: a script made from the force and the depot (Model.auto4: a pass, a worn weapon to an empty
bag slot and back on, a refusal, a depot swap, a store into the empty cell, a take, the pages, an exchange with a full bag;
with four rows or more first the blink).
From the deployment, AFTER frames (default 3,000) are played with lockstep.py's auto input (B tapped every 20 frames, the
characters on the battlefield given the AI flag every 30) and SGL's seed written to 0x12345678 then and after every frame
(as game_lockstep.py does), and the logic memory (the character and monster records, the game state with its play time (+4)
masked, the event flags) kept each frame: OUT/logic.json (the distinct states in order with their first frames),
OUT/report.txt, OUT/marks.json.
compare: the two runs' deployments (the deployed ids, the logic memory at the deployment) and their sequences of distinct
logic states from it: identical, or one run's a prefix of the other's (it was cut off first). Exit 1 on a difference."""
import os, re, sys, json, struct, argparse, hashlib, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
for d_ in (HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp'), os.path.join(ROOT, 'tools', 'data'),
           os.path.join(ROOT, 'tools', 'text')):
    if d_ not in sys.path: sys.path.insert(0, d_)


def header():
    """battle_prep.h's numbers the driver needs"""
    t = open(os.path.join(ROOT, 'decomp', 'include', 'battle_prep.h'), encoding='utf-8').read()
    return {k: int(re.search(r'#define\s+' + k + r'\s+(0x[0-9A-Fa-f]+|\d+)', t).group(1), 0)
            for k in ('BPREP_BASE', 'BPREP_CODE_BYTES', 'BPREP_PICKS', 'BPREP_PICKS_MAGIC', 'BPREP_PICKS_MAX')}


H = header()
GSP, FLAGS, CHARS = 0x0602A054, 0x06030FA0, 0x06033BE0
TABLE, MAGIC = H['BPREP_BASE'] + H['BPREP_CODE_BYTES'] - 0x100, b'BPRP'
TABLE_OFS = H['BPREP_CODE_BYTES'] - 0x100
PICKS = H['BPREP_PICKS']
X015 = 0x0609D800                                         # the battle set's last module (x002_main queues it last)
VREGS = 0x060FFCC0
FACE_FILE = 0x06080000
WINDOWS = 0x0603BEC0                                      # X003's 12 windows (56 bytes; +4 set while open)
CRAM_PAL, VRAM_B1 = 0xA00, 0x60000                         # palette 5 in CRAM, bank B1 in VDP2 VRAM (byte offsets)
LOGIC = [(0x06033BE0, 60 * 0xB0), (0x060312A0, 60 * 0xB0), (0x06030C50, 0x350), (0x06030FA0, 0x200)]
MASK = [(0x06030C50 + 4, 4)]                               # the play time (V-blanks)
# compare only: game state +0x1A, the battle map's file id on the image (x002_main writes it from the scene row at every
# scene's start): an image with the screen's file at id 1206 numbers the S1 / S2 port's files after it one higher (as the
# specials block, the monster bank and the films do), so the same map has another id
# and flag 0x246 (bit 0x40 of 0x06030FE8), which x012_block_hostiles (X012 export 74) sets while it works and clears as
# it returns: whether a frame's end falls inside it is the code's timing (the images' X002 lies differently)
MASK_IMAGE = [(0x06030C50 + 0x1A, 2), (0x06030FA0 + (0x246 >> 3), 1, 1 << (0x246 & 7))]
SEED, SEED_HELD = 0x060FFF3C, 0x12345678
COLS, ROWS, CELLS, CELL_W, CELL_H = 8, 2, 16, 36, 34          # round 48, BPS15: 2 rows of 8 shown, scrolled a row at a time
HEROES = (0, 0x14, 7)
# RetroPad ids for the Saturn's buttons in Beetle (ENGINE_NOTES "Buttons in the field"): Saturn A = B, B = A, C = R
SATURN = {'A': 'B', 'B': 'A', 'C': 'R', 'S': 'START', 'L': 'LEFT', 'R': 'RIGHT', 'U': 'UP', 'D': 'DOWN',
          'LS': 'L2', 'RS': 'R2'}                          # (step 4: Saturn L / R turn the storage bar's pages)


def masked(mem, mask):
    mem = bytearray(mem)
    for a, n, *bits in mask:
        p = 0
        for la, ln in LOGIC:
            if la <= a < la + ln:
                if bits: mem[p + a - la] &= ~bits[0] & 0xFF
                else: mem[p + a - la:p + a - la + n] = bytes(n)
                break
            p += ln
    return bytes(mem)


def logic(h):
    return masked(b''.join(h.read(a, n) for a, n in LOGIC), MASK)


def state_sections(state):
    import beetle
    with tempfile.NamedTemporaryFile(delete=False, suffix='.state', dir=os.environ.get('TMP')) as f:
        f.write(state); p = f.name
    try:
        return beetle.sections(p)
    finally:
        os.remove(p)


def vdp2(secs):
    """(the registers as words by offset, CRAM, VRAM) from a state's sections"""
    import beetle
    s = secs['VDP2']
    regs = s['RawRegs']
    words = struct.unpack('<%dH' % (len(regs) // 2), regs)
    return words, beetle.be16_words(s['CRAM']), beetle.be16_words(s['VRAM'])


def vdp1_sprites(secs):
    """the walked VDP1 command list's sprites: (kind 0-2, CMDPMOD, CMDCOLR, texture address, w, h, xa, ya), and VRAM"""
    import beetle
    vram = beetle.be16_words(secs['VDP1']['VRAM'])
    out, a, seen, stack = [], 0, set(), []
    while a not in seen and len(seen) < 4000 and a + 32 <= len(vram):
        seen.add(a)
        w = struct.unpack_from('>16H', vram, a)
        if w[0] & 0x8000: break
        jp, cmd = (w[0] >> 12) & 7, w[0] & 0xF
        if jp < 4 and cmd in (0, 1, 2):
            v = struct.unpack('>8h', struct.pack('>8H', *w[6:14]))
            out.append((cmd, w[2], w[3], w[4] * 8, ((w[5] >> 8) & 0x3F) * 8, w[5] & 0xFF, v[0], v[1]))
        nxt = a + 32
        if jp in (1, 5): nxt = w[1] * 8
        elif jp in (2, 6): stack.append(a + 32); nxt = w[1] * 8
        elif jp in (3, 7): nxt = stack.pop() if stack else a + 32
        a = nxt
    return out, vram


def bprep_file(d):
    """(the file's bytes, {symbol: address} of its overlay) of a bprep_build.py output folder"""
    data = open(os.path.join(d, '_BPREP.BIN'), 'rb').read()
    syms = {}
    for ln in open(os.path.join(d, 'bprep.map'), encoding='utf-8'):
        p = ln.split()
        if len(p) == 3: syms[p[2]] = int(p[0], 16)
    return data, syms


def bprep_for_bank(d, bank, fb):
    """(1 Dec 2026) an all-in-one image has a _BPREP.BIN per scenario, each with its own picture (the builder keeps them in
    banks/bankfiles/bprep = S1, bankfiles_S2/bprep, bankfiles_PD/bprep, bprep_s3 = S3): the one for BANK where the sibling
    folders are there, else FB (the file of D itself). The picture checks compared S2's screen with S1's picture before"""
    if not d: return fb
    banks = os.path.dirname(os.path.dirname(os.path.abspath(d)))
    sub = {0: 'bprep_s3', 1: os.path.join('bankfiles', 'bprep'), 2: os.path.join('bankfiles_S2', 'bprep'),
           3: os.path.join('bankfiles_PD', 'bprep')}.get(bank)
    p = os.path.join(banks, sub) if sub else None
    return bprep_file(p) if p and os.path.exists(os.path.join(p, '_BPREP.BIN')) else fb


def picture(data, bank, battle=0):
    """the picture the file's table gives bank BANK: (palette bytes, rows bytes) or None. Version 3 with film frames
    (film_n at +12, BP21 A): the frame is the battle's number modulo their count, each 77,824 bytes after the one before"""
    magic, ver, n, _ = struct.unpack_from('>IHBB', data, TABLE_OFS)
    if magic != 0x42505250: return None
    k = data[TABLE_OFS + 8 + (bank & 3)]
    if k >= n: return None
    off, size = struct.unpack_from('>II', data, TABLE_OFS + 0x10 + 8 * k)
    fn = data[TABLE_OFS + 12] if ver >= 3 else 0
    if fn > 1:
        b = battle % fn
        first, ln = data[TABLE_OFS + 13], data[TABLE_OFS + 14]          # BP21: the sheet's choice from film_map (after the locks), else the id modulo
        m = battle - first
        if ver >= 3 and 0 <= m < ln and data[TABLE_OFS + 206 + m] < fn: b = data[TABLE_OFS + 206 + m]
        off += b * 77824
    pic = data[off:off + size]
    return pic[:512], pic[512:]


def image_banks(cue):
    """the image holds several scenarios (OPT_SCENARIO_BANKS: the items 300-317 in the depot's lists)"""
    p = os.path.splitext(cue)[0] + '.sf3sync.json'
    try:
        return len(json.load(open(p, encoding='utf-8')).get('image_has', {}).get('scenarios', [])) > 1
    except (OSError, ValueError):
        return False


def image_switches(cue):
    """the image's build switches (its .sf3sync.json), names without values"""
    p = os.path.splitext(cue)[0] + '.sf3sync.json'
    try:
        return {s.split('=')[0] for s in json.load(open(p, encoding='utf-8')).get('switches', [])}
    except (OSError, ValueError):
        return set()


# ---- the model: the screen's rules as the user gave them (BP1-BP5, BP16, BP22), independent of the overlay's C --------

class Model:
    def __init__(self, h, ra, bank=0, last=299):
        gs = h.r32(GSP)
        self.h, self.ra = h, ra
        self.g, self.lead, self.battle = h.read(gs + 0x102, 1)[0], h.read(gs + 0x100, 1)[0], h.r16(gs + 0x18)
        fl = h.read(FLAGS, 0x200)
        self.flags = fl
        self.nib = [(fl[i >> 1] >> (4 if i & 1 else 0)) & 15 for i in range(60)]
        self.rec = {i: h.read(CHARS + 0xB0 * i, 0xB0) for i in range(60)}
        self.ids = [i for i in range(60) if self.nib[i] & 7 == self.g and self.g]
        self.slots = self.table_slots()
        self.limit = len(self.slots)
        self.hp = {i: struct.unpack_from('>h', self.rec[i], 0x82)[0] for i in range(60)}
        # round 47, BPS8 A: the story's locks of this battle (the driver's own copy of bp2_list.md's rows)
        self.bank = bank
        lk = [(kind, cid, lim) for b, kind, cid, lim, fl in STORY_LOCKS.get(bank, [])
              if b == self.battle and (fl is None or (self.flag(fl & 0x7FFF) == bool(fl & 0x8000)))]
        self.skip = any(k == 'skip' for k, _, _ in lk)
        self.out = {c for k, c, _ in lk if k == 'out'}
        # a guest (S2 47's Zero): made to fight, placed by the battle's own code off the table: one over the limit, written last
        self.guests = {c for k, c, _ in lk if k == 'guest'}
        self.forced = {c for k, c, _ in lk if k == 'in'} | self.guests
        self.ids = sorted(set(self.ids) | self.forced)
        plain_limit = self.limit
        self.limit = next((lim for _, _, lim in lk if lim), self.limit) + sum(1 for k, _, _ in lk if k == 'guest')
        on = [i for i in self.ids if not self.nib[i] & 8 and self.nib[i] & 7 == self.g]
        if ra and len(on) > self.limit:
            ld = self.lead
            if self.nib[ld] & 7 != self.g: ld = next((x for x in HEROES if self.nib[x] & 7 == self.g), ld)
            for _ in range(21):
                if len(on) <= self.limit: break
                best, bl = None, 100
                for i in on:
                    if i in (ld, 31): continue
                    lv = self.eff(i)
                    if lv > bl: continue
                    best, bl = i, lv
                if best is None: break
                on.remove(best)
        plain = [i for i in on if self.hp[i] > 0][:plain_limit]          # the game's own choice
        fill = [i for i in on if self.hp[i] > 0 and i not in self.out and i not in self.forced][:max(0, self.limit - len(self.forced))]
        self.order = sorted(set(fill) | self.forced)                     # the pick order (opening: id order)
        self.order0 = list(self.order)
        self.adjusted = self.order != plain
        lock = {self.lead, 0x1F} | (set(HEROES) if ra else set())
        self.locked = {i for i in self.order if i in lock} | self.forced
        self.top = self.row = self.col = 0                  # the first row shown; the cursor's row in the list, its column
        self.prompt = None                                  # None: the grid; else the prompt's choice (0 yes, 1 no)
        self.left = False
        self.events = []
        # step 3: the item cursor (the menu button on the grid; A or C confirm, B away, Start the prompt)
        self.items, self.icol, self.irow = False, 1, 0
        self.rules = Items(h)
        self.recnow = dict(self.rec)                        # the records as the swaps leave them
        self.swapped, self.pv_seen, self.after_swap = set(), {}, {}
        # step 4 (BPS9, BPS10, BP16, BP18 A, BP19, round 49): the depot and its bar, the pick, passing
        self.last = last
        self.depot = depot_counts(h, last)
        self.list_kinds()
        self.bar, self.bcol, self.page = False, 0, 0
        self.pick, self.giver, self.passing = None, None, False

    def islot(self):
        return 2 + 2 * self.irow + self.icol - 1 if self.icol else self.irow

    def cur(self):
        return self.ids[self.member()]

    def where(self):
        return self.place(*self.here())

    def preview_expected(self):
        s = self.islot() - 2
        return self.items and s >= 0 and self.rules.wearable(self.recnow[self.cur()], self.cur(), s)[0] >= 0

    def here(self):
        """the place under the item cursor: (member index, slot 0-5) or (-1, the bar's index)"""
        return (-1, self.page * PAGE + self.bcol) if self.bar else (self.member(), self.islot())

    def place(self, m, s):
        if m < 0: return f'the depot\'s {"empty cell" if s >= len(self.kinds) else hex(self.kinds[s])}'
        return f'{self.ids[m]}\'s {("weapon", "accessory")[s] if s < 2 else f"bag slot {s - 2}"}'

    def item_token(self, t):
        if t in ('LS', 'RS', 'L', 'R', 'U', 'D'):
            col, row, bar, bc, pg, nk = self.icol, self.irow, self.bar, self.bcol, self.page, len(self.kinds)
            if t == 'LS': pg -= 1
            elif t == 'RS': pg += 1
            elif t == 'L':
                if bar: bc -= 1
                else: col -= 1
            elif t == 'R':
                if bar: bc += 1
                else: col += 1
            elif t == 'U':
                if bar: bar = False
                else: row -= 1
            elif row: bar = True
            else: row += 1
            if row < 0:
                if self.pick and self.member() == self.giver:
                    self.items, self.passing = False, True
                    return 'Up from the top row with an item picked: the portraits (passing, BP19)'
                return 'Up at the top row: nothing'
            if not 0 <= col <= 2: col = self.icol
            if bc < 0: bc, pg = PAGE - 1, pg - 1
            elif bc >= PAGE: bc, pg = 0, pg + 1
            if pg < 0 or pg * PAGE > nk: pg, bc = self.page, self.bcol
            if pg * PAGE + bc > nk: bc = self.bcol if (pg == self.page and bar == self.bar) else nk - pg * PAGE
            self.icol, self.irow, self.bar, self.bcol, self.page = col, row, bar, bc, pg
            return f'item cursor on {self.where()} (the bar\'s page {self.page + 1} of {nk // PAGE + 1})'
        if t == 'S':
            self.all_off(); self.prompt = 0
            return 'Start: the item cursor away, the prompt' + (' with the room line' if self.room() else '')
        if t == 'B':
            if self.pick and self.member() != self.giver:
                self.items, self.passing = False, True
                return 'B: back to the portraits (choosing whom to pass to)'
            if self.pick:
                self.pick = None
                return 'B: the pick dropped'
            self.items = False
            return 'B: the item cursor away'
        if t in 'AC':
            m, s = self.here()
            if self.pick and self.pick != (m, s):
                came = 2 if self.pick[0] < 0 else self.pick[1]
                key, w = self.pv_key(), self.ids[self.member()]
                ok, txt = self.swap(self.pick, (m, s))
                if ok:
                    pv = self.pv_seen.get(w)
                    self.after_swap[w] = (pv[0], pv[1]) if pv and pv[2] == key else None
                    self.done(came)
                return f'{t}: {txt}'
            if self.pick or not self.word(m, s):
                had, self.pick = self.pick, None
                return f'{t} on {self.where()}: ' + ('the picked one again: the pick dropped' if had else 'nothing to pick (refused)')
            self.pick, self.giver = (m, s), self.member()
            if self.bar: self.bar, self.icol, self.irow = False, 1, 0
            return f'{t}: {self.place(m, s)} picked' + (' (the cursor to the bag\'s first slot)' if m < 0 else '')
        return f'{t}: nothing'

    def pass_token(self, t):
        if t in 'LRUD':
            before = (self.row, self.col, self.top); self.move(t)
            return f'passing: the cursor (row, col, top row) {before} -> {(self.row, self.col, self.top)}, {self.cur()} shown'
        if t == 'S':
            self.all_off(); self.prompt = 0
            return 'Start: the prompt' + (' with the room line' if self.room() else '')
        if t == 'B':
            self.giver_back(2 if self.pick[0] < 0 else self.pick[1])
            return 'B: back in the giver\'s items (the pick kept)'
        if t in 'AC':
            m = self.member()
            free = next((s for s in range(2, 6) if not self.word(m, s)), None)
            if free is None:
                self.passing, self.items, self.bar, self.icol, self.irow = False, True, False, 1, 0
                return f'{t} on {self.cur()}: a full bag: their item cursor, to pick one in exchange (the field\'s give)'
            came = 2 if self.pick[0] < 0 else self.pick[1]
            ok, txt = self.swap(self.pick, (m, free))
            if ok: self.done(came)
            return f'{t} on {self.cur()}: into the bag\'s first free slot: {txt}'
        return f'{t}: nothing'

    def all_off(self):
        self.items = self.passing = False
        self.pick = None

    def done(self, came):
        """after a swap: the pick dropped, the depot listed again (the page and cell kept where they still are); after a
        pass back in the giver's items"""
        self.pick = None
        self.list_kinds()
        nk = len(self.kinds)
        while self.page and self.page * PAGE > nk: self.page -= 1
        if self.page * PAGE + self.bcol > nk: self.bcol = nk - self.page * PAGE
        if self.passing or self.member() != self.giver: self.giver_back(came)

    def giver_back(self, s):
        self.passing = False
        g = self.giver
        row, col = g // COLS, g % COLS
        top = self.top
        if row < top: top = row
        elif row >= top + ROWS: top = row - ROWS + 1
        self.top, self.row, self.col = top, row, col
        self.items, self.bar = True, False
        self.icol, self.irow = (0, s) if s < 2 else (1 + ((s - 2) & 1), (s - 2) >> 1)

    # the rules (the user's answers: BPS9, BPS10, BP18 A; the game's: x026_deposit / x026_depot_full, x008_equip_ask,
    # x008_item_give), written from them and the game's code, not from the overlay's C
    def list_kinds(self):
        eq = sorted((k for k in self.depot if self.rules.hand(k) >= 0), key=lambda k: (item_row(self.h, k)[2], k))
        self.kinds = eq + sorted(k for k in self.depot if self.rules.hand(k) < 0)

    def word(self, m, s):
        if m < 0: return self.kinds[s] if s < len(self.kinds) else 0
        return struct.unpack_from('>H', self.recnow[self.ids[m]], 0x2C + 2 * s)[0]

    def set_word(self, m, s, v):
        cid = self.ids[m]
        r = bytearray(self.recnow[cid]); struct.pack_into('>H', r, 0x2C + 2 * s, v)
        self.recnow[cid] = bytes(r); self.swapped.add(cid)

    def tidy(self, m):
        cid = self.ids[m]
        r = bytearray(self.recnow[cid])
        bag = [v for v in struct.unpack_from('>4H', r, 0x30) if v] + [0, 0, 0, 0]
        struct.pack_into('>4H', r, 0x30, *bag[:4])
        self.recnow[cid] = bytes(r); self.swapped.add(cid)

    def most(self, k):
        return 99 if item_row(self.h, k)[3] & 0x80 else 9

    def leaves(self, m, s, v):
        return m < 0 or s > 1 or not v or not item_row(self.h, v)[3] & 9

    def fits(self, m, s, v, out, f):
        """why item word v may not come into (m, s) from member f (-1 the depot), out going: None when it may"""
        k = v & 0x1FF
        if not v: return None
        if m < 0:
            if k in (0x100, 0x12A): return f'{k:#x}: a key item, the depot refuses it'
            if v & 0x4000: return f'{k:#x}: broken, the depot refuses it'
            if k != out & 0x1FF and self.depot.get(k, 0) >= self.most(k): return f'{k:#x}: the depot holds its most ({self.most(k)})'
            return None
        if f >= 0 and f != m and k == 0x100: return '0x100 (a key item) to another member'
        if s > 1: return None
        if self.rules.hand(k) != s: return f'{k:#x} is not worn as {("a weapon", "an accessory")[s]}'
        c = self.rules.can(self.recnow[self.ids[m]], self.ids[m], k)
        return f'{k:#x}: can-equip {c} for {self.ids[m]}' if c else None

    def swap(self, a, b):
        """BPS9's second press: (done, what happened)"""
        (am, as_), (bm, bs) = a, b
        x, y = self.word(am, as_), self.word(bm, bs)
        pa, pb = self.place(am, as_), self.place(bm, bs)
        if not x and not y: why = 'nothing to move'
        elif am < 0 and bm < 0: why = 'two depot places'
        elif not self.leaves(am, as_, x): why = f'{x & 0x1FF:#x} is cursed or stuck where it is worn'
        elif not self.leaves(bm, bs, y): why = f'{y & 0x1FF:#x} is cursed or stuck where it is worn'
        else: why = self.fits(bm, bs, x, y, am) or self.fits(am, as_, y, x, bm)
        if why: return False, f'{pa} with {pb}: refused ({why})'
        for m, s, out, v in ((am, as_, x, y), (bm, bs, y, x)):
            if m >= 0: self.set_word(m, s, v); continue
            if out:
                self.depot[out & 0x1FF] -= 1
                if not self.depot[out & 0x1FF]: del self.depot[out & 0x1FF]
            if v: self.depot[v & 0x1FF] = self.depot.get(v & 0x1FF, 0) + 1
        for m in {am, bm}:
            if m >= 0: self.tidy(m)
        curse = any(m >= 0 and s < 2 and v and item_row(self.h, v)[3] & 1 for m, s, v in ((am, as_, y), (bm, bs, x)))
        return True, (f'{pa} ({x & 0x1FF:#x}) and {pb} ({y & 0x1FF:#x}) exchanged'
                      + (' (a cursed piece put on: the curse sound)' if curse else ''))

    def incoming(self):
        """(kind, hand) A or C here would put on the member shown (BP17's preview), or None"""
        if not self.items: return None
        (m, s), w, p = self.here(), self.member(), self.pick
        if not p:
            if m < 0 or s < 2: return None
            v = self.word(m, s); hd = self.rules.hand(v) if v else -1
        elif m >= 0 and s < 2 and p != (m, s): v, hd = self.word(*p), s
        elif p[0] == w and p[1] < 2: v, hd = self.word(m, s), p[1]
        else: return None
        if hd < 0 or not v or self.fits(w, hd, v, 0, w) or not self.leaves(w, hd, self.word(w, hd)): return None
        return v, hd

    def preview_expected(self):
        return self.incoming() is not None

    def pv_key(self):
        return (self.here(), self.pick)

    def auto4(self):
        """step 4's script made from the force and the depot (each step played on a copy of the model, so each target is
        the rules' own): a pass between two members; a worn weapon to an empty bag slot and back on (BP17 with the pick);
        a depot kind the member can't wear refused on the weapon slot; a depot weapon put on in exchange; a carried item
        stored in the empty cell; a depot kind taken into an empty bag slot; the pages (L / R, Left / Right past the
        ends); an exchange with a full bag; the prompt. With four rows or more first the pick's blink (both arrows out)"""
        sim = Model.__new__(Model)
        sim.__dict__.update(self.__dict__)
        sim.order, sim.recnow, sim.depot, sim.kinds = list(self.order), dict(self.recnow), dict(self.depot), list(self.kinds)
        sim.swapped, sim.pv_seen, sim.after_swap, sim.events = set(), {}, {}, []
        toks = []

        def go(*ts):
            for x in ts:
                if x in SATURN: sim.token(x)
                toks.append(x)

        def to_slot(s):
            if sim.bar: go('U')
            tc, tr = (0, s) if s < 2 else (1 + ((s - 2) & 1), (s - 2) >> 1)
            go(*(['U'] * max(0, sim.irow - tr) + ['D'] * max(0, tr - sim.irow)))
            go(*(['L'] * max(0, sim.icol - tc) + ['R'] * max(0, tc - sim.icol)))

        def to_bar(i):
            if not sim.bar:
                if not sim.irow: go('D')
                go('D')
            while sim.page < i // PAGE: go('RS')
            while sim.page > i // PAGE: go('LS')
            c = i % PAGE
            go(*(['L'] * max(0, sim.bcol - c) + ['R'] * max(0, c - sim.bcol)))

        def to_member(m):
            go(*sim.path(m))

        def bag(m):
            return [sim.word(m, s) for s in range(2, 6)]

        def free(m):
            return next((s for s in range(2, 6) if not sim.word(m, s)), None)

        n = len(sim.ids)
        passable = lambda m: next((s for s in range(2, 6) if sim.word(m, s) and sim.word(m, s) & 0x1FF != 0x100), None)
        # the pick's blink: X003's four cursors all out (the grid's, both arrows, the item cursor)
        if sim.rows >= 4:
            b = next((m for m in range(2 * COLS, min(n, 3 * COLS)) if passable(m) is not None), None)
            if b is not None:
                to_member(b); go('A'); to_slot(passable(b)); go('C', 'MARK', 'SHOT', 'B', 'B')
                to_member(0)
        g = next((m for m in range(n) if passable(m) is not None and any(free(r) for r in range(n) if r != m)), None)
        if g is None: return toks + ['S', 'W2', 'C']
        rv = next(r for r in range(n) if r != g and free(r))
        to_member(g); go('A', 'MW', 'BAR')
        # a pass (BP19, BPS9): pick, Up to the portraits, the receiver, C: into their bag; back in the giver's items
        to_slot(passable(g)); go('C', 'MARK', 'SHOT')
        while sim.irow: go('U')
        go('U', 'MARK')
        to_member(rv); go('MW', 'MARK', 'SHOT', 'C', 'REC', 'MW', 'MARK')
        # BPS10: the worn weapon to an empty bag slot, then back on (BP17 with the pick on the weapon slot)
        w0 = sim.word(g, 0)
        if w0 and sim.leaves(g, 0, w0) and free(g):
            to_slot(0); go('C'); to_slot(free(g)); go('C', 'REC', 'MW')
            back = next(s for s in range(2, 6) if sim.word(g, s) == w0)
            to_slot(back); go('C'); to_slot(0); go('BEAT', 'C', 'REC', 'MW')
        # a depot kind g can't wear, refused on the weapon slot (the weapon picked, C on it in the bar)
        w0 = sim.word(g, 0)
        bad = next((i for i, k in enumerate(sim.kinds) if sim.fits(g, 0, k, w0, -1)), None)
        if bad is not None:
            to_slot(0)
            if w0: go('C'); to_bar(bad); go('C', 'REC', 'B')
            else: to_bar(bad); go('C', 'MARK'); to_slot(0); go('C', 'REC', 'B')
        # a depot weapon g may wear, picked in the bar (the cursor to the bag's first slot) and put on in exchange
        ok = next((i for i, k in enumerate(sim.kinds) if not sim.fits(g, 0, k, w0, -1)
                   and (not w0 or (sim.leaves(g, 0, w0) and not sim.fits(-1, i, w0, k, g)))), None)
        if ok is not None:
            to_bar(ok); go('C', 'MARK', 'SHOT'); to_slot(0); go('BEAT', 'C', 'REC', 'BAR', 'MW')
        # a carried item stored in the empty cell after the depot's kinds (BPS10)
        st = next((s for s in range(2, 6) if sim.word(g, s) and not sim.fits(-1, len(sim.kinds), sim.word(g, s), 0, g)), None)
        if st is not None:
            to_slot(st); go('C'); to_bar(len(sim.kinds)); go('SHOT', 'C', 'REC', 'BAR')
        # a depot kind taken into an empty bag slot
        if sim.kinds and free(g):
            to_bar(0); go('C'); to_slot(free(g)); go('C', 'REC', 'BAR', 'MW')
        # the pages: L / R, Left past the first cell, Right past the last place (it stays)
        if len(sim.kinds) >= PAGE:
            to_bar(0); go('RS', 'BAR', 'SHOT', 'L', 'BAR', 'LS', 'R')
            while sim.page * PAGE + sim.bcol < len(sim.kinds): go('R')
            go('R', 'BAR')
        # an exchange: a full bag (the field's give: one of theirs in exchange)
        full = next((m for m in range(n) if m != g and free(m) is None), None)
        if full is not None and passable(g) is not None:
            to_slot(passable(g)); go('C')
            while sim.irow or sim.bar: go('U')
            go('U'); to_member(full); go('C', 'MW', 'MARK', 'C', 'REC', 'MW')
        go('B', 'S', 'W2', 'B', 'W1', 'S', 'W2', 'C')
        return toks

    def flag(self, k):
        return bool(self.flags[k >> 3] >> (k & 7) & 1)

    def refused(self, cid):
        return cid in self.out or (self.hp[cid] <= 0 and cid not in self.forced)

    def greyed(self, cid):
        return cid not in self.order and self.hp[cid] <= 0 and cid not in self.forced

    def eff(self, i):
        r = self.rec[i]; lv, cls = r[0x13], r[0x78]
        return lv + (10 if cls > 31 else 0) + (20 if cls > 71 else 0)

    def table_slots(self, k=None):
        """the force's table as X012 uses it (x012_table, x012_table_index): its force slots with a cell, (x, y) in order;
        k: table k's instead (4: a second front)"""
        h, gs = self.h, self.h.r32(GSP)
        p = h.r32(h.r32(0x0605E024))
        ptr = [h.r32(p + 4 * k) for k in range(5)]
        if k is not None:
            t = ptr[k - 1]
            if not t: return []
            n = struct.unpack('>h', h.read(t, 2))[0]
            return [(x, y) for code, x, y in (struct.unpack('>hhh', h.read(t + 10 + 52 * e, 6)) for e in range(n))
                    if code == -1 and x != -1]
        k = self.g
        act = self.g if self.battle > 109 and self.battle < 0x8000 else next((i + 1 for i in range(4) if ptr[i]), 0)
        if k == act and self.flags[0x244 >> 3] >> (0x244 & 7) & 1: k = 5
        t = ptr[k - 1] if 1 <= k <= 5 else 0
        if not t: return []
        n = struct.unpack('>h', h.read(t, 2))[0]
        out = []
        for e in range(n):
            code, x, y = struct.unpack('>hhh', h.read(t + 10 + 52 * e, 6))
            if code == -1 and x != -1: out.append((x, y))
        return out

    @property
    def rows(self):
        return (len(self.ids) + COLS - 1) // COLS

    def member(self):
        return self.row * COLS + self.col

    def room(self):
        return len(self.order) < self.limit and any(i not in self.order and not self.refused(i) for i in self.ids)

    def move(self, d):
        """round 48, BPS15 (vertical scrolling): Up / Down a row, the two rows shown following the cursor a row at a time;
        onto a short last row: its last member. Left / Right along the row and past its ends to the previous row's last
        member / the next row's first (round 50, BPS19 B); the list's ends stop"""
        col, row, top, n = self.col, self.row, self.top, len(self.ids)
        if d == 'L':                                       # round 50, BPS19 B: past a row's ends to the next / previous row
            col -= 1
            if col < 0:
                if row == 0: return
                row, col = row - 1, COLS - 1
        elif d == 'R':
            col += 1
            if col >= COLS or row * COLS + col >= n:
                if row + 1 >= self.rows: return
                row, col = row + 1, 0
        elif d == 'U':
            row -= 1
            if row < 0: return
        else:
            row += 1
            if row >= self.rows: return
        top = min(top, row) if row < top else (row - ROWS + 1 if row >= top + ROWS else top)
        if row * COLS + col >= n: col = n - 1 - row * COLS
        self.top, self.row, self.col = top, row, col

    def token(self, t):
        """one token played; returns what happened (for the report)"""
        if self.left: return 'after the screen'
        if self.prompt is not None:
            if t in 'LR': self.prompt = 0 if t == 'L' else 1; return f'prompt: {"Yes" if not self.prompt else "No"}'
            if t in 'ACS':
                if self.prompt == 0: self.left = True; return 'prompt: Yes, the screen left'
                self.prompt = None; return 'prompt: No, back to the grid'
            if t == 'B': self.prompt = None; return 'prompt: cancel (No), back to the grid'
            return 'prompt: nothing'
        if self.items: return self.item_token(t)
        if self.passing: return self.pass_token(t)
        if t == 'A':
            self.items, self.icol, self.irow, self.bar, self.pick = True, 1, 0, False, None
            return f'A: the item cursor out on {self.where()}'
        if t in 'LRUD':
            before = (self.row, self.col, self.top); self.move(t)
            return f'cursor (row, col, top row) {before} -> {(self.row, self.col, self.top)}'
        if t == 'S':
            self.prompt = 0; return 'Start: the prompt' + (' with the room line' if self.room() else '')
        m = self.member()
        cid = self.ids[m]
        if t == 'C' and cid not in self.order:
            if len(self.order) >= self.limit:
                self.prompt = 0; return f'C on {cid} past the limit {self.limit}: the prompt (no error sound)'
            if self.refused(cid): return f'C on {cid} ({"kept out by the story" if cid in self.out else "no HP"}): refused'
            self.order.append(cid); return f'{cid} chosen ({len(self.order)} / {self.limit})'
        if t in 'BC' and cid in self.order:
            if cid in self.locked: return f'{t} on {cid}: locked, refused'
            self.order.remove(cid); return f'{cid} taken out ({len(self.order)} / {self.limit})'
        return f'{t} on {cid}: nothing'

    def changed(self):
        return self.order != self.order0 or self.adjusted

    def filled(self):
        """the members the battle's own start hook adds after the screen (BPS17, round 50: FILLS): x002_force_fit's way, a
        pass at a time the force's reserve member of highest effective level (the last of equals in id order), those the
        story sends elsewhere (BPS8's kept-out) left out, until the party holds the number or the reserve is empty"""
        n = FILLS.get((self.bank, self.battle))
        if not n: return []
        active = set(self.order if self.changed() else self.order0)
        add = []
        while len(active) + len(add) < n:
            best, bl = None, -1
            for i in self.ids:
                if i in active or i in add or i in self.out: continue
                lv = self.eff(i)
                if lv >= bl: best, bl = i, lv
            if best is None: break
            add.append(best)
        return add

    def written(self):
        """the pick order as the screen writes it (BPREP_PICKS): the picks in order, the story's guests after them"""
        return [c for c in self.order if c not in self.guests] + [c for c in self.order if c in self.guests]

    def path(self, m):
        """tokens moving the cursor to member index m (rows, scrolled as they go, and columns)"""
        out = []
        tr, tc = m // COLS, m % COLS
        r, c = self.row, self.col
        out += ['U'] * max(0, r - tr) + ['D'] * max(0, tr - r)
        out += ['L'] * max(0, c - tc) + ['R'] * max(0, tc - c)
        return out

    def auto(self):
        """the --auto script (one page): the leader refused, a chosen member out, a reserve member in, an over-choice and No,
        a chosen one out and in again (to the end of the pick order), Start, Yes"""
        sim = Model.__new__(Model); sim.__dict__.update({k: (list(v) if isinstance(v, list) else v) for k, v in self.__dict__.items()})
        sim.order = list(self.order); sim.events = []
        toks = []

        def go(m, *t):
            for x in sim.path(m) + list(t):
                sim.token(x); toks.append(x)
        idx = {cid: k for k, cid in enumerate(sim.ids)}
        if self.lead in idx: go(idx[self.lead], 'C', 'CHK')
        out = next((c for c in sim.order if c not in sim.locked), None)
        if out is not None: go(idx[out], 'C', 'CHK')
        inn = next((c for c in sim.ids if c not in sim.order and not sim.refused(c) and c != out), None)
        if inn is not None: go(idx[inn], 'C', 'CHK')
        while len(sim.order) < sim.limit:
            x = next((c for c in sim.ids if c not in sim.order and not sim.refused(c)), None)
            if x is None: break
            go(idx[x], 'C')
        over = next((c for c in sim.ids if c not in sim.order and not sim.refused(c)), None)
        if over is not None and len(sim.order) >= sim.limit: go(idx[over], 'C', 'W2', 'B', 'W1')
        again = next((c for c in sim.order[:-1] if c not in sim.locked), None)
        if again is not None: go(idx[again], 'C', 'C', 'CHK')
        toks += ['S', 'W2', 'C']
        return toks


def grid_check(R, h, model, secs, label):
    """the page's cells in VDP1's command list against the model: a 32 x 32 sprite per member with a face, its colour word
    (0x2100 chosen, 0x2200 not) and its texture (the member's FACE32 picture); the palettes 1 and 2"""
    import lzss
    sprites, vram = vdp1_sprites(secs)
    faces = [s for s in sprites if s[4] == 32 and s[5] == 32 and s[2] in (0x2100, 0x2200, 0x2300)]
    words, cram, _ = vdp2(secs)
    ffile = h.read(FACE_FILE, 0x400 + 0x200)
    pal = ffile[0x400:0x600]
    halved = b''.join(struct.pack('>H', (c & 0x8000) | ((c & 0x7BDE) >> 1)) for c in struct.unpack('>256H', pal))
    R.check(cram[0x200:0x400] == pal and cram[0x400:0x600] == halved,
            f'{label}: CRAM palette 1 = the FACE32 file\'s colours, palette 2 = the same at half brightness (the faded faces)')
    if not faces:
        R.check(False, f'{label}: no 32 x 32 face sprites in VDP1\'s command list ({len(sprites)} sprites)'); return
    x0 = min(s[6] for s in faces); y0 = min(s[7] for s in faces)
    cells = {}
    for s in faces:
        c, r = round((s[6] - x0) / CELL_W), round((s[7] - y0) / CELL_H)
        cells[(r, c)] = s
    # the first member on the page with a face fixes the grid's origin (x0, y0 are its cell's when it is in row 0 / col 0)
    expect, bad, tex_ok, n_faces, n_grey = {}, [], 0, 0, 0
    big = h.read(FACE_FILE, 0x20000)
    greys = [((77 * (c & 31) + 150 * (c >> 5 & 31) + 29 * (c >> 10 & 31)) >> 8) * 159 >> 8 for c in struct.unpack('>256H', pal)]
    gp = cram[0x600 + 2 * GREY0:0x600 + 2 * GREY0 + 64]
    if gp != b''.join(struct.pack('>H', i | i << 5 | i << 10) for i in range(32)):
        bad.append('CRAM palette 3 0x20-0x3F is not the 32 greys')
    offs = struct.unpack_from('>256i', big, 0)
    first = model.top * COLS
    on_page = model.ids[first:first + CELLS]
    have = [(k, cid) for k, cid in enumerate(on_page) if offs[cid * 4 + tier(model.rec[cid])] > 0]
    if have:
        r_min, c_min = min(k // COLS for k, _ in have), min(k % COLS for k, _ in have)
        for k, cid in have:
            expect[(k // COLS - r_min, k % COLS - c_min)] = cid
    for pos, cid in expect.items():
        s = cells.get(pos)
        if not s: bad.append(f'{cid} at {pos}: no sprite'); continue
        want = 0x2100 if cid in model.order else 0x2300 if model.greyed(cid) else 0x2200
        if s[2] != want: bad.append(f'{cid} at {pos}: colour {s[2]:#06x}, not {want:#06x}')
        off = offs[cid * 4 + tier(model.rec[cid])]
        w = lzss.decode(big, off)[0]
        px = struct.pack('>%dH' % len(w), *w)
        if want == 0x2300: px = bytes(GREY0 + greys[b] for b in px[:1024])
        n_grey += want == 0x2300
        if vram[s[3]:s[3] + 1024] == px[:1024]: tex_ok += 1
        else: bad.append(f'{cid}: texture at {s[3]:08X} is not its FACE32 picture')
        n_faces += 1
    extra = [p for p in cells if p not in expect]
    R.check(not bad and not extra and n_faces == len(have),
            f'{label}: rows {model.top + 1}-{min(model.top + ROWS, model.rows)} of {model.rows} shown: {n_faces} faces at their cells ({tex_ok} textures = the member\'s '
            f'FACE32 picture), chosen {sum(1 for _, c in have if c in model.order)} at 0x2100, {n_grey} greyed (no HP) at 0x2300 '
            f'(the picture through the greys, palette 3 0x20-0x3F), the rest faded at 0x2200'
            + (f'; kept out {sorted(model.out & set(on_page))}, made to fight {sorted(model.forced & set(on_page))}' if model.out or model.forced else '')
            + (f'; {bad[:6]}' if bad else '') + (f'; sprites at cells no member has: {extra[:6]}' if extra else ''))


def blank_check(R, h, secs, label):
    """round 54 (empty places draw nothing): every 8 x 8 sprite of colour word 0x2000 in the command list (an empty portrait,
    spell, equipment, item or storage place: the blank texture) has 64 bytes of colour 0 (transparent) in VDP1's VRAM, and
    the page's 16 + 10 + 10 elements are all there (the 32 x 32 faces, the 24 x 24 icons, the blanks)"""
    sprites, vram = vdp1_sprites(secs)
    blanks = [s for s in sprites if s[4] == 8 and s[5] == 8 and s[2] == 0x2000]
    faces = [s for s in sprites if s[4] == 32 and s[5] == 32 and s[2] in (0x2100, 0x2200, 0x2300)]
    icons = [s for s in sprites if s[4] == 24 and s[5] == 24 and s[2] == 0x2000]
    zero = {s[3] for s in blanks if vram[s[3]:s[3] + 64] == bytes(64)}
    texs = {s[3] for s in blanks}
    R.check(bool(blanks) and zero == texs and len(blanks) + len(faces) + len(icons) == CELLS + 20,
            f'{label}: {len(blanks)} empty places draw the blank texture (VRAM {sorted(f"{t:05X}" for t in texs)}: '
            f'{"all 64 bytes colour 0" if zero == texs else "NOT all zero: " + str(sorted(f"{t:05X}" for t in texs - zero))}), '
            f'{len(faces)} faces + {len(icons)} icons + {len(blanks)} blanks = {len(blanks) + len(faces) + len(icons)} of {CELLS + 20} elements')


def tier(rec):
    cls = rec[0x78]
    return 2 if cls > 71 else 1 if cls > 31 else 0


def windows_open(h):
    return sum(1 for k in range(12) if h.r32(WINDOWS + 56 * k + 4))


# ---- step 3: the member window and the item cursor (the user's design of 26 Nov, BP15, BP17; the mockup's places) -------
MW_GEOM = (160, 133, 293, 69)                      # the member window: centre, inside (BP15: 69 lines; round 48: under the grid)
GRID_GEOM = (160, 53, 293, 67)                     # the grid's window (round 48, BPS15: 2 rows, the frame from line 14)
SHOWN = (8, 231)                                   # the lines a TV and the emulator's picture show of X003's 240
Q_CENTRE = (160, 156 + 16)                         # the prompt's text window
QI = {'yes': (107, 0xD4), 'no': (0xD6, 0xD4), 'label': (0xA0, 0xD4)}   # X021's question (x021_question mode 0)
GREY0 = 0x20                                       # BPS7's greys: palette 3 0x20-0x3F
# round 47, BPS8 A: the story's locks (Work/tmp/bprep2/out/bp2_list.md), by bank: (battle, kind, character, limit, flag or None;
# flag | 0x8000: holds while it is set, else while clear)
STORY_LOCKS = {
    1: [(25, 'in', 1, 11, None), (25, 'in', 2, 11, None), (25, 'in', 3, 11, None), (28, 'out', 19, 0, None)],
    2: [(47, 'guest', 27, 0, None), (51, 'in', 29, 0, None)] + [(b, 'in', 32, 0, None) for b in range(54, 59)]
       + [(61, 'skip', 0, 0, None)] + [(63, 'in', c, 0, None) for c in (20, 21, 22, 23)]
       + [(63, 'in', 36, 0, 0x412), (63, 'in', 37, 0, 0x412 | 0x8000), (68, 'out', 29, 0, None)],
}
# the battle's own code after X012's deployment (x012_battle_deploy's hook 27, the scene's) puts these members elsewhere
# (bank, battle id): {character: cell}. Measured 28 Nov with the screen skipped (Start held: the game's own code on the
# user's saves, Work/tmp/bprep3b/out/bp3h_s2_*): S2 47 Zero (31, 22) (an 8th beside the table's 7), 55 Zero (11, 34) and
# Donhort (9, 53) (off their slots), 57 Donhort (34, 19) (without HP: no slot, placed all the same). S2 63: X1BTL223's
# hook 27 (0x06060678, decomp/s2/scenes/x1btl223.c) gives every deployed member a cell of its own list (HOOK63)
FILLS = {(1, 25): 11, (2, 0x44): 12}                 # (bank, battle): the number the battle's own start hook fits the party to
BATTLE_CELLS = {(2, 0x2F): {27: (31, 22)}, (2, 0x37): {27: (11, 34), 32: (9, 53)}, (2, 0x39): {32: (34, 19)}}
HOOK63_LIST, HOOK63_FIXED = 0x06062194, {20: 0, 22: 1, 23: 2, 21: 3, 36: 4, 37: 4}


def deploy_expect(h, model, order):
    """({character: cell}, what the battle's code moved) the deployment gives: x012_deploy_members (ORDER's members over the
    table's usable slots in turn, a member without HP skipped without a slot), then the battle's own code (BATTLE_CELLS;
    S2 63: f_06060678, every deployed member by the hook's list in id order (bank_s2_force_list): Medion, Syntesis,
    Uryudo, Campbell, Garosh or Jade at entries 0-4, the rest from entry 5)"""
    want, it = {}, iter(order)
    for x, y in model.slots:
        c = next((c for c in it if model.hp[c] > 0), None)
        if c is None: break
        want[c] = (x & 0xFF, y & 0xFF)
    moved = {}
    for c, cell in BATTLE_CELLS.get((model.bank, model.battle), {}).items():
        if c in order: want[c] = moved[c] = cell
    if (model.bank, model.battle) == (2, 0x3F):
        k = 5
        for c in sorted(want):
            if c in HOOK63_FIXED: e = HOOK63_FIXED[c]
            else: e, k = k, k + 1
            x, y = struct.unpack('>hh', h.read(HOOK63_LIST + 4 * e, 4))
            want[c] = moved[c] = (x & 0xFF, y & 0xFF)
    return want, moved


TOP_Y = -1                                         # rounds 50-51: the name row; the stat rows 13 apart from 14
ROW_Y = tuple(14 + 13 * k for k in range(4))
ICON_Y = lambda r: 28 + 26 * r                     # BPS25: no headings, the two icon rows' centres
L_VALUE, R_VALUE = 62, 130
# the level label (bprep.c's LV_LOW): "Lv", or "L" with FIX_LEVEL_LABEL (0d1381ae, 5 Dec: every level label reads L);
# run() sets it from the image's switches
LV_LABEL = 'Lv'
STAT_AT = ((0x85, R_VALUE, ROW_Y[0]), (0x86, R_VALUE, ROW_Y[1]), (0x87, R_VALUE, ROW_Y[2]), (0x88, L_VALUE, ROW_Y[2]),
           (0x89, R_VALUE, ROW_Y[3]))
STAT_NAMES = ('ATK', 'DEF', 'AGL', 'MOV', 'LCK')
ICON_AT = tuple((x, ICON_Y(r)) for x, r in ((150, 0), (174, 0), (150, 1), (174, 1), (208, 0), (208, 1), (248, 0),
                                              (274, 0), (248, 1), (274, 1)))
COL_UP, COL_DOWN, RGB_UP, RGB_DOWN = 19, 20, 0x43F0, 0x47FF   # BP17's light green / light yellow (X003 rows 19, 20)
ITEM_CG_AT = 0x002E0000                            # where the screen reads ITEM_CG.DAT (X014's backdrop scratch)
LUT_TABLE, LUT_BASE = 0x0603C300, 0x0603C640
REC_SIZE = 0xB0
# the bytes X002's recompute (export 36) writes: a swap changes them besides the item words (x002_recompute)
RECOMPUTED = set(range(0x85, 0x95)) | {0x2A, 0x2B, 0xA6, 0xAA, 0xAB, 0xAE, 0x7F} | set(range(0x62, 0x72))


def x5_bank(h):
    """the loaded text bank (work RAM-L 0x00200000) parsed"""
    import x5lib
    raml = h.read(0x00200000, 0x10000)
    w = struct.unpack_from('>12I', raml, 0)
    bo, n, prev = w[9] - 0x200000, 0, 0
    while True:
        v = struct.unpack_from('>I', raml, bo + 4 * n)[0]
        if not (0x200000 <= v < 0x200000 + bo) or v < prev: break
        prev = v; n += 1
    return x5lib.X5(raml[:bo + 4 * n])


def _pack(v):
    a, b = v & 0x00FF00FF, (v >> 4) & 0x00FF00FF
    return ((a | a >> 8) | (b | b >> 8)) & 0xFFFF


def glyph(font, code, shadow):
    """x003_glyph's 16 x 16 texture of 4-bit pixels for code (32-255; style 0, the shadow option GS +0xF8), its rows cut
    after their end code (the words after it are left from the glyph before)"""
    rows = [0] + list(struct.unpack_from('>12H', font, (code - 32) * 26 + 2))
    B = 32
    buf = bytearray(B + 272 + 32)
    fill, out = (3, 4) if shadow else (1, 2)
    off = 17 if shadow else 0
    for r in range(13):
        v, p = (rows[r] << 16) & 0xFFFFFFFF, B + off + r * 16
        while v:
            if v & 0x80000000: buf[p] = fill
            v, p = (v << 1) & 0xFFFFFFFF, p + 1
    p = B
    for n in range(0xE0, 0, -1):
        if n & 15 and buf[p] == fill:
            if buf[p - 17] == fill:
                if not buf[p - 16] and buf[p - 1] != fill: buf[p - 16] = out
                if not buf[p - 1] and buf[p - 16] != fill: buf[p - 1] = out
            if buf[p + 15] == fill:
                if not buf[p - 1] and buf[p + 16] != fill: buf[p - 1] = out
                if not buf[p + 16] and buf[p - 1] != fill: buf[p + 16] = out
        p += 1
    if shadow:
        for i in range(0xF0):
            v = buf[B + i + 17]
            if v: buf[B + i] = (v - 2) & 0xFF
    res = []
    for r in range(16):
        vs = [int.from_bytes(buf[B + r * 16 + 4 * k:B + r * 16 + 4 * k + 4], 'big') for k in range(4)]
        w, last = [None] * 4, 0
        for k in range(3):
            w[k] = _pack(vs[k]) if vs[k] else 0
            if vs[k]: last = k + 1
        if vs[3]: w[3] = _pack(vs[3])
        else: w[last] = 0xFFFF
        res.append(_cut(w))
    return tuple(res)


def _cut(w):
    w = list(w)
    return tuple(w[:w.index(0xFFFF) + 1]) if 0xFFFF in w else tuple(w)


def tex_rows(vram, addr):
    """a character element's texture in VDP1 memory as glyph() gives it"""
    ws = struct.unpack_from('>64H', vram, addr)
    return tuple(_cut(ws[4 * r:4 * r + 4]) for r in range(16))


class Text:
    """X003's characters as the game draws them: the bank's font, the codes by texture"""
    def __init__(self, h):
        self.bank = x5_bank(h)
        self.font = self.bank.font_base
        self.shadow = h.read(h.r32(GSP) + 0xF8, 1)[0] != 0
        self.by_tex = {}
        for c in range(33, 256):
            self.by_tex.setdefault(glyph(self.font, c, self.shadow), c)

    def width(self, c):
        return struct.unpack_from('>H', self.font, (c - 32) * 26)[0]

    def codes(self, msg, colour, name=b''):
        """a message's characters with their colours (code 8: the colour stored less one; 7: the style reset; 0x12 the
        unit's name)"""
        import x5lib
        out, it = [], iter(self.bank.strings[msg])
        for c in it:
            if c == 0: break
            if c == 8: colour = next(it) - 1
            elif c == 7: colour = 7
            elif c == 0x12: out += [(b, colour) for b in name]
            elif c >= 0x20: out.append((c, colour))
            else:
                for _ in range(x5lib.CTRL_PARAMS.get(c, 0)): next(it)
        return out

    def place(self, chars, x, y):
        """[(x, y, code, colour)] of the elements x003_char makes for chars from (x, y) (spaces none; 0xDE / 0xDF over the
        character before, 2 higher)"""
        out = []
        for c, col in chars:
            w = self.width(c)
            if c == 32: x += w; continue
            if c in (0xDE, 0xDF): out.append((x + 1 - w, y - 2, c, col)); x += 1
            else: out.append((x, y, c, col)); x += w
        return out

    def right(self, s, x, y, colour):
        cs = [(ord(ch), colour) for ch in s]
        return self.place(cs, x - sum(self.width(c) for c, _ in cs), y)


def find_window(h, cx, cy, w=None, hh=None):
    for k in range(12):
        p = WINDOWS + 56 * k
        if h.r32(p + 4) and h.r16(p + 12) == cx and h.r16(p + 14) == cy and (w is None or (h.r16(p + 8) == w and h.r16(p + 10) == hh)):
            return p
    return None


def elems(h, win):
    out, e, n = [], h.r32(win), 0
    while e and n < 300:
        b = h.read(e, 48)
        out.append(dict(addr=e, type=struct.unpack_from('>h', b, 4)[0], x=struct.unpack_from('>h', b, 8)[0],
                        y=struct.unpack_from('>h', b, 10)[0], colr=struct.unpack_from('>H', b, 22)[0],
                        tex=struct.unpack_from('>H', b, 24)[0], size=struct.unpack_from('>H', b, 26)[0]))
        e = struct.unpack_from('>I', b, 0)[0]; n += 1
    return out


def mw_chars(h, txt, secs):
    """the member window's characters: {(x, y): (code or None, colour)} at the places x003_char was given"""
    win = find_window(h, *MW_GEOM)
    if not win: return None
    vram = beetle_vram1(secs)
    lut = h.r16(LUT_BASE)
    out = {}
    for e in elems(h, win):
        if e['type'] != 1: continue
        out[(e['x'] - 6, e['y'] - 8)] = (txt.by_tex.get(tex_rows(vram, e['tex'] * 8)), (e['colr'] - lut) // 4)
    return out


def beetle_vram1(secs):
    import beetle
    return beetle.be16_words(secs['VDP1']['VRAM'])


def mw_expect(txt, rec, stats=None):
    """the member window's characters for a record (x026_info_draw's texts in the mockup's places): {(x, y): (code,
    colour)}; stats: {k: (value, colour)} in place of the record's (BP17)"""
    lv, out, r = rec[0x13], [], ROW_Y
    name = rec[:16].split(b'\0')[0]
    out += txt.place(txt.codes(0x137, 6, name), 4, TOP_Y)
    out += txt.place(txt.codes(0x19F + rec[0x78], 4), 92, TOP_Y)
    out += txt.place([(ord(c), 6) for c in LV_LABEL], 196, TOP_Y) + txt.right(str(lv), 232, TOP_Y, 6)
    out += txt.place([(ord(c), 14) for c in 'HP'], 8, r[0]) + txt.place([(ord(c), 14) for c in 'MP'], 8, r[1])
    for msg, x, y in ((0xA0, 8, r[2]), (0xA1, 8, r[3]), (0x81, 70, r[0]), (0x82, 70, r[1]), (0x9F, 70, r[2]), (0xA2, 70, r[3])):
        out += txt.place(txt.codes(msg, 14), x, y)
    out += txt.right(str(struct.unpack_from('>h', rec, 0x82)[0]), L_VALUE, r[0], 7)
    out += txt.right(str(rec[0x84]), L_VALUE, r[1], 7) + txt.right(str(rec[0x95]), L_VALUE, r[3], 7)
    for k, (o, x, y) in enumerate(STAT_AT):
        v, c = (stats or {}).get(k, (rec[o], 7))
        out += txt.right(str(v), x, y, c)
    # (round 51, BPS25: no MAGIC / EQUIP / ITEM headings)
    return {(x, y): (c, col) for x, y, c, col in out}


def icon_expect(h, icg, rec):
    """the 10 icons' expected 24 x 24 textures (None: an empty slot): the spells (record +0x24), the worn items, the bag;
    item icons through data word 5's table, spells through word 4's (+0x12A48), the broken mark (word 3's second 8 x 8)
    at row 16, column 16 on bit 14 (x026_broken_mark)"""
    import lzss
    t5, t4, t3 = h.r32(0x0606803C), h.r32(0x06068030), h.r32(0x06068024)
    dots = struct.pack('>%dH' % 64, *lzss.decode(h.read(t3, 0x400))[0][:64])
    out = []
    for k in range(10):
        if k < 4:
            v = rec[0x24 + 2 * k]
            src = 0x12A48 + h.r32(t4 + 4 * v) if v else None
        else:
            v = struct.unpack_from('>h', rec, 0x2C + 2 * (k - 4) if k < 6 else 0x30 + 2 * (k - 6))[0]
            src = h.r32(t5 + 4 * (v & 0x1FF)) if v & 0x1FF else None
        if src is None: out.append(None); continue
        w = lzss.decode(icg, src)[0]
        px = bytearray(struct.pack('>%dH' % len(w), *w)[:576])
        if k >= 4 and v & 0x4000:
            for j in range(64): px[0x190 + (j >> 3) * 24 + (j & 7)] = dots[64 + j]
        out.append(bytes(px))
    return out


def mw_check(R, h, txt, secs, rec, label, stats=None, icg=None, skip_stats=False):
    """the member window against a record: every character (code, place, colour) and nothing else; the 10 icons.
    skip_stats: the five equipment stats left to BEAT (the item cursor out)"""
    got = mw_chars(h, txt, secs)
    if got is None:
        R.check(False, f'{label}: the member window is not open'); return
    want = mw_expect(txt, rec, stats)
    if skip_stats:
        near = lambda p: any(p[1] == y and x - 30 <= p[0] < x for _, x, y in STAT_AT)
        want = {p: v for p, v in want.items() if not near(p)}
        got = {p: v for p, v in got.items() if not near(p)}
    miss = [(p, w) for p, w in want.items() if got.get(p) != w]
    extra = [p for p in got if p not in want]
    name = rec[:16].split(b'\0')[0]
    R.check(not miss and not extra, f'{label}: the member window\'s text for {name!r} (class {rec[0x78]}, Lv {rec[0x13]}): '
            f'{len(want)} characters, each its code, place and colour (X003\'s elements, their glyph textures in VDP1 memory)'
            + (f'; wrong or missing {[(p, w, got.get(p)) for p, w in miss[:6]]}' if miss else '')
            + (f'; extra {[(p, got[p]) for p in extra[:6]]}' if extra else ''))
    if icg is None: return
    win = find_window(h, *MW_GEOM)
    vram = beetle_vram1(secs)
    icons = [e for e in elems(h, win) if e['type'] == 2]
    exp = icon_expect(h, icg, rec)
    bad, n = [], 0
    for k, (x, y) in enumerate(ICON_AT):
        e = next((e for e in icons if (e['x'], e['y']) == (x, y)), None)
        if not e: bad.append(f'{k}: no element at {(x, y)}'); continue
        if exp[k] is None:
            if e['size'] != 0x108: bad.append(f'{k}: an empty slot drawn {e["size"]:#x}')
            continue
        n += 1
        if e['size'] != 0x318 or vram[e['tex'] * 8:e['tex'] * 8 + 576] != exp[k]:
            bad.append(f'{k}: texture at {e["tex"] * 8:05X} (size {e["size"]:#x}) is not its ITEM_CG picture')
    R.check(not bad, f'{label}: the 10 icon places (4 spells, 2 worn, 4 bag): {n} icons, each its ITEM_CG.DAT picture '
            f'(data words 4 / 5, the broken mark on bit 14), the rest empty' + (f'; {bad[:5]}' if bad else ''))


def item_row(h, k):
    k &= 0x1FF
    a = 0x0602D38C - 18 * 24 + (k - 300) * 24 if 300 <= k < 318 else 0x0602D54C + 24 * k
    return h.read(a, 24)


class Items:
    """the item cursor's rules as the game's equip code has them (x002_can_equip, x002_equip_slot, x002_equip,
    x008_equip_ask): a bag item may be put on when it is worn in a hand, the member may wear it, and the piece worn there
    is neither cursed (row +3 bit 0) nor stuck (bit 3); the swap: the worn one into its bag slot (none: the bag closed up)"""
    def __init__(self, h):
        self.h = h
        self.listed, p = [], 0x0602D544
        while h.read(p, 1)[0] != 0xFF: self.listed.append(h.read(p, 1)[0]); p += 1

    def can(self, rec, cid, k):
        e = item_row(self.h, k)
        t, f = e[2], e[4]
        if t <= 9: return -1
        if t != 0x81 and t not in rec[0x5A:0x62]: return -2
        if f & 4 and cid not in self.listed: return -3
        if f & 8 and rec[0x0F] != 1: return -4
        if f & 16 and rec[0x0F] != 2: return -4
        if f & 1 and rec[0x78] <= 31: return -5
        if f & 2 and rec[0x78] <= 71: return -6
        return 0

    def hand(self, k):
        q = item_row(self.h, k)[2] // 10
        return -1 if not q else int(q > 9)

    def wearable(self, rec, cid, s):
        """bag slot s: (its hand, '') or (-1, why not)"""
        v = struct.unpack_from('>h', rec, 0x30 + 2 * s)[0]
        if not v & 0x1FF: return -1, 'an empty slot'
        hd = self.hand(v)
        if hd < 0: return -1, f'item {v & 0x1FF:#x} is not equipment'
        c = self.can(rec, cid, v)
        if c: return -1, f'item {v & 0x1FF:#x}: can-equip {c}'
        w = struct.unpack_from('>h', rec, 0x2C + 2 * hd)[0]
        if w and item_row(self.h, w)[3] & 9:
            return -1, f'the worn {w & 0x1FF:#x} is {"cursed" if item_row(self.h, w)[3] & 1 else "stuck"}'
        return hd, ''

    @staticmethod
    def swap(rec, s, hd):
        r = bytearray(rec)
        v = r[0x30 + 2 * s:0x32 + 2 * s]
        w = r[0x2C + 2 * hd:0x2E + 2 * hd]
        r[0x2C + 2 * hd:0x2E + 2 * hd] = v
        if any(w):
            r[0x30 + 2 * s:0x32 + 2 * s] = w
        else:
            bag = [r[0x30 + 2 * i:0x32 + 2 * i] for i in range(4) if i != s and any(r[0x30 + 2 * i:0x32 + 2 * i])]
            bag += [b'\0\0'] * (4 - len(bag))
            r[0x30:0x38] = b''.join(bag)
        return bytes(r)


# ---- step 4: the storage bar, the pick's marks (round 49 A: under the member window, as the 2 x 8 mockup) -----------
BAR_GEOM = (160, 192, 293, 24)                    # the bar's window: centre, inside (frame lines 174-209)
PAGE, BAR_Y, COUNT_Y = 10, 12, 14
BAR_X = lambda c: 20 + 28 * c
DEPOT, RARE_INDEX = 0x060311A0, 0x06036520        # X002's depot counts (S3's nibbles, byte counters by x002_rare_init)
DIGITS = 0x0600D7A8                               # x003_digit's 8 x 7 digit textures (64 bytes each, 1ST's data)
CURSORS = 0x0603C870                              # X003's 4 cursors (32 bytes: +0 window, +8 / +10 place, +16 / +18 a box's
                                                  # size, +26 kind: 0 a box, 1 the hand)


def depot_counts(h, last):
    """{kind: count} of the depot (x002_count's layout: a nibble per item, the rare items' bytes, ids 300 on a byte from the
    table's end down)"""
    t, rare, out = h.read(DEPOT, 256), h.read(RARE_INDEX, 300), {}
    for k in range(1, last + 1):
        n = t[255 + 300 - k] if k > 299 else t[rare[k]] if rare[k] else (t[k >> 1] & 15 if k & 1 else t[k >> 1] >> 4)
        if n: out[k] = n
    return out


def bar_check(R, h, model, secs, icg, label):
    """the bar's page against the model: each cell's icon (its kind's ITEM_CG picture, the cells after the last kind empty)
    and, for a count above 1, its digits (the small 8 x 7 digits, X003 export 20) centred under the icon; nothing else"""
    import lzss
    win = find_window(h, *BAR_GEOM)
    if not win:
        R.check(False, f'{label}: the bar\'s window is not open'); return
    vram = beetle_vram1(secs)
    t5 = h.r32(0x0606803C)
    els = elems(h, win)
    icons = [e for e in els if e['type'] == 2]
    dtex = {h.read(DIGITS + 64 * d, 64): d for d in range(10)}
    bad, want, kinds, ones, many = [], set(), [], 0, 0
    for c in range(PAGE):
        i = model.page * PAGE + c
        k = model.kinds[i] if i < len(model.kinds) else 0
        e = next((e for e in icons if (e['x'], e['y']) == (BAR_X(c), BAR_Y)), None)
        if not e: bad.append(f'cell {c}: no element'); continue
        if not k:
            if e['size'] != 0x108: bad.append(f'cell {c}: a picture ({e["size"]:#x}) where the list has none')
            continue
        w = lzss.decode(icg, h.r32(t5 + 4 * k))[0]
        px = struct.pack('>%dH' % len(w), *w)[:576]
        if e['size'] != 0x318 or vram[e['tex'] * 8:e['tex'] * 8 + 576] != px:
            bad.append(f'cell {c}: not {k:#x}\'s picture')
        n = model.depot[k]
        kinds.append(f'{k:#x} x{n}')
        if n == 1: ones += 1; continue
        many += 1
        x = BAR_X(c) + 9 - (16 if n > 9 else 8)   # round 51: ending at the icon's right edge
        for j, ch in enumerate(str(n)): want.add((x + 8 * j + 6, COUNT_Y + 6, int(ch)))
    got = {(e['x'], e['y'], dtex.get(vram[e['tex'] * 8:e['tex'] * 8 + 64])) for e in els if e['type'] == 1}
    R.check(not bad and got == want and len(icons) == PAGE,
            f'{label}: the bar (page {model.page + 1} of {len(model.kinds) // PAGE + 1}, {len(model.kinds)} kinds as X026 lists '
            f'them): {kinds or "nothing"}; {many} counts in the small digits under their icons, {ones} of 1 without a '
            f'number (round 49)' + (f'; {bad[:4]}' if bad else '')
            + ('' if got == want else f'; digits shown {sorted(got - want)[:6]}, missing {sorted(want - got)[:6]}'))


def cursors(h):
    out = []
    for k in range(4):
        p = CURSORS + 32 * k
        if h.r32(p):
            out.append(dict(win=h.r32(p), kind=h.r16(p + 26), w=h.r16(p + 16), hh=h.r16(p + 18),
                            x=struct.unpack('>h', h.read(p + 8, 2))[0], y=struct.unpack('>h', h.read(p + 10, 2))[0]))
    return out


def mark_check(R, h, model, label):
    """BPS9's marks against the model: the giver's portrait boxed (34 x 34, as X026's transfer marks its first pick) while
    another member is shown; the picked item's icon where it is shown boxed (26 x 26) when X003 has a cursor free (the
    grid's, its arrows, the item cursor before it), else blinking (its element's picture on and off over 72 frames)"""
    cs = cursors(h)
    gwin, mwin, bwin = (find_window(h, *g) for g in (GRID_GEOM, MW_GEOM, BAR_GEOM))
    used = 1 + (model.top > 0) + (model.top + ROWS < model.rows) + bool(model.items)
    want, k, bad = [], None, []
    if model.pick:
        g = model.giver
        if model.member() != g and 0 <= g // COLS - model.top < ROWS and used < 4:
            want.append(dict(win=gwin, kind=0, w=34, hh=34, x=3 + (g % COLS) * CELL_W, y=(g // COLS - model.top) * CELL_H))
            used += 1
        m, s = model.pick
        if m < 0 and 0 <= s - model.page * PAGE < PAGE: k = (bwin, BAR_X(s - model.page * PAGE), BAR_Y)
        elif m >= 0 and m == model.member(): k = (mwin, *ICON_AT[4 + s])
    blink = k is not None and used >= 4
    if k is not None and not blink: want.append(dict(win=k[0], kind=0, w=26, hh=26, x=k[1] - 13, y=k[2] - 14))
    marks = [c for c in cs if c['kind'] == 0 and (c['w'], c['hh']) in ((34, 34), (26, 26))]
    if sorted(map(str, marks)) != sorted(map(str, want)): bad.append(f'boxes {marks}, the model {want}')
    seen = set()
    if blink:
        e = next((e for e in elems(h, k[0]) if e['type'] == 2 and (e['x'], e['y']) == k[1:]), None)
        for _ in range(24):
            h.run(3)
            seen.add(h.r16(e['addr'] + 26) if e else None)
        if seen != {0x318, 0x108}: bad.append(f'the blinking icon\'s sizes {sorted(map(str, seen))}')
    R.check(not bad, f'{label}: the marks: ' + (f'the pick {model.place(*model.pick)}' if model.pick else 'no pick')
            + (f', the giver {model.ids[model.giver]}\'s portrait boxed' if any(w['w'] == 34 for w in want) else '')
            + (', its icon boxed' if k is not None and not blink else ', its icon blinking (no X003 cursor free: '
               f'{len(cs)} out)' if blink else ', its icon not shown') + f' ({len(cs)} X003 cursors out)'
            + (f'; {bad}' if bad else ''))
    return 72 if blink else 0


def rec_check(R, h, model, label):
    """every force member's record against the model: unchanged byte for byte (the previews leave nothing), but a swapped
    member's item words as the swaps put them and its recomputed bytes free; after a swap the five stats as BP17 showed
    them with the item on (the changed ones its new values, the rest as before)"""
    bad, notes = [], []
    for cid in model.ids:
        mem, want = h.read(CHARS + REC_SIZE * cid, REC_SIZE), model.recnow[cid]
        if cid in model.swapped:
            d = [i for i in range(REC_SIZE) if mem[i] != want[i] and i not in RECOMPUTED]
            pv = model.after_swap.get(cid)
            if pv:
                new, before = pv
                st = [mem[o] for o, _, _ in STAT_AT]
                exp = [new.get(k, before[k]) for k in range(5)]
                if st != exp: bad.append(f'{cid}: stats {dict(zip(STAT_NAMES, st))}, BP17 showed {dict(zip(STAT_NAMES, exp))}')
                else: notes.append(f'{cid}: stats {dict(zip(STAT_NAMES, st))} = BP17\'s')
        else:
            d = [i for i in range(REC_SIZE) if mem[i] != want[i]]
        if d: bad.append(f'{cid}: bytes {[hex(i) for i in d[:8]]} differ')
    mem = depot_counts(h, model.last)
    dd = sorted(k for k in set(mem) | set(model.depot) if mem.get(k, 0) != model.depot.get(k, 0))
    if dd: bad.append(f'the depot: {[(hex(k), mem.get(k, 0), model.depot.get(k, 0)) for k in dd[:6]]} (memory, model)')
    R.check(not bad, f'{label}: the force\'s {len(model.ids)} records as the model has them (changed: {sorted(model.swapped)}, '
            f'their item words exactly; the rest byte for byte as the screen opened) and the depot\'s {len(mem)} kinds\' '
            f'counts (X002 data 0x060311A0) as the model has them' + (f'; {"; ".join(notes)}' if notes else '')
            + (f'; {bad[:5]}' if bad else ''))


def disc_file(cue, name):
    """a file of the image (the root's)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    from iso import Iso
    from build_disc import parse_cue
    iso = Iso(parse_cue(cue)[0]['file'])
    f = next((f for f in iso.walk() if f['name'] == name), None)
    return iso.read(f['lba'], f['size']) if f else None


def beat_check(R, h, txt, model, cid, label):
    """BP17 over two beats (66 frames, a state every 3): with a bag item that may be put on under the cursor, the stats it
    changes alternate together between the value now (white, colour 7) and the value with it on (colour 19 higher, 20
    lower), the others stay white; without one nothing alternates. The values with it on are kept for the swap's check"""
    rec = h.read(CHARS + REC_SIZE * cid, REC_SIZE)
    now = [rec[o] for o, _, _ in STAT_AT]
    seen, phases, frames, shots = [], [], 0, set()
    for i in range(23):
        h.run(3); frames += 3
        st = stats_shown(h, txt, state_sections(h.state_bytes()))
        seen.append(st)
        ph = tuple(k for k in range(5) if st[k] != (now[k], 7))
        phases.append(ph)
        if bool(ph) not in shots and model.preview_expected() and len(phases) > 1 and bool(phases[-2]) == bool(ph):
            shots.add(bool(ph)); R.shot(f'bp17_{cid}_{"new" if ph else "now"}')   # (a phase 3 frames old: the screen shows it)
    changed = sorted({k for ph in phases for k in ph})
    new = {}
    bad = []
    for st in seen:
        for k in range(5):
            v, c = st[k]
            if (v, c) == (now[k], 7): continue
            if c not in (COL_UP, COL_DOWN) or (c == COL_UP) != (v is not None and v > now[k]):
                bad.append(f'{STAT_NAMES[k]} {v} in colour {c} (now {now[k]})')
            if new.setdefault(k, v) != v: bad.append(f'{STAT_NAMES[k]} shows {v} and {new[k]}')
    flips = [i for i in range(1, len(phases)) if bool(phases[i]) != bool(phases[i - 1])]
    together = all(ph in ((), tuple(changed)) for ph in phases)
    model.pv_seen[cid] = (new, now, model.pv_key())
    if model.preview_expected() and not changed and not bad:
        R.check(True, f'{label}: BP17 on {model.where()}: an item that may be put on, changing none of the five stats shown '
                f'(nothing alternates; the swap\'s record check holds the stats to it)')
    elif model.preview_expected():
        ok = changed and not bad and together and len(flips) >= 2 and any(phases) and not all(phases)
        gaps = [3 * (b - a) for a, b in zip(flips, flips[1:])]
        R.check(ok, f'{label}: BP17 on {model.where()}: {", ".join(f"{STAT_NAMES[k]} {now[k]} / {new.get(k)}" for k in changed) or "nothing"} '
                f'alternating together (new values in {sorted({c for st in seen for v, c in st if c != 7})}), '
                f'{len(flips)} changes in {frames} frames, {gaps} frames apart' + (f'; {bad[:4]}' if bad else '')
                + ('' if together else '; not together'))
    else:
        R.check(not changed and not bad, f'{label}: BP17 on {model.where()}: nothing alternates (no item there to put on)'
                + (f'; changed {changed} {bad[:3]}' if changed or bad else ''))
    return frames


def stats_shown(h, txt, secs):
    """the five equipment stats as the member window shows them: [(value or None, colour)]"""
    got = mw_chars(h, txt, secs) or {}
    out = []
    for o, x, y in STAT_AT:
        cs = sorted((p, v) for p, v in got.items() if p[1] == y and x - 30 <= p[0] < x)
        s = ''.join(chr(c) if c and 48 <= c <= 57 else '?' for (_, (c, _)) in cs)
        cols = {col for (_, (_, col)) in cs}
        out.append((int(s) if s.isdigit() else None, cols.pop() if len(cols) == 1 else None))
    return out


def question_check(R, h, txt, secs, fb, model, n, q, mw):
    """the prompt (BPS5 B, BPS6): its text window ("Are you ready for battle?", and the room line when the model says more
    could be chosen) over X021's question: the yes and no icon windows (their sprites the four pictures of the file's copy,
    the chosen one lit or not, the other its own) and the label's window (the bank's 0x77 YES or 0x78 NO as the model's
    choice); the member window closed; the grid, the text window and the question's three windows open"""
    import lzss
    bad = []
    data = fb[0] if fb else None
    yo, yb = struct.unpack_from('>HH', data, TABLE_OFS + 0x50) if data else (0, 0)
    pics = None
    if yo:
        w = lzss.decode(data, yo)[0]
        raw = struct.pack('>%dH' % len(w), *w)
        pics = [raw[k * 0x300:(k + 1) * 0x300] for k in range(4)]
        if h.read(0x0606CFA0, yb) != data[yo:yo + yb]:
            bad.append('the file\'s Yes / No stream is not the resident X021\'s (0x0606CFA0)')
    vram = beetle_vram1(secs)
    wy, wn, wl = (find_window(h, *QI[k]) for k in ('yes', 'no', 'label'))
    if not q or mw or not wl: bad.append(f'windows: text {bool(q)}, member {bool(mw)}, label {bool(wl)}')
    if pics:
        for k, win in ((0, wy), (1, wn)):
            sp = [e for e in elems(h, win)] if win else []
            if len(sp) != 1 or sp[0]['size'] != 0x418 or vram[sp[0]['tex'] * 8:sp[0]['tex'] * 8 + 0x300] not in pics[2 * k:2 * k + 2]:
                bad.append(f'{("yes", "no")[k]} icon: {[(e["type"], hex(e["size"])) for e in sp]}')
    sel = model.prompt or 0
    if wl:
        got = sorted((e['x'] - 6, txt.by_tex.get(tex_rows(vram, e['tex'] * 8))) for e in elems(h, wl) if e['type'] == 1)
        word = ''.join(chr(c) if c else '?' for _, c in got)
        want = ''.join(chr(c) for c, _ in txt.codes(0x78 if sel else 0x77, 7))
        if word != want: bad.append(f'label {word!r}, not {want!r}')
    if q:
        got = sorted((e['y'] - 8, e['x'] - 6, txt.by_tex.get(tex_rows(vram, e['tex'] * 8))) for e in elems(h, q) if e['type'] == 1)
        lines = {}
        # (a character whose texture is no glyph of the font shows as U+FFFD and fails the check: the text's own "?" stays)
        for y, x, c in got: lines.setdefault(y, []).append(chr(c) if c else '\ufffd')
        text = [''.join(v) for _, v in sorted(lines.items())]
        want = ['Areyoureadyforbattle?'] + (['Youstillhaveroominyourforce.'] if model.room() else [])
        if text != want: bad.append(f'text {text}, the model {want}')
    R.check(not bad and n == 5, f'the prompt: {n} X003 windows (the grid, the text, X021\'s yes, no and label; the member window '
            f'closed); the text {"with" if model.room() else "without"} the room line; '
            + ('the icons X021\'s pictures as the file holds them (= the resident X021\'s stream)' if pics else 'no icons')
            + f'; the label {"NO" if sel else "YES"}' + (f'; {bad}' if bad else ''))


def one_room_boot(R, at_load=None):
    """the save loaded through the one-room boot (the old boot's copy, 30 Nov 2026): Start; S1's five wake-up lines in Gabriel's
    room (scene 1.1, B tapped: no Campaign select is chosen); the Begin / Load / Erase / Copy menu; Load, the file list, the
    chosen save; S1's closing pair of lines (B tapped); the save's own scene. Same marks as reserves_play.Run.boot"""
    import reserves_play as RP
    h, PAD = R.h, R.PAD
    menu, listed, cleared, tries = None, None, False, 0
    dirs = ['LEFT', 'RIGHT', 'UP']
    scene = struct.unpack_from('>h', R.save, 12 + 0x10)[0]
    for f in range(R.a.frames):
        w = RP.T.where(h)
        sc = (w[1], w[2]) if w else None
        b = set()
        if sc and sc[0] == 0 and not cleared:
            h.write(RP.MENU_REC + 0xF4, bytes(8)); cleared = True
        if listed is not None:
            if at_load and sc and sc[0] == scene:
                at_load(f); at_load = None
            if f > listed + 100 and sc and sc[0] == scene and f > listed + 400:
                R.say(f'frame {f}: the file own scene {scene} (entry {sc[1]})'); return True
            b = {PAD['B']} if f % 40 in range(20, 24) else set()      # (the closing lines too)
        elif sc and sc[0] == 0: b = {PAD['START']} if f % 120 in range(60, 63) else set()
        elif sc == (1, 1):
            if menu is None and cleared and h.r32(RP.MENU_REC + 0xF4) == 0x1D and h.r32(RP.MENU_REC + 0xF8) == 0x1E:
                menu = f
            if menu is not None:
                t = f - menu
                d = dirs[tries % len(dirs)]
                b = {PAD[d]} if t in range(60, 64) else {PAD['B']} if t in range(130, 133) else set()
                if t in range(420, 424) or t in range(480, 484): b = {PAD['A']}
                if t == 600: menu, tries = f - 30, tries + 1
            else:
                b = {PAD['B']} if f % 40 in range(20, 24) else set()  # the wake-up lines
        h.buttons = b; h.run(1)
        if menu is not None and listed is None and h.read(RP.FM_STATE, 1)[0] == 1 and h.read(RP.FM_SCEN, 1)[0] == 4                 and h.read(RP.FILES + 2, 1)[0]:
            listed = f
            R.run(90); R.shot('continue_list')
            R.run(4, ('B',)); R.run(10)
    R.say(f'NOT LOADED: the file own scene {scene} was not reached in {R.a.frames} frames'); R.shot('not_loaded')
    return False


def run(a):
    import reserves_play as RP
    from libretro_host import PAD
    a.image, a.cart, a.grid = a.image, a.cart, 3
    R = RP.Run(a)
    h = R.h
    marks, pre = {}, {}
    fb = None if not a.bprep else bprep_file(a.bprep)
    ra = 'RESERVES_ALWAYS' in image_switches(a.image)
    global LV_LABEL
    LV_LABEL = 'L' if 'FIX_LEVEL_LABEL' in image_switches(a.image) else 'Lv'

    class Loaded(Exception): pass

    def at_load(f):
        """the first frame the game state is the save's: the boot's loop left (from here this run's own input)"""
        marks['load'] = 0
        if a.fresh_battle:
            fl = bytearray(h.read(FLAGS, 0x40))
            fl[0x109 >> 3] &= ~(1 << (0x109 & 7)) & 0xFF
            h.write(FLAGS, bytes(fl))
            R.say(f'boot frame {f}: SYNTHETIC: the save\'s battle started over (flag 0x109 cleared as the game state became the save\'s)')
        pre['f109'] = h.read(FLAGS + (0x109 >> 3), 1)[0] >> (0x109 & 7) & 1
        pre['on'] = [i for i in range(60) if h.read(CHARS + 0xB0 * i + 0x99, 1)[0]]
        for i in range(60): h.write(CHARS + 0xB0 * i + 0x99, bytes(1))
        R.say(f'boot frame {f}: the save\'s scene; SYNTHETIC (both runs alike): the characters\' deployed bytes (+0x99: '
              f'{pre["on"]} from the save) cleared so that the deployment shows (it sets them again)')
        if a.swap_buttons:
            g_ = h.r32(GSP)
            h.write(g_ + 0x104, struct.pack('>3H', 0x0100, 0x0600, 0x0200))
            R.say(f'boot frame {f}: SYNTHETIC: the game\'s button settings changed (game state +0x104 confirm B, +0x106 cancel '
                  f'A / C, +0x108 menu C): the screen keeps the user\'s buttons (BPS4)')
        if a.all_in_force:
            g = h.read(h.r32(GSP) + 0x102, 1)[0]
            fl = bytearray(h.read(FLAGS, 0x20))
            added = []
            for i in range(60):
                s = 4 if i & 1 else 0
                if (fl[i >> 1] >> s) & 7 != g:
                    fl[i >> 1] = (fl[i >> 1] & ~(15 << s) & 0xFF) | ((g | 8) << s); added.append(i)
            h.write(FLAGS, bytes(fl))
            R.say(f'boot frame {f}: SYNTHETIC: characters {added} put into force {g}\'s reserve (a force of 60, eight rows)')
        raise Loaded()
    try:
        ok = (R.boot if a.old_boot else lambda cb: one_room_boot(R, cb))(at_load)
    except Loaded:
        ok = True
    if not ok or 'load' not in marks: R.fails += 1; return done(R, a, marks)
    t0 = 0
    R.say(f'the save\'s scene: frame 0 from here (flag 0x109 {pre.get("f109")}; bank {R.bank}; RESERVES_ALWAYS '
          f'{"on" if ra else "off"} in the image)')
    if pre.get('f109'):
        R.check(False, 'the save resumes its battle (flag 0x109 set): no deployment and no screen; use --fresh-battle')
        return done(R, a, marks)
    gs = R.gs()
    f, deployed, model, tokens, nib_up = 0, None, None, None, None
    x15 = h.read(X015, 32)
    for k in range(a.frames):
        f += 1
        tap = (f % 60 in range(30, 33) and 'code' not in marks and 'set_in' not in marks) \
            or (f % 20 in range(10, 13) and ('set_in' in marks or 'left' in marks))
        b = (('START',) if a.hold_start else ()) + (('B',) if tap else ())
        h.buttons = {PAD[x] for x in b}; h.run(1)
        if 'set_in' not in marks and h.read(X015, 32) != x15:
            marks['set_in'] = f; R.say(f'frame {f}: X015 read (0x{X015:08X}): the battle set in, the battle starts')
        if 'code' not in marks and 'peek' not in marks and fb and h.read(TABLE, 4) == MAGIC                 and h.read(H['BPREP_BASE'], 16) != fb[0][:16]:
            # round 54: X002 reads the file's last sector (its table) alone to tell whether the battle has a story lock; the
            # overlay is read when its first bytes (the entry) are where the file has them
            marks['peek'] = f; R.say(f'frame {f}: the table sector of the file read alone (X002: story locks)')
        if 'code' not in marks and h.read(TABLE, 4) == MAGIC and (not fb or h.read(H['BPREP_BASE'], 16) == fb[0][:16]):
            marks['code'] = f; R.say(f'frame {f}: the overlay read (its table at {TABLE:08X})')
            pre['lut'] = h.read(LUT_TABLE + COL_UP * 32, 64)
            cr = vdp2(state_sections(h.state_bytes()))[1]
            pre['cram19'] = cr[2 * COL_UP:2 * COL_UP + 4]
            pre['grey'] = cr[0x600 + 2 * GREY0:0x600 + 2 * GREY0 + 64]
            bid = h.r16(gs + 0x18)
            pre['skip'] = any(b == bid and k == 'skip' for b, k, _, _, _ in STORY_LOCKS.get(R.bank, []))
            if a.no_screen: pre['skip'] = True      # round 54: the rule (members not above the slots): no screen
            if pre['skip']: R.say(f'  battle {bid} (bank {R.bank}): the story skips the screen here (BPS8 A)')
        regs = h.read(VREGS, 0x120)
        bgon = struct.unpack_from('>H', regs, 0x20)[0]
        if 'code' in marks and 'shown' not in marks and not pre.get('skip') and bgon & ~0x0202 in (0x0101, 0):
            marks['shown'] = f; R.say(f'frame {f}: NBG0 on beside NBG1 (BGON {bgon:#06x}): the picture set up')
        if 'shown' in marks and 'up' not in marks and struct.unpack_from('>H', regs, 0x114)[0] == 0:
            marks['up'] = f
            R.say(f'frame {f}: the fade in over in SGL\'s copy: the screen up (the state 2 frames later)')
            h.buttons = set(); h.run(2); f += 2
            st = h.state_bytes()
            open(os.path.join(a.out, 'screen.state'), 'wb').write(st)
            R.shot('screen')
            secs = state_sections(st)
            check_screen(R, *vdp2(secs), bprep_for_bank(a.bprep, R.bank, fb), R.bank, bid)
            model = Model(h, ra, R.bank, 317 if image_banks(a.image) else 299)
            nib_up = list(model.nib)
            R.say(f'  the force {model.g} (leader {model.lead}, battle {model.battle:#x}): {len(model.ids)} members {model.ids}; the '
                  f'limit {model.limit} (the table\'s usable force slots); the opening choice {model.order}; locked '
                  f'{sorted(model.locked)}; without HP {[i for i in model.ids if model.hp[i] <= 0]}')
            grid_check(R, h, model, secs, 'the opening grid')
            # round 48, BPS15 (the 2 x 8 mockup): the grid's window and the member window opened at their places (X003's
            # window records), the grid's frame (6 lines outside a window's inside) within the lines shown, the member
            # window's frame right under it, at least 36 lines left under that for step 4's storage bar
            fr = lambda g: (g[1] - g[3] // 2 - 6, g[1] + g[3] // 2 + 6)
            (gt, gb), (mt, mb) = fr(GRID_GEOM), fr(MW_GEOM)
            gw_, mw_, bw_ = find_window(h, *GRID_GEOM), find_window(h, *MW_GEOM), find_window(h, *BAR_GEOM)
            bt, bb = fr(BAR_GEOM)
            R.check(bool(gw_ and mw_ and bw_) and gt >= SHOWN[0] and gb < mt and mb < bt and bb <= SHOWN[1],
                    f"the layout: the grid's window"
                    f' {GRID_GEOM} (frame lines {gt}-{gb}, the lines shown {SHOWN[0]}-{SHOWN[1]}), '
                    f'the member window {MW_GEOM} (frame {mt}-{mb}), the storage bar {BAR_GEOM} (frame {bt}-{bb}, round 49: '
                    f'under the member window)'
                    + ('' if gw_ and mw_ and bw_ else f'; open: grid {bool(gw_)}, member window {bool(mw_)}, bar {bool(bw_)}'))
            # step 3: ITEM_CG.DAT as read, BP17's colours, the member window for the first member
            txt = Text(h)
            dicg = disc_file(a.image, 'ITEM_CG.DAT')
            icg = h.read(ITEM_CG_AT, len(dicg)) if dicg else None
            R.check(dicg is not None and icg == dicg, f'ITEM_CG.DAT read to {ITEM_CG_AT:08X} (work RAM-L, X014\'s backdrop '
                    f'scratch): {len(dicg or b"")} bytes, the image\'s file')
            _, cram, _ = vdp2(secs)
            v1 = beetle_vram1(secs)
            lutv = h.r16(LUT_BASE)
            rows_ok = all(h.read(LUT_TABLE + c * 32, 10) == struct.pack('>5H', 0, 0x2000 | c, 0x2400 | c, 0x2008, 0x2408)
                          and v1[(lutv + c * 4) * 8:(lutv + c * 4) * 8 + 10] == h.read(LUT_TABLE + c * 32, 10)
                          for c in (COL_UP, COL_DOWN))
            R.check(rows_ok and cram[2 * COL_UP:2 * COL_UP + 4] == struct.pack('>2H', RGB_UP, RGB_DOWN),
                    f'BP17\'s colours: X003\'s LUT rows 19 and 20 (RAM and VDP1) as its own rows, CRAM 19 {RGB_UP:#06x} '
                    f'(light green), 20 {RGB_DOWN:#06x} (light yellow)')
            mw_check(R, h, txt, secs, model.recnow[model.ids[0]], 'the opening member window', icg=icg)
            bar_check(R, h, model, secs, icg, 'the opening bar')
            blank_check(R, h, secs, 'the opening screen')
            R.say(f'  the depot: {len(model.kinds)} kinds {[(hex(k), model.depot[k]) for k in model.kinds]}')
            tokens = (a.script.split() if a.script else model.auto() if a.auto else model.auto4() if a.auto4 else ['S', 'W2', 'C'])
            R.say(f'  the script: {" ".join(tokens)}')
            ev = 'the opening'
            for tk in tokens:
                if tk == 'CHK':
                    h.run(4); f += 4
                    grid_check(R, h, model, state_sections(h.state_bytes()), f'after "{ev}"')
                    blank_check(R, h, state_sections(h.state_bytes()), f'after "{ev}"')
                    R.shot('chk')
                    continue
                if tk == 'MW':
                    h.run(4); f += 4
                    cid = model.cur()
                    mw_check(R, h, txt, state_sections(h.state_bytes()), h.read(CHARS + REC_SIZE * cid, REC_SIZE),
                             f'after "{ev}"', stats=None, icg=icg, skip_stats=model.items)
                    continue
                if tk == 'BEAT':
                    f += beat_check(R, h, txt, model, model.cur(), f'after "{ev}"')
                    continue
                if tk == 'REC':
                    h.run(4); f += 4
                    rec_check(R, h, model, f'after "{ev}"')
                    continue
                if tk == 'BAR':
                    h.run(4); f += 4
                    bar_check(R, h, model, state_sections(h.state_bytes()), icg, f'after "{ev}"')
                    continue
                if tk == 'MARK':
                    h.run(4); f += 4
                    f += mark_check(R, h, model, f'after "{ev}"')
                    continue
                if tk == 'SHOT':
                    h.run(4); f += 4
                    shots = getattr(R, '_bp_shots', 0) + 1; R._bp_shots = shots
                    R.shot(f'shot{shots}')
                    open(os.path.join(a.out, f'shot{shots}.state'), 'wb').write(h.state_bytes())
                    continue
                if re.fullmatch(r'F\d+', tk):
                    h.run(int(tk[1:])); f += int(tk[1:])
                    continue
                if tk in ('W1', 'W2'):
                    h.run(16); f += 16
                    n = windows_open(h)
                    q, mw = find_window(h, *Q_CENTRE), find_window(h, *MW_GEOM)
                    if tk == 'W2':
                        question_check(R, h, txt, state_sections(h.state_bytes()), fb, model, n, q, mw)
                        R.shot('prompt')
                    else:
                        bw = find_window(h, *BAR_GEOM)
                        R.check(n == 3 and mw and bw and not q, f'X003\'s open windows {n}: the grid, the member window '
                                f'and the bar')
                    continue
                ev = model.token(tk)
                R.say(f'  {tk}: {ev}')
                if tk not in SATURN: R.check(False, f'token {tk!r}: no such button'); continue
                h.buttons = {PAD[SATURN[tk]]}; h.run(2); h.buttons = set(); h.run(6); f += 8
                if model.left: break
            if not model.left: R.check(False, 'the script did not leave the screen')
        if 'up' in marks and 'left' not in marks and fb and model and model.left:
            sym = fb[1]
            sr = h.read(sym['_saved_regs'], 0x120)
            if regs == sr:
                marks['left'] = f
                R.say(f'frame {f}: SGL\'s register copy equal to the overlay\'s saved copy: left')
                sc = h.read(sym['_saved_cram'], 3 * 0x200)
                cram_now = vdp2(state_sections(h.state_bytes()))[1]
                R.check(cram_now[0x200:0x400] == sc[:0x200] and cram_now[0x400:0x600] == sc[0x200:0x400]
                        and cram_now[CRAM_PAL:CRAM_PAL + 0x200] == sc[0x400:], 'CRAM palettes 1, 2 (the faces) and 5 (the picture) put back')
                fl = h.read(FLAGS, 0x20)
                nib = [(fl[i >> 1] >> (4 if i & 1 else 0)) & 15 for i in range(60)]
                pk = h.read(PICKS, 44)
                if model.changed():
                    want = [((model.g if i in model.order else model.g | 8) if i in model.ids else nib_up[i]) for i in range(60)]
                    wr = model.written()[:H['BPREP_PICKS_MAX']]
                    wpk = struct.pack('>H', H['BPREP_PICKS_MAGIC']) + bytes([model.g, len(wr)]) + bytes(wr)
                    R.check(nib == want, f'the force written: {model.order} active (X002 export 22), the rest of force {model.g} in the reserve'
                            + ('' if nib == want else f'; differs at {[i for i in range(60) if nib[i] != want[i]]}'))
                    R.check(pk[:len(wpk)] == wpk, f'BPREP_PICKS: battle {model.battle:#x}, force {model.g}, the pick order {wr}'
                            + (f' (the guests {sorted(model.guests)} last)' if model.guests else '')
                            + ('' if pk[:len(wpk)] == wpk else f' (memory: {pk.hex()})'))
                else:
                    R.check(nib == nib_up, 'left as it opened: the force nibbles unchanged')
                    R.check(pk[:2] == b'\0\0', 'left as it opened: no pick list (BPREP_PICKS magic 0)')
                R.check(h.read(LUT_TABLE + COL_UP * 32, 64) == pre.get('lut') and cram_now[2 * COL_UP:2 * COL_UP + 4] == pre.get('cram19'),
                        f'X003\'s LUT rows 19, 20 (RAM) and CRAM 19, 20 put back ({pre.get("cram19", b"").hex()})')
                R.check(cram_now[0x600 + 2 * GREY0:0x600 + 2 * GREY0 + 64] == pre.get('grey'),
                        'CRAM palette 3 0x20-0x3F (BPS7\'s greys) put back')
                rec_check(R, h, model, 'as the screen left')
        on = [i for i in range(60) if h.read(CHARS + 0xB0 * i + 0x99, 1)[0]]
        if on and h.r16(gs + 0x18):
            deployed = f
            break
    if deployed is None:
        R.check(False, 'no deployment seen'); R.shot('no_deployment')
        open(os.path.join(a.out, 'end.state'), 'wb').write(h.state_bytes())
        return done(R, a, marks)
    marks['deploy'] = deployed
    bid = h.r16(R.gs() + 0x18)
    R.say(f'frame {deployed} (+{deployed - t0}): battle {bid:#04x} deployed: {R.names(on)}')
    if a.hold_start:
        R.check('code' not in marks, 'Start held: the screen skipped (the overlay never read)')
        # the game's own deployment (no screen): each deployed member's cell against the force table's usable slots, so
        # that cells the battle's own code gives (its hook 27, after x012_deploy_members) show as off their slot
        m0 = Model(h, ra, R.bank, 317 if image_banks(a.image) else 299)
        sl = [(x & 0xFF, y & 0xFF) for x, y in m0.table_slots()]
        cl = {i: (h.read(CHARS + 0xB0 * i + 0x7C, 1)[0], h.read(CHARS + 0xB0 * i + 0x7E, 1)[0]) for i in on}
        R.say(f'  the original\'s deployment: force {m0.g}, table slots {sl}; '
              + ', '.join(f'{i} {cl[i]} ' + (f'slot {sl.index(cl[i])}' if cl[i] in sl else 'OFF the table') for i in on))
    elif a.no_screen:
        R.check('up' not in marks and 'shown' not in marks and ('code' in marks) == a.lock_read,
                "round 54, no screen (the members who could be deployed not above the battle's slots): the screen never shown; "
                + ('the overlay read and left at once (the battle has a story lock: X002 reads it, bprep_main counts)' if a.lock_read
                   else 'the overlay never read') + f' (marks {sorted(marks)})')
    elif pre.get('skip'): R.check('code' in marks and 'up' not in marks, 'the story\'s skip (S2 61, BPS8 A): the overlay read, '
                                   'no screen shown, the battle deployed')
    elif a.bprep: R.check('up' in marks and 'left' in marks, 'the screen shown and left')
    if model:
        order = (model.written() if model.changed() else model.order0)
        fill = model.filled()
        if fill:                                           # (x012_deploy_members: the picks first, the rest in id order)
            order = (order + sorted(fill)) if model.changed() else sorted(order + fill)
            R.say(f'  BPS17: the battle\'s own start hook fits the party to {FILLS[(model.bank, model.battle)]}: {fill} '
                  f'added from the reserve after the screen (the model: highest effective level first)')
        cells = {i: (h.read(CHARS + 0xB0 * i + 0x7C, 1)[0], h.read(CHARS + 0xB0 * i + 0x7E, 1)[0]) for i in on}
        want, moved = deploy_expect(h, model, order)
        mine = [i for i in on if model.nib[i] & 7 == model.g or i in model.forced]
        f2 = set(model.table_slots(4)) if model.out else set()       # a second front (table 4: the benched members)
        front2 = [i for i in mine if (cells[i][0], cells[i][1]) in {(x & 0xFF, y & 0xFF) for x, y in f2}]
        mine = [i for i in mine if i not in front2]
        if f2:
            R.check(all(c in front2 for c in model.out if c in on), f'the second front (table 4, {len(f2)} usable slots): '
                    f'{front2}; kept out of the main team by the story {sorted(model.out)} there')
        R.check(sorted(mine) == sorted(want) and all(cells[i] == want[i] for i in want),
                f'the deployment: force {model.g}\'s {len(want)}: the order {order} over the table\'s usable force slots (BP22: the '
                f'pick order{"" if model.changed() else ", here the opening id order"}; no slot for a member without HP)'
                + (f', then the battle\'s own code: {moved}' if moved else '')
                + ('' if sorted(mine) == sorted(want) else f'; deployed {sorted(mine)}')
                + ('' if all(cells.get(i) == want[i] for i in want) else
                   f'; cells {[(i, cells.get(i), want[i]) for i in want if cells.get(i) != want[i]]}'))
    R.shot('deployed')
    open(os.path.join(a.out, 'deploy.state'), 'wb').write(h.state_bytes())
    # (step 3) the screen read ITEM_CG.DAT to 0x002E0000: X014's backdrop scratch, rewritten whole at the battle's start
    open(os.path.join(a.out, 'deploy_raml.bin'), 'wb').write(h.read(ITEM_CG_AT, 0x20000))
    import lockstep
    h.write(SEED, SEED_HELD.to_bytes(4, 'big'))
    states, prev = [], None
    first = logic(h)
    open(os.path.join(a.out, 'deploy_logic.bin'), 'wb').write(first)
    for k in range(a.after):
        h.buttons = lockstep.auto_buttons(h, k)
        if k % 30 == 0:
            for cid in range(60):
                r = CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        h.write(SEED, SEED_HELD.to_bytes(4, 'big'))
        m = logic(h)
        if m != prev:
            states.append([k, hashlib.sha1(m).hexdigest()])
            if len(states) <= 400: open(os.path.join(a.out, 'logic_%03d.bin' % (len(states) - 1)), 'wb').write(m)
            prev = m
    R.shot('after')
    R.say(f'{a.after} frames from the deployment: {len(states)} distinct logic states')
    json.dump({'deployed': on, 'battle': bid, 'deploy_logic': hashlib.sha1(first).hexdigest(), 'states': states, 'after': a.after},
              open(os.path.join(a.out, 'logic.json'), 'w'))
    return done(R, a, marks)


def check_screen(R, words, cram, vram, fb, bank, battle=0):
    reg = lambda o: words[o // 2]
    R.say('  VDP2: ' + ' '.join(f'{n} {reg(o):04X}' for n, o in (('TVMD', 0), ('RAMCTL', 0x0E), ('CYCB1L', 0x1C), ('BGON', 0x20),
                                                                   ('CHCTLA', 0x28), ('BMPNA', 0x2C), ('MPOFN', 0x3C), ('SCRCTL', 0x9A),
                                                                   ('WCTLA', 0xD0), ('PRINA', 0xF8), ('CLOFEN', 0x110), ('COAR', 0x114))))
    R.check(reg(0x20) & ~0x0202 == 0x0101 and reg(0x20) & 2 and reg(0x28) & 0x7F == 0x12 and reg(0x3C) & 7 == 3
            and reg(0x2C) & 7 == 5 and reg(0xF8) & 7 == 2 and not reg(0x0E) & 0xC0 and reg(0x1C) == 0x44FF
            and not reg(0x9A) & 0x3F and reg(0x114) == 0,
            'VDP2\'s registers: NBG0 a 512 x 256 bitmap of 256 colours at 0x60000 (bank B1) with palette 5, priority 2, no line '
            'scroll, B1 read by NBG0 and not RBG0, the colour offset 0; NBG1 (X003\'s window bodies) on beside it, nothing else')
    if not fb:
        R.say('  (no --bprep: the colours and bitmap not compared)'); return
    p = picture(fb[0], bank, battle)
    fn = fb[0][TABLE_OFS + 12] if fb[0][TABLE_OFS + 4:TABLE_OFS + 6] == bytes([0, 3]) else 0
    if fn > 1: R.say(f'  film background: battle {battle} of {fn} frames: frame {battle % fn} of its film list')
    if p is None:
        R.say(f'  the file has no picture for bank {bank}'); return
    pal, rows = p
    R.check(cram[CRAM_PAL:CRAM_PAL + 0x200] == pal, 'CRAM 0x25F00A00-0x25F00BFF = the picture\'s 256 colours')
    got = b''.join(vram[VRAM_B1 + y * 512:VRAM_B1 + y * 512 + 320] for y in range(240))
    R.check(got == rows, 'VDP2 bank B1: 240 rows of 320 = the picture\'s rows (512 bytes apart)')


def done(R, a, marks):
    json.dump(marks, open(os.path.join(a.out, 'marks.json'), 'w'))
    t0 = marks.get('load')
    if t0 is not None and 'deploy' in marks:
        line = f'marks (V-blanks from the load): ' + ', '.join(f'{k} +{v - t0}' for k, v in marks.items() if k != 'load')
        if 'up' in marks:
            line += (f'; to show {marks["up"] - t0 - (marks.get("code", t0) - t0)} after the code read '
                     f'({marks.get("shown", 0) - marks.get("code", 0)} the picture, {marks["up"] - marks.get("shown", 0)} the faces, '
                     f'the windows and the fade in)')
        R.say(line)
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
    R.h.close()
    return 1 if R.fails else 0


def compare(a):
    """the two runs' deployments and distinct logic states, each state as kept (logic_NNN.bin, the first 400) with
    MASK_IMAGE's bytes left out (the map's file id: the images number the port's files differently)"""
    if a.out: os.makedirs(a.out, exist_ok=True)
    ja, jb = (json.load(open(os.path.join(d, 'logic.json'))) for d in (a.a, a.b))
    ma, mb = (json.load(open(os.path.join(d, 'marks.json'))) for d in (a.a, a.b))
    out, bad = [], 0
    out.append(f'A {a.a}: battle {ja["battle"]:#x}, deployed {ja["deployed"]}, {len(ja["states"])} states; marks {ma}')
    out.append(f'B {a.b}: battle {jb["battle"]:#x}, deployed {jb["deployed"]}, {len(jb["states"])} states; marks {mb}')
    if ja['deployed'] != jb['deployed'] or ja['battle'] != jb['battle']: out.append('FAIL the deployments differ'); bad += 1
    else: out.append('PASS the same battle and the same members deployed')
    ra_, rb_ = (os.path.join(d, 'deploy_raml.bin') for d in (a.a, a.b))
    if os.path.isfile(ra_) and os.path.isfile(rb_):
        x, y = open(ra_, 'rb').read(), open(rb_, 'rb').read()
        if x == y: out.append(f'PASS work RAM-L {ITEM_CG_AT:08X}-{ITEM_CG_AT + 0x1FFFF:08X} (X014\'s backdrop scratch, where the screen '
                              f'reads ITEM_CG.DAT) is the same at the deployment: the backdrop rewrote it whole')
        else: out.append(f'FAIL work RAM-L {ITEM_CG_AT:08X}+ differs at the deployment: {sum(p != q for p, q in zip(x, y))} bytes'); bad += 1
    la, lb = (open(os.path.join(d, 'deploy_logic.bin'), 'rb').read() for d in (a.a, a.b))
    raw = [where(i) for i in range(len(la)) if la[i] != lb[i]]
    la, lb = masked(la, MASK_IMAGE), masked(lb, MASK_IMAGE)
    diff = [i for i in range(len(la)) if la[i] != lb[i]]
    if diff:
        out.append(f'FAIL the logic memory at the deployment differs: {len(diff)} bytes: ' + ', '.join(where(i) for i in diff[:12])); bad += 1
    else:
        out.append('PASS the logic memory at the deployment is the same (records, game state but the play time, flags)'
                   + (f'; the map\'s file id (game state +0x1A) apart: {", ".join(raw)} (the image\'s numbering)' if raw else ''))

    def seq(d, j):
        """[(frame, hash, bytes)] with MASK_IMAGE applied, consecutive equal states merged"""
        s = []
        for k, (f, h) in enumerate(j['states']):
            p = os.path.join(d, 'logic_%03d.bin' % k)
            m = masked(open(p, 'rb').read(), MASK_IMAGE) if os.path.isfile(p) else None
            hh = hashlib.sha1(m).hexdigest() if m is not None else h
            if not s or s[-1][1] != hh: s.append((f, hh, m))
        return s
    sa, sb = seq(a.a, ja), seq(a.b, jb)
    # lockstep.py's rule for timing: the runs pass the same states in the same order; a state only one run shows at a
    # frame's end, for at most LAG frames between two states both show (a write the other run made within one frame), is
    # timing. Anything else (a state the other never passes that lasts, the order changed) is a difference
    LAG = 2
    ha, hb = {x[1] for x in sa}, {x[1] for x in sb}
    i = j = 0
    extra, part, lag = [], None, []
    # (13 Dec 2026, review) a run's last state lasts to its end (the record's 'after'; a record from before has none: 0 as before)
    ea, eb = ja.get('after'), jb.get('after')
    while i < len(sa) and j < len(sb):
        if sa[i][1] == sb[j][1]: lag.append(sb[j][0] - sa[i][0]); i += 1; j += 1; continue
        if sa[i][1] not in hb:
            dur = (sa[i + 1][0] if i + 1 < len(sa) else (ea if ea is not None else sa[i][0])) - sa[i][0]
            if dur > LAG: part = ('A', i); break
            extra.append(('A', sa[i][0], dur, sa[i][2])); i += 1; continue
        if sb[j][1] not in ha:
            dur = (sb[j + 1][0] if j + 1 < len(sb) else (eb if eb is not None else sb[j][0])) - sb[j][0]
            if dur > LAG: part = ('B', j); break
            extra.append(('B', sb[j][0], dur, sb[j][2])); j += 1; continue
        part = ('order', i); break
    n = min(i, j)
    if part is None:
        out.append(f'PASS the logic states from the deployment agree: {len(sa)} / {len(sb)} distinct states, the same ones in the '
                   f'same order to frame {sa[min(i, len(sa)) - 1][0]} / {sb[min(j, len(sb)) - 1][0]} after the deployment'
                   + (f' ({len(sa) - i} / {len(sb) - j} more after, cut off)' if i < len(sa) or j < len(sb) else '')
                   + (f'; {len(extra)} state(s) one run showed at a frame\'s end for at most {LAG} frames (timing: '
                      + '; '.join(f'{r} frame {f}' for r, f, _, _ in extra[:6]) + ')' if extra else ''))
        if lag: out.append(f'  frame offsets B - A of the common states: min {min(lag)}, max {max(lag)}')
    else:
        r, k = part
        s = sa if r != 'B' else sb
        out.append(f'FAIL the logic states part: {r} state {k} at frame {s[k][0]} after the deployment'
                   + (' (the order differs)' if r == 'order' else ' (a state the other run never passes, lasting)'))
        if sa[min(i, len(sa) - 1)][2] and sb[min(j, len(sb) - 1)][2]:
            la, lb = sa[min(i, len(sa) - 1)][2], sb[min(j, len(sb) - 1)][2]
            out.append('  differing bytes: ' + ', '.join(where(x) for x in range(len(la)) if la[x] != lb[x])[:400])
        bad += 1
    print('\n'.join(out))
    open(os.path.join(a.out or a.b, 'compare.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    return 1 if bad else 0


def where(i):
    p = 0
    for la, ln in LOGIC:
        if i < p + ln: return f'{la + i - p:08X}'
        p += ln
    return str(i)


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('image'); r.add_argument('out')
    r.add_argument('--bram', required=True); r.add_argument('--file', required=True)
    r.add_argument('--old-boot', action='store_true', help='the old boot (Campaign select, no one-room menu)')
    r.add_argument('--bprep'); r.add_argument('--hold-start', action='store_true')
    r.add_argument('--fresh-battle', action='store_true')
    r.add_argument('--no-screen', action='store_true', help='round 54: the screen is not to open (the rule); with --bprep, the overlay never read')
    r.add_argument('--lock-read', action='store_true', help='with --no-screen: the battle has a story lock, so the overlay is read and returns')
    r.add_argument('--script', help='the tokens played at the screen (the module docstring)')
    r.add_argument('--auto', action='store_true', help='a script made from the force (one page)')
    r.add_argument('--auto4', action='store_true', help='step 4\'s script made from the force and the depot')
    r.add_argument('--all-in-force', action='store_true', help='SYNTHETIC: every character in the force (its reserve)')
    r.add_argument('--swap-buttons', action='store_true', help='SYNTHETIC: the game\'s button settings changed (BPS4)')
    r.add_argument("--after", type=int, default=3000); r.add_argument("--frames", type=int, default=20000)
    r.add_argument('--cart', default='none', choices=('none', '4mb'))
    c = sub.add_parser('compare')
    c.add_argument('a'); c.add_argument('b'); c.add_argument('--out')
    a = ap.parse_args()
    if a.cmd == 'run':
        os.makedirs(a.out, exist_ok=True)
        return run(a)
    return compare(a)


if __name__ == '__main__':
    sys.exit(main())
