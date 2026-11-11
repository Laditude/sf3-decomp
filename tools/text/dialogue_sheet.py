"""The script of Scenarios 1-3 as a spreadsheet (11 Nov 2026): every dialogue line of every scene, with who says it.

    python -I tools/text/dialogue_sheet.py [OUT.xlsx]       (default Work/script/SF3_dialogue.xlsx)

Where the speaker comes from: the text rarely names one, so it is read from the scene's code, as the scene editor's
outline reads it (tools/scenes/outline.py through tools/editor/server.py template_info): a scene stores the first
message of a conversation in the current-message global and each say call shows the current message and adds 1
(docs/SCENE_API.md "Dialogue"). The say call's first argument is the speaker:
  0-59 a character (names from the bank's own name strings, 0x13A + id); 60 the scenario's leader;
  61 and up the scene's own actors: the cast table the same event places (cutscene_start / actors_add), else the
  room's people (header slot 3), named by sprite (scenes/npc_names.json, npc_names_proposed.json, dialogue faces);
  0x80 and up an enemy unit in battle (its monster's name); 0x800 | n a portrait with no actor; -1 no speaker.
People the player talks to come from the talk tables (header slot 1 and each set_talk table), with the story
condition the game checks first. Lines the outline can't place (a helper that takes the message id as an argument,
a branch it doesn't follow) are still listed, under their text bank, with no speaker.

Banks: S3 from the player's S3 disc, S1 and S2 from the ports' output (Work/port/S1bank, S2bank: the English text
in S3's layout), as the scene editor reads them.
"""
import os, re, sys, struct, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for d in ('tools/editor', 'tools/scenes', 'tools/text', 'tools/disc', 'emu'):
    sys.path.insert(0, os.path.join(ROOT, d))
import server, outline, x5lib
from paths import WORK

BANKS = [(1, 'Scenario 1'), (2, 'Scenario 2'), (0, 'Scenario 3')]
LEADER = {0: 'Julian', 1: 'Synbios', 2: 'Medion'}
CUR = {}                                  # the say call being read (outline.function's locals)


def clean(text, names):
    """the message as a reader sees it: names in, layout codes out, lines and pages kept"""
    t = text
    t = re.sub(r'\{0011\}\{([0-9A-F]{4})\}', lambda m: names.get(int(m.group(1), 16) - 1, f'[character {int(m.group(1), 16) - 1}]'), t)
    t = t.replace('{0010}', '[leader]').replace('{0012}', '[unit]').replace('{0013}', '[class]')
    t = t.replace('{0014}', '[item]').replace('{0015}', '[spell]').replace('{0016}', '[number]')
    t = t.replace('{0017}', '[place]').replace('{0018}', '[special]').replace('{0019}', '[friendship]')
    t = re.sub(r'\{001C\}\{[0-9A-F]{4}\}\{[0-9A-F]{4}\}', '[number]', t)
    t = re.sub(r'\{(0008|0009|000A|000B|000C|000F)\}\{[0-9A-F]{4}\}', '', t)    # format codes and their parameter
    t = t.replace('{0003}\n', '\n').replace('{0003}', '\n').replace('{0001}', '\n\n')
    t = re.sub(r'\{[0-9A-F]{4}\}', '', t)                                       # pauses, ends, layout codes
    t = re.sub(r'[ \t]+\n', '\n', t)
    return re.sub(r'\n{3,}', '\n\n', t).strip()


def face_names(bank):
    """{face id: character name} from characters_ext.json's dialogue faces (as server.npc_names)"""
    P = server.PORTRAITS; P.fresh()
    want = {1: 'S1', 2: 'S2'}.get(bank, 'S3'); out = {}
    for c, ch in sorted(P.ext.items()):
        for f in ch.get('dialogue_faces') or []:
            if f is None: continue
            m = re.fullmatch(r'(S[123]):(\d+)', str(f))
            fb, fn = (m.group(1), int(m.group(2))) if m else ('S3', int(str(f), 0))
            if fb == want: out.setdefault(fn, ch['name'])
    return out


