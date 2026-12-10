/* X1BTL218.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FF24 ((s32 (*)())FN(0x0605FF24))
#define f_0605FFB4 ((s32 (*)())FN(0x0605FFB4))
#define f_060602B4 ((s32 (*)())FN(0x060602B4))
#define f_06061C60 ((s32 (*)())FN(0x06061C60))
#define f_06061D3C ((s32 (*)())FN(0x06061D3C))
#define f_06062E38 ((s32 (*)())FN(0x06062E38))
undefined4 f_0605E614(void);
undefined4 f_060607EC(void);
undefined4 f_06061AC8(void);

ORIG(0x0605E614) undefined4 f_0605E614(void)
{
  x002_flag_set(0x206);
  return 0;
}

ORIG(0x060607EC) undefined4 f_060607EC(void)
{
  f_0605FF24();
  s1st_task_add(FN(0x060612A8),0x100);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    f_06062E38();
    f_060602B4();
    s1st_task_add(FN(0x06060420),0x100);
    s1st_task_add(FN(0x060607B0),10);
  }
  else {
    f_0605FFB4();
    s1st_task_add(FN(0x060600E0),0x100);
    s1st_task_add(FN(0x060607B0),10);
    *(*(s8 *volatile *)0x06067994) = *(*(s8 *volatile *)0x06067994) & 0xfb;
  }
  return 0;
}

ORIG(0x06061AC8) undefined4 f_06061AC8(void)
{
  int iVar1;
  undefined1 uVar2;
  
  f_06061C60();
  iVar1 = x002_get_unit_record(0x20);
  uVar2 = f_06061D3C();
  *(undefined1 *)(iVar1 + 0x47) = uVar2;
  iVar1 = x002_get_unit_record(0x80);
  *(undefined1 *)(iVar1 + 4) = 0;
  iVar1 = x002_get_unit_record(0x81);
  *(undefined1 *)(iVar1 + 4) = 0;
  x002_flag_clear(0x24e);
  iVar1 = x002_get_unit_record(0x86);
  *(undefined1 *)(iVar1 + 0x9a) = 9;
  iVar1 = x002_get_unit_record(0x87);
  *(undefined1 *)(iVar1 + 0x9a) = 9;
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_09D28 ((s32 (*)())FN1ST(0x06009D28))
#define s1st_09D50 ((s32 (*)())FN1ST(0x06009D50))
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define s1st_fade_142A8 ((s32 (*)())FN1ST(0x060142A8))
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define x007_unit_obj_free ((s32 (*)())0x060545D8)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define FUN_06070408 ((s32 (*)())0x06070408)
#define FUN_06070414 ((s32 (*)())0x06070414)
#define FUN_06070450 ((s32 (*)())0x06070450)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605E1EC ((s32 (*)())FN(0x0605E1EC))
#define f_0605E2D4 ((s32 (*)())FN(0x0605E2D4))
#define f_06061530 ((s32 (*)())FN(0x06061530))
#define f_0606228C ((s32 (*)())FN(0x0606228C))
#define f_0606295C ((s32 (*)())FN(0x0606295C))
undefined4 f_0605E630(int param_1,int param_2);
undefined4 f_0605E9B4(int param_1,undefined4 param_2,int param_3,short *param_4);
undefined4 f_0605F31C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F370(void);
void f_0605F590(int param_1,undefined4 param_2,undefined4 param_3,int param_4);
void f_0605F61C(int param_1,int param_2,int param_3,int param_4);
void f_0605F910(void);
void f_0605F928(void);
void f_0605F9A4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F9E0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605FA1C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605FAF4(int param_1,undefined4 param_2,int param_3,int param_4);
void f_0605FB30(int param_1,undefined4 param_2,int param_3,int param_4);
void f_0605FB6C(int param_1);
void f_0605FE18(void);
undefined1 f_0605FE9C(int param_1,int *param_2,int *param_3);
undefined4 f_06061764(short param_1);
undefined4 f_06061B58(short param_1,int param_2,int param_3,short param_4);
undefined4 f_06061EC4(undefined4 param_1,int param_2);

ORIG(0x0605E630) undefined4 f_0605E630(int param_1,int param_2)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint a1;
  dword a2;
  undefined1 *a2_00;
  int a3;
  int a1_00;
  dword a1_01;
  
  (*(volatile u32 *)0x060678F8) = param_1;
  if (param_1 == (*(volatile u32 *)0x060678C4)) {
    iVar2 = 0x207;
    iVar1 = x002_flag_test(0x207);
    if (iVar1 != 0) {
      x002_cutscene_begin();
      iVar1 = x012_occ_build();
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0xc00;
      s1st_task_add(FN(0x0605F910),0x100);
      a2 = 0x3700000;
      a1_01 = 0xffd00000;
      a3 = 1;
      x012_ai_return_home_ex(0x4000000,0xffd00000,0x3700000,1,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      x012_occ_clear();
      x012_cost_fill(0x1e,a1_01,a2,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      s1st_sound_cmd(0x259);
      x012_cost_fill(0x3c,a1_01,a2,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      s1st_sound_cmd(0x259);
      x012_cost_fill(0x1e,a1_01,a2,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      s1st_sound_cmd(0x259);
      x012_cost_fill(0x3c,a1_01,a2,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      s1st_sound_cmd(0x259);
      x012_cost_fill(0x1e,a1_01,a2,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      s1st_sound_cmd(0x261);
      (*(volatile u32 *)0x06023AF4) = 3;
      a1_00 = 0xff;
      iVar1 = a1_00;
      x012_unit_clear_status(0xff, 0xff, 0xff);
      s1st_fade_wait();
      x012_cost_fill(10,a1_00,iVar1,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      f_0606295C(0x60630c8);
      (*(volatile u16 *)0x060630C8) = 0xff;
      (*(volatile u16 *)0x060630CE) = 0xff;
      (*(volatile u16 *)0x060630D4) = 0xff;
      (*(volatile u16 *)0x060630DA) = 0xff;
      f_0606228C(0x60630c8);
      iVar2 = f_06061530(0x14d);
      *(dword *)(iVar2 + 0xc) = 0x3d00000;
      *(dword *)(iVar2 + 0x10) = 0xffd00000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      iVar2 = f_06061530(0x14e);
      *(dword *)(iVar2 + 0xc) = 0x3f00000;
      *(dword *)(iVar2 + 0x10) = 0xffd00000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      iVar2 = f_06061530(0x14c);
      *(dword *)(iVar2 + 0xc) = 0x4100000;
      *(dword *)(iVar2 + 0x10) = 0xffd00000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      iVar2 = f_06061530(0x14b);
      *(dword *)(iVar2 + 0xc) = 0x4300000;
      *(dword *)(iVar2 + 0x10) = 0xffd00000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      iVar2 = x012_unit_path_to(0x93,a1_00,iVar1,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      *(undefined1 *)(iVar2 + 0x5d) = 1;
      *(undefined4 *)(iVar2 + 0xc) = (*(volatile u32 *)0x060678E0);
      *(undefined4 *)(iVar2 + 0x10) = (*(volatile u32 *)0x060678E4);
      *(undefined4 *)(iVar2 + 0x14) = (*(volatile u32 *)0x060678E8);
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      *(dword *)(iVar2 + 0x44) = 0x80000000;
      iVar1 = x012_unit_path_to(0x94,a1_00,iVar1,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      *(undefined1 *)(iVar1 + 0x5d) = 1;
      *(undefined4 *)(iVar1 + 0xc) = (*(volatile u32 *)0x060678EC);
      *(undefined4 *)(iVar1 + 0x10) = (*(volatile u32 *)0x060678F0);
      *(undefined4 *)(iVar1 + 0x14) = (*(volatile u32 *)0x060678F4);
      *(dword *)(iVar1 + 0x3c) = 0x80000000;
      *(dword *)(iVar1 + 0x40) = 0x80000000;
      *(dword *)(iVar1 + 0x44) = 0x80000000;
      FUN_06070480(0x93);
      FUN_06070480(0x94);
      iVar1 = f_06061530(0x14d);
      *(undefined1 *)(iVar1 + 0x5c) = 3;
      iVar1 = f_06061530(0x14e);
      *(undefined1 *)(iVar1 + 0x5c) = 3;
      iVar1 = f_06061530(0x14c);
      *(undefined1 *)(iVar1 + 0x5c) = 3;
      iVar1 = f_06061530(0x14b);
      *(undefined1 *)(iVar1 + 0x5c) = 3;
      s1st_task_remove(FN(0x0605F910));
      (*(volatile u32 *)0x06023AF4) = 0x3c;
      x012_unit_clear_status(0, 0x0, 0x0);
      s1st_fade_wait();
      a2_00 = &(*(u8 *)((u8 *)pipe_frame + 0x4));
      /* 2026-12-08 (wc1): the original's call sets r6 = r15 + 4 as well (f_0605FE9C writes its third parameter, *param_3 = the slot); the draft dropped it, so the third parameter was whatever the register held (on the PC, stack garbage) */
      iVar1 = ((s32 (*)())f_0605FE9C)(0xf3,&(*(u8 *)((u8 *)pipe_frame + 0x0)),(int *)a2_00);
      a1 = (uint)(iVar1 == 0);
      if (iVar1 == 0) {
        x012_e36(0x3d,1);
        x002_flag_set(0x206);
      }
      x002_flag_clear(0x207);
      x012_cost_fill(0x1e,a1,(int)a2_00,a3,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      x002_cutscene_end();
    }
  }
  if ((*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') && ((*(volatile u8 *)0x060678CC) == '\x02')) {
    iVar1 = x002_flag_test(0x20a);
    if (iVar1 == 0) {
      x002_flag_set(0x20a);
      uVar3 = 0;
    }
    else {
      iVar1 = x002_flag_test(0x20b);
      if (iVar1 == 0) {
        x002_flag_set(0x20b);
        uVar3 = 1;
      }
      else {
        iVar1 = x002_flag_test(0x20c);
        if (iVar1 == 0) {
          x002_flag_set(0x20c);
          uVar3 = 1;
        }
        else {
          iVar1 = x002_flag_test(0x20d);
          if (iVar1 == 0) {
            x002_flag_set(0x20d);
            uVar3 = 1;
          }
          else {
            iVar1 = x002_flag_test(0x20e);
            uVar3 = 2;
            if (iVar1 == 0) {
              x002_flag_set(0x20e);
              uVar3 = 1;
            }
          }
        }
      }
    }
    f_0605FB6C(uVar3);
  }
  (*(volatile u8 *)0x060678CC) = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x101);
  return 0;
}

