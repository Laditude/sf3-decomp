/* Widescreen (options.h OPT_WIDESCREEN_3D; the 26 Nov 2026 study Work/runs/agents/2026-11-26_widescreen_c.md).
 *
 * B, the 3D: the camera's x scaled by WIDE_X (3/4) in sgl_look_at (1ST 0x06009BF8) before its roll, i.e. the view
 * matrix becomes diag(3/4, 1, 1) x the original's. A projected point's screen x is focal * x / z, so every model,
 * polygon and sprite SGL projects lands 3/4 as far from the screen's centre: 4/3 the horizontal field of view in the
 * same 320 pixels (16:9 from 4:3, anamorphic). SGL's clip test (0x0600C91C) uses the same matrix, so the drawn and
 * culled sets follow the wider view. The game's lights are made through the camera (X006 0x06044E44, X014
 * x014_model_render, X044, the scene props, block 58) and SGL lights an object with its matrix's transpose: both carry
 * the 3/4, so the two places that take a light (sgl_cmd_origin 0x06009CC8, sgl_gour_draw 0x06013374) scale its x by
 * WIDE_LIGHT_X = (4/3)^2 to light as the original does. The combat models' parts of light table 2 are lit by the light
 * as given, not through the camera (X014 0x0609CFC0 in x014_model_render, X044's copy 0x0607ED58, block 17's light):
 * those take WIDE_X first, so the 16/9 leaves the 4/3 the matrix needs.
 *
 * C, the 2D (OPT_WIDESCREEN_2D; phase 1, 26 Nov 2026): X003's windows at 3/4 of their width about the screen's centre.
 * x003_task (0x060379D8) makes each window part's, character's and image's four corners through a matrix (the identity
 * 0x06015676, translated by (-160, -120), then the window's and the element's own translate / scale / turn) into the
 * element's VDP1 command, in VDP1's coordinates (the local origin is the screen's centre); with the switch each corner
 * just made gets x = WIDE_2D_X(x) = round(x * 3/4) (x003_wide_corners, HELPER 0x0603A450). x003_task2 (0x06039F7C) projects the windows' corners in screen
 * pixels (no -160) for the VDP2 shading spans: WIDE_2D_SCREEN_X(x) = 160 + round((x - 160) * 3/4) = 40 + round(x * 3/4),
 * the same pixel. Done at the corners, not as a scale of the matrix (sgl_matrix_scale before the -160): SGL's translate
 * drops the fraction at every step (m[3] += (m[0] * x) >> 16), so a 3/4 matrix put corners up to 3 pixels left of
 * x * 3/4 (state 11, a dialogue's characters), differently for each part: frames, corners and text no longer met as in
 * the original. Rounded once at the end, a corner two parts share stays shared. The rest of the 2D (cursors, unit
 * sprites, combat numbers, scenes, the VDP2 backdrop) is phase 2.
 *
 * 352 (OPT_WIDESCREEN_352; phase 1, 26 Nov 2026): SGL's mode 5 (352 x 240) instead of 1 in s1st_hw_init, and the places
 * that still say 320 made from WIDE_W: the window calls (sgl_window_set's right edge and centre, sgl_window_b's right
 * edge: 1ST s1st_display_init, X006 x006_map_init, the scenes), VDP2 W0's end, X003's shading spans (screen x +
 * WIDE_DX, clamped at WIDE_SPAN_MAX half pixels), VDP1's frame-buffer store (x 352-511: WIDE_FB_ROW bytes a row,
 * WIDE_FB_PAGE a page). Value 1 (a): the camera as the original's (its centre at 176 from the window); 2 (b): B's camera
 * path with WIDE_X 0.825 = (352 / 320) x (3 / 4) and WIDE_LIGHT_X 1 / 0.825^2 (the study's, measured: the gouraud entries
 * equal the original's). With 352 on, it decides WIDE_3D_ON (only (b)) and WIDE_2D_ON (never: the 2D is re-centred, not
 * narrowed), so any mix of the three switches is one of B, C, (a) or (b).
 *
 * PC (SF3PC compiles this C): its renderer is natively wide, so the WIDE_*_ON tests are 0 there whatever the switch.
 *
 * The PC's widescreen (W0 A, 16 Dec 2026; SF3PC's design Work/sf3pc/widescreen_places.md; the owner's W1-W3): SGL's window is
 * widened on both sides to x -pad .. 319 + pad (WIDE_WIN_X0, WIDE_WIN_X1), y and the centre (160, 120: VDP1's local origin)
 * unchanged, so the 3D gains width at the same vertical view (Hor+) and the 2D placed about the centre stays where it is. pad
 * (WIDE_PAD) is the platform's run-time value sf3_pc_wide_pad (pc_sizes.h pc_wide_pad_now: 0 = 4:3, 53 = 16:9, 120 = 21:9); on
 * the Saturn it is 0 and every macro below is the original's constant, so the Saturn's objects are unchanged. Every 3D cull
 * that reads SGL's window words follows on its own (sgl_clip_test, sgl_clip_test_origin, the sphere test 0x06017104, which is
 * SGL's assembly and reads GBR+0x78..+0x7E, sgl_cmd_quad, the slave's off-screen flags and sprite culls); the places that held
 * 4:3 literals take the pad: the window calls (1ST s1st_display_init, X006 x006_map_init, X014 x014_scene, X044 x044_viewer,
 * the scenes X1DAIDAI, X1HNEND2, S2's X1HNEND, PD's X1ILLUST), X006's view window at 16 blocks (x006_view_window), X014's
 * rain and snow (x014_particle_new), the effects' full-screen polygons (WIDE_FX_X0, WIDE_FX_X1) and glows (the centre held
 * within WIDE_FX_X0 .. WIDE_FX_X1, the quads' reach WIDE_FX_REACH), the corner boxes (W1: WIDE_LEFT, WIDE_RIGHT: X011's
 * status and land effect windows, X015's combat HUD) with X003's shading spans behind them (WIDE_SPAN_MIN, WIDE_SPAN_MAX),
 * and W2's flag (WIDE_BARS: sf3_pc_wide_bars, 1 while the picture is one that ends at the 4:3 edge, so the platform draws
 * black side bars: the battle preparation screen, the switch emblem, PD's 640 x 448 illustrations; the title picture and the
 * films (X002 x002_opening, X009 mvp_play), Gabriel's room (X1DREAM, PD's X1BTLPRE and X1F3BKUP), the epilogues (S3's and
 * PD's X1EPILOG); cleared in X002 x002_main between scenes), and SGL's fit of far points (WIDE_FIT_LIM). VDP2's windows
 * (sgl_window_a / _b, the s1st_CCD4 calls beside the window calls) are the renderer's and keep 0 .. WIDE_X1. */
