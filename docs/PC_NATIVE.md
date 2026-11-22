# Native PC version: plan

**Status (17 Nov 2026):** plan only, nothing built. It follows the user's PC route of 12 Nov 2026
(`STRUCTURE.md` §9):

- **The faithful native version comes first.**
  - The decomp's C is compiled for PC. The Saturn's memory is modelled as it is, and a thin platform layer of our own
    sits underneath (SDL for the window, input and audio).
  - An OpenGL renderer draws what the game sends to VDP1/VDP2.
  - It is tested against the emulator with the same lockstep comparison.
- **Enhanced on PC comes later.** Godot is the presentation layer, with the C as a native module and the decoded glTF
  models. The game logic is never rewritten.

Open questions for the user are in section 7, and also in the open-questions sheet.

---

## 1. What we already have (the things that make this feasible)

| Piece | State | Why it matters for PC |
|---|---|---|
| Engine game code | All modules in C (X001-X049; `ORIG()` functions: 11,252 across the S3 modules and the per-disc C), complete since 2 Nov | It compiles for any CPU. The logic is already tested equal to the original's |
| Scene code | Every scene file of S1, S2, S3 and the PD in C (`scene_pipe`, S3 12,933 functions) | The same: the story runs from C |
| 1ST and its libraries | Game code (152) in C; Sega's libraries decompiled 9-10 Nov: SGL (234), the file system (about 280), CD/system (25), the SH-2 sound library (46); still to confirm: whether every SGL hand-written block has C | These are what the platform layer replaces or sits under |
| Movie and voice players | X009 / X049 (Cinepak) and X039 (PCM) in C | The Cinepak decoder runs natively as it is; only its output goes to the renderer |
| 68000 sound driver | `decomp/drv68k` in C; driver builds byte-identical | The music and effects logic runs natively; it needs an SCSP synthesiser under it |
| Effects | EFFECT.BIN: 5,587 of 5,710 functions in C (the other 123: GCC's soft float and a copy of SGL's Gouraud extension) | Host float replaces the soft float; the Gouraud copy maps to SGL's C |
| Test tooling | Beetle tracing core, sh2emu, funcdiff, lockstep, 1,700+ saved states, scripted play | The native build can be compared against the emulator frame by frame, as every module was |
| Data formats | Maps, models (glTF round trip), sprites, text banks, tables, TON/SEQ decoded (`DATA_FORMATS.md`) | Needed for Enhanced (Godot) and for tools; the faithful version can read the disc files as they are |
| Builder | Builds every edition from the player's discs with switches | It can gain a "PC" platform target that uses the same selections |

## 2. The hard problems, and the recommended answer to each

### 2.1 Memory and byte order (the core problem)

The C assumes the Saturn's memory map and byte order:
- 21,427 casts to fixed addresses (`*(u32 *)0x0606xxxx`);
- pointers stored in game data as 32-bit Saturn addresses;
- every table, map and text file read from the disc in big-endian.

The access macros (`MEM8/16/32`) cover only part of it, so modelling memory "behind the macros" alone would mean
rewriting tens of thousands of sites.

**Recommended route: (A) the Saturn's memory at its own addresses, kept big-endian.**
- **A 32-bit build.** Map the Saturn's address ranges at the same addresses in the process: work RAM-H at
  0x06000000, work RAM-L at 0x00200000, the cache-through mirrors at 0x2xxxxxxx as second views of the same pages,
  plus VRAM and the registers. Pointers in the game's data then point where they always did.
- **A compiler pass.** It byte-swaps every 16- and 32-bit load and store in game code (a small clang/LLVM pass), so
  memory holds exactly the Saturn's byte order and disc data loads unchanged.
- **The platform layer** reads that memory through explicit big-endian accessors.
- **Hardware registers:** written registers that must act at once (SCU DMA, the DSP start, SMPC commands) are caught
  by write traps on those pages. VDP state is read once per frame.
- **No game C changes.** One tool (the pass) and one memory map do the job.
- **Costs:**
  - A 32-bit Windows/Linux build: fine on Windows and Linux; macOS has no 32-bit.
  - The pass has to be maintained.
  - Unaligned or odd accesses need checking.

