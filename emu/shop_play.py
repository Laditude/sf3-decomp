"""Extended shop lists in real play (14 Dec 2026; the owner: "I need to be able to allocate larger custom inventories"), on an all-in-one
Definitive in Beetle: one of the owner's real saves continued (emu/blacksmith_play.py's boot), a town asked for from the field (SYNTHETIC: a scene
request, as blacksmith_play --scene), each shopkeeper talked to (emu/npc_visit.py's targets) and the shop played; every result read from RAM.

    python -I emu/shop_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--scene ROW[:ENTRY]] [--shops ID,ID] [--buy ID]
                               [--workbook WB.xlsx --tag S3] [--room STATE] [--frames N]

For each shop ID (0-19 a weapon shop, 100-120 an item shop) found behind the room's talk targets (its menu up: X023's record 0x0607E3C0 holds
the labels 0x4A-0x4D and SHOP 0x0607E4D8 the id):
  list     Buy opened: the list X023 reads (LIST_P 0x0607F280) is the one its pointer table names for the shop's row, word for word, and with
           --workbook the workbook's list for that shop (tools/data/shop_inventory.py read_workbook); X023's bytes in RAM from its lists' place
           to its file's end (0x0607CED8 to the end) = the image's X023.BIN's (so the lists after its variables arrived with the file)
  rows     every row, down from row 0 to the last: the row's icons and price tags in VDP1 VRAM (each ICON7 / PRICE7 record's texture, 0x0607EFB0
           / 0x0607E510, its layout word +8) = the items' icons (ITEM_CG through X021's table, 1ST's LZSS run in sh2emu) and the tags with the
           items' prices (x023_price_digits' rule: TAG_IMG, DIGITS_IMG); the arrows (ARROW_UP 0x0607D954, ARROW_DN 0x0607D958): no up arrow on
           row 0, no down arrow on the last row, both between; a screenshot of each row
  cursor   from the first item, right n-1 times: the last item (its row's icons, the cursor's column: X003's cursor record +8 = 44 x column);
           right once more: the first item (row 0, column 0); left once: the last again
  buy      (--buy ID) the last item bought, by the member list's first member: the gold down by the item's price, the item in a bag slot of
           that member that held none before
  sell     Sell: the bought item sold back by that member (the slot picker on it): the gold up by the sale price, the slot empty again
  deals    Deals: X023's deals list up (LIST_P = DEALS 0x0607EAD0) or, with none (DEALS empty), the 'no deals' line and no list
  leave    leaving the shop: the field loop idles again; the rare-item offer forced (SYNTHETIC: the leave retried from one state with other
           waits before it, at most 32 tries, until the offer's question shows): the item offered is the town's first rare item (HAGGLE_LISTS
           0x0607D7F8, town 7 for 14 and 10 for 15) whose flag was clear and that this shop sells, and its flag is set; refused, it goes
           to the deals
  room     X013's first 32 KB at 0x06080000 (resident in the field) the same before the shop opened and after it closed, and its first 4 KB the
           image's X013.BIN's; X023's bytes after its variables (0x0607F300 to the file's end) as the file has them at the buy screen and at the
           end of the shop
--room STATE: start from an earlier run's room.state (the same image) instead of the boot and the scene request (for emu/range_watch.py: the
watch then covers the room and the shop only). Writes OUT/report.txt and screenshots; exit 1 when a check fails."""
import os, sys, struct, argparse, json
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'data'))
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
import blacksmith_play as BP                                # noqa: E402
import npc_visit as NV                                     # noqa: E402

