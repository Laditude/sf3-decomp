/* Polygon Defeat (OPT_POLYGON_DEFEAT, a graphics tweak, 6 Dec 2026; the owner's GT1; catalog features/quality-of-life/death-fade.json, style Gibs).
 * A defeated model in a combat scene breaks into its parts the way Jubei's Instant Kill breaks its target (EFFECT.BIN block 17,
 * decomp/s3/effect/e17.c), in place of its fall and its vanishing (X014 x014_vanish_start: a band sweeping down the model, hiding what
 * it has passed). The switch's value is the choice (the owner, 12 Dec 2026, DF1-DF5; pd_wants in x014.c):
 *   0 Fade, the original; 1 Gibs (enemies): the monsters, unit 0x80-0xBB; 2 Gibs (everyone); 3 Overkill (everyone): only when the
 *   blow leaves the HP at half the maximum or more below 0 (6 damage at 1 of 10 HP: -5).
 * It breaks at the killing blow, as Instant Kill does: an attack's last hit (x014_hit_end, x014_hit_step), a spell's or special's hit
 * (x014_hit); x014_fall_start then starts the fall's record at the step of the vanishing (5). x014_pd_step draws and flies the parts
 * each frame (a status effect of the model, 0x0609A550's records). From PD_FADE the parts fade out, each in its turn, as the
 * vanishing fades a polygon: drawn as a mesh, then gone (DF4 "the gibs should fade out after being gibbed").
 *
 * The parts' records live in the combat scene's work RAM at PD_AT (docs/RAM_SLACK.md, "Combat scenes only"): 0x060B2000-0x060B3AFF
 * is the battle map's height map (X006 decompresses map chunk 40 to 0x060B2000), which no combat scene reads or writes and which
 * the battle map writes again before it reads it after every scene (emu/polygon_defeat_watch.py); the combat scene's own status
 * effect records begin at 0x060B3B00. So only one model breaks at a time, and only one of up to PD_MAX parts (the largest combat
 * model on the four discs has 58: X014's part records, one a 0xFD bone of the model's part stream, plus the root); any other
 * defeat vanishes as before. */
#ifndef POLYGON_DEFEAT_H
#define POLYGON_DEFEAT_H

typedef struct {
    s32 mtx[12];                    /* +0: the part's matrix in the model (measured in the frozen pose) */
    s32 pos[3];                     /* +48: its offset (flown) */
    s32 mid[3];                     /* +60: the centre of its objects' box (the part's own space) */
    s32 v[3];                       /* +72: its speed */
    s32 wy;                         /* +84: the centre's height in the model (the floor is 0) */
    s32 scale;                      /* +88: its scale (shrinks); 0 for a part the model did not show (a zero scale on its way) */
    s16 ang[3];                     /* +92: its turn (x, y, z) */
    s16 spin[3];                    /* +98: its turn a frame */
} PdPart;                           /* 104 bytes */

typedef struct {
    s32 n;                          /* the parts walked (x014_pd_measure: records used; x014_pd_draw: the next record) */
    u8 *model;                      /* the model breaking (x014_pd_step) */
    s32 light_s[3];                 /* the light through the camera over the model's scale (polygon lists but light table 2) */
    s32 light[3];                   /* the light itself (light table 2) */
    s32 lo[3], hi[3];               /* a part's objects' points: the least and greatest on each axis */
    s32 age;                        /* the break's frames (the fade out) */
} PdVars;                           /* 60 bytes */

#define PD_AT           0x060B2000                          /* the records (up to the scene's status effect records 0x060B3B00) */
#define PD_MAX          64
#define PD_PARTS        ((PdPart *)PD_AT)
#define PD_V            ((PdVars *)(PD_AT + PD_MAX * 104))  /* 0x060B3A00-0x060B3A3F */
#define PD_END          0x060B3B00
#define PD_DONE         36              /* the break's record's byte set after PD_SETTLE frames: the fall ends */
#define PD_WANT         36              /* the fall's record's byte: this model breaks (x014_fall_start) */
#define PD_FADE         36              /* the first part's fade starts; the others' up to 15 frames later (its number's low four bits) */
#define PD_MESH         8               /* a part's frames as a mesh before it is gone */
#define PD_SETTLE       60              /* the frames before the fall ends, every part gone (PD_FADE + 15 + PD_MESH): about the original's fall
                                           and vanishing together (DF3: the scene lasts as long as the fade) */

typedef char pd_fits[(PD_AT + PD_MAX * 104 + (s32)sizeof(PdVars) <= PD_END && sizeof(PdPart) == 104) ? 1 : -1];

#endif
