/* The scene library, batch scn_01: functions a few scene files share (S3 scene files, X1*.BIN at 0x0605E000;
 * tools/decomp/scenes.py). Each block names the copy it was written from; the files sharing it are in its comment.
 *
 * Scene starts that pick the map's scenery table and start the object lists (X1AHIRU/X1BTL317 with a light sweep,
 * X1BARRIE/X1BTL308 and X1ASBRK3/X1S3C4OP with DSP water: a ripple grid job, a colour table of two 128-colour ramps
 * and a texture job); the gold window and the curse lifted at a church (X1BEERCH/X1DLMA_C, lib_town1.c's church);
 * a search answer said; an HQ order byte set and an HQ sprite sheet registered; actors walked to places in a row;
 * a few one-line cutscenes and header slots. */
#include "scene.h"

#define S01_GS              ((u8 *)MEM32(0x0602A054))   /* the game state: +12 gold, +18 the entry, +24 battle id,
                                                           +0x101 the active force */
#define S01_SAY_ID          MEM32(0x06023B04)       /* the message X022 19 says (the fade block's +20) */
#define S01_HDR_PTR         MEM32(0x00290000)       /* -> the map header (MPD) */
#define S01_SND_ON          MEM8(0x06023A1E)        /* the debug byte: the debug beeps on (a library: not stripped, the byte stays 0 with OPT_STRIP_DEBUG) */
#define s01_vdp1_slot_alloc CALLF(FN1ST(0x06013A80), u32, (s32, s32, s32, s32, u32, s32))   /* (i, w, h, shift, src, kind) */
#define s01_vdp1_slot_free  CALLF(FN1ST(0x06013C38), s32, (void))      /* the first free texture slot */
#define s01_tex_addr        CALLF(FN1ST(0x06013BEC), u32, (s32))       /* texture slot i's VRAM address */
#define s01_dsp_job_new     CALLF(FN1ST(0x06015174), s32, (u32, u32, u32, u32))   /* (program, params, callback, period) */
#define s01_dsp_job_chain   CALLF(FN1ST(0x060152A0), s32, (u32, u32, u32))        /* a job chained after the last one */
#define s01_light_vector    CALLF(0x06043E44, void, (s32, s32, s32))       /* X006 export 27 */
#define s01_map_hooks       CALLF(0x06043D24, void, (u32))      /* X006: the map's draw hooks */
#define s01_DEC0            CALLF(FN1ST(0x0600DEC0), void, (u32))
#define s01_CD5C            CALLF(FN1ST(0x0600CD5C), void, (s32))
#define s01_09D0C           CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define s01_E590            CALLF(FN1ST(0x0600E590), void, (s32))
#define s01_sys_byte        CALLF(FN1ST(0x0600E59C), void, (s32, s32))
#define s01_texts_free      CALLF(0x06054590, s32, (void))      /* X008 12 */
#define s01_church_list     CALLF(0x0028C00C, s32, (s32))       /* X024 1 */
#define s01_church_member   CALLF(0x0028C018, s32, (s32, s32, s32))   /* X024 2: a member picked, -1 none */
#define s01_church_close    CALLF(0x0028C024, s32, (s32))       /* X024 3 */
#define s01_church_msgs     CALLF(0x0028C048, s32, (s32, s32))  /* X024 6 */
#define S01_CHURCH_MSG(id)  x003_msg_window(id, 87, 20, 0x81)
#define S01_SR_GET(v)       __asm__ volatile("stc sr,%0" : "=r"(v))
#define S01_SR_SET(v)       __asm__ volatile("ldc %0,sr" : : "r"(v) : "memory")

/* the map's header kept, and the scenery table X006 reads picked (the copy at 0x060A0000 when the header has bit 1
 * and not bit 7, else the MPD's in place) with its count */
#define S01_SCENERY_PICK(hdr, main, count) do { u8 *h_ = *(u8 **)S01_HDR_PTR; s8 b_; \
        hdr = h_; b_ = *h_; \
        if ((b_ & 2) && !(b_ & 0x80)) { main = (u8 *)0x060A000C; count = MEMS16(0x060A0008); } \
        else { main = (u8 *)0x0029210C; count = MEMS16(0x00292108); } } while (0)

