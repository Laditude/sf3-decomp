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
 * C, the 2D (to come, OPT_WIDESCREEN_2D): the same WIDE_X about the screen's centre for the 2D layer.
 *
 * PC (SF3PC compiles this C): its renderer is natively wide, so the WIDE_*_ON tests are 0 there whatever the switch. */
#ifndef WIDESCREEN_H
#define WIDESCREEN_H

#define WIDE_X          0xC000          /* 16.16: 3/4, the 3D view's x (4:3 -> 16:9) */
#define WIDE_LIGHT_X    0x1C71C         /* 16.16: 16/9, a light's x scaled back (the camera's 3/4 taken twice) */

#ifdef PLATFORM_PC
#define WIDE_3D_ON      0                       /* SF3PC renders wide itself: never, whatever the switch */
#else
#define WIDE_3D_ON      OPT(WIDESCREEN_3D)      /* if (WIDE_3D_ON) ...: GCC drops the branch when the switch is off */
#endif

#endif
