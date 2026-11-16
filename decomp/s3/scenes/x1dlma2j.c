/* X1DLMA2J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x06061D72) const u8 hqb_who_06061D70[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-03: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"

/* the records question (the bookcase's front): lib_scnpipe.c's sc_dlma2j_0605E06C (X1DLMA2J and X1DLMA_J share it) as
 * this file's own function, so that the switch's check is in the file's C (a library may not test a switch) */
ORIG(0x0605E06C) void dlma2j_records(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9d3;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(gh_code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    s1st_file_load(0x300,0x200000);
    s1st_file_load(0x1da,0x6078000);
    s1st_load_wait();
    x033_new_game();
    x002_scene_load_files(0x5d);
    s1st_load_wait();
  }
  else {
    ((s32 (*)())FN1ST(0x06011F7C))();
  }
  x002_cutscene_end();
  return;
}
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E3CC ((s32 (*)())FN(0x0605E3CC))
#define f_0605E574 ((s32 (*)())FN(0x0605E574))
#define f_0605E694 ((s32 (*)())FN(0x0605E694))
void f_0605E148(void);
void f_0605E1F4(void);
undefined4 f_0605E29C(void);

ORIG(0x0605E148) void f_0605E148(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x2d,7);
  (*(volatile u32 *)0x06023B04) = 0x9d5;
  iVar1 = f_0605E694(3);
  x003_msg_arg_set(iVar1,5);
  x022_say_keep(0x2d,0x80);
  x022_say_keep(0x2d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d4;
    x022_say_keep(0x2d,0x80);
  }
  else {
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    x022_say(0x2d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1F4) void f_0605E1F4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d4;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605E574(0x3d,0x9c0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06061D30);
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E29C) undefined4 f_0605E29C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_flag_set(0x201);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 10) {
    iVar1 = x002_flag_test(0xca1);
    if (iVar1 == 1) {
      f_0605E3CC(0x6061b38,1);
      x022_actor_set_pos(0x13,0x10000000,0x10000000);
      x022_actor_set_pos(10,0x10000000,0x10000000);
    }
  }
  x022_set_talk(0x6061d70);
  (*(volatile u32 *)0x06061D30) = 0x9c0;
  x002_cutscene_end();
  return 0;
}

