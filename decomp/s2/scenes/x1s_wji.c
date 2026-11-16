/* X1S_WJI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY (Definitive S2: OPT_SCENARIO_BANKS): the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
/* the bookcase's talk entries without their facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x0605FA4E) const u8 hqb_who_0605FA4C[2] = HQB_WHO_BYTES;
DATA_AT(0x0605FAA2) const u8 hqb_who_0605FAA0[2] = HQB_WHO_BYTES;
DATA_AT(0x0605FB0E) const u8 hqb_who_0605FB0C[2] = HQB_WHO_BYTES;
DATA_AT(0x0605FB7A) const u8 hqb_who_0605FB78[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"

/* the records question (the bookcase's front): lib_scnpipe_s2.c's s2_blanji_0605E06C (X1BLANJI and X1S_WJI share it)
 * as this file's own function, so that the switch's check is in the file's C (a library may not test a switch) */
ORIG(0x0605E06C) void x1s_wji_records(void)
{
  int iVar1;

#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  bank_s2_file_load(0x2ea,0);
  bank_s2_file_load(0x176,0);
  (*(volatile u32 *)0x06023B04) = 0x990;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(gh_code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    bank_s2_file_load(0x2ea,0x200000);
    bank_s2_file_load(0x176,0x6078000);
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
#define f_0605E324 ((s32 (*)())FN(0x0605E324))
#define f_0605E59C ((s32 (*)())FN(0x0605E59C))
void f_0605E148(void);
undefined4 f_0605E238(void);

ORIG(0x0605E148) void f_0605E148(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x991;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605E59C(0x3d,0x97e);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x0605FA24);
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E238) undefined4 f_0605E238(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605E324(0x605f85c);
  iVar1 = x002_flag_test(0x801);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x800);
    if (iVar1 == 0) {
      x022_set_talk(0x605fa4c);
      (*(volatile u32 *)0x0605FA24) = 0x966;
    }
    else {
      x022_set_talk(0x605faa0);
      (*(volatile u32 *)0x0605FA24) = 0x968;
    }
  }
  else {
    iVar1 = x002_flag_test(0x843);
    if (iVar1 == 0) {
      x022_set_talk(0x605fb0c);
      (*(volatile u32 *)0x0605FA24) = 0x96a;
    }
    else {
      x022_set_talk(0x605fb78);
      (*(volatile u32 *)0x0605FA24) = 0x96e;
    }
  }
  x002_cutscene_end();
  return 0;
}

