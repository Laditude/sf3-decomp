/* The specials' effect type 24 (EFFECT.BIN block 43, 9 specials: ef_variant 1 Twin Slash; 2 Poison Blade, Power Throw,
 * Boomerang, Fatal Strike, Goddess Charm, Stun Needle; 3 Rocket Punch, Rocket Anchor; tools/decomp/effects.py, the
 * library in lib_effect.c): no magic circle, no sound, no fade of its own; the near side's attack animation plays and
 * the block counts its hits into the near side's model (+0xF1, the hits landed: X014's x014_hits_now):
 *   1: every second hit event (+0xEE) lands 2 (the two blades);
 *   2, 3: at the last hit event (x014_hit_count of the animation) the hits counted land at once.
 *   3 also leaves a trail of smoke from the near side's point 17 (the fist, the anchor) once its first hit (+0xF7) is
 *     shown: each frame two puffs, at the point and half way back to the last frame's, 32 puffs live at most; a puff is
 *     a 10.0 x 10.0 quad in X014's 24 x 24 smoke frames (X014 0x0609D400, 9 handles; order 71, colour 0x300, dir 2),
 *     for 5 frames frames 0, 2, 4, 6, 8, turned 22.5 degrees a frame, drawn in the camera's matrix.
 * The start waits for the near side's hit (ef_hit_wait); the end (stub 2) is the shared one. */
#include "effect.h"

typedef struct { s32 p[3]; s16 t; s16 pad; } E43Puff;     /* t: its frame (0-4; -1 free) */

#define E43_SMOKE       ((u16 *)X014_VAR(110))      /* X014 0x0609D400: the smoke's 9 frames (handles) */
#define E43_N           (*(s16 *)0x0604B640)        /* the puffs started (mod 32: the next slot) */
#define E43_STARTED     (*(u8 *)0x0604B642)
#define E43_TRAIL       (*(u8 *)0x0604B643)         /* variant 3: the first hit shown, the trail on */
#define E43_TWIN        (*(s32 *)0x0604B644)        /* variant 1: hit events mod 2 */
#define E43_HITS        (*(s32 *)0x0604B648)        /* variants 2, 3: the hit events seen */
#define E43_POLY        ((EfPoly *)0x0604BB80)      /* 9 quads (points 0, 1, 3, 2) */
#define E43_PUFF        ((E43Puff *)0x0604BC40)     /* 32 puffs */
#define E43_ATTR        ((EfAttr *)0x0604BE40)      /* 9: smoke frame i */
#define E43_PREV        ((s32 *)0x0604BEB0)         /* the near side's point 17 the frame before */
#define E43_PTS         ((s32 (*)[3])0x0604BEC0)    /* the quad's 4 points: x, y -5.0 or 5.0, z 0 */
#define E43_OBJ         ((EfObj *)0x0604BEF0)       /* 9 objects, one a frame */
#define E43_PT          ((s32 *)0x0604BFB0)         /* the near side's point 17 */

/* the 9 objects (one quad each, smoke frame i), the quad's points, all puffs free */
ORIG(0x0604B0AC) void e43_init(void)
{
    s32 i, j;
    u16 *s = E43_SMOKE;
    EfAttr *a;
    for (i = 0; i <= 8; i++) {
        E43_POLY[i].v[0] = 0;
        E43_POLY[i].v[1] = 1;
        E43_POLY[i].v[2] = 3;
        E43_POLY[i].v[3] = 2;
        a = &E43_ATTR[i];
        a->flag = 1;
        a->sort = 71;
        a->tex = s[i];
        a->atr = 0x14A0;
        a->col = 0x300;
        a->gou = 0;
        a->dir = 2;
    }
    for (i = 0; i <= 1; i++)
        for (j = 0; j <= 1; j++) {
            E43_PTS[2 * i + j][0] = j * 0xA0000 - 0x50000;
            E43_PTS[2 * i + j][1] = i * 0xA0000 - 0x50000;
            E43_PTS[2 * i + j][2] = 0;
        }
    for (i = 0; i <= 8; i++) {
        E43_OBJ[i].pts = (u32)E43_PTS;
        E43_OBJ[i].npts = 4;
        E43_OBJ[i].polys = (u32)&E43_POLY[i];
        E43_OBJ[i].npolys = 1;
        E43_OBJ[i].attrs = (u32)&E43_ATTR[i];
    }
    for (i = 0; i <= 31; i++)
        E43_PUFF[i].t = -1;
}

/* the trail: two puffs started (at the point, and half way to the last frame's), then each live one drawn at its
 * place turned by t x 22.5 degrees in smoke frame 2t, a frame on (free after 5) */
ORIG(0x0604B1C8) void e43_smoke(void)
{
    s32 i, k, t;
    E43Puff *p;
    p = &E43_PUFF[(s16)(E43_N++ % 32)];
    p->p[0] = E43_PT[0];
    p->p[1] = E43_PT[1];
    p->p[2] = E43_PT[2];
    p->t = 0;
    p = &E43_PUFF[(s16)(E43_N++ % 32)];
    p->p[0] = (E43_PT[0] + E43_PREV[0]) / 2;
    p->p[1] = (E43_PT[1] + E43_PREV[1]) / 2;
    p->p[2] = (E43_PT[2] + E43_PREV[2]) / 2;
    p->t = 0;
    for (i = 0, p = E43_PUFF; i <= 31; i++, p++) {
        t = p->t;
        if (t == -1)
            continue;
        s1st_15620();
        sgl_translate(p->p[0], p->p[1], p->p[2]);
        sgl_rot_z((s16)(t << 12));
        k = 2 * t % 9;
        sgl_cmd_queue_obj((u32)&E43_OBJ[k]);
        s1st_15650();
        p->t = t + 1;
        if ((s16)(t + 1) > 4)
            p->t = -1;
    }
}

/* the effect's start (stub 0; -1 if started already): the wait for the near side's hit with X014's effect code, the
 * objects; 0 */
ORIG(0x0604B350) s32 e43_start(void)
{
    if (E43_STARTED)
        return -1;
    E43_STARTED = 1;
    ef_hit_wait(EF_CODE);
    e43_init();
    return 0;
}

/* the frame task (ef_begin adds it): the hits landed by the variant (the file's header); variant 3 the point 17 kept
 * (the trail on from the first hit shown); the trail drawn in the camera's matrix */
ORIG(0x0604B38C) void e43_main_task(void)
{
    u8 **side0 = (u8 **)X014_VAR(95);
    if (ef_variant == 1 && F8(*side0, 0xEE)) {
        E43_TWIN = (E43_TWIN + 1) % 2;
        if (!E43_TWIN)
            F8(*side0, 0xF1) = 2;
    }
    if ((u32)(ef_variant - 2) <= 1 && F8(*side0, 0xEE)) {
        E43_HITS++;
        if (E43_HITS == x014_hit_count(*side0, EF_ANIM0))
            F8(*side0, 0xF1) = E43_HITS;
    }
    if (ef_variant == 3) {
        if (F8(*side0, 0xF7))
            E43_TRAIL = 1;
        E43_PREV[0] = E43_PT[0];
        E43_PREV[1] = E43_PT[1];
        E43_PREV[2] = E43_PT[2];
        x014_model_pt(*side0, 17, E43_PT);
    }
    s1st_15676();
    sgl_look_at(CAM_POS, CAM_TARGET, CAM_ROLL);
    if (E43_TRAIL)
        e43_smoke();
    s1st_15650();
}
