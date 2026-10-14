"""The SF3Translation patch wizard's own patches, used as they are where they work with SF3Sync unchanged
(docs/BUGS_AND_FIXES.md). They are read from the player's wizard install at build time; nothing of
them is stored in this repository.

    WIZARD        default Patches folder (override with --wizard)
    dfr(path)     -> [(offset, old bytes, new bytes)] of a .DFR file (old empty = append, as the wizard)
    apply(data, records, what) -> patched bytes; every old byte is checked (SystemExit when one differs)

Scene fixes for the discs the port reads (tools/port/extract.py applies them to the extracted scene
files, so the conversion, retargeting and item renumbering carry them):
    SCENE_FIXES   {disc tag: [(patch folder, disc folder under it), ...]}
"""
import os

WIZARD = r'P:\Projects\Modding - SF3 Project\Translator\SF3Translation\SF3PatchWizardV25.1\Patches'

SCENE_FIXES = {
    # (the Elbesem Orb fix, X1RINJIN's storage fallback, is the port's own: tools/port/port_scenes.py S1 items)
    'S1': [('Storich Chicken Fix', 'MK-81383')],               # X1STRI_H: the chicken only once earned; Palsis as advisor
    'S2': [('Sc1 Character Stats in Sc2 Fix', 'GS-9188'),      # X1BTL229: the S1 characters' stats with their equipment
           ('Sc2 Battle 27 Barrel Fix', r'GS-9188\V2.000'),    # X1BTL227: the barrels' flags no longer shared with enemies
           ('Sc2 Syntesis with Saraband Key Fix', 'GS-9188')], # X1SAR_E5: Syntesis active at the arrest (the key)
}


def dfr(path):
    out = []
    for line in open(path, encoding='utf-8-sig'):
        r = line.split(';')[0].strip().split(',')
        if len(r) != 3 or not r[0].strip(): continue
        out.append((int(r[0], 16), bytes.fromhex(r[1].strip()), bytes.fromhex(r[2].strip())))
    return out


def apply(data, records, what):
    d = bytearray(data)
    for o, old, new in records:
        if not old:                                            # append (zero-padded to the offset)
            if len(d) < o: d.extend(b'\0' * (o - len(d)))
            d[o:o + len(new)] = new
            continue
        if bytes(d[o:o + len(old)]) != old:
            raise SystemExit(f'{what} +{o:X}: old bytes {bytes(d[o:o + len(old)]).hex()} differ from {old.hex()}')
        d[o:o + len(new)] = new
    return bytes(d)


def scene_fixes(tag, wizard=WIZARD):
    """{file name: [(patch, records)]} for a disc tag; patches missing from the install are left out"""
    out, missing = {}, []
    for patch, sub in SCENE_FIXES.get(tag, []):
        g = os.path.join(wizard, patch, sub)
        if not os.path.isdir(g): missing.append(patch); continue
        for fn in sorted(os.listdir(g)):
            if fn.upper().endswith('.DFR'): out.setdefault(fn[:-4], []).append((patch, dfr(os.path.join(g, fn))))
    return out, missing