/* one colour of a water table (RGB555 with bit 15): table 0 ramps from (k / 10, ...) up, table 1 from k = 64 on */
#define S01_RAMP1(k, out) do { s32 v_ = (k) - 64, b_; if (v_ < 0) v_ = 0; \
        b_ = v_ * 3 / 4; if (b_ > 31) b_ = 31; \
        out = 0x8000 | (b_ & 31) << 10 | (v_ / 3 & 31) << 5 | (v_ / 2 & 31); } while (0)

/* X1AHIRU (and X1BTL317) */
LIBSYM(X1AHIRU, 0x06060EB8) extern SceneList sc_ahiru_lists[];        /* the scene's object lists */
LIBSYM(X1AHIRU, 0x06060ECC) extern SceneList sc_ahiru_lists4[];       /* with force 4 */
LIBSYM(X1AHIRU, 0x06060EE0) extern s32 sc_ahiru_sweep_z;              /* the light's sweep (16.16) */
LIBSYM(X1AHIRU, 0x06060EE4) extern s32 sc_ahiru_sweep_x;
LIBSYM(X1AHIRU, 0x06060EE8) extern const u32 sc_ahiru_hooks[];        /* X006's draw hooks */
LIBSYM(X1AHIRU, 0x06062050) extern s16 sc_scenery_main_count;
LIBSYM(X1AHIRU, 0x06062054) extern u8 *sc_scenery_main;               /* the scenery records where X006 reads them */
LIBSYM(X1AHIRU, 0x06062058) extern u8 *sc_map_header;                 /* the map's header (MPD), *(*0x00290000) */
LIBSYM(X1AHIRU, 0x0605E210) extern void sc_light_put(void);
LIBSYM(X1AHIRU, 0x0605E33C) extern void sc_palette_shift(s32 dr, s32 dg, s32 db);
LIBSYM(X1AHIRU, 0x0605ECC4) extern void sc_mobjs_init(void);
LIBSYM(X1AHIRU, 0x0605ED44) extern void sc_lists_start(SceneList *lists);
/* X1AHIRU2 (and X1BEER) */
LIBSYM(X1AHIRU2, 0x0605E070) extern void sc_ahiru2_own_start(void);   /* each file its own */
LIBSYM(X1AHIRU2, 0x0605ED58) extern void sc_lists_frame(void);
LIBSYM(X1AHIRU2, 0x0605F8FC) extern void sc_light_edit(void);
LIBSYM(X1AHIRU2, 0x0605E198) extern void sc_ahiru2_task3(void);   /* each file its own: X1AHIRU2 sc_light_put */
/* X1ASBRK3 (and X1S3C4OP) */
LIBSYM(X1ASBRK3, 0x06062384) extern void sc_ripple_job(u8 *p, s32 call);
LIBSYM(X1ASBRK3, 0x06063D88) extern u32 sc_brk3_ripple_job[10];       /* DSP parameters: the ripple grid */
LIBSYM(X1ASBRK3, 0x06063DB0) extern u32 sc_brk3_wave_job[13];         /* the second job's; +48 texture slot A */
LIBSYM(X1ASBRK3, 0x06063E74) extern u16 sc_brk3_colours[256];         /* two ramps of 128 */
LIBSYM(X1ASBRK3, 0x06064174) extern u32 sc_brk3_slot_b;               /* texture slot B */
LIBSYM(X1ASBRK3, 0x060661B4) extern u32 sc_brk3_tex_job[6];           /* the texture job's */
/* X1ATBTL2 (and X1BTLA5) */
LIBSYM(X1ATBTL2, 0x0605E1D0) extern void sc_atbtl2_cut4(void);        /* each file its own */
/* X1BARRIE (and X1BTL308) */
LIBSYM(X1BARRIE, 0x0605E208) extern void sc_ripple_job(u8 *p, s32 call);
LIBSYM(X1BARRIE, 0x0605F798) extern void sc_palette_shift(s32 dr, s32 dg, s32 db);
LIBSYM(X1BARRIE, 0x06060120) extern void sc_mobjs_init(void);
LIBSYM(X1BARRIE, 0x060601A0) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1BARRIE, 0x060607E4) extern void sc_scenery_tags(s32 v);
LIBSYM(X1BARRIE, 0x06062DD8) extern u32 sc_barrie_ripple_job[10];     /* DSP parameters: the ripple grid */
LIBSYM(X1BARRIE, 0x06062E00) extern u32 sc_barrie_wave_job[12];       /* the second job's, then: */
LIBSYM(X1BARRIE, 0x06062E30) extern u32 sc_barrie_slot_a;             /* texture slot A */
LIBSYM(X1BARRIE, 0x06063588) extern SceneList sc_barrie_lists[];      /* the scene's object lists */
LIBSYM(X1BARRIE, 0x06064618) extern u16 sc_barrie_colours[256];       /* two ramps of 128 */
LIBSYM(X1BARRIE, 0x06064918) extern u32 sc_barrie_slot_b;             /* texture slot B */
LIBSYM(X1BARRIE, 0x06065B58) extern u32 sc_barrie_tex_job[18];        /* three texture jobs of 6 words */
LIBSYM(X1BARRIE, 0x06066010) extern s16 sc_scenery_main_count;
LIBSYM(X1BARRIE, 0x06066014) extern u8 *sc_scenery_main;
LIBSYM(X1BARRIE, 0x06066018) extern u8 *sc_map_header;
/* X1BEER (and X1BUBBLE) */
LIBSYM(X1BEER, 0x0605F280) extern void sc_beer_cut_body(void);        /* each file its own */
/* X1BEERCH (and X1DLMA_C) */
LIBSYM(X1BEERCH, 0x0605E1A4) extern void sc_beerch_cut2(void);        /* each file its own */
LIBSYM(X1BEERCH, 0x0605E278) extern void sc_gold_add(s32 n);
LIBSYM(X1BEERCH, 0x0605E350) extern void sc_gold_win_move(s32 up);
LIBSYM(X1BEERCH, 0x0605F234) extern s32 sc_church(s32 a, s32 base);
LIBSYM(X1BEERCH, 0x060622C8) extern u8 *sc_gold_win;                  /* the gold window (0: closed) */
LIBSYM(X1BEERCH, 0x06063284) extern s32 sc_msg_curse;                 /* the church's curse messages */
/* X1BEERIN (and X1GLRM01) */
LIBSYM(X1BEERIN, 0x06060150) extern s32 sc_search_nothing(s32 n, s32 msg);

