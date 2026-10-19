"""Screenplay scripts for compiled scenes: scenes/<name>/script.sfs.

build_scenes.py compiles a scene's script into its messages and C code (alongside any text.txt and C
sources); the scene editor (tools/editor) shows the same parse as a timeline and plays it on the map.

    # a comment (whole lines only)
    define F_JOINED = 0xF80          a name for a number (flags, scenes, items): #define in the C
    cast Piper = 77                  a speaker or actor name: a character id (0-126), `actor N` (an
                                     actor id, e.g. a base NPC 61+), or a scene.json actor's name
    counter Visits = 0xF98           a counter (0-255, saved with the game): the 8 flags from a flag id
                                     that is a multiple of 8

    on enter:                        events: the scene's start event (scene.json on_enter) ...
    talk to Veteran:                 ... talking to a scene.json actor ...
    event warn_guards:               ... or a named event other events `call`
    on step 12,8:                    ... the player steps on a cell (several: on step 12,8 13,8:) ...
    examine 14,9:                    ... the player examines a cell (the field menu's INSPECT facing it)
                                     (both may end `if flag F:` / `if not flag F:`: only while it holds;
                                     a step event runs every time the cell is stepped on)
    on battle start:                 battles: before the first turn (once a battle); after each action:
    after each action:               after every action (it opens a cutscene only when it shows something);
    when Boss falls:                 after the action that brings a unit to 0 HP (once); on victory: /
    on victory:  /  on defeat:       on defeat: when the battle is won / lost. A unit: cast Boss = unit 0x8A
                                     (the editor shows each enemy slot's unit); if Boss is dead: / alive:;
                                     [the battle is won] / [the battle is lost] end it

Event bodies are indented. Statements:

    Veteran: First line of the window.          a message (one window); indented lines continue it,
      Second line.                               a blank line before an indented one starts a page;
                                                 {pause} pauses. Consecutive messages by one speaker
      A new page.                                keep the portrait up.
    Piper (offstage): ...                        options: offstage (window centred, the character's
    Narrator: ...                                portrait; default for characters not on the map),
                                                 face N, left / right (window side). Narrator: no one.
    Caption (top): Hinsen harbour, at dawn.     a caption: a window of its own, no portrait: top, bottom,
                                                 centre or at X,Y (screen pixels), N frames (120), or "stay"
                                                 until [close captions] (it stays under people's lines)
    Kate: {leader}, take the {item Medical Herb}.  in a line: {leader}, a character's name ({Kate}),
                                                 {item X}, {number X} ({number gold}), {class X}, {spell X},
                                                 {place X} (a name or a number)
    [Veteran walks to 19,40]                     directions, one per line (cells; 12.5 = between)
    together:                                    directions started at once, then waited for
      [Synbios walks to 10,4]
      [Grace walks to 11,4]
    if flag F_JOINED:  /  if not flag F:  /  if $ <C expression>:   ...  else:
    if Visits is 3:  /  is not 3  /  is at least 3  /  is less than 3  /  >= 3 ...   a counter
    if Kate is in the force:  /  is not in the force  /  is in the reserve      (the force being played)
    if Kate has Medical Herb:  /  if Kate does not have Medical Herb:           (in the bag or equipped)
    ask Veteran:                                 Yes/No (the actor nods or shakes its head; default
      yes:                                       the leader)
        ...
      no:
        ...
    call warn_guards                             run another event's body in this cutscene
    stop                                         end the event here
    $ <C statement>                              anything the SDK can do (scenes/sdk/sf3.h)

Directions: A walks|runs to X,Z / by DX,DZ / up to B / along X,Z X,Z ... (a path: one move, several legs; it can
run with others in together:); A turns to B; A faces north|east|south|west|N; A and B face each other; A nods /
shakes head / hops / jumps / jolts / vanishes / disappears / looks around / spins / shrinks away / grows (from
nothing) / rises [N] / sinks [N] (cells up or down; it stays off the ground) / lands / drops in [at X,Z] (falls
from above); A appears at X,Z
[facing DIR] / A stands at X,Z [facing DIR] (at once: several in a row set up a new shot); A emotes N or surprise|sword|shield|flag|heart|silence|idea|question|sweat|anger|angry|blush; A anim N; A speed fast|normal|slow; A joins [at level N];
camera follows A / snaps to A / pans to X,Z [over N]; camera turns DEG / faces north|east|south|west|DEG
[over N] (0 looks north, up the map; 90 east); camera tilts up|down DEG [over N]; camera zooms to N [over F]
(cells from what it looks at; 16 normal); camera shakes [N] / stops shaking; wait N; fade in; fade out; flash;
music N; sound N; room music (the room's own song again); give [item] ITEM (a number or a name); give ITEM to A
("A receives the ITEM"; to storage when the bag is full); take ITEM from A; send ITEM to storage; give N gold;
take N gold; A leaves the force; heal the force; set flag F; clear flag F; add N to C / subtract N from C / set C
to N (a counter); screen tint red|white|black|dark|dim|night|dusk|fire|blue|normal|R,G,B [over N] (the screen's
colour, -255..255 a channel: it stays, through fades, until changed or a new scene); A tints
dark|black|red|blue|green|purple|bright|white|normal|R,G,B (the sprite's colour, 0-31 a channel, 16 as it is:
until the event ends); camera speed slow|normal|fast|N (the game's value, S3 uses 2-32: 2 glides about a cell
in 32 frames, 16 a cell in 4-5); go to scene S entry E; complete save (a Gaiden's end: the save menu records a COMPLETE save, scenes/banks "complete").

Every event runs in a cutscene (begin/end added). In `on enter`, the scene isn't faded in yet: the
cutscene starts, with a fade-in, at the first thing shown, so a start event that shows nothing (a
flag already set) leaves the scene as it was.
"""
import os, re, textwrap

CELL = 32                                   # map units per cell (positions are 16.16: unit << 16)
# angles (u16, 0x10000 = 360 degrees): 0 faces +z, 0x4000 +x, 0x8000 -z, 0xC000 -x (S3's arrival points
# face away from their doors); north is +z, up on the editor's map (mpd_render draws z up the image)
DIRS = {'north': 0x0000, 'east': 0x4000, 'south': 0x8000, 'west': 0xC000}
SPEEDS = {'slow': (0x10000, 0x8000), 'normal': (0x20000, 0x10000), 'fast': (0x40000, 0x20000)}
WALK_FRAMES_PER_CELL = {'walk': 16, 'run': 8}   # editor timeline estimates (speed 2.0 / 4.0 units a frame)
KEYWORDS = ('if', 'else', 'ask', 'yes', 'no', 'together', 'on', 'talk', 'event', 'define', 'cast', 'call',
            'stop', 'counter')
# [screen tint X]: colour offsets (-255..255 a channel), the game's own where it has them (fade_color in S3's scenes)
SCREEN_TINTS = {'normal': (0, 0, 0), 'off': (0, 0, 0), 'white': (255, 255, 255), 'black': (-255, -255, -255),
                'dark': (-64, -64, -64), 'dim': (-32, -32, -16), 'night': (-64, -64, 32), 'dusk': (64, 32, 0),
                'fire': (128, 32, 0), 'red': (192, 0, 0), 'blue': (-32, -64, 0)}
# [A tints X]: a sprite's colour (RGB555 gouraud, 16 a channel = as it is), the game's own where it has them (actor_tint)
ACTOR_TINTS = {'normal': 0x4210, 'off': 0x4210, 'dark': 0x2108, 'black': 0x0000, 'shadow': 0x0000, 'red': 0x001E,
               'blue': 0x7C00, 'green': 0x03E0, 'purple': 0x7C10, 'bright': 0x6BFF, 'white': 0x7FFF}
CAMERA_SPEEDS = {'slow': 2.0, 'fast': 16.0}         # the game's speed (S3's scenes: 2-32): 2 moves about 1 map unit a frame, 16 about 7; normal = the cutscene's own
SHOP_LABELS, SHOP_LINES = 9, 45                      # X023's lines: the labels at common, a kind's lines from greet
FORGE_LINES, FORGE_GREET = 48, 12                    # X027's: 12 labels, then 36 lines (the greeting first)
NEEDS_ITEMS = re.compile(r'\{item\b|\[\s*(?:give|take|send)\b|\b(?:has|have)\b|\bshop\s*:', re.I)


def needs_items(text):
    """the script names items (parse needs items=): {item X}, [give / take / send ...], if A has X"""
    return bool(NEEDS_ITEMS.search(text or ''))


class Ref:
    """an actor or speaker: kind 'scene' (a scene.json actor; sprite: its sprite code, 0-59 a character),
    'leader', 'char' (a character id), 'actor' (a raw actor id), 'none' (narrator)"""
    def __init__(self, kind, value, name, sprite=None):
        self.kind, self.value, self.name, self.sprite = kind, value, name, sprite

    def c(self):
        return {'scene': f'ACTOR_{self.value}', 'leader': 'LEADER', 'none': 'NOBODY'}.get(self.kind, str(self.value))

    def json(self):
        return {'kind': self.kind, 'value': self.value, 'name': self.name, 'sprite': self.sprite}


class Script:
    def __init__(self):
        self.defines, self.cast, self.events, self.errors, self.warnings = {}, {}, [], [], []
        self.counters, self.items = {}, {}             # counter names (lower case) -> flag id; item names -> id
        self.nscripts = 0                              # object-script steps (paths, gestures): sp_w<n> buffers


def num(s, defines):
    s = s.strip()
    if s in defines: return defines[s]
    try: return int(s, 0)
    except ValueError: return None


def cell_fixed(v):
    """a cell coordinate (may be fractional) -> 16.16 map units at the cell's centre"""
    return int(round((float(v) + 0.5) * CELL * 65536))


