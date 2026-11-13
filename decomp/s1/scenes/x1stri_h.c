/* X1STRI_H.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"

/* option FIX_STORICH_CHICKEN (options.h), its Benetram clause: the visit's cutscene cast (flag 0x390, battle 16 won),
 * 0x0605F9F4, places actor 61 (the advisor's seat, Benetram's own spot, angle and script, as the header does) with sprite
 * 0x7F, the vagabond; his own is 0x4C. Only the cast's first code word (s16) is written, here, data and no function's
 * text */
#if OPT_FIX_STORICH_CHICKEN
DATA_AT(0x0605F9F4) const u8 x1stri_h_benetram[2] = { 0x00, 0x4C };
#endif
#define f_0605E490 ((s32 (*)())FN(0x0605E490))
#define f_0605E710 ((s32 (*)())FN(0x0605E710))
#define f_0605E858 ((s32 (*)())FN(0x0605E858))
int f_0605E090(void);
void f_0605E1D0(word param_1,int param_2,int param_3);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E224(void);
undefined4 f_0605E328(void);
undefined4 f_0605E378(void);
undefined4 f_0605E3C8(void);
void f_0605E424(void);
void f_0605E44C(void);

ORIG(0x0605E090) int f_0605E090(void)
{
  int iVar1;
  int iVar2;
  
  x002_cutscene_begin();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    x022_actors_face_each_other(1,0);
    iVar1 = f_0605E858(1,0xa08);
    iVar2 = (*(volatile u32 *)0x06023B04);
    if (iVar1 != 0) goto LAB_0605e0f6;
    iVar1 = 1;
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x0605FC4C);
  }
  else {
    x022_actors_face_each_other(0x3d,0);
    iVar1 = f_0605E858(0x3d,0x9f6);
    iVar2 = (*(volatile u32 *)0x06023B04);
    if (iVar1 != 0) goto LAB_0605e0f6;
    iVar1 = 0x3d;
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x0605FC4C);
  }
  (*(volatile u32 *)0x0605FC4C) = (*(volatile u32 *)0x06023B04);
  if ((*(volatile u32 *)0x06023B04) != 0) {
    x022_say(iVar1,0x80);
    iVar2 = (*(volatile u32 *)0x06023B04);
  }
LAB_0605e0f6:
  (*(volatile u32 *)0x06023B04) = iVar2;
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E1D0) void f_0605E1D0(word param_1,int param_2,int param_3)
{
  int iVar1;
  
  if ((param_1 == 0xe1) && (iVar1 = x002_flag_test(0x45e), iVar1 != 0)) {
    f_0605E490();
    x002_remove_item(param_2,param_3);
    x002_flag_set(0x46f);
  }
  return;
}

ORIG(0x0605E224) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E224(void)
{
  int iVar1;
  uint uVar2;
  code *pcVar3;
  
  x002_cutscene_begin();
  /* S1's own order (12 Nov 2026: the patch wizard's "Storich Chicken Fix", which swapped these two tests, taken out of
   * the port): the Chicken (actor 62, sprite 0x59) is sent off the map while flag 0x45e (the Chicken follows) is clear,
   * and THEN a visit with flag 0x390 set starts its cutscene cast (0x605F9F4), which replaces the room's people with
   * its own, the Chicken again at (880, 1040): so it stands in the HQ unearned. The other HQs' entries (X1JIN01,
   * X1OBAJIN) start the cast first and hide after, as the option does here (option FIX_STORICH_CHICKEN) */
  if (OPT_FIX_STORICH_CHICKEN) {
    iVar1 = x002_flag_test(0x390);
    if (iVar1 != 0) {
      x022_cutscene_start(0x605f9f4);
    }
  }
  iVar1 = x002_flag_test(0x45e);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  if (!OPT_FIX_STORICH_CHICKEN) {
    iVar1 = x002_flag_test(0x390);
    if (iVar1 != 0) {
      x022_cutscene_start(0x605f9f4);
    }
  }
  f_0605E710(0x605fa54);
  (*(volatile u32 *)0x06023AA4) = 0x605fa54;
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    pcVar3 = (code *)FN(0x0605E328);
    break;
  case 2:
    pcVar3 = (code *)FN(0x0605E378);
    break;
  case 3:
    pcVar3 = (code *)FN(0x0605E3C8);
    break;
  case 4:
    pcVar3 = (code *)FN(0x0605E424);
    break;
  case 5:
    pcVar3 = (code *)FN(0x0605E44C);
    break;
  default:
    goto switchD_0605e27a_default;
  }
  (*pcVar3)();
switchD_0605e27a_default:
  uVar2 = x002_force_nibble_get(0x38);
  if ((uVar2 & 7) != 0) {
    x022_actor_set_anim(0xe,2);
    x022_actor_run_script(0xe,0x605f8bc);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E328) undefined4 f_0605E328(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x402);
  if (iVar1 == 0) {
    uVar2 = x022_set_talk(0x605fc60);
    (*(volatile u32 *)0x0605FC4C) = 0x966;
  }
  else {
    uVar2 = x022_set_talk(0x605fccc);
    (*(volatile u32 *)0x0605FC4C) = 0x96b;
  }
  return uVar2;
}

ORIG(0x0605E378) undefined4 f_0605E378(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x41c);
  if (iVar1 == 0) {
    uVar2 = x022_set_talk(0x605fd44);
    (*(volatile u32 *)0x0605FC4C) = 0x982;
  }
  else {
    uVar2 = x022_set_talk(0x605fdb0);
    (*(volatile u32 *)0x0605FC4C) = 0x992;
  }
  return uVar2;
}

ORIG(0x0605E3C8) undefined4 f_0605E3C8(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x464);
  if (iVar1 == 0) {
    uVar2 = x022_set_talk(0x605fe1c);
    (*(volatile u32 *)0x0605FC4C) = 0x997;
  }
  else {
    uVar2 = x022_set_talk(0x605fee8);
    (*(volatile u32 *)0x0605FC4C) = 0x9a4;
    (*(volatile u32 *)0x0605FC50) = 0x9b1;
  }
  return uVar2;
}

ORIG(0x0605E424) void f_0605E424(void)
{
  undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())x022_set_talk)(0x605ffe4);
  (*(volatile u32 *)0x0605FC4C) = 0x9cc;
  return;
}

ORIG(0x0605E44C) void f_0605E44C(void)
{
  undefined4 pipe_r0;
  
  x022_set_talk(0x60600b0);
  (*(volatile u32 *)0x0605FC4C) = 0x9d8;
  (*(volatile u32 *)0x0605FC50) = 0x9e4;
  pipe_r0 = ((s32 (*)())x022_actor_set_pos)(0x3d,0x10000000,0x10000000);
  return;
}