/* each frame: the light moved along x and z (wrapping at 0x7530 to 0), at the map's height (header +78) */
LIB(X1AHIRU, 0x0605E070) void sc_light_sweep(void)
{
    s32 z, x;

    s01_light_vector(sc_ahiru_sweep_x, MEMS16(sc_map_header + 78) << 16, sc_ahiru_sweep_z);
    z = sc_ahiru_sweep_z += 0x2666;
    x = sc_ahiru_sweep_x += 0x6666;
    if (z > 0x75300000)
        sc_ahiru_sweep_z = 0;
    if (x > 0x75300000)
        sc_ahiru_sweep_x = 0;
}

/* the scene's set-up: scenery and object lists; with force 4 another list, the header's bit 2 cleared, SGL set for
 * the dark (1ST), the palette darkened (-5, -3, -1) and the light put each frame; else X006's hooks and the
 * palette shifted (-2, -1, -4) */
LIB(X1AHIRU, 0x0605E0D0) void sc_start_setup(void)
{
    S01_SCENERY_PICK(sc_map_header, sc_scenery_main, sc_scenery_main_count);
    sc_mobjs_init();
    if (MEM8(S01_GS + 0x101) == 4) {
        sc_lists_start(sc_ahiru_lists4);
        *sc_map_header &= ~4;
        s01_DEC0(16);
        s01_CD5C(0);
        s01_09D0C(5, 3);
        s01_E590(82);
        s01_sys_byte(5, 24);
        sc_palette_shift(-5, -3, -1);
        s1st_task_add(sc_light_put, 0x100);
        return;
    }
    sc_lists_start(sc_ahiru_lists);
    s01_map_hooks((u32)sc_ahiru_hooks);
    sc_palette_shift(-2, -1, -4);
}