def scene_lines(bank, row, names, npcn, faces, monsters):
    """[(event, speaker, speaker detail, message id, condition)] in the order the scene's code has them"""
    D = server.DISC
    r = D.row(row, bank)
    x1n, x1 = D.file(r['x1'], bank); x5n, x5d = D.file(r['x5'], bank)
    x5 = x5lib.X5(x5d, x5n)
    battle = bool(r['chp'])
    base = D.base(row, bank)
    room = {a['id']: (a['code'], a['label']) for a in base['actors']}
    said = collections.defaultdict(list)       # function start -> [(msg, args, nm)] in order
    def actor_name(who):
        f = sys._getframe(1).f_locals
        said[f['start']].append((f['msg'], list(f['args']), f['nm']))
        return f'@@{len(said[f["start"]]) - 1}@@'
    strings = ['' for _ in x5.strings]
    record = {}                                # local calls' arguments; helpers that take the message as an argument
    evs = outline.outline(x1, strings, actor_name, battle=battle, bank=bank, record=record)
    call_args, param_msg = record.get('call_args', {}), record.get('param_msg', {})
    by_addr = {e['address']: e for e in evs}
    # talk handlers the outline doesn't start from: those in tables an event or the story picks (set_talk, and tables
    # chosen at run time), often small stubs with no prologue for its scan to find; read them, and what they call
    t = server.template_info(row, bank)
    handlers = [(int(rw['handler'], 16), rw['actor']) for tt in t['talk_tables'] for rw in tt['rows'] if 'handler' in rw]
    handlers += [(m, k) for _, recs in find_talk_tables(x1, len(x5.strings)) for k, _, m in recs
                 if k < 0x10000 and outline.B <= m < outline.B + len(x1)]
    ctx = {'files': outline.PORT_OVL_FILES.get(bank), 'record': record}
    todo = [(a, f'talk to actor {k}') for a, k in handlers]
    while todo:
        a, title = todo.pop(0)
        if a in by_addr: continue
        lines, calls, _ = outline.function(x1, a, strings, actor_name, ovl_ctx=ctx)
        ev = {'title': title, 'address': a, 'lines': lines}
        evs.append(ev); by_addr[a] = ev
        todo += [(c, f'sub_{c:08X}') for c in calls if c not in by_addr]

    def speaker(who, args, nm, table):
        if who is None: return '', 'speaker not readable'
        w = who & 0xFFFFFFFF
        if w == 0xFFFFFFFF:
            if nm.startswith('say_face') and len(args) > 2 and args[2] is not None:
                return faces.get(args[2], f'portrait {args[2]}'), f'portrait {args[2]}, no actor'
            return '(no speaker)', 'window with no portrait'
        a = w & 0xFFF
        if a & 0x800:
            return faces.get(a & 0x7FF, f'portrait {a & 0x7FF}'), f'portrait {a & 0x7FF}, no actor'
        if a <= 59: return names.get(a, f'character {a}'), f'character {a}'
        if a == 60: return LEADER.get(bank, 'leader'), 'the force leader'
        if a >= 0x80 and battle:
            k = a - 0x80
            mid = monsters[k] if k < len(monsters) else None
            if mid is None: return f'enemy unit {k}', f'enemy unit {k}'
            nm_ =clean(x5lib.codes_to_text(x5.strings[0x648 + mid]), names) if 0x648 + mid < len(x5.strings) else ''
            return nm_ or f'monster {mid}', f'enemy unit {k} (monster 0x{mid:X})'
        if table is not None:
            npcs = [c for c in table if c > 59]
            i = a - 61
            if 0 <= i < len(npcs):
                c = npcs[i]
                return npcn.get(c, f'NPC (sprite 0x{c:X})'), f'cast actor {a} (sprite 0x{c:X})'
        if a in room:
            c, lab = room[a]
            return lab, f'room actor {a} (sprite 0x{c:X})'
        return f'actor {a}', f'actor {a}'

    out, blocks, done = [], [], set()          # blocks: (first message, speaker, detail, what) of shop-style blocks
    def keeper(a, role):
        if a is not None and a in room: return room[a][1], f'room actor {a} (sprite 0x{room[a][0]:X})'
        return role, role.lower()

    def walk(ev, title, msg, table, depth):
        """the event's lines in order; a call into one of the scene's own functions is read in place, so a helper that
        says the current message (a wrapper around say) gets each caller's message in turn"""
        rec = said.get(ev['address'], [])
        for li, l in enumerate(ev['lines']):
            m = re.match(r'MSG = 0x([0-9A-F]+)$', l)
            if m: msg = int(m.group(1), 16); continue
            m = re.match(r'(?:cutscene_start|actors_add)\((0x[0-9A-F]+)\)', l)
            if m:
                a = int(m.group(1), 16) - outline.B; codes = []
                while 0 <= a <= len(x1) - 24 and len(codes) < 40:
                    c = struct.unpack_from('>h', x1, a)[0]
                    if c == -1: break
                    codes.append(c); a += 24
                table = codes; continue
            m = re.match(r'(weapon_shop|item_shop)\((.*)\)', l)
            if m:
                v = [int(x, 0) if re.fullmatch(r'0x[0-9A-F]+|\d+', x) else None for x in m.group(2).split(', ')]
                who, det = keeper(v[0] if v else None, 'Weapon Dealer' if m.group(1) == 'weapon_shop' else 'Item Merchant')
                for x in v[2:4]:
                    if x is not None: blocks.append((x, who, det, m.group(1).replace('_', ' ')))
                continue
            m = re.match(r'(blacksmith|church_set_msgs)\((0x[0-9A-F]+)', l)
            if m:
                blocks.append((int(m.group(2), 16), 'Blacksmith' if m.group(1) == 'blacksmith' else 'Priest',
                               m.group(1).split('_')[0], m.group(1).split('_')[0])); continue
            m = re.match(r'call sub_([0-9A-F]{8})', l)
            if m:
                t = int(m.group(1), 16)
                sub = by_addr.get(t)
                if sub is not None and depth < 4:
                    given = msg
                    if t in param_msg:            # a helper that takes the message as an argument
                        v = (call_args.get((ev['address'], li)) or [None] * 4)[param_msg[t] - 4]
                        if v is not None and 0x100 <= v < len(x5.strings): given = v
                    msg = walk(sub, title, given, table, depth + 1)
                continue
            m = re.search(r'@@(\d+)@@', l)
            if m:
                rmsg, args, nm = rec[int(m.group(1))]
                use = rmsg if rmsg is not None else msg
                if rmsg is not None or msg is not None:
                    if use not in done:
                        who, detail = speaker(args[0] if args else None, args, nm, table)
                        out.append((title, who, detail, use, '')); done.add(use)
                if rmsg is not None: msg = rmsg + 1
                elif msg is not None: msg += 1
        return msg
    for ev in evs:                              # the scene's events, each with the functions it calls read in place
        if not ev['title'].startswith('sub_'): walk(ev, ev['title'], None, None, 0)
    for ev in evs:                              # and any function's own conversations nothing above reached
        if ev['title'].startswith('sub_'): walk(ev, ev['title'], None, None, 0)
    # the talk tables: a person's line by story state (the header's, each an event sets, and any other table of the
    # same shape in the file: inns, bars and HQs choose one per story stage at run time)
    tables =[(int(tt['addr'], 16), tt['source'], [(rw['actor'], rw['cond'], rw['msg']) for rw in tt['rows'] if 'msg' in rw])
              for tt in t['talk_tables']]
    known = {a for a, _, _ in tables}
    for a, recs in find_talk_tables(x1, len(x5.strings)):
        if not any(abs(a - k) < 12 * len(recs) for k in known):
            tables.append((a, 'found', [(k, c, m) for k, c, m in recs if k < 0x10000 and 0x100 <= m < len(x5.strings)]))
    for addr, source, rows in tables:
        for a, c, m in rows:
            if a in room: who, detail = room[a][1], f'room actor {a} (sprite 0x{room[a][0]:X})'
            elif a <= 59: who, detail = names.get(a, f'character {a}'), f'character {a}'
            else: who, detail = f'actor {a}', f'actor {a}'
            cond = '' if c == 0xFFFF else (f'while flag 0x{c & 0xFFF:X} is set' if c & 0x1000 else f'while flag 0x{c:X} is clear')
            src = {'header': 'talk', 'set_talk': f'talk (table 0x{addr:08X}, set by an event)'}.get(
                source, f'talk (table 0x{addr:08X}, chosen by the story)')
            if m not in done: out.append((src, who, detail, m, cond)); done.add(m)
    return x1n, x5n, x5, out, blocks


