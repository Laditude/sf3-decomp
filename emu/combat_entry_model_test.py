"""Old-vs-new model checks of the COMBAT_FAST_LOAD set-up changes (combat-entry-cpu, 2 Dec 2026).

    python -I emu/combat_entry_model_test.py          (no emulator; exit 0 = all equal)

Each check models the original loop and the new loop of one 1ST function in Python and compares the output on many cases.
The end-to-end proof (VDP1/VDP2/CRAM equal at the combat entry on the real images) is run/scene_dump.py + scene_cmp.py.
  1. s1st_decompress back reference (decomp/s3/1st.c): original copies n halfwords from d[-off]; new reads offset 1 once and offset >= 2 as longs.
  2. sgl_recip_table (1st_sgl3.c): original q = floor(2^23 / k) by divider for every k; new carries the remainder from k = 2901 on.
  3. s1st_tex_alloc TEX_SKIP_OCCUPIED (1st.c): the occupied-run walk stops at the same entry with four-entry group tests.
  4. fs_cpu_copy (1st_fs3.c): four words a pass, same words stored in the same order for source stride 0 or 1.
"""
import random, sys


def bref_old(out, d, off, n):
    while n:
        out[d] = out[d - off]; d += 1; n -= 1
    return d


def bref_new(out, d, off, n):
    if off == 1:
        v = out[d - 1]
        while n:
            out[d] = v; d += 1; n -= 1
        return d
    if off > 1:
        sp = d - off
        if sp & 1:                                  # the long read needs an even halfword index: one single word first
            out[d] = out[sp]; d += 1; sp += 1; n -= 1
        while n >= 2:
            assert sp + 1 < d                       # both halfwords of the long are already written
            out[d] = out[sp]; out[d + 1] = out[sp + 1]; sp += 2; d += 2; n -= 2
        if n:
            out[d] = out[sp]; d += 1
        return d
    return bref_old(out, d, off, n)


def check_decompress(rng):
    for _ in range(20000):
        L = rng.randint(2, 60); off = rng.randint(1, L); n = rng.randint(2, 33)
        init = [rng.randint(1, 65535) for _ in range(L)] + [0] * (n + 4)
        a = init[:]; b = init[:]
        ra = bref_old(a, L, off, n); rb = bref_new(b, L, off, n)
        assert a == b and ra == rb, ('decompress', L, off, n)


def check_recip():
    # word for k = i + 2 is floor(2^23 / k); the divider covers k = 2..2900, the remainder carry k = 2901..0x3FFF
    ref = {k: (1 << 23) // k for k in range(2, 0x4000)}
    k = 2900; q = ref[k]; r = (1 << 23) - q * k
    for k in range(2901, 0x4000):
        # 2^23 = q*(k-1) + r  ->  2^23 = q*k + (r - q)
        r -= q
        if r < 0:
            q -= 1; r += k
            assert r >= 0 and r < k, ('recip pass', k)       # one correction is enough
        assert q == ref[k] and (1 << 23) == q * k + r, ('recip', k)


def tex_old(e, p, end):
    while p < end and e[p] != -1:
        p += 1
    return p


def tex_new(e, p, end):
    while p + 4 <= end and e[p] != -1 and e[p + 1] != -1 and e[p + 2] != -1 and e[p + 3] != -1:
        p += 4
    while p < end and e[p] != -1:
        p += 1
    return p


def check_tex(rng):
    for _ in range(20000):
        n = rng.randint(0, 80); e = [rng.choice([-1, 0, 1, 5, 7, 7, 7]) for _ in range(n)]
        p = rng.randint(0, n)
        assert tex_old(e, p, n) == tex_new(e, p, n), ('tex', e, p)


def copy_old(mem, dst, src, words, sstride):
    for _ in range(words):
        mem[dst] = mem[src]; dst += 1; src += sstride


def copy_new(mem, dst, src, words, sstride):
    for _ in range(words >> 2):
        for _ in range(4):
            mem[dst] = mem[src]; dst += 1; src += sstride
    for _ in range(words & 3):
        mem[dst] = mem[src]; dst += 1; src += sstride


def check_copy(rng):
    for _ in range(5000):
        n = rng.randint(0, 40); ss = rng.choice([0, 1])
        mem = [rng.randint(0, 255) for _ in range(200)]
        a = mem[:]; b = mem[:]
        copy_old(a, 100, 10, n, ss); copy_new(b, 100, 10, n, ss)
        assert a == b, ('copy', n, ss)


def main():
    rng = random.Random(1)
    check_decompress(rng); check_recip(); check_tex(rng); check_copy(rng)
    print('combat_entry_model_test: all equal')
    return 0


if __name__ == '__main__':
    sys.exit(main())
