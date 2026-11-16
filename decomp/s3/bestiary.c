/* The HQ Bestiary (switch OPT_HQ_BESTIARY; docs/BESTIARY.md): an overlay of its own, linked at 0x06078000 (the HQ's
 * overlay slot) by tools/decomp/bestiary_build.py and on the disc in X004.BIN's place. The HQ scenes load and call it
 * when the leader examines the back of the bookcase (hq_bestiary.h). Everything but the chapters is read at run time
 * from the game: X019's monster rows and X007's sprite sheet tables (read once when it opens), the monster's sheets in
 * ENEMY.CHP / ENEMYS.CHP (on selection), X013's creature lists and X017's portrait groups (both resident in the
 * field), the bank's names and words; the chapters' lists and each entry's battles come from the data block the build
 * appends (tools/data/bestiary.py). Drawing is the game's: X003's windows, text and sprite commands, X017's icons,
 * level marks and portraits. The layout is the user's final mockups' (Work/analysis/mockups_2026-11-16a, layout A;
 * the record pages of rounds 3-6): positions are screen pixels of the 320 x 224 picture, turned into window
 * coordinates here. Its memory (bestiary.h) is the overlay slot up to X013 (0x06080000); nothing stays resident. */
#include "sf3.h"
#include "bestiary.h"

/* the overlay's entry (0x06078000 jumps here). The screen comes next (docs/BESTIARY.md, part 3): for now the way in
 * only, which returns at once */
void bst_main(void)
{
}
