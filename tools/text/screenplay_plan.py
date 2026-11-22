"""A screenplay plan: the generated scene rows of the scenes involved, in the order a plan gives, with the plan's own
rows (transitions, chapter ends) between them, and the rows the plan drops kept visible but marked (16 Nov 2026).
The authoring vocabulary it uses is a proposal: docs/SCREENPLAY.md "Authoring (proposal)".

    python tools/text/screenplay_plan.py     Work/script/screenplay/transitions_switching_point_waterfall.xlsx

The plan here is the user's of 16 Nov 2026 for the two sync battles: the switching point (S1 battle 8 + S2 battle 5)
and the waterfall (S1 battle 15 + S2 battle 10). It is data (PLAN below), written by hand from the user's request;
the scene rows come from screenplay_sheet.py (the player's own discs and the decomp's scene C), so the workbook
stays in Work and is regenerated, never hand-kept. A row's Plays: blank plays, "skip" is dropped (struck through),
"?" is not decided yet (a question in the Questions tab).
"""
import os, re, sys, collections

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import screenplay_sheet as S                                   # noqa: E402
from screenplay_sheet import Row, Sheet                        # noqa: E402

OUT = os.path.join(S.OUT_DIR, 'transitions_switching_point_waterfall.xlsx')
COLS = S.COLS[:2] + [('Plays', 7, False)] + S.COLS[2:]
FILLS = dict(S.FILLS, **{'Chapter end': 'A9D08E'})
WHO = {'S1': 'Synbios', 'S2': 'Medion', 'S3': 'Julian'}
REQ = 'the user, 16 Nov 2026'
CHRONO = 'chrono cut 11 Nov'
ANS = 'the user, 18 Nov 2026'
ANS2 = 'the user, 19 Nov 2026'
REVIEW = 'review: stage direction tied to a skipped line'
RETAINED = 'kept although its stretch is dropped: writes saved state (the user, 20 Nov 2026)'
ANS3 = 'the user, 20 Nov 2026'
COMPACT = 'compact continuation (to build)'
PLACING = "kept although its line is skipped: places Garzel or Edmund for Medion's arrival (the user, 22 Nov 2026)"
# the trap's rows that put Garzel and Edmund (NPC sprite 0x12E) where the arrival finds them
KEEP_PLACING = re.compile(r'^(Garzel|NPC \(sprite 0x12E\)) (moves fast|stands at|walk animation|->|idles|faces)|'
                          r'^\(waits for (Garzel|NPC \(sprite 0x12E\)) to arrive\)')


def _runs(rows, test):
    """consecutive rows grouped by whether test matches a Direction's text: [(rows, matched)]"""
    out = []
    for r in rows:
        m = r.get('type') == 'Direction' and bool(test.match(r.get('text') or ''))
        if out and out[-1][1] == m: out[-1][0].append(r)
        else: out.append(([r], m))
    return out
STATE = re.compile(r'^(Flag 0x[0-9A-F]+ (set|cleared)|Music: |\(next scene set|.*\b(joins|leaves the force|receives the)\b)')


# 20 Nov 2026 (the user): "Flag changes must be retained, as must anything else that changes a variable in save data."
# A row that writes saved state (a flag, a join, a level-up, an item, gold, a record) is never dropped with a skipped
# line; only pure staging goes with it. STAGING lists the staging a skipped line takes with it, by what the generated
# text says; a row matching neither (an opaque call, an object script) is kept, as it may write something.
SAVED = re.compile(r'^(Flag 0x[0-9A-F]+ (set|cleared)|.*\b(joins|leaves the force|receives the)\b|'
                   r'.*_(flag_(set|clear)|join|field_levelup|levelup|unit_slot_param)\b.*)')
STAGING = re.compile(r'^(\(waits for |.* (faces|nods|reacts|shakes head|turns to|hops|idles|walk animation|follows|'
                     r'moves fast|moves at walking pace|stands at|performs move script|leaves the shot)\b|'
                     r'.* face each other|.*: balloon |.* -> \()')


# 20 Nov 2026 (the user): "Music and sound change should also be cut if they're after the specified line." Music, sound and
# jingle rows go with a cut or skipped line just like staging (rows that write saved state still play, as above).
AUDIO = re.compile(r'^(Music|Sound|Jingle)')


def norm(t):
    return re.sub(r'\s+', ' ', re.sub(r'\{[^}]*\}', '', t or '')).strip().lower()


class Src:
    """one scene's generated rows, addressed by anchors:
         'msg:0x8F8'            the Line with that message
         'text:If flag ...'      the first row whose text starts so ('text:...@n': the n-th)
         'event:Victory'         the Event row whose text starts so
         'first' / 'last'        the scene's first and last row
       an anchor + '+' is the row after it, + '-' the row before it; block(i) is the last row of the block row i heads"""
    def __init__(self, run, x):
        self.run, self.x, self.tag = run, x, run.D.tag
        self.rows = run.scene_rows[x]
        self.place = run.D.place(x)

    def at(self, a):
        off = 0
        while a and a[-1] in '+-':
            off += 1 if a[-1] == '+' else -1; a = a[:-1]
        if a == 'first': return off
        if a == 'last': return len(self.rows) - 1 + off
        kind, v = a.split(':', 1)
        n = 1
        if '@' in v: v, n = v.rsplit('@', 1); n = int(n)
        for i, r in enumerate(self.rows):
            t = r.get('text') or ''
            hit = (kind == 'msg' and r.get('type') == 'Line' and r.get('msg') == v) or \
                  (kind == 'text' and t.startswith(v)) or (kind == 'event' and r.get('type') == 'Event' and t.startswith(v))
            if hit:
                n -= 1
                if n == 0: return i + off
        raise KeyError(f'{self.tag} scene {self.x}: {a} not found')

    def block(self, i):
        d = int(self.rows[i].get('depth') or 0)
        j = i
        while j + 1 < len(self.rows) and int(self.rows[j + 1].get('depth') or 0) > d: j += 1
        return j

    def leftovers(self, lo, hi):
        """the bank's lines no code read reaches (DiscRun.bank_rest), messages lo..hi"""
        key = self.run.bank_key(self.x)
        for k, rows in self.run.extra.items():
            if self.run.bank_key(k) == key:
                return [r for r in rows if r.get('type') == 'Line' and lo <= int(r['msg'], 16) <= hi]
        return []