**Fallback: (B) our own SH-2 → C recompiler**, applied to our own SH-2 builds of the C. Each instruction becomes C
with the memory model built in (endianness per access); it is 64-bit-capable and works on any OS. sh2emu.py already
holds the instruction semantics. sfiii-native shows the method (methods only). The cost is that the shipped code is
generated, not the readable C, though the C stays the source.

**Prove the choice first** (phase P0) on 1ST plus two modules before committing.

### 2.2 Overlays and calls by address

Modules and scene files load over each other at fixed addresses. Code calls them by number:
- `CALLF` 3,690 sites;
- `FN1ST` 1,686;
- `FN` 1,483;
- function pointers held in data tables.

**Answer.** Link every module and scene file into the program, and keep loading each file's bytes into its memory
range as now, so its data tables are where the code expects them. A call by address goes through a dispatch table
generated from the `ORIG()`/`FN()` marks and `MODULES.md`'s load map, keyed by address and by which file is loaded
there now. The relink tools (`relink_modules.py`, `link_game.py`) already know every function's file and address.

### 2.3 The hardware layer

| Saturn part | What the game uses | PC replacement | Size |
|---|---|---|---|
| VDP1 | Command tables: sprites, distorted sprites, polygons, Gouraud, mesh, colour modes | OpenGL renderer drawing the command list each frame (first at the Saturn's resolution, then scaled) | Large |
| VDP2 | Scroll planes NBG0-3, the rotation plane (the battle floor), colour calculation, priorities, windows, line scroll | Part of the same renderer | Large |
| Slave SH-2 | SGL's per-frame draw jobs (`ENGINE_NOTES.md`: the master builds jobs, the slave runs them) | Run the jobs on the main thread (or a worker) at the same point in the frame | Small |
| SCU DSP | Three programs: WaveMania (17), TexMan (34), TransMix (51) | Rewrite each program's effect in C (their parameters are already decoded), or a small DSP interpreter | Medium |
| SCU DMA, interrupts | Transfers, V-blank / H-blank, timers | Memory copies, and a frame scheduler that runs the game's interrupt handlers at the right points | Medium |
| SCSP (sound) | The 68000 driver plays TON/SEQ, effects, voices; SCSP DSP effects | drv68k's C natively plus an SCSP synthesiser (slots, envelopes, LFO, PCM, the effect DSP) written from Sega's manuals | Large |
| CD block / GFS | File reads, streaming (movies, voices) | A file layer over the player's disc image or the extracted files, under GFS's C or replacing CDC | Small-medium |
| SMPC | Pad input, reset | SDL input (pads and keyboard, remappable) | Small |
| Backup RAM, BIOS calls | Saves; the BIOS's documented calls | Save files; the calls implemented (`STRUCTURE.md` §2 lists them) | Small |

## 3. Phases (each with a test that ends it)

| Phase | Work | Done when |
|---|---|---|
| **P0 Spike** | The memory route on 1ST + X001 + X002: the 32-bit build, the address map, the byte-order pass, the dispatch table for those files, the CD file layer; a minimal VDP2 view | The boot code runs to its first frame on PC, its RAM equal to the emulator's at the same point. **Decide route A or B here** |
| **P1 Title** | VDP1/VDP2 renderer basics, the frame loop and interrupts, the pad, the DSP programs as C, the slave jobs | Boot to the title screen and the file menu; frame-by-frame RAM matches the emulator's (lockstep's equivalence rule) |
| **P2 Field** | The field modules, map rendering (polygons, Gouraud), text windows and fonts, the sound driver plus the SCSP synthesiser | Walk an S3 town, talk to people, hear the music; lockstep on the town states (11, 13, 22) |
| **P3 Battle** | Battle modules, combat scenes (X014: 3D models, the rotation floor), the effect blocks | Play the test battles (`TEST_BATTLES.csv`) AI-led with the same results as the emulator |
| **P4 Movies, voices, saves** | Cinepak output, voice streaming, save files | The opening and ending play; a save made on PC loads, and the save format is interchangeable with the disc's |
| **P5 Whole game** | All four scenarios through the scenario layer; the long lockstep runs | The story run (`story_run.py`) and the full test sets pass on PC as on the emulator |
| **P6 Packaging** | The builder's "PC" target: the installer reads the player's discs (nothing from Sega ships), settings (resolution, scale, controls), Windows first | A player builds and runs it from their own discs |
| **P7 Enhanced on PC** | Godot presentation layer, glTF models, widescreen, higher resolution, modern controls (the user's 12 Nov plan) | Later; its own plan |

## 4. What would speed this up

- **Tools to build first:**
  - the dispatch-table generator (from the existing marks);
  - the byte-order pass;
  - a frame-diff tool that compares native RAM and VRAM with the emulator's every frame (lockstep's comparison,
    pointed at a PC process);
  - a renderer check against Beetle's framebuffer (pixel diff per frame).
