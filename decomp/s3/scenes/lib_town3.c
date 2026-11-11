/* The scene library: field and town services (S3 scene files, X1*.BIN at 0x0605E000; tools/decomp/scenes.py).
 *
 * Scene starts (header slot 0) that set the map, its scenery and the object lists up and add the per-frame tasks;
 * the "search" answers of the NPC and object tables (a flag 0x2C0 + n, a message or found gold, flag 0x141 cleared
 * at the end); the chapter title card (a 288 x 96 stile and an "End" mark from file 0x1B7, held until a button);
 * a glowing 8 x 8 texture whose four colours cycle; a DSP job's ripple grid; the map's tile, height and terrain
 * edits (the attribute map 0x060B6000: low nibble terrain, high byte height; the corner heights 0x060B2000; the
 * block grid's heights at +0xB600); object places saved and restored; a debug camera on flag 0x100 (pad, prints).
 *
 * Held back (LIB_HELD, inside #if 0): X1ASCASL 0x0605FD30 (sc_find_gold) and 0x0605FE68, X1BORO 0x060619E0 and
 * 0x06061C60, whose starts scenes.py's finder misses: the word before each is the low half of a literal that reads
 * as a branch (0x0602A0A8 -> "bra", 0x0000B600 -> "bsr"), so _in_delay_slot() drops the start and the function is
 * found 2 bytes late, at its second push (the batch's clusters 0x0605FD32, 0x0605FE6A, 0x060619E2, 0x06061C62),
 * where a C function would return one stack word short. With _in_delay_slot() ignoring words inside a literal pool,
 * LIB_HELD becomes LIB and the #if 0 lines go (all four were tested with that change). Two more late clusters are
 * other functions' copies: X1ASCASL 0x060600B6 is lib_field2.c's sc_model_draw, X1BEERIN 0x0605EC36 is
 * sc_view_rect_task below. Not here at all: X1BARRIE 0x06060CA4, which every file holds twice with other data (one
 * LIB block gives both copies the same symbols). */
#include "scene.h"

#define s1st_rot_x          CALLF(0x06009A64, void, (s32))         /* the matrix turned about x */
#define s1st_rot_y          CALLF(0x06009ADC, void, (s32))         /* the matrix turned about y */
#define s1st_rot_z          CALLF(FN1ST(0x06009B54), void, (s32))         /* the matrix turned about z */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file loaded now (id, address,
                                                                       byte offset, bytes) */
#define s1st_tex_free       CALLF(FN1ST(0x060139F8), s32, (s32))          /* a VDP1 texture slot freed */
#define s1st_E590           CALLF(FN1ST(0x0600E590), void, (s32))
#define x006_map_set_visible_rect   CALLF(0x06043E08, s32, (s32, s32, s32, s32, s32))   /* X006 22 (on, x0, z0,
                                                                       x1, z1): objects culled outside */
#define x006_map_reload_backdrop    CALLF(0x06043E68, s32, (void))   /* X006 30 */
#define GAME_STATE          MEM32(0x0602A054)       /* X002 data slot 7 (0x06030C50) */
#define MSG_ID              MEM32(0x06023B04)       /* the message X022 19 says */
#define FADE_LAYERS         MEM32(0x06023AF0)
#define FADE_FRAMES         MEM32(0x06023AF4)
#define PAD_HELD            MEM16(0x060214AC)
#define PAD_REPEAT          MEM16(0x060214BA)
#define ATTR_MAP            0x060B6000              /* u16 per cell, 64 x 64, row 63 - y */
#define CORNER_MAP          0x060B2000              /* 4 bytes per cell */
#define GBR16(off)          (*(volatile u16 *)((u8 *)__builtin_thread_pointer() + (off)))   /* 1ST's system area */

