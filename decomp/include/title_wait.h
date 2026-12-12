/* The title screen's loading time, on the PC (12 Dec 2026, the owner: skipping the opening film with Start ran on through the title, and
 * "the timing of 'holding down start, hear the music, hear it fade at x point' is well known to players").
 * Measured in Beetle with Start held through the film: the title's loop (x1opmov.c) first looks at Start 155 frames after x002_opening's
 * song command 39 (S3 2453 -> 2608; from the first sound heard S1 (USA), S2 and S3 agree: 128-131), all of it the reads of the ten
 * files between. The PC reads them at once: 9 frames. So the PC waits the rest, before the Press Start text comes up, as on the discs.
 * TITLE_WAIT_FROM() after x002_opening (2 frames after the song command), TITLE_WAIT() before the text's task. Nothing on the Saturn */
#ifndef TITLE_WAIT_H
#define TITLE_WAIT_H

#ifdef PLATFORM_PC
#define TITLE_WAIT_N        153
#define TITLE_WAIT_FROM()   u32 title_from = MEM32(0x060214CC)                 /* 1ST's frame count */
#define TITLE_WAIT()        while (MEM32(0x060214CC) - title_from < TITLE_WAIT_N) s1st_wait_frames(1)
#else
#define TITLE_WAIT_FROM()   ((void)0)
#define TITLE_WAIT()        ((void)0)
#endif

#endif
