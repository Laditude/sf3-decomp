/* X016 (S3 V1.001, base 0x06088000, file 0x1D2, 3,500 bytes): the battle map's overview. X007's map menu (0x060594CC,
 * its third choice) loads it over X017 and calls export 0: a window of the battlefield seen from above, four pixels a
 * tile, each tile's colour the average of its texture (a 256-colour palette of 3-bit red and green, 2-bit blue), the
 * units as blinking markers coloured by side and an arrow where the camera looks; Up and Down scroll it when the map
 * is taller than the window, A, B or C close it. One export slot, then the code (0x0608800C-0x06088D78), the marker's
 * pattern and colours and BSS from 0x06088DAC (the image at 0x060890E4, 64 KB). 11 functions, all in C. */
#include "sf3.h"

/* 1ST */
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (u32))          /* a handle freed */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* an image laid out in VDP1
                                                                      memory (handle, w, h, depth, source, 64): its
                                                                      address, 0 no room */
#define s1st_13BEC          CALLF(FN1ST(0x06013BEC), u32, (s32))          /* a sprite slot's VDP1 address */
#define s1st_13C0C          CALLF(FN1ST(0x06013C0C), u32, (void))         /* the next free VDP1 address */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle (0x280: none) */
#define s1st_vdp_queue      CALLF(FN1ST(0x0601700C), s32, (u32, u32, s32))    /* a copy to VDP memory queued (source,
                                                                      destination, bytes) */
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))     /* signed a / b */
#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan) */

/* X002 (0x0602A000) */
#define x002_record         CALLF(0x0602A084, u8 *, (s32))         /* export 11: a unit's record */

/* X003 (text and windows, 0x06036800) */
#define x003_export2        CALLF(0x06036818, u32, (s32, s32, s32, s32, s32))   /* a window (x, y, w, h, kind) */
#define x003_window_close_se CALLF(0x06036830, void, (u32))        /* export 4: a window closed, with its sound */
#define x003_cmd_new        CALLF(0x06036878, u8 *, (void))        /* export 10: a sprite command (0: none free) */
#define x003_cmd_link       CALLF(0x06036884, void, (u32, u8 *, s32))   /* export 11: (list, command, priority) */
#define x003_export32       CALLF(0x06036980, u32, (u32, s32, s32, s32, s32))   /* a window's arrow (window, 1, 0, 0,
                                                                      0) */
#define x003_export33       CALLF(0x0603698C, void, (u32, s32, s32, s32))   /* its place (record, x, y, z) */

/* X006 (the map, 0x06043D00) */
#define x006_attr_map       CALLF(0x06043D60, u32, (void))         /* export 8: the tile-attribute map (64 x 64 bytes,
                                                                      the tile's texture, 0xFF none), 0 none */
#define x006_tex_size       CALLF(0x06043D6C, void, (s32, s16 *))  /* export 9: a texture's two half-words */
#define x006_hdr_92         CALLF(0x06043D78, s16 *, (void))       /* export 10: the map header's word +92 (the
                                                                      camera's bounds: +8 x, +10 z, +12 x, +14 z) */

/* X007 (the battle, 0x06054500) */
#define x007_units_list     CALLF(0x060545B4, s32, (s16 *))        /* export 15: the units with HP on the active front
                                                                      into out: their count */

#define PAD_HOLD            MEM16(0x060214AC)       /* the pad: held */
#define CAMERA_AT           0x06023AD0              /* the point the camera looks at (16.16 x, y, z) */
#define CAMERA_POS          0x06023AE0              /* the camera's position */

/* the module's data and variables */
#define MARK_PATTERN        ((u8 *)0x06088D78)      /* the marker, 4 x 8 pixels: 0 clear, 1 the colour, 2 darker */
#define MARK_COLOURS        ((u8 *)0x06088D98)      /* the 16 markers' colours (by the unit's side, record +0x97) */
#define MARK_SHADES         ((u8 *)0x06088DA8)      /* the four blink frames' masks */
#define B                   ((s32 *)0x06088DAC)     /* the map: [0] [1] its corner, [2] [3] its size (in pixels, a
                                                       tile is 4; the camera's bounds / 8, multiples of 8), [4] the
                                                       attribute map, [6] the image's handle, [7] its VDP1 address */
