"""Where the 68000 toolchain is (tools/drv68k/build_toolchain.sh builds it; its programs need the MinGW-w64 runtime DLLs on the
PATH): tools/build_paths.py, the one place a build's compilers are looked up (SF3_M68K_TOOLCHAIN / SF3_MINGW_BIN, else the
install's saturn_toolchain folder, else this PC's folders)."""
import os, sys
_TOOLS = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
if _TOOLS not in sys.path: sys.path.append(_TOOLS)
import build_paths
TOOLBIN = build_paths.folder('m68k')
MINGW_BIN = build_paths.folder('mingw')
