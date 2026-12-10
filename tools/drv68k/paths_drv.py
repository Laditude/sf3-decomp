"""Where the 68000 toolchain lives (tools/drv68k/build_toolchain.sh installs it there; its programs need MSYS2's
mingw64 runtime DLLs on the PATH).

Environment overrides (a host that ships the toolchain inside its own install sets these):
  SF3_M68K_TOOLCHAIN  the folder holding m68k-elf-gcc.exe and its binutils (the toolchain's bin folder)
  SF3_MINGW_BIN       the MSYS2 mingw64 bin folder (the DLLs the m68k programs load)
The defaults are the owner's P:\\sf3-toolchain install."""
import os
TOOLBIN = os.environ.get('SF3_M68K_TOOLCHAIN') or r'P:\sf3-toolchain\m68k-elf-14.2.0\bin'
MINGW_BIN = os.environ.get('SF3_MINGW_BIN') or r'P:\sf3-toolchain\msys64\mingw64\bin'