def parse(text, scene_actors=(), chars=None, path='script.sfs', names=None, items=None):
    """Script from screenplay text. scene_actors: scene.json actor names, or {name: sprite code}; chars:
    {lower-case name: id} (S3 and roster characters); names: predefined names (the bank's named flags,
    scenes/flags.json, tools/scenes/flagindex.py), as if the script defined them. Problems go to
    script.errors / warnings as (line, message)."""
    sc = Script()
    sc.defines.update(names or {})
    sc.items.update({k.lower(): v for k, v in (items or {}).items()})
    chars = chars or {}
    sprites = dict(scene_actors) if isinstance(scene_actors, dict) else {a: None for a in scene_actors}
    actors = {a.lower(): a for a in sprites}
    lines = []                                     # (line number, indent, text); blank lines kept
    for n, raw in enumerate(text.replace('\t', '    ').splitlines(), 1):
        st = raw.strip()
        if st.startswith('#'): continue
        lines.append((n, len(raw) - len(raw.lstrip(' ')), st))

    def err(n, m): sc.errors.append((n, m))
    def warn(n, m): sc.warnings.append((n, m))

    def ref(name, n, speech=False):
        k = name.strip().lower()
        if not k: err(n, 'no name'); return None
        if k in sc.cast: return sc.cast[k]
        if k in actors: return Ref('scene', actors[k], name.strip(), sprites[actors[k]])
        if k == 'leader': return Ref('leader', 'LEADER', 'Leader')
        if speech and k in ('narrator', 'nobody'): return Ref('none', 'NOBODY', 'Narrator')
        if speech and k == 'caption': return Ref('caption', 'NOBODY', 'Caption')
        if k in chars: return Ref('char', chars[k], name.strip())
        v = num(k.lstrip('#'), sc.defines)
        if v is not None: return Ref('char', v, name.strip())
        err(n, f"unknown name '{name.strip()}' (declare it: cast {name.strip()} = <character id>, or add it as an actor)")
        return None

    # ---- top level: defines, cast, events ----
    i, events = 0, []
    while i < len(lines):
        n, ind, st = lines[i]
        if not st: i += 1; continue
        if ind:
            err(n, 'indented line outside an event'); i += 1; continue
        m = re.fullmatch(r'define\s+([A-Za-z_]\w*)\s*=\s*(\S+)', st)
        if m:
            v = num(m.group(2), sc.defines)
            if v is None: err(n, f'not a number: {m.group(2)}')
            elif reserved(m.group(1)): err(n, f'define {reserved(m.group(1))}: choose another name')
            else: sc.defines[m.group(1)] = v
            i += 1; continue
        m = re.fullmatch(r'counter\s+([A-Za-z_]\w*)\s*=\s*(\S+)', st)
        if m:
            v = num(m.group(2), sc.defines)
            if v is None or not 0 <= v < 0x1000 or v % 8:
                err(n, f'counter {m.group(1)}: a flag id that is a multiple of 8 (the counter is the 8 flags from it)')
            elif reserved(m.group(1)): err(n, f'counter {reserved(m.group(1))}: choose another name')
            else: sc.defines[m.group(1)] = v; sc.counters[m.group(1).lower()] = v
            i += 1; continue
        m = re.fullmatch(r"cast\s+([A-Za-z][\w' -]*?)\s*=\s*(actor\s+|unit\s+)?(\S+)", st)
        if m:
            v = num(m.group(3), sc.defines)
            if v is None: err(n, f'not a number: {m.group(3)}')
            else: sc.cast[m.group(1).lower()] = Ref('actor' if m.group(2) else 'char', v, m.group(1))
            i += 1; continue
        m = (re.fullmatch(r'on enter\s*:', st) and ('on_enter', None, 'on_enter')) or None
        if not m:
            mm = re.fullmatch(r'talk to\s+(.+?)\s*:', st)
            if mm: m = ('talk', mm.group(1), 'talk_' + re.sub(r'\W', '_', mm.group(1).lower()))
        if not m:
            mm = re.fullmatch(r'event\s+([A-Za-z_]\w*)\s*:', st)
            if mm: m = ('event', None, mm.group(1))
        if not m:                                   # battle events
            if re.fullmatch(r'on\s+battle\s+start\s*:', st, re.I): m = ('battle_start', None, 'battle_start')
            elif re.fullmatch(r'after\s+each\s+action\s*:', st, re.I): m = ('after_action', None, 'after_action')
            elif re.fullmatch(r'on\s+victory\s*:', st, re.I): m = ('victory', None, 'on_victory')
            elif re.fullmatch(r'on\s+defeat\s*:', st, re.I): m = ('defeat', None, 'on_defeat')
            else:
                mm = re.fullmatch(r'when\s+(.+?)\s+(?:falls|is\s+defeated|dies)\s*:', st, re.I)
                if mm: m = ('unit_falls', mm.group(1), 'when_' + re.sub(r'\W', '_', mm.group(1).lower()) + '_falls')
        if not m:                                   # a cell event: on step X,Z ... / examine X,Z ... [if [not] flag F]
            mm = re.fullmatch(r'(on\s+step|step\s+on|on\s+examine|examine)\s+((?:-?\d+\s*,\s*-?\d+\s*)+?)'
                              r'(?:\s+if\s+(not\s+)?flag\s+(\S+?))?\s*:', st, re.I)
            if mm:
                kind = 'examine' if 'examine' in mm.group(1).lower() else 'step'
                cells = [(int(a_), int(b_)) for a_, b_ in re.findall(r'(-?\d+)\s*,\s*(-?\d+)', mm.group(2))]
                m = (kind, {'cells': cells, 'not': bool(mm.group(3)), 'flag': mm.group(4)},
                     f'{kind}_{cells[0][0]}_{cells[0][1]}'.replace('-', 'm'))
        if not m:
            err(n, f"expected 'on enter:', 'talk to NAME:', 'event NAME:', 'on step X,Z:', 'examine X,Z:', 'on battle start:', "
                   f"'after each action:', 'when NAME falls:', 'on victory:', 'on defeat:', define, counter or cast: {st}"); i += 1; continue
        j = i + 1
        while j < len(lines) and (not lines[j][2] or lines[j][1] > 0): j += 1
        events.append((n, m, lines[i + 1:j]))
        i = j
    for n, (kind, who, cname), body in events:
        ev = {'kind': kind, 'name': cname, 'line': n, 'actor': None, 'body': []}
        if kind == 'talk':
            r = ref(who, n)
            if r and r.kind != 'scene': err(n, f"talk to '{who}': only scene.json actors can be talked to")
            ev['actor'] = r
        if kind == 'unit_falls':                    # the unit: an actor (cast X = unit N), a character, the leader
            ev['actor'] = ref(who, n)
        if kind in ('step', 'examine'):              # the cells and the condition (the talk entry's flag)
            ev['cells'] = [list(c) for c in who['cells']]
            for x_, z_ in who['cells']:
                if not (0 < x_ < 63 and 0 < z_ < 63): err(n, f'cell {x_},{z_}: 1..62 (the map edge is no entry)')
            ev['cond'] = 0xFFFF
            if who['flag']:
                f_ = num(who['flag'], sc.defines)
                if f_ is None or not 0 <= f_ < 0x1000: err(n, f'not a flag: {who["flag"]}')
                else: ev['cond'] = f_ if who['not'] else f_ | 0x1000    # n: while clear, n | 0x1000: while set
        ev['body'] = block(body, 0, sc, ref, err, warn)
        sc.events.append(ev)
    seen = set()
    for e in sc.events:
        if e['name'] in seen: err(e['line'], f"two events named {e['name']}")
        seen.add(e['name'])
    calls = {e['name'] for e in sc.events}
    for e in sc.events:
        for s in walk_steps(e['body']):
            if s['op'] == 'call' and s['event'] not in calls: err(s['line'], f"no event named {s['event']}")
    return sc


def walk_steps(steps):
    for s in steps:
        yield s
        for k in ('then', 'else', 'yes', 'no', 'steps'):
            if k in s: yield from walk_steps(s[k])


def block(lines, _base, sc, ref, err, warn):
    """statements from lines at the block's indent (the first non-blank line's)"""
    out, i = [], 0
    while i < len(lines) and not lines[i][2]: i += 1
    if i == len(lines): return out
    ind0 = lines[i][1]

    def children(i):                               # lines indented under line i
        j = i + 1
        while j < len(lines) and (not lines[j][2] or lines[j][1] > ind0): j += 1
        return lines[i + 1:j], j

    while i < len(lines):
        n, ind, st = lines[i]
        if not st: i += 1; continue
        if ind != ind0:
            err(n, 'unexpected indent' if ind > ind0 else 'indent does not match the block'); i += 1; continue
        low = st.lower()
        # ---- blocks ----
        m = re.fullmatch(r'if\s+(not\s+)?flag\s+(\S+?)\s*:', st, re.I)
        mc = re.fullmatch(r'if\s+\$\s*(.+?)\s*:', st)
        mu = re.fullmatch(r'if\s+(.+?)\s+is\s+(dead|alive)\s*:', st, re.I)     # battles: a unit's HP
        test = {'kind': 'c', 'text': mc.group(1)} if mc else None   # what the condition asks (the editor's preview)
        if mu and not m and not mc:
            r_ = ref(mu.group(1), n); dead = mu.group(2).lower() == 'dead'
            mc = re.match(r'(.*)', f'unit_hp({r_.c() if r_ else "LEADER"}) {"<=" if dead else ">"} 0')
            test = {'kind': 'alive', 'who': r_.c() if r_ else 'LEADER', 'name': mu.group(1).strip(), 'neg': dead}
        if not m and not mc:                         # a counter, the force, an item
            cond, test = condition(st, n, sc, ref, err)
            if cond: mc = re.match(r'(.*)', cond)
        if m or mc:
            kids, j = children(i)
            s = {'line': n, 'op': 'if', 'then': block(kids, 0, sc, ref, err, warn), 'else': []}
            if m:
                f = num(m.group(2), sc.defines)
                if f is None: err(n, f'not a flag: {m.group(2)}')
                s.update(neg=bool(m.group(1)), flag=f, flag_name=m.group(2),
                         test={'kind': 'flag', 'flag': f, 'name': m.group(2), 'neg': bool(m.group(1))})
            else:
                s.update(cond=mc.group(1), test=test)
            if j < len(lines) and lines[j][1] == ind0 and re.fullmatch(r'else\s*:', lines[j][2], re.I):
                i = j
                kids, j = children(i)
                s['else'] = block(kids, 0, sc, ref, err, warn)
            out.append(s); i = j; continue
        if re.fullmatch(r'else\s*:', st, re.I):
            err(n, "'else:' without an 'if'"); i += 1; continue
        m = re.fullmatch(r'ask(\s+.+?)?\s*:', st, re.I)
        if m:
            kids, j = children(i)
            who = ref(m.group(1), n) if m.group(1) else Ref('leader', 'LEADER', 'Leader')
            s = {'line': n, 'op': 'ask', 'who': who, 'yes': [], 'no': []}
            k = 0
            while k < len(kids):
                kn, kind_, kst = kids[k]
                if not kst: k += 1; continue
                mm = re.fullmatch(r'(yes|no)\s*:', kst, re.I)
                l = k + 1
                while l < len(kids) and (not kids[l][2] or kids[l][1] > kind_): l += 1
                if mm: s[mm.group(1).lower()] = block(kids[k + 1:l], 0, sc, ref, err, warn)
                else: err(kn, "under 'ask': 'yes:' and 'no:'")
                k = l
            out.append(s); i = j; continue
        if re.fullmatch(r'together\s*:', st, re.I):
            kids, j = children(i)
            s = {'line': n, 'op': 'together', 'steps': block(kids, 0, sc, ref, err, warn)}
            for k in s['steps']:
                if k['op'] not in ASYNC: err(k['line'], f"'{k['op']}' can't run together with others")
            out.append(s); i = j; continue
        if re.fullmatch(r'(yes|no)\s*:', st, re.I):
            err(n, f"'{st}' outside 'ask'"); i += 1; continue
        # ---- simple statements ----
        if st.startswith('$'):
            out.append({'line': n, 'op': 'c', 'code': st[1:].strip()}); i += 1; continue
        m = re.fullmatch(r'call\s+([A-Za-z_]\w*)', st)
        if m: out.append({'line': n, 'op': 'call', 'event': m.group(1)}); i += 1; continue
        if low == 'stop': out.append({'line': n, 'op': 'stop'}); i += 1; continue
        if st.startswith('['):
            if not st.endswith(']'): err(n, "a direction ends with ']'"); i += 1; continue
            s = direction(st[1:-1].strip(), n, sc, ref, err)
            if s: out.append(s)
            i += 1; continue
        m = re.fullmatch(r"([A-Za-z#][\w' #.-]*?)\s*(?:\(([^)]*)\))?\s*:\s*(.*)", st)
        if m and m.group(1).split()[0].lower() not in KEYWORDS:
            text = [m.group(3)] if m.group(3) else []
            j = i + 1
            while j < len(lines):
                jn, jind, jst = lines[j]
                if jst and jind > ind0: text.append(jst); j += 1; continue
                if not jst:                        # a blank line: a page break if the speech goes on
                    k = j
                    while k < len(lines) and not lines[k][2]: k += 1
                    if k < len(lines) and lines[k][1] > ind0: text.append(''); j = k; continue
                break
            who = ref(m.group(1), n, speech=True)
            optext = re.sub(r'at\s+(\d+)\s*,\s*(\d+)', r'at \1 \2', m.group(2) or '', flags=re.I)   # "at X,Y" is one option
            opts = [o.strip().lower() for o in optext.split(',') if o.strip()]
            s = {'line': n, 'op': 'say', 'who': who, 'text': text, 'face': None, 'side': None,
                 'offstage': 'offstage' in opts}
            cap = who is not None and who.kind == 'caption'
            if cap: s['caption'] = {'pos': 'top', 'frames': 120, 'stay': False}
            for o in opts:
                mm = re.fullmatch(r'face\s+(\S+)', o)
                mat = re.fullmatch(r'at\s+(\d+)\s+(\d+)', o) if cap else None          # the window's centre, in screen pixels
                if mat:
                    s['caption']['pos'] = 'at'; s['caption']['xy'] = [int(mat.group(1)), int(mat.group(2))]
                    if not (0 <= s['caption']['xy'][0] <= 320 and 0 <= s['caption']['xy'][1] <= 224): err(n, 'at X,Y: the screen is 320 x 224')
                elif cap and o in ('top', 'bottom', 'centre', 'center', 'middle'): s['caption']['pos'] = {'center': 'centre', 'middle': 'centre'}.get(o, o)
                elif cap and o == 'stay': s['caption']['stay'] = True
                elif cap and o.isdigit(): s['caption']['frames'] = int(o)
                elif mm:
                    s['face'] = num(mm.group(1), sc.defines)
                    if s['face'] is None: err(n, f'not a face id: {mm.group(1)}')
                elif o in ('left', 'right') and not cap: s['side'] = o
                elif o != 'offstage' or cap:
                    err(n, f"unknown option '{o}' (" + ('top, bottom, centre, at X,Y, N frames, stay' if cap else 'offstage, face N, left, right') + ')')
            s['shown'] = list(text)                    # as written (the editor's preview)
            s['text'], s['args'] = fill(text, n, sc, ref, err)
            if cap and '' in s['text']: err(n, 'a caption is one page (no blank line)')
            if not text: err(n, 'a message with no text')
            pages, cur = [], []
            for t in text + ['']:
                if t: cur.append(t)
                elif cur: pages.append(cur); cur = []
            for p in pages:
                if len(p) > 3: warn(n, f'a page of {len(p)} lines (the window shows 3)')
                for t in p:
                    plain = re.sub(r'\{[^}]*\}', '', t)
                    if len(plain) > 38: warn(n, f'a long line ({len(plain)} characters) may not fit the window')
            out.append(s); i = j; continue
        err(n, f"not a statement: {st}  (a message is 'Name: text', a direction '[...]')")
        i += 1
    return out


COMPARE = {'is': '==', 'is not': '!=', 'is at least': '>=', 'is at most': '<=', 'is more than': '>', 'is less than': '<',
           'is above': '>', 'is below': '<', '=': '==', '==': '==', '!=': '!=', '>=': '>=', '<=': '<=', '>': '>', '<': '<'}
CMP_RE = (r'(is\s+not|is\s+at\s+least|is\s+at\s+most|is\s+more\s+than|is\s+less\s+than|is\s+above|is\s+below|is|'
          r'==|!=|>=|<=|=|>|<)')