/* header slot 0: the scene's own start, then the object lists, the light editor and a third task each frame (the
 * light put in X1AHIRU2, the rooms shown by the leader's place in X1BEER) */
LIB(X1AHIRU2, 0x0605E150) s32 sc_ahiru2_start(void)
{
    sc_ahiru2_own_start();
    s1st_task_add(sc_lists_frame, 0x100);
    s1st_task_add(sc_light_edit, 0x100);
    s1st_task_add(sc_ahiru2_task3, 0x100);
    return 0;
}

/* the water's two colour ramps of 128: blue k/6 + 3 (halved), green k/10 + (k & 1) + 1, red k/10; then from k = 64
 * blue 3/4, green 1/3, red 1/2 of k - 64 (each at most 31) */
LIB(X1ASBRK3, 0x060621F0) void sc_brk3_colours_init(void)
{
    s32 i, k, b, g;
    u16 c;

    for (i = 0; i < 2; i++)
        for (k = 0; k < 128; k++) {
            if (i == 0) {
                b = k / 6 + 3;
                if (b > 31)
                    b = 31;
                g = k / 10 + (k & 1) + 1;
                if (g > 31)
                    g = 31;
                c = 0x8000 | (b / 2 & 31) << 10 | (g & 31) << 5 | (k / 10 & 31);
            } else
                S01_RAMP1(k, c);
            sc_brk3_colours[i * 128 + k] = c;
        }
}

/* interrupts masked, then unmasked again */
LIB(X1ASBRK3, 0x060624B4) void sc_int_pulse(void)
{
    u32 sr;

    S01_SR_GET(sr);
    S01_SR_SET(sr | 0xF0);
    S01_SR_GET(sr);
    S01_SR_SET(sr & 0xFFFFFF0F);
}

/* the water's DSP jobs: two 64 x 64 texture slots, the ripple grid (program 0x11, sc_ripple_job), the second job
 * (0x22), the colour ramps and the texture job (0x33: slot A twice, slot 0x41's address, 0x1000, 1, 0) */
LIB(X1ASBRK3, 0x060624C8) void sc_start_own_setup(void)
{
    sc_brk3_wave_job[12] = s01_vdp1_slot_alloc(s01_vdp1_slot_free(), 64, 64, 1, 0, 16);
    sc_brk3_slot_b = s01_vdp1_slot_alloc(s01_vdp1_slot_free(), 64, 64, 1, 0, 16);
    s01_dsp_job_new(0x11, (u32)sc_brk3_ripple_job, (u32)sc_ripple_job, 1);
    s01_dsp_job_chain(0x22, (u32)sc_brk3_wave_job, 0);
    sc_brk3_tex_job[0] = sc_brk3_wave_job[12];
    sc_brk3_tex_job[1] = sc_brk3_wave_job[12];
    sc_brk3_tex_job[2] = s01_tex_addr(0x41);
    sc_brk3_tex_job[3] = 0x1000;
    sc_brk3_tex_job[4] = 1;
    sc_brk3_tex_job[5] = 0;
    sc_brk3_colours_init();
    s01_dsp_job_chain(0x33, (u32)sc_brk3_tex_job, 0);
}

/* the search's message said (X022 19), then flag 0x141 cleared */
LIB(X1ASCASL, 0x06060088) s32 sc_search_say(s32 msg)
{
    S01_SAY_ID = msg;
    x022_say(-1, 0x80);
    return x002_flag_clear(0x141);
}

/* a cutscene with nothing in it */
LIB(X1ASPI_H, 0x0605E2D4) s32 sc_cut_empty(void)
{
    x002_cutscene_begin();
    return x002_cutscene_end();
}

/* flag byte k of the HQ order set to v (force 2: 0x180 + 8k, 3: 0xE80 + 8k); other forces nothing (force back) */
LIB(X1ASPI_H, 0x0605E3C8) s32 sc_hq_order_set(s32 k, s32 force, s32 v)
{
    if (force == 2)
        return x002_flagbyte_set(k * 8 + 0x180, v);
    if (force == 3)
        return x002_flagbyte_set(k * 8 + 0xE80, v);
    return force;
}

