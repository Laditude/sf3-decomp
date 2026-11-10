"""The data the C sound driver reads that the original keeps inside its own code range (0x1000-0x6FFF): tables and the
cells the driver writes there (10 Nov 2026; decomp/drv68k/README.md "The whole driver").

The C reads each item through a symbol (drv.h). In the routine tests (tools/drv68k/rtest.py) the symbols are the
original's addresses, so the C reads and the tests scramble the same memory as the original routines. In the driver
image (tools/drv68k/build_driver.py) they are C data made at build time from the player's own SOUND.ENV, a build-only
file: Sega's tables stay out of the repo.

Each item covers every index the C can form from a byte or word it is given (so an out-of-range input reads the same
bytes as the original), except where noted. Overlapping items (the pitch tables, which the original lays end to end
and indexes past) become one array with the others' symbols inside it.
"""

# symbol, the original's address, size, kind ('const': only read; 'var': written by the driver), what
ITEMS = [
    ('drv_marker', 0x1754, 4, 'const', "0D 0A 0D 0A: checked at start-up (0x1728)"),
    ('drv_test_tone', 0x254C, 24, 'const', "slot 0's first 24 chip register bytes for the output test tone (0x2518)"),
    ('drv_mixer_cells', 0x3082, 4, 'var', "controllers 0x51-0x53 keep the mixer request's three values here (lv3.c)"),
    ('drv_note_cells', 0x37A0, 8, 'var', "the note being started: channel, key, velocity word; +4 the bank's address"),
    ('drv_chip_setup', 0x3A60, 16, 'const', "chip registers 0x41A-0x429 at start-up (0x39FA's table after its 4-byte head)"),
    ('drv_pitch_octave', 0x3BA6, 0x100, 'const', "octave and semitone byte by key + 0x60 (0..0xFF: runs into the next)"),
    ('drv_pitch_step', 0x3C66, 0x800, 'const', "the pitch step's low byte by semitone and fraction (0..0x7FF; past "
                                               "0x5FF the original reads on into its code and the squares)"),
    ('drv_squares', 0x42AA, 0x200, 'const', "256 words, entry i = i * i"),
    ('drv_curve', 0x44C2, 0x100, 'const', "128 words, a rising curve 0..0x5FFF (0x44AA)"),
    ('drv_mixer_presets', 0x475A, 0x100, 'const', "32 presets of 4 mixer register words (0x46B2; 31 runs into code)"),
    ('drv_seq_streams', 0x5260, 0x100, 'var', "8 sequence-stream records of 0x20 bytes (0x51FE)"),
    ('drv_seq_add', 0x5542, 0x20, 'const', "words the sequence control bytes 0x88-0x8F add (0x51FE: +0x10..+0x1F)"),
    ('drv_tab_58f8', 0x58F8, 0x80, 'const', "mixer fade (0x5842): by the first value (0..0x7F)"),
    ('drv_tab_599a', 0x599A, 0x48, 'const', "mixer fade: by the folded third value (0..0x40)"),
    ('drv_tab_5a6a', 0x5A6A, 0x441, 'const', "mixer fade: 33 x 33 by the folded second and third values"),
    ('drv_tab_5eac', 0x5EAC, 0x21, 'const', "mixer fade: the gain by the folded third value (0..0x20)"),
    # 0x5EFE, 0x5FA8, 0x6052, 0x60FC (mixer fade: four levels by the second value) are triangles: worked out in the C
    # (lv0_b.c fade_triangle: with their 0x200 bytes the image was 112 bytes too big)
    ('drv_tab_61c8', 0x61C8, 0x81, 'const', "mixer fade: two levels, by the second value and by 0x80 less it"),
    ('drv_note_counter', 0x6250, 2, 'var', "a word counted up for every note started"),
    ('drv_sega_tag', 0x6252, 4, 'const', "'SEGA', checked at start-up; the image's last loaded bytes"),
]

# C variables that stand for something the original keeps in its code: (symbol, how to read it from the original's RAM)
MIDI_LOG = 'drv_midi_log'          # 1: the MIDI player copies each message to the log (0x29DC still holds its bsr)
NOPS = b'\x4E\x71\x4E\x71'


def groups():
    """the items merged where they overlap: [(start, end, kind, [(symbol, offset)])], by address"""
    out = []
    for sym, addr, size, kind, _ in sorted(ITEMS, key=lambda t: t[1]):
        if out and addr < out[-1][1] and kind == out[-1][2]:
            g = out[-1]
            g[1] = max(g[1], addr + size)
            g[3].append((sym, addr - g[0]))
        else:
            out.append([addr, addr + size, kind, [(sym, 0)]])
    return out


def defsyms():
    """linker options putting every symbol at the original's address (the routine tests)"""
    return ['-Wl,--defsym,%s=0x%X' % (sym, addr) for sym, addr, *_ in ITEMS]


def c_source(env):
    """the build-only C file of the data, from SOUND.ENV's bytes (`env`): one array per group, the other symbols of a
    group defined by the linker script (link_aliases)"""
    lines = ['/* made by tools/drv68k/build_driver.py from SOUND.ENV: the data the original keeps in its code range '
             '(tools/drv68k/drvdata.py). Not for the repo. */', '']
    for start, end, kind, syms in groups():
        name = syms[0][0]
        q = 'const ' if kind == 'const' else ''
        sec = ('.rodata.drv.' if kind == 'const' else '.data.drv.') + name
        if name == 'drv_sega_tag': sec = '.drvtag'          # placed last in the image (build_driver.py's script)
        data = env[start:end]
        lines.append(f'/* 0x{start:04X}-0x{end - 1:04X} */')
        lines.append(f'__attribute__((aligned(4), section("{sec}"))) {q}unsigned char {name}[{end - start}] = {{')
        for i in range(0, len(data), 16):
            lines.append('    ' + ', '.join('0x%02X' % b for b in data[i:i + 16]) + ',')
        lines.append('};')
    return '\n'.join(lines) + '\n'


def link_aliases():
    """linker script lines: the symbols inside a group"""
    out = []
    for start, end, kind, syms in groups():
        for sym, off in syms[1:]:
            out.append(f'{sym} = {syms[0][0]} + 0x{off:X};')
    return out


def c_cells(ram):
    """the C driver's own cells from an original driver's sound RAM (a game state): [(symbol, bytes)]. The var items
    as the original holds them, and the MIDI log switch from whether 0x29DC is nopped"""
    out = [(sym, bytes(ram[addr:addr + size])) for sym, addr, size, kind, _ in ITEMS if kind == 'var']
    out.append((MIDI_LOG, b'\x00' if bytes(ram[0x29DC:0x29E0]) == NOPS else b'\x01'))
    return out