def condition(st, n, sc, ref, err):
    """an if line about a counter, the force or an item -> (C condition, test for the editor), or (None, None)"""
    m = re.fullmatch(r'if\s+([A-Za-z_]\w*)\s+(is\s+not|is\s+at\s+least|is\s+at\s+most|is\s+more\s+than|is\s+less\s+than|is|'
                     r'==|!=|>=|<=|=|>|<)\s+(\S+)\s*:', st, re.I)
    if m and m.group(1).lower() in sc.counters:
        v = num(m.group(3), sc.defines)
        if v is None: err(n, f'not a number: {m.group(3)}'); v = 0
        op = COMPARE[re.sub(r"\s+", " ", m.group(2).lower())]
        return (f'flagbyte_get(0x{sc.counters[m.group(1).lower()]:X}) {op} {v}',
                {'kind': 'counter', 'name': m.group(1), 'flag': sc.counters[m.group(1).lower()], 'cmp': op, 'value': v})
    m = re.fullmatch(r'if\s+(?:the\s+)?round\s+' + CMP_RE + r'\s+(\S+)\s*:', st, re.I)       # battles: the round (gs +0x11F)
    if m:
        v = num(m.group(2), sc.defines)
        if v is None: err(n, f'not a number: {m.group(2)}'); v = 0
        op = COMPARE[re.sub(r"\s+", " ", m.group(1).lower())]
        return f'GAME_STATE[0x11F] {op} {v}', {'kind': 'round', 'cmp': op, 'value': v}
    m = re.fullmatch(r"if\s+(.+?)'s\s+hp\s+" + CMP_RE + r'\s+(half|\S+)\s*:', st, re.I)     # a unit's HP (a number or half)
    if m:
        r_ = ref(m.group(1), n); u = r_.c() if r_ else 'LEADER'
        op = COMPARE[re.sub(r"\s+", " ", m.group(2).lower())]
        if m.group(3).lower() == 'half':
            cond = f'2 * unit_hp({u}) {op} sp_maxhp({u})'
        else:
            v = num(m.group(3), sc.defines)
            if v is None: err(n, f'not a number: {m.group(3)}'); v = 0
            cond = f'unit_hp({u}) {op} {v}'
        return cond, {'kind': 'hp', 'who': u, 'name': m.group(1).strip(), 'text': f"{m.group(1).strip()}'s HP {m.group(2).lower()} {m.group(3).lower()}"}
    m = re.fullmatch(r'if\s+(.+?)\s+is\s+(not\s+)?(?:at|within\s+(\d+)\s+(?:cells?\s+)?of)\s+' + XZ + r'\s*:', st, re.I)
    if m:                                            # where someone stands: a cell, or within N steps of it
        r_ = ref(m.group(1), n); u = r_.c() if r_ else 'LEADER'
        x_, z_ = int(float(m.group(4))), int(float(m.group(5))); rad = int(m.group(3) or 0)
        return (('!' if m.group(2) else '') + f'sp_near({u}, {x_}, {z_}, {rad})',
                {'kind': 'at', 'who': u, 'name': m.group(1).strip(), 'text': m.group(0)[3:-1].strip(), 'neg': bool(m.group(2))})
    m = re.fullmatch(r'if\s+(.+?)\s+is\s+(not\s+)?in\s+the\s+(force|reserve)\s*:', st, re.I)
    if m:
        c = char_c(ref(m.group(1), n), n, err)
        where = m.group(3).lower()
        test = f'in_force({c})' if where == 'force' else f'(force_of({c}) & 8)'
        return (('!' if m.group(2) else '') + test,
                {'kind': where, 'who': c, 'name': m.group(1).strip(), 'neg': bool(m.group(2))})
    m = re.fullmatch(r"if\s+(.+?)\s+(has|does\s+not\s+have|doesn't\s+have)\s+(?:the\s+|an?\s+)?(.+?)\s*:", st, re.I)
    if m:
        c = char_c(ref(m.group(1), n), n, err)
        it = item_id(m.group(3), n, sc, err)
        return (('' if m.group(2).lower() == 'has' else '!') + f'sp_has({c}, 0x{it:X})',
                {'kind': 'has', 'who': c, 'name': m.group(1).strip(), 'item': it, 'item_name': m.group(3).strip(),
                 'neg': m.group(2).lower() != 'has'})
    return None, None


def char_c(r, n, err):
    """a character's C id for the force, items and gifts: a character, the leader, an actor showing a character"""
    if r is None: return 'LEADER'
    if r.kind in ('char', 'leader', 'actor'): return r.c()
    if r.kind == 'scene' and r.sprite is not None and r.sprite <= 59: return str(r.sprite)
    err(n, f"{r.name} isn't a character (a room person can't be in the force or carry items)")
    return 'LEADER'


def item_id(v, n, sc, err):
    v = v.strip()
    x = num(v, sc.defines)
    if x is None: x = sc.items.get(v.lower())
    if x is None or not 0 < x < 0x200: err(n, f'not an item: {v} (an item number, a define or an item name)'); return 0
    return x


ARG_TYPES = {'item': (2, 0x14), 'class': (3, 0x13), 'spell': (4, 0x15), 'number': (5, 0x16), 'place': (6, 0x17)}


def fill(lines, n, sc, ref, err):
    """a message's placeholders -> (lines with the game's codes, [(C value, type)]): {leader}; a character's name
    ({Kate}: code 0x11, character + 1); {item X} / {class X} / {spell X} / {number X} / {place X}: codes 0x13-0x17,
    their value set before the message (msg_arg_set by type: one of each a message). {pause} and raw {XXXX} stay"""
    args, out = {}, []
    def one(m):
        t = m.group(1).strip()
        if re.fullmatch(r'[0-9A-Fa-f]{4}', t) or t.lower() == 'pause': return m.group(0)
        if t.lower() == 'leader': return '{0010}'
        mm = re.fullmatch(r'(item|class|spell|number|place)\s+(.+)', t, re.I)
        if mm:
            kind, v = mm.group(1).lower(), mm.group(2).strip()
            typ, code = ARG_TYPES[kind]
            if kind == 'number' and v.lower() == 'gold': val = 'GOLD'
            elif kind == 'number' and v.startswith('$'): val = v[1:].strip()
            else:
                x = num(v, sc.defines)
                if x is None and kind == 'item': x = sc.items.get(v.lower())
                if x is None: err(n, f'{{{t}}}: not a number' + (', a define or an item name' if kind == 'item' else ' or a define')); return ''
                val = f'0x{x:X}'
            if typ in args and args[typ] != val: err(n, f'{{{t}}}: one {kind} a message (the game keeps one value of each kind)')
            args[typ] = val
            return f'{{{code:04X}}}'
        r_ = ref(t, n)                                  # a character's name
        if r_ is not None and r_.kind == 'char' and 0 <= r_.value <= 126: return f'{{0011}}{{{r_.value + 1:04X}}}'
        if r_ is not None and r_.kind == 'scene' and r_.sprite is not None and r_.sprite <= 59: return f'{{0011}}{{{r_.sprite + 1:04X}}}'
        if r_ is not None: err(n, f'{{{t}}}: only a character\'s name can go in a line (not a room person\'s)')
        return ''
    for line in lines:
        out.append(re.sub(r'\{([^{}]+)\}', one, line))
    return out, sorted((v, t) for t, v in args.items())


# the emote balloons (X022 slot 95, icons 0-11; 12-15 repeat 0), seen in the game (scenes/test_emotes, 18 Oct 2026)
EMOTES = {'surprise': 0, '!': 0, 'sword': 1, 'shield': 2, 'flag': 3, 'heart': 4, 'love': 4, 'silence': 5, '...': 5,
          'idea': 6, 'bulb': 6, 'question': 7, '?': 7, 'sweat': 8, 'drop': 8, 'anger': 9, 'angry': 10, 'blush': 11}
QUIET = {'if', 'c', 'call', 'stop', 'flag', 'goto', 'wait', 'sound', 'fade_out', 'battle_end', 'counter', 'gold', 'take',
         'depot', 'heal', 'leave', 'room_music', 'camera_speed', 'ai_mode', 'hp', 'stat', 'status'}   # not shown: no cutscene start
X022_QUIET = {'wait', 'camera_speed'}             # quiet but X022's: in battles only inside a cutscene
GESTURES = {'look': 0, 'spin': 1, 'shrink': 2, 'grow': 3, 'rise': 4, 'sink': 5, 'drop': 6, 'land': 7}   # sp_gesture's kinds
ASYNC = {'walk', 'walk_by', 'walk_up', 'path', 'gesture', 'rig_eye', 'rig_look', 'camera_pan', 'camera_turn', 'camera_face', 'camera_tilt', 'emote', 'jolt', 'hop',
         'nod', 'shake', 'vanish', 'wait'}
XZ = r'(-?\d+(?:\.\d+)?)\s*,\s*(-?\d+(?:\.\d+)?)'