/* X1ASBRK3 */
LIBSYM(X1ASBRK3, 0x06062E1C) extern SceneList sc_scene_lists[];   /* the scene's object lists */
LIBSYM(X1ASBRK3, 0x060662E0) extern s16 sc_scenery_main_count;
LIBSYM(X1ASBRK3, 0x060662E4) extern u8 *sc_scenery_main;        /* the scenery records where X006 reads them */
LIBSYM(X1ASBRK3, 0x060662E8) extern u8 *sc_map_header;         /* the map's header (MPD), *(*0x00290000) */
LIBSYM(X1ASBRK3, 0x06060138) extern void sc_mobjs_init(void);
LIBSYM(X1ASBRK3, 0x060601B8) extern void sc_lists_start(SceneList *lists);
LIBSYM(X1ASBRK3, 0x06060244) extern void sc_lists_frame(void);
LIBSYM(X1ASBRK3, 0x060607FC) extern void sc_scenery_tags(s32 v);
LIBSYM(X1ASBRK3, 0x06060D9C) extern void sc_light_fetch(void);
LIBSYM(X1ASBRK3, 0x06060DE8) extern void sc_light_edit(void);
LIBSYM(X1ASBRK3, 0x060624C8) extern void sc_start_own_setup(void);  /* the scene's own set-up */
/* X1ASCASL */
LIBSYM(X1ASCASL, 0x0605E7DC) extern void sc_field_setup_at(void);   /* sc_field_setup or the file's variant */
LIBSYM(X1ASCASL, 0x0605F2C8) extern void sc_lists_frame(void);
LIBSYM(X1ASCASL, 0x060602A8) extern void sc_light_edit(void);
LIBSYM(X1ASCASL, 0x0605F9BC) extern void sc_texanim_start(s32 *anim);
LIBSYM(X1ASCASL, 0x0605FA38) extern void sc_texanim_step(void);
LIBSYM(X1ASCASL, 0x0605FD30) extern s32 sc_find_gold(s32 gold, s32 flag, s32 msg);
LIBSYM(X1ASCASL, 0x06061E7C) extern s32 *sc_texanim;            /* the running texture animation (0 none) */
LIBSYM(X1ASCASL, 0x06062AF4) extern s32 sc_search_gold_args[3];   /* sc_search_anim_gold's (held) */
LIBSYM(X1ASCASL, 0x06062B08) extern s32 sc_search_anim_args[3];
LIBSYM(X1ASCASL, 0x06062B1C) extern s32 sc_say_random_msgs[3];
/* X1A_RM01 */
LIBSYM(X1A_RM01, 0x0605E4C8) extern void sc_slot5_own(void);
LIBSYM(X1A_RM01, 0x0605E544) extern void sc_room_setup(void);
LIBSYM(X1A_RM01, 0x0605E5D4) extern void sc_room_own(void);
LIBSYM(X1A_RM01, 0x0605F1D8) extern void sc_lists_frame(void);
LIBSYM(X1A_RM01, 0x0605F298) extern void sc_view_set(s32 on, s32 a, s32 b, s32 c, s32 d);
LIBSYM(X1A_RM01, 0x060601B8) extern void sc_light_edit(void);
LIBSYM(X1A_RM01, 0x0606280C) extern s16 sc_view_rect[4];        /* x0, x1, z0, z1 */
/* X1BARRIE */
LIBSYM(X1BARRIE, 0x0605E3F0) extern void sc_start_own2_after(void);
LIBSYM(X1BARRIE, 0x0605F620) extern void sc_start_own2_setup(void);
LIBSYM(X1BARRIE, 0x0606022C) extern void sc_lists_frame(void);
LIBSYM(X1BARRIE, 0x06060CA4) extern void sc_card_stile_draw(void);   /* tasks: the commands below drawn */
LIBSYM(X1BARRIE, 0x06060CCC) extern void sc_card_end_draw(void);
LIBSYM(X1BARRIE, 0x06060CF4) extern const char sc_str_end_tex[];     /* "End Tex Not Allocated" */
LIBSYM(X1BARRIE, 0x06060D0C) extern const char sc_str_stile_tex[];   /* "STtile Tex Not Allocated" */
LIBSYM(X1BARRIE, 0x06064384) extern u16 sc_glow_srca;           /* the glowing texture's VDP1 address / 8 */
LIBSYM(X1BARRIE, 0x0606439C) extern u32 sc_glow_ramp[16];        /* grey levels 0-31 */
LIBSYM(X1BARRIE, 0x06065CEC) extern u16 sc_card_stile_cmd[16];   /* VDP1 commands */
LIBSYM(X1BARRIE, 0x06065D0C) extern u16 sc_card_end_cmd[16];
LIBSYM(X1BARRIE, 0x060673F8) extern u32 sc_glow_tex;            /* its VDP1 address */
LIBSYM(X1BARRIE, 0x060673FC) extern s16 sc_glow_count;
LIBSYM(X1BARRIE, 0x06067400) extern s16 sc_glow_cols[4];         /* RGB555 */
/* X1BEERIN */
LIBSYM(X1BEERIN, 0x0605E7EC) extern void sc_slot5_place(void);
LIBSYM(X1BEERIN, 0x0605EC8C) extern void sc_enter_at(s32 entry);   /* sc_enter (so declared, its caller fits) */
LIBSYM(X1BEERIN, 0x06060560) extern s32 sc_say_msg(s32 msg);
/* X1BUBBLE */
LIBSYM(X1BUBBLE, 0x0605F32C) extern void sc_enter_setup(s32 entry);
LIBSYM(X1BUBBLE, 0x0605F69C) extern void sc_view_rect_task_at(void);  /* sc_view_rect_task (its start found late) */
/* X1BORO */
LIBSYM(X1BORO, 0x060612E0) extern u32 sc_obj_get(s32 id);        /* the X005 object of a scene id */
LIBSYM(X1BORO, 0x06062218) extern const char sc_str_pos_y_neg[];  /* "POS Y (-)" */
LIBSYM(X1BORO, 0x06062224) extern const char sc_str_pos_y_pos[];
LIBSYM(X1BORO, 0x06062230) extern const char sc_str_ang_x_neg[];  /* "ANGLE X (-)" */
LIBSYM(X1BORO, 0x0606223C) extern const char sc_str_ang_x_pos[];
LIBSYM(X1BORO, 0x06062248) extern const char sc_str_ang_y_neg[];
LIBSYM(X1BORO, 0x06062254) extern const char sc_str_ang_y_pos[];
LIBSYM(X1BORO, 0x06062260) extern const char sc_str_zoom[];       /* "ZOOM" */
LIBSYM(X1BORO, 0x06064B30) extern s16 sc_dbgcam_pitch;
LIBSYM(X1BORO, 0x06064B32) extern s16 sc_dbgcam_yaw;
LIBSYM(X1BORO, 0x06064B34) extern s32 sc_dbgcam_zoom;
LIBSYM(X1BORO, 0x06064B38) extern u8 sc_dbgcam_on;
LIBSYM(X1BORO, 0x06064B3C) extern s32 sc_dbgcam_height;
LIBSYM(X1BORO, 0x06065018) extern u8 *sc_map_header;
LIBSYM(X1BORO, 0x06065230) extern u8 sc_obj_saves[32 * 32];
LIBSYM(X1BORO, 0x06065630) extern u8 *sc_dbgcam_cam;            /* X022 55's camera object */
LIBSYM(X1BORO, 0x06065634) extern u8 *sc_dbgcam_actor;          /* actor 7 */

/* functions of this file called before their definition */
s32 sc_card_screen(void);
void sc_glow_task(void);
void sc_glow_copy(void);
void sc_dbgcam_switch(void);
void sc_dbgcam_task(void);
/* GCC's counted loops would make it 12 bytes too big for its slot */
__attribute__((optimize("no-branch-count-reg", "no-ivopts")))
void sc_map_fill_terrain(u32 v, s32 x0, s32 y0, s32 x1, s32 y1);

