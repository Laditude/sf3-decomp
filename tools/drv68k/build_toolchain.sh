#!/usr/bin/bash
# Builds the 68000 C compiler for the sound driver's decomp (10 Nov 2026): GNU binutils 2.43 and GCC 14.2.0 (the
# SH-2 compiler's version) for m68k-elf, C only, 68000 code by default, libgcc without multilibs. Run in MSYS2
# (P:\sf3-toolchain\msys64, which has the host gcc, make and GCC's gmp/mpfr/mpc under /mingw64):
#
#     /p/sf3-toolchain/msys64/usr/bin/env.exe MSYSTEM=MINGW64 /p/sf3-toolchain/msys64/usr/bin/bash.exe -lc \
#         "'/p/.../tools/drv68k/build_toolchain.sh'"
#
# Sources (the projects' own release files, unpacked in place): $SRC/binutils-2.43.tar.xz, $SRC/gcc-14.2.0.tar.xz.
# Installs to $PREFIX (no spaces in the path: GCC's build can't take them).
set -e
SRC=${SRC:-/p/sf3-toolchain/downloads/m68k_src}
BUILD=${BUILD:-/p/sf3-toolchain/build-m68k}
PREFIX=${PREFIX:-/p/sf3-toolchain/m68k-elf-14.2.0}
JOBS=${JOBS:-4}
export PATH=/mingw64/bin:/usr/bin:$PATH
HOSTSYS=x86_64-w64-mingw32                  # native Windows tools (MSYS2's mingw64 gcc), whatever the shell reports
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
cd "$SRC"
[ -d binutils-2.43 ] || tar xf binutils-2.43.tar.xz
[ -d gcc-14.2.0 ] || tar xf gcc-14.2.0.tar.xz
mkdir -p "$BUILD/binutils" "$BUILD/gcc"
if [ ! -x "$PREFIX/bin/m68k-elf-as.exe" ]; then                 # binutils (skipped once installed)
cd "$BUILD/binutils"
"$SRC/binutils-2.43/configure" --build=$HOSTSYS --host=$HOSTSYS --target=m68k-elf --prefix="$PREFIX" --disable-nls --disable-werror \
    --disable-gdb --disable-sim --disable-gprofng MAKEINFO=true
make -j"$JOBS" MAKEINFO=true
make install MAKEINFO=true
fi
export PATH="$PREFIX/bin:$PATH"
# GCC 14 predates its host compiler here (MSYS2 has 16, defaulting to C23 / C++20+, where u8"" is char8_t and
# libcody fails; 10 Nov 2026). The standards go in CC/CXX, not CFLAGS/CXXFLAGS: libcody tests for exactly C++11
# and appends -std=c++11 itself, which then comes last and wins (CXXFLAGS would come after it)
export CC="x86_64-w64-mingw32-gcc -std=gnu17" CXX="x86_64-w64-mingw32-g++ -std=gnu++14"
# the source path in Windows form: GCC builds native helpers (gengtype) that read source paths from generated
# lists, and a native program can't open /p/... (10 Nov 2026)
SRCW=$(cygpath -m "$SRC")
cd "$BUILD/gcc"
"$SRCW/gcc-14.2.0/configure" --build=$HOSTSYS --host=$HOSTSYS --target=m68k-elf --prefix="$PREFIX" --enable-languages=c --with-cpu=68000 \
    --disable-multilib --disable-nls --without-headers --disable-shared --disable-threads --disable-libssp \
    --disable-libquadmath --disable-libgomp --with-gmp=/mingw64 --with-mpfr=/mingw64 --with-mpc=/mingw64 \
    MAKEINFO=true
make -j"$JOBS" all-gcc all-target-libgcc MAKEINFO=true
make install-gcc install-target-libgcc MAKEINFO=true
"$PREFIX/bin/m68k-elf-gcc" --version | head -1
echo "installed: $PREFIX"