/* a sprite sheet registered (X005 9), with sound 0x200 when sounds are on */
LIB(X1ASPI_H, 0x0605E3FC) void sc_hq_sheet_add(u32 at)
{
    x005_sprite_register_sheet(at);
    if (S01_SND_ON)
        s1st_sound_cmd(0x200);
}

/* an object callback: its facing (+8) turned toward 0x8000 by at most 0x1000 a frame; 0 */
LIB(X1ASPI_H, 0x0605EAE0) s32 sc_cb_face_back(u8 *o)
{
    s16 *p = (s16 *)(o + 8);
    s32 d = (s16)(0x8000 - *p);

    if (d) {
        if (d > 0x1000)
            d = 0x1000;
        if (d < -0x1000)
            d = -0x1000;
        *p += d;
    }
    return 0;
}

/* header slot 5: the scene's cutscene on entry 4 */
LIB(X1ATBTL2, 0x0605E06C) s32 sc_atbtl2_slot5(void)
{
    if (MEMS16(S01_GS + 18) == 4)
        sc_atbtl2_cut4();
    return 0;
}

/* GCC's induction variables would make it 4 bytes too big for its slot */
__attribute__((optimize("no-ivopts"))) void sc_actors_walk_out(const s32 *pts, const s32 *ids, s32 dir, s32 n);
/* n actors (ids) put where actor 7 stands and walked to their places (pts: x, z pairs in cells), then each waited
 * for, standing (anim 1) and turned to dir */
LIB(X1ATBTL2, 0x0605E090) void sc_actors_walk_out(const s32 *pts, const s32 *ids, s32 dir, s32 n)
{
    const s32 *id, *end = ids + n;
    u8 *a;

    dir = (s16)dir;
    for (id = ids; id < end; id++, pts += 2) {
        x022_actor_set_speed(*id, 0x60000, 0x30000);
        a = (u8 *)x022_actor_get(7);
        if (a)
            x022_actor_set_pos(*id, MEM32(a + 12), MEM32(a + 20));
        a = (u8 *)x022_actor_get(*id);
        MEM8(a + 0x62) &= ~1;
        x022_actor_walk_to(*id, pts[0] << 16, pts[1] << 16);
    }
    for (id = ids; id < end; id++) {
        x022_actor_wait_move(*id);
        a = (u8 *)x022_actor_get(*id);
        MEM8(a + 0x62) |= 1;
        x022_actor_set_anim(*id, 1);
        x022_wait(1);
        x022_actor_turn_to(*id, dir);
    }
}

/* the water's two colour ramps of 128: v = k/6, blue v + 3 (halved), green v + (k & 1) + 1, red v/2; then from k =
 * 64 blue 3/4, green 1/3, red 1/2 of k - 64 (each at most 31) */
LIB(X1BARRIE, 0x0605E078) void sc_barrie_colours_init(void)
{
    s32 i, k, v, b, g;
    u16 c;

    for (i = 0; i < 2; i++)
        for (k = 0; k < 128; k++) {
            if (i == 0) {
                v = k / 6;
                b = v + 3;
                if (b > 31)
                    b = 31;
                g = v + (k & 1) + 1;
                if (g > 31)
                    g = 31;
                c = 0x8000 | (b / 2 & 31) << 10 | (g & 31) << 5 | (v / 2 & 31);
            } else
                S01_RAMP1(k, c);
            sc_barrie_colours[i * 128 + k] = c;
        }
}

/* the texture job's callback (interrupts masked): its 48 x 48 window k = call % 48 rows into slot B, the rest
 * from slot A's far end; slot 11's address, 0x900 */