class Plan:
    def __init__(self, runs):
        self.runs, self.sh, self.src = runs, Sheet(), {}
        self.quotes = []
        self.used = collections.Counter()
        self.n_plan = 0

    def s(self, tag, x):
        if (tag, x) not in self.src: self.src[(tag, x)] = Src(self.runs[tag], x)
        return self.src[(tag, x)]

    # ---- rows of the plan itself
    def row(self, typ, text, tag='', who='', call='', target='', args='', src=REQ, plays='', notes='', depth=0, **kw):
        r = Row(type=typ, depth=depth, disc=tag, who=who, text=text, call=call, target=target, args=args, src=src,
                plays=plays, notes=notes, plan=True, **kw)
        self.sh.add(r, kw.get('place', ''))
        self.n_plan += 1
        r['rowid'] = f'plan:{self.n_plan}'
        return r

    def section(self, text): self.row('Section', text, src='')

    def note(self, text, tag='', plays='', depth=0, src=''): return self.row('Note', text, tag=tag, src=src, plays=plays, depth=depth)

    def go(self, verb, text, tag, target='', args='', src=REQ, plays=''):
        return self.row('Transition', text, tag=tag, who=WHO.get(tag, ''), call=verb, target=target, args=args, src=src,
                        plays=plays)

    def question(self, n):
        return f'QUESTION {n} (Questions tab)'

    # ---- generated rows
    def put(self, tag, x, a, b, plays='', why=None, rows=None, notes=None):
        """the scene's rows from anchor a to anchor b (inclusive), or the given rows; a skipped or open stretch gets a
        Note first: why, and the state its rows hold (flags, music, scene changes), which a skip has to account for"""
        sc = self.s(tag, x)
        if rows is None:
            i = sc.at(a) if isinstance(a, str) else a
            j = sc.at(b) if isinstance(b, str) else b
            rows = sc.rows[i:j + 1]
        if not rows: return
        if plays and why:
            st = list(dict.fromkeys(r['text'] for r in rows if r.get('type') == 'Direction' and STATE.match(r.get('text') or '')))
            self.note(('DROPPED: ' if plays == 'skip' else 'NOT DECIDED: ') + why
                      + (f'  |  State in these rows: {"; ".join(st)}' if st else ''), tag=tag, plays=plays,
                      depth=int(rows[0].get('depth') or 0))
        for r in rows:
            k = id(r)
            self.used[k] += 1
            r2 = Row(r)
            r2['plays'] = plays
            for q, text in self.quotes:
                if r2.get('type') == 'Line' and f'{tag}:{(r2.get("bank") or "").replace(".BIN", "")}:{r2.get("msg")}' == q:
                    r2['notes'] = f'Quoted: "{text}"'
            if notes and not r2.get('notes'): r2['notes'] = notes
            if plays == 'skip' and r2.get('type') == 'Direction' and SAVED.match(r2.get('text') or ''):
                r2['plays'] = ''                                 # writes saved state: retained (the user, 20 Nov 2026)
                r2['notes'] = (r2['notes'] + '; ' if r2.get('notes') else '') + RETAINED
            self.sh.add(r2, sc.place)

    def mark(self, rid, text):
        self.quotes.append((rid, text))


def new_row(p, tag, n, typ, title, orig, cut, files, plays=''):
    """a new scene-table row of the bank (the split-scene approach): it continues a scene or battle from where a cut
    ended it (its kept end state is its set-up), with the original's files and battle id; numbered by the builder
    (the bank's next free scene number), written here as "+n" """
    frm = f'from: {cut["rowid"]} (its cut); ' if cut is not None else ''
    return p.row(typ, f'NEW ROW {tag} +{n}, {typ.upper()}: {title}  |  continues {tag} scene {orig}'
                 + (f' from its cut ({cut["rowid"]})' if cut is not None else '') + f'  |  {files}', tag=tag,
                 who=WHO.get(tag, ''), call='continue', target=f'{tag}:scene{orig}',
                 args=frm + ('set-up: the kept end state; ' if cut is not None else 'set-up: as the text says; ')
                 + 'scene number: the bank\'s next free', plays=plays)


def chapter_end_rows(sc, first_msg, last_msg):
    """the indices of an original chapter end: from the music fade before the summary to the scene change after
    flag 0x119"""
    i = sc.at(f'msg:{first_msg}')
    while i > 0 and not (sc.rows[i].get('text') or '').startswith('Music fades out'): i -= 1
    j = sc.at(f'msg:{last_msg}')
    while j + 1 < len(sc.rows) and not (sc.rows[j].get('text') or '').startswith('Flag 0x119'): j += 1
    while j + 1 < len(sc.rows) and sc.rows[j + 1].get('type') == 'Direction': j += 1
    return i, j


# ----------------------------------------------------------------------------------------------- the plan
QUOTES = [  # the user's quoted lines (16 Nov) -> the translated text's row id
    ('S2:X5BTL205:0x8F8', 'We can barely hear them from over here. Let\'s get a little closer'),
    ('S1:X5TWN108:0x831', 'All those Border Guards... They\'re pretty smart, predicting our moves like that. (not in the '
                          'translated text: this is the scene\'s first dialogue, Masqurin\'s)'),
    ('S1:X5BTL115:0x873', 'The gods! We\'ve been flanked'),
    ('S2:X5B210EV:0x90F', 'They\'ve reached the middle of the bridge. We\'re in danger ... Cut the bridge\'s rope, General '
                          'Garzel.'),
    ('S1:X5BTL115:0x88A', 'One problem down. The Synbios battalion is next. I suppose it\'s time I took a personal hand in '
                          'this.'),
    ('S2:X5B210EV:0x917', 'One problem down. ... (the same line in S2\'s scene)'),
    ('S2:X5B210EV:0x918', 'Damned Empire... You set us up...'),
    ('S2:X5B210EV:0x8E3', '-fuming- What a persistent lot... Our army is being pushed back! (the user, 18 Nov: the scene '
                          'starts here; "region 2?")'),
    ('S2:X5B210EV:0x8E5', 'The Edmund army appears to be folding under our offensive! (the user, 18 Nov)'),
    ('S2:X5B210EV:0x8FC', "What? What's this, General Edmund? (the user, 22 Nov: Medion's arrival starts here)"),
    ('S2:X5B210EV:0x90C', "It looks like we've managed to put a halt to their plans, but there are enemies remaining. "
                          "(the user, 22 Nov: the scene ends after this line)"),
    ('S2:X5B210EV:0x90E', 'We\'re facing annihilation. General, please, we need reinforcements...! (the user, 18 Nov: '
                          'fade out after it)'),
    ('S2:X5B210EV:0x933', 'Once the Synbios army crosses that suspension bridge, the capital Aspia is noth that much '
                          'farther, is it?'),
]