def direction(d, n, sc, ref, err):
    """one [direction] -> a step dict, or None"""
    low = d.lower()
    s = {'line': n, 'text': d}
    def nm(v, what='number'):
        r = num(v, sc.defines)
        if r is None: err(n, f'not a {what}: {v}')
        return r
    OVER = r'(?:\s+over\s+(\d+))?'
    def item(v): return item_id(v, n, sc, err)
    def char(v): return char_c(ref(v, n), n, err)
    # ---- the screen's and a sprite's colour
    m = re.fullmatch(r'screen\s+(?:tints?\s+|turns\s+)?(.+?)' + OVER, d, re.I)
    if m:
        v = m.group(1).strip().lower()
        rgb = SCREEN_TINTS.get(v)
        mm = re.fullmatch(r'(-?\d+)\s*,\s*(-?\d+)\s*,\s*(-?\d+)', v)
        if rgb is None and mm: rgb = tuple(int(x) for x in mm.groups())
        if rgb is None or any(not -255 <= c <= 255 for c in rgb):
            err(n, f'screen tint {v}: ' + ', '.join(SCREEN_TINTS) + ' or R,G,B (-255..255 each)'); rgb = (0, 0, 0)
        return dict(s, op='screen_tint', rgb=list(rgb), frames=int(m.group(2)) if m.group(2) else 0)
    m = re.fullmatch(r'(.+?)\s+(?:tints|tint|is\s+tinted)\s+(.+)', d, re.I)
    if m and not low.startswith('screen'):
        v = m.group(2).strip().lower()
        c = ACTOR_TINTS.get(v)
        mm = re.fullmatch(r'(\d+)\s*,\s*(\d+)\s*,\s*(\d+)', v)
        if c is None and mm and all(int(x) <= 31 for x in mm.groups()):
            r_, g_, b_ = (int(x) for x in mm.groups()); c = b_ << 10 | g_ << 5 | r_
        if c is None and re.fullmatch(r'0x[0-9a-f]{1,4}', v) and int(v, 16) < 0x8000: c = int(v, 16)
        if c is None: err(n, f'tints {v}: ' + ', '.join(ACTOR_TINTS) + ', R,G,B (0-31 each, 16 = as it is) or an RGB555 number'); c = 0x4210
        return dict(s, op='tint', a=ref(m.group(1), n), color=c)
    # ---- the camera rig: an eye and a look-at point moved separately
    m = re.fullmatch(r'camera\s+(flies|fly|is|moves|move)\s+(?:to|at)\s+' + XZ + r'(?:\s+height\s+(-?\d+(?:\.\d+)?))?' + OVER, d, re.I)
    if m:
        verb = m.group(1).lower()
        frames = int(m.group(5)) if m.group(5) else (0 if verb == 'is' else 60)
        return dict(s, op='rig_eye', x=float(m.group(2)), z=float(m.group(3)), h=float(m.group(4) or 4), frames=frames)
    m = re.fullmatch(r'camera\s+looks?\s+at\s+' + XZ + r'(?:\s+height\s+(-?\d+(?:\.\d+)?))?' + OVER, d, re.I)
    if m: return dict(s, op='rig_look', x=float(m.group(1)), z=float(m.group(2)), h=float(m.group(3) or 0), frames=int(m.group(4) or 0))
    m = re.fullmatch(r'camera\s+looks?\s+at\s+(.+)', d, re.I)
    if m: return dict(s, op='rig_follow', a=ref(m.group(1), n))
    if re.fullmatch(r'camera\s+rig\s+off|camera\s+back', d, re.I): return dict(s, op='rig_off')
    m = re.fullmatch(r'camera\s+speed\s+(slow|normal|fast|\d+(?:\.\d+)?)', d, re.I)
    if m:
        v = m.group(1).lower()
        return dict(s, op='camera_speed', speed=None if v == 'normal' else CAMERA_SPEEDS.get(v) or float(v))
    # ---- story state: counters, gold, items, the force
    m = re.fullmatch(r'(add|subtract)\s+(\S+)\s+(?:to|from)\s+([A-Za-z_]\w*)', d, re.I)
    if m and m.group(3).lower() in sc.counters:
        v = nm(m.group(2)) or 0
        return dict(s, op='counter', flag=sc.counters[m.group(3).lower()], name=m.group(3), add=v if m.group(1).lower() == 'add' else -v)
    m = re.fullmatch(r'set\s+([A-Za-z_]\w*)\s+to\s+(\S+)', d, re.I)
    if m and m.group(1).lower() in sc.counters:
        v = nm(m.group(2)) or 0
        if not 0 <= v <= 255: err(n, f'a counter holds 0..255, not {v}')
        return dict(s, op='counter', flag=sc.counters[m.group(1).lower()], name=m.group(1), value=v & 0xFF)
    m = re.fullmatch(r'(give|take)\s+(\S+)\s+gold', d, re.I)
    if m:
        v = nm(m.group(2)) or 0
        return dict(s, op='gold', add=v if m.group(1).lower() == 'give' else -v)
    m = re.fullmatch(r'give\s+(?:item\s+)?(.+?)\s+to\s+(.+)', d, re.I)
    if m: return dict(s, op='give_to', item=item(m.group(1)), item_name=m.group(1).strip(), a=ref(m.group(2), n), chr=char(m.group(2)))
    m = re.fullmatch(r'take\s+(?:item\s+)?(.+?)\s+from\s+(.+)', d, re.I)
    if m: return dict(s, op='take', item=item(m.group(1)), item_name=m.group(1).strip(), a=ref(m.group(2), n), chr=char(m.group(2)))
    m = re.fullmatch(r'send\s+(?:item\s+)?(.+?)\s+to\s+(?:the\s+)?(?:storage|depot)', d, re.I)
    if m: return dict(s, op='depot', item=item(m.group(1)), item_name=m.group(1).strip())
    # ---- the base room's own events (its talk table: a church counter, an HQ advisor, a person's line)
    m = re.fullmatch(r'room\s+event\s+(talk|examine|step)\s+(?:to\s+|with\s+)?(\S+)', d, re.I)
    if m: return dict(s, op='room_event', kind=m.group(1).lower(), id=nm(m.group(2)) or 0)
    # ---- the blacksmith (X027): rare materials into equipment, tempering
    m = re.fullmatch(r'(.+?)\s+opens?\s+(?:the\s+|a\s+|his\s+|her\s+|their\s+)?(?:forge|smithy|blacksmith)\b(.*)', d, re.I)
    if m:
        rest, greet, face = m.group(2).strip(), None, -1
        g = re.search(r',?\s*greeting\s+"([^"]*)"\s*$', rest, re.I)
        if g: greet, rest = g.group(1), rest[:g.start()].strip()
        f = re.fullmatch(r',?\s*(?:with\s+)?face\s+(\S+)', rest, re.I)
        if f: face, rest = nm(f.group(1), 'face') or 0, ''
        if rest: err(n, 'the forge: [Smith opens the forge], and optionally , face 0x118 and , greeting "..."')
        return dict(s, op='forge', a=ref(m.group(1), n), greet=greet, face=face)
    # ---- shops (X023): the keeper's portrait, buy / sell / repair / deals with the game's own lines
    m = re.fullmatch(r'(.+?)\s+opens?\s+(?:the\s+|a\s+|an\s+|his\s+|her\s+|their\s+)?(weapon|item)\s+shop\b(.*)', d, re.I)
    if m:
        kind, rest, greet = m.group(2).lower(), m.group(3).strip(), None
        g = re.search(r',?\s*greeting\s+"([^"]*)"\s*$', rest, re.I)
        if g: greet, rest = g.group(1), rest[:g.start()].strip()
        shop, items = None, None
        mm = re.fullmatch(r'(0x[0-9a-f]+|\d+)?\s*(?::\s*(.*))?', rest, re.I)
        if not mm:
            err(n, 'a shop: [Keeper opens the weapon shop 6], [Keeper opens an item shop: Medical Herb, Antidote], '
                   'and optionally , greeting "..."')
        else:
            if mm.group(1): shop = nm(mm.group(1))
            if mm.group(2) is not None:
                items = [item(v) for v in mm.group(2).split(',') if v.strip()]
                if not items: err(n, 'a shop with a list needs at least one item')
                if len(items) > 30: err(n, f'a shop holds up to 30 items, not {len(items)}')
        lo, hi = (1, 20) if kind == 'weapon' else (101, 120)
        if shop is None: shop = hi if items else lo + 5
        if not lo <= shop <= hi: err(n, f'{kind} shops are {lo}-{hi} (S3: weapons 4-13, items 101-113), not {shop}')
        return dict(s, op='shop', a=ref(m.group(1), n), kind=kind, shop=shop, items=items, greet=greet)
    m = re.fullmatch(r'(.+?)\s+(?:leaves|leave)\s+the\s+force', d, re.I)
    if m: return dict(s, op='leave', a=ref(m.group(1), n), chr=char(m.group(1)))
    if re.fullmatch(r'heal\s+(?:the\s+)?force', d, re.I): return dict(s, op='heal')
    if re.fullmatch(r'(?:room|scene)\s+music|music\s+back', d, re.I): return dict(s, op='room_music')
    # ---- a unit's HP (battles, or a character's record anywhere)
    m = re.fullmatch(r'(.+?)\s+(?:heals|heal)(?:\s+fully)?', d, re.I)
    if m and not low.startswith(('camera', 'heal ')): return dict(s, op='hp', a=ref(m.group(1), n), mode='full')
    m = re.fullmatch(r"set\s+(.+?)'s\s+hp\s+to\s+(\S+)", d, re.I)
    if m: return dict(s, op='hp', a=ref(m.group(1), n), mode='set', value=nm(m.group(2)) or 1)
    m = re.fullmatch(r'(.+?)\s+(loses|lose|gains|gain)\s+(\S+)\s+hp', d, re.I)
    if m:
        v = nm(m.group(3)) or 0
        return dict(s, op='hp', a=ref(m.group(1), n), mode='add', value=-v if m.group(2).lower().startswith('lose') else v)
    # ---- a unit's attack, defence, agility (base +0x14.. and current +0x85.., together)
    STATS = {'attack': 0, 'defence': 1, 'defense': 1, 'agility': 2, 'move': 3, 'luck': 4}
    m = re.fullmatch(r'(.+?)\s+(gains|gain|loses|lose)\s+(\S+)\s+(attack|defence|defense|agility|move|luck)', d, re.I)
    if m:
        v = nm(m.group(3)) or 0
        return dict(s, op='stat', a=ref(m.group(1), n), stat=STATS[m.group(4).lower()], add=1, value=-v if m.group(2).lower().startswith('lose') else v)
    m = re.fullmatch(r"set\s+(.+?)'s\s+(attack|defence|defense|agility|move|luck)\s+to\s+(\S+)", d, re.I)
    if m: return dict(s, op='stat', a=ref(m.group(1), n), stat=STATS[m.group(2).lower()], add=0, value=nm(m.group(3)) or 0)
    # ---- statuses (record +0x9E sleep, +0x9F confusion, +0xA1 silence, +0xA2 paralysis, +0xA3 poison; docs/ENGINE_NOTES.md)
    m = re.fullmatch(r'(.+?)\s+(?:falls|fall)\s+asleep', d, re.I)
    if m: return dict(s, op='status', a=ref(m.group(1), n), off=0x9E, value=3)
    m = re.fullmatch(r'(.+?)\s+(?:is|are)\s+(poisoned|confused|silenced|paralysed|paralyzed|cured)', d, re.I)
    if m:
        k = m.group(2).lower()
        if k == 'cured': return dict(s, op='status', a=ref(m.group(1), n), off=0, value=0)
        off, val = {'poisoned': (0xA3, 1), 'confused': (0x9F, 3), 'silenced': (0xA1, 3)}.get(k, (0xA2, 1))
        return dict(s, op='status', a=ref(m.group(1), n), off=off, value=val)
    # ---- battles: a reserve monster comes in (scene.json slot "reserve")
    m = re.fullmatch(r'(.+?)\s+(?:arrives|arrive|comes\s+in|come\s+in)', d, re.I)
    if m and not low.startswith('camera'): return dict(s, op='arrive', a=ref(m.group(1), n))
    # ---- battle AI: a unit's mode (its placement slot's orders 0-3, or 15: attack freely)
    m = re.fullmatch(r'(.+?)\s+(?:attacks|attack)(?:\s+freely)?', d, re.I)
    if m and not low.startswith('camera'): return dict(s, op='ai_mode', a=ref(m.group(1), n), mode=15)
    m = re.fullmatch(r'(.+?)\s+(?:takes|take|follows|follow)\s+orders?\s+(\d+)', d, re.I)
    if m:
        md = int(m.group(2))
        if md > 3: err(n, 'orders 0-3 (a placement slot has four)')
        return dict(s, op='ai_mode', a=ref(m.group(1), n), mode=md & 3)
    # ---- people
    m = re.fullmatch(r'(.+?)\s+(walks|walk|runs|run)\s+along\s+((?:-?\d+(?:\.\d+)?\s*,\s*-?\d+(?:\.\d+)?[\s,]*)+)', d, re.I)
    if m:
        pts = [[float(a_), float(b_)] for a_, b_ in re.findall(r'(-?\d+(?:\.\d+)?)\s*,\s*(-?\d+(?:\.\d+)?)', m.group(3))]
        if len(pts) > 24: err(n, 'a path of 24 points at most')
        sc.nscripts += 1
        return dict(s, op='path', a=ref(m.group(1), n), run=m.group(2).lower().startswith('run'), points=pts[:24], pid=sc.nscripts)
    m = re.fullmatch(r'(.+?)\s+(looks?\s+around|spins?|shrinks?(?:\s+away)?|grows?(?:\s+in)?)', d, re.I)
    if m and not low.startswith('camera'):
        v = m.group(2).lower()
        kind = 'look' if v.startswith('look') else 'spin' if v.startswith('spin') else 'shrink' if v.startswith('shrink') else 'grow'
        sc.nscripts += 1
        return dict(s, op='gesture', a=ref(m.group(1), n), kind=kind, pid=sc.nscripts)
    m = re.fullmatch(r'(.+?)\s+(rises|rise|sinks|sink)(?:\s+(\d+(?:\.\d+)?))?', d, re.I)
    if m and not low.startswith('camera'):
        cells = float(m.group(3) or 1)
        if not 0 < cells <= 16: err(n, 'rises / sinks 0..16 cells')
        sc.nscripts += 1
        return dict(s, op='gesture', a=ref(m.group(1), n), kind='rise' if m.group(2).lower().startswith('rise') else 'sink',
                    frames=max(1, int(round(cells * 16))), pid=sc.nscripts)
    m = re.fullmatch(r'(.+?)\s+(leaps|leap|jumps|jump|is\s+thrown|are\s+thrown)\s+to\s+' + XZ, d, re.I)
    if m:
        sc.nscripts += 1
        return dict(s, op='gesture', a=ref(m.group(1), n), kind='leap', x=float(m.group(3)), z=float(m.group(4)),
                    spin='thrown' in m.group(2).lower(), pid=sc.nscripts)
    m = re.fullmatch(r'(.+?)\s+(?:lands|land)', d, re.I)
    if m and not low.startswith('camera'):
        sc.nscripts += 1
        return dict(s, op='gesture', a=ref(m.group(1), n), kind='land', pid=sc.nscripts)
    m = re.fullmatch(r'(.+?)\s+(?:drops|drop)\s+in(?:\s+at\s+' + XZ + ')?', d, re.I)
    if m:
        sc.nscripts += 1
        st_ = dict(s, op='gesture', a=ref(m.group(1), n), kind='drop', pid=sc.nscripts)
        if m.group(2) is not None: st_.update(x=float(m.group(2)), z=float(m.group(3)))
        return st_
    m = re.fullmatch(r'(.+?)\s+(walks|walk|runs|run)\s+to\s+' + XZ, d, re.I)
    if m:
        return dict(s, op='walk', a=ref(m.group(1), n), run=m.group(2).lower().startswith('run'),
                    x=float(m.group(3)), z=float(m.group(4)))
    m = re.fullmatch(r'(.+?)\s+(walks|walk|runs|run)\s+by\s+' + XZ, d, re.I)
    if m:
        return dict(s, op='walk_by', a=ref(m.group(1), n), run=m.group(2).lower().startswith('run'),
                    dx=float(m.group(3)), dz=float(m.group(4)))
    m = re.fullmatch(r'(.+?)\s+(walks|walk|runs|run)\s+up\s+to\s+(.+)', d, re.I)
    if m:
        return dict(s, op='walk_up', a=ref(m.group(1), n), run=m.group(2).lower().startswith('run'),
                    b=ref(m.group(3), n))
    m = re.fullmatch(r'(.+?)\s+and\s+(.+?)\s+face each other', d, re.I)
    if m: return dict(s, op='face_each', a=ref(m.group(1), n), b=ref(m.group(2), n))
    m = None if low.startswith('camera ') else re.fullmatch(r'(.+?)\s+(?:turns|turn)\s+to\s+(.+)', d, re.I)
    if m:
        if m.group(2).lower() in DIRS: return dict(s, op='face', a=ref(m.group(1), n), angle=DIRS[m.group(2).lower()])
        return dict(s, op='turn', a=ref(m.group(1), n), b=ref(m.group(2), n))
    m = None if low.startswith('camera ') else re.fullmatch(r'(.+?)\s+(?:faces|face)\s+(\S+)', d, re.I)
    if m:
        ang = DIRS.get(m.group(2).lower())
        if ang is None: ang = nm(m.group(2), 'direction (north, east, south, west or an angle)')
        return dict(s, op='face', a=ref(m.group(1), n), angle=ang)
    m = re.fullmatch(r"(.+?)\s+(nods|nod|shakes (?:his |her |its |their )?head|hops|hop|jumps|jump|jolts|jolt|"
                     r"vanishes|vanish|disappears|disappear)", d, re.I)
    if m:
        v = m.group(2).lower()
        op = ('nod' if v.startswith('nod') else 'shake' if v.startswith('shake') else 'hop' if v.startswith('hop')
              else 'jump' if v.startswith('jump') else 'jolt' if v.startswith('jolt') else 'vanish'
              if v.startswith('vanish') else 'hide')
        if op == 'jump': return dict(s, op='hop', a=ref(m.group(1), n), h=2)
        return dict(s, op=op, a=ref(m.group(1), n), **({'h': 1} if op == 'hop' else {}))
    m = re.fullmatch(r'(.+?)\s+(?:appears|appear|stands|stand|is)\s+at\s+' + XZ + r'(?:\s*,?\s+facing\s+(\S+))?', d, re.I)
    if m:
        st_ = dict(s, op='appear', a=ref(m.group(1), n), x=float(m.group(2)), z=float(m.group(3)))
        if m.group(4):
            ang = DIRS.get(m.group(4).lower())
            st_['angle'] = ang if ang is not None else nm(m.group(4), 'direction (north, east, south, west or an angle)')
        return st_
    m = re.fullmatch(r'(.+?)\s+(?:emotes|emote)\s+(\S+)', d, re.I)
    if m:
        icon = EMOTES.get(m.group(2).lower())
        return dict(s, op='emote', a=ref(m.group(1), n), icon=icon if icon is not None else nm(m.group(2), 'known emote (a number or surprise, sword, shield, flag, heart, silence, idea, question, sweat, anger, angry, blush)'))
    m = re.fullmatch(r'(.+?)\s+anim\s+(\S+)', d, re.I)
    if m: return dict(s, op='anim', a=ref(m.group(1), n), anim=nm(m.group(2), 'animation number'))
    m = re.fullmatch(r'(.+?)\s+speed\s+(slow|normal|fast)', d, re.I)
    if m: return dict(s, op='speed', a=ref(m.group(1), n), speed=m.group(2).lower())
    m = re.fullmatch(r'(.+?)\s+(?:joins|join)(?:\s+at\s+level\s+(\S+))?', d, re.I)
    if m and not low.startswith(('camera', 'set ', 'clear ')):
        a = ref(m.group(1), n)
        if a and a.kind == 'scene':                # an actor showing a character (sprite 0-59) joins as it
            if a.sprite is None or a.sprite > 59: err(n, f"{a.name} isn't a character (its sprite isn't 0-59)")
            else: a = Ref('char', a.sprite, a.name)
        return dict(s, op='join', a=a, chr=a.c() if a else 'LEADER', level=nm(m.group(2)) if m.group(2) else 1)
    m = re.fullmatch(r'camera\s+follows\s+(.+)', d, re.I)
    if m: return dict(s, op='camera_follow', a=ref(m.group(1), n), smooth=1)
    m = re.fullmatch(r'camera\s+snaps\s+to\s+(.+)', d, re.I)
    if m: return dict(s, op='camera_follow', a=ref(m.group(1), n), smooth=0)
    m = re.fullmatch(r'camera\s+pans\s+to\s+' + XZ + OVER, d, re.I)
    if m: return dict(s, op='camera_pan', x=float(m.group(1)), z=float(m.group(2)), over=int(m.group(3)) if m.group(3) else None)
    m = re.fullmatch(r'camera\s+turns\s+(-?\d+)' + OVER, d, re.I)
    if m: return dict(s, op='camera_turn', deg=int(m.group(1)), frames=int(m.group(2) or 40))
    m = re.fullmatch(r'camera\s+(?:faces|turns\s+to)\s+(north|east|south|west|-?\d+)' + OVER, d, re.I)
    if m:
        v = m.group(1).lower()
        deg = {'north': 0, 'east': 90, 'south': 180, 'west': 270}.get(v, None)
        return dict(s, op='camera_face', deg=int(v) % 360 if deg is None else deg, frames=int(m.group(2) or 40))
    m = re.fullmatch(r'camera\s+tilts\s+(up|down)\s+(\d+)' + OVER, d, re.I)
    if m: return dict(s, op='camera_tilt', deg=int(m.group(2)) * (1 if m.group(1).lower() == 'up' else -1), frames=int(m.group(3) or 30))
    m = re.fullmatch(r'camera\s+zooms\s+to\s+(\d+(?:\.\d+)?)' + OVER, d, re.I)
    if m:
        cells = float(m.group(1))
        if not 2 <= cells <= 64: err(n, 'camera zooms to 2..64 cells (16 is the normal view)')
        return dict(s, op='camera_zoom', cells=cells, frames=int(m.group(2) or 30))
    m = re.fullmatch(r'camera\s+shakes(?:\s+(\d+))?', d, re.I)
    if m: return dict(s, op='camera_shake', amp=int(m.group(1) or 3))
    if re.fullmatch(r'camera\s+stops\s+shaking', d, re.I): return dict(s, op='camera_shake', amp=0)
    m = re.fullmatch(r'wait\s+(\S+)', d, re.I)
    if m: return dict(s, op='wait', frames=nm(m.group(1)))
    if re.fullmatch(r'close\s+captions?', d, re.I): return dict(s, op='close_captions')
    if re.fullmatch(r'hide\s+portraits', d, re.I): return dict(s, op='hide_portraits')
    m = re.fullmatch(r'(show|hide)\s+portrait\s+(.+?)(?:\s+(left|right|centre|center|middle))?', d, re.I)
    if m:
        r_ = ref(m.group(2), n)
        pos = {'center': 'centre', 'middle': 'centre'}.get((m.group(3) or 'left').lower(), (m.group(3) or 'left').lower())
        return dict(s, op='portrait', show=m.group(1).lower() == 'show', a=r_, pos=pos)
    m = re.fullmatch(r'the\s+battle\s+is\s+(won|lost)', d, re.I)
    if m: return dict(s, op='battle_end', result=1 if m.group(1).lower() == 'won' else 2)
    if low in ('fade in', 'fade out', 'flash'): return dict(s, op=low.replace(' ', '_'))
    if low == 'complete save': return dict(s, op='complete_save')
    m = re.fullmatch(r'(music|sound)\s+(\S+)', d, re.I)
    if m: return dict(s, op='sound', id=nm(m.group(2)), music=m.group(1).lower() == 'music')
    m = re.fullmatch(r'give\s+(?:item\s+)?(.+)', d, re.I)
    if m: return dict(s, op='give', item=item(m.group(1)), item_name=m.group(1).strip())
    m = re.fullmatch(r'(set|clear)\s+flag\s+(\S+)', d, re.I)
    if m: return dict(s, op='flag', set=m.group(1).lower() == 'set', flag=nm(m.group(2), 'flag'), flag_name=m.group(2))
    m = re.fullmatch(r'go\s+to\s+scene\s+(\S+)\s+entry\s+(\S+)', d, re.I)
    if m: return dict(s, op='goto', scene=nm(m.group(1), 'scene'), entry=nm(m.group(2), 'entry'))
    err(n, f'unknown direction: [{d}]')
    return None