#define TEX_WH              ((u16 *)0x06088DC0)     /* the tile texture's width and height (B[5]) */
#define V                   ((s32 *)0x06088DCC)     /* the view: [0] [1] the map's corner in the window, [2] [3] the
                                                       window's size, [4] [5] its corner on the map, [6] [7] copies of
                                                       [2] [3], [8] the window, [9] the map's sprite command */
#define WIN                 ((u32)V[8])
#define ROW0                (*(s16 *)0x06088DF4)    /* the first row shown at the start */
#define SCROLL              (*(s16 *)0x06088DF6)    /* rows scrolled since (V + 42) */
#define CUR                 MEM32(0x06088DFC)       /* the arrow's window (32 x 32) */
#define CUR_ARROW           MEM32(0x06088E00)       /* its arrow */
#define UNITS               ((s16 *)0x06088E04)     /* the units shown */
#define UNIT_COUNT          (*(s32 *)0x06088EF4)
#define UNIT_CMDS           ((u8 **)0x06088EF8)     /* their sprite commands */
#define MARKS_H             MEM32(0x060890D8)       /* the markers' handle */
#define MARKS_ADDR          (*(s32 *)0x060890DC)    /* their VDP1 address */
#define FRAME               MEM32(0x060890E0)       /* frames shown (the markers blink with bits 0-1) */
#define IMAGE               0x060890E4              /* the map's image, a byte a pixel */
#define CLUT                0x060990E4              /* the palette (256 RGB555) */
#define MARKS_IMG           0x060992E4              /* the markers: 4 frames x 16 colours x 32 bytes */
#define IMG_H               (*(s32 *)0x0609A2E4)    /* the image's height in VDP1 memory */
#define IMG_W               (*(s32 *)0x0609A2E8)    /* its width */

ORIG(0x06088608) void x016_rows(s32 k);
ORIG(0x0608875C) s32 x016_map_layout(void);
ORIG(0x060887BC) s32 x016_relayout(s32 h, s32 off);
ORIG(0x06088800) void x016_palette(void);
ORIG(0x0608885C) void x016_tile_colours(u8 *out, u32 tex);
ORIG(0x06088954) void x016_cursor(void);
ORIG(0x06088A30) s32 x016_marks(void);
ORIG(0x06088B00) void x016_units_draw(void);
ORIG(0x06088C38) void x016_units_move(void);

/* export 0: the overview until A, B or C (0), -1 when there is no attribute map, window, sprite command or room in
 * VDP1 memory. The map's bounds come from the camera's (X006 export 10) / 8; a map too big for the free VDP1 memory
 * (less 4 KB) keeps only the rows the window shows there and lays them out again from RAM as it scrolls. The window
 * zooms and turns in over 16 frames while the image is built four rows a frame. */
