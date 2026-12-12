/* The title screen's loading times, on the PC (12 Dec 2026, the owner: skipping the opening film with Start ran on through the title, and
 * "the timing of 'holding down start, hear the music, hear it fade at x point' is well known to players").
 * Measured in Beetle with Start held through the film, in frames from the title music's first sound (S1 (USA), S2 and S3 agree within 2):
 *   126 the title's loop (x1opmov.c) takes Start (the reads of the ten files before it)
 *   183 the music let go: its last notes ring out, silent at 210 (the next scene's file, then its song's request)
 *   230 the next scene's song is heard (its samples and its data read)
 * The PC reads at once: Start was taken at once and the next song's samples cut the last notes off after 3 frames. So the PC waits:
 * TITLE_WAIT_FROM() after x002_opening and TITLE_WAIT() before the Press Start text's task; TITLE_OUT() as Start is taken, and X002
 * x002_main's x002_title_out() before the next scene's song. Nothing on the Saturn */
#ifndef TITLE_WAIT_H
#define TITLE_WAIT_H

#ifdef PLATFORM_PC
#define TITLE_WAIT_N        136             /* x002_opening's return to Start taken (its first sound is 13 frames after the return) */
#define TITLE_OUT_STOP      57              /* Start taken to the music let go */
#define TITLE_OUT_SONG      82              /* Start taken to the next song's request (heard 22 frames later) */
extern u32 sf3_pc_title_out;                    /* 1ST's frame count + 1 as Start was taken; 0: none (the program's own variable: SF3PC p0/src/game_abi.cpp) */
#define TITLE_WAIT_FROM()   u32 title_from = MEM32(0x060214CC)                 /* 1ST's frame count */
#define TITLE_WAIT()        while (MEM32(0x060214CC) - title_from < TITLE_WAIT_N) s1st_wait_frames(1)
#define TITLE_OUT()         sf3_pc_title_out = MEM32(0x060214CC) + 1
#else
#define TITLE_WAIT_FROM()   ((void)0)
#define TITLE_WAIT()        ((void)0)
#define TITLE_OUT()         ((void)0)
#endif

#endif