# ---------------------------------------------------------------------------------------------------
# C

PRELUDE = r'''
/* screenplay helpers */
#ifndef SP_BATTLE
#define SP_BATTLE 0
#endif
static void sp_sync(int a) { if (SP_BATTLE) CALL1(X022(96), a); }   /* battles: the unit's cell from its actor */
/* someone within r steps of cell (x, z): in a battle the unit's cell (record +0x7C / +0x7E, on the field), else the
 * actor's position (32 units a cell) */
static int sp_near(int a, int x, int z, int r)
{
    int ax, az, d;
    if (SP_BATTLE) {
        u8 *u = unit(a);
        if (!u || !u[0x99]) return 0;
        ax = u[0x7C]; az = u[0x7E];
    } else {
        u8 *o = actor_get(a);
        ax = *(volatile fixed *)(o + 12) >> 21; az = *(volatile fixed *)(o + 20) >> 21;
    }
    d = (ax > x ? ax - x : x - ax) + (az > z ? az - z : z - az);
    return d <= r;
}
/* a unit's HP (record +0x82; max +0x10): set within 1..max (a script doesn't bring a unit down), or HP and MP full */
static int sp_maxhp(int u) { u8 *r = unit(u); return r ? (r[0x10] << 8 | r[0x11]) : 0; }
static void sp_hp(int u, int v)
{
    u8 *r = unit(u);
    int m = sp_maxhp(u);
    if (!r) return;
    if (v > m) v = m;
    if (v < 1) v = 1;
    r[0x82] = v >> 8; r[0x83] = v;
}
/* HP and MP full: max MP is the byte +0x12 (+0x13 is the level), MP the byte +0x84 (+0x85 is the current attack) */
static void sp_full(int u) { u8 *r = unit(u); if (r) { sp_hp(u, sp_maxhp(u)); r[0x84] = r[0x12]; } }
/* a status byte (+0x9E sleep turns, +0x9F confusion, +0xA1 silence, +0xA2 paralysis, +0xA3 poison), or off = 0: all
 * cured (+0x9B..+0xA4 and +0xA6..+0xA9 cleared, as X012's unit_clear_status) */
static void sp_status(int u, int off, int v)
{
    u8 *r = unit(u);
    int i;
    if (!r) return;
    if (off) { r[off] = v; return; }
    for (i = 0x9B; i <= 0xA9; i++) if (i != 0xA5) r[i] = 0;
}
/* attack (k 0), defence (1), agility (2), move (3), luck (4): the base (+0x14 + k) and the current value (+0x85 + k,
 * with equipment and statuses: the turn order reads +0x87, movement +0x88) change together, kept to 0..250 (move
 * 0..15) */
static void sp_stat(int u, int k, int v, int add)
{
    u8 *r = unit(u);
    int b, c, top = k == 3 ? 15 : 250;
    if (!r) return;
    b = add ? r[0x14 + k] + v : v;
    c = r[0x85 + k] + (b - r[0x14 + k]);
    r[0x14 + k] = b < 0 ? 0 : b > top ? top : b;
    r[0x85 + k] = c < 0 ? 0 : c > top ? top : c;
}
/* battles: a reserve unit (scene.json slot "reserve": group 2, +0x98 = table | 0x80) comes onto the field on its slot's
 * cell, as X012 export 25 does for S3's reinforcements (+0x98 the active group, +0x99 on the field, +0xA5 waits a
 * turn), then shows itself (X007 export 16) */
static void sp_bring_in(int a)
{
    u8 *r = unit(a);
    int g = GAME_STATE[0x101];
    if (!r || !(r[0x98] & 0x80)) return;                     /* not a waiting reserve (+0x98 has the reserve bit) */
    if (g == 4) g = GAME_STATE[0x102];
    r[0x98] = g; r[0x99] = 1; r[0xA5] = 1;
    unit_appear(a);
}
static fixed sp_x(int a) { return *(volatile fixed *)(actor_get(a) + 12); }
static fixed sp_z(int a) { return *(volatile fixed *)(actor_get(a) + 20); }
static void sp_walk(int a, fixed x, fixed z, int run)
{
    if (run) actor_set_speed(a, 0x40000, 0x20000);
    actor_set_anim(a, ANIM_WALK);
    actor_walk_start(a, x, z);
}
static void sp_arrive(int a, int run)
{
    actor_wait_move(a);
    actor_set_anim(a, ANIM_IDLE);
    if (run) actor_set_speed(a, 0x20000, 0x10000);
}
/* a character's lines: by the leader on the map when they lead, else offstage with their portrait */
static void sp_cam_pan(fixed x, fixed z, int frames)        /* a timed pan: stop following, then move */
{
    u8 *c = camera_obj();
    camera_move(-1, -1, -1, 0);
    obj_move_frames(c, x, *(volatile fixed *)(c + 16), z, (frames + 1) >> 1);   /* objects tick 30 times a second */
}
static void sp_cam_zoom(fixed dist, int frames)             /* ease the view distance to `dist` (cells << 21) */
{
    volatile fixed *d = (volatile fixed *)(CAM_VIEW + 4);
    while (frames-- > 0) { *d += (-dist - *d) >> 3; wait_frames(1); }
    *d = -dist;
}
static void sp_say_char(int c, u32 first, int n)
{
    if (c == LEADER) say_lines(LEADER, first, n);
    else say_face_lines(NOBODY, char_face(c), first, n);
}
/* object scripts (X005's VM, docs/SCENE_API.md): word ops, jumps by word index. A's height (+16) */
static fixed sp_y(int a) { return *(volatile fixed *)(actor_get(a) + 16); }
/* a person's own script (idle, wandering) before the event's first move of them, given back when the event ends
 * (X005 slot 5 obj_set_script); the leader's control comes back with cutscene_end */
static const u32 *sp_idle[0xC0];
static void sp_keep_idle(int a)
{
    if (a >= 0 && a < 0xC0 && a != LEADER && !sp_idle[a]) sp_idle[a] = *(const u32 *volatile *)actor_get(a);
}
static void sp_restore_idle(void)
{
    int i;
    for (i = 0; i < 0xC0; i++)
        if (sp_idle[i]) { ((void (*)(u8 *, const u32 *))X005(5))(actor_get(i), sp_idle[i]); sp_idle[i] = 0; }
}
static void sp_wait_script(int a)                           /* until the script reaches END (30 s at most) */
{
    int n;
    for (n = 0; n < 1800; n++) {
        u8 *o = actor_get(a);
        const u32 *w = *(const u32 *volatile *)o;
        if (!w || w[*(volatile s16 *)(o + 4)] == 16) break;
        wait_frames(1);
    }
}
/* [A walks along X,Z ...]: moves at A's height (as actor_walk_to), the walk animation, idle at the end */
static void sp_path(u32 *w, int a, const s32 *xz, int n, int run)
{
    fixed y = sp_y(a);
    int i, k = 0;
    sp_keep_idle(a);
    if (run) { w[k++] = 21; w[k++] = 15; w[k++] = 0x40000; w[k++] = 21; w[k++] = 16; w[k++] = 0x20000; }
    w[k++] = 28; w[k++] = ANIM_WALK;
    for (i = 0; i < n; i++) { w[k++] = 3; w[k++] = xz[2 * i]; w[k++] = y; w[k++] = xz[2 * i + 1]; w[k++] = 1; }
    w[k++] = 28; w[k++] = ANIM_IDLE;
    if (run) { w[k++] = 21; w[k++] = 15; w[k++] = 0x20000; w[k++] = 21; w[k++] = 16; w[k++] = 0x10000; }
    w[k++] = 16;
    actor_run_script(a, w);
}
/* fields f..f+nf-1 (op 22 ADD) change by d every frame for n frames (op 12 LOOP); a height change clears the
 * height target each frame (as S3's own jumps), so nothing pulls it back */
static int sp_ramp(u32 *w, int k, int f, int nf, s32 d, int n)
{
    int at = k, i;
    for (i = 0; i < nf; i++) { w[k++] = 22; w[k++] = f + i; w[k++] = d; }
    if (f == 6) { w[k++] = 21; w[k++] = 18; w[k++] = 0x80000000; }
    w[k++] = 0; w[k++] = 1; w[k++] = 12; w[k++] = n; w[k++] = at;
    return k;
}
/* a move that counts height, as S3's own climbs (field 26 = 0, MOVETO, WAIT_MOVE) at `speed`, then the usual speed */
static int sp_lift(u32 *w, int k, u8 *o, fixed y, fixed speed)
{
    w[k++] = 21; w[k++] = 26; w[k++] = 0;
    w[k++] = 21; w[k++] = 15; w[k++] = speed; w[k++] = 21; w[k++] = 16; w[k++] = speed >> 1;
    w[k++] = 3; w[k++] = *(volatile fixed *)(o + 12); w[k++] = y; w[k++] = *(volatile fixed *)(o + 20); w[k++] = 1;
    w[k++] = 2; w[k++] = *(volatile fixed *)(o + 12); w[k++] = y; w[k++] = *(volatile fixed *)(o + 20);   /* exactly there */
    w[k++] = 21; w[k++] = 15; w[k++] = 0x20000; w[k++] = 21; w[k++] = 16; w[k++] = 0x10000;
    return k;
}
static fixed sp_ground[0xC0];                              /* an actor's ground height while it is off the ground */
static u8 sp_aloft[0xC0];
/* gestures as S3's scenes script them: 0 looks around (45 degrees one way, 90 back, 45 again), 1 spins (two turns),
 * 2 shrinks away, 3 grows from nothing, 4 rises / 5 sinks n x 2 units (it stays there), 6 drops in from 240 above,
 * 7 lands (back to the height it rose from) */
static void sp_gesture(u32 *w, int a, int kind, int n)
{
    int k = 0, i = a & 0xFF;
    u8 *o = actor_get(a);
    sp_keep_idle(a);
    fixed y = *(volatile fixed *)(o + 16), g = i < 0xC0 && sp_aloft[i] ? sp_ground[i] : y;
    if (kind == 0) {
        k = sp_ramp(w, k, 3, 1, 0x200, 16); w[k++] = 0; w[k++] = 20;
        k = sp_ramp(w, k, 3, 1, -0x400, 16); w[k++] = 0; w[k++] = 20;
        k = sp_ramp(w, k, 3, 1, 0x200, 16);
    } else if (kind == 1) k = sp_ramp(w, k, 3, 1, 0x1000, 32);
    else if (kind == 2) k = sp_ramp(w, k, 9, 3, -0x1000, 16);
    else if (kind == 3) {
        *(volatile fixed *)(o + 0x1C) = *(volatile fixed *)(o + 0x20) = *(volatile fixed *)(o + 0x24) = 0;
        k = sp_ramp(w, k, 9, 3, 0x1000, 16);
    } else if (kind == 4 || kind == 5) {                     /* off the ground: it stays at that height until it */
        if (i < 0xC0 && !sp_aloft[i]) { sp_aloft[i] = 1; sp_ground[i] = y; }     /* sinks, lands or drops in */
        k = sp_lift(w, k, o, y + (kind == 4 ? -n : n) * 0x20000, 0x20000);
    } else if (kind == 6 || kind == 7) {                      /* drops in from above / lands: down to the ground */
        if (kind == 6) *(volatile fixed *)(o + 16) = g - (240 << 16);
        k = sp_lift(w, k, o, g, kind == 6 ? 0x80000 : 0x20000);
        w[k++] = 21; w[k++] = 26; w[k++] = 3;                 /* on the ground again */
        if (i < 0xC0) sp_aloft[i] = 0;
    }
    w[k++] = 16;
    actor_run_script(a, w);
}
/* [A leaps to X,Z]: an arc to the cell, 8 straight moves through points of a parabola as high as a cell plus a quarter
 * of the distance, height counted (field 26 = 0, as sp_lift), not eased (field 29 = 1), about 16 script steps */
static void sp_leap(u32 *w, int a, fixed tx, fixed tz, int spin)
{
    u8 *o = actor_get(a);
    fixed x0 = *(volatile fixed *)(o + 12), y0 = *(volatile fixed *)(o + 16), z0 = *(volatile fixed *)(o + 20);
    fixed dx = tx - x0, dz = tz - z0, ax = dx < 0 ? -dx : dx, az = dz < 0 ? -dz : dz;
    fixed h = (32 << 16) + ((ax + az) >> 2), sp = (ax + az + 2 * h) >> 4;
    static const u8 arc[8] = { 7, 12, 15, 16, 15, 12, 7, 0 };   /* 16 x 4t(1 - t) at t = 1/8 .. 1 */
    int k = 0, i;
    sp_keep_idle(a);
    w[k++] = 21; w[k++] = 26; w[k++] = 0; w[k++] = 21; w[k++] = 29; w[k++] = 1;
    w[k++] = 21; w[k++] = 15; w[k++] = sp; w[k++] = 21; w[k++] = 16; w[k++] = sp;
    for (i = 1; i <= 8; i++) {
        if (spin) { w[k++] = 22; w[k++] = 3; w[k++] = 0x4000; }   /* thrown: a quarter turn a leg, two turns in all */
        w[k++] = 3; w[k++] = x0 + (dx >> 3) * i; w[k++] = y0 - (h >> 4) * arc[i - 1]; w[k++] = z0 + (dz >> 3) * i; w[k++] = 1;
    }
    w[k++] = 2; w[k++] = tx; w[k++] = y0; w[k++] = tz;          /* landed exactly (the last straight move overshoots) */
    w[k++] = 21; w[k++] = 26; w[k++] = 3; w[k++] = 21; w[k++] = 29; w[k++] = 0;
    w[k++] = 21; w[k++] = 15; w[k++] = 0x20000; w[k++] = 21; w[k++] = 16; w[k++] = 0x10000; w[k++] = 16;
    actor_run_script(a, w);
}
static void sp_unshrink(int a)                               /* shrunk away: off the map, its size back */
{
    u8 *o = actor_get(a);
    actor_set_pos(a, 0x10000000, 0x10000000);
    *(volatile fixed *)(o + 0x1C) = *(volatile fixed *)(o + 0x20) = *(volatile fixed *)(o + 0x24) = 0x10000;
}
/* the camera rig: two invisible markers (eye, look-at point) the view is aimed through each frame (X022 61-63). The
 * first rig direction of an event starts it where the camera is; [camera rig off] or the event's end stops it, frees
 * the markers and puts the view's pitch, yaw and distance back. cs bit 2 (4): the rig is on */
static u8 *sp_eye, *sp_tgt;
static int sp_rig_who = -1;                                 /* the person the look-at point follows, or -1 */
static s16 sp_view[2];
static fixed sp_dist;
static int sp_rig_on(int *cs)
{
    if (*cs & 4) return sp_eye && sp_tgt;
    *cs |= 4;
    sp_view[0] = ((volatile s16 *)CAM_VIEW)[0]; sp_view[1] = ((volatile s16 *)CAM_VIEW)[1];
    sp_dist = *(volatile fixed *)(CAM_VIEW + 4);
    sp_eye = obj_create(0x10C7, 0, 0, 0); sp_tgt = obj_create(0x10C7, 0, 0, 0);
    if (!sp_eye || !sp_tgt) return 0;
    sp_eye[0x5D] = 0; sp_tgt[0x5D] = 0;                      /* their moves count height */
    {                                                         /* at the camera's eye and target now, as X1BTL301's */
        volatile fixed *e = (volatile fixed *)0x06023AE0, *t = (volatile fixed *)0x06023AD0;   /* intro does it */
        obj_set_pos3(sp_eye, e[0], e[1], e[2]); obj_set_pos3(sp_tgt, t[0], t[1], t[2]);
    }
    camrig_start();                                           /* start first: it clears the two pointers bind sets */
    camrig_bind(sp_eye, sp_tgt, 0);
    return 1;
}
static void sp_rig_off(int *cs)
{
    if (!(*cs & 4)) return;
    *cs &= ~4;
    camrig_stop();
    if (sp_eye) obj_free(sp_eye);
    if (sp_tgt) obj_free(sp_tgt);
    sp_eye = sp_tgt = 0; sp_rig_who = -1;
    ((volatile s16 *)CAM_VIEW)[0] = sp_view[0]; ((volatile s16 *)CAM_VIEW)[1] = sp_view[1];
    *(volatile fixed *)(CAM_VIEW + 4) = sp_dist;
}
/* move the eye (which = 0) or the look-at point (1) to (x, y, z) over `frames` (0: at once), the look-at point bound
 * back to its marker if it followed someone */
static void sp_rig_move(int *cs, int which, fixed x, fixed y, fixed z, int frames)
{
    u8 *o;
    if (!sp_rig_on(cs)) return;
    if (which && sp_rig_who >= 0) {                          /* from the person it followed, not from the marker's old spot */
        u8 *p = actor_get(sp_rig_who);
        obj_set_pos3(sp_tgt, *(volatile fixed *)(p + 12), *(volatile fixed *)(p + 16), *(volatile fixed *)(p + 20));
        camrig_bind(sp_eye, sp_tgt, 0); sp_rig_who = -1;
    }
    o = which ? sp_tgt : sp_eye;
    if (frames > 0) obj_move_frames(o, x, y, z, (frames + 1) >> 1); else obj_set_pos3(o, x, y, z);   /* 30 ticks a second */
}
static void sp_rig_follow(int *cs, int a)                   /* the look-at point is someone (it follows them) */
{
    if (sp_rig_on(cs)) { camrig_bind(sp_eye, actor_get(a), 0); sp_rig_who = a; }
}
/* [A tints X]: the table set up once an event (the event's end takes the tints off), A added once */
static void sp_tint(int *cs, int a, u32 c)
{
    int i;
    if (!(*cs & 2)) { tint_begin(); *cs |= 2; }
    for (i = 0; i < 32 && TINTED[i] != a; i++) ;
    if (i == 32) actor_tint(a, 0, 0, 0, 0, 0);
    actor_tint(a, 1, c, c, c, c);
}
static void sp_count(int id, int d)                         /* a counter up or down, kept to 0..255 */
{
    int v = flagbyte_get(id) + d;
    flagbyte_set(id, v < 0 ? 0 : v > 255 ? 255 : v);
}
static void sp_gold(int d) { s32 g = GOLD + d; GOLD = g < 0 ? 0 : g > 999999 ? 999999 : g; }
static int sp_word(u8 *r, int o) { return (r[o] << 8 | r[o + 1]) & 0x1FF; }   /* an item word's item */
static int sp_slot(int c, int item)                         /* the bag slot holding the item, or -1 */
{
    u8 *r = unit(c);
    int i;
    if (r) for (i = 0; i < 4; i++) if (sp_word(r, 0x30 + 2 * i) == item) return i;
    return -1;
}
static int sp_has(int c, int item)                          /* in the bag or equipped */
{
    u8 *r = unit(c);
    return r && (sp_slot(c, item) >= 0 || sp_word(r, 0x2C) == item || sp_word(r, 0x2E) == item);
}
static void sp_take(int c, int item) { int i = sp_slot(c, item); if (i >= 0) remove_item(c, i); }
/* [give ITEM to A]: "A receives the ITEM" (msg) into A's bag, or "...goes to storage" (full) when it is full */
static void sp_give_to(int c, int item, u32 msg, u32 full)
{
    if (give_item_to(item, msg, c) >= 0) return;
    depot_add(item);
    msg_args_clear(); msg_arg_set(c, 1); msg_arg_set(item, 2);
    sound(0x108);
    MSG = full; say(NOBODY);
}
#if !SP_BATTLE
/* [K opens the weapon / item shop N]: as S3's rooms (X1BEERIN): flag 0x137, X023 loaded, the keeper turned to the
 * leader, the shop (its own windows and lines: greet, the first of 45, and the 9 labels at common), the keeper turned
 * back. A list of the scene's own (0-ended items) goes in for shop id through a copy of X023's 41 list pointers */
static u32 sp_shop_tab[41];
static void sp_shop(int k, int item_shop_, int id, const u32 *items, u32 greet, u32 common)
{
    u8 *o = actor_get(k);
    u16 ang = o ? *(volatile u16 *)(o + 8) : 0;
    int i;
    flag_set(0x137);
    x023_load();
    if (o) actor_turn_toward(k, LEADER);
    if (items && X023_SHOP_LISTS >> 24 == 0x02 || items && X023_SHOP_LISTS >> 24 == 0x06) {
        const u32 *t = (const u32 *)X023_SHOP_LISTS;
        for (i = 0; i < 41; i++) sp_shop_tab[i] = t[i];
        sp_shop_tab[id % 100 + (id > 99 ? 20 : 0)] = (u32)items;
        X023_SHOP_LISTS = (u32)sp_shop_tab;
    }
    if (item_shop_) item_shop(k, id, greet, common); else weapon_shop(k, id, greet, common);
    if (o) actor_turn_to(k, ang);
}
/* [K opens the forge]: the blacksmith as S3's rooms run it (X1BEERIN examine 3): flag 0x137, X027 loaded, the keeper
 * turned to the leader, the smith's face portrait at the top left (face >= 0; S3: 0x118), X027 0 with its 48 lines */
static void sp_forge(int k, u32 base, int face)
{
    u8 *o = actor_get(k);
    u16 ang = o ? *(volatile u16 *)(o + 8) : 0;
    flag_set(0x137);
    x027_load();
    if (o) actor_turn_toward(k, LEADER);
    if (face >= 0) { face_load(face); portrait_open_face(face, 0x2A, 0x34, 1, 0x80); }
    blacksmith(base);
    if (face >= 0) portrait_close_face(face);
    if (o) actor_turn_to(k, ang);
}
#endif
/* walk up to b: stop one cell short, on a's side of b along the longer axis */
static void sp_walk_up(int a, int b, int run)
{
    fixed bx = sp_x(b), bz = sp_z(b), dx = sp_x(a) - bx, dz = sp_z(a) - bz;
    int ax = dx < 0 ? -dx : dx, az = dz < 0 ? -dz : dz;
    if (ax >= az) bx += dx < 0 ? -(32 << 16) : 32 << 16;
    else bz += dz < 0 ? -(32 << 16) : 32 << 16;
    sp_walk(a, bx, bz, run);
}
'''