def switching_point(p):
    p.section('THE SWITCHING POINT: S2 battle 5 (Medion) and S1 battle 8 (Synbios), as the user described it on 16 Nov 2026')
    p.note('Before: S2 battle 4 (Dusty Mountain Trail) and Medion\'s way to the switching point; S1 battle 7 (Railhead '
           'North Plain) and Synbios\'s, as in the chrono cut. Medion\'s force reaches the switching point first.')
    # S2 scene 83, entry 1: Medion's pre-battle scene, cut after Syntesis
    s83 = p.s('S2', 83)
    pre = s83.at('text:If (arriving by entry 1)')
    p.put('S2', 83, 'first', 'msg:0x8F8')
    p.go('cut', 'CUT after Syntesis\'s "We can barely hear them from here. Let\'s get a little closer.": fade out',
         'S2', target='S2:X5BTL205:0x8F8', args='fade out')
    p.put('S2', 83, 'msg:0x8F8+', 'msg:0x910', plays='skip',
          why='the rest of Medion\'s pre-battle scene: the confrontation seen from Medion\'s side (the duplicate of S1 '
              'scene 70\'s), Medion meets Synbios (answered 18 Nov: dropped)')
    p.note('ACTUAL CUT (the user, 18 Nov 2026): the next three lines are NOT duplicates, they exist only in S2, and the '
           'plan drops them anyway: Uryudo "Syntesis... If you\'re afraid, you can hide behind me.", Syntesis "Afraid? '
           'Me? Pleeease!...", Grantack "You are both plenty brave." (S2 0x911-0x913). Content is lost here, not only '
           'repeated dialogue.', tag='S2')
    p.put('S2', 83, 'msg:0x910+', s83.block(pre), plays='skip',
          why='the last three S2-only lines before Medion\'s battle (an actual cut, not a duplicate)')
    p.note('S2 scene 83\'s other branch (entry 2: after the battle) comes after S1\'s post-battle scene below.', tag='S2')
    p.go('switch', 'SWITCH to Synbios\'s force (S2 is left here: its next part is its battle 5)', 'S1',
         args='S2 resumes at: battle 5 (S2 scene 11) when its turn comes below')
    p.go('go to', 'GO TO S1 scene 70, Railway Switching Point, from its start (fade in). Its first dialogue is Masqurin\'s '
         '"There are border guards... stationed at the switching point." (the user\'s quoted line names this scene: '
         'its start)', 'S1', target='S1:70.1', args='fade in; scene start')
    # S1 scene 70: the pre-battle branch
    s70 = p.s('S1', 70)
    b1 = s70.at('text:Then, where@1'); b2 = s70.at('text:Then, where@2')
    p.put('S1', 70, 'first', s70.block(b1))
    p.note('(Scene 70\'s other branch, the scene after the battle (flags 0x454 set, 0x456 clear), does not run on this '
           f'visit: {s70.block(b2) - b2 + 1} rows, the same as scene 71\'s below.)', tag='S1')
    p.put('S1', 70, s70.block(b2) + 1, 'last')
    p.note('The pre-battle branch ends with flags 0x454 and 0x455 set and exit 1: S1 battle 13 (the code returns 1; '
           'the Exits above).', tag='S1')
    # S1 battle 13 (B8)
    p.go('go to', 'S1 battle 8 starts (S1 scene 13): Synbios\'s force plays until the border guard captain falls', 'S1',
         target='S1:13.1', args='', src='S1\'s own exit 1')
    s13 = p.s('S1', 13)
    p.put('S1', 13, 'first', s13.at('event:Exits')-1)
    p.go('cut', 'CUT on the battle\'s end (the boss falls: the victory fade-out). S1\'s own next scene is its exit 1, '
         'scene 71 (the post-battle scene): it waits', 'S1', target='S1:scene13', args='victory fade-out',
         )
    p.put('S1', 13, 'event:Exits', 'last', plays='',
          why=None)
    p.go('switch', 'SWITCH to Medion\'s force', 'S2', args='S1 resumes at: S1 71.1 (its victory exit)')
    p.go('go to', 'S2 battle 5 starts (S2 scene 11) (fade in): Medion\'s force plays until Varlant falls', 'S2',
         target='S2:11.1', args='fade in; battle start (deployment)')
    s11 = p.s('S2', 11)
    p.put('S2', 11, 'first', s11.at('event:Exits') - 1)
    p.note('Varlant\'s defeat, presumably: these lines of the bank are reached by no code the reader follows (no '
           'function of the battle file names them; the battle\'s exit is the victory). Shown for reference.', tag='S2')
    p.put('S2', 11, None, None, rows=s11.leftovers(0x91A, 0x91D))
    p.go('cut', 'CUT on the battle\'s end (Varlant falls: the victory fade-out). S2\'s own next scene is its exit 1, '
         'scene 83 entry 2 (the post-battle scene)', 'S2', target='S2:scene11', args='victory fade-out')
    p.put('S2', 11, 'event:Exits', s11.block(s11.at('event:Exits')))
    p.go('switch', 'SWITCH to Synbios\'s force', 'S1', args='S2 resumes at: S2 83.2 (its victory exit)')
    p.go('go to', 'GO TO S1 scene 71, Railway Switching Point (S1 battle 8\'s post-battle scene), from its start', 'S1',
         target='S1:71.1', args='fade in; scene start')
    s71 = p.s('S1', 71)
    c1 = s71.at('text:Then, where@1'); c2 = s71.at('text:Then, where@2')
    p.put('S1', 71, 'first', c1 - 1)
    p.note(f'(Scene 71\'s pre-battle branch ({s71.block(c1) - c1 + 1} rows, the same as scene 70\'s above) does not run: '
           'flag 0x454 is set.)', tag='S1')
    p.put('S1', 71, c2, 'last')
    p.note('Answered 18 Nov: S1\'s post-battle scene plays out in full, up to the walk to the train; on its normal fade-out '
           '(S1\'s exit 2, the train\'s 3rd car, S1 scene 110, waits as S1\'s resume point) the plan goes to Medion.',
           tag='S1')
    p.go('switch', 'SWITCH to Medion\'s force (on S1\'s normal fade-out at the train)', 'S2',
         args='S1 resumes at: S1 110.1', src=ANS)
    p.go('go to', 'GO TO S2 scene 83, entry 2: Medion\'s post-battle scene, duplicated dialogue omitted', 'S2',
         target='S2:83.2', src=ANS)
    post = s83.at('text:If arriving by entry 2')
    last = s83.at('msg:0x940')
    dup = {norm(r.get('text')) for r in s71.rows[c2:] if r.get('type') == 'Line'}
    p.note("Rules applied (18 and 19 Nov): a Line of S2's scene whose text is the same as a line of S1 scene 71 above is "
           "skipped (18 Nov), and so are Medion's silent \"...\" beats and the differently worded lines before 0x93B (19 Nov: "
           "\"skip these\"). S2-only lines from 0x93B on play. A skipped line's own camera and walk moves go with it (19 Nov: "
           "\"go without it\"): the staging rows between the previous line and a skipped line (camera, walks, faces, gestures; "
           "and, 20 Nov, music and sound changes; not scene changes, which stay) are skipped too, each marked in Notes \"" + REVIEW + "\" for a case-by-case check. "
           "20 Nov: \"Flag changes must be retained, as must anything else that changes a variable in save data\": a row that "
           "writes a flag, a join, a level-up or any saved variable is never skipped, in a dropped stretch either, and a row "
           "that is not plain staging (an opaque call, an object script) stays too. Also 20 Nov: \"Music and sound change should "
           "also be cut if they're after the specified line.\" So music, sound and jingle rows go with a cut line like staging. "
           "The scene's first line (0x920) keeps the scene set-up rows before it.", tag='S2', src=ANS2)
    KEEP = re.compile(r'^(Cast:|Flag |\(next scene|Fade|Screen tint|Pause \d+f$)')
    sk = []
    for r in s83.rows[post:last + 1]:
        v = ''
        if r.get('type') == 'Line':
            t = norm(r.get('text'))
            if (t in dup and re.search(r'\w', t)) or int(r['msg'], 16) <= 0x93A: v = 'skip'
        sk.append(v)
    st = list(sk)
    tied = set()
    first = True
    for i, r in enumerate(s83.rows[post:last + 1]):
        if r.get('type') != 'Line': continue
        if first: first = False; continue
        if sk[i] != 'skip': continue
        k = i - 1
        while k >= 0 and s83.rows[post + k].get('type') != 'Line':
            q = s83.rows[post + k]
            if q.get('type') == 'Direction' and int(q.get('depth') or 0) == int(r.get('depth') or 0) \
                    and (STAGING.match(q.get('text') or '') or AUDIO.match(q.get('text') or '')) \
                    and not SAVED.match(q.get('text') or '') and not KEEP.match(q.get('text') or ''):
                st[k] = 'skip'; tied.add(k)
            k -= 1
    n_tied = len(tied)
    i = 0
    while i < len(st):
        j = i
        while j + 1 < len(st) and st[j + 1] == st[i] and ((i in tied) == (j + 1 in tied)): j += 1
        p.put('S2', 83, None, None, plays=st[i], rows=s83.rows[post + i:post + j + 1], notes=REVIEW if i in tied else None)
        i = j + 1
    p.n_tied = n_tied
    ce = chapter_end_rows(s83, '0x941', '0x941')
    p.put('S2', 83, 'msg:0x940+', ce[0] - 1)
    p.row('Chapter end', "CHAPTER END (S2's own, chapter 1): kept here (19 Nov: \"keep here for now\"): the summary window, "
          'then the chapter-end screen (the force healed, saving offered: flag 0x119)', tag='S2', call='chapter end',
          args='summary 0x941; heal; save', src=ANS2)
    p.put('S2', 83, ce[0], ce[1])
    p.put('S2', 83, ce[1] + 1, 'last')
    p.note('After: S2 goes on at Anafect West Plains (S2 scene 96, its exit 2), as the chrono cut ("Anafect").', tag='S2')


