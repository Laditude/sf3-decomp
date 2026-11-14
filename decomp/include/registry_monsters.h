/* registry_monsters.h: the monster id's width (docs/WIDE_MONSTER_IDS.md; the Extension "Extended monster list", the
 * switch OPT_WIDE_MONSTER_IDS in options.h). Written by hand, not generated.
 *
 * A unit record is 0xB0 bytes and +0x78 is one byte with two meanings: a character's class, a monster's monster id (the
 * original's 0-0xD3). The wide id does not widen that byte: the record's free halfword +0x72 (no code, C or binary, reads
 * or writes it: WIDE_MONSTER_IDS.md 3.1) holds the monster's BASE type id (the type whose name, look, sounds, portrait and
 * categories it has; section 9 there), and +0x78 stays the LEGACY id, the byte every class rule, special case and scene
 * compare reads, so that code keeps its meaning (3.3).
 *
 * With the switch off (always, for now) every accessor below expands to the original's expression, `r[0x78]`, so a file
 * that includes this header compiles to the same bytes: docs/WIDE_MONSTER_IDS.md section 5, phase 1.
 *
 *   MON_ID(r)      the id the look tables are keyed by: the base type's. r is a unit record (u8 *).
 *   MON_LEGACY(r)  the legacy byte (+0x78): what class tiers, the special-case compares and the scenes read.
 *   MON_WIDE(r)    the raw halfword at +0x72 (0 = not set; the unit is its legacy id).
 */
#ifndef REGISTRY_MONSTERS_H
#define REGISTRY_MONSTERS_H

#include "sf3.h"

/* the record's fields (the unit record's other offsets are in registry_chars.h) */
#define REC_MON_WIDE            0x72   /* u16: the base type id; 0 = not set (free in every original build) */
#define REC_MON_LEGACY          0x78   /* u8: a character's class; a monster's legacy id (the original's monster id) */

/* how many ids a placement can name: the original's S3 and PD monster ids 0-0xD3 (212 rows in X019's table), or the
 * Extension's limit (the user's choice of 14 Nov 2026: 1024; the id is a u16, so any count to 0xFFFF works) */
#define MON_COUNT_REFERENCE     212
#define MON_COUNT_WIDE          1024
#define MON_COUNT               (OPT_WIDE_MONSTER_IDS ? MON_COUNT_WIDE : MON_COUNT_REFERENCE)

/* the placement slot's first halfword (BATTLE_TABLES.md: an s16) and X019's placement rows: values that are not monster
 * ids; a type id never takes one of these (the master table's lint) */
#define MON_SLOT_FORCE_MEMBER   (-1)   /* the force member's position */
#define MON_SLOT_PLACEHOLDER    (-2)   /* never compared */
#define MON_SLOT_OVERRIDE       (-3)   /* an override slot: a character id at +12, or the n-th monster */
#define MON_TOKEN_GUEST         91     /* 0x5B: a guest character (char id at +12) */
#define MON_TOKEN_SIDE9         95     /* 0x5F: forced to side 9; also the dead-monster marker the scenes compare */
#define MON_TOKEN_ALLY_DRAGON   0xB7   /* X019's extra deployment ("Ally Dragon") */
#define MON_TOKEN_MONSTER       0xBC   /* X019's extra deployment ("Monster") */

#define MON_LEGACY(r)           ((r)[REC_MON_LEGACY])

#if OPT_WIDE_MONSTER_IDS
#define MON_WIDE(r)             (*(u16 *)((r) + REC_MON_WIDE))
#define MON_ID(r)               (MON_WIDE(r) ? MON_WIDE(r) : (r)[REC_MON_LEGACY])
#else
#define MON_WIDE(r)             0
#define MON_ID(r)               ((r)[REC_MON_LEGACY])
#endif

#endif