C_WORDS = set('auto break case char const continue default do double else enum extern float for goto if inline int long '
               'register restrict return short signed sizeof static struct switch typedef union unsigned void volatile '
               'while asm'.split())
RESERVED_PREFIXES = ('ACTOR_', 'MSG_', 'sp_', 'SF3X_', '__')     # the build's own names (scene_gen.h, the prelude)
_reserved = None


def reserved(name):
    """why a define or flag name can't be used (it becomes '#define NAME' after sf3.h, before the generated code), or
    None. Taken: C keywords, every word of scenes/sdk/sf3.h (LEADER, GOLD, MSG, NOBODY, PORTRAIT, flag_set...) and
    of the prelude, and the build's prefixes ACTOR_, MSG_, sp_"""
    global _reserved
    if _reserved is None:
        words = set(C_WORDS) | set(re.findall(r'[A-Za-z_]\w*', PRELUDE)) | {'TBL', 'cs'}
        h = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'scenes', 'sdk', 'sf3.h')
        if os.path.exists(h):
            src = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', open(h, encoding='utf-8').read(), flags=re.S)
            words |= set(re.findall(r'[A-Za-z_]\w*', src))
        _reserved = words
    if name in C_WORDS: return f'{name} is a C keyword'
    if name in _reserved: return f'{name} is already a name in the scene SDK (sf3.h)'
    p = next((p for p in RESERVED_PREFIXES if name.startswith(p)), None)
    if p: return f"{name}: names starting {p} are the build's own"
    return None