def waterfall(p):
    p.section('THE WATERFALL: S1 battle 15 (Synbios) and S2 battle 10 (Medion), as the user described it on 16 Nov 2026')
    p.note('Before: S1 battle 14 (Barrand North Highlands) and scene 78\'s exit 2 to the Suspension Bridge; S2 battle 9 '
           'and Rhineside North Plain\'s exit 1 to scene 102, as in the chrono cut. Synbios\'s force arrives first.')
    s20 = p.s('S1', 20)
    ev_after = s20.at('event:After every action'); ev_reinf = s20.at('event:When reinforcements arrive')
    ex20 = s20.at('event:Exits')
    p.go('go to', 'S1 battle 15 starts (S1 scene 20, Suspension Bridge)', 'S1', target='S1:20.1', src='S1\'s own exit')
    p.put('S1', 20, 'first', ev_after - 1)
    p.note('(Synbios\'s force plays until it reaches the middle of the map: Edmund\'s army arrives as reinforcements, and '
           'the battle file\'s slot 17 plays the ambush.)', tag='S1')
    p.put('S1', 20, ev_reinf, 'msg:0x873')
    cut1 = p.go('cut', 'CUT after Dantares\'s "The gods! We\'ve been flanked!": fade out. The battle ENDS here; its end '
                'state is kept for its continuation (S1 +1 below)', 'S1', target='S1:X5BTL115:0x873',
                args='fade out; keep state: ' + COMPACT + '; or at the victory if S1 wins first (19 Nov: 7a)', src=ANS2)
    p.put('S1', 20, 'msg:0x873+', s20.block(ev_reinf), plays='skip',
          why='the rest of S1\'s ambush: Medion\'s arrival seen from Synbios\'s side, up to Benetram\'s "We appreciate '
              'your help, Prince Medion... Seize this opportunity!" (answered 18 Nov: dropped, it is played from '
              'Medion\'s perspective: S2\'s part B plays it, 22 Nov). Flag 0x280 '
              '(set when this ends) is what S1\'s bridge scene needs: it still gets set (19 Nov: a drop removes dialogue '
              'and staging only).')
    p.go('switch', 'SWITCH to Medion\'s force', 'S2', args='S1 resumes at: S1 +1 (battle 15, part 2)')
    p.go('go to', 'GO TO S2 scene 102, Ambushing Edmund\'s Army, from its start: Medion\'s pre-battle-10 scene (his force '
         'sees the Synbios army and Edmund\'s trap; first dialogue Zero\'s "Th-They\'re in perfect position to ambush '
         'the Synbios army!")', 'S2', target='S2:102.1', args='fade in; scene start')
    s102 = p.s('S2', 102)
    a = s102.at('text:If flag 0x854 is clear')
    other = s102.block(a) + 1                         # its 'Otherwise:': parts B, C, D
    b = s102.at('text:If flag 0x855 is clear'); c = s102.at('text:If flag 0x856 is clear')
    d_other = s102.block(c) + 1                       # 'Otherwise:' of 0x856: part D
    p.put('S2', 102, 'first', s102.block(a))
    p.note('Part A ends with flag 0x854 set; the scene\'s exit 1 takes S2 to its battle 10 (S2 scene 16).', tag='S2')
    s16 = p.s('S2', 16)
    vic16 = s16.at('event:Victory')
    p.go('go to', 'S2 battle 10 starts (S2 scene 16, Suspension Bridge)', 'S2', target='S2:16.1', src='S2\'s own exit')
    p.put('S2', 16, 'first', vic16 - 1)
    p.note('(Medion\'s force plays. S2\'s battle leaves itself twice for scene 102 and comes back (slot 6 or 8 sets flag '
           '0x10B, the next scene 102.1 and returns 61; scene 102 sets flag 0x109 and scene 16 entry 0): first when his '
           'force reaches region 3 (flag 0x213): part B below; then when it reaches region 7, the end of the map (flag '
           '0x217), a round later, or when Edmund is at 1 HP after an action: part C.)', tag='S2')
    p.go('go to', 'S2\'s own: from the battle to scene 102, part B (the user wrote "region 2?"; the code: region 3, flag '
         '0x213; the battle waits in memory). ' + p.question(4), 'S2', target='S2:102.1',
         args='on: S2 region 3; the battle waits (flag 0x10B, result 61)', src='S2\'s own')
    p.put('S2', 102, other, b)
    bend = s102.block(b)
    i_trap = s102.at('msg:0x8E6'); i_arr = s102.at('msg:0x8FC'); i_end = s102.at('msg:0x90C')
    p.put('S2', 102, b + 1, i_trap - 1)
    j = bend
    while not (s102.rows[j].get('text') or '').startswith('Music fades out'): j -= 1
    # 22 Nov 2026 (the user, round 19): "from X5B210EV 0x8FC, Garzel's 'What? What's this, General Edmund?', to 0x90C,
    # Grantack's '...Let's launch an all out attack, Prince Medion!'": part B plays 0x8E3-0x8E5, skips the trap's dialogue
    # 0x8E6-0x8FB (its rows that place Garzel's and Edmund's actors stay: the arrival starts from where they stand), plays
    # Medion's arrival 0x8FC-0x90C and is cut after it
    k = i_arr - 1                                   # the arrival's camera shot (glide, turn, wait, pause) before 0x8FC
    while (s102.rows[k].get('text') or '').split(' ')[0] in ('Camera', '(waits', 'Pause') and k > i_trap: k -= 1
    first = True
    for grp, keep in _runs(s102.rows[i_trap:k + 1], KEEP_PLACING):
        if keep:
            p.put('S2', 102, None, None, rows=grp, notes=PLACING)
        else:
            p.put('S2', 102, None, None, plays='skip', rows=grp, why=(
                "the trap's dialogue and reactions: Garzel's trap and Edmund revealing himself (the same exchange S1 "
                'shows up to "flanked": it plays from S1\'s perspective). Answered 22 Nov: skipped, but the rows that place '
                'Garzel and Edmund stay (marked in Notes)') if first else None)
            first = False
    p.put('S2', 102, k + 1, i_arr - 1, notes="the arrival's camera shot (22 Nov: plays with Medion's arrival)")
    p.put('S2', 102, i_arr, i_end)
    cut_b = p.go('cut', 'CUT after Grantack\'s "...Let\'s launch an all out attack, Prince Medion!": fade out, back to '
                 'Medion\'s battle (the user, 22 Nov: Medion\'s arrival, 0x8FC-0x90C, plays in part B). Part B starts with the '
                 'soldier\'s "-fuming- What a persistent lot... Our army is being pushed back!"; Garzel\'s "What? What\'s '
                 'this, General Edmund?" follows the soldier\'s 0x8E5', 'S2', target='S2:X5B210EV:0x90C', args='fade out',
                 src='the user, 22 Nov 2026')
    p.put('S2', 102, i_end + 1, j - 1)
    p.put('S2', 102, j, bend)
    p.go('go to', 'S2\'s own: back to Medion\'s battle (scene 16 entry 0 under flag 0x109: no deployment, the turn order '
         'kept; nothing else used the battle in between, so S2\'s own way is enough here)', 'S2', target='S2:16.0',
         args='fade in; flag 0x109 (the battle resumed)', src='S2\'s own')
    cut2 = p.go('cut', 'CUT Medion\'s battle when his force reaches the end of the map (where S2 leaves it for part C: '
                'region 7, flag 0x217, or Edmund at 1 HP). The battle ENDS here; its end state is kept for its '
                'continuation (S2 +2 below). Part C\'s two soldier lines play first, then Synbios\'s battle goes on', 'S2', target='S2:scene16',
                args='fade out; keep state: ' + COMPACT + '; on: S2 region 7 (or Edmund at 1 HP); or at the victory if S2 wins first '
                '(19 Nov: 7a)', src=ANS2)
    p.go('go to', 'GO TO S2 scene 102, part C (S2\'s own next scene at this trigger): the two soldiers', 'S2',
         target='S2:102.1', args='fade in', src='S2\'s own')
    p.put('S2', 102, c - 1, c)
    i_damn = s102.at('msg:0x918')
    i_shot = i_damn
    while (s102.rows[i_shot - 1].get('text') or '')[:6] in ('Camera', 'Pause ', '(waits', 'NPC (s'): i_shot -= 1
    i_ann = s102.at('msg:0x90E')
    p.put('S2', 102, c + 1, i_ann + 1)
    cut_c = p.go('cut', 'CUT after the soldier\'s "We\'re facing annihilation. General, please, we need reinforcements...!": '
                 'fade out (the user, 18 Nov). The scene ENDS here; its end state is kept for its continuation (S2 +1 '
                 'below)', 'S2', target='S2:X5B210EV:0x90E', args='fade out; keep state: ' + COMPACT, src=ANS)
    p.put('S2', 102, i_ann + 2, i_shot - 1, plays='skip',
          why='the rest of part C up to just before "Damned Empire": General Edmund\'s lines and Garzel\'s and his fall '
              'from the bridge, up to Garzel\'s "One problem down". Answered 18 Nov: cut, it is viewed from S1\'s perspective '
              '(19 Nov: S2 comes back at "Damned Empire")')
    p.go('switch', 'SWITCH to Synbios\'s force', 'S1', args='S2 resumes at: S2 +1 (part C from "Damned Empire")')
    new_row(p, 'S1', 1, 'Battle', 'Suspension Bridge: battle 15, part 2', 20, cut1,
            'the battle file of scene 20 (same X1, text, map, sheet), battle id 0xF; it ends after Garzel\'s "One '
            'problem down"')
    p.note('(Synbios\'s force plays until it reaches the middle of the bridge: after that action (flag 0x282, with 0x280 '
           'from the ambush) S1\'s bridge scene plays.)', tag='S1')
    i_bridge = s20.at('text:If ((flag 0x281 is clear)')
    p.put('S1', 20, ev_after, i_bridge - 1)
    p.put('S1', 20, i_bridge, s20.block(i_bridge))
    cut3 = p.go('cut', 'CUT when the bridge scene (up to Garzel\'s "One problem down. The Synbios army is next. I suppose '
                'it\'s time I took a personal hand in this.") ends and play goes back into the battle (19 Nov): fade out. '
                'The battle ENDS here; its end state is kept (S1 +2 below)', 'S1',
                target='S1:X5BTL115:0x88A', args='fade out; keep state: ' + COMPACT, src=ANS2)
    p.go('switch', 'SWITCH to Medion\'s force', 'S2', args='S1 resumes at: S1 +2 (battle 15, part 3)')
    new_row(p, 'S2', 1, 'Scene', 'Ambushing Edmund\'s Army: part C from "Damned Empire... Set us up..." (the user\'s '
            'line, fading in at the camera move before it; the user, 19 Nov: cut to S2 once S1\'s bridge scene goes back into '
            'battle). It is not the first dialogue of part C (a mid-scene start)',
            102, cut_c, 'scene 102\'s file with part C started at that camera move: its set-up is the state the rows '
            'before it leave (Edmund gone, Garzel\'s place, music 0x19)')
    p.note('Answered 19 Nov: "cut from that s1 perspective once the S1 perspective dialogue scene goes back into battle, '
           'then cut to S2 and the unit saying \'Damned Empire\'": S2 plays from the camera move before "Damned Empire" to '
           'the end of part C.', tag='S2', src=ANS2)
    p.put('S2', 102, i_shot, s102.block(c))
    p.note('Part C ends as in S2: flag 0x856 set and back to battle 10 (flag 0x109, scene 16 entry 0). Synbios\'s battle '
           'used the battle memory in between, so Medion\'s battle comes back as a new row (S2 +2) that restores its '
           'kept state, not through S2\'s own hold.', tag='S2')
    new_row(p, 'S2', 2, 'Battle', 'Suspension Bridge: battle 10, part 2 (Medion\'s force plays until it defeats the boss)',
            16, cut2, 'the battle file of scene 16, battle id 0x32; the 0x109 resume part C asks for leads here')
    p.put('S2', 16, vic16, s16.at('event:Exits') - 1)
    p.go('cut', 'CUT on the battle\'s end (the victory fade-out). S2\'s own next scene is its exit 1, scene 103 (the meeting '
         'at the bridge), then scene 102 entry 1 (part D)', 'S2', target='S2:scene16', args='victory fade-out')
    p.put('S2', 16, 'event:Exits', s16.block(s16.at('event:Exits')))
    s103 = p.s('S2', 103)
    p.put('S2', 103, 'first', 'last', plays='skip',
          why='S2 scene 103, the meeting at the bridge seen from Medion\'s side (the duplicate of S1 scene 97 below: '
              'thanks, Zero returned to Synbios, Benetram asks Medion to go to Elbesem). Its code is not in the decomp '
              'C yet, so what it sets is not known (flags). Answered 19 Nov: kept dropped; Zero moving to Synbios\'s force '
              'is part of a Zero/Eldar character patch, not of the Synchronology (no Zero action row here).')
    p.put('S2', 103, None, None, plays='skip', rows=p.s('S2', 102).leftovers(0x91E, 0x932))
    p.go('switch', 'SWITCH to Synbios\'s force', 'S1', args='S2 resumes at: S2 102.1, part D (below)')
    new_row(p, 'S1', 2, 'Battle', 'Suspension Bridge: battle 15, part 3 (Synbios\'s force plays until it defeats Garzel)',
            20, cut3, 'the battle file of scene 20, battle id 0xF; its victory leads on as scene 20\'s (exit 1)')
    p.put('S1', 20, s20.block(i_bridge) + 1, ev_reinf - 1)
    p.put('S1', 20, s20.block(ev_reinf) + 1, 'last')
    p.go('go to', 'S1 battle 15 won: S1\'s exit 1, scene 97 "Over the border" (the waterfall map), from its start', 'S1',
         target='S1:97.1', src='S1\'s own exit')
    s97 = p.s('S1', 97)
    ce1 = chapter_end_rows(s97, '0x8AC', '0x8AE')
    p.put('S1', 97, 'first', 'msg:0x88D')
    p.put('S1', 97, 'msg:0x88D+', ce1[0] - 1)
    p.go('cut', 'CUT at the end of the waterfall map scene, before S1\'s chapter end: fade out', 'S1',
         target='S1:X5BTL115:0x8AB', args='fade out')
    p.note('Chapter ends (19 Nov): S1\'s chapter end is not played here: its text and flags play after S2\'s scene below '
           '(S1\'s exit 1, Aspia HQ, S1 scene 128, is S1\'s resume point).', tag='S1', src=ANS2)
    p.go('switch', 'SWITCH to Medion\'s force', 'S2', args='S1 resumes at: S1 128.1 (Aspia HQ)')
    p.go('go to', 'GO TO S2 scene 102, part D, from its start (the rest of Medion\'s pre-Stump scene after his force leaves '
         'the bridge): its first dialogue is Uryudo\'s "Once the Synbios army crosses that suspension bridge, the capital '
         'Aspia is not much farther, is it?"', 'S2',
         target='S2:102.1', args='fade in; scene start (flags 0x854-0x856 set: part D)', src=ANS2)
    ce2 = chapter_end_rows(s102, '0x93E', '0x93E')
    p.put('S2', 102, d_other, ce2[0] - 1)
    p.row('Chapter end', 'CHAPTER END, S1\'s own (chapter 3): its three summary windows and flags play here, after S2\'s '
          'scene (19 Nov: "play S1 chapter end and then S2 chapter end text afterwards"; all chapter-end flags keep their '
          'function)', tag='S1', call='chapter end', args='summary 0x8AC-0x8AE; heal and save once, below', src=ANS2)
    p.put('S1', 97, ce1[0], ce1[1])
    p.row('Chapter end', 'CHAPTER END, S2\'s own (after battle 10): its summary window and flags play next', tag='S2',
          call='chapter end', args='summary 0x93E; heal and save once, below', src=ANS2)
    p.put('S2', 102, ce2[0], ce2[1])
    p.row('Chapter end', 'HEAL AND SAVE OPTION: once for both chapter ends (20 Nov: "the heal affects both, the save appears '
          'from Medion\'s perspective only"): the chapter-end screen heals both forces (Synbios\'s and Medion\'s) and offers '
          'the save as Medion (flag 0x119); Medion\'s force then goes on to Stump', tag='S2', who='Medion',
          call='chapter end', args='heal: both forces; save: as Medion', src=ANS3, notes='Both chapter ends above set flag '
          '0x119 (as the originals do): ' + p.question(2))
    p.put('S1', 97, ce1[1] + 1, 'last', plays='skip',
          why='S1\'s own exit 1 (Aspia HQ): not followed now; S1 resumes there later (its resume point above).')
    p.put('S2', 102, ce2[1] + 1, s102.block(d_other))
    p.put('S2', 102, s102.block(d_other) + 1, 'last')
    p.go('go to', 'After the save option: Medion goes on at Stump Village Entrance (S2 scene 105, its exit 2), then B11 and '
         'B12, as the chrono cut ("Stump"; S1 resumes at Aspia HQ later) (19 Nov)', 'S2', target='S2:105.1', src=ANS2)


