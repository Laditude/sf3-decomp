# Tracing core: Beetle Saturn with a call and coverage log

`sf3trace.patch` adds a trace hook to Beetle Saturn **v1.32.1** (libretro/beetle-saturn-libretro commit
`3284883cbb621bfe7aaadafb8c23b31fe46e1e74`, the version of the owner's RetroArch core, so their save states load).
Beetle Saturn is GPL-2.0; this patch is a modification of it under the same licence.

The master SH-2 records:
- every `BSR`, `BSRF`, `JSR`, `JMP` and `BRAF` it executes: (site, target, kind, count), kind 0-4 in that order;
- one bit per executed instruction (halfword) in high work RAM, low work RAM and the 4 MB cartridge
  (delay slots aren't marked).

The slave SH-2 is never traced. With tracing off or on, emulation is unchanged: RAM and video hashes over
600 frames of an S1 state with input equal the official core's (checked 26 Oct 2026).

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
load (verify_cache stamps lockstep results with it). Native SF3 states need the core option `beetle_saturn_cart` = `Backup Memory`; SF3X builds use
`Extended RAM (4MB)`.