LAZY = {'on_enter', 'after_action'}              # events that open a cutscene only when they show something


def c_source(sc, msg_prefix='sp', path='script.sfs', battle=False):
    """(messages [(label, [text lines; '' = page break])], C source) for the script. Labels are
    <prefix>_<event>_<n>; the build defines MSG_<label>. #line directives point compiler errors at
    the script's lines."""
    msgs, out = [], []
    out += ['/* generated by tools/scenes/screenplay.py from the scene\'s script.sfs: edit the script */',
            '#include "sf3.h"', '#include "scene_gen.h"']
    out += [f'#define {k} 0x{v:X}' for k, v in sc.defines.items()]
    out.append(PRELUDE)
    if battle: out[3:3] = ['#define SP_BATTLE 1']    # before the prelude: its helpers sync units' cells
    if battle: out.append('extern s32 sp_battle_result;            /* [the battle is won / lost]: the slot returns it */')
    out += [f'static void {e["name"]}_body(int *cs);' for e in sc.events]
    for e in sc.events:                              # object-script steps: a buffer each (paths: their points too)
        for st_ in walk_steps(e['body']):
            if st_['op'] == 'path':
                pts = ', '.join(f'{fx(x_)}, {fx(z_)}' for x_, z_ in st_['points'])
                out += [f'static const s32 sp_xz{st_["pid"]}[] = {{ {pts} }};', f'static u32 sp_w{st_["pid"]}[{18 + 5 * len(st_["points"])}];']
            elif st_['op'] == 'gesture': out.append(f'static u32 sp_w{st_["pid"]}[{104 if st_["kind"] == "leap" else 32}];')
            elif st_['op'] == 'shop' and st_['items']:
                out.append(f'static const u32 sp_shopl{st_["line"]}[] = {{ {", ".join(f"0x{i:X}" for i in st_["items"])}, 0 }};')

    gifts = {}                                       # [give X to A]'s messages
    shops = {}                                       # a shop's lines: 9 labels, then 45 a kind (and greeting)

    def emit(steps, ev, depth, started):
        """started: the cutscene has certainly begun on this path (on enter starts it lazily)"""
        pad = '    ' * depth
        k = 0
        while k < len(steps):
            s = steps[k]
            out.append(f'#line {s["line"]} "{path}"')
            op = s['op']
            fade = ''
            if ev['kind'] == 'on_enter':             # the start event fades the room in; to a tint if that comes first
                fade = (f'screen_tint_base({", ".join(map(str, s["rgb"]))}); ' if op == 'screen_tint' else '') + 'fade_in(); '
            vis = ('' if ev['kind'] not in LAZY or started or op in (QUIET - X022_QUIET if battle else QUIET) else   # battles: X022 only in a cutscene
                   f'{pad}if (!(*cs & 1)) {{ *cs |= 1; ' + fade + 'cutscene_begin(); }')
            if vis: started = True
            if op == 'say':
                # a run of messages by one speaker with the same options keeps the portrait up
                run = [s]
                while k + len(run) < len(steps):
                    t = steps[k + len(run)]
                    if t['op'] != 'say' or not same_speaker(t, s): break
                    run.append(t)
                first = None
                for t in run:
                    lab = f'{msg_prefix}_{ev["name"]}_{len(msgs)}'
                    # a caption ends with code 0x1E (as the game's own window messages): typed, no wait for a button
                    msgs.append((lab, t['text'][:-1] + [t['text'][-1] + '{001E}'] if t.get('caption') and t['text'] else t['text']))
                    first = first or lab
                if vis: out.append(vis)
                if s.get('args'):                          # the message's values, by type (X003 22 / 23)
                    out.append(f'{pad}msg_args_clear();')
                    out.extend(f'{pad}msg_arg_set({v}, {t});' for v, t in s['args'])
                if s.get('caption'):                       # a window of its own at the top / bottom / centre
                    cp = s['caption']
                    x, y = cp['xy'] if cp['pos'] == 'at' else (160, {'top': 36, 'bottom': 188, 'centre': 112}[cp['pos']])
                    out.append(f'{pad}msg_window(MSG_{first}, {x}, {y}, 1);')
                    if not cp['stay']: out.extend([f'{pad}wait_frames({cp["frames"]});', f'{pad}windows_close_all();'])
                    k += len(run); continue
                who, face = speaker(s)
                if s['who'] and s['who'].kind == 'char' and s['face'] is None and not s['offstage']:
                    out.append(f'{pad}sp_say_char({s["who"].value}, MSG_{first}, {len(run)});')
                elif face is None: out.append(f'{pad}say_lines({who}, MSG_{first}, {len(run)});')
                else: out.append(f'{pad}say_face_lines({who}, {face}, MSG_{first}, {len(run)});')
                k += len(run); continue
            if op == 'if':
                cond = s.get('cond') or f'{"!" if s.get("neg") else ""}flag_test(0x{s["flag"] or 0:X})'
                out.append(f'{pad}if ({cond}) {{')
                emit(s['then'], ev, depth + 1, started)
                if s['else']:
                    out.append(f'{pad}}} else {{'); emit(s['else'], ev, depth + 1, started)
                out.append(f'{pad}}}')
            elif op == 'ask':
                if vis: out.append(vis)
                out.append(f'{pad}if (ask_yes_no({s["who"].c() if s["who"] else "LEADER"})) {{')
                emit(s['yes'], ev, depth + 1, started)
                if s['no']:
                    out.append(f'{pad}}} else {{'); emit(s['no'], ev, depth + 1, started)
                out.append(f'{pad}}}')
            elif op == 'together':
                if vis: out.append(vis)
                for t in s['steps']: out.extend([pad + l for l in start(t)])
                for t in s['steps']: out.extend([pad + l for l in finish(t)])
            elif op == 'c': out.append(f'{pad}{s["code"]}')
            elif op == 'call': out.append(f'{pad}{s["event"]}_body(cs);')
            elif op == 'stop': out.append(f'{pad}return;')
            elif op in ('flag', 'goto', 'wait', 'sound'):
                out.extend([pad + l for l in start(s) + finish(s)])
            elif op == 'give_to':                    # its two messages, once a script
                if not gifts:
                    for k_, t_ in (('give', ['{0012} receives the {0014}.{001E}']),
                                   ('give_full', ["{0012}'s hands are full.", 'The {0014} goes to storage.'])):
                        gifts[k_] = f'{msg_prefix}_{k_}'; msgs.append((gifts[k_], t_))
                if vis: out.append(vis)
                out.append(f'{pad}sp_give_to({s["chr"]}, 0x{s["item"]:X}, MSG_{gifts["give"]}, MSG_{gifts["give_full"]});')
            elif op == 'forge':                      # the blacksmith's 48 lines (12 labels, then its own: the greeting 12th)
                key = ('forge', s['greet'])
                if key not in shops:
                    shops[key] = lab = f'{msg_prefix}_forge{len(shops)}'
                    greet = textwrap.wrap(s['greet'], 26)[:3] if s['greet'] else None
                    if greet: greet[-1] += '{001E}'
                    msgs.extend((f'{lab}_{j}', greet if j == FORGE_GREET and greet else {'shop': ('forge', j)}) for j in range(FORGE_LINES))
                if vis: out.append(vis)
                out.append(f'{pad}sp_forge({s["a"].c()}, MSG_{shops[key]}_0, {s["face"]});')
            elif op == 'shop':                       # the game's shop lines, copied in by the build ({'shop': (block, k)})
                if 'common' not in shops:
                    shops['common'] = f'{msg_prefix}_shopc'
                    msgs.extend((f'{msg_prefix}_shopc_{j}', {'shop': ('common', j)}) for j in range(SHOP_LABELS))
                key = (s['kind'], s['greet'])
                if key not in shops:
                    shops[key] = lab = f'{msg_prefix}_shop{s["kind"][0]}{len(shops)}'
                    greet = textwrap.wrap(s['greet'], 26)[:3] if s['greet'] else None
                    if greet: greet[-1] += '{001E}'
                    msgs.extend((f'{lab}_{j}', greet if j == 0 and greet else {'shop': (s['kind'], j)}) for j in range(SHOP_LINES))
                if vis: out.append(vis)
                lst = f'sp_shopl{s["line"]}' if s['items'] else '0'
                out.append(f'{pad}sp_shop({s["a"].c()}, {int(s["kind"] == "item")}, {s["shop"]}, {lst}, '
                           f'MSG_{shops[key]}_0, MSG_{shops["common"]}_0);')
            elif op == 'fade_in' and ev['kind'] == 'on_enter' and vis:   # the start's own fade-in (later ones fade in)
                out.append(vis)
            else:
                if vis: out.append(vis)
                out.extend([pad + l for l in start(s) + finish(s)])
            k += 1

    for e in sc.events:
        out.append(f'\nstatic void {e["name"]}_body(int *cs)\n{{\n    (void)cs;')
        emit(e['body'], e, 1, e['kind'] not in LAZY)
        out.append('}')
        # cs: bit 0 the cutscene has begun, bit 1 sprite tints are up (taken off at the end)
        idle = ' sp_restore_idle();' if sc.nscripts else ''    # people moved by the event go back to their own scripts
        idle += ' if (cs & 4) sp_rig_off(&cs);'               # the camera rig off, the view as it was
        if e['kind'] in LAZY:
            out.append(f'void {e["name"]}(void) {{ int cs = 0; {e["name"]}_body(&cs);{idle} if (cs & 2) tint_end(); if (cs & 1) cutscene_end(); }}')
        else:
            out.append(f'void {e["name"]}(void) {{ int cs = 1; cutscene_begin(); {e["name"]}_body(&cs);{idle} if (cs & 2) tint_end(); cutscene_end(); }}')
    return msgs, '\n'.join(out) + '\n'


def same_speaker(t, s):
    return (t['who'] and s['who'] and t['who'].kind == s['who'].kind and t['who'].value == s['who'].value
            and t['face'] == s['face'] and t['side'] == s['side'] and t['offstage'] == s['offstage']
            and not t.get('args') and not s.get('args') and t['who'].kind != 'caption')


def speaker(s):
    """(who, face or None) for a say. A character who isn't one of the scene's actors talks offstage:
    the window centred, with the character's portrait (S3 characters c: face c; SF3X's EXT_FACE)."""
    w, face = s['who'], s['face']
    if w is None or w.kind == 'none': return 'NOBODY', None
    if w.kind == 'char':
        return 'NOBODY', str(face) if face is not None else f'char_face({w.value})'
    if s['offstage']:
        if face is not None: return 'NOBODY', str(face)
        if w.kind == 'leader': return 'NOBODY', 'char_face(LEADER)'
        if w.kind == 'scene' and w.sprite is not None and w.sprite <= 59: return 'NOBODY', f'char_face({w.sprite})'
    side = {'left': ' | 0x2000', 'right': ' | 0x1000'}.get(s['side'], '')
    return w.c() + side, str(face) if face is not None else None


def fx(v): return f'0x{cell_fixed(v) & 0xFFFFFFFF:08X}'


