# Tracing core: Beetle Saturn with a call and coverage log

`sf3trace.patch` adds a trace hook to Beetle Saturn **v1.32.1** (libretro/beetle-saturn-libretro commit
`3284883cbb621bfe7aaadafb8c23b31fe46e1e74`, the version of the owner's RetroArch core, so their save states load).
Beetle Saturn is GPL-2.0; this patch is a modification of it under the same licence.

The master SH-2 records:
- every `BSR`, `BSRF`, `JSR`, `JMP` and `BRAF` it executes: (site, target, kind, count), kind 0-4 in that order;
- one bit per executed instruction (halfword) in high work RAM, low work RAM and the 4 MB cartridge
  (delay slots aren't marked).

Edges and argument captures are the master's only. With tracing off or on, emulation is unchanged: RAM and video hashes over
600 frames of an S1 state with input equal the official core's (checked 26 Oct 2026).

Since 10 Nov 2026 (the code/data check, `tools/decomp/classify_check.py`) also, each behind its own flag:
- bit 3: one bit per **byte the master SH-2 reads as data** in high and low work RAM (every data load: mov.b/w/l
  through a register, @(disp,GBR), @(R0,...), mac, tas.b, ldc.l/lds.l, rte's pops, exception vectors). PC-relative
  loads (mov.w/mov.l @(disp,PC)) are not marked, so functions' own literal pools stay unread; mova reads nothing.
  Reads by instructions marked as a block copy's (`retro_sf3trace_copier`) go to a bitmap of their own;
- bit 4: the **slave SH-2**: its executed instructions and the bytes it reads as data (in the default cache mode,
  where the slave runs `Step<1>`; with full cache emulation the slave runs `RunSlaveUntil`, which isn't traced);
- bit 5: the bytes **DMA** reads from work RAM (the SCU's DMA from high work RAM, both SH-2s' DMA controllers; the
  SCU's indirect-DMA table reads go through the same read, so a table counts as DMA-read too).
With every flag on, emulation is unchanged: RAM and picture hashes over 600 frames equal the official core's on an
S1 real-play state, an S3 field load state and an S3 battle load state (`python -I emu/classify_trace.py validate`,
10 Nov 2026: 600/600 frames each).

## Exports (C, from the DLL)

| Function | |
|---|---|
| `void retro_sf3trace_set(unsigned flags)` | bit 0 edges, bit 1 coverage; 0 = off (default) |
| `void retro_sf3trace_reset(void)` | clear edges and coverage |
| `size_t retro_sf3trace_edges(uint32_t *out, size_t max)` | write up to `max` records of 4 words (site, target, kind, count); returns how many exist |
| `const uint8_t *retro_sf3trace_coverage(void)` | 0x60000-byte bitmap: H-WRAM 0x06000000 (0x10000 bytes), L-WRAM 0x00200000 (0x10000), cartridge 0x02400000 (0x40000); bit = (addr >> 1) & 7 of byte addr >> 4 |
| `void retro_sf3trace_watch(uint32_t addr, unsigned on)` | watch an H-WRAM function entry for argument capture (flags bit 2) |
| `size_t retro_sf3trace_captures(uint32_t *out, size_t max, unsigned clear)` | captured calls as 6 words (pc, r4, r5, r6, r7, pr), recorded at the function's first instruction (delay-slot arguments included) |
| `size_t retro_sf3trace_captures_ex(uint32_t *out, size_t max, unsigned clear)` | the same as 14 words: those 6 and the 8 words at r15 on entry, a function's fifth argument on (0 if r15 isn't in high work RAM; 29 Oct 2026); `emu/capture.py` |
| `const uint8_t *retro_sf3trace_reads(unsigned who)` | 0x40000-byte bitmap of bytes read as data: who 0 master (flags bit 3), 1 slave (bit 4), 2 DMA (bit 5), 3 the master's block copies; H-WRAM 0x06000000 (0x20000 bytes) then L-WRAM 0x00200000 (0x20000); bit = addr & 7 of byte addr >> 3. Cleared by reset (10 Nov 2026) |
| `const uint8_t *retro_sf3trace_slave_coverage(void)` | the slave's executed instructions, laid out as `retro_sf3trace_coverage` (flags bit 4) |
| `void retro_sf3trace_copier(uint32_t lo, uint32_t hi, unsigned on)` | mark the H-WRAM instructions [lo, hi) as a block copy's: their reads go to `reads(3)` (not cleared by reset) |
| `void retro_sf3trace_readlog_window(uint32_t lo, uint32_t hi)` / `size_t retro_sf3trace_readlog(uint32_t *out, size_t max, unsigned clear)` | log the master's data reads of [lo, hi) as (instruction address, address, bytes) triples (finding who reads what) |
| `void retro_sf3trace_writelog_window(uint32_t lo, uint32_t hi)` / `size_t retro_sf3trace_writelog(uint32_t *out, size_t max, unsigned clear)` | (flags bit 6; 13 Nov 2026) log every write into [lo, hi) (bus addresses: the area bits dropped, H-WRAM's mirrors folded) as 5 words: who | size << 8 (who: 0 master SH-2, 1 slave, 2 an SH-2 DMA channel, 4 the SCU's DMA, 5 the SCU DSP), the instruction (a DMA: its source address), the address, the value, PR (a CPU write's; an SH-2 DMA: its channel). Finding who wrote what (the first bad write) |
| `void retro_sf3trace_poke(uint32_t addr, const uint8_t *data, uint32_t n)` | write `n` bytes as the CPUs see them: RAM and both SH-2s' caches (the core's cheat write; 9 Nov 2026). A plain write to work RAM stays invisible to a CPU holding that line in its cache: lockstep's frozen random seed was ignored at some frames, so battle 301's damage differed by the code's cache use alone. `Host.write` uses it when the core has it |

`emu/sf3trace.py` drives it: runs save states with pad input, attributes everything to module + offset
using the resident modules each frame, and writes a JSON call graph and coverage.

## Building (Windows)

MSYS2 must sit in a path without spaces: `P:\sf3-toolchain\msys64` (from `msys2-x86_64-latest.tar.xz`,
extracted with `tar`). Then, in an MSYS2 shell with `MSYSTEM=MINGW64`:

```
pacman -Syuu --noconfirm            # twice
pacman -S --noconfirm --needed mingw-w64-x86_64-gcc make git
git clone https://github.com/libretro/beetle-saturn-libretro.git /p/sf3-toolchain/beetle-saturn
cd /p/sf3-toolchain/beetle-saturn
git checkout 3284883cbb621bfe7aaadafb8c23b31fe46e1e74
git apply --ignore-whitespace /p/Projects/Modding\ -\ SF3\ Project/SF3Sync/sf3sync/tools/tracecore/sf3trace.patch
make -j12 platform=win
cp /mingw64/bin/libwinpthread-1.dll .
```

The DLL is `P:\sf3-toolchain\beetle-saturn\mednafen_saturn_libretro.dll`; it needs `libwinpthread-1.dll` beside
it. That one was built on 29 Oct, before the poke export; the function tests still load it, so their cached results
keep their key. The poke export is in `mednafen_saturn_poke_libretro.dll` (`make -j8 platform=win
TARGET_NAME=mednafen_saturn_poke`; `libretro_host.POKE_CORE`), which lockstep.py, system_lockstep.py and bootstep.py
load (verify_cache stamps lockstep results with it). The data reads (10 Nov 2026) are in
`P:\sf3-toolchain\beetle-saturn-reads\mednafen_saturn_reads_libretro.dll`, built in a copy of the source tree (so the
tree the two DLLs above come from is untouched): `cp -a beetle-saturn beetle-saturn-reads`, the current patch's
changes there, `make -j4 platform=win TARGET_NAME=mednafen_saturn_reads` (5 minutes: only ss.cpp and sf3trace.cpp
compile, then the LTO link); `emu/classify_trace.py` (READS_CORE) loads it. The write watch (13 Nov 2026) is in `P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll`, another copy of the tree (`cp -a beetle-saturn-reads beetle-saturn-writes`, `make -j4 platform=win TARGET_NAME=mednafen_saturn_writes` with TMP on a path without spaces: the LTO link keeps its parts there); it has every export above. This patch is that tree's
`git diff HEAD` (carriage returns dropped); it applies to the clean commit as above and gives the same sources. Native SF3 states need the core option `beetle_saturn_cart` = `Backup Memory`; SF3X builds use
`Extended RAM (4MB)`.

## Profile core (15 Nov 2026, the slowdown measurement)

`sf3prof.patch` is a delta on the tree with the write watch (`P:/sf3-toolchain/beetle-saturn-writes`): `cp -a beetle-saturn-writes beetle-saturn-prof`, `patch -p1 < sf3prof.patch` (paths `mednafen/ss/...`), `make -j8 platform=win TARGET_NAME=mednafen_saturn_prof` with TMP on a path without spaces (about 5 minutes). Flags bit 7 (128) turns it on; emulation is unchanged (only counters are written).

| Function | |
|---|---|
| `size_t retro_sf3prof_dump(unsigned who, uint32_t *out, size_t max)` | who 0 master, 1 slave: (address, cycles, instructions) triples since the last call, then cleared. Cycles are the core's clock from one instruction to the next (a delay slot is charged to its branch); address 0xFFFFFFFF = outside work RAM and the cartridge |
| `size_t retro_sf3prof_vdp1(uint32_t *out, size_t max)` | the VDP1 events since the last call, 6 words each (kind, time low, time high, a, b, c): 1 draw start, 2 draw end (a commands run, b polygon/line, c sprite), 3 V-blank in (a drawing still active), 4 V-blank out (a drawing active when the frame buffers changed, b 1 if they changed, c command address), 5 forced end (ENDR). Time in master cycles since the profile began |
| `int64_t retro_sf3prof_clock(void)` | the same running time now |

`emu/slowdown_probe.py` drives it (frame times, CPU or drawing, hot functions); `emu/slowdown_drive.py` and `emu/slowdown_places.py` reach and measure the battles; results in `Work/analysis/slowdown_measure_2026-11-15.md`.

## Cart watch core (6 Dec 2026, cart1: the cartridge map's free-space proof)

`sf3cartwatch.patch` is a delta on the profile tree (`P:/sf3-toolchain/beetle-saturn-prof`; files `mednafen/ss/sf3trace.h`, `sf3trace.cpp`, `scu.inc`):
`cp -a beetle-saturn-prof beetle-saturn-cartwatch`, `patch -p1 < sf3cartwatch.patch`, `make -j4 platform=win TARGET_NAME=mednafen_saturn_cartwatch` with TMP on a
path without spaces. The build used: `D:/SF3Sync/toolchain/beetle-saturn-cartwatch/mednafen_saturn_cartwatch_libretro.dll` (`build_cartwatch.sh` beside it).
Emulation is unchanged (only bitmaps are written). The 4 MB cartridge (bus 0x02400000-0x027FFFFF; the cached and cache-through areas are one RAM, both counted):

| Function | |
|---|---|
| `const uint8_t *retro_sf3trace_cart_marks(unsigned who)` | 0x80000-byte bitmaps, bit = a & 7 of byte a >> 3 (a = bus address - 0x02400000): who 0 bytes the master read as data (flags bit 3, its block copies included), 1 the slave (bit 4), 2 DMA (bit 5: both SH-2 DMACs and the SCU's A-bus DMA reads), 3 bytes written by anyone (bit 6: CPUs, DMA, the SCU DSP). Cleared by `retro_sf3trace_reset` |

The executed instructions there are the coverage bitmaps' cartridge part (`retro_sf3trace_coverage`, `retro_sf3trace_slave_coverage`: offset 0x20000). The write log
(`retro_sf3trace_writelog_window`) names the writing instruction. `emu/cart_watch.py` runs any of the project's emulator scripts on it with the cartridge in and
reports each range of `decomp/include/cart_map.h`; `emu/cart_code_test.py` adds the profile (flags bit 7) for the code block's call cost.
