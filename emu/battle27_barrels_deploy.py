"""Battle 27 barrels: S3's X012 deployment (0x06074EC0, tables 2 and 4) from the S2 state sc33_load (the port's scene
build: S3's engine), the X1BTL227 scene image built off and on, with one of the barrel flags set. Prints each barrel
unit's on-field byte (+0x99) and HP (+0x82): a barrel deployed broken is off the field with HP 0."""
import csv
import sys
REPO = r"P:/Projects/Modding - SF3 Project/SF3Sync/sf3sync"
sys.path.insert(0, REPO + "/emu"); sys.path.insert(0, REPO + "/tools"); sys.path.insert(0, REPO + "/tools/sh2")
from funcdiff import Runner

B = r"P:/Projects/Modding - SF3 Project/Work/tmp/main/b27/"
STATE = r"P:/Projects/Modding - SF3 Project/Work/decomp_build/S2/scenes/states/sc33_load.state"
X12 = open(r"P:/Projects/Modding - SF3 Project/Disc files/s3/X012.BIN", "rb").read()
BASE, SP = 0x0605E000, 0x060FF400
CSV = r"P:/Projects/Modding - SF3 Project/Work/data/S2/battle_units.csv"
LABEL = {}                                    # cell -> "table N slot M (csv flag)"
for r in csv.DictReader(open(CSV)):
    if r["file"] == "X1BTL227.BIN" and r["unit"] == "0x005F" and r["slot"] in ("33", "34"):
        LABEL[(int(r["x"]) * 256, int(r["y"]) * 256)] = "table %s slot %s (disc flag %s)" % (r["table"], r["slot"], r["param"])


def run(image, flags):
    rn = Runner(STATE, BASE, len(image))
    rn.restore()
    c = rn.c
    c.write_bytes(0x06070000, X12)
    c.write_bytes(BASE, image)
    for f in flags:
        c.call(0x0602A09C, f, sp=SP)              # x002_flag_set
    c.write_bytes(0x0607FF30, (0x80).to_bytes(2, "big"))
    for k in (2, 4):
        c.call(0x06074EC0, k, sp=SP)              # x012_deploy_monsters, the tables in order as export 8 does
    out = {}
    for u in range(0x80, 0xBC):
        r = c.call(0x0602A084, u, sp=SP)          # x002_record_stub
        pos = (c.rw(r + 0x7C), c.rw(r + 0x7E))
        if pos in LABEL:
            out[LABEL[pos]] = "%s" % ("BROKEN (off field, HP 0)" if (c.rb(r + 0x99) == 0 and c.rw(r + 0x82) == 0) else "deployed (on field, HP %d)" % c.rw(r + 0x82))
    return out


for name in ("off", "on"):
    img = open(B + name + "/X1BTL227.BIN", "rb").read()
    for flags in ((), (0x92D,), (0x92E,), (0x927,), (0x918,)):
        print("option", name, "flags set", [hex(f) for f in flags])
        for k, v in sorted(run(img, flags).items()):
            print("    ", k, "->", v)