#ifndef WIDESCREEN_H
#define WIDESCREEN_H

#ifdef PLATFORM_PC
#define WIDE_352        0                       /* SF3PC renders wide itself: never, whatever the switch */
#define WIDE_3D_ON      0
#define WIDE_2D_ON      0
#else
#define WIDE_352        OPT(WIDESCREEN_352)     /* 0: 320; 1: 352 (a), the original camera; 2: 352 (b), the camera's x 0.825 */
#define WIDE_3D_ON      (WIDE_352 ? WIDE_352 == 2 : OPT(WIDESCREEN_3D))   /* if (WIDE_3D_ON) ...: GCC drops the branch when off */
#define WIDE_2D_ON      (WIDE_352 ? 0 : OPT(WIDESCREEN_2D))               /* if (WIDE_2D_ON) ...: the same for the 2D (C) */
#endif

#define WIDE_X          (WIDE_352 == 2 ? 0xD333 : 0xC000)       /* 16.16: the 3D view's x, 3/4 (B) or 0.825 (352 (b)) */
#define WIDE_LIGHT_X    (WIDE_352 == 2 ? 0x1781F : 0x1C71C)     /* 16.16: 1 / WIDE_X^2, a light's x scaled back (the camera's x taken twice) */
#define WIDE_2D_X(x)        (((x) * 3 + 2) >> 2)               /* a VDP1 x (from the screen's centre) at 3/4, rounded */
#define WIDE_2D_SCREEN_X(x) (40 + WIDE_2D_X(x))                /* a screen x (0-319) at 3/4 about the centre (160) */