/* the map's header and the scenery table X006 reads (the copy at 0x060A0000 when the header has bit 1 and not bit 7,
 * else the MPD's in place), the model objects, the scene's object lists, the scenery textures, the light */
LIB(X1ASBRK3, 0x0605F74C) void sc_field_setup(void)
{
    u8 *h = *(u8 **)MEM32(0x00290000);
    s16 *count;
    u8 b;

    sc_map_header = h;
    b = *h;
    if ((b & 2) && !(b & 0x80)) {
        sc_scenery_main = (u8 *)0x060A000C;
        count = (s16 *)0x060A0008;
    } else {
        sc_scenery_main = (u8 *)0x0029210C;
        count = (s16 *)0x00292108;
    }
    sc_scenery_main_count = *count;
    sc_mobjs_init();
    sc_lists_start(sc_scene_lists);
    sc_scenery_tags((s8)MEMS16(MEM32(sc_map_header + 12) + 12));
    sc_light_fetch();
}

/* header slot 0: the field set up, its tasks added, then the scene's own set-up */
LIB(X1ASBRK3, 0x0605F7DC) s32 sc_start_own(void)
{
    sc_field_setup();
    s1st_task_add(sc_lists_frame, 0x100);
    s1st_task_add(sc_light_edit, 0x100);
    sc_start_own_setup();
    return 0;
}

/* a DSP job's callback (1ST 0x06015174; p: +0 and +20 the w x h grid's word pairs, +32 w, +36 h): call 0 fills
 * them (a random level near -2000 and 0; 0xFF and 80, 0xF0 and 180 on the top and bottom rows, 0 and 16 at both
 * ends), later even calls give two random cells another second word */
LIB(X1ASBRK3, 0x06062384) void sc_ripple_job(u8 *p, s32 call)
{
    s32 w = MEMS32(p + 32), h = MEMS32(p + 36), n, i, k, r, q, v;

    n = (s32)((u32)w * (u32)h);
    if (call == 0) {
        for (i = 0; i < n; i++) {
            r = (s1st_rand16() & 0x3FF) - 2000;
            MEM16(MEM32(p) + i * 4) = r;
            MEM16(MEM32(p) + i * 4 + 2) = 0;
        }
        for (i = 0; i < n; i++) {
            MEM16(MEM32(p + 20) + i * 4) = 0xFF;
            MEM16(MEM32(p + 20) + i * 4 + 2) = 80;
            if (i < w || i >= (s32)((u32)(h - 1) * (u32)w)) {
                MEM16(MEM32(p + 20) + i * 4 + 2) = 180;
                MEM16(MEM32(p + 20) + i * 4) = 0xF0;
            }
        }
        MEM16(MEM32(p + 20)) = 0;
        MEM16(MEM32(p + 20) + 2) = 16;
        MEM16(MEM32(p + 20) + (u32)n * 4 - 4) = 0;
        MEM16(MEM32(p + 20) + (u32)n * 4 - 2) = 16;
    } else if (!(call & 1)) {
        for (k = 0; k < 2; k++) {
            r = s1st_rand16();
            q = s1st___sdivsi3(r, n);
            v = s1st_rand16() & 31;
            MEM16(MEM32(p) + ((u32)r - (u32)q * (u32)n) * 4 + 2) = (s32)((v << 7) - 1984) >> 1;
        }
    }
}

/* the end of SHC's block move (entered by a branch from its 16-word loop 0x60 further, not called): -n of the next
 * 16 words (n = -16..0), the highest first */
LIB(X1ASBRK3, 0x06062580) void sc_movmem_tail(u32 *dst, const u32 *src, s32 n)
{
    s32 k;

    dst += 16;
    src += 16;
    for (k = -n - 1; k >= 0; k--)
        dst[k] = src[k];
}

/* header slot 0: the field set up and its tasks added */
LIB(X1ASCASL, 0x0605E86C) s32 sc_start(void)
{
    sc_field_setup_at();
    s1st_task_add(sc_lists_frame, 0x100);
    s1st_task_add(sc_light_edit, 0x100);
    return 0;
}

/* a search that finds nothing: flag 0x2C0 + n set for the time, message msg (-1: one of 0x923-0x92C or 0x908) */
LIB(X1BEERIN, 0x06060150) s32 sc_search_nothing(s32 n, s32 msg)
{
    s32 k;

    if (msg == -1) {
        k = s1st_rand16() % 12;
        if (k > 9)
            msg = 0x908;
        else
            msg = k + 0x923;
    }
    n += 0x2C0;
    x002_flag_set(n);
    s1st_sound_cmd(0x24E);
    x022_wait(12);
    MSG_ID = msg;
    x022_say(-1, 0x80);
    x002_flag_clear(n);
    s1st_sound_cmd(0x20E);
    return x002_flag_clear(0x141);
}

/* its tail calls each with an epilogue of its own would make it 36 bytes too big */
__attribute__((optimize("no-optimize-sibling-calls"))) s32 sc_find_gold(s32 gold, s32 flag, s32 msg);
/* gold found once: with flag set already message 0x8F4 + msg; else jingle 0x108, "<leader> found <gold> gold" (0x914),
 * the game state's gold raised (0..999,999) and the flag set (-1: none) */