def find_talk_tables(x1, n):
    """[(address, [(key, cond, action)])]: every run of 12-byte talk records in the file (docs/ENGINE_NOTES.md "Field
    scene header": {u32 key, u16 condition, u16 0, u32 action}, ended by 0xFFFF0000) with at least two records and a
    message under an actor key"""
    B, out, o = outline.B, [], 0
    while o + 12 <= len(x1):
        recs, a, ok = [], o, True
        while a + 12 <= len(x1):
            key, cond, pad, act = struct.unpack_from('>IHHI', x1, a)
            if key == 0xFFFF0000: break
            if pad or not (key < 0x10000 or (key >> 16) & 0xFFF in (1, 2, 3, 0x13, 0x101)): ok = False; break
            if not (0x100 <= act < n or B <= act < B + len(x1) or act >> 24 in (0, 1, 2)): ok = False; break
            recs.append((key, cond, act)); a += 12
        if (ok and a + 4 <= len(x1) and len(recs) >= 2 and struct.unpack_from('>I', x1, a)[0] == 0xFFFF0000
                and any(k < 0x10000 and 0x100 <= m < n for k, _, m in recs)):
            out.append((B + o, recs)); o = a + 4
        else:
            o += 4
    return out


def build(path):
    from openpyxl import Workbook
    from openpyxl.styles import Font, Alignment, PatternFill
    from openpyxl.utils import get_column_letter
    wb = Workbook()
    about = wb.active; about.title = 'About'
    HEAD = ['Line', 'Scene', 'Scene file', 'Place', 'Event', 'Speaker', 'Text', 'Message', 'Text bank', 'Speaker source',
            'Condition', 'Notes']
    WIDTH = [7, 7, 15, 24, 34, 20, 70, 9, 14, 30, 24, 30]
    stats = []
    for bank, title in BANKS:
        D = server.DISC
        ws = wb.create_sheet(title)
        ws.append(HEAD)
        for c in range(1, len(HEAD) + 1):
            ws.cell(1, c).font = Font(name='Arial', bold=True, color='FFFFFF')
            ws.cell(1, c).fill = PatternFill('solid', start_color='305496')
            ws.column_dimensions[get_column_letter(c)].width = WIDTH[c - 1]
        rows = D.rows(bank)
        placed = collections.defaultdict(dict)   # bank file -> {message id: its record in `recs`}
        banks = {}                               # bank file -> (x5, names, dialogue start, scene rows using it)
        bstarts = collections.defaultdict(dict)  # bank file -> {first message of a shop-style block: (speaker, ...)}
        seen_x1 = {}
        recs = []                                # [scene, file, place, event, speaker, text, msg, bank, detail, cond, notes]
        for rr in rows:
            row = rr['row']
            try:
                r = D.row(row, bank)
                x5n = D.file(r['x5'], bank)[0]
            except Exception:
                continue
            key = (r['x1'], r['x5'])
            if key in seen_x1:                   # the same files as an earlier row: listed there
                seen_x1[key].append(row); continue
            names = {v: k.title() for k, v in D.names(r['x5'], bank).items()}
            try:
                npcn = server.npc_names(bank)
                faces = face_names(bank)
                monsters = []
                if r['chp']:
                    x1 = D.file(r['x1'], bank)[1]
                    tabs = server.battle_info_tables(x1)
                    monsters = [s['id'] for s in (tabs[0]['slots'] if tabs else []) if s['id'] >= 0]   # units 0x80 on
                x1n, x5n, x5, lines, blocks = scene_lines(bank, row, names, npcn, faces, monsters)
            except Exception as e:
                print(f'{title} row {row}: {type(e).__name__}: {e}', flush=True)
                continue
            seen_x1[key] = [row]
            ds = x5_dialogue_start(bank, x5n, x5, bool(r['chp']))
            banks.setdefault(x5n, (x5, names, ds, []))[3].append(row)
            place = place_name(bank, row, x5, names)
            x1disp = D.room_name(row, bank) or x1n
            first = len(recs)
            for ev, who, detail, msg, cond in lines:
                if msg is None or not (0 <= msg < len(x5.strings)) or msg in placed[x5n]:
                    continue                     # computed ids: listed with their neighbours below
                text = clean(x5lib.codes_to_text(x5.strings[msg]), names)
                rec = [row, x1disp, place, ev, who, text, msg, x5n, detail, cond, '']
                placed[x5n][msg] = rec; recs.append(rec)
            for m, who, det, what in blocks:
                if 0 <= m < len(x5.strings):
                    bstarts[x5n].setdefault(m, (row, x1disp, place, what, who, det))
                    if m not in placed[x5n]:
                        rec = [row, x1disp, place, what, who, clean(x5lib.codes_to_text(x5.strings[m]), names), m, x5n,
                               det, '', '']
                        placed[x5n][m] = rec; recs.append(rec)
            for rec in recs[first:]: rec.append(key)
        for key, users in seen_x1.items():       # rows that run the same files
            if len(users) > 1:
                for rec in recs:
                    if rec[11] == key: rec[10] = 'also scenes ' + ', '.join(str(u) for u in users[1:])
        # the lines no scene's code placed: after the line before them in their text bank (a conversation the reading
        # cut short, a shop's lines after its first), with the keeper as speaker in a shop-style block
        after = collections.defaultdict(list)    # id(record) -> records to insert after it
        tail = []
        unplaced = 0
        for x5n, (x5, names, ds, users) in sorted(banks.items()):
            prev, block = None, None
            for i in range(ds, len(x5.strings)):
                if i in bstarts[x5n]: block = bstarts[x5n][i]
                if i in placed[x5n]:
                    prev = placed[x5n][i]
                    if i not in bstarts[x5n] and prev[3] not in ('weapon shop', 'item shop', 'blacksmith', 'church'): block = None
                    continue
                text = clean(x5lib.codes_to_text(x5.strings[i]), names)
                if not text: continue
                unplaced += 1
                if block is not None:
                    sc, f, pl, what, who, det = block
                    rec = [sc, f, pl, what + ' (the lines after its first)', who, text, i, x5n, det, '', '']
                elif prev is not None:
                    rec = [prev[0], prev[1], prev[2], prev[3] + ' (follows the line above; speaker not read)', '', text, i,
                           x5n, '', '', '']
                else:
                    rec = ['', '', '', '(not placed: no scene code read reaches it)', '', text, i, x5n, '', '',
                           'text bank of scenes ' + ', '.join(str(u) for u in users)]
                if prev is not None: after[id(prev)].append(rec); prev = rec
                else: tail.append(rec)
                placed[x5n][i] = rec
        final = []
        def put(rec):
            final.append(rec)
            for r_ in after.pop(id(rec), []): put(r_)
        for rec in recs: put(rec)
        final += tail
        n = spoken = 0
        for rec in final:
            n += 1
            who = rec[4]
            spoken += bool(who and who != '(no speaker)')
            ws.append([n, rec[0], rec[1], rec[2], rec[3], who, rec[5], f'0x{rec[6]:X}', rec[7], rec[8], rec[9], rec[10]])
        for row_ in ws.iter_rows(min_row=2):
            for c in row_:
                c.font = Font(name='Arial', size=10)
                c.alignment = Alignment(vertical='top', wrap_text=c.column in (4, 5, 7, 10, 11, 12))
        ws.freeze_panes = 'A2'
        ws.auto_filter.ref = f'A1:{get_column_letter(len(HEAD))}{ws.max_row}'
        stats.append((title, n, spoken, unplaced))
        print(f'{title}: {n} lines, {spoken} with a speaker, {unplaced} not placed', flush=True)
    # the About sheet: what the columns mean, and counts (formulas over the scenario sheets)
    A = about
    A['A1'] = 'Shining Force III: the script of Scenarios 1-3'; A['A1'].font = Font(name='Arial', bold=True, size=14)
    notes = [
        ('Made', 'From the player\'s discs by tools/text/dialogue_sheet.py (S3: the S3 disc; S1 and S2: the English text '
                 'of the ports, in S3\'s layout). Regenerate it after text changes.'),
        ('Line', 'Running number within the scenario: the order of the scene table, then the order of each scene\'s code.'),
        ('Scene', 'The scene-table row (the scene number the game and the debug menu use).'),
        ('Scene file / Place', 'The scene\'s code file and its place name.'),
        ('Event', 'Where in the scene the line is: on enter, a battle slot (battle start, after an action, victory...), '
                  'a subroutine, or "talk" for a person the player talks to.'),
        ('Speaker', 'Who says it, read from the scene\'s code (each say call names its speaker). "(no speaker)" is a window '
                    'with no portrait (narration, signs). Townspeople have the names the scene editor gives their '
                    'sprites (e.g. "Old Woman"). Shopkeepers, the blacksmith and priests speak their whole block of '
                    'lines. Empty: the code reader could not tell; such a line sits right after the line it follows '
                    'in the text, with "speaker not read" in Event, so the conversation still reads in order.'),
        ('Text', 'The line as shown: character names filled in; [leader], [item], [number] etc. where the game fills '
                 'in a value; a line break where the window breaks; a blank line between pages.'),
        ('Message / Text bank', 'The message id in the scene\'s text bank (X5 file).'),
        ('Speaker source', 'How the speaker was found: a character id, the force leader, a cast actor and its sprite, a '
                           'room actor, an enemy unit and its monster, or a portrait with no actor.'),
        ('Condition', 'For talk lines: the story flag the game checks (the first row that holds is used).'),
        ('Notes', 'Other scenes that run the same files; for lines no scene places: the scenes that use that text bank.'),
        ('Limits', 'The code is read straight through: both sides of a branch appear one after the other, so lines '
                   'that depend on the story state or a choice are all listed in order. Scenes that share a file '
                   '(the same code and text) are listed once, under the first scene number.'),
    ]
    for i, (k, v) in enumerate(notes, start=3):
        A.cell(i, 1, k).font = Font(name='Arial', bold=True); A.cell(i, 2, v).font = Font(name='Arial')
        A.cell(i, 2).alignment = Alignment(wrap_text=True, vertical='top'); A.cell(i, 1).alignment = Alignment(vertical='top')
    r0 = len(notes) + 5
    A.cell(r0, 1, 'Counts').font = Font(name='Arial', bold=True, size=12)
    for j, h in enumerate(['Scenario', 'Lines', 'With a speaker', 'No speaker (narration)', 'Talk lines',
                           'Speaker not read'], start=1):
        A.cell(r0 + 1, j, h).font = Font(name='Arial', bold=True)
    for i, (title, n, spoken, unplaced) in enumerate(stats, start=r0 + 2):
        q = f"'{title}'"
        A.cell(i, 1, title)
        A.cell(i, 2, f'=COUNTA({q}!A:A)-1')
        A.cell(i, 3, f'=COUNTIFS({q}!F:F,"<>",{q}!F:F,"<>(no speaker)")-1')
        A.cell(i, 4, f'=COUNTIF({q}!F:F,"(no speaker)")')
        A.cell(i, 5, f'=COUNTIF({q}!E:E,"talk*")')
        A.cell(i, 6, f'=COUNTIF({q}!E:E,"*speaker not read*")+COUNTIF({q}!E:E,"(not placed*")')
        for j in range(1, 7): A.cell(i, j).font = Font(name='Arial')
    A.column_dimensions['A'].width = 22; A.column_dimensions['B'].width = 110
    for c in 'CDEF': A.column_dimensions[c].width = 16
    os.makedirs(os.path.dirname(path), exist_ok=True)
    wb.calculation.fullCalcOnLoad = True         # the About counts are formulas: computed when the sheet opens
    wb.save(path)
    print('wrote', path)


