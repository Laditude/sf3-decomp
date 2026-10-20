"""Characters and forces for the older emulator tests (rewritten 20 Oct 2026, build 81).

They were written for SF3X builds 3-10, whose test roster put the Masked Mage at id 91 (Synbios's stats rows,
the masked monk look 0x9F, NPC portrait 41) and the Blue and Red Monks at 125/126; today's roster
(patches/sf3x/characters_ext.json) holds other characters there. A test now defines the character it needs
in the data file's character table in RAM, at an id the roster leaves free (FREE, from 91: ids 61..90 are
battle map object slots), or looks one up in the roster by what it needs (ext). Forces are set to exactly the
members a test names (set_force), since the save states hold other parties than the sandbox's dumps did.
Call these after sf3xenv.sf3x_state (the character table and the force nibbles need SF3X booted)."""
import json, os
import paths

EXT = json.load(open(os.path.join(paths.SF3X, 'characters_ext.json'), encoding='utf-8'))['characters']
FREE = [i for i in range(91, 127) if i not in {e['id'] for e in EXT}]
MASKED_MAGE = FREE[0]
UNDEFINED = FREE[-1]                     # left undefined by every test
NIB_GET, NIB_SET = 0x0602A630, 0x0602A678


def ext(pred):
    """the first roster character for which pred(entry) holds"""
    return next(e for e in EXT if pred(e))


def meta_at(c, i): return c.rl(0x060367EC) + (i - 60) * 0x20


def define(c, i, base, cls=0, name='Test', look=0xFF, face=0xFF, looks=(0xFE, 0xFE), move=0xFF,
           recolour=(0, 0, 0), portraits=(0xFF, 0xFF, 0xFF)):
    """character i in the data file's table as build_sf3x.py build_datafile writes one (0x20 bytes: defined,
    base, look, face, class, looks after the promotions, movement, name, recolour sets, portrait per tier)"""
    m = bytearray(0x20)
    m[0] = 1; m[1] = base; m[2] = look; m[3] = face; m[4] = cls; m[5], m[6] = looks; m[7] = move
    n = name.encode('ascii')[:14]; m[8:8 + len(n)] = n
    m[0x18:0x1B] = bytes(recolour); m[0x1C:0x1F] = bytes(portraits)
    c.write_bytes(meta_at(c, i), bytes(m))
    return meta_at(c, i)


def masked_mage(c, i=MASKED_MAGE):
    """build 3-10's test character: Synbios's rows (class 0x00), the masked monk look (monster 0x9F) and its
    NPC portrait 41 (0x80 | 41), as the build gave him"""
    return define(c, i, base=0, cls=0, name='Masked Mage', look=0x9F, portraits=(0xA9, 0xA9, 0xA9))


def set_force(c, force, active=(), reserve=()):
    """force `force` (1..7) holds exactly these members (reserve: bit 3), everyone else out of it"""
    for i in list(range(60)) + list(range(61, 127)):
        if c.call(NIB_GET, i * 4) & 7 == force: c.call(NIB_SET, i * 4, 0)
    for i in active: c.call(NIB_SET, i * 4, force)
    for i in reserve: c.call(NIB_SET, i * 4, force | 8)