# ----------------------------------------------------------------------------------------------- questions
QUESTIONS = [  # (section, item, scenario, known, assumption, questions)
    ('Switching point', 'Stage directions tied to skipped lines (S2 scene 83, entry 2)', 'S2',
     'Answered 19 Nov: Medion\'s silent "..." beats and the differently worded lines before 0x93B are skipped; a skipped '
     'line\'s camera and walk moves go with it, but "you won\'t be able to tell whose line the stage direction relates '
     'to". The plan takes the staging rows between the previous line and a skipped line as tied to it (flags, '
     'pauses and the scene change stay; music and sound go with the line, 20 Nov). Each is marked in Notes: "' + REVIEW + '".',
     'The preceding rows are tied to the line they lead into. The scene\'s first line (0x920) keeps the set-up rows '
     'before it.',
     '1. Go through the marked rows (filter the Notes column) and tell me which to keep. Rows of the same kind that you '
     'want kept can become a rule.'),
    ('Waterfall', 'The chapter ends and the save option', 'S1, S2',
     'Answered 19 Nov: play S1\'s chapter end text and then S2\'s, then offer a save for Medion, who goes on to Stump; '
     'all chapter-end flags keep their original function. In the code each original sets flag 0x119 (the force healed, '
     'the chapter-end screen offering to save) and the scene\'s next scene (S1: Aspia HQ; S2: Stump).',
     'Order: S1\'s scene 97, S2\'s Uryudo scene, then S1\'s chapter end text, S2\'s chapter end text, then one save '
     'offer for Medion\'s force, then Stump. S1\'s exit to Aspia HQ is its resume point; both texts and flags play.',
     '2. (a) Is that the order, or does S1\'s chapter end text play straight after S1\'s scene 97 (before Uryudo\'s '
     'scene)? (b) Should the two flag-0x119 rows show the heal/save screen once at the end (assumed) or after each text?'),
    ('Waterfall', 'The scene that starts "-fuming- What a persistent lot..."', 'S2',
     'You wrote "region 2?". In the code this is the start of S2 scene 102 part B, played when Medion\'s force reaches '
     'region 3 (flag 0x213); region 2 triggers nothing in this battle that was found. (Not answered on 19 Nov.)',
     'The same scene: part B, ended after Grantack\'s line.',
     '4. Confirm it is this scene (the one that begins with the soldier\'s "-sweating- What a persistent lot... Our '
     'army is being pushed back!" in the translated text).'),
    ('Waterfall', 'Compact continuation record', 'S1, S2',
     'Answered 19 Nov: split battles stay, with a separate cut for the waterfall; strip what the save does not need. '
     'For these two battles the enemies are known (S1 battle 15: 30, S2 battle 10: 27 monster records) and the compact '
     'save layout (SAVE_FORMAT.md) plus a compact continuation record (about 6 KB, less once unused fields are cut) fits '
     'one internal-memory file. Marked "' + COMPACT + '" on the cuts; the engine code is not changed here.',
     'Saving while a battle waits is allowed: the continuation record goes into the save.',
     '5. Confirm saving should be allowed between the halves, or tell me to hide Save while a battle waits.'),
]