LIB(X1BARRIE, 0x0605E338) void sc_barrie_tex_job_cb(u8 *p, s32 call)
{
    u32 sr, a, b;
    s32 k;

    S01_SR_GET(sr);
    S01_SR_SET(sr | 0xF0);
    k = call % 48;
    a = sc_barrie_slot_a;
    b = sc_barrie_slot_b;
    sc_barrie_tex_job[0] = a;
    sc_barrie_tex_job[1] = k * 96 + b;
    sc_barrie_tex_job[2] = k * 96 + b;
    sc_barrie_tex_job[4] = 0;
    sc_barrie_tex_job[7] = b;
    sc_barrie_tex_job[8] = b;
    sc_barrie_tex_job[10] = 0;
    sc_barrie_tex_job[11] = 0;
    sc_barrie_tex_job[12] = b;
    sc_barrie_tex_job[13] = b;
    sc_barrie_tex_job[3] = (48 - k) * 48;
    sc_barrie_tex_job[6] = a + (47 - k) * 96;
    sc_barrie_tex_job[9] = k * 48;
    sc_barrie_tex_job[14] = s01_tex_addr(11);
    sc_barrie_tex_job[15] = 0x900;
    sc_barrie_tex_job[16] = 0;
    sc_barrie_tex_job[17] = 0;
    S01_SR_GET(sr);
    S01_SR_SET(sr & 0xFFFFFF0F);
}

/* the water's DSP jobs: two 48 x 48 texture slots, the ripple grid (program 0x11), the second job (0x22), the
 * colour ramps, then three texture jobs (0x33), the first with sc_barrie_tex_job_cb */
LIB(X1BARRIE, 0x0605E3F0) void sc_start_own2_after(void)
{
    u32 k, *job;

    sc_barrie_slot_a = s01_vdp1_slot_alloc(s01_vdp1_slot_free(), 48, 48, 1, 0, 16);
    sc_barrie_slot_b = s01_vdp1_slot_alloc(s01_vdp1_slot_free(), 48, 48, 1, 0, 16);
    s01_dsp_job_new(0x11, (u32)sc_barrie_ripple_job, (u32)sc_ripple_job, 1);
    s01_dsp_job_chain(0x22, (u32)sc_barrie_wave_job, 0);
    sc_barrie_colours_init();
    for (k = 0, job = sc_barrie_tex_job; k < 3; k++, job += 6)
        s01_dsp_job_chain(0x33, (u32)job, k == 0 ? (u32)sc_barrie_tex_job_cb : 0);
}

/* the scene's set-up: scenery, object lists, scenery tags; outside battles 1ST 0x0600DEC0(1); palette (5, 5, 3) */
LIB(X1BARRIE, 0x0605F620) void sc_start_own2_setup(void)
{
    S01_SCENERY_PICK(sc_map_header, sc_scenery_main, sc_scenery_main_count);
    sc_mobjs_init();
    sc_lists_start(sc_barrie_lists);
    sc_scenery_tags((s8)MEMS16(MEM32(sc_map_header + 12) + 12));
    if (MEMS16(S01_GS + 24) == 0)
        s01_DEC0(1);
    sc_palette_shift(5, 5, 3);
}

/* the scene's own cutscene between cutscene begin and end */
LIB(X1BEER, 0x0605F258) s32 sc_beer_cut(void)
{
    x002_cutscene_begin();
    sc_beer_cut_body();
    return x002_cutscene_end();
}

/* the church (priest 0x3D, messages from 0x978) in a cutscene */
LIB(X1BEERCH, 0x0605E074) s32 sc_beerch_church(void)
{
    x002_cutscene_begin();
    sc_church(0x3D, 0x978);
    return x002_cutscene_end();
}

/* header slot 5: with flag 0xC1F on entry 2, the flag cleared and the scene's cutscene */
LIB(X1BEERCH, 0x0605E160) s32 sc_beerch_slot5(void)
{
    if (x002_flag_test(0xC1F) && MEMS16(S01_GS + 18) == 2) {
        x002_flag_clear(0xC1F);
        sc_beerch_cut2();
    }
    return 0;
}

/* the gold window (re)opened at (x, y) in win: message msg ("Gold"), msg + 1, the gold in 6 digits (also X1ASPI_C's,
 * with its own messages) */