#define WIDE_W          (WIDE_352 ? 352 : 320)  /* the screen's width (SGL's mode 5 or 1) */
#define WIDE_MODE       (WIDE_352 ? 5 : 1)      /* SGL's TV mode (fs_system_reinit): 352 or 320 x 240, non-interlaced */
#define WIDE_X1         (WIDE_W - 1)            /* the 3D window's right edge: 0x13F, 0x15F */
#define WIDE_CX         (WIDE_W / 2)            /* the 3D's centre: 0xA0, 0xB0 (VDP1's local origin follows it) */
#define WIDE_DX         (WIDE_W / 2 - 160)      /* screen x of the 2D placed for 320, re-centred: 0, 16 */
#define WIDE_FB_ROW     (512 * 2 - WIDE_W * 2)  /* VDP1's frame-buffer store: the bytes of a row past the screen (x 320 or 352-511) */
#define WIDE_FB_PAGE    (WIDE_FB_ROW * 256)     /* and of a page (256 rows): 0x18000, 0x14000 */

/* ---- the PC's widescreen (W0 A; see above): every value is the Saturn's own with WIDE_PAD 0 ---- */
#ifdef PLATFORM_PC
#define WIDE_PAD        pc_wide_pad_now()       /* the dots added on each side: 0 (4:3), 53 (16:9), 120 (21:9) */
extern u32 sf3_pc_wide_bars;                    /* W2: 1 while the picture ends at the 4:3 edge (black side bars), else 0 */
#define WIDE_BARS(on)   ((void)(sf3_pc_wide_bars = (on)))
#else
#define WIDE_PAD        0
#define WIDE_BARS(on)   ((void)0)
#endif
#define WIDE_WIN_X0     (-WIDE_PAD)             /* SGL's window (sgl_window_set): its left edge, 0; the PC -pad */
#define WIDE_WIN_X1     (WIDE_X1 + WIDE_PAD)    /* and its right edge, 0x13F (0x15F at 352); the PC 319 + pad */
#define WIDE_SPAN_MIN   (-2 * WIDE_PAD)         /* X003's shading spans (VDP2 line window, half pixels): the left end, 0 */
#define WIDE_SPAN_MAX   (WIDE_W * 2 + 2 * WIDE_PAD)   /* the VDP2 window's end in half pixels: 640, 704; the PC 640 + 2 pad */
#define WIDE_LEFT(x)    ((x) - WIDE_PAD)        /* W1: a corner box on the left (its centre x), moved to the wide screen's edge */
#define WIDE_RIGHT(x)   ((x) + WIDE_PAD)        /* and on the right */
/* W3 (3) (17 Dec 2026, the owner's answer 35: "portraits and text window during dialogue to keep their position relative to
 * the edge"): a dialogue's text window (X003 x003_msg_window, export 14: every message's window, by the x its caller gives,
 * the top-left corner's or the centre's) and its portrait (X022 x022_portrait_open_face, export 101, by its centre x; X022's
 * say functions move a portrait by its message's x, WIDE_DLG_PLACED) keep their distance from the nearer edge: an x left of
 * the 4:3 screen's centre (160) moves left by the pad, right of it right by the pad, 160 itself stays (the centred messages:
 * the battle's, the field's, an item found). 0 at 4:3, while the side bars are on (WIDE_BARS: the sides are black; Gabriel's
 * room has dialogue) and on the Saturn. Menus (X003 export 2 / 3 windows: the icon menus, lists, the yes/no question) stay.
 * v2 (18 Dec 2026, the owner's W3d-2 B and W3d-3 A): a text window placed by its centre (X022's speakers, the centred
 * messages) stays when its centre, after X003's own placement and clamp, is at most WIDE_DLG_ZONE (8) dots from 160
 * (WIDE_DLG_MSG_DX); its portrait then moves alone, by its own x (X022 x022_say_place). A text window placed by its top-left
 * corner (the keepers: shops, churches, inns, the HQ at 87 / 90) moves by the x given, as v1, with its portrait.
 * v3 (22 Dec 2026, the owner on the v2 pictures: "if portrait moves, window needs to move too"): a speaker's text window
 * with a portrait moves with it, always by the same amount: outside the zone both by the message's side (v1), in the zone
 * both by the portrait's side (wide_dlg_pair_dx). X022 tells X003 the move (WIDE_DLG_GO in x003_msg_window's flags); a
 * line without a portrait keeps the zone (v2) */
