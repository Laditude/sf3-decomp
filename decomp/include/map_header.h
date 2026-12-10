/* map_header.h: the map file's header words that S1's and S2's scene code reads, on the S3 layout (wtr1, 10 Dec 2026).
 *
 * S1's and S2's maps have a 22-word header; S3's has 24: tools/port/mpd.py inserts two words after word 16 (palette 3 and the
 * texture-id list) and every ported map goes through it (port_scenes.py port_map), so S1's and S2's scene code, running on S3's
 * engine, always reads converted maps. The scene code was drafted from the original files, which name S2-layout offsets: the
 * header's words 17-21 (+0x44 .. +0x57) are at +0x4C .. +0x5F now. The ones the scenes read are the light vector, three
 * halfwords {x, y, z} at +0x44, +0x46, +0x48 in the original and +0x4C, +0x4E, +0x50 here (S3's own sc_light_pulse reads +0x4E).
 *
 *   MAPHDR_S12(0x46)   "the original's header offset 0x46", as an offset into a converted map's header
 *
 * Use it on every header offset from 0x44 up that S1/S2 scene C names; offsets below 0x44 (words 0-16) are the same in both
 * layouts. docs/ENGINE_NOTES.md "Map header words 17-21 in S1/S2 scene C" lists the sites; tools/decomp/hdrfix.py patches the
 * same reads in original code a packed build keeps.
 */
#ifndef MAP_HEADER_H
#define MAP_HEADER_H

#define MAPHDR_S3_SHIFT 8                       /* two inserted words */
#define MAPHDR_S12(off) ((off) + MAPHDR_S3_SHIFT)

#endif
