# Tools: notes

Notes on the project's emulator and analysis tools. Started 19 Nov 2026 with the tool notes moved out of
`docs/ENGINE_NOTES.md` (which keeps engine facts only). The tracing core has its own README:
`tracecore/README.md`.

## Emulator and analysis tools

- `emu/` (Beetle Saturn via libretro, save-state upgrade, smoke tests), `tools/sh2/` (disassembler),
  sh2emu (SH-2 interpreter fed from save states; frame waits, CD loads and DMA stubbed).
- `emu/residency.py OUT.json DISC.bin STATES...` finds every disc file in the work RAM of save states
  (8 spread 16-byte anchors vote on a base, then a 32-byte block compare; about 0.15 s per state with 12
  workers); `tools/sh2/loadmap.py` turns the results into a per-disc load map with the static base
  beside it. Hits that don't include the file's start are shared code (library copies), not loads.
- (verified) Beetle's SH-2 state: `PC` is the fetch address; the decode stage (`Pipe_ID`, low 16
  bits = the opcode at PC - 4) holds the instruction about to run, so a replay starts at PC - 4.
  `CtrlRegs` = SR, GBR, VBR; `SysRegs` = MACH, MACL, PR (`emu/beetle.py` loads them). A replay has
  no interrupts and no slave: besides the frame wait (1ST 0x060111C0) and the V-blank flag stub
  (0x0600443C, sets GBR+19), X006's frame function polls GBR+19 directly (0x06045BB0 loop, calling
  the empty 0x06045B24): stub that to clear the flag.

## Run notes

### A slowdown report that wasn't in the game (Beetle, 26 Oct 2026)

- The user reported the game dropping to about 1 fps after half an hour at
  2x and saved unified128 state100 when it began: it was at a door (X002 0x0602CC3A's scene change: X1FUTTIN,
  its CHR and its MPD load in frames 37-139, 79 % of frame ends inside the wait). After the load the field runs
  at its normal 30 game frames a second (SGL slSynch's call to 0x0600E820 counted) and the core takes 5-6 ms a
  frame, flat over 108,000 frames walking in one core session and over 100 reloads of the state (each loading the
  three files from CD) in another, with the process's memory constant (scratch slowcheck.py, framepc.py,
  gamefps.py, longrun.py, doorloop.py; Work/runs/slow100). Every emulated byte is in a save state, so a slowdown that this state doesn't reproduce
  came from the emulator session, not the game.

### The frame-interrupt GFS trace (13 Nov 2026)

- Traced from Definitive S1 battle 0x20 with `Work/tmp/main/dirhome` replay.py and the write-watch core.

## The write-watch core (13 Nov 2026)

- **Write watch** (13 Nov 2026): `P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll` (the
  reads core's tree + `retro_sf3trace_writelog_window(lo, hi)`, `retro_sf3trace_writelog(out, max, clear)`, flags bit
  64): every write into a bus-address window, by either SH-2 (pc, pr), an SH-2 DMA channel, the SCU's DMA or its DSP;
  the captures (bit 2) work alongside. Emulation unchanged (the same states replay to the same frames).
