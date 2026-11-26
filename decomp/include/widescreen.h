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
 * PC (SF3PC compiles this C): its renderer is natively wide, so the WIDE_*_ON tests are 0 there whatever the switch. */
#ifndef WIDESCREEN_H
#define WIDESCREEN_H

#define WIDE_X          0xC000          /* 16.16: 3/4, the 3D view's x (4:3 -> 16:9) */
#define WIDE_LIGHT_X    0x1C71C         /* 16.16: 16/9, a light's x scaled back (the camera's 3/4 taken twice) */
#define WIDE_2D_X(x)        (((x) * 3 + 2) >> 2)               /* a VDP1 x (from the screen's centre) at 3/4, rounded */
#define WIDE_2D_SCREEN_X(x) (40 + WIDE_2D_X(x))                /* a screen x (0-319) at 3/4 about the centre (160) */

#ifdef PLATFORM_PC
#define WIDE_3D_ON      0                       /* SF3PC renders wide itself: never, whatever the switch */
#define WIDE_2D_ON      0
#else
#define WIDE_3D_ON      OPT(WIDESCREEN_3D)      /* if (WIDE_3D_ON) ...: GCC drops the branch when the switch is off */
#define WIDE_2D_ON      OPT(WIDESCREEN_2D)      /* if (WIDE_2D_ON) ...: the same for the 2D (C) */
#endif

#endif
