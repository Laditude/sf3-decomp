"""Rogan in S2's battle 223 (Headland, X1BTL223), after the departure joined him (OPT_ROGAN_JOINS, rgn5, 9 Dec 2026): what the game draws for him.

    python -I emu/rogan_battle.py IMAGE.cue STATE... [--out DIR]

STATE: states emu/rogan_joins_play.py saves in the battle (battle223_300.state, _900, _2100) of a run that played the departure from the real
save (the join, the next scene by the game). For each state: the units on the field (character records with +0x99 set), Rogan's record and
his unit; the VDP1 command list is searched (emu/garosh_sprite_test.py's method: a textured RGB command whose pixels are within 3 per colour
channel of a decoded frame, share 0.9) for the frames of his Scenario 3 sets the image holds, CBP41.CHP (the battle map sprite set, party row
of X007) and CBF41.CHP (the field set), with CBP42.CHP (Spiriel's: another character) as the negative control. The portrait: his face
file KAO041.DAT block (X022's face table, face = id + 60 x tier) in the state's RAM and the face commands. Prints what is found; it never
asserts what the screen should be (the stills are looked at). SYNTHETIC steps: none (the states are the game's own)."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
for _d in ('port', 'disc'): sys.path.insert(0, os.path.join(HERE, '..', 'tools', _d))
import chpset
import garosh_sprite_test as G

CHARS, REC = 0x06033BE0, 0xB0


def frames_of(files, name, cid):
    sheet = files.get(name)
    if sheet is None: return None
    e = next((x for x in chpset.entries(sheet) if x['id'] == cid), None)
    if e is None: return None
    return e, [chpset.decode(sheet, f)[0] for f in chpset.offsets(sheet, e['ft'])]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('states', nargs='+')
    a = ap.parse_args()
    files = G.image_file(a.cue, 'CBP41.CHP', 'CBF41.CHP', 'CBP42.CHP', 'CBF42.CHP', 'KAO041.DAT')
    sets = {'CBP41 (Rogan battle map set)': frames_of(files, 'CBP41.CHP', 41), 'CBF41 (Rogan field set)': frames_of(files, 'CBF41.CHP', 41),
            'CBP42 (control: another character)': frames_of(files, 'CBP42.CHP', 42), 'CBF42 (control)': frames_of(files, 'CBF42.CHP', 42)}
    for st in a.states:
        print(f'--- {st}')
        import beetle
        c, s = beetle.load(st)
        on = [i for i in range(60) if c.rb(CHARS + REC * i + 0x99)]
        r = c.read_bytes(CHARS + REC * 41, REC)
        print(f'characters with a place on the field: {on}; Rogan: class {r[0x78]:#x} level {r[0x13]} HP {struct.unpack_from(">H", r, 0x82)[0]}/{struct.unpack_from(">H", r, 0x10)[0]} +0x97 side {r[0x97]} +0x99 {r[0x99]}')
        vram, cmds = G.commands(st)
        tex = G.textured(vram, cmds)
        print(f'{len(cmds)} VDP1 commands, {len(tex)} textured RGB')
        for name, v in sets.items():
            if v is None: print(f'  {name}: not in the image'); continue
            e, fr = v
            hit = G.best(tex, fr, e['w'], e['h'])
            print(f'  {name}: {len(fr)} frames {e["w"]}x{e["h"]}: ' + (f'FOUND command {hit[0]} frame {hit[1]} share {hit[2]:.2f}' if hit else 'absent'))
        kao = files.get('KAO041.DAT')
        if kao:
            ram = c.read_bytes(0x06080000, 0x20000)
            blk = kao[:64]
            print(f'  KAO041.DAT first 64 bytes in 0x06080000..+0x20000: {"FOUND" if blk in ram else "absent"}')


if __name__ == '__main__':
    main()
