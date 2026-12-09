"""The Campaign select (decomp/s3/campsel.c, OPT_CAMPAIGN_SELECT) for the emulator harnesses (23 Nov 2026, the all-in-one
Definitive): while the list is up, the harness's own buttons are held back and the cursor is moved to an entry and chosen.

    nav = CampselNav(downs)          downs: DOWN presses from the first open bank entry (Scenario 1 on the Definitive:
                                     0 Scenario 1, 1 Scenario 2, 2 Scenario 3)
    h.buttons = nav.buttons(h, h.buttons)    each frame, before h.run(1)

The list is up when S3's Gabriel's room runs (game state scene 1, entry 1: the user's flow of 23 Nov 2026; scene 0 entry 1,
the title, until then), the overlay is at 0x06078000 (its entry stub's first words, mov.l / jmp: 0xD001402B) and X003's
window table (0x0603BEC0, 12 x 56 bytes) has three windows open. After
40 frames of the list: DOWN taps (4 frames pressed, 12 released), then B (RetroPad B = Saturn A, confirm). `chosen` is the
frame count when the choice was pressed; `choice` the choice byte read after it (campsel.h CAMPSEL_CHOICE 0x060FC440)."""
GSP, OVERLAY, WINDOWS, CHOICE = 0x0602A054, 0x06078000, 0x0603BEC0, 0x060FC440
B, DOWN = 0, 5                                     # libretro_host.PAD


def list_open(h):
    """(the window table at the title holds the movie player's code until the overlay resets X003, campsel.c: a slot
    counts as an open window only when its +4, the tail of its element list, is the slot itself or in X003's pool)"""
    gs = h.r32(GSP)
    if not 0x06000000 <= gs < 0x06100000 or (h.r16(gs + 0x10), h.r16(gs + 0x12)) not in ((1, 1), (0, 1)): return False
    if h.r32(OVERLAY) != 0xD001402B: return False
    pool = h.r32(0x0603AF7C)
    ok = lambda w, v: v == w or pool <= v < pool + 255 * 48
    # (23 Nov 2026) the list's own windows by their inside's size (X003 +8, +10: the top 158 x 48, the list 158 x 104, the
    # info 296 x 24): in Gabriel's room X033 loads at 0x06078000 too, with the same entry stub, and the room's dialogue
    # opens windows of its own
    sizes = {(h.r16(WINDOWS + 56 * k + 8), h.r16(WINDOWS + 56 * k + 10)) for k in range(12)
             if ok(WINDOWS + 56 * k, h.r32(WINDOWS + 56 * k + 4))}
    return {(158, 48), (158, 104), (296, 24)} <= sizes


class CampselNav:
    def __init__(self, downs):
        self.downs, self.t, self.chosen, self.choice, self.frames = downs, 0, None, None, 0

    def buttons(self, h, want):
        self.frames += 1
        if self.chosen is not None:
            # (30 Nov 2026) the choice byte is written some frames after the confirm (100+ on the all-in-one's current room): read it once it is
            # set, or after 300 frames
            if self.choice is None and self.frames - self.chosen > 6:
                b = h.read(CHOICE, 1)[0]
                if b or self.frames - self.chosen > 300: self.choice = b
            # (30 Nov 2026, round 57 IN12) the list ignores confirm for CAMPSEL_LOCK loop waits after it opens (60-160 frames):
            # while it is still up and nothing is chosen, B again every 16 frames (the cursor stays on the entry)
            if self.choice is None and list_open(h) and not h.read(CHOICE, 1)[0]:
                return {B} if (self.frames - self.chosen) % 16 < 4 else set()
            return want
        if not list_open(h):
            self.t = 0
            return want
        self.t += 1
        if self.t < 40: return set()
        k, r = divmod(self.t - 40, 16)
        if k < self.downs: return {DOWN} if r < 4 else set()
        if k == self.downs:
            if r < 4: return {B}
            self.chosen = self.frames
        return set()


class SlowNav(CampselNav):
    """CampselNav with the cursor taps later and slower (4 Dec 2026, from sync-agreed fe94c234's driver): the list's cursor ignores
    input for its first ~100 frames, so taps from frame 40 were lost; taps from 100, one every 20, walk one row a tap."""
    TAP0, STEP = 100, 20

    def buttons(self, h, want):
        if self.chosen is not None:
            return CampselNav.buttons(self, h, want)
        if not getattr(self, 'started', False):
            if not list_open(h): return want
            self.started = True
        self.frames += 1; self.t += 1
        if self.t < self.TAP0: return set()
        k, r = divmod(self.t - self.TAP0, self.STEP)
        if k < self.downs: return {DOWN} if r < 4 else set()
        if k == self.downs:
            if r < 4: return {B}
            self.chosen = self.frames
        return set()
