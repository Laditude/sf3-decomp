# Text banks (X5*.BIN): format, message-id map, encoder, merge plan

Status 12 Oct 2026. All findings measured on the translated discs (S1 MK-81383, S2 GS-9188,
S3 GS-9203, PD 6106979, translation v25.1) with the Japanese/US originals as reference.
Tools: `sf3sync/tools/text/`. Extracted data and reports: `Work/text/` (game text, never in the repo).

## 1. Results in short

- **Format fully understood and validated.** Every X5 file on all nine discs decodes
  (1,363,369 strings, 0 declared-length errors; the fast table decoder is checked against a
  bit-by-bit decoder that mirrors X003 0x0603935C on every string).
- **Encoder done.** `x5encode.py` rebuilds all 251 translated X5 files (S1 82, S2 85, S3 75, PD 9)
  **byte-for-byte identical** to the disc. Its Huffman construction matches the translation team's
  tool. Japanese originals round-trip with identical strings; some are also byte-identical
  (S2JP 41/85, S3JP 34/75, PDJP 1/9 — Sega's tool broke ties differently). Building from the
  editable JSON also works: `x5encode.py build` on `Work/text/S3/json/X5MAYA.json`, with the
  fonts from X5SAMPLE, gives the disc file byte for byte.
- **RAM limit: 64 KB.** X5 is loaded at 0x00200000. The scene's CHR file is loaded right after
  it at 0x00210000. Largest translated file: 45,916 bytes (S3 X5FUTTO, 19.6 KB free). Sega's
  Japanese S3 banks reach 65,488 bytes, 48 bytes below the limit.
- **Every bank = engine-shared part + its own dialogue.** In S3, ids 0x000-0x89C are identical in
  all 71 regular banks: menus, names, descriptions. Ids 0x89D-0x965/0x984 come in two families:
  56 *field* banks and 15 *battle* banks. Each bank's own dialogue starts at 0x966 (field) or
  0x985 (battle) and runs for 3-253 strings. The shared part is about 27 KB of every file.
- **S1/S2/PD use the same scheme with the tables at other ids.** Dialogue starts at S1
  0x831/0x850, S2 0x8CC/0x8E6, PD 0x857/0x78E (field/battle). Ported dialogue has to be
  renumbered; there is no way around it.
- **Scenes reference dialogue by its first id.** The scene stores a 32-bit literal into the
  current-message global, and X022's talk function prints it and increments it. A dialogue block
  can therefore move by a constant shift. `x5refs.py` finds the sites and `apply_shift()` patches them.
- **Recommendation:** each ported scene gets an S3-layout bank. It holds S3's shared ranges for
  its family (with the merged game's names), followed by the ported dialogue moved to S3's
  dialogue start. Enlarged name tables go to the cartridge through SF3X. `x5port.py` builds these
  banks. All S1/S2/PD banks fit: the largest ported bank is 48,044 bytes, leaving 17.5 KB.

## 2. Tools (`sf3sync/tools/text/`)

| Tool | Use |
|---|---|
| `x5lib.py` | Library: disc access (`DISCS`, `iter_x5`), `X5(data)` parser and decoder (both layouts), `encode(strings, font_base, font_kanji)`, text codec `codes_to_text` / `text_to_codes`, `CTRL_PARAMS`, JSON dump and load. |
| `x5dump.py TAG… [--check]` | Extracts every X5 from a disc into `Work/text/TAG/raw/`, plus `json/` (editable, loadable), `txt/` (id, coded length, text) and `summary.csv`. `--check` re-decodes every string with the reference decoder. |
| `x5encode.py verify TAG… [--csv]` | Round trip decode → encode → decode for every X5 on a disc, with sizes against the 64 KB area (`Work/text/roundtrip.csv`). |
| `x5encode.py build STRINGS.json --font-from SRC.BIN -o OUT.BIN` | Builds an X5 from text, taking the fonts from any S2-layout X5. |
| `x5ranges.py TAG… [--align-to S3]` | Message-id map: outlier banks, families, shared, family and variant runs, dialogue start and count per bank, scene table, and alignment against another disc (`Work/text/ranges_TAG.txt/.json`). |
| `x5refs.py TAG… [--all]` | Message-id literals in every scene file, classified by use (`Work/text/msgrefs_TAG.csv`). `apply_shift()` patches the literal pool. |
| `x5port.py TAG BANK [-o] [--start] [--charmap]` / `--all` | Builds the S3-layout bank for a ported bank and prints the id shift; `--all` writes the size report (`Work/text/port_sizes_TAG.csv`). |

Everything reads the player's own discs at build time; nothing from the discs is in the repo.
`sf3sync/tools/x5decode.py` (older) treats the last block-table entry as an end pointer. It is
not one: see §3.

## 3. X5 file format

### Layout "S2": S2, S3, PD and the translated S1 disc

The header is triplets of u32 `(pointer, 0, 0)`. Pointers are RAM addresses: file offset + 0x00200000.

| Header | Engine reads | Content |
|---|---|---|
| hdr[0] (0x200000) | X003 glyph draw 0x06038A02 | Base font: 224 glyphs × 26 bytes (u16 width, then 12 rows of u16, MSB = left pixel). Codes 0x20-0xFF, glyph = font + (code-0x20)×26. |
| hdr[3] (0x20000C) | X003 0x060389E4 | Kanji font: 24 bytes per 12×12 glyph (12 u16 rows). Code 0x100+n, fixed advance 14. |
| hdr[6] (0x200018) | X003 0x0603946C / 0x06039604 | Context table: 256 × (u32 leaves ptr, u32 tree ptr). 0/0 marks an unused context. |
| hdr[9] (0x200024) | X003 0x06039354 / 0x060394EC | Block table: pointer to string 0, 256, 512 … There is **no end entry**. The last block runs to the table itself; files have 1,724-2,693 strings, not a fixed count. |

**File order:** header (0x30), base font (0x30-0x16F0), kanji glyphs, then the Huffman data per
context (leaves bytes, then tree bytes, contexts in ascending order, byte-aligned, no gaps). Pad
to 16, then the context table (0x800), then the strings. Pad the strings with zero bytes to 16,
then the block table, which ends the file. The encoder reproduces this exactly.

**Huffman coding:**
- The context is the previous decoded *byte*, reset to 0 at each string start.
- A message is a sequence of big-endian 16-bit codes. The high byte is coded in the context of
  the previous code's low byte; the low byte in the context of the high byte.
- Tree: preorder bits, MSB first; 0 = internal node, 1 = leaf. Leaves are listed in preorder.
- Data bits are MSB first: 0 = left, 1 = right. The decoder skips a left subtree by counting
  its leaves.
- A one-leaf tree (`1`) costs zero bits. In the translation every high byte is 0x00, so most
  contexts are one-leaf trees, which makes this almost order-0 coding.
- The translator's trees equal a `heapq` Huffman: symbols sorted, ties broken by insertion
  order, first popped = left. That is why the rebuild is byte-identical.

**Strings:**
- Each string is 1 length byte (the number of coded bytes that follow), then the coded bytes,
  byte-aligned, ending with code 0x0000.
- The length byte is used **only for skipping**. X003 0x060392F0 opens id N as: block = N>>8
  (signed rounding via 0x06020DFC), take the block-table entry, skip N&0xFF strings by their
  length bytes, decode from +1. There is no bounds check.
- A string must therefore code to ≤ 255 bytes. The longest on any translated disc is 156; on
  the Japanese discs, 235. `encode()` raises an error above 255 unless the length is never used
  (the last string of a block or of the bank).

**Two independent readers in X003 (S3):**
- **A** (main message): open 0x060392F0, byte 0x0603935C, code 0x060392CC. State at 0x0603B6D8-E4.
- **B** (nested): open 0x06039494, byte 0x060394F4, code 0x06039470. State at 0x0603B6E5-EC.
  The message expander uses B to fetch names while A is mid-message (codes 0x12-0x19 go
  through 0x06039C94). X033 also uses B, through slot 31, to copy default character names
  (0x13A + id) into the character records.
- SF3X build 19 serves data-file names through **both** readers: ids 0xB00 + class and
  0xC00 + special.

### Layout "S1": original S1 discs only (US and JP)

- 9-word header (0x24 bytes): hdr[0] glyph table, hdr[3] context table, hdr[6] block table.
  The "hdr[9]" value 0x00050000/0x00090000 is really the first glyph's bytes.
- There is no kanji section. One glyph table covers every code ≥ 0x20:
  - US: 30-byte records (u16 width + 14 rows), 224 glyphs, 4 font variants.
  - JP: 28-byte records; the table holds the kana and kanji each file uses, so it differs per file.
- Huffman coding, strings and block table are as in layout S2. All 164 files decode with no errors.
- The translation re-encoded S1's banks in layout S2 (26-byte, 12-row glyphs). It also patched S1
  X003: literals 0x200018→0x200024 and 0x20000C→0x200018, and glyph size 30→26. S1 X003 has no
  kanji path in either version. **The project only ever needs layout S2.**

### Fonts

- All 251 translated X5 files carry the **same** base font (md5 33160191…) and **no kanji
  glyphs**. Only ASCII 0x20-0x7E is used, plus control codes. PD alone uses 0x80-0x84 (D-pad
  arrow glyphs) in five strings.
- The JP S2/S3/PD discs share one base font. Each file carries only the kanji it uses (595-731
  glyphs), so **kanji codes are file-local indices**: 0x100+n means different characters in
  different files.
- For the merged game, one font copy serves every bank. Since hdr[0] and hdr[3] are pointers
  read at run time, a later SF3X could point them at a single cartridge copy and save 5.8 KB per bank.

## 4. Message-id map

`Work/text/ranges_S3.txt` has the per-bank detail. Table bases are confirmed in the S3 engine:
X003's expander 0x060398B4 adds 0x648, 0x19F, 0x51C, 0x4D2, 0x20A, 0x71B and 0x185, and X033
adds 0x13A.

### S3 (GS-9203 translated): engine-shared ranges, identical in all 71 regular banks unless noted

| Ids | Content |
|---|---|
| 000-02D | save/load/record screens |
| 02E-03D | name entry, gold, join/receive messages |
| 03E-075 | command menus (field, HQ, shop, battle, equip, reserves) |
| 076-0E3 | yes/no, status screen labels, status effects and descriptions |
| 0E4-0F9 | item categories, list titles |
| 0FA-139 | configuration, title/save menus, name-code helpers |
| 13A-175 | character names, 0x13A + character id (60) |
| 176-19E | support/friendship names, bonus descriptions, save prompts |
| 19F-209 | class names, 0x19F + class (0x00-0x6A) |
| 20A-2B2 | location names, 0x20A + scene-table row (169) |
| 2B3-35B | scene debug names, 0x2B3 + row |
| 35C-3A5 | spell descriptions, 0x35C + spell (74) |
| 3A6-4D1 | item descriptions, 0x3A6 + item (300) |
| 4D2-51B | spell names, 0x4D2 + spell (74) |
| 51C-647 | item names, 0x51C + item (300) |
| 648-71A | monster names, 0x648 + monster (211) |
| 71B-81A | special names, 0x71B + special (256) |
| 81B-89C | weapon/equipment type names, 0x81B + type |
| 89D-965 | **field family** (56 banks): item use/give/drop, HQ/church/shop UI, field messages |
| 89D-984 | **battle family** (15 banks: X5BTL3xx, BTL99, BTL399, LEMON, NISI): battle messages, then equip/chest/recruit messages |
| 966… / 985… | **the bank's own dialogue**, 3-253 strings (field / battle) |

**Variants and special banks:**
- Translation inconsistencies between the families: ids 0x819/0x81A (special names, "?" in
  battle banks) and 0x825/0x84F (Knife/Dagger, Cestus/Knuckle). They are identical in Japanese.
  X5DREAM differs at 0x21C.
- Four outlier banks have their own older layout (shifted tables): X5OP201, X5FED89, X5NEOPRO,
  X5JINMEI. Only X5FED89 is in the scene table (row 70); the others look like leftovers. S2's
  X5JINMEI (opening/dream/ending) is also an outlier.
- Which family a scene needs: real battles (X1BTL301-339, DESUTO, DORA, BORO, SNDN00) use battle
  banks. Field maps, including X1BTL87-96, BTLA3/A5/AHL and JASN, and towns and cutscenes use field banks.
- The boot/title bank is X5SAMPLE: file 0x314, loaded at 0x00200000 by 1ST's load table (literals 0x0601030C/0x06010310).

### The same tables in S1/S2/PD (aligned by identical strings, `ranges_*.txt`)

| Table | S1 | S2 | S3 | PD |
|---|---|---|---|---|
| system/menus | 000-136 (S3 order, shift 0..+3) | 000-139 (= S3) | 000-139 | 000-139 (= S3) |
| character names | 137 | 13A | 13A | 13A |
| class names | 19C (70) | 19F | 19F | 19F |
| location names | ≈593 (after specials) | 1E8 | 20A | ≈20B |
| spell descriptions | 1E2 (52) | 381 (61) | 35C (74) | 247 (77) |
| item descriptions | 216 (256) | 3BE (256) | 3A6 (300) | 294 |
| spell names | 316 | 4BE | 4D2 | 3C0 |
| item names | 34A (256) | 4FB (256) | 51C (300) | 40D |
| monster names | 44A | 5FB | 648 | 539 |
| special names | 4D7 (188) | 6B9 (201) | 71B (256) | 60C |
| weapon types | 6ED | 782 | 81B | 70C |
| field/battle messages | 770 | 804 | 89D | 78E |
| dialogue start field / battle | 831 / 850 | 8CC / 8E6 | 966 / 985 | 857 / 78E |

How the scenarios line up:
- Same ids as S3: S2 and PD up to the class names; S1 is close (+3) up to there.
- Shifted: everything after (S3 id − source id). S1 is +0x12D…+0x244, S2 −0x25…+0x99,
  PD +0x10F…+0x115 (the memory note's "PD shifted −271" is the same thing seen from S3 to PD).
- The names themselves differ: S1/S2/S3 monster and item ids do not match. Only the 60-character
  list is common (S1 diverges after Medion, 0x14).
- S2 has a third group of 2-9 HQ banks that share extra HQ conversations above 0x8CC.
  `x5port` takes them as dialogue from the family start.
- S1 and S2 dialogue overlaps S3's shared ids (S1 0x831+ against S3 weapon types and field
  messages), which is why renumbering is unavoidable.

### Control codes (S3 expander X003 0x060398B4, jump table 0x0603990C)

| Codes | Meaning |
|---|---|
| 0x00 | end |
| 0x01, 0x02, 0x1E | end variants (wait or close) |
| 0x03 | new line |
| 0x05, 0x06, 0x07 | layout codes, copied through to the printer |
| 0x08-0x0C, 0x0F | format codes with **1 parameter word** |
| 0x1C | 2 parameters (formatted number) |
| 0x10 | force leader's name |
| **0x11 P** | name of **character P-1** from the character records. Used 1.4-2.4k times per scenario. S2 also uses it for faction pseudo-characters (Imperial, Republic, …), so the parameter must go through the merged roster map; `x5port --charmap` does this |
| 0x12 | unit name from text parameter 1 (character id ≤ 59, else monster 0x648 + monster) |
| 0x13 | class name, 0x19F + p3 |
| 0x14 | item name, 0x51C + (p2 & 0x1FF) |
| 0x15 | spell name, 0x4D2 + (p4 & 0x7F) |
| 0x16 | number (p5) |
| 0x17 | location, 0x20A + p6 |
| 0x18 | special, 0x71B + p7 |
| 0x19 | friendship level, 0x185 + p8 |
| 0x1A | formatted value |

Parameter words are stored +1. `codes_to_text` writes every non-ASCII code and every parameter
word as `{XXXX}`, so the editable text round-trips exactly.

## 5. How scene code references messages (for the converter)

**The current-message global and the talk function.** The global is S1 0x06022144, S2
0x06023984, S3 0x06023B04, PD 0x06023AD4. Only X022 reads it. Example from S3 X1BTL304 at
0x0605E44A:
- `mov.l @(lit),r2` loads 0x06023AF0.
- `mov.l @(lit),r1` loads **0x000009A8**.
- `mov.l r1,@(20,r2)` stores it to the global.
- `jsr @r9` calls 0x060700E4 (X022 → 0x0607101C), several times.

X022 0x06070FE4 reads the global, prints it with X003 slot 14 (0x060368A8 → 0x06039E04,
r4 = id), then adds 1. The code therefore holds **only the first id** of each conversation,
and a dialogue block must be shifted as a whole.

**What `x5refs.py` finds** (literals within the bank's dialogue range):

| Disc | Sites | Stored to the current-message global | Other uses |
|---|---|---|---|
| S1 | 1,310 | 879 | arguments to calls |
| S2 | 1,389 | 641 | arguments to calls |
| S3 | 1,243 | 738 | arguments: X003 slot 18 (0x060368D8), scene-local helpers such as X1ASCASL 0x0606001C (16 NPC lines), X022 slots |
| PD | 154 | 87 | arguments to calls |

About 900 start ids per scenario cover 7-9 k dialogue strings.

**Flag numbers overlap the message range.** X002 0x0602A090, 0x0602A09C and 0x0602A0A8 take
flag numbers in r4; in S2, 176 of the hits go to them. A literal is a message id only by its *use*: a store
to the global, or an argument to a message function. `apply_shift()` refuses a literal-pool
word that a non-message load also uses.

**How the scan decides (build 68).** `classify()` reads forward from the load: a store (to the
global: 'curmsg'; elsewhere: 'store'), a call with the id in r4-r7 ('arg rN' and the call's target),
including the call's or a bra/rts/jmp's delay slot. `id + constant` stays the id. Any other write
to the register (`written_regs`, every SH-2 group) ends it, and so does a branch. 'other' loads then
go to `follow()`, which walks the code's paths (both ways at bt/bf, through bra and calls while the
id sits in r8-r14). A call's target comes from the registers known on the way, else from
`resolve_back` (the last write to the call register, back to the function's `sts.l pr,@-r15`,
skipping literal pools and early-return pops). The port renumbers 'curmsg', 'store' and arguments
to a known call that isn't a flag function (S3's X002 slots 12-14 and the source disc's own: S1's
X002 is at 0x06028800). An argument to a call the scan can't name is left alone and reported as
`arg rN -> ?`. Until build 68 the scan kept a register as the id after a load or `movt` overwrote
it, read straight through bra into the next block, and took S1's flag functions and unknown
targets for message calls. It renumbered 11 S2 flag arguments (X1BTL222 0x8F8/0x8F9/0x8FB,
X1BTL229 0x971/0x972, X1SAR_C5 0x8D2/0x8DA/0x8DB, X1SO_2FA 0x8F8, X1STIN 0x942, X1S_WJI5 0x8D4)
and one graphics word in PD X1ILLUST (0x89F). `tools/port/check_text.py` also checks every
talk-table line against the source disc.

**Not covered by the scanner:**
- Ids computed from a base plus an offset. A constant shift keeps relative offsets valid; only
  absolute bases move.
- The X1 battle **Arrow table**: 12-byte entries, text id at +2 (S2/S3 only).
- Any data tables with absolute ids.

About half the banks have no literal for their first dialogue id, so after conversion every
ported scene still needs one play-through check.

## 6. Size budget

| Part of an S3 bank | Bytes |
|---|---|
| Fixed overhead: header, font, trees, context table, block table | about 8.3 KB |
| Engine-shared part | about 27 KB (26,929-27,403) |
| Dialogue | up to 10.5 KB (S3), 10.4 KB (S1), 12.2 KB (S2 X5BTL227) |

Area: 0x00200000-0x0020FFFF.
- The X002 scene loader (0x0602CF5A path) loads X1 → 0x0605E000, then X5 → 0x00200000, then
  CHR → **0x00210000** (0x0602CF9A).
- Loads have no size cap (0x060124BC passes 0x01000000), so an X5 over 64 KB has its block table
  (the end of the file) overwritten by the CHR.

`x5port.py --all`, every bank re-based on S3's shared part (`Work/text/port_sizes_*.csv`):

| Source | Largest ported bank | Free of 64 KB | Id shift |
|---|---|---|---|
| S1 (82 banks) | 45,852 bytes | 19,684 bytes | +0x135 |
| S2 (84 banks) | 48,044 bytes | 17,492 bytes | +0x9A field, +0x9F battle |
| PD (9 banks) | 41,996 bytes | 23,540 bytes | +0x10F field, +0x1F7 battle |
| S3 (rebuilt from itself) | 45,916 bytes = the original | | 0 |

## 7. Merge strategy

### Recommended: (A) per-scene bank = S3's shared ranges + the ported dialogue at S3's dialogue start

How it works:
1. At build time, decode the player's discs: S3 for the shared ranges, S1/S2/PD for dialogue.
2. Apply the merged game's name edits once to the shared ranges, for both families.
3. For every ported bank, write S3 ids 0x000-0x965 (field) or 0x000-0x984 (battle), then the
   source bank's dialogue block unchanged, then encode (`x5port.py`).
4. In the scene's X1, add the bank's constant shift to every message literal (`x5refs.apply_shift`).
   Also shift the Arrow-table text ids, and remap `{0011}` parameters and scene-code character
   ids through the roster map.

Pros:
- No engine change.
- Every bank has identical ids below the dialogue start, so engine code (X003/X017/X046/X033…)
  keeps working.
- Names are consistent across all scenes. The rebuild also fixes the translation's field/battle
  mismatches.
- Sizes fit with ≥ 17 KB to spare.
- Dialogue order and length are preserved, so the increment mechanism keeps working.

Cons:
- About 27 KB of shared text is duplicated in every bank: about 250 banks, about 10 MB of disc
  in total. This is acceptable against the budget in DISC_BUDGET.md.
- **Tables cannot grow in place.** They are packed back to back, and the engine adds fixed
  bases and masks:
  - items: 0x51C + (id & 0x1FF), so item 300+ lands on monster names;
  - monsters 211+ land on specials;
  - spells are capped at 128 by the & 0x7F mask and have 74 slots;
  - characters 60+ (0x13A + 60 = 0x176) land on support names.

  Growth therefore needs new id ranges served by SF3X from the cartridge, like the 0xB00+class
  and 0xC00+special ranges build 19 already serves through both readers. Each display site has
  to be redirected to the new base, as was done for classes. Remapping by id alone cannot work
  because the shifted ids collide.

### (B) Later SF3X step: serve the whole shared part from the cartridge

The X5 would keep only placeholders below the dialogue start (empty strings: about 2 bytes per
id in the partial block; fully hooked blocks need no data) plus its dialogue. The fonts could
move to the cartridge too, through the hdr pointers.

Pros: banks shrink to about 3-15 KB; one source of truth; unlimited table growth; less disc space.

Cons:
- Every lookup goes through the hook, on both readers.
- Needs per-family handling of 0x89D-0x984 and the boot bank X5SAMPLE.
- More SF3X code and testing.

(A) and (B) use the same id layout, so (B) can replace (A) later without touching scene files.

### Rejected

- **Keeping S1/S2 ids and translating them in the hook per scene.** S1/S2 dialogue ids overlap
  S3 ids that the engine itself asks for during those scenes (weapon types, field and battle
  messages). The talk path is engine code, so the hook cannot tell who is asking.
- **Renumbering dialogue into one global id space.** It gives nothing, since each scene loads
  one bank, and it would cost block-table growth.

### Choosing the dialogue start

Use S3's family start: 0x966 for field banks, 0x985 for battle banks. That is `x5port`'s default.
- A uniform start such as 0xA00 would keep one shift per scenario family and leave room for
  more shared strings; the empty padding costs about 2 bytes per id.
- If several ported scenes share one bank, as S3 does (X5BTL305 serves 4 battles), keep them
  together. The shift stays per bank.

### The project's own lines (`data/text/added_lines.csv`, 17 Nov 2026)

A line the project adds (a message our code shows; no disc has it) is a row of `data/text/added_lines.csv`: its key,
the scenario and disc bank it goes into, its message id, the build switch whose code shows it, a status (`draft`:
the words wait for the user's approval) and its text (`text_to_codes` syntax). `tools/text/added_lines.py` appends it
to the port's bank (`<prefix>T<disc id>.BIN`) after the port's strings, as the port appends the shared-range strings
a bank lacks, and encodes the bank again with its own fonts; the id must be the bank's next, so the C's id and the
bank agree (the tool stops otherwise). `banks_build.py image` calls it with the switches that are on, so a build
without the switch keeps the port's bank byte for byte; `added_lines.py build --scenario S2 --switches ...` makes the
banks without an image. The text is English (the JP banks' base font draws ASCII too).

| Key | Bank | Id | Switch | Status | Text |
|---|---|---|---|---|---|
| `prison_hq` | S2 X5BTL211 (the port's `_2T02CA`; battles 211, 212, 221, 226) | 0x9B0 | `FIX_PRISON_GLITCH` | final (the user's wording, 20 Nov 2026) | It has been stored in headquarters (the game's term: S2 X52BALJI 0x9B0 "It shall be stored at headquarters"); was a draft until 20 Nov |

### Lines at a shared id (`data/text/shared_lines.csv`, 2 Dec 2026)

A line the engine's C shows in the banks of every scenario cannot be appended (the next id differs in every bank). `tools/text/shared_lines.py`
puts it in place of a placeholder string every bank has at the same id: the weapon-type names 0x81B + type, where the translation leaves "?" for a type
no item has (all 75 S3 banks except the four outliers with other layouts, every S1, S2 and PD port bank). A row: key, id, `was` (the placeholder's
text; a bank holding any other text there keeps it), the switch whose code shows it, a status and the text. `tools/text/item_text.py` applies the rows
of the switches that are on in its pass over every bank (spec token `+<key>` after the item text's own token: `item_text.switch_spec`, also what
`recipes.item_text_spec` returns), encodes the bank again with its own fonts and lays it out tight. Rows: `rf_guard` 0x892 (RESTORED_FRIENDSHIPS, draft):
"{0012} is guarding {0012}!{0006}", the Guard's message; the guard's and the defender's names are the two {0012} arguments set with
`x003_msg_arg_set(unit, 1)` (decomp/s3/x007.c `x007_rf_guard`).

## 8. Open points

- The scanner works on literals. Computed ids, the Arrow tables and any data-table ids need a
  per-scene check in the emulator after conversion.
- S2's HQ conversations, shared by 2-9 banks above 0x8CC, are copied into each ported bank.
  They could be deduplicated later, into a shared field range under (B).
- Special banks (S3 FED89; S2 JINMEI for opening/dream/ending) need their own handling.
- Meaning of format codes 0x08-0x0C/0x0F: window and portrait formatting, parameters seen 1-0x18.
  Not needed for porting, as the parameters are copied unchanged.