- **References:** Sega's VDP1, VDP2, SCU and SCSP user manuals (the three verified sites; `external-sources`).
  Emulator behaviour (Mednafen/Beetle, Kronos) as references only, methods not code.
- **Libraries (if allowed, section 7):** SDL3 (window, input, audio, threads), OpenGL via a loader, clang/LLVM for
  the pass. These are standard platform libraries, not game code.
- **Reuse from the Saturn side:**
  - the builder's switches apply unchanged, so the PC build carries the same fixes, QoL and mods;
  - the decoded formats feed Enhanced.
- **Order of work:** finish the Saturn-side items that change the C's shape first (the Extensions' RAM blocks, the
  scenario layer), so the PC dispatch and memory maps are generated once from a settled layout.

## 5. Risks and unknowns

- **Route A:** the byte-order pass must catch every multi-byte access, including memcpy of mixed structures.
  Struct-level copies are byte copies and stay correct; only typed accesses swap. P0 shows how much breaks.
- **32-bit only for route A:** macOS would need route B.
- **The SCSP synthesiser** is the largest single piece of new code. A faithful sound needs its effect DSP too.
- **Timing:** the game counts frames and V-blanks. The native build must keep "equivalent, not frame-identical"
  behaviour, as the Saturn builds do (lockstep's rule), and avoid running faster.
- **Code we haven't confirmed in C:** any SGL hand-written block, the BIOS paths the game uses, and the two binary
  pieces in EFFECT.BIN. An inventory is P0's first job.
- **Legal:** as for the disc builds: only our code ships, and the player's discs supply every asset (`STRUCTURE.md` §7a).

## 6. Rough size

- **P0:** one focused job.
- **P1-P2:** the renderer basics, the synthesiser and the frame loop, several jobs each.
- **P3-P5:** mostly the renderer's remaining features and lockstep debugging.
- **P6:** builder work.

The renderer and the synthesiser are the two big blocks. The rest is mechanical, given the C and the test tooling.

## 7. Questions for the user

All answered (20 and 22 Nov 2026): `docs/DECISIONS.md`, "Platforms". In short: Windows first, macOS later by route B;
SDL3, a software renderer for the faithful build then SDL3's GPU API for the Graphics section's upscaling, clang/LLVM;
route A; the PC-only parts (platform layer, renderer, synthesiser, dispatch) in C++, the game's C stays C; the SCSP
synthesiser staged (slots, then the effect DSP); the spike after the 23 Nov budget reset.

1. **Platforms:** Windows first, then Linux? macOS too? macOS rules out route A's 32-bit build.
2. **Libraries:** may the PC version use SDL3, OpenGL and clang/LLVM (standard platform libraries, not game code)?
3. **Route:** A (the C compiled for PC, memory kept as the Saturn's, one compiler pass) as recommended, with B (our own
   SH-2 recompiler on our builds) only if P0 shows A doesn't hold?
4. **Faithful build's picture:** the Saturn's own resolution scaled up (pixel-exact) first, with higher internal
   resolution and widescreen left to Enhanced? Or internal upscaling in the faithful build too?
5. **Sound:** a faithful SCSP synthesiser (sounds like the Saturn, the larger job), or a higher-level SEQ/TON player
   first?
6. **When:** start P0 now alongside the Saturn work, or after the Synchronology / Standalone work settles? This also
   depends on the weekly budget.
