#!/usr/bin/env python3
"""An outline of a game scene's events, for reading the game's own scenes as templates (the scene editor's
"Game scenes"): each event (the start event, talk handlers, a battle's numbered slots) as the engine calls it
makes, in order, with their constant arguments, and its dialogue lines as text.

    python -I tools/scenes/outline.py SCENE.BIN [X5.BIN]

    sys.path.insert(0, 'tools/scenes'); import outline
    events = outline.outline(x1_bytes, strings=[text per message id], actor_name=lambda id: name)

It reads the code in a straight line (it does not follow branches: both sides of an `if` appear one after the
other, and loops once; the literal pool after an unconditional jump is skipped), keeps the values registers get from constants, and names calls through the engine's
export stubs from docs/SCENE_API.md. Dialogue: scenes store the first message id in *(u32 *)0x06023B04 and each
say call shows the current one and adds 1 (SCENE_API.md "Dialogue"). Scene files load at 0x0605E000; their
header is 12-byte slots (code stubs or data pointers).
"""
import os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'sh2'))
import scenedis                                    # api_names(), label(): SCENE_API.md's call names

B = 0x0605E000
MSG = 0x06023B04
SAY = {'say', 'say_keep', 'say_face', 'say_face_keep', 'say_at', 'say_at_keep'}
FIELD_SLOTS = {5: 'on enter (scene start)',
               6: 'scene objects by id (X022 slots 75-82 ask it for ids below 0x4000)',
               7: 'scene objects by id 0x4000 and up (X022 slots 75-82)'}
# addresses a scene's own code reads or writes that have a name (docs/SCENE_API.md, ENGINE_NOTES.md)
KNOWN = {0x0602A054: 'the game state pointer', 0x0602A06C: 'the field state pointer', 0x06023B04: 'the current message',
         0x06023AD0: 'the camera target', 0x06023AE0: 'the camera eye', 0x060214AC: 'the pad input',
         0x06023AF0: 'the fade layers', 0x06023AF4: 'the fade frames'}
BATTLE_SLOTS = {4: 'battle init', 5: 'battle start', 6: 'before a unit\'s turn', 8: 'after every action', 9: 'victory',
                10: 'defeat', 11: 'egress', 26: 'before deployment', 27: 'after deployment'}
_NAMES = None
# the modules that load over 0x06078000 (SCENE_API.md "Overlays at 0x06078000"): a call to a stub there is named by
# the one the scene loaded (0x060124BC / 0x060124F4 with that file id), not by X033's names alone
OVL_BASE, LOADERS = 0x06078000, (0x060124BC, 0x060124F4)
OVL_FILES = {0x1D8: 'X023', 0x1DA: 'X025', 0x1DB: 'X026', 0x1DC: 'X027', 0x1DF: 'X033'}
# ported banks (tools/port/port_scenes.py): a scene's file loads go through SF3X thunks at 0x02431200 + 8 * (8 * source
# + loader) with the source disc's own file ids, which the thunk maps to the merged disc's; the loaders in that order,
# and each source's ids of the modules over 0x06078000 (the translated S1, S2 and PD discs' directory indices)
PORT_THUNKS = 0x02431200
PORT_LOADERS = (0x06012238, 0x0601249C, 0x060124BC, 0x060124DC, 0x060124F4, 0x06012510)
PORT_OVL_FILES = {1: {0x15D: 'X023', 0x15F: 'X026', 0x162: 'X033'},
                  2: {0x174: 'X023', 0x176: 'X025', 0x177: 'X026', 0x17A: 'X033'},
                  3: {0x19B: 'X023', 0x19D: 'X025', 0x19E: 'X026', 0x19F: 'X027', 0x1A2: 'X033'}}
OVL_NAMES = {('X023', 1): 'weapon_shop', ('X023', 2): 'item_shop', ('X025', 0): 'hq_advisor_menu',
             ('X026', 0): 'party_screen_exit', ('X026', 1): 'party_screen', ('X027', 0): 'blacksmith'}


def _names():
    global _NAMES
    if _NAMES is None: _NAMES = scenedis.api_names()
    return _NAMES


def _short(label):
    """'X022.19 say / X012.19 ...' -> the first name ('say'), or the raw label"""
    m = re.match(r'(?:X0\d\d|1ST)\.?\d*\s+([A-Za-z_]\w*)', label)
    return m.group(1) if m else label


