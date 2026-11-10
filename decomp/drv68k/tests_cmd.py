"""tools/drv68k/rtest.py tests for cmd.c (see rtest.py for the spec's fields)."""
PLAYERS = (0x9900, 0x9900 + 8 * 96)

TESTS = {
    'player_clear_4c': dict(addr=0x1CDC, func='player_clear_4c', inputs=[('d0', lambda r: r.randrange(8))],
                            results=None, scramble=[PLAYERS]),
    'cmd_midi_direct': dict(addr=0x1E02, func='cmd_midi_direct', inputs=[('a0', 'buf')], results='d0',
                            scramble=[(0x8840, 0x8841), (0x8A00, 0x8E00)]),
}
