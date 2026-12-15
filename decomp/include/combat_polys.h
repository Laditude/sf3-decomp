/* OPT_COMBAT_POLYS_552 (the owner, 15 Dec 2026, sheet WP1 A: "A), if stable"): combat models of up to 552 polygons a side
 * on the Saturn (the original 512). Catalog combat-polys-552; docs/RAM_SLACK.md, docs/ENGINE_NOTES.md "Combat models up to
 * 552 polygons a side".
 *
 * What limits a side. X014 gives each lit polygon of a combat model a VDP1 gouraud colour record (8 bytes, handle = the
 * side's base + its number; x014_gouraud_number numbers them, the first variant from 0, the others after it). 1ST's shading
 * (sgl_gour_init 0x06013274, sgl_gour_shade 0x060132A8) keeps the records as ONE block in work RAM (record = block + (handle
 * - 0xFA00) x 8) and copies the used range to VDP1 0x25C00000 + handle x 8. The original: 2 x 512 records at *0x0609A520 =
 * 0x060B6000 (handles 0xFA00-0xFDFF; the far side from 0xFC00), the shade table (one halfword per point of an object; monster
 * 87 has 507 points in one object, so it needs its 1 KB) at *0x0609A51C = 0x060B5C00, three 32-entry colour ramps at handles
 * 0xFE00 (near model, x014_model_load +76), 0xFE20 (far model) and 0xFE40 (the stage, 0x0609D2BA, x014_vdp2_init); 1ST's
 * shared gouraud tables from 0xFF00 (VRAM 0x7F800).
 *
 * The room. In a combat scene X014 owns work RAM 0x060B0000-0x060BFFFF (the battle map's height, attribute and region maps
 * and what follows them; after each scene X006 x006_map_init writes the map again before reading it). Its pools by its own
 * words: items 0x060B0000 (*0x0609A558), status effects 0x060B3B00 (*0x0609A550), X015's HUD buffers 0x060B4000-0x060B47FF,
 * the two sides 0x060B4800 (*0x0609A54C), the line-scroll table 0x060B5000 (*0x0609A244: 240 rows of 12 bytes written,
 * 0xC00 copied to VDP2 0x25E59000 by x014_line_colours_task; every writer, X014's horizon and the effects' wave, background
 * and e55 tables, stops at row 239), the shade table, the records, the part pool 0x060B8000 (*0x0609A554, 110 x 0xA4, to
 * 0x060BC677) and the sprite effects 0x060BC800 (*0x0609A36C, 170 x 0x54, to 0x060BFFC7). Spare: rows 240-255 of the
 * line-scroll table (0x060B5B40-0x060B5BFF, copied to VDP2 below the 224 lines shown), 0x060BC678-0x060BC7FF and
 * 0x060BFFC8-0x060BFFFF. With the shade table, the records, the part pool and the sprite effects packed from row 240 up to
 * 0x060C0000 the records get 2 x 552. Each pool is reached only through its word: the words are in no other file of S3's
 * disc and in no export of X014 (the export table 0x06088000), and the pools' addresses appear elsewhere only as the battle
 * map's (outside combat scenes), X022's face buffer (scenes) and X044's own viewer. Moving a pool is setting its word before
 * its first use: x014_models_init, called before x014_spreff_clear in the combat's set-up (S1's, S2's and the PD's combats
 * run S3's X014 too).
 *
 * VDP1: records 0xFA00-0xFE4F (the far side from 0xFA00 + 552 = 0xFC28), the ramps at 0xFE50 / 0xFE70 / 0xFE90 (to 0xFEAF;
 * nothing in the C sets a handle 0xFE60-0xFEFF, and 1ST's tables start at 0xFF00). The textures end at 0x7D000 = handle 0xFA00.
 *
 * A polygon past 552 shares its side's last record (as FIX_X014_POLY_LIMIT does past 512): it draws, in that record's colours.
 * The Saturn only: SF3PC keeps 512 (pc_model_polys, p0/src/sglbuf.cpp; PC Native, 15 Dec 2026). X044 (the model viewer)
 * keeps its own 512. */
#ifndef COMBAT_POLYS_H
#define COMBAT_POLYS_H

#if defined(PLATFORM_PC) || !OPT_COMBAT_POLYS_552
#define CP552_ON            0
#else
#define CP552_ON            1
#endif

#define CP552_N             552                     /* records a side */
#define CP552_SHADE         0x060B5B40              /* the shade table, 0x400: to 0x060B5F3F (line-scroll rows 240-255 first) */
#define CP552_RECS          0x060B5F40              /* the records, 2 x 552 x 8 = 0x2280: to 0x060B81BF */
#define CP552_PARTS         0x060B81C0              /* the part pool, 110 x 0xA4 = 0x4678: to 0x060BC837 */
#define CP552_SPREFF        0x060BC838              /* the sprite effects, 170 x 0x54 = 0x37C8: to 0x060BFFFF */
#define CP552_RAMP_NEAR     0xFE50                  /* the colour ramps (32 handles each) after the records' 0xFA00-0xFE4F */
#define CP552_RAMP_FAR      0xFE70
#define CP552_RAMP_STAGE    0xFE90

/* the layout's arithmetic, checked by the compiler */
typedef char cp552_shade_fits[CP552_SHADE + 0x400 == CP552_RECS ? 1 : -1];
typedef char cp552_recs_fit[CP552_RECS + 2 * CP552_N * 8 == CP552_PARTS ? 1 : -1];
typedef char cp552_parts_fit[CP552_PARTS + 110 * 0xA4 == CP552_SPREFF ? 1 : -1];
typedef char cp552_spreff_fits[CP552_SPREFF + 170 * 0x54 <= 0x060C0000 ? 1 : -1];
typedef char cp552_handles_fit[0xFA00 + 2 * CP552_N <= CP552_RAMP_NEAR && CP552_RAMP_STAGE + 32 <= 0xFF00 ? 1 : -1];

#endif