def about_rows(p):
    q = [('What', 'A sample of the screenplay as an authoring script: the scenes of the switching point (S1 battle 8, S2 '
                  'battle 5) and the waterfall (S1 battle 15, S2 battle 10) with their pre- and post-battle scenes, in the '
                  'order the user gave on 16 Nov 2026, with the plan\'s own rows between them: transitions (green, Call = '
                  'the verb: cut, go to, switch, continue), new scene rows and chapter ends. Rows the plan drops stay '
                  'and are struck through (Plays = skip); rows not decided yet are orange (Plays = ?), each with a '
                  'question in the Questions tab. Generated by tools/text/screenplay_plan.py from the generated scene '
                  'rows (tools/text/screenplay_sheet.py); the vocabulary is a proposal: docs/SCREENPLAY.md "Authoring '
                  '(proposal)".'),
         ('Plays', 'Blank: the row plays. skip: dropped by the plan. ?: not decided (see the Questions tab).'),
         ('Plan rows', 'Type Transition / Chapter end / Note with Source "the user, 16 Nov 2026", "chrono cut 11 Nov" or '
                       '"S1\'s own" / "S2\'s own" (what the original already does there). Row id plan:N. Who = the force '
                       'that plays after the row. Target: a row id (disc:bank:message for a line), disc:scene.entry for a '
                       'scene, disc:sceneN for a battle. A new scene row is a plan row of type Scene or Battle with Call '
                       'continue (Target: the original, Arguments: the cut it continues from).'),
         ('Split scenes', 'How a battle is left and taken up again (the user\'s suggestion, 16 Nov): a cut ENDS the scene '
                          'or battle and keeps its end state ("keep state"); the continuation is a NEW scene row ("NEW ROW '
                          'S1 +1", Call continue) with the original\'s files and battle id, whose set-up restores that '
                          'state; the builder gives it the bank\'s next free scene number. The waterfall needs S1 +2 '
                          '(battle 15, parts 2 and 3) and S2 +2 (battle 10, part 2; part C from "Damned Empire"); the switching point needs none (its battles are fought one after the other). '
                          'S2\'s own leave and come-back between its battle and scene 102 (flag 0x109) stays where nothing '
                          'else uses the battle in between.'),
         ('Starts', 'The user\'s convention (16 Nov): a quoted line where something starts names the scene whose first '
                    'dialogue it is: play starts at that scene\'s start, not at the line. A cut ("after X says ..., fade '
                    'out") cuts after the line.'),
         ('Quoted lines', 'Each line the user quoted is marked in Notes ("Quoted: ...") on its row:')]
    for rid, text in QUOTES:
        q.append((f'  {rid}', text))
    q.append(('Request', 'The user\'s request, 16 Nov 2026 (verbatim): ' + REQUEST))
    return q