ORIG(0x0608800C) s32 x016_map(void)
{
    s32 free = 0x25C7D000 - s1st_13C0C();
    s32 big = 0;
    s16 *cb = x006_hdr_92();
    s32 w, h, i, k, addr;
    u16 p;
    u8 *cmd;

    B[0] = (cb[4] >> 3) & ~7;
    B[1] = ((0x800 - cb[7]) >> 3) & ~7;
    B[2] = (((cb[6] >> 3) + 7) & ~7) - B[0];
    B[3] = ((((0x800 - cb[5]) >> 3) + 7) & ~7) - B[1];
    if (B[0] < 0) B[0] = 0;
    if (B[1] < 0) B[1] = 0;
    if ((u32)B[2] > 0x800) B[2] = 0x800;
    if ((u32)B[3] > 0x800) B[3] = 0x800;
    IMG_W = w = B[2];
    IMG_H = h = B[3];
    V[2] = w;
    V[3] = h > 0xC0 ? 0xC0 : h;
    if (free - 0x1000 < w * h) {
        big = 1;
        IMG_H = (s1st_div(free - 0x1000, w) + 7) & ~7;
        if (IMG_H > V[3]) IMG_H = V[3];
        V[3] = IMG_H;
    }
    UNIT_COUNT = x007_units_list(UNITS);
    B[4] = x006_attr_map();
    if (!B[4]) return -1;
    V[8] = x003_export2(0xA0, 120, V[2], V[3], 0);
    if (!V[8]) return -1;
    *(s32 *)(WIN + 16) = 0;
    *(s32 *)(WIN + 40) = 0;
    *(s32 *)(WIN + 28) = 0;
    V[9] = (s32)x003_cmd_new();
    if (!V[9]) {
        x003_window_close_se(WIN);
        return -1;
    }
    for (i = 0; i < UNIT_COUNT; i++) UNIT_CMDS[i] = x003_cmd_new();
    for (k = 0; k <= 15; k++) {
        *(s16 *)(WIN + 20) = (k + 1) * 0x1800 - 0x8000;
        *(s32 *)(WIN + 16) = (k + 1) * 0x1000;
        x016_rows(k);
        s1st_frame_wait(1);
    }
    B[6] = x016_map_layout();
    if (B[6] == 0x280 || (MARKS_H = x016_marks()) == 0x280) {
        x003_window_close_se(WIN);
        s1st_text_free(B[6]);
        return -1;
    }
    x016_palette();
    V[6] = w = V[2];
    V[7] = h = V[3];
    V[4] = (*(s16 *)CAMERA_AT >> 3) - V[6] / 2;
    V[5] = ((0x7FF - *(s16 *)(CAMERA_AT + 8)) >> 3) - V[7] / 2;
    if (V[4] < B[0]) V[4] = B[0];
    if (V[4] > B[0] + (B[2] - w)) V[4] = B[0] + (B[2] - w);
    if (V[5] < B[1]) V[5] = B[1];
    if (V[5] > B[1] + (B[3] - h)) V[5] = B[1] + (B[3] - h);
    ROW0 = V[5];
    SCROLL = 0;
    CUR = x003_export2(0xA0, 120, 32, 32, -1);
    if (CUR) {
        CUR_ARROW = x003_export32(CUR, 1, 0, 0, 0);
        x003_export33(CUR_ARROW, 16, 16, 0);
    }
    cmd = (u8 *)V[9];
    V[0] = 0x80 - V[2] / 2 - V[4];
    V[1] = 0x80 - V[3] / 2 - V[5];
    *(s16 *)(cmd + 8) = V[2] / 2;
    *(s16 *)(cmd + 10) = V[3] / 2;
    *(u32 *)(cmd + 12) = 0x10000;
    *(s16 *)(cmd + 16) = 2;
    *(s16 *)(cmd + 20) = 0xA0;
    *(s16 *)(cmd + 22) = 0x2100;
    *(u16 *)(cmd + 26) = ((IMG_W / 8) << 8) | V[3];
    *(s16 *)(cmd + 24) = (B[7] + (ROW0 - (B[1] & ~3)) * IMG_W) >> 3;
    *(s16 *)(cmd + 44) = 0;
    *(s16 *)(cmd + 46) = 0;
    x003_cmd_link(WIN, cmd, 2);
    x016_units_draw();
    for (;;) {
        p = PAD_HOLD;
        if (p & 0x0700) break;
        if (p & 0x1000)
            for (i = 0; i < 4; i++)
                if (SCROLL + V[5] > B[1]) SCROLL--;
        if (PAD_HOLD & 0x2000)
            for (i = 0; i < 4; i++)
                if (SCROLL + V[5] + V[7] < B[1] + B[3]) SCROLL++;
        if (!big) {
            addr = B[7] + (ROW0 + SCROLL - (B[1] & ~3)) * IMG_W;
        } else {
            x016_relayout(B[6], (ROW0 + SCROLL - (B[1] & ~3)) * IMG_W);
            addr = B[7];
        }
        *(s16 *)(cmd + 24) = addr >> 3;
        x016_units_move();
        x016_cursor();
        s1st_frame_wait(1);
    }
    if (CUR) x003_window_close_se(CUR);
    x003_window_close_se(WIN);
    s1st_frame_wait(1);
    s1st_text_free(B[6]);
    s1st_text_free(MARKS_H);
    return 0;
}

/* unused */
ORIG(0x06088604) void x016_nothing(void)
{
}

/* the image's map rows 4k to 4k + 3 (those inside the bounds): each tile 4 x 4 pixels from its texture (black for none),
 * the attribute map's rows bottom up */
