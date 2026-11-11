/* The host commands (decomp/drv68k/README.md "Host commands"). Each routine names the original's address it
 * replaces; the original's register interface (tools/drv68k/reginfo.py) is noted where it differs from C's. */
#include "drv.h"

/* 0x1CDC (in: D0 the player): clear byte +0x4C of a song player */
void player_clear_4c(u32 n)
{
    V8(PLAYER(n & 0xFFFF) + 0x4C) = 0;
}

/* 0x1E02, command 09 (in: A0 the message's 4 bytes): a MIDI message onto the queue the main loop plays, with
 * interrupts off while the entry is taken. Returns the entry's offset (the original returns it in D0, flags set
 * from it) */
u32 cmd_midi_direct(const u8 *msg)
{
    u16 sr = sr_get();
    u32 i;
    sr_set(0x2700);
    i = M8(MIDI_PUT);
    M8(MIDI_PUT) = (u8)(i + 1);
    M32(MIDI_QUEUE + i * 4) = ((u32)msg[0] << 24) | ((u32)msg[1] << 16) | ((u32)msg[2] << 8) | msg[3];
    sr_set(sr);
    return i * 4;
}