REQUEST = ('"Switching point - I just realised that Medion and Synbios have a duplicate interaction before the switching '
           'point battle as well as afterwards - in this case, after Syntesis says "We can barely hear them from over here. '
           'Let\'s get a little closer", fade out and start the pre-battle B8 scene for Synbios, starting with Masquirin '
           'saying "All those Border Guards... They\'re pretty smart, predicting our moves like that.", then stay with '
           'Synbios until the boss is killed, then on that fadeout, go to Medion, and have him play until Varlant dies '
           'and the battle fadeout occurs, then go to Synbio\'s B8 post-battle scene. [...] Waterfall - Follow Synbios '
           'into B15, and at the point where Dantares says "The gods! We\'ve been flanked" after reaching the middle of '
           'the map and triggering Edmund\'s arrival, fade out and go switch to Medion\'s pre-B10 dialogue (before the '
           'B10 map loads, when his force see Synbios and notice Edmund\'s trap). Then it loads into Medion\'s battle, and '
           'when Medion\'s force trigger the final scene in the Edmund battle by reaching the end of the map( which in '
           'default translated S2 triggers the cutscene starting with Edmund saying "They\'ve reached the middle of the '
           'bridge. We\'re in danger ... Cut the bridge\'s rope, General Garzel."), pick back up with Synbios\'s battle '
           'instead of that scene. When Synbios reaches the middle of the bridge and the Edmund scene plays from his '
           'perspective, when that scene finishes with Garzel saying "One problem down. The Synbios battalion is next. I '
           'suppose it\'s time I took a personal hand in this.", shift back to Medion, fading back in to start with the '
           '"Damned Empire... You set us up..." line from the unnamed actor. Continue with Medion until his force kills '
           'the boss, and then on the battle-end fadeout, transition back to Synbios\'s battle. From that point on, '
           'Synbios\'s perspective plays out until the end of the Waterfall map scene, and then load into the scene '
           'starting with Uryudo saying "Once the Synbios army crosses that suspension bridge, the capital Aspia is noth '
           'that much farther, is it?". On fadeout, that would prompt neither of the original S1 or S2 chapter '
           'summaries, but instead a new one [...]" Clarified the same day: a quoted line where something starts is that '
           'scene\'s first dialogue (start from the scene\'s beginning).')


