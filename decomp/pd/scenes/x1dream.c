/* X1DREAM.BIN: the scene's own code (the rest is the library's) */
#include "scene.h"

/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605E06C) void sc_list_draw_0605E06C(void)
{
    s1st_05544(0x06061B50, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605E094) void sc_list_draw_0605E094(void)
{
    s1st_05544(0x06061B70, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
s32 f_0605E714(void);

#define DM_F_X032   0x1a1                         /* the files (S3: 0x1de, 0x1df, 0x1d3, 0xc2, 0xea) */
#define DM_F_X033   0x1a2
#define DM_F_X032B  0x196
#define DM_F_C2     0x9e
#define DM_F_EA     0xba
#define DM_ROW_B    4                             /* the rows (S3: 0xa3, 0xa4) */
#define DM_ROW_NEXT 0x14
#define DM_FILE_LOAD bank_pd_file_load     /* the port's thunks to 1ST's loaders: file_load, */
#define DM_FILE_WAIT bank_pd_file_load_wait     /* file_load_wait, */
#define DM_LOAD_AT   bank_pd_s3_file_load_part_wait     /* load_at (id, address, offset, size) */
#define DM_YESNO    ((s32 (*)())0x0605E480)       /* the file's functions, at their addresses */
#define DM_AT_BED   ((s32 (*)())0x0605E510)
#define DM_E5D0     ((s32 (*)())0x0605E5D0)
#define DM_E584     ((s32 (*)())0x06060584)
#define DM_NAMECMP  ((s32 (*)())0x06061AF4)
#define DM_FACE_PREFETCH ((s32 (*)())0x060704A4)  /* X022 export 99 */
#define DM_PORTRAITS_CLOSE_ALL ((s32 (*)())0x060704E0)  /* X022 export 104 */
#define DM_PORTRAITS_RESET ((s32 (*)())0x0607048C)  /* X022 export 97 */
#define DM_GS      (*(u8 *volatile *)0x0602A054)    /* X002's game state: +0x10 the row, +0x12 the dream's kind */
#define DM_GS2     (*(u8 *volatile *)0x0602A06C)    /* X002's other block: +4 set to 999 on leaving */
#define DM_FADE_A  (*(volatile u32 *)0x06023AF0)    /* the fade's two parameters */
#define DM_FADE_B  (*(volatile u32 *)0x06023AF4)
#define DM_MSG     (*(volatile u32 *)0x06023B04)    /* the message x022_say says next */
#define DM_PAD     (*(volatile u16 *)0x060214AC)    /* the pad, held */
#define DM_1CFC    (*(volatile u32 *)0x06061CFC)    /* the file's own flags its tasks read */
#define DM_1D00    (*(volatile u32 *)0x06061D00)
#define DM_TALK    (*(volatile u32 *)0x06061D04)    /* 1 while the wise man speaks (x022_say), 0 for a window */
#define DM_SAY()   x022_say(0x3d, 0x80)
#define DM_WIN(m)  x003_msg_window((m), 0x88, 0x28, 0x81)
#define DM_ACT(n)  ((u8 *)x022_actor_get(n))
#define DM_NAME_ENTRY    ((s32 (*)())0x06088000)  /* X032 export 0: a character's name entered (3: cancelled) */
#define DM_MENU_FILE     ((s32 (*)())0x06088024)  /* X032 export 3: the icon menu, from command pos (-1: again) */
#define DM_FILE_MENU     ((s32 (*)())0x06088048)  /* X032 export 6: the file menu (mode, command; -1: back) */
#define DM_SAVE_MENU     ((s32 (*)())0x0608806C)  /* X032 export 9: the save menu */
#define DM_FILES_COUNT   ((s32 (*)())0x06088078)  /* X032 export 10: files counted (which, scenario) */
#define DM_BUP_INIT      ((s32 (*)())0x06088084)  /* X032 export 11: the backup library set up */
#define DM_FILE_LIST     ((s32 (*)())0x060880CC)  /* X032 export 17: the files SFORCE3<n> listed */
#define DM_SCENARIO      ((s32 (*)())0x06088120)  /* X032 export 24: the scenario digit kept */
#define DM_COMPLETE_ANY  ((s32 (*)())0x06088138)  /* X032 export 26: complete saves of scenarios 1-3 */
ORIG(0x0605E714) s32 f_0605E714(void)
{
  /* funcdiff: --stub 060111C0=0,060120D8=0,06014090=0,0602A330=0,0602A33C=0,06070000=0,060700E4=0,060700F0=0,060700FC=0,06070108=0,06070150=0x60e0000,0607015C=0,06070198=0,060701B0=0,060701EC=0,0607027C=0,0607048C=0,060704A4=0,060704E0=0,06078000=0,06088000=0,06088024=0,06088048=0,0608806C=0,06088078=0,06088084=0,060880CC=0,06088120=0,06088138=0 --nargs 060111C0=1,060120D8=0,06014090=0,0602A330=0,0602A33C=0,06070000=1,060700E4=2,060700F0=4,060700FC=1,06070108=2,06070150=1,0607015C=3,06070198=1,060701B0=2,060701EC=2,0607027C=4,0607048C=0,060704A4=1,060704E0=0,06078000=0,06088000=1,06088024=1,06088048=2,0608806C=0,06088078=2,06088084=0,060880CC=1,06088120=0,06088138=0 --stub-captured */
  /* scene_test's automatic stubs, plus X032's exports (0x06088000) and X033's (0x06078000, through x002_new_game):
   * the function loads both itself, the loads are stubbed, so the tests ran whatever the state held there and parted
   * on leftover registers (11 Nov 2026, as S3's) */
  s32 told = 0;                                /* @(0,r15): the introduction to a new game told */
  s32 started = 0;                              /* @(4,r15): a new game begun */
  s32 i, r, sel;
  u32 *task;
  u32 t;
  u8 *gs, *a;
  s16 kind;
  s32 (*fn)();
  s32 m;

  (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
  DM_FILE_LOAD(DM_F_X032, 0x06088000);
  DM_FILE_LOAD(DM_F_X033, 0x06078000);
  s1st_wait_frames(1);
  task = (u32 *)0x06024340;
  for (i = 0; i <= 19; i++, task += 2) {
    t = *task & 0xffff0000;
    if ((s32)t >= 0x06043d00 && (s32)t < 0x06048d00) s1st_task_remove(*task);
  }
  s1st_wait_frames(1);
  ((s32 (*)())FN1ST(0x0600DEC0))(1);
  ((s32 (*)())FN1ST(0x0600DEC0))(0x10);
  ((s32 (*)())FN1ST(0x06009D0C))(1, 2);
  ((s32 (*)())FN1ST(0x06009D0C))(5, 1);
  ((s32 (*)())FN1ST(0x0600CD5C))(0);
  ((s32 (*)())FN1ST(0x06009D0C))(-7, 2);
  ((s32 (*)())FN1ST(0x06009D0C))(-5, 1);
  ((s32 (*)())FN1ST(0x06009D0C))(-6, 2);
  ((s32 (*)())0x0600A234)(0, 0);
  s1st_task_add(0x0605E4A8, 0x100);
  for (i = 0; i <= 2; i++) {
    r = s1st_vdp1_slot_find_free();
    ((volatile s32 *)0x06063A5C)[i] = r;
    s1st_vdp1_slot_alloc(r, 0x10, 0x10, 2, ((volatile s32 *)0x06063250)[i], 0x40);
    ((volatile s16 *)0x06063A68)[i] = 0x0e00;
    ((volatile s16 *)0x06063A70)[i] = 0;
    ((volatile s16 *)0x06063A78)[i] = (s16)0xf800;
    ((volatile s32 *)0x06063A84)[i] = 0x280000 + i * 0x40000;
  }
  s1st_task_add(0x0605E2B8, 0x100);
  /* the pad 2 code B + X + Z (lib_xdisc.c sc_dream_0605E3D8, debug mode on): its task only with the debug code (OPT_STRIP_DEBUG) */
  if (DEBUG_ONLY((*(volatile s8 *)0x06023A10) != 0)) s1st_task_add(0x0605E3D8, 0x100);
  s1st_load_wait();
  x002_cutscene_begin();
  s1st_task_add(0x0605E138, 0x178);
  x002_flag_clear(0x10f);
  a = DM_ACT(DM_GS[0x100]);
  a[0x5c] = 0;
  x022_camera_move(0, -1, 0, 0);
  (*(s16 *volatile *)0x0603CA80)[0] = 0;
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  (*(s16 *volatile *)0x0603CA20)[0] = (*(s16 *volatile *)0x0603CA80)[0];
  (*(s16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  gs = DM_GS;
  kind = *(volatile s16 *)(gs + 0x10);
  if (kind == 2) {                              /* 0x060603D4 (row 2) */
    DM_AT_BED();
    s1st_wait_frames(1);
    DM_1D00 = 0;
    DM_TALK = 1;
    s1st_fade_in(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    DM_MSG = 0x9ca;
    DM_SAY();
    goto menu;
  }
  if (kind == DM_ROW_B) {                       /* 0x06060412 (row 163) */
    DM_AT_BED();
    s1st_wait_frames(1);
    DM_1D00 = 0;
    DM_TALK = 1;
    s1st_fade_in(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    DM_MSG = 0x9cc;
    DM_SAY();
    goto menu;
  }
  kind = *(volatile s16 *)(gs + 0x12);
  if (kind == 2) {                              /* 0x0605FB48 */
    DM_AT_BED();
    s1st_wait_frames(1);
    DM_1D00 = 1;
    DM_TALK = 0;
    s1st_fade_in(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    x022_actor_set_anim(0x3f, 3);
    x022_actor_set_anim(0x40, 3);
    x022_wait(0x14);
    DM_WIN(0x9b5);
    DM_WIN(0x9b6);
    DM_WIN(0x9b7);
    ((s32 (*)())FN1ST(0x0601700C))(0x060620D4, 0x25F00400, 0x200);
    ((s32 (*)())FN1ST(0x06012FF8))(0x060622D4, 0x060B0000);
    s1st_dma_copy(0x25C60000, 0x060B0000, 0x1c20);
    r = s1st_vdp1_slot_find_free();
    s1st_vdp1_slot_alloc(r, 0x78, 0x3c, 2, 0x060B0000, 0x40);
    s1st_task_add(0x0605E06C, 0x100);
    s1st_set_sys_byte(-5, 0x1f);
    s1st_wait_frames(1);
    for (i = 0; i <= 0x1f; i++) {
      s1st_set_sys_byte(-5, (u16)(0x1f - i));
      s1st_wait_frames(1);
    }
    x022_wait(0x1e);
    for (i = 0; i <= 0x707; i++) {
      if (DM_PAD != 0) break;
      s1st_wait_frames(1);
    }
    gs = DM_GS;
    *(volatile s16 *)(gs + 0x10) = 0;
    *(volatile s16 *)(gs + 0x12) = 1;
    *(volatile s32 *)(DM_GS2 + 4) = 999;
    s1st_sound_cmd(0xf0);
    s1st_fade_to_black(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    x002_cutscene_end();
    return 0;
  }
  if (kind > 2) {                               /* 0x0605FD24 */
    DM_AT_BED();
    s1st_wait_frames(1);
    DM_1D00 = 1;
    DM_TALK = 0;
    s1st_fade_in(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    DM_WIN(0x9b8);
    DM_GS[0xff] = 1;
    gs = DM_GS;
    *(volatile s16 *)(gs + 0x10) = 2;
    *(volatile s16 *)(gs + 0x12) = 10;
    DM_SAVE_MENU();
    DM_GS[0xff] = 0;
    DM_WIN(0x9b9);
    x022_actor_set_anim(0x3f, 4);
    x022_actor_set_anim(0x40, 4);
    x022_actor_set_speed(0x3f, 0x80000, 0x20000);
    x022_actor_set_speed(0x40, 0x80000, 0x20000);
    DM_ACT(0x3f)[0x5d] = 0;
    DM_ACT(0x40)[0x5d] = 0;
    DM_ACT(0x3f)[0x60] = 0;
    DM_ACT(0x40)[0x60] = 0;
    x005_obj_move_to(DM_ACT(0x3f), 0x2c0000, 0x100000, 0);
    x005_obj_move_to(DM_ACT(0x40), 0x2c0000, 0x100000, 0x20000);
    x022_actor_wait_move(0x40);
    *(volatile s32 *)(DM_ACT(0x40) + 0x14) = 0x20000;
    x022_wait(0x1e);
    DM_1D00 = 0;
    x022_wait(0xf);
    DM_1D00 = 1;
    x022_wait(5);
    DM_1D00 = 0;
    x022_wait(10);
    DM_1D00 = 1;
    x022_wait(5);
    DM_1D00 = 0;
    DM_TALK = 1;
    DM_ACT(0x3f)[0x60] = 1;
    DM_ACT(0x40)[0x60] = 1;
    x005_obj_move_to(DM_ACT(0x3f), 0xffc00000, 0xffd00000, 0);
    x005_obj_move_to(DM_ACT(0x40), 0xffc00000, 0xffd00000, 0);
    x022_actor_wait_move(0x40);
    x022_wait(2);
    DM_ACT(0x3f)[0x5d] = 4;
    DM_ACT(0x40)[0x5d] = 4;
    *(volatile s32 *)(DM_ACT(0x3f) + 0x2c) = 0;
    *(volatile s32 *)(DM_ACT(0x40) + 0x2c) = 0;
    DM_MSG = 0x9ba;
    DM_SAY();
    x022_actor_set_anim(0x3f, 3);
    x022_actor_set_anim(0x40, 3);
    DM_SAY();
    DM_SAY();
    DM_SAY();
    DM_SAY();
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(0x9c0);
    DM_WIN(0x9c1);
    DM_1D00 = 1;
    DM_WIN(0x9c2);
    DM_WIN(0x9c3);
    DM_WIN(0x9c4);
    DM_WIN(0x9c5);
    x022_actor_set_anim(0x3f, 6);
    x022_actor_set_anim(0x40, 6);
    DM_ACT(0x3f)[0x5d] = 0;
    DM_ACT(0x40)[0x5d] = 0;
    DM_ACT(0x3f)[0x60] = 0;
    DM_ACT(0x40)[0x60] = 0;
    x005_obj_move_to(DM_ACT(0x3f), 0x2c0000, 0x120000, 0);
    x005_obj_move_to(DM_ACT(0x40), 0x2c0000, 0x120000, 0x20000);
    x022_actor_wait_move(0x40);
    *(volatile s32 *)(DM_ACT(0x40) + 0x14) = 0x20000;
    DM_ACT(0x3f)[0x60] = 1;
    DM_ACT(0x40)[0x60] = 1;
    DM_ACT(0x3f)[0x5d] = 4;
    DM_ACT(0x40)[0x5d] = 4;
    *(volatile s32 *)(DM_ACT(0x3f) + 0x2c) = 0;
    *(volatile s32 *)(DM_ACT(0x40) + 0x2c) = 0;
    DM_WIN(0x9c6);
    x022_actor_set_anim(0x3f, 8);
    x022_actor_set_anim(0x40, 8);
    x022_wait(4);
    *(volatile s32 *)(DM_ACT(0x40) + 0x14) = 0;
    DM_WIN(0x9c7);
    DM_WIN(0x9c8);
    x022_actor_set_anim(0x3f, 5);
    x022_actor_set_anim(0x40, 5);
    DM_WIN(0x9c9);
    x022_actor_set_anim(0x3f, 7);
    x022_actor_set_anim(0x40, 7);
    x022_actor_sprite_mode(0x3f, 1);
    x022_actor_sprite_mode(0x40, 1);
    x022_wait(4);
    x022_actor_set_speed(0x3f, 0x18000, 0xc000);
    x022_actor_set_speed(0x40, 0x18000, 0xc000);
    DM_ACT(0x3f)[0x5d] = 0;
    DM_ACT(0x40)[0x5d] = 0;
    DM_ACT(0x3f)[0x60] = 0;
    DM_ACT(0x40)[0x60] = 0;
    *(volatile s32 *)(DM_ACT(0x3f) + 0x2c) = 0;
    *(volatile s32 *)(DM_ACT(0x40) + 0x2c) = 0;
    x005_obj_move_to(DM_ACT(0x3f), 0x1e0000, 0x400000, 0);
    x005_obj_move_to(DM_ACT(0x40), 0x1e0000, 0x400000, 0x20000);
    x022_wait(4);
    *(volatile s32 *)(DM_ACT(0x40) + 0x14) = 0x20000;
    DM_FILE_WAIT(DM_F_C2, 0);
    x022_wait(10);
    DM_FADE_B = 0x5a;
    s1st_sound_cmd(0xf0);
    ((s32 (*)())FN1ST(0x06014284))(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    ((s32 (*)())FN1ST(0x06009D0C))(5, 0);
    ((s32 (*)())FN1ST(0x06009D0C))(1, 0);
    x002_flag_set(0x10f);
    x002_flag_set(0x113);
    ((s32 (*)())FN1ST(0x06010BA8))();
    DM_FILE_WAIT(DM_F_C2, 0x25C30000);
    s1st_task_add(0x0605E094, 0x100);
    s1st_sound_cmd(0x46);
    x022_wait(1);
    s1st_fade_in(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    DM_FILE_LOAD(DM_F_EA, 0);
    x022_wait(0x3c);
    DM_FILE_WAIT(DM_F_EA, 0x06090000);
    s1st_dma_copy(0x25F00800, 0x06090000, 0x200);
    s1st_dma_copy(0x25E00000, 0x06090200, 0x1e000);
    s1st_wait_frames(1);
    ((s32 (*)())FN1ST(0x06009D0C))(5, 1);
    ((s32 (*)())FN1ST(0x0600CD5C))(0);
    for (i = 0; i <= 0x1e; i++) {
      s1st_set_sys_byte(-7, (u16)i);
      s1st_wait_frames(2);
    }
    s1st_task_remove(0x0605E094);
    r = 0;
    for (i = 0; i <= 0x707; i++) {
      if (DM_PAD != 0) { r = 1; break; }
      s1st_wait_frames(1);
    }
    *(volatile s16 *)(DM_GS + 0x10) = r ? 0 : DM_ROW_NEXT;
    *(volatile s16 *)(DM_GS + 0x12) = 1;
    *(volatile s32 *)(DM_GS2 + 4) = 999;
    s1st_sound_cmd(0xf0);
    DM_FADE_B = 0x3c;
    s1st_fade_to_black(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    x002_flag_clear(0x10f);
    x002_flag_clear(0x113);
    x002_cutscene_end();
    return 0;
  }

  /* the introduction: the two at the bed (actors 0x3f, 0x40) and the wise man's two lights (0x41, 0x42); a
     button (0xf00) skips to its end */
  a = DM_ACT(0x3f);
  *(volatile s32 *)(a + 0xc) = 0xffc00000;
  *(volatile s32 *)(a + 0x10) = 0xa00000;
  *(volatile s32 *)(a + 0x14) = 0;
  *(volatile s32 *)(a + 0x3c) = 0x80000000;
  *(volatile s32 *)(a + 0x40) = 0x80000000;
  *(volatile s32 *)(a + 0x44) = 0x80000000;
  a = DM_ACT(0x40);
  *(volatile s32 *)(a + 0xc) = 0xffc00000;
  *(volatile s32 *)(a + 0x10) = 0xa00000;
  *(volatile s32 *)(a + 0x14) = 0;
  *(volatile s32 *)(a + 0x3c) = 0x80000000;
  *(volatile s32 *)(a + 0x40) = 0x80000000;
  *(volatile s32 *)(a + 0x44) = 0x80000000;
  x022_actor_set_anim(0x3f, 1);
  x022_actor_set_anim(0x40, 1);
  a = DM_ACT(0x41);
  *(volatile s32 *)(a + 0xc) = 0x100000;
  *(volatile s32 *)(a + 0x10) = 0x200000;
  *(volatile s32 *)(a + 0x14) = 0;
  *(volatile s32 *)(a + 0x3c) = 0x80000000;
  *(volatile s32 *)(a + 0x40) = 0x80000000;
  *(volatile s32 *)(a + 0x44) = 0x80000000;
  a = DM_ACT(0x42);
  *(volatile s32 *)(a + 0xc) = 0x100000;
  *(volatile s32 *)(a + 0x10) = 0x200000;
  *(volatile s32 *)(a + 0x14) = 0;
  *(volatile s32 *)(a + 0x3c) = 0x80000000;
  *(volatile s32 *)(a + 0x40) = 0x80000000;
  *(volatile s32 *)(a + 0x44) = 0x80000000;
  x022_actor_set_anim(0x41, 2);
  x022_actor_set_anim(0x42, 2);
  s1st_wait_frames(1);
  DM_1D00 = 1;
  DM_1CFC = 1;
  s1st_fade_in(DM_FADE_A, DM_FADE_B);
  s1st_fade_wait();
  s1st_load_wait();
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0xf);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  x022_actor_set_anim(0x41, 3);
  x022_actor_set_anim(0x42, 3);
  s1st_wait_frames(3);
  x022_actor_set_speed(0x41, 0x100000, 0x20000);
  x022_actor_set_speed(0x42, 0x100000, 0x20000);
  DM_ACT(0x41)[0x5d] = 0;
  DM_ACT(0x42)[0x5d] = 0;
  x005_obj_move_to(DM_ACT(0x41), 0xffc00000, 0x1400000, 0x800000);
  x005_obj_move_to(DM_ACT(0x42), 0xffc00000, 0x1400000, 0x800000);
  x022_wait(0xf);
  x022_actor_set_speed(0x3f, 0x100000, 0x10000);
  x022_actor_set_speed(0x40, 0x100000, 0x10000);
  DM_ACT(0x3f)[0x5d] = 0;
  DM_ACT(0x40)[0x5d] = 0;
  DM_ACT(0x3f)[0x60] = 1;
  DM_ACT(0x40)[0x60] = 1;
  x022_actor_set_anim(0x3f, 2);
  x022_actor_set_anim(0x40, 2);
  *(volatile s32 *)(DM_ACT(0x40) + 0x14) = 0x20000;
  x005_obj_move_to(DM_ACT(0x3f), 0xffc00000, 0xffd00000, 0);
  x005_obj_move_to(DM_ACT(0x40), 0xffc00000, 0xffd00000, 0);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(10);
  x022_actor_set_speed(0x3f, 0x80000, 0x40000);
  x022_actor_set_speed(0x40, 0x80000, 0x40000);
  x022_wait(9);
  x022_actor_set_speed(0x3f, 0x60000, 0x30000);
  x022_actor_set_speed(0x40, 0x60000, 0x30000);
  x022_wait(8);
  x022_actor_set_speed(0x3f, 0x40000, 0x20000);
  x022_actor_set_speed(0x40, 0x40000, 0x20000);
  x022_wait(7);
  x022_actor_set_speed(0x3f, 0x20000, 0x10000);
  x022_actor_set_speed(0x40, 0x20000, 0x10000);
  x022_wait(6);
  x022_actor_set_speed(0x3f, 0x10000, 0);
  x022_actor_set_speed(0x40, 0x10000, 0);
  x022_actor_wait_move(0x41);
  if (DM_PAD & 0xf00) goto skip;
  DM_ACT(0x3f)[0x5d] = 4;
  DM_ACT(0x40)[0x5d] = 4;
  x022_wait(0x1e);
  x022_actor_set_anim(0x3f, 3);
  x022_actor_set_anim(0x40, 3);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  x022_actor_set_anim(0x3f, 4);
  x022_actor_set_anim(0x40, 4);
  x022_actor_set_speed(0x3f, 0x80000, 0x20000);
  x022_actor_set_speed(0x40, 0x80000, 0x20000);
  DM_ACT(0x3f)[0x5d] = 0;
  DM_ACT(0x40)[0x5d] = 0;
  DM_ACT(0x3f)[0x60] = 0;
  DM_ACT(0x40)[0x60] = 0;
  x005_obj_move_to(DM_ACT(0x3f), 0x2c0000, 0x100000, 0);
  x005_obj_move_to(DM_ACT(0x40), 0x2c0000, 0x100000, 0x20000);
  x022_actor_wait_move(0x40);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  DM_1D00 = 0;
  DM_ACT(0x3f)[0x60] = 1;
  DM_ACT(0x40)[0x60] = 1;
  x005_obj_move_to(DM_ACT(0x3f), 0xffc00000, 0xffd00000, 0);
  x005_obj_move_to(DM_ACT(0x40), 0xffc00000, 0xffd00000, 0);
  x022_actor_wait_move(0x40);
  x022_wait(2);
  DM_ACT(0x3f)[0x5d] = 4;
  DM_ACT(0x40)[0x5d] = 4;
  *(volatile s32 *)(DM_ACT(0x3f) + 0x2c) = 0;
  *(volatile s32 *)(DM_ACT(0x40) + 0x2c) = 0;
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  x022_actor_set_anim(0x3f, 3);
  x022_actor_set_anim(0x40, 3);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
skip:                                           /* 0x0605EE56 */
  DM_1D00 = 0;
  DM_AT_BED();
  DM_TALK = 1;
  DM_MSG = 0x968;
  DM_SAY();
  if (DM_PAD & 0x800) goto menu;
  DM_TALK = 0;
  DM_WIN(0x969);
  if (DM_PAD & 0x800) goto menu;
  x022_actor_set_anim(0x3f, 3);
  x022_actor_set_anim(0x40, 3);
  DM_WIN(0x96a);
  if (DM_PAD & 0x800) goto menu;
  DM_1CFC = 0;
  DM_TALK = 1;
  DM_MSG = 0x96b;
  DM_SAY();
  if (DM_PAD & 0x800) goto menu;
  DM_SAY();

menu:                                           /* 0x0605EEF0 */
  DM_BUP_INIT();
  do {
    DM_SCENARIO();
    r = DM_FILES_COUNT(1, (*(volatile u32 *)DM_GS & 0xf0) >> 4);
    s1st_task_add(0x0605E424, 0x100);
    sel = DM_MENU_FILE(r > 0);
    s1st_task_remove(0x0605E424);
    s1st_wait_frames(3);
  } while (sel == -1);
  if (sel == 1) {                               /* 0x0605F9E0: a save continued */
    DM_1CFC = DM_FILE_MENU(0, sel);
    s1st_debug_print_dec(DM_1CFC, 10, 10);
    if (DM_1CFC == (u32)-1) goto menu;
    DM_LOAD_AT(x002_chapter_file_id(), 0x0606325C, 0, 0x800);
    x003_window_palette(0x0606325C);
    if (DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) != 0 && (*(volatile u16 *)0x060214BA) != 0) {
      DM_NAME_ENTRY(0);
      DM_NAME_ENTRY(0x14);
      DM_NAME_ENTRY(7);
    }
    DM_1CFC = 1;
    DM_TALK = 1;
    m = 0x9b3;
    DM_MSG = m;
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(m + 1);
    goto leave;
  }
  if (sel == 2 || sel == 3) {                   /* 0x0605FA6C */
    DM_FILE_MENU(0, sel);
    goto menu;
  }
  if (sel != 0) goto leave;                     /* the jump table's default */

  /* 0x0605EFB8: a new game */
  for (;;) {
    x002_new_game();
    if (DM_COMPLETE_ANY() == 0) break;
    DM_TALK = 0;
    DM_WIN(0x96d);
    if (DM_YESNO() != 0) break;
    if (DM_FILE_MENU(0, 9) != -1) {
      DM_E584(DM_GS[0x102]);
      DM_GS[0x102] = 3;
      started = 1;
      break;
    }
  }
  if (started) {
    DM_LOAD_AT(x002_chapter_file_id(), 0x0606325C, 0, 0x800);
    x003_window_palette(0x0606325C);
    x033_earlier_force();
    DM_TALK = 1;
    DM_MSG = 0x9aa;
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(0x9ab);
    DM_TALK = 1;
    DM_MSG = 0x9ac;
    DM_SAY();
    DM_SAY();
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(0x9af);
    DM_TALK = 1;
    DM_MSG = 0x9b0;
    DM_SAY();
    DM_MSG = 0x9b1;
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(0x9b2);
    goto leave;
  }
  if (told == 0) {                              /* 0x0605F112 */
    DM_1CFC = 1;
    DM_TALK = 1;
    DM_MSG = 0x991;
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(0x992);
    DM_TALK = 1;
    DM_MSG = 0x993;
    DM_SAY();
    DM_1CFC = 0;
    DM_SAY();
    DM_1CFC = 1;
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(0x996);
    DM_TALK = 1;
    DM_MSG = 0x997;
    DM_SAY();
    told = 1;
  }
  DM_1CFC = 0;                                  /* 0x0605F184: the three names */
  DM_FACE_PREFETCH(x002_portrait_id(0));
  DM_FACE_PREFETCH(x002_portrait_id(0x14));
  DM_FACE_PREFETCH(x002_portrait_id(7));
  s1st_wait_frames(10);
  DM_MSG = 0x998;
  DM_SAY();
  x022_portrait_open(0, 0xa0, 100, 0x80);
  x022_portrait_set(0, 0x1000);
  DM_SAY();
  r = DM_YESNO();
  x022_portrait_close(0);
  if (r == 0) goto ask20;
name0:                                          /* 0x0605F1E8 */
  if (DM_NAME_ENTRY(0) == 3) {
    DM_PORTRAITS_CLOSE_ALL();
    DM_PORTRAITS_RESET();
    goto menu;
  }
ask20:                                          /* 0x0605F204 */
  DM_MSG = 0x99a;
  DM_SAY();
  x022_portrait_open(0x14, 0xa0, 100, 0x80);
  x022_portrait_set(0x14, 0x1000);
  DM_SAY();
  r = DM_YESNO();
  x022_portrait_close(0x14);
  if (r == 0) goto ask7;
name20:                                         /* 0x0605F240 */
  if (DM_NAME_ENTRY(0x14) == 3) goto name0;
  r = x002_get_unit_record(0x14);
  if (DM_NAMECMP((u8 *)x002_get_unit_record(0), (u8 *)r) != 0) goto ask7;
  x003_msg_arg_set(1, 5);
  DM_MSG = 0x9cb;
  DM_SAY();
  goto name20;
ask7:                                           /* 0x0605F2E4 */
  DM_MSG = 0x99c;
  DM_SAY();
  x022_portrait_open(7, 0xa0, 100, 0x80);
  x022_portrait_set(7, 0x1000);
  DM_SAY();
  r = DM_YESNO();
  x022_portrait_close(7);
  if (r == 0) goto named;
name7:                                          /* 0x0605F320 */
  if (DM_NAME_ENTRY(7) == 3) goto name20;
  r = x002_get_unit_record(7);
  if (DM_NAMECMP((u8 *)x002_get_unit_record(0), (u8 *)r) == 0) {
    m = 1;
  } else {
    r = x002_get_unit_record(7);
    if (DM_NAMECMP((u8 *)x002_get_unit_record(0x14), (u8 *)r) != 0) goto named;
    m = 2;
  }
  x003_msg_arg_set(m, 5);
  DM_MSG = 0x9cb;
  DM_SAY();
  goto name7;
named:                                          /* 0x0605F37C */
  r = -1;
  x033_earlier_force();
  if (DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) != 0) {
    DM_TALK = 0;
    DM_WIN(0x96e);
    r = DM_YESNO();
  }
  if (r == 0) {                                 /* the questions: the earlier scenarios' choices */
    DM_TALK = 1;
    DM_MSG = 0x96f;
    DM_SAY();
    DM_GS[0x102] = 1;
    DM_SAY();
    if (DM_YESNO() == 0) { x002_force_join(4); x002_flag_clear(0x413); }
    else x002_flag_set(0x413);
    DM_GS[0x102] = 2;
    DM_SAY();
    if (DM_YESNO() == 0) {
      x002_force_nibble_set(0x94, 0);
      x002_force_join(0x24);
      x002_flag_clear(0x412);
    } else {
      x002_force_nibble_set(0x90, 0);
      x002_force_join(0x25);
      x002_flag_set(0x412);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x405);
    else x002_flag_clear(0x405);
    DM_GS[0x102] = 1;
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(6);
    DM_SAY();
    fn = DM_YESNO() == 0 ? x002_flag_clear : x002_flag_set;
    fn(0x423);
    fn(0x424);
    fn(0x425);
    fn(0x426);
    fn(0x427);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x45e);
    else x002_flag_clear(0x45e);
    DM_SAY();
    if (DM_YESNO() == 0) { x002_force_join(0xb); fn = x002_flag_set; }
    else fn = x002_flag_clear;
    fn(0x42e);
    fn(0x859);
    DM_SAY();
    if (DM_YESNO() == 0) {
      x002_force_join(0xb);
      x002_flag_set(0x461);
      x002_flag_set(0x462);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0xd);
    if (x002_flag_test(0x45e) == 0) {
      x002_flag_clear(0x463);
      x002_flag_clear(0x46f);
      x002_flag_clear(0x46d);
      DM_MSG = DM_MSG + 2;
    } else {
      DM_SAY();
      if (DM_YESNO() == 0) {
        x002_flag_set(0x463);
        x002_flag_set(0x46f);
        DM_SAY();
        if (DM_YESNO() == 0) {
          x002_force_join(0xe);
          x002_flag_set(0x46d);
        }
      } else {
        x002_flag_clear(0x463);
        x002_flag_clear(0x46f);
        x002_flag_clear(0x46d);
        DM_MSG = DM_MSG + 1;
      }
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0xf);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x489);
    else x002_flag_clear(0x489);
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x10);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x518);
    else x002_flag_clear(0x518);
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x11);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x52d);
    else x002_flag_clear(0x52d);
    DM_GS[0x102] = 2;
    DM_SAY();
    if (DM_YESNO() == 0) {
      x002_force_join(0x18);
      DM_SAY();
      if (DM_YESNO() == 0) x002_force_join(0x19);
    } else {
      DM_MSG = DM_MSG + 1;
    }
    if (x002_flag_test(0x405) == 0) {
      DM_MSG = DM_MSG + 1;
    } else {
      DM_SAY();
      if (DM_YESNO() == 0) x002_force_join(0x1a);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x81b);
    else x002_flag_clear(0x81b);
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x1c);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x831);
    else x002_flag_clear(0x831);
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x1e);
    DM_SAY();
    fn = DM_YESNO() == 0 ? x002_flag_clear : x002_flag_set;
    fn(0x88a);
    fn(0x88c);
    fn(0x88d);
    DM_SAY();
    if (DM_YESNO() == 0) {
      x002_flag_clear(0x88e);
      x002_force_join(0x21);
    } else {
      x002_flag_set(0x88e);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_clear(0x88b);
    else x002_flag_set(0x88b);
    if (x002_flag_test(0x88a) != 0) {
      DM_MSG = DM_MSG + 1;
    } else {
      DM_SAY();
      if (DM_YESNO() == 0) x002_force_join(0x22);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x23);
    if (x002_flag_test(0x831) == 0) {
      DM_MSG = DM_MSG + 1;
    } else {
      DM_SAY();
      if (DM_YESNO() == 0) x002_force_join(0x26);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x27);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x944);
    else x002_flag_clear(0x944);
    DM_SAY();
    x002_flag_set(0x16f);
    DM_GS[0x102] = 3;
    DM_E5D0();
  }
  m = 0x9a8;                                    /* 0x0605F9CA */
  DM_MSG = m;
  DM_SAY();
  DM_TALK = 0;
  DM_WIN(m + 1);

leave:                                          /* 0x0605FA78 */
  s1st_sound_cmd(DM_GS[0xfd] != 0 ? 0xf4 : 0xf5);
  (*(volatile u32 *)0x060214CC) = *(volatile u32 *)(DM_GS + 4);
  *(volatile s32 *)(DM_GS2 + 4) = 999;
  s1st_fade_to_black(DM_FADE_A, DM_FADE_B);
  s1st_sound_cmd(0xf0);
  DM_FILE_LIST(DM_GS[0x102]);
  DM_FILE_WAIT(DM_F_X032B, 0x06088000);
  s1st_fade_wait();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-22: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_face_prefetch ((s32 (*)())0x060704A4)
#define x022_portraits_close_all ((s32 (*)())0x060704E0)
#define x022_portraits_reset ((s32 (*)())0x0607048C)
#define f_0605E480 ((s32 (*)())0x0605E480)
#define f_0605E510 ((s32 (*)())0x0605E510)
#define f_0605E5D0 ((s32 (*)())0x0605E5D0)
#define f_06060464 ((s32 (*)())0x06060464)
#define f_06060584 ((s32 (*)())0x06060584)
#define f_06061AF4 ((s32 (*)())0x06061AF4)
void f_060603D4(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);

ORIG(0x060603D4) void f_060603D4(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)
{
  word wVar1;
  int iVar2;
  int iVar3;
  code *pcVar4;
  undefined4 uVar5;
  dword dVar6;
  uint uVar7;


  
  f_0605E510();
  s1st_wait_frames(1);
  (*(volatile u32 *)0x06061D00) = 0;
  (*(volatile u32 *)0x06061D04) = 1;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_load_wait();
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x9ca;
  x022_say(0x3d,0x80);
  do {
    (*(code *)0x6088084)();
    do {
      (*(code *)0x6088120)();
      iVar2 = (*(code *)0x6088078)(1,(*(*(u32 *volatile *)0x0602A054) & 0xf0) >> 4);
      s1st_task_add(0x605e424,0x100);
      iVar2 = (*(code *)0x6088024)(0 < iVar2);
      s1st_task_remove(0x605e424);
      s1st_wait_frames(3);
    } while (iVar2 == -1);
    switch(iVar2) {
    case 0:
      do {
        x002_new_game();
        iVar2 = (*(code *)0x6088138)();
        if (iVar2 == 0) goto LAB_0605f010;
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x96d,0x88,0x28,0x81);
        iVar2 = f_0605E480();
        if (iVar2 != 0) goto LAB_0605f010;
        iVar2 = (*(code *)0x6088048)(0,9);
      } while (iVar2 == -1);
      f_06060584(*(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102));
      *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 3;
      param_6 = 1;
LAB_0605f010:
      if (param_6 != 0) {
        iVar2 = x002_chapter_file_id();
        (*(code *)0x24312a8)(iVar2,0x606325c,0,0x800);
        x003_window_palette(0x606325c);
        x033_earlier_force();
        (*(volatile u32 *)0x06061D04) = 1;
        (*(volatile u32 *)0x06023B04) = 0x9aa;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x9ab,0x88,0x28,0x81);
        (*(volatile u32 *)0x06061D04) = 1;
        (*(volatile u32 *)0x06023B04) = 0x9ac;
        x022_say(0x3d,0x80);
        x022_say(0x3d,0x80);
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x9af,0x88,0x28,0x81);
        (*(volatile u32 *)0x06061D04) = 1;
        (*(volatile u32 *)0x06023B04) = 0x9b0;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06023B04) = 0x9b1;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x9b2,0x88,0x28,0x81);
        goto switchD_0605ef50_default;
      }
      uVar7 = (uint)(param_5 == 0);
      if (param_5 == 0) {
        (*(volatile u8 *)0x06061CFC) = 1;
        (*(volatile u32 *)0x06061D04) = 1;
        (*(volatile u32 *)0x06023B04) = 0x991;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x992,0x88,0x28,0x81);
        (*(volatile u32 *)0x06023B04) = 0x993;
        (*(volatile u32 *)0x06061D04) = uVar7;
        x022_say(0x3d,0x80);
        (*(volatile u8 *)0x06061CFC) = 0;
        x022_say(0x3d,0x80);
        (*(volatile u8 *)0x06061CFC) = uVar7;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x996,0x88,0x28,0x81);
        (*(volatile u32 *)0x06023B04) = 0x997;
        (*(volatile u32 *)0x06061D04) = uVar7;
        x022_say(0x3d,0x80);
        param_5 = 1;
      }
      (*(volatile u8 *)0x06061CFC) = 0;
      iVar2 = x002_portrait_id(0);
      x022_face_prefetch(iVar2);
      iVar2 = x002_portrait_id(0x14);
      x022_face_prefetch(iVar2);
      iVar2 = x002_portrait_id(7);
      x022_face_prefetch(iVar2);
      s1st_wait_frames(10);
      (*(volatile u32 *)0x06023B04) = 0x998;
      x022_say(0x3d,0x80);
      x022_portrait_open(0,0xa0,100,0x80);
      x022_portrait_set(0,0x1000);
      x022_say(0x3d,0x80);
      iVar2 = f_0605E480();
      x022_portrait_close(0);
      if (iVar2 == 0) goto LAB_0605f204;
      while (iVar2 = (*(code *)0x6088000)(0), iVar2 != 3) {
LAB_0605f204:
        (*(volatile u32 *)0x06023B04) = 0x99a;
        x022_say(0x3d,0x80);
        x022_portrait_open(0x14,0xa0,100,0x80);
        x022_portrait_set(0x14,0x1000);
        x022_say(0x3d,0x80);
        iVar2 = f_0605E480();
        x022_portrait_close(0x14);
        if (iVar2 == 0) goto LAB_0605f2e4;
        while (iVar2 = (*(code *)0x6088000)(0x14), iVar2 != 3) {
          iVar2 = x002_get_unit_record(0x14);
          iVar3 = x002_get_unit_record(0);
          iVar2 = f_06061AF4(iVar3,iVar2);
          if (iVar2 == 0) {
            x003_msg_arg_set((uint)(iVar2 == 0),5);
            (*(volatile u32 *)0x06023B04) = 0x9cb;
            x022_say(0x3d,0x80);
          }
          else {
LAB_0605f2e4:
            (*(volatile u32 *)0x06023B04) = 0x99c;
            x022_say(0x3d,0x80);
            x022_portrait_open(7,0xa0,100,0x80);
            x022_portrait_set(7,0x1000);
            x022_say(0x3d,0x80);
            iVar2 = f_0605E480();
            x022_portrait_close(7);
            if (iVar2 == 0) {
LAB_0605f37c:
              iVar2 = -1;
              x033_earlier_force();
              if ((*(volatile u8 *)0x06023A1E) != '\0') {
                (*(volatile u32 *)0x06061D04) = 0;
                x003_msg_window(0x96e,0x88,0x28,0x81);
                iVar2 = f_0605E480();
              }
              if (iVar2 == 0) {
                (*(volatile u32 *)0x06061D04) = 1;
                (*(volatile u32 *)0x06023B04) = 0x96f;
                x022_say(0x3d,0x80);
                *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 1;
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(4);
                  pcVar4 = (code *)0x602a0a8;
                }
                else {
                  pcVar4 = (code *)0x602a09c;
                }
                (*pcVar4)(0x413);
                *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 2;
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_nibble_set(0x94,0);
                  x002_force_join(0x24);
                  pcVar4 = (code *)0x602a0a8;
                }
                else {
                  x002_force_nibble_set(0x90,0);
                  x002_force_join(0x25);
                  pcVar4 = (code *)0x602a09c;
                }
                (*pcVar4)(0x412);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x405);
                *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 1;
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(6);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a0a8;
                }
                else {
                  pcVar4 = (code *)0x602a09c;
                }
                (*pcVar4)(0x423);
                (*pcVar4)(0x424);
                (*pcVar4)(0x425);
                (*pcVar4)(0x426);
                (*pcVar4)(0x427);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x45e);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0xb);
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x42e);
                (*pcVar4)(0x859);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0xb);
                  x002_flag_set(0x461);
                  x002_flag_set(0x462);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0xd);
                }
                iVar2 = x002_flag_test(0x45e);
                if (iVar2 == 0) {
                  x002_flag_clear(0x463);
                  x002_flag_clear(0x46f);
                  x002_flag_clear(0x46d);
                  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 2;
                }
                else {
                  x022_say(0x3d,0x80);
                  iVar2 = f_0605E480();
                  if (iVar2 == 0) {
                    x002_flag_set(0x463);
                    x002_flag_set(0x46f);
                    x022_say(0x3d,0x80);
                    iVar2 = f_0605E480();
                    if (iVar2 == 0) {
                      x002_force_join(0xe);
                      x002_flag_set(0x46d);
                    }
                  }
                  else {
                    x002_flag_clear(0x463);
                    x002_flag_clear(0x46f);
                    x002_flag_clear(0x46d);
                    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
                  }
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0xf);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x489);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x10);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x518);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x11);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x52d);
                *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 2;
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x18);
                  x022_say(0x3d,0x80);
                  iVar2 = f_0605E480();
                  if (iVar2 == 0) {
                    x002_force_join(0x19);
                  }
                }
                else {
                  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
                }
                iVar2 = x002_flag_test(0x405);
                if (iVar2 == 0) {
                  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
                }
                else {
                  x022_say(0x3d,0x80);
                  iVar2 = f_0605E480();
                  if (iVar2 == 0) {
                    x002_force_join(0x1a);
                  }
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x81b);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x1c);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x831);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x1e);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a0a8;
                }
                else {
                  pcVar4 = (code *)0x602a09c;
                }
                (*pcVar4)(0x88a);
                (*pcVar4)(0x88c);
                (*pcVar4)(0x88d);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_flag_clear(0x88e);
                  pcVar4 = (code *)0x602a114;
                  uVar5 = 0x21;
                }
                else {
                  uVar5 = 0x88e;
                  pcVar4 = (code *)0x602a09c;
                }
                (*pcVar4)(uVar5);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a0a8;
                }
                else {
                  pcVar4 = (code *)0x602a09c;
                }
                (*pcVar4)(0x88b);
                iVar2 = x002_flag_test(0x88a);
                if (iVar2 == 0) {
                  x022_say(0x3d,0x80);
                  iVar2 = f_0605E480();
                  if (iVar2 == 0) {
                    x002_force_join(0x22);
                  }
                }
                else {
                  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x23);
                }
                iVar2 = x002_flag_test(0x831);
                if (iVar2 == 0) {
                  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
                }
                else {
                  x022_say(0x3d,0x80);
                  iVar2 = f_0605E480();
                  if (iVar2 == 0) {
                    x002_force_join(0x26);
                  }
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x27);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x944);
                x022_say(0x3d,0x80);
                x002_flag_set(0x16f);
                *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 3;
                f_0605E5D0();
              }
              dVar6 = 0x9a8;
              (*(volatile u32 *)0x06023B04) = 0x9a8;
              x022_say(0x3d,0x80);
              goto LAB_0605fa5a;
            }
            while (iVar2 = (*(code *)0x6088000)(7), iVar2 != 3) {
              iVar2 = x002_get_unit_record(7);
              iVar3 = x002_get_unit_record(0);
              iVar2 = f_06061AF4(iVar3,iVar2);
              if (iVar2 == 0) {
                uVar7 = (uint)(iVar2 == 0);
              }
              else {
                iVar2 = x002_get_unit_record(7);
                iVar3 = x002_get_unit_record(0x14);
                iVar2 = f_06061AF4(iVar3,iVar2);
                if (iVar2 != 0) goto LAB_0605f37c;
                uVar7 = 2;
              }
              x003_msg_arg_set(uVar7,5);
              (*(volatile u32 *)0x06023B04) = 0x9cb;
              x022_say(0x3d,0x80);
            }
          }
        }
      }
      x022_portraits_close_all();
      x022_portraits_reset();
      break;
    case 1:
      (*(volatile u8 *)0x06061CFC) = (*(code *)0x6088048)(0,iVar2);
      s1st_debug_print_dec((*(volatile u8 *)0x06061CFC),10,10);
      if ((*(volatile u8 *)0x06061CFC) != 0xffffffff) {
        iVar2 = x002_chapter_file_id();
        (*(code *)0x24312a8)(iVar2,0x606325c,0,0x800);
        x003_window_palette(0x606325c);
        if (((*(volatile u8 *)0x06023A1E) != '\0') && ((*(volatile u8 *)0x060214BA) != 0)) {
          (*(code *)0x6088000)(0);
          (*(code *)0x6088000)(0x14);
          (*(code *)0x6088000)(7);
        }
        (*(volatile u8 *)0x06061CFC) = 1;
        (*(volatile u32 *)0x06061D04) = 1;
        dVar6 = 0x9b3;
        (*(volatile u32 *)0x06023B04) = 0x9b3;
        x022_say(0x3d,0x80);
LAB_0605fa5a:
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(dVar6 + 1,0x88,0x28,0x81);
switchD_0605ef50_default:
        if (*(char *)((int)(*(u32 *volatile *)0x0602A054) + 0xfd) == '\0') {
          wVar1 = 0xf5;
        }
        else {
          wVar1 = 0xf4;
        }
        s1st_sound_cmd((int)(short)wVar1);
        (*(volatile u8 *)0x060214CC) = (*(u32 *volatile *)0x0602A054)[1];
        *(undefined4 *)((*(volatile u8 *)0x0602A06C) + 4) = 999;
        s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_sound_cmd(0xf0);
        (*(code *)0x60880cc)(*(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102));
        (*(code *)0x24312a0)(0x196,0x6088000);
        s1st_fade_wait();
        f_06060464();
        return;
      }
      break;
    case 2:
    case 3:
      (*(code *)0x6088048)(0,iVar2);
      break;
    default:
      goto switchD_0605ef50_default;
    }
  } while( true );
}