LIB(X1ASCASL, 0x0605FD30) s32 sc_find_gold(s32 gold, s32 flag, s32 msg)
{
    s32 who, taken, r, g;
    u8 *gs;

    flag = (s16)flag;
    who = MEM8(GAME_STATE + 0x100);
    taken = x002_flag_test(flag);
    if (taken)
        msg = (s16)msg + 0x8F4;
    else {
        s1st_sound_cmd(0x108);
        x003_msg_arg_set(who, 1);
        x003_msg_arg_set(gold & 0xFFF, 5);
        msg = 0x914;
    }
    r = x003_msg_window(msg, 0xA0, 0x90, 1);
    if (taken)
        return r;
    gs = (u8 *)GAME_STATE;
    g = MEMS32(gs + 12) + (u16)gold;
    MEM32(gs + 12) = g;
    if (g < 0)
        MEM32(gs + 12) = 0;
    if (MEMS32(gs + 12) > 999999)
        MEM32(gs + 12) = 999999;
    if (flag == -1)
        return -1;
    return x002_flag_set(flag);
}

/* a search that finds gold once (sc_find_gold: flag gflag, else message 0x910): flag 0x2C0 + n set for the time */
LIB(X1ASCASL, 0x0605FDF8) s32 sc_search_gold(s32 n, s32 gold, s32 gflag)
{
    n += 0x2C0;
    x002_flag_set(n);
    s1st_sound_cmd(0x24E);
    x022_wait(12);
    sc_find_gold(gold, (s16)gflag, 28);
    x002_flag_clear(n);
    s1st_sound_cmd(0x20E);
    return x002_flag_clear(0x141);
}

__attribute__((optimize("no-optimize-sibling-calls")))
s32 sc_search_anim_gold(s32 unused, s32 a, s32 b, s32 c, s32 gold, s32 gflag);
/* a search that opens something (a scenery animation: args a, b, c, back with a, c, b) and finds gold once */
LIB(X1ASCASL, 0x0605FE68) s32 sc_search_anim_gold(s32 unused, s32 a, s32 b, s32 c, s32 gold, s32 gflag)
{
    sc_texanim = 0;
    s1st_task_add(sc_texanim_step, 0x100);
    sc_search_gold_args[0] = a;
    sc_search_gold_args[1] = b;
    sc_search_gold_args[2] = c;
    sc_texanim_start(sc_search_gold_args);
    s1st_sound_cmd(0x207);
    x022_wait(12);
    sc_find_gold(gold, (s16)gflag, 28);
    sc_search_gold_args[1] = c;
    sc_search_gold_args[2] = b;
    sc_texanim_start(sc_search_gold_args);
    x002_flag_clear(0x141);
    x022_wait(3);
    s1st_sound_cmd(0x216);
    return s1st_task_remove(sc_texanim_step);
}

/* a search that opens something (a scenery animation: args a, b, c, back with a, c, b) and says msg (-1: one of
 * 0x923-0x92C or 0x908) */
LIB(X1ASCASL, 0x0605FF1C) s32 sc_search_anim(s32 unused, s32 a, s32 b, s32 c, s32 msg)
{
    s32 k;

    if (msg == -1) {
        k = s1st_rand16() % 11;
        if (k > 9)
            msg = 0x908;
        else
            msg = k + 0x923;
    }
    sc_texanim = 0;
    s1st_task_add(sc_texanim_step, 0x100);
    sc_search_anim_args[0] = a;
    sc_search_anim_args[1] = b;
    sc_search_anim_args[2] = c;
    sc_texanim_start(sc_search_anim_args);
    s1st_sound_cmd(0x207);
    x022_wait(12);
    MSG_ID = msg;
    x022_say(-1, 0x80);
    sc_search_anim_args[1] = c;
    sc_search_anim_args[2] = b;
    sc_texanim_start(sc_search_anim_args);
    x002_flag_clear(0x141);
    x022_wait(3);
    s1st_sound_cmd(0x216);
    return s1st_task_remove(sc_texanim_step);
}

/* message msg said (-1: one of three, 0x8F4 + the table's) */
LIB(X1ASCASL, 0x0606001C) s32 sc_say_random(s32 msg)
{
    if (msg == -1)
        msg = sc_say_random_msgs[s1st_rand16() % 3] + 0x8F4;
    MSG_ID = msg;
    x022_say(-1, 0x80);
    return x002_flag_clear(0x141);
}

/* header slot 5: the scene's own routine */
LIB(X1A_RM01, 0x0605E4B4) s32 sc_slot5_run(void)
{
    sc_slot5_own();
    return 0;
}

/* task: objects shown only inside the room's rectangle (X006 22 and sc_view_set) */
LIB(X1A_RM01, 0x0605E710) void sc_view_rect_task(void)
{
    x006_map_set_visible_rect(1, sc_view_rect[0], sc_view_rect[2], sc_view_rect[1], sc_view_rect[3]);
    sc_view_set(1, sc_view_rect[0], sc_view_rect[2], sc_view_rect[1], sc_view_rect[3]);
}

/* header slot 0 of a room: its set-up, the field tasks, its own set-up, the rectangle task */
LIB(X1A_RM01, 0x0605E768) s32 sc_start_room(void)
{
    sc_room_setup();
    s1st_task_add(sc_lists_frame, 0x100);
    s1st_task_add(sc_light_edit, 0x100);
    sc_room_own();
    s1st_task_add(sc_view_rect_task, 0x100);
    return 0;
}

/* the VDP2 line-colour enable (1ST's system area, GBR + 0x1A8): v, bit 6 also setting bit 5 */
LIB(X1BARRIE, 0x0605E06C) u32 sc_line_colour_on(u32 v)
{
    v |= (v & 0x40) >> 1;
    GBR16(0x1A8) = v;
    return v;
}

