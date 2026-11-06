/* X1BTL208.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_0607045c ((s32 (*)())0x0607045C)
#define f_06061318 ((s32 (*)())0x06061318)
void f_0605E1EC(undefined4 param_1,int param_2,int param_3,int param_4);
undefined4 f_0605E28C(undefined4 param_1);
undefined4 f_0605E29C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E344(void);
undefined4 f_0605E388(void);
undefined4 f_0605E3C4(void);
undefined4 f_0605E408(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E480(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_06060BC8(short param_1,int param_2,int param_3,undefined2 *param_4,undefined2 *param_5);
undefined4 f_06060F20(short param_1);
undefined4 f_060610C8(void);

ORIG(0x0605E1EC) void f_0605E1EC(undefined4 param_1,int param_2,int param_3,int param_4)
{
  bool bVar1;
  int iVar2;
  byte bVar3;
  int a0;
  int iVar4;
  int iVar5;
  byte *pbVar6;
  int iVar7;
  int unaff_r14;
  int in_pr;
  
  iVar7 = 0;
  iVar2 = x012_region_triggers_round();
  bVar1 = false;
  iVar5 = 0;
  pbVar6 = (byte *)(iVar2 + 0x5c);
  do {
    if (iVar5 == 5) {
      iVar7 = 7;
    }
    iVar4 = 0;
    iVar2 = iVar5 * 2 + iVar7 + 4;
    if (0 < iVar2) {
      do {
        a0 = 1;
        if (bVar1) {
          bVar3 = *pbVar6 & 0xfe;
        }
        else {
          a0 = 6 - iVar5;
          bVar3 = *pbVar6 | 1;
        }
        *pbVar6 = bVar3;
        x012_cost_fill(a0,param_2,param_3,param_4,in_pr,unaff_r14);
        iVar4 = iVar4 + 1;
        bVar1 = (bool)(bVar1 ^ 1);
      } while (iVar4 < iVar2);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 6);
  return;
}

ORIG(0x0605E28C) undefined4 f_0605E28C(undefined4 param_1)
{
  (*(volatile u32 *)0x06065364) = param_1;
  return 0;
}

ORIG(0x0605E29C) undefined4 f_0605E29C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int unaff_r8;
  int in_pr;
  
  iVar1 = x002_flag_test(0x842);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x1c);
    if ((*(short *)(iVar1 + 0x82) < 1) &&
       (iVar1 = x002_get_unit_record(0x1c), *(char *)(iVar1 + 0x99) != '\0')) {
      x002_cutscene_begin();
      x012_ai_strategy_magic(0x1c,1,param_3,param_4,in_pr,unaff_r8);
      x012_cell_taken(0x80000,0x20,param_3,param_4);
      x012_occ_clear();
      (*(volatile u32 *)0x06023B04) = 0x9c0;
      x012_e19(0x1c,0x80,param_3,param_4);
      x002_cutscene_end();
      x002_flag_set(0x280);
    }
  }
  return 0;
}

ORIG(0x0605E344) undefined4 f_0605E344(void)
{
  x002_flag_set(0x282);
  (*(volatile u32 *)0x06065364) = 0x14;
  ((s32 (*)())f_0605E480)();
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12) = 3;
  x002_force_nibble_set(0x6c,2);
  return 0;
}

ORIG(0x0605E388) undefined4 f_0605E388(void)
{
  x002_force_set(0x1c,0);
  x002_flag_clear(0x841);
  x002_flag_clear(0x842);
  x002_force_nibble_set(0x6c,2);
  return 0;
}

ORIG(0x0605E3C4) undefined4 f_0605E3C4(void)
{
  x002_force_set(0x1c,0);
  x002_flag_clear(0x841);
  x002_flag_clear(0x842);
  x002_force_nibble_set(0x6c,2);
  return 0;
}

ORIG(0x0605E408) undefined4 f_0605E408(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x280);
  if ((iVar1 == 1) || (iVar1 = x002_flag_test(0x842), iVar1 == 1)) {
    (*(volatile u32 *)0x06023B04) = 0x9c3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9c2;
  }
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E480) void f_0605E480(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  code *pcVar2;
  int unaff_r12;
  int in_pr;
  
  iVar1 = x002_flag_test(0x280);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x842), iVar1 == 0)) {
    iVar1 = x002_get_unit_record(0x1c);
    *(undefined1 *)(iVar1 + 0x96) = 1;
    *(undefined1 *)(iVar1 + 0x97) = 0;
    x002_cutscene_begin();
    x012_ai_strategy_magic(0x1c,1,param_3,param_4,in_pr,unaff_r12);
    x012_cell_taken(0x80000,0x30,param_3,param_4);
    x012_occ_clear();
    iVar1 = (*(volatile u32 *)0x06065364);
    x012_unit_set_trigger_mask(0x1c,(*(volatile u32 *)0x06065364));
    x012_cost_fill(0x14,iVar1,param_3,param_4,in_pr,unaff_r12);
    (*(volatile u32 *)0x06023B04) = 0x9b7;
    x012_e19(0x1c,0x80,param_3,param_4);
    x012_e19(0x3c,0x80,param_3,param_4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x1c);
    x012_cost_fill(0x18,iVar1,param_3,param_4,in_pr,unaff_r12);
    x012_list_spell_targets(0x1c,0x80,param_3,param_4,in_pr);
    iVar1 = FUN_0607045c(0xffffffff,0);
    if (iVar1 == 0) {
      x012_e19(0x14,0x80,param_3,param_4);
      x012_e19(0x1c,0x80,param_3,param_4);
      pcVar2 = (code *)0x602a09c;
    }
    else {
      x012_e19(0x14,0x80,param_3,param_4);
      (*(volatile u32 *)0x06023B04) = 0x9bc;
      x012_e19(0x1c,0x80,param_3,param_4);
      pcVar2 = (code *)0x602a0a8;
    }
    (*pcVar2)(0x841);
    iVar1 = 3;
    x012_e36(0x1c,3);
    x012_unit_set_ai_mode(0x1c,iVar1);
    (*(volatile u32 *)0x06023B04) = 0x9bd;
    x012_e19(0x1c,0x80,param_3,param_4);
    x012_map_terrain(0x1c,0x101,param_3);
    s1st_jingle_wait();
    iVar1 = x002_get_unit_record(0x1c);
    *(undefined1 *)(iVar1 + 0x96) = 0;
    iVar1 = x002_flag_test(0x282);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x9bf;
      x012_e19(0x1c,0x80,param_3,param_4);
    }
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x842);
  }
  return;
}

ORIG(0x06060BC8) undefined4 f_06060BC8(short param_1,int param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  int iVar1;
  short sVar2;
  code *pcVar3;
  undefined1 uVar4;
  int a0;
  uint uVar5;
  
  a0 = (int)param_1;
  iVar1 = x012_e41((s16)(a0));
  uVar5 = (uint)(short)iVar1;
  if (a0 == 0x8b) {
    iVar1 = x002_get_unit_record(0x1c);
    uVar5 = 2;
    if (0 < *(short *)(iVar1 + 0x82)) {
      return 0;
    }
    pcVar3 = (code *)0x60701bc;
    goto LAB_06060efa;
  }
  if (a0 < 0x8c) {
    if (a0 != 0x86) {
      if (a0 < 0x87) {
        if (a0 != 0x1c) {
          return 0;
        }
        iVar1 = x012_ai_approach_attack(0x1c,param_2,param_3,(int)param_4,(int)param_5,2);
        if ((short)iVar1 == 1) {
          return 1;
        }
        iVar1 = x002_get_unit_record(0x1c);
        iVar1 = x012_ai_attack_from(0x1c,(u8)((int)*(undefined1 *)(iVar1 + 0x7c)),
                                    (u8)((int)*(undefined1 *)(iVar1 + 0x7e)),(int)param_4,param_2,param_3,
                                    10);
        if ((short)iVar1 == 1) {
          *param_5 = 0xffff;
          param_5[1] = 0xffff;
          return 1;
        }
LAB_06060e7c:
        *param_4 = 99;
        param_4[3] = 0;
        param_4[4] = 0xffff;
        *param_5 = 0xffff;
        param_5[1] = 0xffff;
        return 1;
      }
      if (a0 == 0x87) {
        if (((uVar5 & 2) != 0) || (sVar2 = f_060610C8(), sVar2 != 1)) {
          if ((uVar5 & 4) != 0) {
            return 0;
          }
          iVar1 = x012_AI(2,0,0,0,0);
          if ((short)iVar1 != 1) {
            return 0;
          }
          x012_unit_set_ai_mode(0x87,2);
          uVar5 = uVar5 | 4;
          goto LAB_06060ef6;
        }
        uVar4 = 1;
      }
      else {
        if (a0 != 0x8a) {
          return 0;
        }
        if ((uVar5 & 2) != 0) {
          return 0;
        }
        sVar2 = f_060610C8();
        if (sVar2 != 1) {
          return 0;
        }
        uVar4 = 0xf;
      }
      goto LAB_06060eee;
    }
    iVar1 = f_06061318(4,0x1c);
    if (iVar1 == 1) {
      uVar4 = (uVar5 & 2) == 0;
      if (!(bool)uVar4) {
        return 0;
      }
      goto LAB_06060eee;
    }
    iVar1 = x012_AI(2,0,0,0,0);
    if ((short)iVar1 != 1) {
      return 0;
    }
    if ((uVar5 & 4) != 0) {
      return 0;
    }
    x012_unit_set_ai_mode(0x86,2);
    uVar5 = uVar5 | 4;
  }
  else {
    if (a0 == 0x8e) {
      iVar1 = x002_get_unit_record(0x80);
      if (0x7f < *(byte *)(iVar1 + 0x98)) {
        return 0;
      }
      iVar1 = x002_get_unit_record(0x80);
      if (*(byte *)(iVar1 + 1) < 4) {
        return 0;
      }
      pcVar3 = (code *)0x60701bc;
      uVar5 = 2;
      goto LAB_06060efa;
    }
    if (a0 < 0x8f) {
      if (a0 != 0x8c) {
        if (a0 != 0x8d) {
          return 0;
        }
        iVar1 = x002_get_unit_record(0x80);
        if (0x7f < *(byte *)(iVar1 + 0x98)) {
          return 0;
        }
        iVar1 = x002_get_unit_record(0x80);
        if (*(byte *)(iVar1 + 1) < 5) {
          return 0;
        }
        pcVar3 = (code *)0x60701bc;
        uVar5 = 2;
        goto LAB_06060efa;
      }
      if (((uVar5 & 2) != 0) || (iVar1 = f_06061318(0,0x1c), iVar1 != 1)) {
        if ((uVar5 & 4) != 0) {
          return 0;
        }
        iVar1 = f_06061318(0,0x1c);
        if (iVar1 != 1) {
          return 0;
        }
        x012_unit_set_ai_mode(0x8c,2);
        uVar5 = uVar5 | 4;
        goto LAB_06060ef6;
      }
      uVar4 = 1;
    }
    else {
      if (0x90 < a0) {
        return 0;
      }
      if ((uVar5 & 1) == 0) {
        iVar1 = f_06061318(3,0x1c);
        if (iVar1 == 0) goto LAB_06060e7c;
        x012_unit_set_ai_mode(a0,0);
        x012_unit_set_trigger_mask(a0,uVar5 | 1);
      }
      if ((uVar5 & 2) != 0) {
        return 0;
      }
      iVar1 = x012_AI(2,0,0,0,0);
      uVar4 = 1;
      if ((short)iVar1 != 1) {
        return 0;
      }
    }
LAB_06060eee:
    x012_unit_set_ai_mode(a0,(int)uVar4);
    uVar5 = uVar5 | 2;
  }
LAB_06060ef6:
  pcVar3 = (code *)0x60701f8;
LAB_06060efa:
  (*pcVar3)(a0,uVar5);
  return 0;
}

ORIG(0x06060F20) undefined4 f_06060F20(short param_1)
{
  u32 pipe_frame[42];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  int iVar2;
  short sVar3;
  
  iVar2 = x002_get_unit_record((s16)((int)param_1));
  if (*(byte *)(iVar2 + 0x98) < 0x80) {
    return 0;
  }
  switch((int)param_1) {
  case 0x80:
  case 0x81:
  case 0x82:
    sVar3 = f_060610C8();
    if ((sVar3 == 1) && (iVar2 = x012_AI(2,0,0,0,0), (short)iVar2 != 0)) {
      return 1;
    }
    iVar2 = x002_get_unit_record(0x1c);
    if (*(short *)(iVar2 + 0x82) < 1) {
      return 1;
    }
    iVar2 = x002_flag_test(0x842);
    bVar1 = iVar2 == 0;
    break;
  case 0x83:
  case 0x84:
  case 0x85:
    iVar2 = x012_AI(1,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x94)),0,0);
    if ((short)iVar2 == 0) {
      return 1;
    }
    if ((((short *)((u8 *)pipe_frame + 0x94))[0] == 1) && (((short *)((u8 *)pipe_frame + 0x0))[0] == 0x1c)) {
      return 1;
    }
    iVar2 = x012_AI(2,0,0,0,0);
    iVar2 = (int)(short)iVar2;
    goto LAB_06061016;
  default:
    goto LAB_06061068;
  case 0x88:
  case 0x89:
    iVar2 = x012_AI(2,0,0,0,0);
    if ((short)iVar2 == 1) {
      return 1;
    }
    iVar2 = f_06061318(3,0x1c);
LAB_06061016:
    if (iVar2 == 1) {
      return 1;
    }
    return 0;
  case 0x8b:
    sVar3 = f_060610C8();
    if (sVar3 == 1) {
      return 1;
    }
    iVar2 = x012_AI(2,0,0,0,0);
    bVar1 = (short)iVar2 == 0;
  }
  if (!bVar1) {
    return 1;
  }
LAB_06061068:
  return 0;
}

ORIG(0x060610C8) undefined4 f_060610C8(void)
{
  u32 pipe_frame[79];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_get_unit_record(0x1c);
  if (*(short *)(iVar1 + 0x82) < 1) {
LAB_060610e0:
    uVar2 = 1;
  }
  else {
    ((short *)((u8 *)pipe_frame + 0x12A))[0] = 0;
    (*(short *)((u8 *)pipe_frame + 0x128)) = 0;
    x012_AI(0,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)&(*(short *)((u8 *)pipe_frame + 0x128)),(int)((short *)((u8 *)pipe_frame + 0x94)),(int)((short *)((u8 *)pipe_frame + 0x12A)));
    iVar1 = 0;
    if (0 < (*(short *)((u8 *)pipe_frame + 0x128))) {
      do {
        if (((short *)((u8 *)pipe_frame + 0x0))[iVar1] == 0x1c) goto LAB_060610e0;
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < (*(short *)((u8 *)pipe_frame + 0x128)));
    }
    iVar1 = 0;
    if (0 < ((short *)((u8 *)pipe_frame + 0x12A))[0]) {
      do {
        if (((short *)((u8 *)pipe_frame + 0x94))[iVar1] == 0x1c) goto LAB_060610e0;
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x12A))[0]);
    }
    uVar2 = 0;
  }
  return uVar2;
}

