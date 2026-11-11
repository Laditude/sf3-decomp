/* X1BTLP02.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_0605E73C ((s32 (*)())FN(0x0605E73C))
#define f_0605F66C ((s32 (*)())FN(0x0605F66C))
#define f_0606004C ((s32 (*)())FN(0x0606004C))
#define f_0606038C ((s32 (*)())FN(0x0606038C))
#define f_060606F0 ((s32 (*)())FN(0x060606F0))
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E28C(void);
undefined4 f_0605E5C4(void);
undefined4 f_0605E678(void);
undefined4 f_060609BC(short param_1);

ORIG(0x0605E28C) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E28C(void)
{
  byte bVar1;
  undefined2 *puVar2;
  int iVar3;
  word wVar4;
  int iVar5;
  int a0;
  
  a0 = 0;
  iVar3 = s1st_rand_n(100);
  iVar5 = 0x19;
  if (0x31 < iVar3) {
    iVar5 = 0x25;
  }
  s1st_sound_cmd(iVar5);
  iVar3 = x002_flagbyte_get(0xce0);
  switch(iVar3) {
  case 1:
    iVar3 = 2;
    break;
  case 2:
    iVar3 = 3;
    break;
  case 3:
    iVar3 = 4;
    break;
  case 4:
    iVar3 = 5;
    break;
  case 5:
    iVar3 = 6;
    break;
  case 6:
    iVar3 = 7;
    break;
  case 7:
    iVar3 = 8;
    break;
  case 8:
    iVar3 = 9;
    break;
  case 9:
    iVar3 = 10;
    break;
  case 10:
    iVar3 = 0;
    break;
  default:
    goto switchD_0605e2d2_default;
  }
  x002_flagbyte_set(0xce0,iVar3);
switchD_0605e2d2_default:
  (*(code *)0x2431290)(0x19a,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
  /* each branch its own deployment table (the original's r4 at the shared call 0x0605E3E6; 11 Nov 2026: the draft
   * had the last branch's for all three, as X1BTLP03's library copy has them apart) */
  if (bVar1 == 2) {
    a0 = 0x14;
    f_0605E73C(0x14);
    x022_cutscene_start(0x06061AFC);
  }
  else if (bVar1 < 3) {
    if (bVar1 != 1) goto LAB_0605e3ec;
    a0 = 0;
    f_0605E73C(0);
    x022_cutscene_start(0x06061ACC);
  }
  else {
    if (bVar1 != 3) goto LAB_0605e3ec;
    a0 = 7;
    f_0605E73C(7);
    x022_cutscene_start(0x06061B2C);
  }
LAB_0605e3ec:
  x012_ai_strategy_item(a0,0x1300000,0x1b00000);
  iVar5 = 0;
  iVar3 = a0;
  x012_unit_slot_param(a0,0x0);
  iVar3 = x012_occ_build(iVar3,iVar5);
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  x012_unit_path_to(a0);
  iVar3 = s1st_rand_n(100);
  if (iVar3 < 0x32) {
    wVar4 = 0x7a2e;
  }
  else {
    iVar3 = s1st_rand_n(100);
    wVar4 = 0;
    if (iVar3 < 0x32) {
      wVar4 = 0x85d2;
    }
  }
  (*(s16 *volatile *)0x0603CA80)[1] = wVar4;
  iVar3 = 0;
  *(*(u16 *volatile *)0x0603CA20) = *(*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x012_ai_strategy_magic(a0,0);
  iVar3 = x012_unit_path_to(a0);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = f_0605F66C(0x2000);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0xc00;
  puVar2[1] = 0;
  x012_cost_fill(0x28);
  x012_unit_path_to_partial(a0,0x20000,0x10000);
  x012_e36(a0,2);
  x012_AI(a0,0x1300000,0x2900000);
  x012_unit_slot_flags(a0);
  x012_e36(a0,1);
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0x28;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x28);
  s1st_fade_wait();
  x002_cutscene_end();
  x002_force_heal(-1);
  return 0;
}

ORIG(0x0605E5C4) undefined4 f_0605E5C4(void)
{
  int iVar1;
  
  iVar1 = f_0605F66C(0x2000);
  s1st_debug_print_dec((int)*(undefined1 *)(iVar1 + 0x5c),0x13,0x13);
  return 0;
}

ORIG(0x0605E678) undefined4 f_0605E678(void)
{
  int iVar1;
  
  iVar1 = f_0605F66C(0x2000);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_DEC0(0x100000);
  x006_light_tint(-4,-7,-7);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  f_0606004C(0x28,0x2e,8,0x2e,3,4);
  f_060606F0(0x28,0x2e,8,0x2e,3,4);
  f_0606038C(0x28,0x2e,8,0x2e,3,4);
  x006_invalidate_stream();
  x006_rebuild_blocks();
  return 0;
}

ORIG(0x060609BC) undefined4 f_060609BC(short param_1)
{
  int iVar1;
  int iVar2;
  
  if (((int)param_1 - 0x87U & 0xffff) < 2) {
    iVar1 = x002_get_unit_record((int)param_1);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      return 0;
    }
    iVar1 = 0;
    do {
      iVar2 = x002_get_unit_record(iVar1 + 0x80);
      if (*(short *)(iVar2 + 0x82) != *(short *)(iVar2 + 0x10)) {
        return 1;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 3);
  }
  return 0;
}