def header(d):
    """[(slot, 'code' | 'data', address)] of a scene file's header"""
    out, k = [], 0
    while 12 * k + 12 <= len(d):
        w = struct.unpack_from('>III', d, 12 * k)
        if w[0] == 0xD001402B: out.append((k, 'code', w[2]))
        elif B <= w[0] < B + len(d): out.append((k, 'data', w[0]))
        else: break
        k += 1
    return out


def _fmt(v):
    if v is None: return '?'
    if v >= 0x06000000: return f'0x{v:08X}'
    if v >= 0x10000 and not v & 0xFFF and v < 0x04000000: return f'{v / 65536:g}.0' if not v & 0xFFFF else f'{v / 65536:g}'   # 16.16
    return str(v) if -10 < v < 10 else f'0x{v & 0xFFFFFFFF:X}' if v >= 0 else str(v)


def _writes(w):
    """the general registers an SH-2 instruction writes (stores, compares and branches write none)"""
    hi, n, m, lo = w >> 12, (w >> 8) & 15, (w >> 4) & 15, w & 15
    if hi == 0x0:
        if lo in (0xC, 0xD, 0xE, 0x2, 0xA) or (lo == 9 and m == 2): return {n}     # mov @(R0,Rm); stc / sts; movt
        if lo == 0xF: return {n, m}                                                 # mac.l @Rm+, @Rn+
    elif hi == 0x2:
        if lo in (4, 5, 6, 9, 0xA, 0xB, 0xD): return {n}                            # mov Rm,@-Rn; and, xor, or; xtrct
    elif hi == 0x3:
        if lo in (4, 8, 0xA, 0xB, 0xC, 0xE, 0xF): return {n}                        # div1; sub, add and their kinds
    elif hi == 0x4:
        if lo in (0, 2, 3, 6, 7, 8, 9) or (lo in (1, 5) and m != 1) or (lo == 4 and m in (0, 2)): return {n}
        if lo == 0xF: return {n, m}                                                 # mac.w @Rm+, @Rn+
    elif hi == 0x5 or hi in (0x7, 0x9, 0xD, 0xE): return {n}
    elif hi == 0x6: return {n, m} if lo in (4, 5, 6) else {n}                       # @Rm+ moves Rm too
    elif hi == 0x8:
        if n in (4, 5): return {0}                                                  # mov.b / mov.w @(disp,Rm),R0
    elif hi == 0xC:
        if n in (4, 5, 6, 7, 9, 0xA, 0xB): return {0}                               # @(disp,GBR),R0; mova; and/xor/or #imm
    return set()