X023, X013 = 0x06078000, 0x06080000
TABLE_LIT, LISTS_AT, TABLES_END, VARS_END = 0x0607AF70, 0x0607CED8, 0x0607D834, 0x0607F300   # (the lists, the 3 tables; after the variables)
DIGITS_IMG, TAG_IMG = 0x0607CE7C, 0x0607CEC0
MENU, SHOP, MODE, KEEPER = 0x0607E3C0, 0x0607E4D8, 0x0607F1CC, 0x0607E4D4
LIST_CURSOR, ARROW_UP, ARROW_DN, WIN_LIST, WIN_D940 = 0x0607D94C, 0x0607D954, 0x0607D958, 0x0607D934, 0x0607D940
LIST_P, DEALS, MEMBERS, MEMBER_N = 0x0607F280, 0x0607EAD0, 0x0607F200, 0x0607F27A
HAGGLE = 0x0607D7F8
a_states = True
BANK_FILES = dict(S3=('X023.BIN', 'X013.BIN'), S1=('S1/_S1X023.BIN', 'S1/_S1X013.BIN'), S2=('S2/_S2X023.BIN', 'S2/X013.BIN'))  # (the image's)
ICON7 = lambda k: 0x0607EFB0 + 28 * k
PRICE7 = lambda k: 0x0607E510 + 28 * k
LAST_DIR = 0x0606D90C                                       # X021's icon menu: the direction last chosen (0 up .. 3 down)
ITEMS = 0x0602D54C                                          # X002's item rows (24 bytes; +0 the price, +2 the kind)
BANK_ITEM_FIRST, BANK_ITEM_N = 300, 18                      # (banks.h) ids 0x12C-0x13D, S1's and S2's own items: their rows sit apart
BANK_ITEM_ROWS = 0x0602D38C - BANK_ITEM_N * 24               # (x002_item_row 0x0602BC48: BANK_ITEM_ROWS, X002's relinked code's end)


def item_row(item):
    """the address of ITEM's 24-byte row as x002_item_row finds it (14 Dec 2026: S2's own maps 0x138-0x13D read past S3's table"""
    i = item & 0x1FF
    return BANK_ITEM_ROWS + 24 * (i - BANK_ITEM_FIRST) if BANK_ITEM_FIRST <= i < BANK_ITEM_FIRST + BANK_ITEM_N else ITEMS + 24 * i
FLAGS = 0x06030FA0
LZSS = 0x06012FF8                                           # 1ST's word-LZSS (tools/port/wlzss.py)


def s16(v): return v - 0x10000 if v & 0x8000 else v


def image_file(cue, name):
    import x5lib
    from iso import Iso
    iso = Iso(x5lib.track1(cue))
    e = next(e for e in iso.walk() if e['name'] == name)
    return iso.read(e['lba'], e['size'])