#if OPT_FIX_CARRY_ITEM_SHIFT
/* FIX_CARRY_ITEM_SHIFT: the import of a finished game's carried items (the library's sc_dream_06060584 with the
 * tables starting at byte 1, so item k reads byte k; this file only, the library copy is the original's) */
ORIG(0x06060584) int f_06060584_carry(int kind)
{
    u8 *pa = (u8 *)MEM32(0x0602A390);               /* the depot, a byte per item id (S1 and S2 saves) */
    u8 *pb = (u8 *)MEM32(0x0602A39C);               /* the deals */
    s16 *list = 0, *p;
    int gold = *(int *)(MEM32(0x0602A054) + 0xc);
    int id, n, found, total, use;
    u16 *item;
    s32 (*fn)();

    if (kind == 1) {
        s1st_debug_print(0x0606055C, 0x14, 10);
        list = (s16 *)(0x06061D94 + 0x26);          /* the carry table: {item, flag, limit} until -1 */
    }
    if (kind == 2) {
        s1st_debug_print(0x06060564, 0x14, 10);
        list = (s16 *)0x06061F28;
    }
    if (list == 0) return 0;
    *pa = 0;                                        /* item 0's byte, cleared as the original did */
    *pb = 0;
    pa = pa + 1;
    pb = pb + 1;
    id = 1;
    do {
        found = 0;
        n = 0;
        p = list;
        do {
            if (*p == -1) break;
            n = n + 1;
            if (*p == id) { found = 1; break; }
            p = p + 3;
        } while (n < 0x100);
        total = *pa + *pb;
        s1st_debug_print_dec(*pa, 10, 8);
        s1st_debug_print_dec(*pb, 10, 9);
        item = (u16 *)x002_item_data(id);
        s1st_debug_print_dec(id, 10, 10);
        s1st_debug_print(0x0606056C, 10, 10);
        if (found) {
            use = total;
            if (p[2] < total) use = p[2];
            if (p[2] < 0x10) {
                s1st_debug_print_dec(use, 10, 0xb);
                s1st_debug_print(0x06060574, 10, 0xb);
                fn = (s32 (*)())0x0602A108;
            } else {
                s1st_debug_print_dec(use, 10, 0xb);
                s1st_debug_print(0x0606057C, 10, 0xb);
                fn = (s32 (*)())0x0602A0CC;
            }
            total = total - use;
            fn(p[1], use);
        } else {
            s1st_debug_print_dec(total, 10, 0xb);
        }
        if (!found || total > 0) gold = gold + (int)((u32)(total * *item * 4)) / 3;
        id = id + 1;
        *pa = 0;
        pa = pa + 1;
        *pb = 0;
        pb = pb + 1;
    } while (id < 0xff);
    if (kind == 1) {
        x002_flagbyte_set(0x6c0, gold & 0xff);
        x002_flagbyte_set(0x6c8, (gold >> 8) & 0xff);
        x002_flagbyte_set(0x6d0, (gold >> 16) & 0xff);
        x002_flagbyte_set(0x6d8, (gold >> 24) & 0xff);
    }
    if (kind == 2) {
        x002_flagbyte_set(0x9e0, gold & 0xff);
        x002_flagbyte_set(0x9e8, (gold >> 8) & 0xff);
        x002_flagbyte_set(0x9f0, (gold >> 16) & 0xff);
        x002_flagbyte_set(0x9f8, (gold >> 24) & 0xff);
    }
    *(int *)(MEM32(0x0602A054) + 0xc) = 500;
    for (id = 0x600; id < 0x67f; id++) x002_flag_clear(id);
    x002_flagbyte_set(0x180, 0);
    x002_flagbyte_set(0x188, 0);
    x002_flagbyte_set(400, 0);
    x002_flagbyte_set(0x198, 0);
    x002_flagbyte_set(0x1a0, 0);
    x002_flagbyte_set(0x1a8, 0);
    x002_flagbyte_set(0x1b0, 0);
    x002_flagbyte_set(0x1b8, 0);
    return 0;
}
#endif