#ifdef PLATFORM_PC
static inline s32 wide_dlg_dx(s32 x)
{
    s32 pad = WIDE_PAD;
    if (pad <= 0 || sf3_pc_wide_bars || x == 160)
        return 0;
    return x < 160 ? -pad : pad;
}
#define WIDE_DLG_DX(x)      wide_dlg_dx(x)
#define WIDE_DLG_ZONE       8                   /* v2: the middle zone, dots from 160 each side (the owner's W3d-3 A) */
static inline s32 wide_dlg_msg_dx(s32 cx)
{
    if (cx >= 160 - WIDE_DLG_ZONE && cx <= 160 + WIDE_DLG_ZONE)
        return 0;
    return wide_dlg_dx(cx);
}
#define WIDE_DLG_MSG_DX(cx) wide_dlg_msg_dx(cx)   /* v2: a text window by its centre cx: 0 in the middle zone */
/* v3: a speaker's message at centre x and its portrait at centre px (X022 x022_say_place, before or after the portrait's move:
 * in the zone the move is away from the middle, so px keeps its side) move together by this */
static inline s32 wide_dlg_pair_dx(s32 x, s32 px)
{
    s32 d = wide_dlg_msg_dx(x);
    return d ? d : wide_dlg_dx(px);
}
/* v3: x003_msg_window's flags (PC only; X003's own are bits 0-11): bits 28-30 = 1 move left by the pad, 2 right (a value
 * from a sign-extended negative, 7, is neither): the window goes with its portrait (X022's say functions) */
#define WIDE_DLG_GO_L       0x10000000
#define WIDE_DLG_GO_R       0x20000000
#define WIDE_DLG_GO(dx)     ((dx) < 0 ? WIDE_DLG_GO_L : (dx) > 0 ? WIDE_DLG_GO_R : 0)
#define WIDE_DLG_GO_OF(fl)  (((u32)(fl) >> 28 & 7) == 1 ? WIDE_DLG_DX(0) : ((u32)(fl) >> 28 & 7) == 2 ? WIDE_DLG_DX(320) : 0)
#define WIDE_DLG_GOES(fl)   (((u32)(fl) >> 28 & 7) == 1 || ((u32)(fl) >> 28 & 7) == 2)
#define WIDE_DLG_PLACED     0x10000             /* X022's pflags (PC only): the portrait's x is placed already (its message's move) */
#endif
/* the effects (EFFECT.BIN; VDP1 coordinates about the centre): a full-screen polygon's left and right x, -0xA0 and 0x9F; a
 * glow's centre (a projected point) is held between them (x below WIDE_FX_X0 to WIDE_FX_X0, above WIDE_FX_X1 to WIDE_FX_X1 + 1,
 * the original's 0xA0) */
#define WIDE_FX_X0      (-0xA0 - WIDE_PAD)
#define WIDE_FX_X1      (0x9F + WIDE_PAD)
/* a glow's quads reach xo (-r or r) from its centre x: r = 0x140 (320) reaches both edges of the 4:3 screen from any centre
 * on it; the PC's reach the wide edges, xo unchanged where it already does (the glow's look), else to that edge */
#ifdef PLATFORM_PC
static inline s32 wide_fx_reach(s32 x, s32 xo)
{
    s32 e = xo < 0 ? x + 0xA0 + WIDE_PAD : 0xA0 + WIDE_PAD - x;
    if (xo < 0)
        return -xo >= e ? xo : -e;
    return xo >= e ? xo : e;
}
#define WIDE_FX_REACH(x, xo)    wide_fx_reach((x), (xo))
#else
#define WIDE_FX_REACH(x, xo)    (xo)
#endif
/* SGL's fit of a projected point flagged off-screen (sgl_slv_fit 0x06015C8C): pulled back along its ray from the centre to
 * within +-0x200 dots, 3.2 times the 4:3 half width (160). A near polygon with a point past it gets bent edges, off the 4:3
 * screen; the PC's wide view showed them (S1 battle 2's deck, 21:9). The PC's limit keeps the same 3.2 times its half width,
 * 160 + pad (0x200 at pad 0, 681 at 53, 896 at 120) */
#define WIDE_FIT_LIM    (0x200 + WIDE_PAD * 16 / 5)

#endif