/* object callback: turns toward a heading drawn again every 0-29 frames, 0x1000 a frame at most; 1 */
LIB(X1BARRIE, 0x0605E4A4) s32 sc_obj_wander(u8 *o)
{
    s32 d, a;

    if (!o)
        return 1;
    if (MEMS16(o + 106) <= 0) {
        MEM16(o + 104) = s1st_rand16();
        MEM16(o + 106) = s1st_rand_n(30);
    }
    MEM16(o + 106) = MEMS16(o + 106) - 1;
    MEM8(o + 98) &= 0xFE;
    d = MEMS16(o + 104);
    a = MEMS16(o + 8);
    d = (s16)(d - a);
    if (d) {
        if (d > 0x1000)
            d = 0x1000;
        if (d < -0x1000)
            d = -0x1000;
        MEM16(o + 8) = d + a;
    }
    return 1;
}

/* header slot 0: the scene's set-up, the lists' task, its own start */
LIB(X1BARRIE, 0x0605F6D0) s32 sc_start_own2(void)
{
    sc_start_own2_setup();
    s1st_task_add(sc_lists_frame, 0x100);
    sc_start_own2_after();
    return 0;
}

/* a VDP1 distorted-sprite command: w x h texture at VDP1 address tex, centred on (x, y) */
LIB(X1BARRIE, 0x06060BDC) s32 sc_vdp1_quad(u16 *c, s32 x, s32 y, s32 w, s32 h, s32 tex, s32 mode)
{
    s32 hw = w / 2, hh = h / 2;

    c[0] = 2;
    c[1] = 0;
    c[2] = mode | 0xA8;
    c[3] = 0;
    c[4] = tex / 8;
    c[5] = (u32)(w / 8) << 8 | h;
    c[6] = x - hw;
    c[7] = y - hh;
    c[8] = x + hw;
    c[9] = y - hh;
    c[10] = x + hw;
    c[11] = y + hh;
    c[12] = x - hw;
    c[13] = y + hh;
    c[14] = 0;
    c[15] = 0;
    return 0;
}

/* a chapter's title card (stile n = 1-7 of file 0x1B7, and the "End" mark when end is set): faded in, held (the
 * jingle; else until a button, at most 150 frames, chapter 7 300 more), faded out; X006 30's result */