#define S01_GOLD_WIN_OPEN(x, y, msg, win) do { \
        if (win) { x003_window_close_se(win); win = 0; } \
        win = (u8 *)x003_window_open_se(x, y, 84, 28, 0); \
        x003_print_msg(msg, win, 0, -1); \
        x003_print_msg((msg) + 1, win, 72, 15); \
        x003_print_number(MEM32(S01_GS + 12), 6, win, 8, 15); } while (0)

/* the gold window (messages 0x972, 0x973) */
LIB(X1BEERCH, 0x0605E2A4) void sc_gold_win_open(s32 x, s32 y)
{
    S01_GOLD_WIN_OPEN(x, y, 0x972, sc_gold_win);
}

/* member id's cursed equipment (its two equipped items with item data bit 0 of +3) taken off and paid for (a
 * quarter of the price each); when it can't carry one, another member (with +54 clear) takes it, or with nobody
 * free it goes to the depot; X024's member list with list messages msgs. 0, or -1 when the choice was cancelled.
 * (X1ASPI_C's own twin uses it too.) */
#define S01_CURSE_LIFT(id, msgs) do { \
    s16 list_[62]; s32 price_, none_ = 0, n_, k_, slot_, item_, idx_, got_ = 0, who_; \
    s01_church_list(1); \
    s01_church_msgs(msgs, msgs); \
    n_ = x002_force_list(0, list_); \
    for (k_ = 0; k_ < n_; k_++) \
        if (MEMS16(x002_get_unit_record(list_[k_]) + 54) == 0) { none_ = 1; break; } \
    sc_gold_win_move(1); \
    for (slot_ = 0; slot_ < 2; slot_++) { \
        item_ = MEMS16(x002_get_unit_record(id) + slot_ * 2 + 44); \
        idx_ = item_ & 0x1FF; \
        price_ = MEM16(x002_item_data(idx_)) >> 2; \
        if (!(MEM8(x002_item_data(idx_) + 3) & 1)) continue; \
        got_ = x002_give_item(id, item_); \
        if (got_ == -1) { \
            if (!none_) { \
                S01_CHURCH_MSG(sc_msg_curse + 4); \
                x003_msg_arg_set(idx_, 2); \
                S01_CHURCH_MSG(sc_msg_curse + 7); \
                MEM16(x002_get_unit_record(id) + slot_ * 2 + 44) = 0; \
                x002_depot_add(item_); \
                sc_gold_add(-price_); \
                break; \
            } \
            S01_CHURCH_MSG(sc_msg_curse + 4); \
            x003_msg_arg_set(idx_, 2); \
            S01_CHURCH_MSG(sc_msg_curse + 5); \
            for (;;) { \
                k_ = s01_church_member(1, 0, item_ & 0x1FF); \
                x003_windows_close_all(); \
                if (k_ == -1) { \
                    s01_church_close(1); \
                    S01_CHURCH_MSG(sc_msg_curse + 6); \
                    x003_windows_close_all(); \
                    return got_; \
                } \
                who_ = list_[k_]; \
                if (MEMS16(x002_get_unit_record(who_) + 54) == 0) break; \
                s01_texts_free(); \
                s1st_sound_cmd(0x202); \
            } \
            s01_church_close(1); \
            x002_give_item(who_, item_); \
        } \
        MEM16(x002_get_unit_record(id) + slot_ * 2 + 44) = 0; \
        sc_gold_add(-price_); \
    } \
    MEM8(x002_get_unit_record(id) + 0xA6) = 0; \
    x002_unit_recalc(id); \
    s1st_sound_cmd(0x101); \
    sc_gold_win_open(0xF0, 0x98); \
    x003_msg_arg_set(id, 1); \
    s1st_jingle_wait(); \
    S01_CHURCH_MSG(sc_msg_curse + 3); \
    return 0; } while (0)

/* a curse lifted (list messages 0x96F) */
LIB(X1BEERCH, 0x0605E778) s32 sc_curse_lift_96f(s32 id)
{
    S01_CURSE_LIFT(id, 0x96F);
}

/* searched: nothing (spot 5, a random message) */
LIB(X1BEERIN, 0x0605E1A8) s32 sc_search_nothing_5(void)
{
    return sc_search_nothing(5, -1);
}
