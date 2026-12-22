#!/usr/bin/bash
# Builds the SH-2 C compiler set for the game's code (22 Dec 2026, sat3; the owner's SAT1 A, "Build it here from the GNU
# source"): GNU binutils 2.43 and GCC 14.2.0 for sh-elf, SH-2 code by default (--with-cpu=m2), C only, libgcc without
# multilibs and no C library, the programs named sh2eb-elf-* (tools/build_paths.py's sh2 set; tools/saturn_toolchain.json
# lists the files an image build uses). The 68000 set's script is tools/drv68k/build_toolchain.sh; this one works the same way.
#
# The configure lines follow what the set used before (willll's prebuilt Saturn-SDK-GCC-SH2, 5 Nov 2024) reports of itself:
# `sh2eb-elf-gcc -v` says target sh-elf, --program-prefix=sh2eb-elf-, --with-cpu=m2, --disable-multilib, --with-newlib,
# --disable-shared, --disable-threads, --enable-decimal-float=no, --with-gnu-as, --with-gnu-ld, --disable-nls, --enable-lto;
# its as and ld say GNU Binutils 2.43. Left out, because no build reads what they give: C++ (no C++ source is built for the
# SH-2), libssp and newlib themselves (the game's code is freestanding: hybrid.py compiles with -nostdlib, the links name no
# library, and no C file of the repo includes a <...> header), the sysroot and the offload target (folders of that computer).
# libgcc is built (--without-headers: no C library needed): no image build links it (hybrid.py gives the helpers' original
# addresses), but this PC's developer tools do (tools/scenes/build_scenes.py, tools/editor/original.py, emu/softfloat_test.py,
# emu/dcfg_test.py).
#
# Run in MSYS2's MINGW64 shell (P:\sf3-toolchain\msys64: the host gcc 16, make, and the host libraries GMP, MPFR, MPC, isl,
# zstd, zlib, libiconv and winpthreads under /mingw64; nothing is downloaded). Run on 22 Dec 2026 (jobq sat3_tc2, 25 min with
# 4 jobs) into P:\sf3-toolchain\sh2eb-elf-14.2.0: every decomp object and the owner's Definitive image the same as the prebuilt
# set gave (WorkingFiles\decomp\sat3):
#
#     /p/sf3-toolchain/msys64/usr/bin/env.exe MSYSTEM=MINGW64 [SRC=...] [BUILD=...] [PREFIX=...] [JOBS=4] \
#         /p/sf3-toolchain/msys64/usr/bin/bash.exe -l '/p/.../tools/build_toolchain_sh2.sh'
#
# Sources: $SRC/binutils-2.43.tar.xz and $SRC/gcc-14.2.0.tar.xz, the projects' own release files (their SHA-256 checked
# below), unpacked under $BUILD/src. Installs to $PREFIX (no spaces in the path: GCC's build can't take them). Then:
#   - the host programs (.exe, .dll) are stripped with MSYS2's strip; libgcc.a (target code) never is;
#   - the MSYS2 DLLs each program folder's programs load are copied beside them (bin, libexec/gcc/sh-elf/14.2.0, sh-elf/bin),
#     so a program runs whatever the PATH is;
#   - $PREFIX/BUILD_INFO.txt records the archives' SHA-256, the configure lines, the versions and each copied DLL's MSYS2 package.
set -e
SRC=${SRC:-/p/sf3-toolchain/downloads/m68k_src}
BUILD=${BUILD:-/p/sf3-toolchain/build-sh2}
PREFIX=${PREFIX:-/p/sf3-toolchain/sh2eb-elf-14.2.0}
JOBS=${JOBS:-4}
TARGET=sh-elf
PP=sh2eb-elf-
GCC_SHA256=a7b39bc69cbf9e25826c5a60ab26477001f7c08d85cec04bc0e29cabed6f3cc9
BINUTILS_SHA256=b53606f443ac8f01d1d5fc9c39497f2af322d99e14cea5c0b4b124d630379365
export PATH=/mingw64/bin:/usr/bin:$PATH
HOSTSYS=x86_64-w64-mingw32                  # native Windows tools (MSYS2's mingw64 gcc), whatever the shell reports
case "$PREFIX$BUILD" in *' '*) echo "PREFIX and BUILD must have no spaces"; exit 2;; esac
[ -e "$PREFIX/bin/${PP}gcc.exe" ] && { echo "$PREFIX already has a compiler: give a new PREFIX"; exit 2; }
# temporary files in the build folder (MSYS2's login shell sets TMP and TEMP to its own /tmp)
mkdir -p "$BUILD/tmp"
export TMP="$BUILD/tmp" TEMP="$BUILD/tmp" TMPDIR="$BUILD/tmp"
echo "$(date +%H:%M:%S) SH-2 toolchain: SRC $SRC, BUILD $BUILD, PREFIX $PREFIX, $JOBS jobs"
check() { local f=$1 want=$2 got; got=$(sha256sum < "$f" | cut -d' ' -f1)
          [ "$got" = "$want" ] || { echo "$f: SHA-256 $got, not the release's $want"; exit 3; }; }
