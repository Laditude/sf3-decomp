/* X1JIN01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"

/* option FIX_STORICH_CHICKEN (options.h), its Benetram clause: the visit's cutscene cast (flag 0x390, battle 16 won),
 * 0x0605F4BC, places actor 61 (the advisor's seat, Benetram's own spot, angle and script, as the header does) with sprite
 * 0x7F, the vagabond; his own is 0x4C. Only the cast's first code word (s16) is written, here, data and no function's
 * text */
#if OPT_FIX_STORICH_CHICKEN
DATA_AT(0x0605F4BC) const u8 x1jin01_benetram[2] = { 0x00, 0x4C };
#endif
#define f_0605E22C ((s32 (*)())FN(0x0605E22C))
int f_0605E084(void);
undefined4 f_0605E0E4(void);
int f_0605E374(int param_1,int param_2);

ORIG(0x0605E084) int f_0605E084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0);
  iVar1 = f_0605E374(0x3d,0x9c1);
  if ((iVar1 == 0) && ((*(volatile u32 *)0x0605F7D4) != 0)) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x0605F7D4);
    x022_say(0x3d,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0E4) undefined4 f_0605E0E4(void)
{
  int iVar1;
  uint uVar2;
  dword a0;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x390);
  if (iVar1 != 0) {
    x022_cutscene_start(0x605f4bc);
  }
  iVar1 = x002_flag_test(0x45e);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x382);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  }
  f_0605E22C(0x605f504);
  (*(volatile u32 *)0x06023AA4) = 0x605f504;
  uVar2 = x002_force_nibble_get(0x38);
  if ((uVar2 & 7) != 0) {
    x022_actor_set_anim(0xe,2);
    x022_actor_run_script(0xe,0x605f39c);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    iVar1 = x002_flag_test(0x382);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x433);
      if (iVar1 == 0) {
        a0 = 0x605f6fc;
      }
      else {
        a0 = 0x605f738;
      }
      x022_set_talk(a0);
    }
    else {
      x022_set_talk(0x605f780);
      (*(volatile u32 *)0x0605F7D4) = 0x9b0;
    }
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E374) int f_0605E374(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s1_file_load_wait(0x15f,0x6078000);
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  iVar1 = 10;
  s1st_debug_print(0x605e36c,10,0xf);
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x9ba);
      break;
    case 2:
      bank_s1_zero(param_2 + 6,0x9ba);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s1_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}

