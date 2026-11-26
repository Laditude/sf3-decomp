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
 * PC (SF3PC compiles this C): its renderer is natively wide, so the WIDE_*_ON tests are 0 there whatever the switch. */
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
#define WIDE_SPAN_MAX   (WIDE_W * 2)            /* the VDP2 window's end in half pixels: 640, 704 */
#define WIDE_FB_ROW     (512 * 2 - WIDE_W * 2)  /* VDP1's frame-buffer store: the bytes of a row past the screen (x 320 or 352-511) */
#define WIDE_FB_PAGE    (WIDE_FB_ROW * 256)     /* and of a page (256 rows): 0x18000, 0x14000 */

#endif