check "$SRC/gcc-14.2.0.tar.xz" $GCC_SHA256
check "$SRC/binutils-2.43.tar.xz" $BINUTILS_SHA256
# GCC's build compares generated files with cmp (move-if-change, the tm.texi check); MSYS2 here has no diffutils, so
# a stand-in for "cmp [-s] FILE1 FILE2" (exit 0 alike, 1 different, 2 unreadable) when there is none
if ! command -v cmp >/dev/null; then
    mkdir -p "$BUILD/bin"
    cat > "$BUILD/bin/cmp" <<'CMP'
#!/usr/bin/bash
quiet=0; [ "$1" = "-s" ] && { quiet=1; shift; }
[ -r "$1" ] && [ -r "$2" ] || exit 2
if [ "$(stat -c %s "$1")" = "$(stat -c %s "$2")" ] && [ "$(sha256sum < "$1")" = "$(sha256sum < "$2")" ]; then exit 0; fi
[ $quiet = 1 ] || echo "$1 $2 differ"
exit 1
CMP
    chmod +x "$BUILD/bin/cmp"
    export PATH="$BUILD/bin:$PATH"
fi
mkdir -p "$BUILD/src" "$BUILD/binutils" "$BUILD/gcc"
cd "$BUILD/src"
[ -f binutils-2.43/configure ] || tar xf "$SRC/binutils-2.43.tar.xz"
[ -f gcc-14.2.0/configure ] || tar xf "$SRC/gcc-14.2.0.tar.xz"
echo "$(date +%H:%M:%S) sources unpacked"
# the host programs without debug information (they are stripped after the install all the same); the target's libgcc keeps
# GCC's own flags for a cross compiler (-g -O2)
export CFLAGS=-O2 CXXFLAGS=-O2
if [ ! -x "$PREFIX/bin/${PP}as.exe" ]; then                 # binutils (skipped once installed)
cd "$BUILD/binutils"
"$BUILD/src/binutils-2.43/configure" --build=$HOSTSYS --host=$HOSTSYS --target=$TARGET --prefix="$PREFIX" --program-prefix=$PP \
    --disable-nls --disable-werror --disable-gdb --disable-sim --disable-gprofng MAKEINFO=true
make -j"$JOBS" MAKEINFO=true
make install MAKEINFO=true
echo "$(date +%H:%M:%S) binutils installed"
fi
# GCC finds the target's as, ld, ar ... in $PREFIX/sh-elf/bin (binutils' own folder for them, unprefixed names)
export PATH="$PREFIX/bin:$PATH"
# GCC 14 predates its host compiler here (MSYS2 has 16, defaulting to C23 / C++20+, where u8"" is char8_t and
# libcody fails; 10 Nov 2026). The standards go in CC/CXX, not CFLAGS/CXXFLAGS: libcody tests for exactly C++11
# and appends -std=c++11 itself, which then comes last and wins (CXXFLAGS would come after it)
export CC="x86_64-w64-mingw32-gcc -std=gnu17" CXX="x86_64-w64-mingw32-g++ -std=gnu++14"
# the source path in Windows form: GCC builds native helpers (gengtype) that read source paths from generated
# lists, and a native program can't open /d/... (10 Nov 2026)
SRCW=$(cygpath -m "$BUILD/src")
cd "$BUILD/gcc"
"$SRCW/gcc-14.2.0/configure" --build=$HOSTSYS --host=$HOSTSYS --target=$TARGET --prefix="$PREFIX" --program-prefix=$PP \
    --with-cpu=m2 --enable-languages=c --disable-multilib --with-newlib --without-headers --disable-shared --disable-threads \
    --enable-decimal-float=no --with-gnu-as --with-gnu-ld --disable-nls --disable-bootstrap --enable-lto --disable-libssp \
    --disable-libquadmath --disable-libgomp --with-gmp=/mingw64 --with-mpfr=/mingw64 --with-mpc=/mingw64 --with-isl=/mingw64 \
    MAKEINFO=true
make -j"$JOBS" all-gcc all-target-libgcc MAKEINFO=true
make install-gcc install-target-libgcc MAKEINFO=true
echo "$(date +%H:%M:%S) gcc and libgcc installed"