ORIG(0x06088608) void x016_rows(s32 k)
{
    s32 x0 = B[0] >> 2, y0 = B[1] >> 2;
    s32 x1 = (B[2] >> 2) + x0, y1 = y0 + (B[3] >> 2);
    s32 x, y, i, j;
    u8 px[16], *a, *s, *d;
    u32 tex;
    for (y = k * 4; y < (k + 1) * 4; y++) {
        if (y >= y1) return;
        if (y < y0) continue;
        a = (u8 *)B[4] + (63 - y) * 64 + x0;
        for (x = 0; x < x1 - x0; x++, a++) {
            if (*a != 0xFF) {
                tex = s1st_13BEC(*a);
                x006_tex_size(*a, (s16 *)TEX_WH);
                TEX_WH[0] = (u8)TEX_WH[0];
                TEX_WH[1] = (u8)TEX_WH[1];
                x016_tile_colours(px, tex);
            } else {
                for (i = 0; i <= 15; i++) px[i] = 0;
            }
            s = px;
            d = (u8 *)IMAGE + x * 4 + (y - y0) * (IMG_W * 4);
            for (j = 0; j <= 3; j++) {
                for (i = 0; i <= 3; i++) *d++ = *s++;
                d += IMG_W - 4;
            }
        }
    }
}

/* the map's image laid out in VDP1 memory (B[7] its address): its handle, 0x280 when none or no room */
ORIG(0x0608875C) s32 x016_map_layout(void)
{
    s32 h = s1st_handle_alloc();
    if (h == 0x280) return h;
    B[7] = s1st_handle_layout(h, IMG_W, IMG_H, 2, IMAGE, 64);
    if (!B[7]) h = 0x280;
    return h;
}

/* a big map's image laid out again from byte off on */
ORIG(0x060887BC) s32 x016_relayout(s32 h, s32 off)
{
    if (h != 0x280) s1st_handle_layout(h, IMG_W, IMG_H, 2, IMAGE + off, 64);
    return h;
}

/* the palette, colour bbgggrrr = RGB555 (r << 2, g << 7, b << 13), to colour RAM + 0x200 */
ORIG(0x06088800) void x016_palette(void)
{
    u16 *p = (u16 *)CLUT;
    s32 b, g, r, c, base = 0;
    for (b = 0; b <= 3; b++, base += 0x2000)
        for (g = 0, c = base; g <= 7; g++, c += 0x80)
            for (r = 0; r <= 7; r++)
                *p++ = c + r * 4;
    s1st_vdp_queue(CLUT, 0x25F00200, 0x200);
}

/* a tile's 4 x 4 pixels (out) from its RGB555 texture (TEX_WH the size): each the average of four texels around the
 * first quarter of its cell, as a palette colour (a colour that comes out 0 but isn't black: 64, the darkest blue) */
ORIG(0x0608885C) void x016_tile_colours(u8 *out, u32 tex)
{
    u32 w = TEX_WH[0], h4 = TEX_WH[1] >> 2, q = w >> 2;
    u32 dx = q >> 1, dy = (w * h4) >> 1, dxy = dy + dx, row = 0;
    u32 c, v;
    s32 i, j;
    u16 *t;
    u8 *o;
    for (j = 0; j <= 3; j++, out += 4, row += h4) {
        t = (u16 *)(tex + (row + (h4 >> 2)) * TEX_WH[0] * 2 + (q >> 2) * 2);
        o = out;
        for (i = 0; i <= 3; i++, o++, t += q) {
            c = ((t[0] & 0x739C) >> 2) + ((t[dx] & 0x739C) >> 2) + ((t[dy] & 0x739C) >> 2)
                + ((t[dxy] & 0x739C) >> 2);
            v = (((s32)c >> 7) & 0xC0) | ((c >> 4) & 0x38) | ((c >> 2) & 7);
            if (!v && c) v = 64;
            *o = v;
        }
    }
}