ORIG(0x0605E9B4) undefined4 f_0605E9B4(int param_1,undefined4 param_2,int param_3,short *param_4)
{
  /* funcdiff: --nargs 06070360=2 */  /* export 72 (x012_ai_set_byte3, decomp/s3/x012.c) takes unit and value; r6/r7 are leftovers */
  u32 pipe_frame[38];   /* the stack locals at Ghidra's offsets */
  byte bVar1;
  int iVar2;
  int iVar3;
  uint a1;
  dword dVar4;
  short *psVar5;
  int iVar6;
  int r5v = 0x28;   /* r5 as the original leaves it at the call of 06061EC4 (which passes it on to export 72): the flag helper leaves its table byte, 0x28 for flag 207 */
  
  iVar2 = x002_flag_test(0x207);
  if (iVar2 == 0) {
    psVar5 = (short *)0x2;
    param_3 = 1;
    iVar2 = f_0605E1EC(param_1,0xffffffff,1,2,0xffffffff,0x93);
    if (iVar2 == 0) {
      psVar5 = (short *)0x2;
      param_3 = 1;
      iVar2 = f_0605E1EC(param_1,0xffffffff,1,2,0xffffffff,0x94);
      if (iVar2 == 0) {
        param_4 = (short *)0xf3;
        param_3 = 2;
        psVar5 = param_4;
        iVar2 = f_0605E1EC(param_1,0xffffffff,2,0xf3,0xffffffff,0x93);
        if (iVar2 == 0) {
          param_3 = 2;
          iVar2 = f_0605E1EC(param_1,0xffffffff,2,0xf3,0xffffffff,0x94);
          psVar5 = param_4;
          if (iVar2 == 0) { r5v = 0x94; goto LAB_0605ea32; }
        }
      }
    }
    param_4 = psVar5;
    ((s32 (*)())f_0605F61C)(param_1);
    r5v = 0x28;   /* what f_0605F61C leaves (its last flag_clear(13f), same table byte); the real cutscene_end behind it is not measured */
  }
LAB_0605ea32:
  psVar5 = (short *)&(*(u8 *)((u8 *)pipe_frame + 0x0));
  iVar2 = f_0605E2D4(param_1);
  (*(int *)((u8 *)pipe_frame + 0x4C)) = iVar2;
  if (iVar2 != 0) {
    a1 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      a1 = (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    (*(int *)((u8 *)pipe_frame + 0x50)) = x012_unit_move_to_group(param_1,a1,iVar2);
    x007_unit_vanish(param_1,0);
    r5v = 0;
    if ((*(int *)((u8 *)pipe_frame + 0x50)) == 1) {
      r5v = 0x2a;   /* the flag helper's table byte for flag 22d, which every path of this branch ends on */
      iVar3 = x002_flag_test(0x22d);
      param_3 = iVar2;
      if (iVar3 == 0) {
        iVar3 = x002_flag_test(0x200);
        if (iVar3 == 0) {
          f_0605F928();
          x002_flag_set(0x200);
        }
        x002_flag_set(0x22d);
        param_3 = iVar2;
      }
    }
    else {
      iVar3 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar3 + 0x82) = 0;
      *(undefined1 *)(iVar3 + 0x99) = 0;
      param_3 = iVar2;
    }
  }
  iVar2 = ((s32 (*)())f_06061EC4)(0,r5v);
  if (iVar2 == 0) {
    iVar2 = x002_flag_test(0x201);
    if (iVar2 == 0) {
      (*(int *)((u8 *)pipe_frame + 0x50)) = 0;
      ((short *)((u8 *)pipe_frame + 0x48))[0] = 0;
      x012_ai_strategy_item(7,0,0,(int)&(*(u8 *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x48)));
      (*(int *)((u8 *)pipe_frame + 0x4C)) = 0;
      if (0 < ((short *)((u8 *)pipe_frame + 0x48))[0]) {
        do {
          iVar2 = (*(int *)((u8 *)pipe_frame + 0x4C)) + 1;
          if ((ushort)(*(short *)(&(*(u8 *)((u8 *)pipe_frame + 0x0)) + (*(int *)((u8 *)pipe_frame + 0x4C)) * 2) - 0x80U) < 6) {
            (*(int *)((u8 *)pipe_frame + 0x50)) = 1;
            break;
          }
          (*(int *)((u8 *)pipe_frame + 0x4C)) = iVar2;
        } while (iVar2 < ((short *)((u8 *)pipe_frame + 0x48))[0]);
      }
      ((short *)((u8 *)pipe_frame + 0x48))[0] = 0;
      param_3 = 0;
      x012_ai_strategy_item(8,0,0,(int)&(*(u8 *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x48)));
      (*(int *)((u8 *)pipe_frame + 0x4C)) = 0;
      param_4 = psVar5;
      if (0 < ((short *)((u8 *)pipe_frame + 0x48))[0]) {
        param_3 = 5;
        do {
          iVar2 = (*(int *)((u8 *)pipe_frame + 0x4C)) + 1;
          param_4 = ((short *)((u8 *)pipe_frame + 0x48));
          if ((ushort)(*(short *)(&(*(u8 *)((u8 *)pipe_frame + 0x0)) + (*(int *)((u8 *)pipe_frame + 0x4C)) * 2) - 0x80U) < 6) {
            (*(int *)((u8 *)pipe_frame + 0x50)) = 1;
            break;
          }
          (*(int *)((u8 *)pipe_frame + 0x4C)) = iVar2;
        } while (iVar2 < ((short *)((u8 *)pipe_frame + 0x48))[0]);
      }
      if ((*(int *)((u8 *)pipe_frame + 0x50)) != 0) {
        ((s32 (*)())f_0605FA1C)();
      }
    }
    iVar2 = x002_flag_test(0x202);
    if (iVar2 == 0) {
      (*(int *)((u8 *)pipe_frame + 0x4C)) = 0x14;
      do {
        iVar2 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x4C)));
        if ((byte)(*(char *)(iVar2 + 0xaf) + 0x80U) < 6) {
          ((s32 (*)())f_0605FB30)(param_1);
          x002_flag_set(0x202);
          break;
        }
        (*(int *)((u8 *)pipe_frame + 0x4C)) = (*(int *)((u8 *)pipe_frame + 0x4C)) + 1;
      } while ((*(int *)((u8 *)pipe_frame + 0x4C)) < 0x28);
    }
    iVar2 = x002_flag_test(0x202);
    if (iVar2 == 0) {
      (*(int *)((u8 *)pipe_frame + 0x4C)) = 0x80;
      do {
        iVar2 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x4C)));
        if ((byte)(*(char *)(iVar2 + 0xaf) - 0x14U) < 0x14) {
          ((s32 (*)())f_0605FAF4)((*(int *)((u8 *)pipe_frame + 0x4C)));
          x002_flag_set(0x202);
          break;
        }
        (*(int *)((u8 *)pipe_frame + 0x4C)) = (*(int *)((u8 *)pipe_frame + 0x4C)) + 1;
      } while ((*(int *)((u8 *)pipe_frame + 0x4C)) < 0x86);
    }
    iVar2 = x002_flag_test(0x209);
    if ((iVar2 == 0) && (iVar2 = x002_get_unit_record(0x87), *(short *)(iVar2 + 0x82) < 2)) {
      iVar2 = x002_get_unit_record(0x87);
      (*(uint *)((u8 *)pipe_frame + 0x54)) = (uint)*(byte *)(iVar2 + 0x7c);
      (*(uint *)((u8 *)pipe_frame + 0x5C)) = (*(uint *)((u8 *)pipe_frame + 0x54));
      iVar2 = x002_get_unit_record(0x87);
      (*(uint *)((u8 *)pipe_frame + 0x58)) = (uint)*(byte *)(iVar2 + 0x7e);
      (*(uint *)((u8 *)pipe_frame + 0x60)) = (*(uint *)((u8 *)pipe_frame + 0x58));
      x002_cutscene_begin();
      iVar2 = 1;
      x012_ai_strategy_magic(0x87,1,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      x012_occ_clear();
      x012_cost_fill(0x1e,iVar2,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      iVar2 = x002_flag_test(0x208);
      if (iVar2 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x99a;
        iVar2 = 0x80;
        x012_e19(0x87,0x80);
        x012_cost_fill(10,iVar2,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        x012_e19(0x86,0x80);
        s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_fade_wait();
        iVar2 = FUN_06070408(0x7d4a);
        *(undefined1 *)(iVar2 + 0x5c) = 0;
        x012_e19(0x87,0x80);
        param_4 = (short *)0x0;
        x012_ai_return_home_ex(-1,-1,-1,0,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        param_3 = ((*(uint *)((u8 *)pipe_frame + 0x60)) * 0x20 + 0x10) * 0x10000;
        FUN_06070450(iVar2,((*(uint *)((u8 *)pipe_frame + 0x5C)) * 0x20 + 0x10) * 0x10000);
        dVar4 = 0x6062ff4;
        FUN_06070414(iVar2, 0x6062ff4);
        x012_cost_fill(0x14,dVar4,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        dVar4 = 0x6062f9c;
        x012_path_dirs(0x87,0x6062f9c,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        s1st_sound_cmd(0x22d);
        x012_cost_fill(0x1e,dVar4,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_fade_wait();
        iVar2 = 1;
        x012_ai_strategy_magic(0x86,1,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        x012_occ_clear();
        x012_cost_fill(0x1e,iVar2,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        x012_e19(0x86,0x80);
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x9a4;
        x012_e19(0x87,0x80);
        s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_fade_wait();
        iVar2 = FUN_06070408(0x7d5f);
        *(undefined1 *)(iVar2 + 0x5c) = 0;
        x012_e19(0x87,0x80);
        param_4 = (short *)0x0;
        x012_ai_return_home_ex(-1,-1,-1,0,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        param_3 = ((*(uint *)((u8 *)pipe_frame + 0x58)) * 0x20 + 0x10) * 0x10000;
        FUN_06070450(iVar2,((*(uint *)((u8 *)pipe_frame + 0x54)) * 0x20 + 0x10) * 0x10000);
        dVar4 = 0x6062ff4;
        FUN_06070414(iVar2, 0x6062ff4);
        x012_cost_fill(0x14,dVar4,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        dVar4 = 0x6062f9c;
        x012_path_dirs(0x87,0x6062f9c,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        s1st_sound_cmd(0x22d);
        x012_cost_fill(0x1e,dVar4,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_fade_wait();
      }
      x007_unit_obj_free(0x87);
      iVar2 = x002_get_unit_record(0x87);
      *(undefined1 *)(iVar2 + 0x99) = 0;
      iVar2 = x002_get_unit_record(0x87);
      *(undefined1 *)(iVar2 + 0x98) = 0;
      x002_flag_set(0x209);
      x002_cutscene_end();
    }
    iVar2 = x002_flag_test(0x208);
    if ((iVar2 == 0) && (iVar2 = x002_get_unit_record(0x86), *(short *)(iVar2 + 0x82) < 2)) {
      iVar2 = x002_get_unit_record(0x86);
      (*(uint *)((u8 *)pipe_frame + 0x64)) = (uint)*(byte *)(iVar2 + 0x7c);
      (*(uint *)((u8 *)pipe_frame + 0x68)) = (*(uint *)((u8 *)pipe_frame + 0x64));
      iVar2 = x002_get_unit_record(0x86);
      bVar1 = *(byte *)(iVar2 + 0x7e);
      (*(uint *)((u8 *)pipe_frame + 0x6C)) = (uint)bVar1;
      x002_cutscene_begin();
      iVar2 = 1;
      x012_ai_strategy_magic(0x86,1,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      x012_occ_clear();
      x012_cost_fill(0x1e,iVar2,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      iVar2 = x002_flag_test(0x209);
      if (iVar2 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x9a0;
        iVar2 = 0x80;
        x012_e19(0x86,0x80);
        x012_cost_fill(10,iVar2,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        x012_e19(0x87,0x80);
        s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_fade_wait();
        iVar2 = FUN_06070408(0x295f);
        *(undefined1 *)(iVar2 + 0x5c) = 0;
        x012_e19(0x86,0x80);
        iVar6 = 0;
        x012_ai_return_home_ex(-1,-1,-1,0,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        iVar3 = ((*(uint *)((u8 *)pipe_frame + 0x6C)) * 0x20 + 0x10) * 0x10000;
        FUN_06070450(iVar2,((*(uint *)((u8 *)pipe_frame + 0x68)) * 0x20 + 0x10) * 0x10000);
        dVar4 = 0x6062ff4;
        FUN_06070414(iVar2, 0x6062ff4);
        x012_cost_fill(0x14,dVar4,iVar3,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        dVar4 = 0x6062f9c;
        x012_path_dirs(0x86,0x6062f9c,iVar3,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        s1st_sound_cmd(0x22d);
        x012_cost_fill(0x1e,dVar4,iVar3,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_fade_wait();
        iVar2 = 1;
        x012_ai_strategy_magic(0x87,1,iVar3,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        x012_occ_clear();
        x012_cost_fill(0x1e,iVar2,iVar3,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        x012_e19(0x87,0x80);
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x99e;
        iVar2 = 0x80;
        x012_e19(0x86,0x80);
        x012_cost_fill(10,iVar2,param_3,(int)param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_fade_wait();
        iVar2 = FUN_06070408(0x295f);
        *(undefined1 *)(iVar2 + 0x5c) = 0;
        x012_e19(0x86,0x80);
        iVar6 = 0;
        x012_ai_return_home_ex(-1,-1,-1,0,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        iVar3 = ((uint)bVar1 * 0x20 + 0x10) * 0x10000;
        FUN_06070450(iVar2,((*(uint *)((u8 *)pipe_frame + 0x64)) * 0x20 + 0x10) * 0x10000);
        dVar4 = 0x6062ff4;
        FUN_06070414(iVar2, 0x6062ff4);
        x012_cost_fill(0x14,dVar4,iVar3,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        dVar4 = 0x6062f9c;
        x012_path_dirs(0x86,0x6062f9c,iVar3,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        s1st_sound_cmd(0x22d);
        x012_cost_fill(0x1e,dVar4,iVar3,iVar6,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
        s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_fade_wait();
      }
      x007_unit_obj_free(0x86);
      iVar2 = x002_get_unit_record(0x86);
      *(undefined1 *)(iVar2 + 0x99) = 0;
      iVar2 = x002_get_unit_record(0x86);
      *(undefined1 *)(iVar2 + 0x98) = 0;
      x002_flag_set(0x208);
      x002_cutscene_end();
    }
    iVar2 = x002_flag_test(0x206);
    if (((iVar2 == 0) && (iVar2 = x002_flag_test(0x207), iVar2 == 0)) &&
       (iVar2 = f_0605FE9C(0xf3,&(*(int *)((u8 *)pipe_frame + 0x4C)),&(*(int *)((u8 *)pipe_frame + 0x50))), iVar2 == 0)) {
      x002_cutscene_begin();
      x012_e36(0x3d,1);
      x002_flag_set(0x206);
      x002_cutscene_end();
    }
  }
  else {
    (*(int *)((u8 *)pipe_frame + 0x4C)) = 0x80;
    do {
      iVar2 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x4C)));
      if ((*(char *)(iVar2 + 0x98) != '\x04') && (0 < *(short *)(iVar2 + 0x82))) {
        switch(*(undefined1 *)(iVar2 + 0x97)) {
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
          *(undefined2 *)(iVar2 + 0x82) = 0;
        }
      }
      (*(int *)((u8 *)pipe_frame + 0x4C)) = (*(int *)((u8 *)pipe_frame + 0x4C)) + 1;
    } while ((*(int *)((u8 *)pipe_frame + 0x4C)) < 0xbc);
  }
  return 0;
}

ORIG(0x0605F31C) undefined4 f_0605F31C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  
  dVar2 = 0x9c9;
  iVar1 = x002_flag_test(0x20a);
  if (iVar1 != 0) {
    dVar2 = 0x9ca;
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F370) undefined4 f_0605F370(void)
{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar2 = x002_flag_test(0x207);
    if (iVar2 == 0) {
      f_0606295C(0x60630e2);
      (*(volatile u16 *)0x060630E2) = 0xff;
      (*(volatile u16 *)0x060630E8) = 0xff;
      (*(volatile u16 *)0x060630EE) = 0xff;
      (*(volatile u16 *)0x060630F4) = 0xff;
      f_0606228C(0x60630e2);
      iVar2 = f_06061530(0x14d);
      *(dword *)(iVar2 + 0xc) = 0x3d00000;
      *(dword *)(iVar2 + 0x10) = 0xffd00000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      iVar2 = f_06061530(0x14e);
      *(dword *)(iVar2 + 0xc) = 0x3f00000;
      *(dword *)(iVar2 + 0x10) = 0xffd00000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      iVar2 = f_06061530(0x14c);
      *(dword *)(iVar2 + 0xc) = 0x4100000;
      *(dword *)(iVar2 + 0x10) = 0xffd00000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      iVar2 = f_06061530(0x14b);
      *(dword *)(iVar2 + 0xc) = 0x4300000;
      *(dword *)(iVar2 + 0x10) = 0xffd00000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      iVar2 = f_06061530(0x14d);
      uVar3 = 3;
    }
    else {
      uVar3 = 0;
      iVar2 = f_06061530(0x14d);
    }
    *(undefined1 *)(iVar2 + 0x5c) = uVar3;
    iVar2 = f_06061530(0x14e);
    *(undefined1 *)(iVar2 + 0x5c) = uVar3;
    iVar2 = f_06061530(0x14c);
    *(undefined1 *)(iVar2 + 0x5c) = uVar3;
    iVar2 = f_06061530(0x14b);
    *(undefined1 *)(iVar2 + 0x5c) = uVar3;
    iVar2 = x007_unit_obj(0x3d);
    if (iVar2 != 0) {
      iVar1 = x002_flag_test(0x206);
      x005_obj_set_anim(iVar2,((s32)(iVar1 != 0)));
    }
    x002_flag_set(0x13f);
    s1st_DEC0(0x100000);
    x002_flag_clear(0x13f);
  }
  else {
    iVar2 = x007_unit_obj(0x3d);
    if (iVar2 != 0) {
      *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
      *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
    }
    iVar2 = x002_flag_test(0x20e);
    if (iVar2 == 0) {
      iVar2 = x007_unit_obj(0x3f);
      if (iVar2 != 0) {
        *(undefined1 *)(iVar2 + 0x5c) = 0;
      }
      iVar2 = 0x3e;
    }
    else {
      iVar2 = x007_unit_obj(0x3e);
      if (iVar2 != 0) {
        *(undefined1 *)(iVar2 + 0x5c) = 0;
      }
      iVar2 = 0x3f;
    }
    iVar2 = x007_unit_obj(iVar2);
    if (iVar2 != 0) {
      *(undefined1 *)(iVar2 + 0x5c) = 1;
      x005_obj_set_anim(iVar2,1);
    }
  }
  return 0;
}

ORIG(0x0605F590) void f_0605F590(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  int iVar1;


  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9bb;
  }
  else {
    iVar1 = x012_mark_spell_range(0xf3,0,param_1);
    if (iVar1 != -1) {
      x012_e36(0x3d,0);
      x002_flag_clear(0x206);
      goto LAB_0605f5de;
    }
    (*(volatile u32 *)0x06023B04) = 0x9bc;
  }
  x012_e19(-1,0x80,param_1);
LAB_0605f5de:
  x002_cutscene_end();
  return;
}

ORIG(0x0605F61C) void f_0605F61C(int param_1,int param_2,int param_3,int param_4)
{
  /* funcdiff: --steps 2000000 --stub 06014090=0,0602A330=0,0602A33C=0,06070000=0,06070150=0x60e0000,06070294=0x60e0000,06070354=0,06070480=0,0600DEC0=0 --nargs 06014090=0,0602A330=0,0602A33C=0,06070000=1,06070150=1,06070294=0,06070354=3,06070480=1,0600DEC0=1 */
  /* wait-loop cutscene: the engine calls that wait or hand back actors are answered so the whole sequence runs; their arguments are still compared */
  int iVar1;
  int iVar2;
  int a1;
  uint a1_00;
  dword a3;


  
  x002_cutscene_begin();
  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0xc00;
  x002_flag_set(0x13f);
  s1st_E590(0x52);
  s1st_set_sys_byte(5,0x16);
  s1st_09D0C(5,3);
  s1st_DEC0(0x10);
  iVar1 = 0x100;
  s1st_task_add(FN(0x0605F910),0x100);
  s1st_task_add(FN(0x0605FE18),0x100);
  s1st_sound_cmd(0x21b);
  x012_cost_fill(3);
  x012_cost_fill(0x1e);
  iVar1 = x002_get_unit_record((*(volatile u32 *)0x060678F8));
  a1_00 = 0;
  do {
    if (*(word *)(a1_00 * 2 + iVar1 + 0x30) == 0xf3) {
      x002_remove_item((*(volatile u32 *)0x060678F8),a1_00);
      break;
    }
    a1_00 = a1_00 + 1 & 0xff;
  } while (a1_00 < 4);
  x012_cost_fill(0x96,a1_00,param_3,0x6070000);
  s1st_sound_cmd(0x25a);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  a1 = 0xff;
  iVar1 = a1;
  x012_unit_clear_status(0xff, 0xff, 0xff);
  s1st_fade_wait();
  iVar2 = f_06061530(0x14d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_06061530(0x14e);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_06061530(0x14c);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_06061530(0x14b);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x002_flag_set(0x207);
  (*(volatile u32 *)0x060678C4) = (*(volatile u32 *)0x060678F8);
  f_0606295C(0x60630fc);
  (*(volatile u16 *)0x060630FC) = 0x49;
  (*(volatile u16 *)0x06063102) = 0x4a;
  (*(volatile u16 *)0x06063108) = 0x4b;
  (*(volatile u16 *)0x0606310E) = 0x4c;
  f_0606228C(0x60630fc);
  iVar2 = f_06061530(0x14d);
  *(dword *)(iVar2 + 0x10) = 0xfddc0000;
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  iVar2 = f_06061530(0x14e);
  *(dword *)(iVar2 + 0x10) = 0xfddc0000;
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  iVar2 = f_06061530(0x14c);
  *(dword *)(iVar2 + 0x10) = 0xfddc0000;
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  iVar2 = f_06061530(0x14b);
  *(dword *)(iVar2 + 0x10) = 0xfddc0000;
  a3 = FN1ST(0x060128E8);
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  s1st_sound_cmd(0xfb);
  iVar2 = x012_unit_path_to(0x93);
  (*(volatile u32 *)0x060678E0) = *(undefined4 *)(iVar2 + 0xc);
  (*(volatile u32 *)0x060678E4) = *(undefined4 *)(iVar2 + 0x10);
  (*(volatile u32 *)0x060678E8) = *(undefined4 *)(iVar2 + 0x14);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  *(dword *)(iVar2 + 0xc) = 0x80000000;
  *(undefined4 *)(iVar2 + 0x10) = 0;
  *(dword *)(iVar2 + 0x14) = 0x80000000;
  *(dword *)(iVar2 + 0x3c) = 0x80000000;
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  *(dword *)(iVar2 + 0x44) = 0x80000000;
  iVar1 = x012_unit_path_to(0x94);
  (*(volatile u32 *)0x060678EC) = *(undefined4 *)(iVar1 + 0xc);
  (*(volatile u32 *)0x060678F0) = *(undefined4 *)(iVar1 + 0x10);
  (*(volatile u32 *)0x060678F4) = *(undefined4 *)(iVar1 + 0x14);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  *(dword *)(iVar1 + 0xc) = 0x80000000;
  *(undefined4 *)(iVar1 + 0x10) = 0;
  *(dword *)(iVar1 + 0x14) = 0x80000000;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  FUN_06070480(0x93);
  FUN_06070480(0x94);
  s1st_DEC0(0x100000);
  s1st_task_remove(FN(0x0605FE18));
  s1st_task_remove(FN(0x0605F910));
  (*(volatile u32 *)0x06023AF4) = 0xa0;
  iVar2 = 0;
  iVar1 = 0;
  x012_unit_clear_status(0, 0x0, 0x0);
  s1st_fade_wait();
  x012_cost_fill(0x3c,iVar1,iVar2,0x6070000);
  x002_flag_clear(0x13f);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F910) void f_0605F910(void)
{
  *(short *)((*(volatile u32 *)0x0603CA80) + 2) = *(short *)((*(volatile u32 *)0x0603CA80) + 2) - 0x100;
  return;
}

ORIG(0x0605F928) void f_0605F928(void)
{
  int iVar1;
  code *pcVar2;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x208);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x209), iVar1 == 0)) {
    iVar1 = s1st_rand_n(100);
    if (iVar1 < 0x32) {
      pcVar2 = (code *)FN(0x0605F9A4);
    }
    else {
LAB_0605f976:
      pcVar2 = (code *)FN(0x0605F9E0);
    }
  }
  else {
    iVar1 = x002_flag_test(0x208);
    if (iVar1 != 0) {
      iVar1 = x002_flag_test(0x209);
      if (iVar1 != 0) goto LAB_0605f97c;
      goto LAB_0605f976;
    }
    pcVar2 = (code *)FN(0x0605F9A4);
  }
  (*pcVar2)();
LAB_0605f97c:
  x002_cutscene_end();
  return;
}

ORIG(0x0605F9A4) void f_0605F9A4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{

  
  (*(volatile u32 *)0x06023B04) = 0x992;
  x012_list_spell_targets(0x86,0x80,param_3,param_4);
  x012_e19(0x86,0x80);
  return;
}

ORIG(0x0605F9E0) void f_0605F9E0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{

  
  (*(volatile u32 *)0x06023B04) = 0x990;
  x012_list_spell_targets(0x87,0x80,param_3,param_4);
  x012_e19(0x87,0x80);
  return;
}

ORIG(0x0605FA1C) void f_0605FA1C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  word wVar1;
  int iVar2;


  
  x002_cutscene_begin();
  iVar2 = x002_flag_test(0x208);
  if ((iVar2 == 0) && (iVar2 = x002_flag_test(0x209), iVar2 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x994;
    iVar2 = 0x80;
    x012_e19(0x87,0x80);
    x012_e19(0x86,0x80);
    x012_cost_fill(0x14);
    x012_e19(0x87,0x80);
    x012_e19(0x86,0x80);
  }
  else {
    iVar2 = x002_flag_test(0x208);
    if (iVar2 == 0) {
      wVar1 = 0x86;
      (*(volatile u32 *)0x06023B04) = 0x999;
    }
    else {
      iVar2 = x002_flag_test(0x209);
      if (iVar2 != 0) goto LAB_0605faa4;
      (*(volatile u32 *)0x06023B04) = 0x998;
      wVar1 = 0x87;
    }
    x012_e19((int)(short)wVar1,0x80);
  }
LAB_0605faa4:
  x002_flag_set(0x201);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FAF4) void f_0605FAF4(int param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a6;
  x012_e19(param_1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FB30) void f_0605FB30(int param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a7;
  x012_e19(param_1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FB6C) void f_0605FB6C(int param_1)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,06070000=0,060700E4=0,06070150=0x60e0000,06070180=0,060701A4=0,060701B0=0,060701D4=0,060701E0=0,060701EC=0,060701F8=0,0607024C=0,06070288=0,0607036C=0,06070474=0 --nargs 0602A330=0,0602A33C=0,06070000=1,060700E4=2,06070150=1,06070180=1,060701A4=3,060701B0=2,060701D4=2,060701E0=2,060701EC=2,060701F8=2,0607024C=2,06070288=0,0607036C=1,06070474=2 */
  /* cutscene stubs as the pipeline's, plus 06070474: in the battle the X012 module sits there, where that address is the middle of a function; the original runs it as the call and both versions then stop at its junk, with stack writes that depend on the saved registers */
  int iVar1;
  dword dVar2;
  dword param_3;
  int a1;


  
  x002_cutscene_begin();
  iVar1 = 1;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7800;
  x012_ai_strategy_magic(0x40,1);
  x012_occ_clear();
  x012_cost_fill(0x1e);
  iVar1 = 0x3e;
  x012_unit_set_trigger_mask(0x40,0x3e);
  x012_cost_fill(0x1e);
  if ((s8)param_1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a9;
    a1 = 0x80;
    iVar1 = a1;
    x012_e19(0x40,0x80);
    x012_cost_fill(10);
    s1st_sound_cmd(0x213);
    s1st_sound_cmd(0x260);
    x012_tile_is_free(0x3c);
    iVar1 = x012_unit_path_to(0x3e);
    if (iVar1 != 0) {
      param_3 = *(dword *)(iVar1 + 0x14);
      x012_ai_strategy_item(0x41,*(int *)(iVar1 + 0xc),param_3);
    }
    iVar1 = 1;
    x012_e36(0x41,1);
    iVar1 = x012_unit_path_to(0x41);
    *(dword *)(iVar1 + 0x20) = 0x1c000;
    iVar1 = 1;
    x012_e41(0x3e, 0x1);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    iVar1 = 3;
    x012_ai_approach_attack(0x3e,3);
    x012_cost_fill(0x1e);
    dVar2 = 0x10000000;
    param_3 = dVar2;
    x012_ai_strategy_item(0x41,0x10000000,0x10000000);
    s1st_sound_cmd(0xfb);
    x012_cost_fill(2);
    s1st_sound_cmd(0x212);
    iVar1 = 0;
    x012_e41(0x3e, 0x0);
    x012_cost_fill(0x3c);
    iVar1 = 0;
    FUN_06070474(0x40, 0x0);
    x012_cost_fill(0x14);
    iVar1 = 2;
    x012_unit_has_held_triggers(0x40, 0x2);
    x012_ai_return_home(0x40);
    x012_cost_fill(10);
    x012_unit_set_trigger_mask(0x40,0x14);
    (*(volatile u32 *)0x06023B04) = 0x9ab;
    x012_e19(0x40,0x80);
  }
  else if ((s8)param_1 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x9a9;
    iVar1 = 0x80;
    x012_e19(0x40,0x80);
    x012_cost_fill(10);
    s1st_sound_cmd(0x213);
    s1st_sound_cmd(0x260);
    x012_tile_is_free(0x3c);
    iVar1 = x012_unit_path_to(0x3e);
    if (iVar1 != 0) {
      param_3 = *(dword *)(iVar1 + 0x14);
      x012_ai_strategy_item(0x41,*(int *)(iVar1 + 0xc),param_3);
    }
    iVar1 = 1;
    x012_e36(0x41,1);
    iVar1 = x012_unit_path_to(0x41);
    *(dword *)(iVar1 + 0x20) = 0x1c000;
    iVar1 = 1;
    x012_e41(0x3e, 0x1);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x22e);
    iVar1 = 3;
    x012_ai_approach_attack(0x3e,3);
    x012_cost_fill(0x1e);
    dVar2 = 0x10000000;
    param_3 = dVar2;
    x012_ai_strategy_item(0x41,0x10000000,0x10000000);
    s1st_sound_cmd(0xfb);
    x012_cost_fill(2);
    s1st_sound_cmd(0x212);
    a1 = 0;
    x012_e41(0x3e, 0x0);
    iVar1 = x002_flag_test(0x20e);
    if (iVar1 != 0) {
      iVar1 = x012_unit_path_to(0x3e);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = x012_unit_path_to(0x3f);
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      a1 = 1;
      x012_e36(0x3f,1);
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9aa;
    a1 = 0x80;
    x012_e19(0x40,0x80);
  }
  x012_cost_fill(0x3c);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FE18) void f_0605FE18(void)
{
  s1st_A234(0,0);
  s1st_15676();
  s1st_slTranslate((*(volatile u32 *)0x06063120),(*(volatile u32 *)0x0606311C),(*(volatile u32 *)0x06063118));
  s1st_09A64(-0x28);
  s1st_09D28();
  s1st_09D50();
  s1st_15650();
  (*(volatile u32 *)0x06063120) = (*(volatile u32 *)0x06063120) - 0x180000;
  (*(volatile u32 *)0x0606311C) = (*(volatile u32 *)0x0606311C) + 0xa0000;
  return;
}

ORIG(0x0605FE9C) undefined1 f_0605FE9C(int param_1,int *param_2,int *param_3)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  undefined1 uVar6;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  uVar6 = 0;
  iVar1 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar5 = 0;
  if (0 < iVar1) {
    do {
      iVar2 = x002_get_unit_record((int)*psVar4);
      if (0 < *(short *)(iVar2 + 0x82)) {
        iVar3 = 0;
        do {
          if (*(short *)(iVar2 + 0x30) == param_1) {
            *param_2 = (int)*psVar4;
            *param_3 = iVar3;
            uVar6 = 1;
            break;
          }
          iVar3 = iVar3 + 1;
          iVar2 = iVar2 + 2;
        } while (iVar3 < 4);
      }
      iVar5 = iVar5 + 1;
      psVar4 = psVar4 + 1;
    } while (iVar5 < iVar1);
  }
  return uVar6;
}

ORIG(0x06061764) undefined4 f_06061764(short param_1)
{
  u32 pipe_frame[83];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  int iVar6;
  uint a0;
  
  iVar6 = (int)param_1;
  if (iVar6 == 0x83) {
LAB_060618a4:
    iVar3 = x002_get_unit_record(iVar6);
    if ((*(uint *)(iVar3 + 0x74) & 0xf) == 0) {
      return 0;
    }
    iVar3 = x012_AI(0,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((undefined1 *)((u8 *)pipe_frame + 0x128)),0,0);
    if ((short)iVar3 != 0) {
LAB_06061914:
      iVar3 = 2;
LAB_06061918:
      x012_unit_set_ai_mode(iVar6,iVar3);
      iVar6 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[0]);
      x012_ai_set_point(1,(u8)((uint)*(byte *)(iVar6 + 0x7c)),(u8)((uint)*(byte *)(iVar6 + 0x7e)));
      return 0;
    }
  }
  else {
    if (iVar6 < 0x84) {
      if (iVar6 == 0x80) {
        iVar3 = x002_get_unit_record(0x86);
        sVar1 = *(short *)(iVar3 + 0x82);
      }
      else {
        if (iVar6 < 0x81) {
          if (iVar6 != 0x20) {
            return 0;
          }
          iVar3 = x002_get_unit_record(0x20);
          a0 = (uint)*(byte *)(iVar3 + 0x47);
          iVar4 = x002_get_unit_record(a0);
          if (*(short *)(iVar4 + 0x82) < 1) {
            bVar5 = f_06061D3C();
            *(byte *)(iVar3 + 0x47) = bVar5;
            a0 = (uint)bVar5;
          }
          if (*(char *)(iVar3 + 0x98) == '\x02') {
            iVar3 = x002_get_unit_record(a0);
            bVar2 = *(char *)(iVar3 + 0x98) == '\x04';
          }
          else {
            iVar3 = x002_get_unit_record(a0);
            bVar2 = *(char *)(iVar3 + 0x98) == '\x02';
          }
          if (!bVar2) {
            return 0;
          }
          goto LAB_06061a50;
        }
        if (iVar6 != 0x81) {
          if (iVar6 != 0x82) {
            return 0;
          }
          iVar3 = x002_get_unit_record(0x82);
          if ((*(uint *)(iVar3 + 0x74) & 0xf) < 2) {
            return 0;
          }
          iVar3 = x012_AI(2,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((undefined1 *)((u8 *)pipe_frame + 0x128)),0,0);
          if ((short)iVar3 == 0) {
            iVar4 = x002_get_unit_record(0x86);
            iVar3 = 3;
            if ((int)((int)*(short *)(iVar4 + 0x10) +
                     (uint)(((int)*(short *)(iVar4 + 0x10) & 0x80000000U) != 0)) >> 1 <
                (int)*(short *)(iVar4 + 0x82)) {
              iVar3 = 2;
            }
            goto LAB_06061a54;
          }
          iVar3 = 3;
          goto LAB_06061918;
        }
        iVar3 = x002_get_unit_record(0x87);
        sVar1 = *(short *)(iVar3 + 0x82);
      }
      iVar3 = 0xf;
      if (0 < sVar1) {
        return 0;
      }
      goto LAB_06061a54;
    }
    if (iVar6 == 0x9f) {
      iVar3 = x012_AI(2,0,0,0,0);
      if ((short)iVar3 != 1) {
        return 0;
      }
      iVar4 = x002_get_unit_record(0x96);
      iVar3 = 2;
      if (0 < *(short *)(iVar4 + 0x82)) goto LAB_06061a54;
      iVar4 = x002_get_unit_record(0x97);
      iVar3 = 3;
      if (0 < *(short *)(iVar4 + 0x82)) goto LAB_06061a54;
    }
    else if (iVar6 < 0xa0) {
      if (iVar6 == 0x85) goto LAB_060618a4;
      if (iVar6 != 0x86) {
        return 0;
      }
      iVar3 = x002_get_unit_record(0x86);
      if ((*(uint *)(iVar3 + 0x74) & 0xf) == 0) {
        return 0;
      }
      iVar3 = x012_AI(1,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((undefined1 *)((u8 *)pipe_frame + 0x128)),0,0);
      if ((short)iVar3 != 0) goto LAB_06061914;
      iVar4 = x002_get_unit_record(0x87);
      iVar3 = 2;
      if ((int)*(short *)(iVar4 + 0x82) <=
          (int)((int)*(short *)(iVar4 + 0x10) +
               (uint)(((int)*(short *)(iVar4 + 0x10) & 0x80000000U) != 0)) >> 1) goto LAB_06061a54;
    }
    else {
      if (0xa1 < iVar6) {
        return 0;
      }
      iVar3 = x012_AI(1,0,0,0,0);
      if ((short)iVar3 != 1) {
        return 0;
      }
      iVar3 = x002_get_unit_record(0x98);
      if (*(short *)(iVar3 + 0x82) < 1) {
        iVar4 = x002_get_unit_record(0x99);
        iVar3 = 2;
        if (*(short *)(iVar4 + 0x82) < 1) {
          iVar3 = 3;
        }
        goto LAB_06061a54;
      }
    }
  }
LAB_06061a50:
  iVar3 = 1;
LAB_06061a54:
  x012_unit_set_ai_mode(iVar6,iVar3);
  return 0;
}

ORIG(0x06061B58) undefined4 f_06061B58(short param_1,int param_2,int param_3,short param_4)
{
  short *psVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = (int)param_1;
  iVar4 = (int)param_4;
  if ((iVar3 - 0x80U & 0xffff) < 6) {
    iVar5 = 0;
    do {
      iVar2 = 0;
      if (0 < iVar4) {
        do {
          if ((int)*(short *)(param_2 + iVar2 * 2) ==
              *(char *)(iVar5 + iVar3 * 7 + 0x6064f78U) + 0x80) {
            psVar1 = (short *)(iVar2 * 2 + param_3);
            *psVar1 = *psVar1 + 0xf;
            return 0;
          }
          iVar2 = (int)(short)((short)iVar2 + 1);
        } while (iVar2 < iVar4);
      }
      iVar5 = (int)(short)((short)iVar5 + 1);
    } while (iVar5 < 6);
  }
  else {
    iVar5 = 0;
    if ((iVar3 - 0x86U & 0xffff) < 6) {
      if (0 < iVar4) {
        do {
          if ((ushort)(*(short *)(param_2 + iVar5 * 2) - 0x80U) < 6) {
            psVar1 = (short *)(iVar5 * 2 + param_3);
            *psVar1 = *psVar1 + 0xf;
          }
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < iVar4);
      }
    }
    else if (((iVar3 - 0x8cU & 0xffff) < 7) && (0 < iVar4)) {
      do {
        if (*(short *)(param_2 + iVar5 * 2) < 0x80) {
          psVar1 = (short *)(iVar5 * 2 + param_3);
          *psVar1 = *psVar1 + 10;
        }
        iVar5 = (int)(short)((short)iVar5 + 1);
      } while (iVar5 < iVar4);
    }
  }
  return 0;
}

ORIG(0x06061EC4) undefined4 f_06061EC4(undefined4 param_1,int param_2)
{
  u32 pipe_frame[30];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  
  iVar5 = 0;
  sVar4 = 0;
  do {
    iVar1 = x012_unit_set_ai_byte3((s16)((int)(short)(sVar4 + 0x80U)),param_2);
    param_2 = -12;   /* the export returns with r5 = -12 (its field index), which the original passes on to the next unit */
    if ((short)iVar1 != 0) {
      ((short *)((u8 *)pipe_frame + 0x0))[iVar5] = sVar4 + 0x80U;
      iVar5 = (int)(short)((short)iVar5 + 1);
    }
    sVar4 = sVar4 + 1;
  } while (sVar4 < 0x3c);
  iVar1 = 0;
  if (iVar5 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    uVar2 = 1;
    if (0 < iVar5) {
      do {
        iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar1]);
        if (0 < *(short *)(iVar3 + 0x82)) {
          return 0;
        }
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < iVar5);
      uVar2 = 1;
    }
  }
  return uVar2;
}

