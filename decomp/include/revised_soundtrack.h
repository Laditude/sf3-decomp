/* Revised Soundtrack for the scene files (docs/ENGINE_NOTES.md, options.h OPT_REVISED_SOUNDTRACK). Scene code that asks for its area's map
 * song by a literal id plays, with the switch on, the song of the current row (X002 export 3): the scene table's +8, which x002_front_row (export 5)
 * set to the current front's music at the battle's start and at each front change (the build put the CSV's revised songs in the tables,
 * tools/music/revised_soundtrack.py). Off: the literal, byte for byte. RS_GARVIN: the song of the CSV's one code row (S2 X1BTL228, inside
 * the tank after Mad Garvin arrives), the original's 0x09 unless the build gave RS_GARVIN_SONG */
#ifndef REVISED_SOUNDTRACK_H
#define REVISED_SOUNDTRACK_H
#include "options.h"
/* RS_PLAY(lit): the request `s1st_sound_cmd(lit)` of a scene file; with the switch on, X002's export 3 instead (x002_scene_music: the
 * song of the current row, then 1ST's pump), which is what the engine itself calls at the battle's start and at each front change */
#define RS_PLAY(lit)  do { if (OPT(REVISED_SOUNDTRACK)) x002_play_scene_music(); else s1st_sound_cmd(lit); } while (0)
#define RS_GARVIN()   (OPT(REVISED_SOUNDTRACK) && OPT(RS_GARVIN_SONG) ? OPT(RS_GARVIN_SONG) : 9)


#endif