/* the arrow: turned the way the camera looks, placed where it looks (off the window: y 9999) */
ORIG(0x06088954) void x016_cursor(void)
{
    s32 x, y;
    if (!CUR) return;
    *(s16 *)(CUR_ARROW + 28) = -0x4000 - (s16)s1st_atan(MEM32(CAMERA_AT + 8) - MEM32(CAMERA_POS + 8),
                                                         MEM32(CAMERA_AT) - MEM32(CAMERA_POS));
    x = (*(s16 *)CAMERA_AT >> 3) + (V[0] - 128);
    y = V[1] + 127 - (*(s16 *)(CAMERA_AT + 8) >> 3) - SCROLL;
    if (x > V[2] / 2) y = 9999;
    if (x < -V[2] / 2) y = 9999;
    *(s16 *)(CUR_ARROW + 4) = x;
    if (y > V[3] / 2) y = 9999;
    if (y < -V[3] / 2) y = 9999;
    *(s16 *)(CUR_ARROW + 6) = y;
}

/* the markers' image (4 frames of 16 colours, each colour masked by the frame's shade, the edge darker) laid out in
 * VDP1 memory: its handle, 0x280 when none or no room */
ORIG(0x06088A30) s32 x016_marks(void)
{
    u8 *d = (u8 *)MARKS_IMG, *s, c;
    s32 f, t, i, h;
    for (f = 0; f <= 3; f++)
        for (t = 0; t <= 15; t++) {
            c = MARK_COLOURS[t] & MARK_SHADES[(f + t) & 3];
            for (i = 0, s = MARK_PATTERN; i <= 31; i++, s++) {
                if (*s == 1) *d++ = c;
                else if (*s == 2) *d++ = c & 0xDB;
                else if (*s == 0) *d++ = 0;
            }
        }
    h = s1st_handle_alloc();
    if (h == 0x280) return h;
    MARKS_ADDR = s1st_handle_layout(h, 4, 0x200, 2, MARKS_IMG, 64);
    if (!MARKS_ADDR) h = 0x280;
    return h;
}

/* the units' markers set up and linked to the window (placed again each frame by 0x06088C38) */
ORIG(0x06088B00) void x016_units_draw(void)
{
    s32 i, x, y;
    u8 *cmd, *rec;
    for (i = 0; i < UNIT_COUNT; i++) {
        cmd = UNIT_CMDS[i];
        rec = x002_record(UNITS[i]);
        x = V[0] + rec[124] * 4 - 126;
        y = rec[126] * 4 + (V[1] - 128) - SCROLL + 2;
        if (x > V[2] / 2) y = 9999;
        if (x < -V[2] / 2) y = 9999;
        *(s16 *)(cmd + 8) = x;
        if (y > V[3] / 2) y = 9999;
        if (y < -V[3] / 2) y = 9999;
        *(s16 *)(cmd + 10) = y;
        *(u32 *)(cmd + 12) = 0x10000;
        *(s16 *)(cmd + 16) = 2;
        *(s16 *)(cmd + 20) = 0xA0;
        *(s16 *)(cmd + 22) = 0x2100;
        *(s16 *)(cmd + 26) = 0x0104;
        *(s16 *)(cmd + 24) = MARKS_ADDR >> 3;
        *(s16 *)(cmd + 44) = 0;
        *(s16 *)(cmd + 46) = 0;
        x003_cmd_link(WIN, cmd, 2);
    }
}

/* each frame: the units' markers at their tiles (record +0x7C x, +0x7E y; off the window: y 9999), coloured by side
 * (+0x97) in the frame's shade */
ORIG(0x06088C38) void x016_units_move(void)
{
    s32 i, x, y;
    u8 *cmd, *rec;
    for (i = 0; i < UNIT_COUNT; i++) {
        cmd = UNIT_CMDS[i];
        rec = x002_record(UNITS[i]);
        x = V[0] + rec[124] * 4 - 124;
        y = V[1] + 127 - rec[126] * 4 - SCROLL;
        if (x > V[2] / 2) y = 9999;
        if (x < -V[2] / 2) y = 9999;
        *(s16 *)(cmd + 8) = V[2] / 2 + x;
        if (y > V[3] / 2) y = 9999;
        if (y < -V[3] / 2) y = 9999;
        *(s16 *)(cmd + 10) = V[3] / 2 + y;
        *(s16 *)(cmd + 24) = (MARKS_ADDR + (((FRAME & 3) << 6) + rec[0x97] * 4) * 8) >> 3;
        *(u16 *)(cmd + 46) &= 0x7FFF;
    }
    FRAME++;
}