class Shop(BP.BS):
    def price(self, item): return self.h.r16(item_row(item))      # (the bank rows too: item_row)

    def __init__(self, a):
        super().__init__(a)
        n23, n13 = BANK_FILES[a.tag]
        self.x23 = image_file(a.cue, n23)
        self.x13 = image_file(a.cue, n13)
        self.say(f'the image\'s {n23}: {len(self.x23):,} bytes (to 0x{X023 + len(self.x23):08X}); {n13} {len(self.x13):,} bytes')
        self.want = {}
        if a.workbook:
            import shop_inventory as SI
            lists, probs = SI.read_workbook(a.workbook, (a.tag,))
            if probs: sys.exit('the workbook: ' + '; '.join(probs))
            self.want = lists.get(a.tag, {})
            self.say(f'the workbook {os.path.basename(a.workbook)}: {len(self.want)} {a.tag} lists')

    # ---- memory -------------------------------------------------------------------------------------------------------
    def r32(self, a): return self.h.r32(a)
    def menu_words(self): return [self.r32(MENU + 0xF4 + 4 * k) for k in range(4)]
    def menu_up(self, shop=None):
        w = self.menu_words()                               # (S3: 0x4A-0x4D; any bank: four labels in a row)
        return 0 < w[0] < 0x10000 and w == [w[0] + k for k in range(4)] and (shop is None or self.r32(SHOP) == shop)
    def picker_up(self): return self.r32(LIST_CURSOR) != 0
    def row_of(self, shop): return shop % 100 + (20 if shop > 99 else 0)

    def list_words(self, p):
        out = []
        while self.r32(p) and len(out) < 400:
            out.append(self.r32(p)); p += 4
        return out

    def table_list(self, shop):
        t = self.r32(TABLE_LIT)
        p = self.r32(t + 4 * self.row_of(shop))
        return p, self.list_words(p) if p else []

    def bag(self, uid): return self.items(uid)
    def members(self): return [s16(self.h.r16(MEMBERS + 2 * k)) for k in range(self.h.r16(MEMBER_N))]   # (X023's, not X027's)
    def member_list_up(self): return self.r32(WIN_LIST) != 0
    def slot_pick_up(self): return self.r32(WIN_D940) != 0

    def flag(self, f): return self.h.read(FLAGS + (f >> 3), 1)[0] >> (f & 7) & 1

    def file_region_ok(self, lo, tag, hi=None):
        """X023's RAM from LO to HI (its file's end) = the image's file"""
        n = min(hi or 1 << 32, X023 + len(self.x23)) - lo
        if n <= 0: return True
        ram = self.h.read(lo, n)
        bad = [k for k in range(n) if ram[k] != self.x23[lo - X023 + k]]
        self.check(not bad, f'{tag}: X023 in RAM 0x{lo:08X}-0x{lo + n:08X} ({n:,} bytes) = the image\'s file'
                   + (f' ({len(bad)} differ, the first at 0x{lo + bad[0]:08X})' if bad else ''))
        return not bad

    # ---- driving ------------------------------------------------------------------------------------------------------
    opens = {}                                              # {(kind, id): the shop a talk target opened}

    def leave_quietly(self, frames=3000):
        """out of a shop not under test: cancel, a rare-item offer refused, until the field idles"""
        h = self.h
        for f in range(frames):
            if NV.is_idle(h) and not self.question_up() and f > 30: return True
            if self.question_up() or self.menu_up(): self.tap(self.back, 8); continue
            st = NV.text_state(h)
            if st == 'wait': self.tap(self.talk, 4)
            elif st == 'typing': self.run(1, (self.talk,))
            else: self.run(1)
        return False

    def find_shop(self, shop):
        """talk to each target of the room until shop SHOP's menu is up: True"""
        h = self.h
        self.buttons_known()
        tried = {k for k, v in self.opens.items() if v != shop}
        for rnd in range(2):
            for t in sorted(NV.targets(h), key=lambda t: self.opens.get((t['kind'], t['id'])) != shop):
                key = (t['kind'], t['id'])
                if key in tried: continue
                h.write(MENU + 0xF4, bytes(16)); h.write(SHOP, bytes(4))
                if not NV.place(h, t): continue
                self.run(2); self.tap(self.talk, 5)
                got = None
                for f in range(1200):
                    if self.menu_up():
                        got = self.r32(SHOP)
                        break
                    st = NV.text_state(h)
                    if st == 'typing': self.run(1, (self.talk,))
                    elif st == 'wait': self.tap(self.talk, 5)
                    elif NV.is_idle(h) and f > 60: break
                    else: self.run(1)
                if got is not None:
                    self.run(60)
                    self.opens[key] = got
                    if got == shop:
                        self.say(f'shop {shop}: its menu, from {NV.name(t)} (talk row {t["row"]:08X}, action {t["action"]:08X})')
                        return True
                    tried.add(key)
                    self.say(f'  ({NV.name(t)} opens shop {got}: left)')
                    self.leave_quietly()
                    self.settle(600)
                else:
                    tried.add(key)
                    self.settle(600)
        return False

    def to_menu(self, tag):
        return self.pump(lambda: self.menu_up() and not self.picker_up(), 1800, f'{tag}: the menu', wait_tap=True)

    def pick_icon(self, d):
        """the shop menu's icon in direction D (0 up Buy, 1 left Sell, 2 right Repair, 3 down Deals) chosen"""
        self.run(20)
        self.tap(('UP', 'LEFT', 'RIGHT', 'DOWN')[d], 12)
        got = self.r32(LAST_DIR)
        self.tap(self.talk, 6)
        return got

    # ---- the VDP1 textures (sh2emu on a state) ---------------------------------------------------------------------------
    def emu_copy(self):
        from beetle import load
        f = os.path.join(os.environ.get('TMP', '.'), f'shp_vram_{os.getpid()}.state')
        open(f, 'wb').write(self.h.state_bytes())
        c = load(f); c = c[0] if isinstance(c, tuple) else c
        os.remove(f)
        for adr in (0x060111C0, 0x060142E8, 0x06014354, 0x060146C4): c.stubs[adr] = lambda cpu: cpu.r.__setitem__(0, 0)
        return c

    def textures(self, words):
        """[(icon ok, tag ok)] of the row's records against WORDS' icons and price tags"""
        c = self.emu_copy()
        r32 = lambda x: struct.unpack('>I', bytes(c.read_bytes(x, 4)))[0]
        icons = r32(0x0606803C)
        c.call(LZSS, TAG_IMG, 0x060F0000); tag0 = bytes(c.read_bytes(0x060F0000, 256))
        c.call(LZSS, DIGITS_IMG, 0x060F0400); digits = bytes(c.read_bytes(0x060F0400, 640))
        out = []
        for k, w in enumerate(words):
            c.call(LZSS, r32(icons + 4 * (w & 0x1FF)) + 0x002D0000, 0x060F1000)
            icon = bytes(c.read_bytes(0x060F1000, 576))
            price = struct.unpack('>H', bytes(c.read_bytes(item_row(w), 2)))[0]
            tag = bytearray(tag0)
            v, d = min(price, 999999), []
            for _ in range(5): d.insert(0, v % 10); v //= 10
            seen = False
            for j in range(5):
                if d[j]: seen = True
                if not seen and not d[j]: continue
                src = d[j] << 6
                for r in range(5):
                    for col in range(8):
                        b = digits[src + r * 8 + col]
                        if b: tag[2 + (r + 2) * 32 + j * 6 + col] = b
            ia, ta = r32(ICON7(k) + 8) & 0x7FFFF, r32(PRICE7(k) + 8) & 0x7FFFF     # (the layout: 0x25C00000 + the byte offset)
            vi = bytes(c.read_bytes(0x05C00000 + ia, 576))
            vt = bytes(c.read_bytes(0x05C00000 + ta, 256))
            if vi != icon or vt != bytes(tag):
                vram = bytes(c.read_bytes(0x05C00000, 0x80000))
                self.say(f'  (item {w:03X}: records +8 {r32(ICON7(k) + 8):08X} / {r32(PRICE7(k) + 8):08X}; the icon found in VRAM at '
                         f'{vram.find(icon):#x}, the tag at {vram.find(bytes(tag)):#x})')
            out.append((vi == icon, vt == bytes(tag), price))
        return out

    def cursor_col(self):
        c = self.r32(LIST_CURSOR)
        return s16(self.h.r16(c + 8)) // 44 if c else None

    # ---- the cases ------------------------------------------------------------------------------------------------------
    def case_list(self, shop):
        h = self.h
        if not self.to_menu('list'): return self.check(False, f'shop {shop}: no menu')
        if self.pick_icon(0) != 0: self.say('  (the menu cursor did not report Buy: LAST_DIR %d)' % self.r32(LAST_DIR))
        if not self.pump(self.picker_up, 1800, 'the buy list', wait_tap=True): return self.check(False, f'shop {shop}: Buy opened no list')
        self.run(30)
        p, words = self.table_list(shop)
        lp = self.r32(LIST_P)
        got = self.list_words(lp)
        where = 'the disc\'s place' if p < 0x0607D718 else ('after X023\'s variables' if p >= VARS_END else '?')
        self.check(lp == p and got == words, f'shop {shop} (row {self.row_of(shop)}): LIST_P 0x{lp:08X} = the table\'s list 0x{p:08X} ({where}), '
                   f'{len(got)} items: {" ".join("%03X" % w for w in got)}')
        if self.want:
            w = self.want.get(self.row_of(shop))
            if w is not None:
                self.check(got == w, f'shop {shop}: the list = the workbook\'s ({len(w)} items)')
        self.file_region_ok(LISTS_AT, f'shop {shop} buy screen', TABLES_END)
        self.file_region_ok(VARS_END, f'shop {shop} buy screen')
        if a_states: open(os.path.join(self.a.out, f's{shop}_buy.state'), 'wb').write(self.h.state_bytes())
        n = len(got)
        last = (n - 1) // 7
        self.shot(f's{shop}_row0')
        # every row: down from row 0
        for r in range(last + 1):
            if r:
                self.tap('DOWN', 16); self.run(10)
            row = got[7 * r:7 * r + 7]
            tx = self.textures(row)
            up, dn = self.r32(ARROW_UP) != 0, self.r32(ARROW_DN) != 0
            self.check(all(i for i, _, _ in tx) and all(t for _, t, _ in tx),
                       f'shop {shop} row {r}/{last}: {len(row)} icons and price tags in VRAM = the items\' ' +
                       ' '.join(f'{w:03X}:{pr}{"" if i and t else "!"}' for w, (i, t, pr) in zip(row, tx)))
            self.check(up == (r > 0) and dn == (r < last), f'shop {shop} row {r}: arrows up {up}, down {dn}')
            self.shot(f's{shop}_row{r}')
        # back to row 0 (up), the cursor to column 0
        for r in range(last): self.tap('UP', 16)
        self.run(10)
        col = self.cursor_col()
        for _ in range(col or 0): self.tap('LEFT', 10)
        self.run(10)
        self.check(self.cursor_col() == 0 and self.r32(ARROW_UP) == 0, f'shop {shop}: back at row 0, column {self.cursor_col()}')
        # right n-1 times: the last item
        for k in range(n - 1): self.tap('RIGHT', 10 if (k + 1) % 7 else 24)
        self.run(12)
        lc = (n - 1) % 7
        tx = self.textures(got[7 * last:])
        self.check(self.cursor_col() == lc and self.r32(ARROW_DN) == 0 and all(i for i, _, _ in tx),
                   f'shop {shop}: right {n - 1} times from the first item: the last row ({last}, its icons shown) column {self.cursor_col()} (the last item, {got[-1]:03X})')
        self.shot(f's{shop}_last')
        self.tap('RIGHT', 18); self.run(10)
        tx = self.textures(got[:7])
        self.check(self.cursor_col() == 0 and self.r32(ARROW_UP) == 0 and all(i for i, _, _ in tx),
                   f'shop {shop}: right once more: row 0 column {self.cursor_col()} (the first item, {got[0]:03X}), no up arrow')
        self.shot(f's{shop}_wrap_first')
        self.tap('LEFT', 18); self.run(10)
        tx = self.textures(got[7 * last:])
        self.check(self.cursor_col() == lc and self.r32(ARROW_DN) == 0 and all(i for i, _, _ in tx),
                   f'shop {shop}: left once: the last item again (row {last}, column {self.cursor_col()})')
        self.shot(f's{shop}_wrap_last')
        return got

    def out_to_menu(self, tag, frames=2400):
        """questions answered No, lists closed (cancel), lines tapped through only while no list is up (a confirm on the buy list buys:
        S2's X1DUIN2 run bought a second item that way), until the shop's menu is up again"""
        h = self.h
        for f in range(frames):
            lists = self.picker_up() or h.r32(WIN_LIST) != 0 or h.r32(WIN_D940) != 0
            st = NV.text_state(h)
            if self.menu_up() and not lists and st not in ('typing', 'wait'):
                self.run(20); return True
            if self.question_up(): self.tap(self.back, 8); continue
            if lists:
                if st == 'typing': self.run(1)
                else: self.tap(self.back, 10)
            elif st == 'wait': self.tap(self.talk, 4)
            elif st == 'typing': self.run(1, (self.talk,))
            elif f % 120 == 119: self.tap(self.back, 8)
            else: self.run(1)
        self.say(f'  (timeout: {tag})')
        return False

    def case_buy(self, shop, got):
        """the picker on the last item: bought by the first listed member with a free bag slot (a question before paying
        answered Yes, one after it, put it on now, No)"""
        h = self.h
        item = got[-1]
        g0 = self.gold()
        price = self.price(item)
        if g0 < price:
            self.set_gold(price + 1000); g0 = self.gold(); self.say(f'SYNTHETIC: gold set to {g0} (the item costs {price})')
        self.tap(self.talk, 6)
        if not self.pump(lambda: h.r32(WIN_LIST) != 0, 1500, 'the member list', wait_tap=True):
            return self.check(False, f'shop {shop}: buying {item:03X}: no member list'), None, None
        self.run(30)
        ms = self.members()
        free = [m for m in ms if any(not (x & 0x1FF) for x in self.items(m)[2:])]     # (a free bag slot: slots 2-5; 0-1 what is worn)
        if not free: return self.check(False, f'shop {shop}: buying: no member with a free slot ({ms})'), None, None
        who = free[0]
        before = self.items(who)
        self.pick_member(who)
        self.pump(lambda: self.gold() != g0, 1800, 'the payment', yes=True)
        self.run(20)
        after = self.items(who)
        slots = [k for k in range(6) if (after[k] & 0x1FF) == item and (before[k] & 0x1FF) != item]
        self.check(g0 - self.gold() == price, f'shop {shop}: the last item {item:03X} bought: gold {g0} -> {self.gold()} (taken {g0 - self.gold()}, its price {price})')
        self.check(bool(slots), f'shop {shop}: {item:03X} in member {who}\'s slot {slots} (before {[hex(x) for x in before]}, after {[hex(x) for x in after]})')
        self.shot(f's{shop}_bought')
        self.out_to_menu('after buying')
        return who, (slots[0] if slots else None), item

    def case_sell(self, shop, who, slot, item):
        h = self.h
        g0 = self.gold()
        if self.pick_icon(1) != 1: self.say('  (the menu cursor did not report Sell: LAST_DIR %d)' % self.r32(LAST_DIR))
        if not self.pump(lambda: h.r32(WIN_LIST) != 0, 1500, 'the member list', wait_tap=True): return self.check(False, f'shop {shop}: Sell: no member list')
        self.run(30)
        if not self.pick_member(who): return self.check(False, f'shop {shop}: Sell: member {who} not listed')
        if not self.pump(lambda: h.r32(WIN_D940) != 0, 1500, 'the slot picker', wait_tap=True): return self.check(False, f'shop {shop}: Sell: no slot picker')
        self.run(30)
        self.pick_slot(who, slot)
        self.pump(lambda: self.gold() != g0, 1800, 'the sale', yes=True)
        self.run(20)
        paid = self.gold() - g0
        self.check(paid == self.price(item) * 3 // 4 and (self.items(who)[slot] & 0x1FF) != item,
                   f'shop {shop}: {item:03X} sold back by member {who}: gold {g0} -> {self.gold()} (+{paid}, 3/4 of {self.price(item)}), slot {slot} now {self.items(who)[slot]:#x}')
        self.shot(f's{shop}_sold')
        self.out_to_menu('after selling')

    def case_deals(self, shop):
        h = self.h
        self.run(20)
        if self.pick_icon(3) != 3: self.say('  (the menu cursor did not report Deals: LAST_DIR %d)' % self.r32(LAST_DIR))
        up = self.pump(self.picker_up, 600, 'the deals list', wait_tap=True)
        if up:
            self.run(30)
            got = self.list_words(DEALS)
            self.check(self.r32(LIST_P) == DEALS and got, f'shop {shop}: Deals: the deals list (LIST_P 0x{self.r32(LIST_P):08X}): {" ".join("%03X" % w for w in got)}')
            self.shot(f's{shop}_deals')
        else:
            self.check(not self.list_words(DEALS), f'shop {shop}: Deals: none for this shop yet (x023_deals_list empty: the "no deals" line, +22, no list)')
            self.shot(f's{shop}_no_deals')
        self.out_to_menu('after the deals')

    def rare_expected(self, shop):
        h = self.h
        town = shop % 100
        town = {14: 7, 15: 10}.get(town, town)
        p = self.r32(HAGGLE + 4 * town)
        mode = self.r32(MODE)
        for k in range(40):
            item, fl = self.r32(p + 8 * k), self.r32(p + 8 * k + 4)
            if not item or not fl: return None, town, p
            if self.flag(fl): continue
            slot = h.read(item_row(item) + 2, 1)[0]
            weapon = 10 <= slot < 100                      # (x002_equip_slot 0: a weapon; the kind byte, 10-99 the weapons)
            if (not weapon) if mode else weapon: return (item, fl), town, p
        return None, town, p

    def case_leave(self, shop):
        h = self.h
        exp, town, p = self.rare_expected(shop)
        self.say(f'shop {shop}: the town\'s rare items (list {town} at 0x{p:08X}): the next for this shop {"%03X flag %#x" % exp if exp else "none"}')
        base = h.state_bytes()
        offered = None
        for k in range(32 if exp else 1):
            h.load_state(base)
            self.run(1 + 3 * k)
            self.tap(self.back, 6)
            for f in range(900):
                if self.question_up(): offered = k; break
                if NV.is_idle(h) and f > 120: break
                st = NV.text_state(h)
                if st == 'wait': self.tap(self.talk, 4)
                elif st == 'typing': self.run(1, (self.talk,))
                else: self.run(1)
            if offered is not None: break
        if exp and offered is not None:
            self.shot(f's{shop}_offer')
            self.check(self.flag(exp[1]) == 1, f'shop {shop}: leaving (wait {1 + 3 * offered} frames, try {offered + 1}): the rare item offered, '
                       f'{exp[0]:03X} (flag {exp[1]:#x} now set)')
            self.tap(self.back, 10)                         # (refused: into the deals)
        elif exp:
            self.check(False, f'shop {shop}: no rare-item offer in 32 leaves')
        else:
            self.say(f'shop {shop}: no rare item left for this shop: the offer can not come')
        # (14 Dec 2026) the offer's question may still be up when the refusal comes too soon (s12_on, S2 shop 103): refused again
        ok = self.leave_quietly(2400) or None
        self.check(ok is not None, f'shop {shop}: left: the field loop idles again')
        self.shot(f's{shop}_left')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--scene', help='the scene row asked for (default 66:0 after the boot, none with --room; S3: 66 X1BEERIN Weapons 6 / Items 106, '
                    '91 X1HOWIN Weapons 10 / Items 110; S1 67 X1BAL_9 2 / 102; S2 71 X12BAL_9 2 / 102, 79 X1DUIN2 3 / 103)')
    ap.add_argument('--shops', default='6,106'); ap.add_argument('--buy', default='')
    ap.add_argument('--workbook'); ap.add_argument('--tag', default='S3', choices=('S1', 'S2', 'S3'), help='the bank the shops are in')
    ap.add_argument('--room', help='an earlier run\'s room.state (the same image) instead of the boot')
    ap.add_argument('--gold', type=int, default=0)
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    a = ap.parse_args()
    a.cue = os.path.abspath(a.image)
    R = Shop(a)
    h = R.h

    def done():
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
        h.close()
        print(f'{R.fails} failed')
        return 1 if R.fails else 0
    if a.room:
        h.load_state(open(a.room, 'rb').read()); R.run(10)
        R.buttons_known()
        R.say(f'from {a.room}')
        if a.scene:
            R.settle()
            row, _, entry = a.scene.partition(':')
            at = R.request(int(row, 0), int(entry or '0', 0))
            R.say(f'SYNTHETIC: scene row {row} asked for from the field (now {at})')
            R.settle(); R.shot('room')
            open(os.path.join(a.out, 'room.state'), 'wb').write(h.state_bytes())
    else:
        a.scene = a.scene or '66:0'
        if not R.boot(None): R.fails += 1; return done()
        R.settle(); R.shot('loaded')
        row, _, entry = a.scene.partition(':')
        at = R.request(int(row, 0), int(entry or '0', 0))
        R.say(f'SYNTHETIC: scene row {row} asked for from the field (now {at})')
        R.settle(); R.shot('room')
        if a.gold: R.set_gold(a.gold); R.say(f'SYNTHETIC: gold set to {a.gold}')
        open(os.path.join(a.out, 'room.state'), 'wb').write(h.state_bytes())
    x13a = h.read(X013, 0x8000)
    R.check(x13a[:0x1000] == R.x13[:0x1000], f'room: X013 resident at 0x06080000 (its first 4 KB = the image\'s {BANK_FILES[a.tag][1]}\'s)')
    room = h.state_bytes()
    for shop in [int(x) for x in a.shops.split(',') if x]:
        h.load_state(room); R.run(10)
        R.say(f'--- shop {shop}')
        if not R.find_shop(shop):
            R.check(False, f'shop {shop}: no talk target of the room opened it'); R.shot(f's{shop}_none'); continue
        R.shot(f's{shop}_menu')
        got = R.case_list(shop)
        if not got: continue
        if str(shop) in a.buy.split(','):
            who, slot, item = R.case_buy(shop, got)
            if slot is not None: R.case_sell(shop, who, slot, item)
        else:
            R.out_to_menu('the list closed')
        R.case_deals(shop)
        R.file_region_ok(VARS_END, f'shop {shop} before leaving')
        R.case_leave(shop)
        x13b = h.read(X013, 0x8000)
        R.check(x13b == x13a, f'shop {shop}: X013\'s first 32 KB at 0x06080000 the same after the shop' +
                ('' if x13b == x13a else f' ({sum(1 for i in range(0x8000) if x13a[i] != x13b[i])} bytes differ)'))
    return done()


if __name__ == '__main__':
    sys.exit(main())