def write_questions(path):
    """the Questions tab (the user's question-sheet format) appended to the workbook"""
    from openpyxl import load_workbook
    from openpyxl.styles import Font, Alignment, PatternFill
    wb = load_workbook(path)
    ws = wb.create_sheet('Questions')
    head = ['Section', 'Item', 'Scenario', 'Known', 'Assumption', 'Questions', 'Your answer']
    widths = [16, 28, 9, 70, 40, 60, 40]
    for j, (h, w) in enumerate(zip(head, widths), start=1):
        c = ws.cell(1, j, h)
        c.font = Font(name='Arial', bold=True, color='FFFFFF'); c.fill = PatternFill('solid', start_color='1F4E79')
        ws.column_dimensions[c.column_letter].width = w
    for i, row in enumerate(QUESTIONS, start=2):
        for j, v in enumerate(list(row) + [''], start=1):
            c = ws.cell(i, j, v)
            c.font = Font(name='Arial', size=10); c.alignment = Alignment(wrap_text=True, vertical='top')
    ws.freeze_panes = 'C2'
    wb.save(path)


def main(argv):
    runs = {t: S.DiscRun(t) for t in ('S1', 'S2')}
    p = Plan(runs)
    for rid, text in QUOTES: p.mark(rid, text)
    switching_point(p)
    waterfall(p)
    n = p.n_plan
    missing = [rid for rid, _ in QUOTES
               if not any(r.get('type') == 'Line' and f'{r.get("disc")}:{(r.get("bank") or "").replace(".BIN", "")}:{r.get("msg")}'
                          == rid for r in p.sh.rows)]
    if missing: print('quoted lines not in the sheet:', missing, flush=True)
    cnt = collections.Counter(r.get('plays') or 'plays' for r in p.sh.rows if not r.get('plan'))
    cov = [('Rows from the scenes', sum(cnt.values())), ('  play', cnt['plays']), ('  dropped (skip)', cnt['skip']),
           ('  not decided (?)', cnt['?']), ('Plan rows', n),
           ('Dialogue lines', sum(1 for r in p.sh.rows if r.get('type') == 'Line' and not r.get('plan')))]
    path = argv[0] if argv else OUT
    S.write_book(path, 'Shining Force III: the switching point and the waterfall as one script (sample, 16 Nov 2026)',
                 [('Script', p.sh)], about_rows(p) + S.unmapped_about(p.sh), cov, cols=COLS, fills=FILLS)
    if not os.path.exists(path): path = path[:-5] + '_new.xlsx'
    write_questions(path)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