# strip the host programs (PE files) as tools/drv68k/build_toolchain.sh does: never libgcc.a or other target files; strip
# writes the time into the PE header unless SOURCE_DATE_EPOCH is set, so each file keeps its own link time
n=0
while IFS= read -r -d '' f; do
    [ "$(head -c 2 "$f")" = "MZ" ] || continue
    pe=$(od -An -t u4 -j 60 -N 4 "$f" | tr -d ' ')
    ts=$(od -An -t u4 -j $((pe + 8)) -N 4 "$f" | tr -d ' ')
    case "${f,,}" in
        *.exe) SOURCE_DATE_EPOCH=$ts strip --strip-all "$f";;
        *.dll) SOURCE_DATE_EPOCH=$ts strip --strip-unneeded "$f";;
    esac
    n=$((n + 1))
done < <(find "$PREFIX" -type f \( -iname '*.exe' -o -iname '*.dll' \) -print0)
echo "$(date +%H:%M:%S) $n programs stripped"

# the MSYS2 DLLs the programs load, beside them; Windows' own DLLs stay Windows'
SYS32="$(cygpath -u "${SYSTEMROOT:-C:\\Windows}")/System32"
deps() { objdump -p "$1" | sed -n 's/^[[:space:]]*DLL Name: //p' | tr -d '\r'; }
COPIED=()
copy_dlls() {   # copy_dlls DIR: every MSYS2 DLL the .exe and .dll files in DIR load, and the DLLs those load, into DIR
    local dir=$1 todo next n f
    todo=$(for f in "$dir"/*.exe "$dir"/*.dll; do [ -f "$f" ] && deps "$f"; done | sort -u)
    while [ -n "$todo" ]; do
        next=
        for n in $todo; do
            case "${n,,}" in api-ms-win-*|ext-ms-win-*) continue;; esac
            [ -f "$dir/$n" ] && continue
            if [ -f "/mingw64/bin/$n" ]; then
                cp "/mingw64/bin/$n" "$dir/"; COPIED+=("${dir#$PREFIX/}/$n"); next="$next $(deps "/mingw64/bin/$n")"
            elif [ -f "$SYS32/$n" ]; then :
            else echo "$dir: $n is neither MSYS2's nor Windows'"; exit 4; fi
        done
        todo=$(printf '%s\n' $next | sort -u)
    done
}
for d in "$PREFIX/bin" "$PREFIX/libexec/gcc/$TARGET/14.2.0" "$PREFIX/$TARGET/bin"; do copy_dlls "$d"; done
# a plugin DLL (bfd-plugins, liblto_plugin) is loaded by a program: what it loads must be Windows' own
for f in "$PREFIX"/lib/bfd-plugins/*.dll "$PREFIX/libexec/gcc/$TARGET/14.2.0"/*plugin*.dll; do
    [ -f "$f" ] || continue
    for n in $(deps "$f"); do
        case "${n,,}" in api-ms-win-*|ext-ms-win-*) continue;; esac
        [ -f "$SYS32/$n" ] || { echo "$f loads $n, which isn't Windows'"; exit 4; }
    done
done
echo "$(date +%H:%M:%S) ${#COPIED[@]} DLLs copied: ${COPIED[*]}"

# the record
{
    echo "SH-2 toolchain built $(date '+%Y-%m-%d %H:%M') by tools/build_toolchain_sh2.sh"
    echo "gcc-14.2.0.tar.xz SHA-256 $GCC_SHA256"
    echo "binutils-2.43.tar.xz SHA-256 $BINUTILS_SHA256"
    echo "binutils: $(sed -n 's/^  \$ //p' "$BUILD/binutils/config.log" | head -1)"
    echo "gcc: $(sed -n 's/^  \$ //p' "$BUILD/gcc/config.log" | head -1)"
    echo "host compiler: $(x86_64-w64-mingw32-gcc --version | head -1)"
    "$PREFIX/bin/${PP}gcc" -v 2>&1 | grep -E '^(Target|Configured with|Thread model|gcc version)'
    "$PREFIX/bin/${PP}as" --version | head -1
    echo "DLLs copied from MSYS2 (path in this folder: the package that owns it):"
    for c in "${COPIED[@]}"; do echo "  $c: $(pacman -Qqo "/mingw64/bin/${c##*/}" 2>/dev/null) $(pacman -Q "$(pacman -Qqo "/mingw64/bin/${c##*/}" 2>/dev/null)" 2>/dev/null | cut -d' ' -f2)"; done
} > "$PREFIX/BUILD_INFO.txt"
cat "$PREFIX/BUILD_INFO.txt"
echo "$(date +%H:%M:%S) installed: $PREFIX"