LIB(X1BARRIE, 0x06060D28) s32 sc_title_card(s32 n, s32 end)
{
    s32 slot1, slot2, k;
    u32 stile, mark;

    slot1 = s1st_vdp1_slot_find_free();
    stile = s1st_vdp1_slot_alloc(slot1, 0x120, 96, 1, 0, 64);
    slot2 = s1st_vdp1_slot_find_free();
    mark = s1st_vdp1_slot_alloc(slot2, 48, 48, 1, 0, 64);
    FADE_FRAMES = 30;
    s1st_fade_to_black(FADE_LAYERS, FADE_FRAMES);
    if (n <= 0)
        n = 1;
    if (n > 7)
        n = 7;
    if (end) {
        if (mark)
            s1st_load_at(0x1B7, mark, 0, 0x1200);
        else
            s1st_debug_print(sc_str_end_tex, 10, 10);
    }
    s1st_wait_frames(1);
    if (stile)
        s1st_load_at(0x1B7, stile, n * 0xD800, 0xD800);
    else
        s1st_debug_print(sc_str_stile_tex, 10, 11);
    s1st_fade_wait();
    if (end) {
        sc_vdp1_quad(sc_card_end_cmd, 0, 64, 48, 48, mark, 0);
        s1st_task_add(sc_card_end_draw, 0x100);
    }
    sc_vdp1_quad(sc_card_stile_cmd, 0, -16, 0x120, 96, stile, 0);
    s1st_task_add(sc_card_stile_draw, 0x100);
    x002_flag_set(0x113);
    x002_flag_set(0x10F);
    sc_card_screen();
    s1st_wait_frames(1);
    s1st_fade_in(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    if (end) {
        s1st_sound_cmd(0);
        s1st_wait_frames(3);
        s1st_sound_cmd(0x102);
        s1st_jingle_wait();
        x002_flag_set(0x119);
    } else {
        if (n == 7)
            for (k = 0; !PAD_HELD; ) {
                s1st_wait_frames(1);
                if (++k > 299)
                    break;
            }
        for (k = 0; !PAD_HELD; ) {
            s1st_wait_frames(1);
            if (++k > 149)
                break;
        }
    }
    s1st_fade_to_black(FADE_LAYERS, FADE_FRAMES);
    s1st_fade_wait();
    s1st_task_remove(sc_card_stile_draw);
    s1st_task_remove(sc_card_end_draw);
    s1st_tex_free(slot1);
    s1st_tex_free(slot2);
    x002_flag_clear(0x113);
    x002_flag_clear(0x10F);
    return x006_map_reload_backdrop();
}

/* the screen for the title card: VDP2 shadow 0x060FFDA0 = 0x2024, line colour off, priorities */
LIB(X1BARRIE, 0x06060FA0) s32 sc_card_screen(void)
{
    MEM16(0x060FFDA0) = 0x2024;
    sc_line_colour_on(0);
    s1st_E590(66);
    return s1st_set_sys_byte(-7, 0);
}

/* the glowing texture: 8 x 8 with four colours (mode 2), its two tasks added */
LIB(X1BARRIE, 0x0606158C) s32 sc_glow_start(void)
{
    s32 i, slot;
    u32 a;

    for (i = 0; i <= 3; i++)
        sc_glow_cols[i] = 0;
    sc_glow_count = 16;
    slot = s1st_vdp1_slot_find_free();
    a = s1st_vdp1_slot_alloc(slot, 8, 8, 2, sc_glow_cols, 0);
    sc_glow_tex = a;
    sc_glow_srca = a >> 3;
    s1st_task_add(sc_glow_task, 0x100);
    return s1st_task_add(sc_glow_copy, 0x100);
}

#define GREY(v)             ((v) << 10 | (v) << 5 | 0x8000 | (v))

/* task: the four colours one step further round the 16-level grey ramp */
LIB(X1BARRIE, 0x06061624) void sc_glow_task(void)
{
    s32 c = (s16)(sc_glow_count - 1);
    u32 a, b, d;

    sc_glow_count = c;
    a = sc_glow_ramp[(c + 4) % 16];
    b = sc_glow_ramp[(c + 2) % 16];
    d = sc_glow_ramp[c % 16];
    if (c <= 0)
        sc_glow_count = 16;
    sc_glow_cols[0] = GREY(a);
    sc_glow_cols[1] = GREY(b);
    sc_glow_cols[2] = GREY(d);
    sc_glow_cols[3] = GREY(b);
}

/* task: the four colours into the texture's colour table */
LIB(X1BARRIE, 0x0606170C) void sc_glow_copy(void)
{
    volatile s16 *t = (volatile s16 *)sc_glow_tex;
    s32 i;

    for (i = 0; i <= 3; i++)
        t[i] = sc_glow_cols[i];
}

/* table answers: message 0x92D said; searches finding nothing (flags 0x2C1, 0x2C3, 0x2C4, 0x2C6) */
LIB(X1BEERIN, 0x0605E138) s32 sc_say_92d(void)
{
    return sc_say_msg(0x92D);
}

LIB(X1BEERIN, 0x0605E150) s32 sc_search_nothing_1(void)
{
    return sc_search_nothing(1, -1);
}

LIB(X1BEERIN, 0x0605E180) s32 sc_search_nothing_3(void)
{
    return sc_search_nothing(3, -1);
}

LIB(X1BEERIN, 0x0605E194) s32 sc_search_nothing_4(void)
{
    return sc_search_nothing(4, -1);
}

LIB(X1BEERIN, 0x0605E1BC) s32 sc_search_nothing_6(void)
{
    return sc_search_nothing(6, -1);
}

/* header slot 5: the scene entered again at the game state's entry, its people placed in a cutscene */
LIB(X1BEERIN, 0x0605E89C) s32 sc_slot5_reenter(void)
{
    s32 entry = (s8)MEMS16(GAME_STATE + 18);

    sc_enter_at(entry);
    x002_cutscene_begin();
    sc_slot5_place();
    x002_cutscene_end();
    return 0;
}

/* the scene's set-up for an entry, and the room rectangle's task */
LIB(X1BUBBLE, 0x0605F6F4) s32 sc_enter(s32 entry)
{
    sc_enter_setup((s8)entry);
    s1st_task_add(sc_view_rect_task_at, 0x100);
    return 0;
}

/* the matrix moved to pos, turned by ang (z, then y, then x; 0 skipped) and scaled */
LIB(X1BORO, 0x06060314) void sc_matrix_place2(const s32 *pos, const s32 *scale, const s16 *ang)
{
    s1st_slTranslate(pos[0], pos[1], pos[2]);
    if (ang[2])
        s1st_rot_z(ang[2]);
    if (ang[1])
        s1st_rot_y(ang[1]);
    if (ang[0])
        s1st_rot_x(ang[0]);
    s1st_slScale(scale[0], scale[1], scale[2]);
}

/* the cell index of (x, y) in the block grid (16 cells a 4 x 4 block, 16 blocks a row; y from the top) */
#define GRID_INDEX(x, r)    (((r) / 4 * 16 + (x) / 4) * 16 + (r) % 4 * 4 + (x) % 4)
/* the block grid: the copy at 0x060A0000 when the header's top bits are 2, else the MPD's */
#define BLOCK_GRID()        ((*sc_map_header & 0xC0) == 0x80 ? 0x060A0000 : MEM32(0x00292010))

/* the block grid's tile word at cell (x, y); 0xFF past the grid */
LIB(X1BORO, 0x06061514) s32 sc_map_tile(s32 x, s32 y)
{
    s16 *g = (s16 *)BLOCK_GRID();
    s32 i;

    x = (s16)x;
    y = (s16)y;
    i = GRID_INDEX(x, 63 - y);
    if (i > 0xFFF)
        return 0xFF;
    return g[i];
}

/* cells raised: for each {h, x, y} (h -1 ends; 4096 at most) the height h / 2 into the attribute map's high byte,
 * the cell's four corners and the block grid's 5 x 5 heights (when the header has bit 1) */
LIB(X1BORO, 0x0606185C) void sc_map_set_heights(u8 *p)
{
    s32 k, j, r, x, s, i;
    u8 h, *q;

    if (!(*sc_map_header & 2))
        return;
    for (k = 0; ; ) {
        if (MEMS16(p) == -1)
            return;
        q = (u8 *)ATTR_MAP + ((63 - MEMS16(p + 4)) * 64 + MEMS16(p + 2)) * 2;
        MEM16(q) = (u32)(MEMS16(p) / 2) << 8 | (MEM16(q) & 0xFF);
        h = MEMS16(p) / 2;
        q = (u8 *)CORNER_MAP + ((63 - MEMS16(p + 4)) * 64 + MEMS16(p + 2)) * 4;
        for (j = 0; j <= 3; j++)
            q[j] = h;
        q = (u8 *)BLOCK_GRID() + 0xB600;
        r = 63 - MEMS16(p + 4);
        x = MEMS16(p + 2);
        s = r % 4 * 4 + x % 4;
        i = (r / 4 * 16 + x / 4) * 25 + s / 4 * 5 + s % 4;
        q[i] = h;
        q[i + 1] = h;
        q[i + 6] = h;
        q[i + 5] = h;
        p += 6;
        if (++k > 0xFFF)
            return;
    }
}

/* the heights of w x h cells from (sx, sy) copied to (dx, dy): the attribute map's high byte, the four corners and
 * the block grid's heights (when the header has bit 1) */
LIB(X1BORO, 0x060619E0) void sc_map_copy_heights(s32 sx, s32 sy, s32 dx, s32 dy, s32 w, s32 h)
{
    s32 i, j, k, x, y, r, t, s, si, di;
    u8 *a, *b, *g;

    sx = (s16)sx;
    sy = (s16)sy;
    dx = (s16)dx;
    dy = (s16)dy;
    w = (s16)w;
    h = (s16)h;
    if (!(*sc_map_header & 2))
        return;
    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++) {
            y = (s16)(sy + j);
            x = (s16)(sx + i);
            t = (s16)(dy + j);
            k = (s16)(dx + i);
            a = (u8 *)ATTR_MAP + ((63 - y) * 64 + x) * 2;
            b = (u8 *)ATTR_MAP + ((63 - t) * 64 + k) * 2;
            MEM16(b) = (MEM16(a) & 0xFF00) | (MEM16(b) & 0xFF);
            a = (u8 *)CORNER_MAP + ((63 - y) * 64 + x) * 4;
            b = (u8 *)CORNER_MAP + ((63 - t) * 64 + k) * 4;
            for (s = 0; s <= 3; s++)
                b[s] = a[s];
            g = (u8 *)BLOCK_GRID() + 0xB600;
            r = 63 - y;
            s = r % 4 * 4 + x % 4;
            si = (r / 4 * 16 + x / 4) * 25 + s / 4 * 5 + s % 4;
            r = 63 - t;
            s = r % 4 * 4 + k % 4;
            di = (r / 4 * 16 + k / 4) * 25 + s / 4 * 5 + s % 4;
            g[di] = g[si];
            g[di + 1] = g[si + 1];
            g[di + 6] = g[si + 6];
            g[di + 5] = g[si + 5];
        }
}

