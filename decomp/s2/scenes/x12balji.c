/* X12BALJI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY (Definitive S2: OPT_SCENARIO_BANKS): the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
/* the bookcase's talk entries without their facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x0605F9AE) const u8 hqb_who_0605F9AC[2] = HQB_WHO_BYTES;
DATA_AT(0x0605FA1A) const u8 hqb_who_0605FA18[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define f_0605E2C4 ((s32 (*)())FN(0x0605E2C4))
#define f_0605E53C ((s32 (*)())FN(0x0605E53C))
void f_0605E06C(void);
void f_0605E14C(void);
void f_0605E1D8(void);
undefined4 f_0605E224(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  bank_s2_file_load(0x2ea,0);
  bank_s2_file_load(0x176,0);
  (*(volatile u32 *)0x06023B04) = 0xa71;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(code *)0x606809c)(0);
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
    s1st_load_flush();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E14C) void f_0605E14C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0x14);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d8;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605E53C(0x3d,0xa5f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x0605F990);
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1D8) void f_0605E1D8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xfff);
  if (((iVar1 == 0) && (iVar1 = x002_flag_test(0xfff), iVar1 == 0)) &&
     (iVar1 = x002_flag_test(0xfff), iVar1 != 0)) {
    x002_flag_test(0x831);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E224) undefined4 f_0605E224(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605E2C4(0x605f7c8);
  iVar1 = x002_flag_test(0x284);
  if (iVar1 == 0) {
    x022_set_talk(0x605f9ac);
    (*(volatile u32 *)0x0605F990) = 0x966;
  }
  else {
    x022_set_talk(0x605fa18);
    (*(volatile u32 *)0x0605F990) = 0x96c;
  }
  x002_cutscene_end();
  return 0;
}

