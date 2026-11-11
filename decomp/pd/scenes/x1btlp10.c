/* X1BTLP10.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define f_0605F87C ((s32 (*)())FN(0x0605F87C))
#define f_06060F30 ((s32 (*)())FN(0x06060F30))
#define f_06061040 ((s32 (*)())FN(0x06061040))
undefined4 f_0605E8B0(void);
undefined4 f_06060C88(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5);

ORIG(0x0605E8B0) undefined4 f_0605E8B0(void)
{
  int iVar1;
  
  s1st_DEC0(0x100000);
  iVar1 = f_0605F87C(0x2000);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x006_light_tint(-4,-5,-4);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  iVar1 = x007_unit_obj(0x80);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x80);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x80);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  return 0;
}

ORIG(0x06060C88) undefined4 f_06060C88(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,060700D8=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,060700D8=4,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  u32 pipe_frame[85];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  short sVar4;
  int iVar2;
  int iVar3;
  code *pcVar5;
  undefined2 uVar6;
  dword dVar7;
  int iVar8;
  int iVar9;
  int a0;
  
  a0 = (int)param_1;
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  (*(int *)((u8 *)pipe_frame + 0x128)) = param_3;
  sVar4 = f_06060F30(a0,((short *)((u8 *)pipe_frame + 0x0)),0);
  iVar9 = (int)sVar4;
  sVar4 = f_06061040(a0,((undefined2 *)((u8 *)pipe_frame + 0x94)),0);
  iVar8 = (int)sVar4;
  if ((iVar9 == 0) && (iVar8 == 0)) {
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    iVar8 = x002_flag_test(0x11e);
    if (iVar8 == 0) {
      return 1;
    }
    iVar8 = s1st_text_cell_addr(10,10);
    dVar7 = 0x6060c84;
    pcVar5 = (code *)FN1ST(0x0600D298);
    goto LAB_06060d06;
  }
  if (iVar8 == 0) {
LAB_06060d24:
    bVar1 = true;
  }
  else {
    iVar2 = s1st_rand_n(4);
    bVar1 = false;
    if (iVar2 != 0) goto LAB_06060d24;
  }
  if (!bVar1) {
    iVar8 = s1st_rand_n(iVar8);
    uVar6 = ((undefined2 *)((u8 *)pipe_frame + 0x94))[iVar8];
    *param_4 = 0;
    param_4[3] = 1;
    param_4[4] = uVar6;
    param_4[5] = 0xffff;
    return 1;
  }
  s1st_rand_n(2);
  iVar8 = s1st_rand_n(iVar9);
  iVar2 = (int)((short *)((u8 *)pipe_frame + 0x0))[iVar8];
  *param_4 = 1;
  iVar8 = s1st_rand_n(5);
  sVar4 = (short)iVar8;
  if ((sVar4 == 0) || (sVar4 == 4)) {
    iVar8 = x002_get_unit_record(a0);
    iVar9 = x002_spell_data(3);
    if (*(byte *)(iVar8 + 0x84) < *(byte *)(iVar9 + 0x12)) goto LAB_06060e72;
    param_4[1] = 3;
    uVar6 = 4;
LAB_06060e7e:
    param_4[2] = uVar6;
  }
  else {
    if (sVar4 != 2) {
LAB_06060e72:
      param_4[1] = 0x25;
      uVar6 = 2;
      goto LAB_06060e7e;
    }
    param_4[1] = 0xd;
    param_4[2] = 3;
    iVar8 = 0;
    iVar2 = -1;
    if (0 < iVar9) {
      do {
        iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar8]);
        if (*(char *)(iVar3 + 0x9f) == '\0') {
          iVar2 = (int)((short *)((u8 *)pipe_frame + 0x0))[iVar8];
          break;
        }
        iVar8 = (int)(short)((short)iVar8 + 1);
      } while (iVar8 < iVar9);
    }
    iVar8 = x002_get_unit_record(a0);
    iVar3 = x002_spell_data(0xd);
    if (*(byte *)(iVar8 + 0x84) < *(byte *)(iVar3 + 0xe)) {
      iVar2 = -1;
    }
    if (iVar2 == -1) {
      iVar8 = s1st_rand_n(iVar9);
      iVar2 = (int)((short *)((u8 *)pipe_frame + 0x0))[iVar8];
      iVar8 = s1st_rand_n(2);
      if (iVar8 != 0) {
        iVar8 = x002_get_unit_record(a0);
        iVar9 = x002_spell_data(3);
        if (*(byte *)(iVar9 + 0x12) <= *(byte *)(iVar8 + 0x84)) {
          param_4[1] = 3;
          uVar6 = 4;
          goto LAB_06060e7e;
        }
      }
      goto LAB_06060e72;
    }
  }
  iVar8 = x012_list_spell_targets
                    (iVar2,(int)(short)param_4[1],(int)(short)param_4[2],(int)(param_4 + 4),(*(int *)((u8 *)pipe_frame + 0x128))
                    );
  param_4[3] = (short)iVar8;
  iVar8 = x002_flag_test(0x11e);
  if (iVar8 == 0) {
    return 1;
  }
  iVar8 = s1st_text_cell_addr(10,10);
  pcVar5 = (code *)FN1ST(0x0600D2B4);
  dVar7 = (dword)(short)param_4[3];
LAB_06060d06:
  (*pcVar5)(dVar7,iVar8);
  s1st_wait_frames(10);
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_0605E94C ((s32 (*)())FN(0x0605E94C))
#define f_0606025C ((s32 (*)())FN(0x0606025C))
#define f_0606059C ((s32 (*)())FN(0x0606059C))
#define f_06060900 ((s32 (*)())FN(0x06060900))
#define f_060609B0 ((s32 (*)())FN(0x060609B0))
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E2D8(void);

ORIG(0x0605E2D8) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E2D8(void)
{
  /* funcdiff: --args 0,0,0,0;1,0,0,0 --stub 06070468=0,0605E94C=0,06070060=0,060701A4=0,06070210=0,06070294=0x06020000,06070150=0x06020000,0607024C=0,0605F87C=0x06020000,06070000=0,06070354=0,0606025C=0,06060900=0,0606059C=0,060609B0=0,0607015C=0,060701B0=0,0607018C=0,06070198=0,0602A33C=0,0602A30C=0,0602B044=0,02431280=0,06074BF8=0,0602A530=0 --nargs 060701A4=3,06070210=2,06070294=0,06070150=1,0607024C=2,06070000=1,06070354=3,0607015C=3,060701B0=2,0607018C=3,06070198=1,06070060=1,0605F87C=1,0606025C=4,06060900=4,0606059C=4,060609B0=1,0605E94C=1,0602A33C=0,0602A30C=1 */
  /* the callees run X012/X022 code on a battle state's junk (they call back scene tasks and wander); stubbed they return at once, their calls stay compared; the counts are the engine functions' real arities (actor_set_pos 3, actor_turn_to 2, camera_obj 0, actor_get 1, camera_follow 2, wait 1, fade_color 3, ...), the rest of the call list and args are compared */
  byte bVar1;
  undefined2 *puVar2;
  int iVar3;
  uint uVar4;
  word wVar5;
  int iVar6;
  int iVar7;
  int a0;
  
  a0 = 0;
  iVar3 = s1st_rand_n(100);
  iVar6 = 0x19;
  if (0x31 < iVar3) {
    iVar6 = 0x25;
  }
  s1st_sound_cmd(iVar6);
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
    goto switchD_0605e31c_default;
  }
  x002_flagbyte_set(0xce0,iVar3);