/* cells' terrain from a list of {v, x, y} (v -1 ends; 4096 at most): the low nibble of v (when the header has bit 1) */
LIB(X1BORO, 0x06061C60) void sc_map_set_terrain(u8 *p)
{
    s32 k;
    u16 *c;

    if (!(*sc_map_header & 2))
        return;
    for (k = 0; MEMS16(p) != -1; ) {
        c = (u16 *)ATTR_MAP + (63 - MEMS16(p + 4)) * 64 + MEMS16(p + 2);
        *c = (*c & 0xFFF0) | (MEM16(p) & 15);
        p += 6;
        if (++k > 0xFFF)
            break;
    }
}

/* terrain v (the low nibble) on cells x0..x1 by y0..y1 (when the header has bit 1) */
LIB(X1BORO, 0x06061CD4) void sc_map_fill_terrain(u32 v, s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 x, y;
    u16 *c;

    v = (u16)v;
    x0 = (s16)x0;
    y0 = (s16)y0;
    x1 = (s16)x1;
    y1 = (s16)y1;
    if (!(*sc_map_header & 2))
        return;
    for (y = y0; y <= y1; y++)
        for (x = x0; x <= x1; x++) {
            c = (u16 *)ATTR_MAP + (63 - y) * 64 + x;
            *c = (*c & 0xFFF0) | v;
        }
}

/* the terrain of w x h cells from (sx, sy) copied to (dx, dy) (when the header has bit 1) */
LIB(X1BORO, 0x06061D44) void sc_map_copy_terrain(s32 sx, s32 sy, s32 dx, s32 dy, s32 w, s32 h)
{
    s32 i, j, t;
    u16 *c;

    sx = (s16)sx;
    sy = (s16)sy;
    dx = (s16)dx;
    dy = (s16)dy;
    w = (s16)w;
    h = (s16)h;
    if (!(*sc_map_header & 2))
        return;
    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++) {
            t = MEM16(ATTR_MAP + ((63 - (s16)(sy + j)) * 64 + (s16)(sx + i)) * 2) & 15;
            c = (u16 *)ATTR_MAP + (63 - (s16)(dy + j)) * 64 + (s16)(dx + i);
            *c = (*c & 0xFFF0) | t;
        }
}

/* the places of the objects of a -1-ended id list (32 at most) kept: position, angles, scale */
LIB(X1BORO, 0x06061E78) void sc_objs_save(s16 *ids)
{
    u8 *b = sc_obj_saves, *o;
    s32 k;

    for (k = 0; *ids != -1; ) {
        o = (u8 *)sc_obj_get(*ids);
        MEM32(b) = MEM32(o + 12);
        MEM32(b + 4) = MEM32(o + 16);
        MEM32(b + 8) = MEM32(o + 20);
        MEM16(b + 12) = MEM16(o + 6);
        MEM16(b + 14) = MEM16(o + 8);
        MEM16(b + 16) = MEM16(o + 10);
        MEM32(b + 20) = MEM32(o + 28);
        MEM32(b + 24) = MEM32(o + 32);
        MEM32(b + 28) = MEM32(o + 36);
        ids++;
        if (++k > 31)
            break;
        b += 32;
    }
}

/* the kept places given back (the move target too) */
LIB(X1BORO, 0x06061EF0) void sc_objs_restore(s16 *ids)
{
    u8 *b, *o;
    s32 k;

    for (k = 0; *ids != -1; ) {
        o = (u8 *)sc_obj_get(*ids);
        b = sc_obj_saves + k * 32;
        MEM32(o + 12) = MEM32(b);
        MEM32(o + 16) = MEM32(b + 4);
        MEM32(o + 20) = MEM32(b + 8);
        MEM32(o + 60) = MEM32(b);
        MEM32(o + 64) = MEM32(b + 4);
        MEM32(o + 68) = MEM32(b + 8);
        MEM16(o + 6) = MEM16(b + 12);
        MEM16(o + 8) = MEM16(b + 14);
        MEM16(o + 10) = MEM16(b + 16);
        MEM32(o + 28) = MEM32(b + 20);
        MEM32(o + 32) = MEM32(b + 24);
        MEM32(o + 36) = MEM32(b + 28);
        if (++k > 31)
            break;
        ids++;
    }
}

