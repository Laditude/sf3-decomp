/* X1BTL225.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "rogan_joins.h"    /* OPT_ROGAN_JOINS: ROGAN_ABSENT (the joined flag hides him as flag 0x518 clear does) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_print_hex ((s32 (*)())FN1ST(0x0600D2B4))
#define f_06060BA0 ((s32 (*)())FN(0x06060BA0))
undefined4 f_0605E1FC(void);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) undefined4 f_06060490(short param_1);
undefined4 f_06060684(void);
undefined1 f_06060700(undefined4 param_1,ushort param_2,ushort param_3,short param_4,short param_5);

ORIG(0x0605E1FC) undefined4 f_0605E1FC(void)
{
  int iVar1;
  undefined4 uVar2;
  int a2;
  int a3;
  int unaff_r8;
  int in_pr;
  int in_stack_00000000;
  int in_stack_00000004;
  int in_stack_00000008;
  int in_stack_0000000c;
  int in_stack_00000010;
  
  iVar1 = f_06060BA0();
  uVar2 = 0;
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x9b);
    uVar2 = 0;
    if (*(short *)(iVar1 + 0x82) == 0) {
      x002_cutscene_begin();
      a3 = 0;
      a2 = -1;
      iVar1 = -1;
      x012_ai_return_home_ex(-1,-1,-1,0);
      x012_ai_move_and_act
                (0x9b,iVar1,a2,a3,in_pr,unaff_r8,in_stack_00000000,in_stack_00000004,
                 in_stack_00000008,in_stack_0000000c,in_stack_00000010);
      x002_cutscene_end();
      x002_flag_set(0x901);
      uVar2 = 2;
    }
  }
  return uVar2;
}

ORIG(0x06060490) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) undefined4 f_06060490(short param_1)
{
  word wVar1;
  byte bVar2;
  int iVar3;
  short sVar4;
  short *psVar5;
  byte bVar6;
  byte *pbVar7;
  dword dVar8;
  int iVar9;
  
  iVar9 = (int)param_1;
  switch(iVar9) {
  case 0x85:
  case 0x89:
  case 0x96:
  case 0x97:
  case 0x99:
    wVar1 = 0x210;
    break;
  default:
    goto LAB_0606062a;
  case 0x8e:
    wVar1 = 0x213;
    break;
  case 0x9b:
    iVar3 = x002_get_unit_record((s16)(iVar9));
    switch(*(undefined1 *)(iVar3 + 5)) {
    case 0:
      dVar8 = 0x60623b0;
      bVar6 = 7;
      break;
    case 1:
      dVar8 = 0x60623cc;
      bVar6 = 6;
      break;
    case 2:
      dVar8 = 0x60623e4;
      bVar6 = 6;
      break;
    case 3:
      dVar8 = 0x60623fc;
      bVar6 = 5;
      break;
    case 4:
      dVar8 = 0x6062410;
      bVar6 = 6;
      break;
    default:
      goto LAB_0606062a;
    }
    pbVar7 = (byte *)(iVar3 + 6);
    psVar5 = (short *)((uint)*pbVar7 * 4 + dVar8);
    sVar4 = f_06060700((s16)(iVar9),(u8)(*(undefined1 *)(iVar3 + 0x7c)),(u8)(*(undefined1 *)(iVar3 + 0x7e)),
                       (int)*psVar5,(int)psVar5[1]);
    if (sVar4 == 1) {
      bVar2 = *pbVar7;
      *pbVar7 = bVar2 + 1;
      if ((byte)(bVar2 + 1) < bVar6) {
        *(uint *)(iVar3 + 0x74) = *(uint *)(iVar3 + 0x74) & 0xffff7fff;
      }
      else {
        *pbVar7 = bVar6 - 1;
      }
    }
    iVar9 = x002_flag_test(0x11e);
    if (iVar9 != 0) {
      iVar9 = s1st_text_cell_addr(10,10);
      s1st_print_hex((u8)((int)*(undefined1 *)(iVar3 + 6)),iVar9);
      s1st_wait_frames(10);
    }
    psVar5 = (short *)((uint)*(byte *)(iVar3 + 6) * 4 + dVar8);
    x012_ai_set_point(1,(int)*psVar5,(int)psVar5[1]);
    return 0;
  }
  iVar3 = x002_flag_test((int)(short)wVar1);
  if (iVar3 != 0) {
    x012_unit_set_ai_mode((s16)(iVar9),0xf);
  }
LAB_0606062a:
  return 0;
}

ORIG(0x06060684) undefined4 f_06060684(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x002_get_unit_record(0x9b);
  iVar2 = s1st_rand_n(5);
  *(char *)(iVar1 + 5) = (char)iVar2;
  *(undefined1 *)(iVar1 + 6) = 0;
  iVar1 = x002_flag_test(0x518);
  ROGAN_ABSENT(iVar1);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x9c);
    *(undefined2 *)(iVar1 + 0x82) = 0;
    *(undefined1 *)(iVar1 + 0x99) = 0;
  }
  return 1;
}

ORIG(0x06060700) undefined1 f_06060700(undefined4 param_1,ushort param_2,ushort param_3,short param_4,short param_5)
{
  short sVar1;
  short sVar2;
  short sVar3;
  bool bVar4;
  
  sVar3 = -4;
  bVar4 = false;
  do {
    sVar1 = sVar3;
    if (!bVar4) {
      sVar1 = -sVar3;
    }
    sVar1 = 4 - sVar1;
    sVar2 = -sVar1;
    if (sVar2 <= sVar1) {
      do {
        if (((((ushort)(param_4 + sVar2) < 0x40) && ((ushort)(param_5 + sVar3) < 0x40)) &&
            ((ushort)(param_4 + sVar2) == param_2)) && ((ushort)(param_5 + sVar3) == param_3)) {
          return 1;
        }
        sVar2 = sVar2 + 1;
      } while (sVar2 <= sVar1);
    }
    sVar3 = sVar3 + 1;
    bVar4 = -1 < sVar3;
    if (4 < sVar3) {
      return 0;
    }
  } while( true );
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E284(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E284) undefined4 f_0605E284(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9aa;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