switchD_0605e31c_default:
  (*(code *)0x2431290)(0x19a,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
  if (bVar1 == 2) {
    a0 = 0x14;
    f_0605E94C(0x14);
    x012_battle_deploy(0x6061d08);
  }
  else if (bVar1 < 3) {
    if (bVar1 != 1) goto LAB_0605e434;
    a0 = 0;
    f_0605E94C(0);
    x012_battle_deploy(0x6061cd8);
  }
  else {
    if (bVar1 != 3) goto LAB_0605e434;
    a0 = 7;
    f_0605E94C(7);
    x012_battle_deploy(0x6061d38);
  }
LAB_0605e434:
  x012_ai_strategy_item(a0,0x1300000,0x1b00000);
  iVar6 = 0;
  iVar3 = a0;
  x012_unit_slot_param(a0,iVar6);
  iVar3 = x012_occ_build(iVar3,iVar6);
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  x012_unit_path_to(a0);
  iVar3 = s1st_rand_n(100);
  if (iVar3 < 0x32) {
    wVar5 = 0x7a2e;
  }
  else {
    iVar3 = s1st_rand_n(100);
    wVar5 = 0;
    if (iVar3 < 0x32) {
      wVar5 = 0x85d2;
    }
  }
  (*(s16 *volatile *)0x0603CA80)[1] = wVar5;
  iVar3 = 0;
  *(*(u16 *volatile *)0x0603CA20) = *(*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x012_ai_strategy_magic(a0,0);
  iVar3 = x012_unit_path_to(a0);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = f_0605F87C(0x2000);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x28);
  s1st_sound_cmd(0x221);
  (*(volatile u32 *)0x06023AF4) = 3;
  x012_unit_clear_status(0xff,0xff,0xff);
  s1st_fade_wait();
  f_0606025C(0x28,0x2e,8,0x2e,3,4);
  f_06060900(0x28,0x2e,8,0x2e,3,4);
  f_0606059C(0x28,0x2e,8,0x2e,3,4);
  f_060609B0(0x6061d68);
  s1st_wait_frames(3);
  (*(volatile u32 *)0x06023AF4) = 10;
  iVar6 = 0;
  iVar3 = 0;
  x012_unit_clear_status(0,0,0);
  iVar7 = 1;
  do {
    uVar4 = 0x1fU - iVar7 & 0x1f;
    (*(volatile u16 *)0x06061D6C) = (ushort)(uVar4 << 10) | (ushort)(uVar4 << 5) | (ushort)uVar4;
    (*(volatile u16 *)0x06061D6E) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D70) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D72) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D78) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D7A) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D7C) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D7E) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D84) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D86) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D88) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D8A) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D90) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D92) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D94) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D96) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D9C) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061D9E) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DA0) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DA2) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DA8) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DAA) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DAC) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DAE) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DB4) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DB6) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DB8) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DBA) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DC0) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DC2) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DC4) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DC6) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DCC) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DCE) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DD0) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DD2) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DD8) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DDA) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DDC) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DDE) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DE4) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DE6) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DE8) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DEA) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DF0) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DF2) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DF4) = (*(volatile u16 *)0x06061D6C);
    (*(volatile u16 *)0x06061DF6) = (*(volatile u16 *)0x06061D6C);
    f_060609B0(0x6061d68);
    s1st_wait_frames(2);
    puVar2 = (*(s16 *volatile *)0x0603CA80);
    iVar7 = iVar7 + 1;
  } while (iVar7 < 0xe);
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
  s1st_debug_print(0x605e2c8,0x13,0x13);
  x002_cutscene_end();
  x002_force_heal(-1);
  return 0;
}