def x5_dialogue_start(bank, x5n, x5, battle=False):
    """the bank's first dialogue id (Work/text/ranges_<D>.json for S3; the ported banks keep S3's family starts)"""
    import json
    tag = {0: 'S3', 1: 'S1', 2: 'S2'}[bank]
    p = os.path.join(WORK, 'text', f'ranges_{tag}.json')
    ds = json.load(open(p))['dialogue_start'] if os.path.exists(p) else {}
    v = ds.get(x5n) if bank == 0 else None
    if v is not None: return int(v, 16) if isinstance(v, str) else int(v)
    return min(0x985 if battle else 0x966, len(x5.strings))     # the ports keep S3's two families' shared ranges


SOURCE_PLACES = {1: ('S1', 0x593), 2: ('S2', 0x1E5)}     # tools/port/port_scenes.py: the source disc's place names
_SRC_STRINGS = {}


def place_name(bank, row, x5, names):
    """the row's place name: S3's string 0x20A + row (docs/TEXT_BANKS.md); a ported bank's from its own disc's text
    banks (every one holds them), message `places` + row"""
    if bank in SOURCE_PLACES:
        tag, off = SOURCE_PLACES[bank]
        if tag not in _SRC_STRINGS:
            name, _, data = next(x5lib.iter_x5(tag))
            _SRC_STRINGS[tag] = x5lib.X5(data, name).strings
        strings, i = _SRC_STRINGS[tag], off + row
    else:
        strings, i = x5.strings, 0x20A + row
    if 0 <= i < len(strings):
        t = clean(x5lib.codes_to_text(strings[i]), names)
        if t and len(t) < 40 and '\n' not in t: return t
    return ''


if __name__ == '__main__':
    build(sys.argv[1] if len(sys.argv) > 1 else os.path.join(WORK, 'script', 'SF3_dialogue.xlsx'))