def start(s):
    """C that starts a step (all of it for a step that blocks)"""
    op, a = s['op'], s.get('a')
    A = a.c() if a else 'LEADER'
    if op == 'walk': return [f'sp_walk({A}, {fx(s["x"])}, {fx(s["z"])}, {int(s["run"])});']
    if op == 'walk_by':
        return [f'sp_walk({A}, sp_x({A}) + {int(s["dx"] * CELL * 65536)}, sp_z({A}) + {int(s["dz"] * CELL * 65536)}, {int(s["run"])});']
    if op == 'walk_up': return [f'sp_walk_up({A}, {s["b"].c() if s["b"] else "LEADER"}, {int(s["run"])});']
    if op == 'turn': return [f'actor_turn_toward({A}, {s["b"].c() if s["b"] else "LEADER"});']
    if op == 'face_each': return [f'actors_face_each_other({A}, {s["b"].c() if s["b"] else "LEADER"});']
    if op == 'face': return [f'actor_turn_to({A}, 0x{(s["angle"] or 0) & 0xFFFF:04X});']
    if op == 'nod': return [f'actor_set_anim({A}, ANIM_NOD);']
    if op == 'shake': return [f'actor_set_anim({A}, ANIM_SHAKE);']
    if op == 'hop': return [f'actor_hop({A}, {s["h"]});']
    if op == 'jolt': return [f'actor_boing({A}, 2);']
    if op == 'vanish': return [f'actor_vanish({A});']
    if op == 'hide': return [f'actor_set_pos({A}, 0x10000000, 0x10000000);']
    if op == 'appear':
        c_ = [f'actor_set_pos({A}, {fx(s["x"])}, {fx(s["z"])});']
        if s.get('angle') is not None: c_.append(f'*(volatile u16 *)(actor_get({A}) + 8) = 0x{s["angle"] & 0xFFFF:04X};')   # facing, at once
        return c_
    if op == 'path': return [f'sp_path(sp_w{s["pid"]}, {A}, sp_xz{s["pid"]}, {len(s["points"])}, {int(s["run"])});']
    if op == 'gesture':
        if s['kind'] == 'leap': return [f'sp_leap(sp_w{s["pid"]}, {A}, {fx(s["x"])}, {fx(s["z"])}, {int(s.get("spin", False))});']
        c_ = [f'actor_set_pos({A}, {fx(s["x"])}, {fx(s["z"])});'] if 'x' in s else []
        return c_ + [f'sp_gesture(sp_w{s["pid"]}, {A}, {GESTURES[s["kind"]]}, {s.get("frames", 0)});']
    if op == 'emote': return [f'actor_emote({A}, {s["icon"]});']
    if op == 'anim': return [f'actor_set_anim({A}, {s["anim"]});']
    if op == 'speed':
        sp, ac = SPEEDS[s['speed']]; return [f'actor_set_speed({A}, 0x{sp:X}, 0x{ac:X});']
    if op == 'join': return [f'recruit({A}, {s["level"]});']
    if op == 'camera_follow': return [f'camera_follow({A}, {s["smooth"]});']
    if op == 'camera_pan':
        if s.get('over'): return [f'sp_cam_pan({fx(s["x"])}, {fx(s["z"])}, {s["over"]});']
        return [f'camera_move({fx(s["x"])}, -1, {fx(s["z"])}, 1);']
    # the rotation task counts 30 ticks a second (Beetle: "over 60" took 120 frames): half the frames
    if op == 'camera_turn': return [f'camera_rotate(0, {s["deg"] << 16}, {max(1, (s["frames"] + 1) // 2)}, 0);']
    if op == 'camera_face': return [f'camera_yaw_to({s["deg"] << 16}, {max(1, (s["frames"] + 1) // 2)});']
    if op == 'camera_tilt': return [f'camera_rotate({s["deg"] << 16}, 0, {max(1, (s["frames"] + 1) // 2)}, 0);']
    if op == 'camera_zoom': return [f'sp_cam_zoom(0x{int(round(s["cells"] * CELL * 65536)):X}, {s["frames"]});']
    if op == 'camera_shake': return [f'camera_shake(0x{s["amp"] << 16:X}, 8);']
    if op == 'wait': return [f'wait_frames({s["frames"]});']
    if op == 'fade_in': return ['fade_in();']
    if op == 'fade_out': return ['fade_out();']
    if op == 'complete_save': return ['complete_save();']
    if op == 'flash': return ['screen_flash(1);']
    if op == 'sound': return [f'sound(0x{s["id"]:X});']
    if op == 'give': return [f'give_item(0x{s["item"]:X});']
    if op == 'screen_tint': return [f'screen_tint({", ".join(map(str, s["rgb"]))}, {s["frames"]});']
    if op == 'tint': return [f'sp_tint(cs, {A}, 0x{s["color"]:04X});']
    if op == 'camera_speed':
        if s['speed'] is None: return ['camera_reset_speed();']
        return [f'camera_set_speed(0x{int(s["speed"] * 65536):X}, 0x{int(s["speed"] * 32768):X});']
    if op == 'counter':
        if 'value' in s: return [f'flagbyte_set(0x{s["flag"]:X}, {s["value"]});']
        return [f'sp_count(0x{s["flag"]:X}, {s["add"]});']
    if op == 'gold': return [f'sp_gold({s["add"]});']
    if op == 'take': return [f'sp_take({s["chr"]}, 0x{s["item"]:X});']
    if op == 'depot': return [f'depot_add(0x{s["item"]:X});']
    if op == 'leave': return [f'ctx_join({s["chr"]}, 0);']
    if op == 'heal': return ['force_heal(-1);']
    if op == 'room_music': return ['play_scene_music();']
    if op == 'ai_mode': return [f'unit_ai_mode({A}, {s["mode"]});']
    if op in ('rig_eye', 'rig_look'):                # heights in cells above the ground (y is down)
        y = -int(round(s['h'] * CELL * 65536))
        return [f'sp_rig_move(cs, {int(op == "rig_look")}, {fx(s["x"])}, {y}, {fx(s["z"])}, {s["frames"]});']
    if op == 'rig_follow': return [f'sp_rig_follow(cs, {A});']
    if op == 'rig_off': return ['sp_rig_off(cs);']
    if op == 'arrive': return [f'sp_bring_in({A});']
    if op == 'stat': return [f'sp_stat({A}, {s["stat"]}, {s["value"]}, {s["add"]});']
    if op == 'room_event': return [f'ROOM_{s["kind"].upper()}_{s["id"]:X}();          /* the base room\'s own handler (the build defines it) */']
    if op == 'status': return [f'sp_status({A}, 0x{s["off"]:X}, {s["value"]});']
    if op == 'hp':
        if s['mode'] == 'full': return [f'sp_full({A});']
        if s['mode'] == 'set': return [f'sp_hp({A}, {s["value"]});']
        return [f'sp_hp({A}, unit_hp({A}) + {s["value"]});']
    if op == 'flag': return [f'flag_{"set" if s["set"] else "clear"}(0x{s["flag"]:X});']
    if op == 'goto': return [f'goto_scene({s["scene"]}, {s["entry"]});']
    if op == 'battle_end': return [f'sp_battle_result = {s["result"]};']
    if op == 'close_captions': return ['windows_close_all();']
    if op == 'hide_portraits': return ['portraits_close_all();']
    if op == 'portrait':                             # a character by face, a room person by actor (X022 101 / 20)
        x, y = {'left': (42, 52), 'right': (278, 52), 'centre': (160, 100)}[s['pos']]
        w = s['a']
        if w is not None and w.kind in ('char', 'leader'):
            f_ = f'char_face({w.c()})'
            return [f'portrait_open_face({f_}, {x}, {y}, 1, 0x80);'] if s['show'] else [f'portrait_close_face({f_});']
        return [f'portrait_open({A}, {x}, {y}, 0x80);'] if s['show'] else [f'portrait_close({A});']
    return [f'/* {op} */']


def finish(s):
    """C that waits for a started step"""
    op, a = s['op'], s.get('a')
    A = a.c() if a else 'LEADER'
    if op in ('walk', 'walk_by', 'walk_up'): return [f'sp_arrive({A}, {int(s["run"])});', f'sp_sync({A});']
    if op == 'appear': return [f'sp_sync({A});']
    if op == 'path': return [f'sp_wait_script({A});', f'sp_sync({A});']
    if op == 'gesture':
        return [f'sp_wait_script({A});'] + ([f'sp_unshrink({A});'] if s['kind'] == 'shrink' else []) + [f'sp_sync({A});']
    if op in ('nod', 'shake'): return [f'actor_wait_anim({A});', f'actor_set_anim({A}, ANIM_IDLE);']
    if op == 'jolt': return [f'actor_wait_script({A});']
    if op == 'hop': return ['wait_frames(20);']
    if op == 'vanish': return ['wait_frames(30);']
    if op == 'camera_pan': return [f'wait_frames({s["over"]});'] if s.get('over') else ['camera_wait();']
    if op in ('camera_turn', 'camera_face', 'camera_tilt'): return ['camera_wait_rotate();']
    if op == 'flash': return ['flash_wait();']
    if op in ('rig_eye', 'rig_look') and s['frames'] > 0: return [f'if ({"sp_tgt" if op == "rig_look" else "sp_eye"}) obj_wait_move({"sp_tgt" if op == "rig_look" else "sp_eye"});']
    return []


# ---------------------------------------------------------------------------------------------------
# the editor's view: JSON steps with timeline estimates (frames at 60 a second)

def estimate(s):
    op = s['op']
    if op == 'say':
        if s.get('caption'): return 20 if s['caption']['stay'] else s['caption']['frames']
        return 30 + 2 * sum(len(re.sub(r'\{[^}]*\}', '', t)) for t in s['text'])
    if op in ('walk', 'walk_by', 'walk_up', 'path'): return None   # the editor measures the distance
    if op == 'gesture':                      # object scripts tick 30 times a second: two frames a step
        return {'look': 170, 'spin': 64, 'shrink': 32, 'grow': 32, 'drop': 60, 'land': 30, 'leap': 32}.get(s['kind'], 2 * s.get('frames', 16))
    return {'turn': 12, 'face_each': 12, 'face': 12, 'nod': 30, 'shake': 30, 'hop': 20, 'jolt': 40,
            'vanish': 30, 'emote': 0, 'appear': 0, 'hide': 0, 'anim': 0, 'speed': 0, 'join': 150, 'give': 100,
            'camera_follow': 0, 'camera_pan': s.get('over') or 40, 'camera_turn': s.get('frames', 40),
            'camera_face': s.get('frames', 40), 'camera_tilt': s.get('frames', 30), 'camera_zoom': s.get('frames', 30),
            'camera_shake': 0, 'wait': s.get('frames') or 0,
            'fade_in': 30, 'fade_out': 30, 'flash': 20, 'sound': 0, 'flag': 0, 'goto': 0, 'ask': 60, 'complete_save': 120,
            'c': 0, 'call': 0, 'stop': 0, 'screen_tint': s.get('frames') or 30, 'tint': 0, 'camera_speed': 0, 'counter': 0,
            'gold': 0, 'give_to': 100, 'shop': 300, 'forge': 300, 'room_event': 120, 'take': 0, 'depot': 0, 'leave': 0, 'heal': 0, 'room_music': 0,
            'rig_eye': s.get('frames', 0), 'rig_look': s.get('frames', 0), 'rig_follow': 0, 'rig_off': 0}.get(op, 0)


def to_json(sc):
    def conv(v):
        if isinstance(v, Ref): return v.json()
        if isinstance(v, list): return [conv(x) for x in v]
        if isinstance(v, dict): return {k: conv(x) for k, x in v.items()}
        return v

    def steps(lst):
        res = []
        for s in lst:
            d = conv({k: v for k, v in s.items() if k not in ('then', 'else', 'yes', 'no', 'steps')})
            d['frames'] = estimate(s)
            for k in ('then', 'else', 'yes', 'no', 'steps'):
                if k in s: d[k] = steps(s[k])
            res.append(d)
        return res
    return {'defines': sc.defines, 'cast': {k: v.json() for k, v in sc.cast.items()}, 'counters': sc.counters,
            'events': [{'kind': e['kind'], 'name': e['name'], 'line': e['line'], 'cells': e.get('cells'), 'cond': e.get('cond'),
                        'actor': e['actor'].json() if e['actor'] else None, 'body': steps(e['body'])}
                       for e in sc.events],
            'errors': [{'line': l, 'message': m} for l, m in sc.errors],
            'warnings': [{'line': l, 'message': m} for l, m in sc.warnings]}


def scene_hooks(sc):
    """(on_enter function or None, [(actor name, function)]) for scene.json"""
    on = next((e['name'] for e in sc.events if e['kind'] == 'on_enter'), None)
    talks = [(e['actor'].value, e['name']) for e in sc.events if e['kind'] == 'talk' and e['actor']]
    return on, talks


def battle_hooks(sc):
    """a battle script's events: {start, after, victory, defeat: function or None, falls: [(unit C expression,
    function)]} (build_scenes.build_battle hooks them into the battle's header slots 6, 8, 9 and 10)"""
    out = {'start': None, 'after': None, 'victory': None, 'defeat': None, 'falls': []}
    for e in sc.events:
        k = {'battle_start': 'start', 'after_action': 'after', 'victory': 'victory', 'defeat': 'defeat'}.get(e['kind'])
        if k: out[k] = e['name']
        if e['kind'] == 'unit_falls' and e['actor']: out['falls'].append((e['actor'].c(), e['name']))
    return out


def cell_hooks(sc):
    """[{kind: 'step' | 'examine', cells: [[x, z]], cond, call}] of the script's cell events (scene.json "cells")"""
    return [{'kind': e['kind'], 'cells': e['cells'], 'cond': e['cond'], 'call': e['name']}
            for e in sc.events if e['kind'] in ('step', 'examine')]