def function(d, start, strings=None, actor_name=None, msg0=None, seen=None, ovl_ctx=None):
    """(lines, local calls, msg at the end) for the function at `start`; `seen` (a set) gets the addresses read.
    ovl_ctx: {'loads': {function: module it loads over 0x06078000}, 'default': module} to name overlay calls by;
    the functions this one sees loading a module go into ovl_ctx['loaded']"""
    names, direct = _names()
    ovl = (ovl_ctx or {}).get('default')
    record = (ovl_ctx or {}).get('record')             # outline(record=...): facts the lines don't show
    rd16 = lambda a: struct.unpack_from('>H', d, a - B)[0] if B <= a < B + len(d) - 1 else None
    rd32 = lambda a: struct.unpack_from('>I', d, a - B)[0] if B <= a < B + len(d) - 3 else None
    reg, lines, calls = {}, [], []
    reads, writes, count = set(), set(), 0                     # for a function with no engine calls: what it touches
    msg = msg0
    # straight on; past a bra / rts / jmp (and its delay slot) it skips the literal pool there: the words the
    # code before loaded with mov.w / mov.l @(disp, PC) (they only reach forward), and the padding before them
    pc, maxt, steps, pool, resume = start, start, 0, set(), None

    def step(w, pc):                                                 # an instruction's effect on the registers
        hi, n, m, lo = w >> 12, (w >> 8) & 15, (w >> 4) & 15, w & 15
        if hi == 0xE: reg[n] = (w & 0xFF) - (0x100 if w & 0x80 else 0)
        elif hi == 0x9:
            v = rd16(pc + 4 + 2 * (w & 0xFF)); reg[n] = None if v is None else v - (0x10000 if v & 0x8000 else 0)
            pool.add(pc + 4 + 2 * (w & 0xFF))
        elif hi == 0xD:
            a = ((pc + 4) & ~3) + 4 * (w & 0xFF); reg[n] = rd32(a); pool.update((a, a + 2))
        elif hi == 0x6 and lo == 3: reg[n] = reg.get(m)
        elif hi == 0x7: reg[n] = None if reg.get(n) is None else reg[n] + ((w & 0xFF) - (0x100 if w & 0x80 else 0))
        elif hi == 0xC and n == 7: reg[0] = ((pc + 4) & ~3) + 4 * (w & 0xFF)          # mova: an address in the file
        else:
            for r in _writes(w): reg[r] = None                       # other writes: unknown

    while B <= pc < B + len(d) - 1 and steps < 4000:
        w = rd16(pc); steps += 1; count += 1
        if seen is not None: seen.add(pc)
        hi, n, m, lo = w >> 12, (w >> 8) & 15, (w >> 4) & 15, w & 15
        nxt = pc + 2
        at = None                                                    # a store's / load's address, when known
        if hi == 0x2 and lo in (0, 1, 2) and reg.get(n) is not None: at, rw = reg[n], writes
        elif hi == 0x1 and reg.get(n) is not None: at, rw = reg[n] + 4 * lo, writes
        elif hi == 0x6 and lo in (0, 1, 2) and reg.get(m) is not None: at, rw = reg[m], reads
        elif hi == 0x5 and reg.get(m) is not None: at, rw = reg[m] + 4 * lo, reads
        if at is not None and 0x06000000 <= at < 0x06100000: rw.add(at)
        if (hi == 0x2 and lo == 2 and reg.get(n) == MSG) or (hi == 0x1 and reg.get(n) is not None and reg[n] + 4 * lo == MSG):
            msg = reg.get(m)                                         # mov.l Rm, @Rn / @(disp, Rn): the current message
            if msg is not None: lines.append(f'MSG = 0x{msg:X}')
            elif record is not None and 4 <= m <= 7 and not lines:   # before any call: still the caller's argument
                record.setdefault('param_msg', {})[start] = m        # the message comes in as this argument register
        step(w, pc)
        if (hi == 0x4 and lo == 0xB and m == 0) or hi == 0xB:       # jsr @Rn / bsr: the delay slot runs first
            t = reg.get(n) if hi == 0x4 else pc + 4 + 2 * ((w & 0xFFF) - (0x1000 if w & 0x800 else 0))
            dw = rd16(pc + 2)
            if dw is not None: step(dw, pc + 2)                       # on the arguments, and on r8 and up after the call
            args = [reg.get(r) for r in (4, 5, 6, 7)]
            if t is None: lines.append('call (computed address)')
            elif B <= t < B + len(d):
                calls.append(t); lines.append(f'call sub_{t:08X}')
                if record is not None: record.setdefault('call_args', {})[(start, len(lines) - 1)] = list(args)
                if ovl_ctx and t in ovl_ctx.get('loads', {}): ovl = ovl_ctx['loads'][t]   # a helper that loads one
            else:
                files = (ovl_ctx or {}).get('files') or OVL_FILES
                if PORT_THUNKS <= t < PORT_THUNKS + 0x100 and (t - PORT_THUNKS) % 8 == 0 and (t - PORT_THUNKS) // 8 % 8 < len(PORT_LOADERS):
                    t = PORT_LOADERS[(t - PORT_THUNKS) // 8 % 8]          # a ported scene's file load: the loader it stands for
                lab = scenedis.label(t, names, direct) or f'0x{t:08X}'
                nm = _short(lab)
                if t in LOADERS and args[1] == OVL_BASE and args[0] in files:          # a module over 0x06078000
                    ovl = files[args[0]]
                    if ovl_ctx is not None: ovl_ctx.setdefault('loaded', {})[start] = ovl
                elif ovl and OVL_BASE <= t < OVL_BASE + 12 * 64 and (t - OVL_BASE) % 12 == 0:
                    k = (t - OVL_BASE) // 12
                    nm = OVL_NAMES.get((ovl, k)) or names.get((ovl, k)) or f'{ovl}.{k}'
                shown = [a for a in args]
                while shown and shown[-1] is None: shown.pop()
                if nm in SAY:
                    who = args[0]
                    txt = strings[msg] if strings is not None and msg is not None and 0 <= msg < len(strings) else None
                    who_n = actor_name(who) if actor_name and who is not None else (f'actor {who}' if who is not None else '?')
                    lines.append(f'{who_n}: ' + (f'"{txt}"' if txt is not None else f'(message 0x{msg:X})' if msg is not None else '(message ?)'))
                    if msg is not None: msg += 1
                else:
                    lines.append(f'{nm}(' + ', '.join(_fmt(a) for a in shown) + ')')
            for r in range(8): reg[r] = None                        # r0-r7 don't survive a call
            if seen is not None: seen.add(pc + 2)
            pc += 4; continue
        if hi in (0x8,) and n in (0x9, 0xB, 0xD, 0xF):               # bt/bf(/s): forward targets extend the function
            t = pc + 4 + 2 * ((w & 0xFF) - (0x100 if w & 0x80 else 0)); maxt = max(maxt, t)
        elif hi == 0xA:                                             # bra
            t = pc + 4 + 2 * ((w & 0xFFF) - (0x1000 if w & 0x800 else 0)); maxt = max(maxt, t)
            if pc >= maxt and t < pc: break
            resume = pc + 4
        elif w == 0x000B or (hi == 0x4 and lo == 0xB and m == 2) or (hi == 0x0 and lo == 3 and m == 2):   # rts, jmp, braf
            if pc >= maxt: break                                    # the end once nothing jumps past it
            resume = pc + 4
        pc = nxt
        if resume is not None and pc >= resume:                     # past the delay slot: over the pool
            resume = None
            while pc in pool or (pc + 2 in pool and rd16(pc) in (0x0009, 0x0000)): pc += 2
    if not lines:                                                   # nothing to name: say what is there
        lines.append(summary(d, start, count, reads, writes))
    return lines, calls, msg


def summary(d, start, count, reads, writes):
    """one line for a function without engine calls or dialogue: one that returns at once (the game's way of
    having nothing there), else its size and the addresses it reads and writes that the outline knows"""
    w0 = struct.unpack_from('>H', d, start - B)[0] if B <= start < B + len(d) - 1 else None
    if w0 == 0x000B:                                                # rts, then the delay slot
        w1 = struct.unpack_from('>H', d, start - B + 2)[0] if start - B + 4 <= len(d) else 0
        v = ((w1 & 0xFF) - (0x100 if w1 & 0x80 else 0)) if w1 >> 8 == 0xE0 else None
        return 'nothing here: returns at once' + (f' (returns {v})' if v else '')
    def name(a):
        if a in KNOWN: return KNOWN[a]
        if B <= a < B + len(d): return f'its own data 0x{a:08X}'
        if B + len(d) <= a < 0x06070000: return f'its own memory 0x{a:08X}'   # after the file, below X022
        return f'0x{a:08X}'
    def few(xs): xs = sorted(xs); return ', '.join(name(a) for a in xs[:4]) + (f' and {len(xs) - 4} more' if len(xs) > 4 else '')
    return (f'no engine calls or lines: {count} instructions of its own work' + (f'; reads {few(reads)}' if reads else '')
            + (f'; writes {few(writes)}' if writes else ''))


def short(line):
    """a summary line, short, for a call site: 'returns at once' or 'its own work, N instructions'"""
    if line.startswith('nothing here'): return 'returns at once'
    m = re.search(r'(\d+) instructions', line)
    return f'its own work, {m.group(1)} instructions' if m else line


def readable(lines):
    """the function has something to show (not only the summary line)"""
    return bool(lines) and not (len(lines) == 1 and lines[0].startswith(('nothing here', 'no engine calls')))


def outline(d, strings=None, actor_name=None, talk=True, battle=False, bank=0, record=None):
    """[{title, address, lines}] for the scene's events: its code header slots, its talk table's handlers and
    the functions they call (each once). Two passes: the first finds the functions that load a module over
    0x06078000 (a shop, the blacksmith, an HQ screen, X033), the second names those modules' calls by it.
    bank: a ported bank's scenes (1 S1, 2 S2, 3 PD) load modules by their own disc's file ids"""
    files = PORT_OVL_FILES.get(bank)
    ctx = {'files': files, 'record': record}
    _outline(d, strings, actor_name, talk, battle, ctx)
    loaded = ctx.get('loaded', {})
    mods = set(loaded.values())
    return _outline(d, strings, actor_name, talk, battle, {'loads': loaded, 'default': mods.pop() if len(mods) == 1 else None, 'files': files,
                                                           'record': record})


def _outline(d, strings, actor_name, talk, battle, ctx):
    hdr = header(d)
    roots = []
    labels = BATTLE_SLOTS if battle else FIELD_SLOTS
    for k, kind, a in hdr:
        if kind == 'code' and k in labels: roots.append((labels[k] + f' (header slot {k})', a))
    if talk and not battle:
        ta = next((a for k, kind, a in hdr if k == 1 and kind == 'data'), None) or struct.unpack_from('>I', d, 0x0C)[0]
        o = ta - B
        while 0 <= o <= len(d) - 12:
            key, cond, act = struct.unpack_from('>IHxxI', d, o)
            if key == 0xFFFF0000: break
            if B <= act < B + len(d):
                kind = (key >> 16) & 0xF
                what = {0: f'talk to actor {key & 0xFFFF}', 1: f'door {key & 0xF}', 2: f'stepping on cell id {key & 0xF}',
                        3: f'examine spot {key & 0xF}'}.get(kind, f'event key 0x{key:08X}')
                roots.append((what + (f' (while flag 0x{cond:X} is clear)' if cond != 0xFFFF and cond < 0x1000 else
                                      f' (while flag 0x{cond & 0xFFF:X} is set)' if cond != 0xFFFF else ''), act))
            o += 12
    out, seen, read, queue = [], set(), set(), list(roots)
    def run():
        while queue and len(out) < 200:
            title, a = queue.pop(0)
            if a in seen or not (B <= a < B + len(d)): continue
            seen.add(a)
            lines, calls, _ = function(d, a, strings, actor_name, seen=read, ovl_ctx=ctx)
            if title.startswith('code at') and not readable(lines): continue   # a helper with nothing to show
            out.append({'title': title, 'address': a, 'lines': lines})
            queue.extend((f'sub_{c:08X}', c) for c in calls if c not in seen)
    run()
    # functions nothing above reaches (tasks, callbacks, table entries: the engine gets their address from data):
    # each code start the reading hasn't covered, found by its prologue (pushes of r8-r14, or of PR)
    rd16 = lambda o: struct.unpack_from('>H', d, o)[0]
    push = lambda w: (w & 0xFF0F) == 0x2F06 and 8 <= (w >> 4 & 15) <= 14 or w == 0x4F22
    end = min([a - B for k, kind, a in hdr if kind == 'data' and a - B > 12 * len(hdr)] + [len(d)])
    for o in range(12 * len(hdr), end - 1, 2):
        a = B + o
        if a in read or not push(rd16(o)) or (o >= 2 and push(rd16(o - 2))): continue
        queue.append((f'code at 0x{a:08X} (reached through a pointer: a task, callback or table entry)', a))
        run()
    # a called function with nothing to show: its summary goes on the call lines, not a section of its own
    quiet = {e['address']: e['lines'][0] for e in out if e['title'].startswith('sub_') and not readable(e['lines'])}
    out = [e for e in out if e['address'] not in quiet]
    for e in out:
        e['lines'] = [l + f' ({short(quiet[int(l[9:17], 16)])})' if l.startswith('call sub_') and int(l[9:17], 16) in quiet else l
                      for l in e['lines']]
    return out


def main():
    d = open(sys.argv[1], 'rb').read()
    strings = None
    if len(sys.argv) > 2:
        sys.path.insert(0, os.path.join(HERE, '..', 'text')); import x5lib
        x5 = x5lib.X5(open(sys.argv[2], 'rb').read(), os.path.basename(sys.argv[2]))
        strings = [x5lib.codes_to_text(s).replace('\n', ' / ') for s in x5.strings]
    for ev in outline(d, strings, battle=os.path.basename(sys.argv[1]).upper().startswith('X1BTL')):
        print(f'== {ev["title"]} ({ev["address"]:08X})')
        for l in ev['lines']: print('   ' + l)


if __name__ == '__main__':
    main()