/* object id placed by row k of a table of {x, y, z, angles x, y, z} (whole units; the move target too) */
LIB(X1BORO, 0x06061F80) u8 *sc_obj_place(s32 id, s32 k, s16 *t)
{
    u8 *o = (u8 *)sc_obj_get((s16)id);
    s16 *e = t + (s16)k * 6;
    u32 v;

    v = (u32)e[0] << 16;
    MEM32(o + 12) = v;
    MEM32(o + 60) = v;
    v = (u32)e[1] << 16;
    MEM32(o + 16) = v;
    MEM32(o + 64) = v;
    v = (u32)e[2] << 16;
    MEM32(o + 20) = v;
    MEM32(o + 68) = v;
    MEM16(o + 6) = e[3];
    MEM16(o + 8) = e[4];
    MEM16(o + 10) = e[5];
    return o;
}

/* the debug camera's objects (X022's camera, actor 7) and its switch task */
LIB(X1BORO, 0x06062144) s32 sc_dbgcam_init(void)
{
    x002_cutscene_begin();
    sc_dbgcam_cam = (u8 *)x022_camera_obj();
    sc_dbgcam_actor = (u8 *)x022_actor_get(7);
    x002_cutscene_end();
    return s1st_task_add(sc_dbgcam_switch, 0x100);
}

/* task: the debug camera on while flag 0x100 is set (X005 30, its task added), off when it is cleared */
LIB(X1BORO, 0x06062198) void sc_dbgcam_switch(void)
{
    if (x002_flag_test(0x100)) {
        if (sc_dbgcam_on)
            return;
        x005_debug_camera_begin();
        MEM8(x022_camera_obj() + 93) = 0;
        s1st_task_add(sc_dbgcam_task, 0x100);
        sc_dbgcam_on = 1;
    } else {
        if (sc_dbgcam_on != 1)
            return;
        x005_debug_camera_end();
        s1st_task_remove(sc_dbgcam_task);
        sc_dbgcam_on = 0;
    }
}

/* task: the pad turns, zooms and raises the debug camera (X005's view blocks, the camera object over actor 7), and
 * the values are printed */
LIB(X1BORO, 0x06062268) void sc_dbgcam_task(void)
{
    u8 *v;
    s32 z, y;

    if (PAD_REPEAT & 0x40)
        sc_dbgcam_pitch += 0xB6;
    if (PAD_REPEAT & 0x20)
        sc_dbgcam_pitch = -0x1400;
    if (PAD_REPEAT & 0x10)
        sc_dbgcam_pitch -= 0xB6;
    if (PAD_REPEAT & 0x80)
        sc_dbgcam_yaw += 0xB6;
    if (PAD_REPEAT & 0x800)
        sc_dbgcam_yaw = 0;
    if (PAD_REPEAT & 0x08)
        sc_dbgcam_yaw -= 0xB6;
    if (PAD_REPEAT & 0x400)
        sc_dbgcam_zoom -= 2;
    if (PAD_REPEAT & 0x100)
        sc_dbgcam_zoom = 0x200;
    if (PAD_REPEAT & 0x200)
        sc_dbgcam_zoom += 2;
    if (PAD_REPEAT & 0x1000)
        sc_dbgcam_height -= 0x10000;
    if (PAD_REPEAT & 0x2000)
        sc_dbgcam_height += 0x10000;
    if (PAD_REPEAT & 0x8000)
        sc_dbgcam_height = 0;
    v = (u8 *)MEM32(0x0603CA80);
    MEM16(v) = sc_dbgcam_pitch;
    MEM16(v + 2) = sc_dbgcam_yaw;
    MEM16(MEM32(0x0603CA20)) = MEM16(v);
    v = (u8 *)MEM32(0x0603CA80);
    MEM16(MEM32(0x0603CA20) + 2) = MEM16(v + 2);
    z = -(s32)((u32)sc_dbgcam_zoom << 16);
    MEM32(v + 4) = z;
    MEM32(MEM32(0x0603CA2C)) = z;
    y = sc_dbgcam_height;
    MEM32(sc_dbgcam_cam + 16) = MEM32(sc_dbgcam_actor + 16) + y;
    MEM32(sc_dbgcam_cam + 64) = 0x80000000;
    MEM32(sc_dbgcam_cam + 44) = 0;
    if ((s32)(y + MEM32(sc_dbgcam_actor + 16)) < 0) {
        s1st_debug_print(sc_str_pos_y_neg, 29, 15);
        s1st_debug_print_hex(-(sc_dbgcam_height + MEM32(sc_dbgcam_actor + 16)), 29, 16);
    } else {
        s1st_debug_print(sc_str_pos_y_pos, 29, 15);
        s1st_debug_print_hex(sc_dbgcam_height + MEM32(sc_dbgcam_actor + 16), 29, 16);
    }
    if (sc_dbgcam_pitch < 0) {
        s1st_debug_print(sc_str_ang_x_neg, 29, 18);
        s1st_debug_print_hex(-sc_dbgcam_pitch, 29, 19);
    } else {
        s1st_debug_print(sc_str_ang_x_pos, 29, 18);
        s1st_debug_print_hex(sc_dbgcam_pitch, 29, 19);
    }
    if (sc_dbgcam_yaw < 0) {
        s1st_debug_print(sc_str_ang_y_neg, 29, 21);
        s1st_debug_print_hex(-sc_dbgcam_yaw, 29, 22);
    } else {
        s1st_debug_print(sc_str_ang_y_pos, 29, 21);
        s1st_debug_print_hex(sc_dbgcam_yaw, 29, 22);
    }
    s1st_debug_print(sc_str_zoom, 29, 24);
    s1st_debug_print_dec(sc_dbgcam_zoom, 29, 25);
}
