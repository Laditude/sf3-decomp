/* X1KANSHO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_C91C ((s32 (*)())FN1ST(0x0600C91C))
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_isqrt ((s32 (*)())FN1ST(0x0600A6B8))
#define s1st_sqrtfx ((s32 (*)())FN1ST(0x0600A6E4))
#define x002_group_counter ((s32 (*)())0x0602A3B4)
#define x002_group_counter_set ((s32 (*)())0x0602A3C0)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define FUN_06010c70 ((s32 (*)())0x06010C70)
#define FUN_06010d20 ((s32 (*)())0x06010D20)
#define FUN_060111bc ((s32 (*)())0x060111BC)
#define FUN_06011f90 ((s32 (*)())0x06011F90)
#define FUN_060120ec ((s32 (*)())0x060120EC)
#define FUN_060124d0 ((s32 (*)())0x060124D0)
#define FUN_06012508 ((s32 (*)())0x06012508)
#define FUN_06012784 ((s32 (*)())0x06012784)
#define FUN_060128f0 ((s32 (*)())0x060128F0)
#define FUN_06014138 ((s32 (*)())0x06014138)
#define FUN_06014308 ((s32 (*)())0x06014308)
#define FUN_06014390 ((s32 (*)())0x06014390)
#define FUN_06014494 ((s32 (*)())0x06014494)
#define FUN_060156c8 ((s32 (*)())0x060156C8)
#define FUN_060156f8 ((s32 (*)())0x060156F8)
#define FUN_0601571e ((s32 (*)())0x0601571E)
#define FUN_060157e8 ((s32 (*)())0x060157E8)
#define FUN_06016eac ((s32 (*)())0x06016EAC)
#define FUN_06020ebc ((s32 (*)())0x06020EBC)
#define FUN_0604415c ((s32 (*)())0x0604415C)
#define FUN_0605480c ((s32 (*)())0x0605480C)
#define FUN_060548d8 ((s32 (*)())0x060548D8)
#define f_0605EAD0 ((s32 (*)())FN(0x0605EAD0))
#define f_0605EAFC ((s32 (*)())FN(0x0605EAFC))
#define f_0605EB38 ((s32 (*)())FN(0x0605EB38))
#define f_0605EBB8 ((s32 (*)())FN(0x0605EBB8))
#define f_0605ECD0 ((s32 (*)())FN(0x0605ECD0))
#define f_0605ED00 ((s32 (*)())FN(0x0605ED00))
#define f_0605ED78 ((s32 (*)())FN(0x0605ED78))
#define f_06061840 ((s32 (*)())FN(0x06061840))
void f_0605E06C(void);
int f_0605E410(int param_1,int param_2);
int f_0605E530(int param_1);
undefined4 f_0605EB5C(void);
void f_0605EBBC(void);
int f_0605EC14(void);
int f_0605EC6C(void);
int f_0605ED30(short *param_1);
int f_0605EDBC(int param_1);
undefined4 f_0605F0D8(int param_1);
undefined4 f_0605FA08(short *param_1,int param_2);
void f_0605FBF8(void);
dword f_0605FC24(void);
undefined4 f_0606038C(void);
undefined4 f_06060C38(void);
void f_06060F88(void);
void f_060610D4(uint param_1,int param_2);
void f_06061754(int param_1,int param_2);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  FUN_060124d0(0x2a8,0);
  FUN_060124d0(0x1b9,0);
  (*(volatile u32 *)0x06023B94) = 0x974;
  while ((*(volatile u16 *)0x06021554) != 0) {
    FUN_060111bc(1);
  }
  iVar1 = (*(code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    FUN_060124d0(0x2a8,0x200000);
    FUN_060124d0(0x1b9,0x6078000);
    FUN_060120ec();
    x033_new_game();
    x002_scene_load_files(0x5d);
    FUN_060120ec();
  }
  else {
    FUN_06011f90();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E410) int f_0605E410(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  FUN_06012508(0x1ba,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  FUN_060120ec();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1,0x959);
      break;
    case 2:
      x033_level_to(param_2 + 6,0x959);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = x002_force_list(2,0);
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

ORIG(0x0605E530) int f_0605E530(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0xd;
  iVar2 = 0;
  do {
    iVar1 = x002_force_nibble_get(iVar2 << 2);
    if (iVar1 == param_1) {
      iVar3 = iVar3 + -1;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x3c);
  if (iVar3 < 1) {
    iVar3 = 1;
  }
  return iVar3;
}

ORIG(0x0605EB5C) undefined4 f_0605EB5C(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0605480c();
  if ((((iVar1 != 0) && ((*(byte *)(iVar1 + 0x5c) & 0xf) == 1)) && (*(int *)(iVar1 + 0x58) != 0)) &&
     ((int)*(short *)(*(int *)(iVar1 + 0x58) + 0x22) - 200U < 0x100)) {
    uVar2 = f_0605EB38((int)*(short *)(*(int *)(iVar1 + 0x58) + 0x22) - 200);
    return uVar2;
  }
  return 0;
}

/* 12, the count f_0605EDBC compares f_0605ED30(0) with (its C is the original's two instructions, rts; mov #12,r0,
 * which is why funcdiff listed no result for it: nothing differs to compare) */
ORIG(0x0605EBB8) s32 kansho_count_12(void)
{
    return 12;
}

ORIG(0x0605EBBC) void f_0605EBBC(void)
{
  int iVar1;
  int a0;
  int a0_00;
  int a0_01;
  
  a0 = 0;
  a0_00 = 0;
  do {
    iVar1 = x002_group_counter(a0);
    a0_01 = a0_00;
    if ((short)iVar1 != 0) {
      a0_01 = a0_00 + 1;
      x002_group_counter_set(a0_00,(int)(short)iVar1);
    }
    a0 = a0 + 1;
    a0_00 = a0_01;
  } while (a0 < 0xc);
  for (; a0_01 < 0xc; a0_01 = a0_01 + 1) {
    x002_group_counter_set(a0_01,0);
  }
  return;
}

ORIG(0x0605EC14) int f_0605EC14(void)
{
  int a1;
  int iVar1;
  int a0;
  
  a1 = f_0605EAFC();
  a0 = 0;
  if (a1 - 1U < 0xff) {
    do {
      iVar1 = x002_group_counter(a0);
      if (iVar1 == 0) {
        x002_group_counter_set(a0,a1);
        return a0;
      }
      a0 = a0 + 1;
    } while (a0 < 0xc);
  }
  return -1;
}

ORIG(0x0605EC6C) int f_0605EC6C(void)
{
  int iVar1;
  int iVar2;
  int a0;
  
  iVar1 = f_0605EAFC();
  a0 = 0;
  if (iVar1 - 1U < 0xff) {
    do {
      iVar2 = x002_group_counter(a0);
      if (iVar2 == iVar1) {
        x002_group_counter_set(a0,0);
        f_0605EBBC();
        return a0;
      }
      a0 = a0 + 1;
    } while (a0 < 0xc);
  }
  return -1;
}

ORIG(0x0605ED30) int f_0605ED30(short *param_1)
{
  int iVar1;
  int a0;
  int iVar2;
  
  iVar2 = 0;
  a0 = 0;
  do {
    iVar1 = x002_group_counter(a0);
    if (((short)iVar1 != 0) && (iVar2 = iVar2 + 1, param_1 != (short *)0x0)) {
      *param_1 = (short)iVar1;
      param_1 = param_1 + 1;
    }
    a0 = a0 + 1;
  } while (a0 < 0xc);
  if (param_1 != (short *)0x0) {
    *param_1 = -1;
  }
  return iVar2;
}

ORIG(0x0605EDBC) int f_0605EDBC(int param_1)
{
  word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  
  iVar2 = f_0605EAD0();
  if (((param_1 == iVar2) && (*(*(u16 *volatile *)0x060548E4) == 0)) && (0 < (*(u16 *volatile *)0x060548E4)[3])) {
    iVar2 = (int)(*(u16 *volatile *)0x060548E4)[4];
    if (iVar2 < 0x80) {
      return 0;
    }
    iVar3 = x002_get_unit_record(iVar2);
    if (*(short *)(iVar3 + 0x82) < 1) {
      iVar3 = f_0605EAFC(*(undefined1 *)(iVar3 + 0x78));
      if (iVar3 == 0) {
        return 0;
      }
      iVar4 = f_0605EBB8();
      iVar5 = f_0605ED30(0);
      if (iVar4 <= iVar5) {
        return 0;
      }
      iVar4 = f_0605ECD0(iVar2);
      if (iVar4 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar2,0);
        x022_wait(0xf);
        x022_camera_follow(iVar2,1);
        x022_actor_turn_toward(iVar2,param_1);
        x022_wait(0xf);
        uVar6 = f_0605EB38(iVar3);
        f_0605ED78(iVar2,uVar6);
        x003_msg_arg_set(iVar2,1);
        (*(volatile u32 *)0x06023B94) = 0x984;
        x022_say(-1,0x80);
        while ((*(volatile u16 *)0x06021554) != 0) {
          FUN_060111bc(1);
        }
        iVar3 = (*(code *)0x606809c)(0);
        x003_windows_close_all();
        if (iVar3 == 0) {
          iVar3 = x022_actor_get(param_1, 0x1);
          x022_actor_walk_to(iVar2,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
          x022_actor_wait_move(iVar2);
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar2,0x10000000,0x10000000);
          x003_msg_arg_set(param_1,1);
          x003_msg_arg_set(iVar2,1);
          (*(volatile u32 *)0x06023B94) = 0x984;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar2,0x10000000,0x10000000);
          x003_msg_arg_set(iVar2,1);
          (*(volatile u32 *)0x06023B94) = 0x985;
          x022_say(-1,0x80);
          f_0605ED00(iVar2);
          wVar1 = 0x103;
        }
        FUN_060128f0(wVar1);
        FUN_06012784();
        FUN_060111bc(2);
        x003_windows_close_all();
        FUN_060548d8(iVar2);
        iVar3 = x002_get_unit_record(iVar2);
        *(undefined1 *)(iVar3 + 0x99) = 0;
        iVar3 = x002_get_unit_record(iVar2);
        *(undefined1 *)(iVar3 + 0x98) = 0;
        x002_cutscene_end();
        iVar3 = 0x80;
        do {
          iVar4 = x002_get_unit_record(iVar3);
          if (((*(short *)(iVar4 + 0x82) == 0) && (*(char *)(iVar4 + 0x99) != '\0')) &&
             (((int)*(char *)(iVar4 + 0xf) & 0x80U) != 0)) {
            f_0605ED00(iVar3);
          }
          iVar3 = iVar3 + 1;
        } while (iVar3 < 0xbc);
        return iVar2;
      }
    }
  }
  return 0;
}

ORIG(0x0605F0D8) undefined4 f_0605F0D8(int param_1)
{
  int iVar1;
  int iVar2;
  dword dVar3;
  code *pcVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = *(int *)(param_1 + 0x6c);
  if (iVar2 != 0) {
    iVar1 = *(int *)(iVar2 + 0xc) - *(int *)(param_1 + 0xc);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xffff;
    }
    iVar1 = (int)(short)((uint)iVar1 >> 0x10);
    iVar2 = *(int *)(iVar2 + 0x14) - *(int *)(param_1 + 0x14);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xffff;
    }
    iVar6 = (int)(short)((uint)iVar2 >> 0x10);
    iVar2 = s1st_isqrt(iVar1 * iVar1 + iVar6 * iVar6);
    iVar5 = (int)*(short *)(param_1 + 0x68);
    if (iVar2 < iVar5) {
      iVar2 = 1;
    }
    else {
      dVar3 = 0x100000;
      pcVar4 = (code *)0x6020ebc;
      iVar2 = FUN_06020ebc(iVar1 * 0x100000,iVar5);
      iVar1 = *(int *)(param_1 + 0xc);
      iVar5 = (*pcVar4)(iVar6 * dVar3,iVar5);
      x005_obj_move_to(param_1,iVar1 + iVar2,*(int *)(param_1 + 0x10),
                       *(int *)(param_1 + 0x14) + iVar5);
      iVar2 = 2;
    }
    x005_obj_set_anim(param_1,iVar2);
  }
  return 1;
}

ORIG(0x0605FA08) undefined4 f_0605FA08(short *param_1,int param_2)
{
  u32 pipe_frame[20];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar1 = x002_flag_test(0x113);
  if (iVar1 == 1) {
    uVar4 = 1;
  }
  else {
    FUN_060156c8();
    iVar1 = *(short *)((*(volatile u32 *)0x06063348) + 0x10) * 0x20000;
    (*(int *)((u8 *)pipe_frame + 0x18)) = (int)(*(volatile u16 *)0x06063510) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(*(volatile u16 *)0x06063554) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x20)) = (int)(*(volatile u16 *)0x06063518) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x24)) = (int)(*(volatile u16 *)0x0606351A) << 0x10;
    if (*param_1 != -1) {
      do {
        if (-1 < *param_1) {
          s1st_CC60(param_2 + 4);
          if ((*(volatile u8 *)0x06063558) == '\x01') {
            FUN_060156c8();
            s1st_slCalcPoint(0,0,0,(int)&(*(int *)((u8 *)pipe_frame + 0xC)));
            s1st_CC60(0x6063520);
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0xC)),(*(int *)((u8 *)pipe_frame + 0x10)),(*(int *)((u8 *)pipe_frame + 0x14)),(int)&(*(int *)((u8 *)pipe_frame + 0xC)));
            FUN_060156f8();
            if (((((*(int *)((u8 *)pipe_frame + 0xC)) < (*(int *)((u8 *)pipe_frame + 0x18))) || ((*(int *)((u8 *)pipe_frame + 0x14)) < (*(int *)((u8 *)pipe_frame + 0x1C)))) || ((*(int *)((u8 *)pipe_frame + 0x20)) < (*(int *)((u8 *)pipe_frame + 0xC)))) ||
               ((*(int *)((u8 *)pipe_frame + 0x24)) < (*(int *)((u8 *)pipe_frame + 0x14)))) goto LAB_0605fb58;
          }
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0;
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0;
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0;
          if (*(char *)((int)param_1 + 3) == '\x01') {
            iVar2 = s1st_C91C((int)&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),iVar1);
            if (-1 < iVar2) {
              iVar2 = *(int *)(*(int *)(param_2 + 0x34) + 0x20);
LAB_0605fb42:
              if ((iVar2 != 0) && (iVar2 - 0x200001U < 0x5eeffff)) {
                FUN_060157e8();
              }
            }
          }
          else {
            iVar2 = *(int *)(param_2 + 0x34);
            if ((*(byte *)(iVar2 + 0x5c) & 0xf) == 3) {
              iVar3 = s1st_C91C((int)&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),iVar1);
              if (-1 < iVar3) {
                iVar2 = *(int *)(iVar2 + 0x58);
                goto LAB_0605fb42;
              }
            }
          }
        }
LAB_0605fb58:
        param_1 = param_1 + 4;
        param_2 = param_2 + 0x38;
      } while (*param_1 != -1);
    }
    uVar4 = FUN_060156f8();
  }
  return uVar4;
}

ORIG(0x0605FBF8) void f_0605FBF8(void)
{
  int iVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06063514) = 0x6053800;
  iVar2 = 0;
  iVar1 = 0;
  do {
    iVar2 = iVar2 + 1;
    *(dword *)((*(volatile u32 *)0x06063514) + iVar1 + 0x1c) = 0x7fffffff;
    iVar1 = iVar1 + 0x24;
  } while (iVar2 < 0x60);
  return;
}

ORIG(0x0605FC24) dword f_0605FC24(void)
{
  bool bVar1;
  dword dVar2;
  int iVar3;
  dword dVar4;
  
  dVar4 = 0;
  dVar2 = 0x6053800;
  iVar3 = 0;
  do {
    if (*(dword *)(dVar2 + 0x1c) == 0x7fffffff) {
      bVar1 = dVar2 == 0;
      dVar4 = dVar2;
      goto LAB_0605fc48;
    }
    iVar3 = iVar3 + 1;
    dVar2 = dVar2 + 0x24;
  } while (iVar3 < 0x60);
  bVar1 = true;
LAB_0605fc48:
  if (bVar1) {
    FUN_06014494(0xb);
  }
  return dVar4;
}

ORIG(0x0606038C) undefined4 f_0606038C(void)
{
  (*(volatile u32 *)0x06063560) = FUN_0604415c();
  return (*(volatile u32 *)0x06063560);
}

ORIG(0x06060C38) undefined4 f_06060C38(void)
{
  undefined4 uVar1;
  
  uVar1 = 1;
  if ((*(volatile u8 *)0x060FFC13) != '\x01') {
    FUN_06016eac(0x25f00800,0x6063570,0x200);
    uVar1 = FUN_06010d20(FN(0x06060C38));
  }
  return uVar1;
}

/* 0x06060F88 stays original (10 Nov 2026, round 10): it calls 0x06014308, the last three instructions of 1ST's
 * s1st_debug_print (lds.l @r15+,pr; rts; mov.l @r15+,r8), so the original returns through the first words of its
 * own frame (filled by f_06061840 from 0x06060F40). The C's frame is laid out otherwise, so the call can't behave
 * the same (funcdiff: r7 left over, and the original ends without returning). */
#if 0
ORIG(0x06060F88) void f_06060F88(void)
{
  u32 pipe_frame[24];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  f_06061840(((undefined1 *)((u8 *)pipe_frame + 0x0)),0x6060f40,0xe);
  x002_cutscene_begin();
  x022_cutscene_start((int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  x022_actor_set_anim(0x3e,0);
  (*(volatile u32 *)0x06063770) = x022_actor_get(0x3d);
  (*(volatile u32 *)0x06063774) = x022_actor_get(0x3e);
  *(undefined1 *)((*(volatile u32 *)0x06063770) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06063774) + 0x5d) = 0;
  iVar1 = (*(volatile u32 *)0x06063770);
  *(undefined4 *)((*(volatile u32 *)0x06063770) + 0xc) = (*(volatile u32 *)0x06023B70);
  *(undefined4 *)(iVar1 + 0x10) = (*(volatile u32 *)0x06023B74);
  *(undefined4 *)(iVar1 + 0x14) = (*(volatile u32 *)0x06023B78);
  iVar1 = (*(volatile u32 *)0x06063774);
  *(undefined4 *)((*(volatile u32 *)0x06063774) + 0xc) = (*(volatile u32 *)0x06023B60);
  *(undefined4 *)(iVar1 + 0x10) = (*(volatile u32 *)0x06023B64);
  *(undefined4 *)(iVar1 + 0x14) = (*(volatile u32 *)0x06023B68);
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x06063770),(*(volatile u32 *)0x06063774),0);
  FUN_06014308((*(volatile u32 *)0x06023B80),(*(volatile u32 *)0x06023B84));
  FUN_06014138();
  FUN_06010c70(FN(0x06061440),0x100);
  while (((*(volatile u16 *)0x06021554) & 0x800) == 0) {
    FUN_060111bc(1);
  }
  iVar1 = 7;
  do {
    FUN_06014390((*(u8 *volatile *)0x060632B0),0x10,iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x1b);
  FUN_06010d20(FN(0x06061440));
  x022_camrig_stop();
  x002_cutscene_end();
  return;
}
#endif

ORIG(0x060610D4) void f_060610D4(uint param_1,int param_2)
{
  u32 pipe_frame[17];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  dword dVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  word wVar6;
  uint uVar7;
  dword dVar8;
  
  uVar7 = param_1 & 0xffff;
  wVar6 = 0;
  (*(int *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(dword *)((u8 *)pipe_frame + 0x4)) = 0;
  dVar8 = 0x40000;
  (*(dword *)((u8 *)pipe_frame + 0x8)) = 0;
  if ((param_1 & 0x80) != 0) {
    dVar8 = 0xc0000;
  }
  if ((param_1 & 0xf000) != 0) {
    if ((uVar7 >> 0xc & 1) == 0) {
      if ((uVar7 >> 0xd & 1) == 0) {
        if (uVar7 >> 0xf == 0) {
          if ((uVar7 >> 0xe & 1) != 0) {
            wVar6 = 0x4000;
          }
        }
        else {
          wVar6 = 0xc000;
        }
      }
      else if (uVar7 >> 0xf == 0) {
        if ((uVar7 >> 0xe & 1) != 0) {
          wVar6 = 0x2000;
        }
      }
      else {
        wVar6 = 0xe000;
      }
    }
    else if (uVar7 >> 0xf == 0) {
      wVar6 = 0x8000;
      if ((uVar7 >> 0xe & 1) != 0) {
        wVar6 = 0x6000;
      }
    }
    else {
      wVar6 = 0xa000;
    }
    sVar1 = *(short *)((*(volatile u32 *)0x0603CA20) + 2);
    (*(int *)((u8 *)pipe_frame + 0x0)) = 0;
    (*(dword *)((u8 *)pipe_frame + 0x8)) = dVar8;
    FUN_0601571e();
    s1st_09ADC((int)(short)(sVar1 + wVar6 + 0x8000));
    s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(dword *)((u8 *)pipe_frame + 0x4)),(*(dword *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
    FUN_060156f8();
  }
  dVar2 = -dVar8;
  if (((param_1 & 0x20) == 0) && (dVar2 = (*(dword *)((u8 *)pipe_frame + 0x4)), (uVar7 >> 8 & 1) != 0)) {
    dVar2 = dVar8;
  }
  (*(dword *)((u8 *)pipe_frame + 0x4)) = dVar2;
  *(int *)(param_2 + 0xc) = *(int *)(param_2 + 0xc) + (*(int *)((u8 *)pipe_frame + 0x0));
  *(dword *)(param_2 + 0x10) = *(int *)(param_2 + 0x10) + (*(dword *)((u8 *)pipe_frame + 0x4));
  *(dword *)(param_2 + 0x14) = *(int *)(param_2 + 0x14) + (*(dword *)((u8 *)pipe_frame + 0x8));
  (*(int *)((u8 *)pipe_frame + 0xC)) = (*(volatile u32 *)0x06023B60) - (*(volatile u32 *)0x06023B70);
  (*(int *)((u8 *)pipe_frame + 0x10)) = (*(volatile u32 *)0x06023B64) - (*(volatile u32 *)0x06023B74);
  (*(int *)((u8 *)pipe_frame + 0x14)) = (*(volatile u32 *)0x06023B68) - (*(volatile u32 *)0x06023B78);
  (*(int *)((u8 *)pipe_frame + 0xC)) = s1st_slDivFX(0x400000,(*(int *)((u8 *)pipe_frame + 0xC)));
  (*(int *)((u8 *)pipe_frame + 0x10)) = s1st_slDivFX(0x400000,(*(int *)((u8 *)pipe_frame + 0x10)));
  (*(int *)((u8 *)pipe_frame + 0x14)) = s1st_slDivFX(0x400000,(*(int *)((u8 *)pipe_frame + 0x14)));
  iVar3 = s1st_slMulFX((*(int *)((u8 *)pipe_frame + 0xC)),(*(int *)((u8 *)pipe_frame + 0xC)));
  iVar4 = s1st_slMulFX((*(int *)((u8 *)pipe_frame + 0x10)),(*(int *)((u8 *)pipe_frame + 0x10)));
  iVar5 = s1st_slMulFX((*(int *)((u8 *)pipe_frame + 0x14)),(*(int *)((u8 *)pipe_frame + 0x14)));
  iVar3 = s1st_sqrtfx(iVar3 + iVar4 + iVar5);
  (*(int *)((u8 *)pipe_frame + 0x18)) = s1st_slDivFX(iVar3,(*(int *)((u8 *)pipe_frame + 0xC)));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = s1st_slDivFX(iVar3,(*(int *)((u8 *)pipe_frame + 0x10)));
  iVar4 = s1st_slDivFX(iVar3,(*(int *)((u8 *)pipe_frame + 0x14)));
  iVar3 = (*(volatile u32 *)0x06063770);
  iVar5 = (int)(short)(dVar8 >> 0x10);
  if ((param_1 & 0x40) == 0) {
    if ((uVar7 >> 10 & 1) == 0) {
      return;
    }
    *(int *)((*(volatile u32 *)0x06063770) + 0xc) = *(int *)((*(volatile u32 *)0x06063770) + 0xc) - (*(int *)((u8 *)pipe_frame + 0x18)) * iVar5;
    *(int *)(iVar3 + 0x10) = *(int *)(iVar3 + 0x10) - (*(int *)((u8 *)pipe_frame + 0x1C)) * iVar5;
    iVar4 = *(int *)(iVar3 + 0x14) - iVar4 * iVar5;
  }
  else {
    *(int *)((*(volatile u32 *)0x06063770) + 0xc) = *(int *)((*(volatile u32 *)0x06063770) + 0xc) + (*(int *)((u8 *)pipe_frame + 0x18)) * iVar5;
    *(int *)(iVar3 + 0x10) = *(int *)(iVar3 + 0x10) + (*(int *)((u8 *)pipe_frame + 0x1C)) * iVar5;
    iVar4 = *(int *)(iVar3 + 0x14) + iVar4 * iVar5;
  }
  *(int *)(iVar3 + 0x14) = iVar4;
  return;
}

ORIG(0x06061754) void f_06061754(int param_1,int param_2)
{
  int iVar1;
  
  (*(volatile u32 *)0x06063770) = param_1;
  (*(volatile u32 *)0x06063774) = param_2;
  x022_camrig_bind(param_1,param_2,0);
  FUN_06010c70(FN(0x06061440),0x100);
  while (((*(volatile u16 *)0x06021554) & 0x800) == 0) {
    FUN_060111bc(1);
  }
  iVar1 = 7;
  do {
    FUN_06014390((*(u8 *volatile *)0x060632B0),0x10,iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x1b);
  FUN_06010d20(FN(0x06061440));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E13C(void);

ORIG(0x0605E13C) int f_0605E13C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0x14);
  iVar1 = f_0605E410(0x3d,0x962);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B94) = 0x91f;
    x022_say(0x3d,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_FAE8 ((s32 (*)())FN1ST(0x0600FAE8))
#define FUN_06013d24 ((s32 (*)())0x06013D24)
#define FUN_060143c4 ((s32 (*)())0x060143C4)
#define FUN_060143fc ((s32 (*)())0x060143FC)
#define FUN_06044144 ((s32 (*)())0x06044144)
#define f_060601E4 ((s32 (*)())FN(0x060601E4))
#define f_060602BC ((s32 (*)())FN(0x060602BC))
#define f_060602FC ((s32 (*)())FN(0x060602FC))
#define f_06060A6C ((s32 (*)())FN(0x06060A6C))
#define f_06060C9C ((s32 (*)())FN(0x06060C9C))
undefined4 f_060603D8(void);

ORIG(0x060603D8) undefined4 f_060603D8(void)
{
  u32 pipe_frame[22];   /* the stack locals at Ghidra's offsets */
  word wVar1;
  short sVar2;
  ushort uVar3;
  bool bVar4;
  int *piVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  undefined4 pipe_r0;
  short *psVar9;
  dword dVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  
  iVar6 = x002_flag_test(0x13e);
  if (iVar6 == 1) {
    iVar6 = x002_flag_test(0x110);
    if (iVar6 == 0) {
      f_06060A6C();
      uVar7 = FUN_06010c70(FN(0x06060C38),0);
      return uVar7;
    }
    uVar7 = ((s32 (*)())f_06060C9C)();
    return uVar7;
  }
  iVar8 = x002_flag_test(0x110);
  piVar5 = (*(u8 *volatile *)0x06063560);
  iVar6 = (*(volatile u32 *)0x06063348);
  if (iVar8 == 0) {
    return 0;
  }
  if (((*(volatile u16 *)0x06021562) & 0x800) != 0) {
    *(undefined2 *)((*(u8 *volatile *)0x06063560) + 8) = **(undefined2 **)((*(volatile u32 *)0x06063348) + 8);
    *(undefined2 *)((int)piVar5 + 0x22) = *(undefined2 *)(*(int *)(iVar6 + 8) + 2);
  }
  iVar6 = x002_flag_test(0x112);
  if (iVar6 != 0) {
    if ((*(volatile s16 *)0x0606328A) != -1) {
      *(short *)((int)(*(u8 *volatile *)0x06063560) + (*(volatile s16 *)0x06063288) * 2 + 0x26) = (*(volatile s16 *)0x0606328A);
    }
    if (((*(volatile u16 *)0x06021562) & 0x800) != 0) {
      iVar6 = 0;
      if (((*(volatile u16 *)0x06021562) & 8) == 0) {
        *(undefined2 *)((int)(*(u8 *volatile *)0x06063560) + (*(volatile s16 *)0x06063288) * 2 + 0x26) =
             *(undefined2 *)(*(int *)((*(volatile u32 *)0x06063348) + 4) + (*(volatile s16 *)0x06063288) * 2);
      }
      else {
        do {
          *(undefined2 *)((int)(*(u8 *volatile *)0x06063560) + iVar6 * 2 + 0x26) =
               *(undefined2 *)(iVar6 * 2 + *(int *)((*(volatile u32 *)0x06063348) + 4));
          iVar6 = (int)(short)((short)iVar6 + 1);
        } while (iVar6 < 0x20);
      }
    }
    uVar7 = 0;
    if (((*(volatile s16 *)0x06063284) == 0) || (((*(volatile u16 *)0x06021562) & 0x80) != 0)) {
      uVar12 = 0;
      uVar11 = 0;
      if (((*(volatile u16 *)0x06021562) & 0x40) == 0) {
        if (((*(volatile u16 *)0x06021562) & 0x400) != 0) {
          uVar7 = 0xffffffff;
        }
      }
      else {
        uVar7 = 1;
      }
      if (((*(volatile u16 *)0x06021562) & 0x20) == 0) {
        if (((*(volatile u16 *)0x06021562) & 0x100) != 0) {
          uVar12 = 0xffffffff;
        }
      }
      else {
        uVar12 = 1;
      }
      if (((*(volatile u16 *)0x06021562) & 0x10) == 0) {
        if (((*(volatile u16 *)0x06021562) & 0x200) != 0) {
          uVar11 = 0xffffffff;
        }
      }
      else {
        uVar11 = 1;
      }
      if ((*(volatile u16 *)0x06021562) != 0) {
        (*(volatile s16 *)0x06063284) = 3;
      }
      if (((*(volatile u16 *)0x06021562) & 0x2000) == 0) {
        if ((((*(volatile u16 *)0x06021562) & 0x1000) != 0) && ((*(volatile s16 *)0x06063288) = (*(volatile s16 *)0x06063288) + -1, (*(volatile s16 *)0x06063288) < 0))
        {
          (*(volatile s16 *)0x06063288) = 0;
        }
      }
      else {
        (*(volatile s16 *)0x06063288) = (*(volatile s16 *)0x06063288) + 1;
        if (0x1f < (*(volatile s16 *)0x06063288)) {
          (*(volatile s16 *)0x06063288) = 0x1f;
        }
      }
      iVar6 = 0;
      if (((*(volatile u16 *)0x06021562) & 8) == 0) {
        f_060602FC(uVar7,uVar12,uVar11,(int)(*(u8 *volatile *)0x06063560) + (*(volatile s16 *)0x06063288) * 2 + 0x26);
      }
      else {
        do {
          f_060602FC(uVar7,uVar12,uVar11,(int)(*(u8 *volatile *)0x06063560) + iVar6 * 2 + 0x26);
          iVar6 = (int)(short)((short)iVar6 + 1);
        } while (iVar6 < 0x20);
      }
    }
    (*(volatile s16 *)0x0606328A) = -1;
    if (((*(volatile u16 *)0x06021562) & 0x4000) != 0) {
      psVar9 = (short *)((int)(*(u8 *volatile *)0x06063560) + (*(volatile s16 *)0x06063288) * 2 + 0x26);
      (*(volatile s16 *)0x0606328A) = *psVar9;
      *psVar9 = 0x1f;
    }
    iVar6 = 0;
    f_060602BC();
    FUN_06014390(0x60603a8,0x1c,0xd);
    do {
      if ((((*(volatile s16 *)0x06063288) == 0) && (iVar6 == 0)) || (((*(volatile s16 *)0x06063288) == 0x1f && (iVar6 == 2)))) {
        iVar8 = 0;
        do {
          FUN_06014390(0x60603b8,iVar8 + 0x1c,iVar6 + 0xe);
          iVar8 = (int)(short)((short)iVar8 + 1);
        } while (iVar8 < 0xd);
      }
      else {
        iVar8 = iVar6 + 0xe;
        uVar3 = *(ushort *)((int)(*(u8 *volatile *)0x06063560) + ((*(volatile s16 *)0x06063288) + iVar6) * 2 + 0x24);
        FUN_060143fc(uVar3 >> 10 & 0x1f,0x20,iVar8);
        FUN_060143fc(uVar3 >> 5 & 0x1f,0x1d,iVar8);
        FUN_060143fc(uVar3 & 0x1f,0x1a,iVar8);
        FUN_060143fc((int)(*(volatile s16 *)0x06063288) + iVar6 + -1,0x16,iVar8);
        if (iVar6 == 1) {
          FUN_06014390(0x60603bc,0x1a,0xf);
        }
      }
      iVar6 = (int)(short)((short)iVar6 + 1);
    } while (iVar6 < 3);
    goto LAB_06060868;
  }
  if (((*(volatile u16 *)0x06021562) & 0x1000) == 0) {
    if (((*(volatile u16 *)0x06021562) & 0x2000) != 0) {
      sVar2 = *(short *)((*(u8 *volatile *)0x06063560) + 8);
      wVar1 = 0xfd28;
      goto LAB_06060488;
    }
  }
  else {
    wVar1 = 0x2d8;
    sVar2 = *(short *)((*(u8 *volatile *)0x06063560) + 8);
LAB_06060488:
    *(word *)((*(u8 *volatile *)0x06063560) + 8) = sVar2 + wVar1;
  }
  if (((*(volatile u16 *)0x06021562) & 0x4000) == 0) {
    if (((int)(short)(*(volatile u16 *)0x06021562) & 0x8000U) != 0) {
      sVar2 = *(short *)((int)(*(u8 *volatile *)0x06063560) + 0x22);
      wVar1 = 0xfd28;
      goto LAB_060604b6;
    }
  }
  else {
    wVar1 = 0x2d8;
    sVar2 = *(short *)((int)(*(u8 *volatile *)0x06063560) + 0x22);
LAB_060604b6:
    *(word *)((int)(*(u8 *volatile *)0x06063560) + 0x22) = sVar2 + wVar1;
  }
  bVar4 = false;
  if (((*(volatile s16 *)0x06063284) != 0) && ((*(volatile s16 *)0x06063286) != 0xc)) goto LAB_06060868;
  if (((*(volatile u16 *)0x06021562) & 0x40) == 0) {
    if (((*(volatile u16 *)0x06021562) & 0x400) != 0) {
      iVar6 = *(*(u8 *volatile *)0x06063560);
      dVar10 = 0xfff80000;
      goto LAB_06060538;
    }
  }
  else {
    dVar10 = 0x80000;
    iVar6 = *(*(u8 *volatile *)0x06063560);
LAB_06060538:
    *(*(u8 *volatile *)0x06063560) = iVar6 + dVar10;
    bVar4 = true;
  }
  if (((*(volatile u16 *)0x06021562) & 0x10) == 0) {
    bVar4 = !bVar4;
    if (((*(volatile u16 *)0x06021562) & 0x200) != 0) {
      iVar6 = (*(u8 *volatile *)0x06063560)[2];
      dVar10 = 0xfff80000;
      goto LAB_06060566;
    }
  }
  else {
    dVar10 = 0x80000;
    iVar6 = (*(u8 *volatile *)0x06063560)[2];
LAB_06060566:
    (*(u8 *volatile *)0x06063560)[2] = iVar6 + dVar10;
    bVar4 = false;
  }
  if (bVar4) {
    (*(volatile s16 *)0x06063286) = 0;
    (*(volatile s16 *)0x06063284) = 0;
  }
  else {
    (*(volatile s16 *)0x06063286) = (*(volatile s16 *)0x06063286) + 4;
    if (0xc < (*(volatile s16 *)0x06063286)) {
      (*(volatile s16 *)0x06063286) = 0xc;
    }
    (*(volatile s16 *)0x06063284) = 4;
  }
LAB_06060868:
  if (0 < (*(volatile s16 *)0x06063284)) {
    (*(volatile s16 *)0x06063284) = (*(volatile s16 *)0x06063284) + -1;
  }
  (*(volatile u32 *)0x06063334) = 0x3c0000;
  (*(volatile u32 *)0x06063338) = 0x100000;
  (*(volatile u32 *)0x0606333C) = 0xf00000;
  s1st_CC60((int)((*(u8 *volatile *)0x06063560) + 0x1a));
  s1st_FAE8();
  s1st_slCalcPoint((*(volatile u32 *)0x06063334),(*(volatile u32 *)0x06063338),(*(volatile u32 *)0x0606333C),(int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  s1st_CC60((int)((*(u8 *volatile *)0x06063560) + 0x1a));
  ((dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  f_060601E4(0x6063270,((undefined1 *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),(*(u8 *volatile *)0x06063560) + 8);
  FUN_060143c4((int)*(short *)((*(u8 *volatile *)0x06063560) + 8),0x20,0x16);
  FUN_060143c4((int)*(short *)((int)(*(u8 *volatile *)0x06063560) + 0x22),0x20,0x17);
  FUN_06044144(*(*(u8 *volatile *)0x06063560),(*(u8 *volatile *)0x06063560)[1],(*(u8 *volatile *)0x06063560)[2]);
  FUN_060143c4((*(volatile u16 *)0x060FFC76),0x20,2);
  FUN_06014390(0x60603c0,0x1e,2);
  FUN_060143c4((*(volatile u16 *)0x060FFC74),0x20,3);
  FUN_06014390(0x60603c8,0x1e,3);
  FUN_060143c4((*(volatile u16 *)0x060FFCA4),0x20,4);
  FUN_06014390(0x60603d0,0x1e,4);
  iVar6 = FUN_06013d24(0x1d,0x19);
  s1st_SGL(*(*(u8 *volatile *)0x06063560),iVar6);
  iVar6 = FUN_06013d24(0x1d,0x1a);
  pipe_r0 = ((s32 (*)())s1st_SGL)((*(u8 *volatile *)0x06063560)[2],iVar6);
  return pipe_r0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define x002_scene_cache_clear ((s32 (*)())0x0602A3D8)
#define FUN_06012524 ((s32 (*)())0x06012524)
#define FUN_0601386c ((s32 (*)())0x0601386C)
#define FUN_0601476c ((s32 (*)())0x0601476C)
#define FUN_06015732 ((s32 (*)())0x06015732)
#define FUN_06015798 ((s32 (*)())0x06015798)
#define FUN_06016f7c ((s32 (*)())0x06016F7C)
#define FUN_06054818 ((s32 (*)())0x06054818)
#define FUN_0605483c ((s32 (*)())0x0605483C)
#define f_0605E1B8 ((s32 (*)())FN(0x0605E1B8))
#define f_0605E1E8 ((s32 (*)())FN(0x0605E1E8))
#define f_0605F06C ((s32 (*)())FN(0x0605F06C))
#define f_0605F22C ((s32 (*)())FN(0x0605F22C))
#define f_060601C0 ((s32 (*)())FN(0x060601C0))
#define f_060609BC ((s32 (*)())FN(0x060609BC))
#undef f_0605ED78
#undef f_060601E4
#undef f_06060A6C
#undef f_06060C9C
undefined4 f_0605E194(void);
void f_0605E21C(int param_1);
void f_0605E248(short *param_1,uint param_2);
void f_0605E574(dword *param_1,int param_2);
undefined4 f_0605E928(int param_1,undefined4 param_2);
void f_0605ED78(int param_1,int param_2);
undefined4 f_0605F2A8(void);
int f_0605F2F4(ushort *param_1,ushort *param_2,int param_3,int param_4,int param_5);
void f_0605F884(short *param_1,int param_2);
void f_0605FB90(int *param_1,short *param_2,undefined4 *param_3);
dword f_0605FF8C(int param_1);
void f_060601E4(int param_1,int *param_2,undefined4 *param_3,short *param_4);
undefined4 f_0606027C(short param_1,undefined2 param_2);
void f_06060A6C(void);
void f_06060C9C(void);
void f_06061440(void);

ORIG(0x0605E194) undefined4 f_0605E194(void)
{
  /* funcdiff: --stub 0601476C=0,0605E248=0 --nargs 0601476C=0,0605E248=1 */
  /* the call target is an older 1ST's address that lands mid-function in the current 1ST (it is not an entry; no arguments read): stubbed. The in-file call 0605E248 never returns in the grid (its own test covers it): stubbed, its argument still compared */
  FUN_0601476c();
  ((s32 (*)())f_0605E248)(0x60618e4);
  return 0;
}

ORIG(0x0605E21C) void f_0605E21C(int param_1)
{
  /* funcdiff: --args 0x28beb0,0,0,0;0x290000,0,0,0 */
  /* the argument is a sprite sheet in work RAM (the caller passes 290000 minus the sheet size); the grid's default values point into this file's own code, which the C build rewrites */
  x005_sprite_register_sheet(param_1);
  if ((*(volatile s8 *)0x06023AAE) != '\0') {
    FUN_060128f0(0x200);
  }
  return;
}

ORIG(0x0605E248) void f_0605E248(short *param_1,uint param_2)
{
  /* funcdiff: --stub 060143C4=0,06012524=0,060120EC=0,06054818=0 --nargs 060143C4=3,06012524=4,060120EC=0,06054818=2 --args 0x290800,0,0,0;0x290800,1,0,0;0x28e000,0,0,0;0x28e000,3,0,0;0x28e000,5,0,0 */
  /* these four callees are an older 1ST's / module's addresses, mid-function now: stubbed, their arguments compared (060143C4 gets 3: the original leaves a loop bound in r7, nothing reads it). The arguments: a list in work RAM and the force class compared with a nibble */
  u32 pipe_frame[32];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  ushort uVar2;
  bool bVar3;
  uint uVar4;
  word *pwVar5;
  int iVar6;
  short *psVar7;
  short *psVar8;
  int iVar9;
  dword dVar10;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar3 = false;
  x002_flag_set(0x22e);
  (*(int *)((u8 *)pipe_frame + 0x7C)) = 0;
  iVar9 = 0;
  do {
    uVar4 = x002_force_nibble_get(iVar9 << 2);
    if ((uVar4 & 7) == param_2) {
      *psVar8 = (short)iVar9;
      (*(int *)((u8 *)pipe_frame + 0x7C)) = (*(int *)((u8 *)pipe_frame + 0x7C)) + 1;
      psVar8 = psVar8 + 1;
      if (iVar9 == 0x3a) {
        bVar3 = true;
      }
    }
    iVar9 = iVar9 + 1;
  } while (iVar9 < 0x3c);
  if (!bVar3) {
    ((short *)((u8 *)pipe_frame + 0x0))[(*(int *)((u8 *)pipe_frame + 0x7C))] = 0x3a;
    (*(int *)((u8 *)pipe_frame + 0x7C)) = (*(int *)((u8 *)pipe_frame + 0x7C)) + 1;
  }
  dVar10 = 0x290000;
  iVar9 = 0;
  pwVar5 = (word *)(param_1 + 1);
  psVar8 = param_1;
  do {
    if (*psVar8 == -1) break;
    *pwVar5 = 0x1103;
    iVar9 = iVar9 + 1;
    pwVar5 = pwVar5 + 0xc;
    psVar8 = psVar8 + 0xc;
  } while (iVar9 < 0x48);
  iVar9 = 0;
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  if (0 < (*(int *)((u8 *)pipe_frame + 0x7C))) {
    do {
      (*(short * *)((u8 *)pipe_frame + 0x78)) = psVar8;
      uVar4 = (uint)*(*(short * *)((u8 *)pipe_frame + 0x78));
      if (uVar4 != *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
        iVar6 = 0;
        psVar7 = param_1 + 1;
        psVar8 = param_1;
        do {
          if ((int)*psVar8 == 0xffffffff) {
            iVar6 = 0x3c;
            break;
          }
          if ((int)*psVar8 == uVar4) {
            *psVar7 = -1;
            break;
          }
          iVar6 = iVar6 + 1;
          psVar7 = psVar7 + 0xc;
          psVar8 = psVar8 + 0xc;
        } while (iVar6 < 0x3c);
        if ((iVar6 < 0x3c) && (iVar6 = x005_sprite_get_entry(uVar4), iVar6 == 0)) {
          psVar8 = (short *)0x60619c8;
          iVar6 = 0;
          do {
            iVar6 = iVar6 + 1;
            if ((int)*psVar8 == uVar4) break;
            psVar8 = psVar8 + 0xe;
          } while (iVar6 < 0x3c);
          iVar6 = x002_promotion_tier(uVar4);
          uVar1 = psVar8[iVar6 * 4 + 2];
          uVar2 = psVar8[iVar6 * 4 + 3];
          dVar10 = dVar10 + (uint)uVar2 * -0x10;
          FUN_060143c4(dVar10,0x20,2);
          FUN_06012524((int)psVar8[1],dVar10,(uint)uVar1 << 0xb,(u16)((uint)uVar2 * 0x10));
          f_0605E21C(dVar10);
        }
      }
      (*(short * *)((u8 *)pipe_frame + 0x78)) = (*(short * *)((u8 *)pipe_frame + 0x78)) + 1;
      iVar9 = iVar9 + 1;
      psVar8 = (*(short * *)((u8 *)pipe_frame + 0x78));
    } while (iVar9 < (*(int *)((u8 *)pipe_frame + 0x7C)));
  }
  FUN_060120ec();
  FUN_06054818(param_1,0x47);
  return;
}

ORIG(0x0605E574) void f_0605E574(dword *param_1,int param_2)
{
  /* funcdiff: --stub 060143C4=0,06012524=0,060120EC=0,06054818=0 --nargs 060143C4=3,06012524=4,060120EC=0,06054818=2 --args 0x290800,2,0,0;0x290800,3,0,0;0x28e000,2,0,0;0x28e000,3,0,0;0x28e000,0,0,0 */
  /* these four callees are an older 1ST's / module's addresses, mid-function now: stubbed, their arguments compared. The arguments: a list in work RAM and the mode 2 or 3 that reaches the code (the grid's default values never give both) */
  u32 pipe_frame[36];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  ushort uVar2;
  bool bVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  word *pwVar7;
  dword *pdVar8;
  int iVar9;
  dword *pdVar10;
  int iVar11;
  short *psVar12;
  int iVar13;
  dword dVar14;
  uint uVar15;
  short *psVar16;
  
  psVar16 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar3 = false;
  x002_flag_set(0x22e);
  if (param_2 - 2U < 2) {
    uVar4 = x002_force_nibble_get(0x38);
    uVar15 = (uint)((uVar4 & 7) != 0);
    uVar4 = x002_force_nibble_get(0x9c);
    if ((uVar4 & 7) != 0) {
      ((short *)((u8 *)pipe_frame + 0x0))[uVar15] = 0x27;
      uVar15 = uVar15 + 1;
    }
    uVar4 = x002_force_nibble_get(0xb4);
    if ((uVar4 & 7) != 0) {
      ((short *)((u8 *)pipe_frame + 0x0))[uVar15] = 0x2d;
      uVar15 = uVar15 + 1;
    }
    uVar4 = x002_force_nibble_get(0xbc);
    if ((uVar4 & 7) != 0) {
      ((short *)((u8 *)pipe_frame + 0x0))[uVar15] = 0x2f;
      uVar15 = uVar15 + 1;
    }
    ((short *)((u8 *)pipe_frame + 0x0))[uVar15] = -1;
    dVar14 = 0x290000;
    (*(int *)((u8 *)pipe_frame + 0x84)) = f_0605E530(param_2);
    iVar13 = 0;
    pwVar7 = (word *)((int)param_1 + 2);
    pdVar8 = param_1;
    do {
      if (*(word *)pdVar8 == 0xffff) break;
      *pwVar7 = 0x1103;
      iVar13 = iVar13 + 1;
      pwVar7 = pwVar7 + 0xc;
      pdVar8 = pdVar8 + 6;
    } while (iVar13 < 0x48);
    iVar13 = 0;
    if (uVar15 != 0) {
      do {
        uVar4 = (uint)*psVar16;
        if (uVar4 != *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
          iVar6 = 0;
          pwVar7 = (word *)((int)param_1 + 2);
          pdVar8 = param_1;
          do {
            if ((int)(short)*(word *)pdVar8 == 0xffffffff) {
              iVar6 = 0x3c;
              break;
            }
            if ((int)(short)*(word *)pdVar8 == uVar4) {
              *pwVar7 = 0xffff;
              break;
            }
            iVar6 = iVar6 + 1;
            pwVar7 = pwVar7 + 0xc;
            pdVar8 = pdVar8 + 6;
          } while (iVar6 < 0x3c);
          if ((iVar6 < 0x3c) && (iVar6 = x005_sprite_get_entry(uVar4), iVar6 == 0)) {
            psVar12 = (short *)0x60619c8;
            iVar6 = 0;
            do {
              iVar6 = iVar6 + 1;
              if ((int)*psVar12 == uVar4) break;
              psVar12 = psVar12 + 0xe;
            } while (iVar6 < 0x3c);
            iVar6 = x002_promotion_tier(uVar4);
            uVar1 = psVar12[iVar6 * 4 + 2];
            uVar2 = psVar12[iVar6 * 4 + 3];
            dVar14 = dVar14 + (uint)uVar2 * -0x10;
            FUN_060143c4(dVar14,0x20,2);
            FUN_06012524((int)psVar12[1],dVar14,(uint)uVar1 << 0xb,(uint)uVar2 * 0x10);
            f_0605E21C(dVar14);
          }
        }
        iVar13 = iVar13 + 1;
        psVar16 = psVar16 + 1;
      } while (iVar13 < (int)uVar15);
    }
    iVar13 = 0;
    do {
      uVar5 = f_0605E1B8(iVar13,param_2);
      iVar6 = f_060601C0(uVar5);
      if (iVar6 != 0) {
        iVar9 = 0;
        pwVar7 = (word *)((int)param_1 + 2);
        pdVar8 = param_1;
        pdVar10 = param_1;
        do {
          pdVar10 = pdVar10 + 6;
          if (*(word *)pdVar8 == 0xffff) {
            iVar9 = 0x48;
            break;
          }
          if (*pdVar8 == 0x270f1103) {
            *(word *)pdVar8 = (short)iVar6 + 200;
            *pwVar7 = 0xffff;
            if ((iVar13 + 1 == (*(int *)((u8 *)pipe_frame + 0x84))) && (*(word *)pdVar10 == 9999)) {
              *(word *)pdVar10 = 0x270e;
            }
            break;
          }
          iVar9 = iVar9 + 1;
          pwVar7 = pwVar7 + 0xc;
          pdVar8 = pdVar8 + 6;
        } while (iVar9 < 0x48);
        if ((iVar9 < 0x48) && (iVar9 = x005_sprite_get_entry(iVar6 + 200), iVar9 == 0)) {
          iVar9 = (uint)*(ushort *)(iVar6 * 4 + 0x6062058) << 0xb;
          iVar11 = (uint)*(ushort *)(((u8 *)0x0606205A) + iVar6 * 4) * 0x10;
          dVar14 = dVar14 + (uint)*(ushort *)(((u8 *)0x0606205A) + iVar6 * 4) * -0x10;
          FUN_060143c4(dVar14,0x20,2);
          bVar3 = (bool)(bVar3 ^ 1);
          if (bVar3) {
            FUN_06012524(0xc3,dVar14,iVar9,iVar11);
          }
          else {
            FUN_06012524(0xc4,dVar14,iVar9,iVar11);
          }
          f_0605E21C(dVar14);
        }
      }
      iVar13 = iVar13 + 1;
    } while (iVar13 < 0xc);
    FUN_060120ec();
  }
  FUN_06054818(param_1,0x47);
  x002_scene_cache_clear();
  return;
}

ORIG(0x0605E928) undefined4 f_0605E928(int param_1,undefined4 param_2)
{
  /* funcdiff: --stub 0605F06C=0,0605480C=0x00290900,0605483C=0x00291000,0603CA50=0,0603C930=0,0603C93C=0,060143C4=0 --nargs 0605F06C=1,0605480C=1,0605483C=1,0603CA50=1,0603C930=4,0603C93C=2,060143C4=3 --args 0x48,2,0,0;0x4a,3,0,0;0x53,2,0,0;0x50,0,0,0;0x10,2,0,0 */
  /* 0605480C and 0605483C and 060143C4 are older addresses, mid-function now: the two answer scratch work RAM, 060143C4 is stubbed with its 3 arguments. 0605F06C is a scene-setup function of this file (it runs the whole cutscene start, tested on its own). The three object calls (move, set script, wait for the script: the wait never ends in the test) are stubbed, their arguments compared. The arguments: an object id from 48 to 53 (the range the function accepts) and the mode */
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  
  f_0605F06C(param_1);
  iVar6 = param_1 + -0x47;
  if (param_1 - 0x48U < 0xc) {
    iVar8 = 0x47;
    if (0x47 < param_1) {
      do {
        iVar2 = FUN_0605480c(iVar8);
        iVar8 = iVar8 + 1;
        iVar3 = FUN_0605480c(iVar8);
        *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
        x005_obj_move_to(iVar2,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x10),*(int *)(iVar3 + 0x14));
        x005_obj_set_script(iVar2,0x6062358);
      } while (iVar8 < param_1);
    }
    iVar8 = FUN_0605480c(iVar8);
    iVar2 = FUN_0605480c(0x47);
    *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 1;
    *(undefined1 *)(iVar8 + 99) = 0;
    iVar3 = *(int *)(iVar8 + 0xc) - *(int *)(iVar2 + 0xc);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    iVar7 = (int)(short)((uint)iVar3 >> 0x10);
    iVar3 = *(int *)(iVar8 + 0x10) - *(int *)(iVar2 + 0x10);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    iVar3 = (int)(short)((uint)iVar3 >> 0x10);
    iVar3 = s1st_isqrt(iVar7 * iVar7 + iVar3 * iVar3);
    iVar7 = iVar3 * 0x10000 + 0x40000;
    iVar3 = s1st_slDivFX(*(int *)(iVar8 + 0x34) * 2,*(int *)(iVar8 + 0x4c) * iVar7);
    *(int *)(iVar8 + 0x2c) = -iVar3;
    FUN_060143c4(iVar7,10,10);
    FUN_060143c4(*(undefined4 *)(iVar8 + 0x2c),10,0xb);
    x005_obj_move_to(iVar8,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x10),*(int *)(iVar2 + 0x14));
    x005_obj_set_script(iVar8,0x6062358);
    x005_obj_wait_script(iVar8);
    puVar4 = (undefined4 *)FUN_0605483c(0x47);
    uVar1 = f_0605E1B8(iVar6,param_2);
    uVar9 = puVar4[iVar6];
    while (0 < iVar6) {
      uVar5 = f_0605E1B8(iVar6 + -1,param_2);
      f_0605E1E8(iVar6,param_2,uVar5);
      puVar4[iVar6] = (puVar4 + iVar6)[-1];
      iVar6 = iVar6 + -1;
    }
    uVar1 = f_0605E1E8(0,param_2,uVar1);
    *puVar4 = uVar9;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

ORIG(0x0605ED78) void f_0605ED78(int param_1,int param_2)
{
  /* funcdiff: --stub 0601386C=0,060700E4=0 --nargs 0601386C=1,060700E4=2 */
  /* 0601386C is an older 1ST's random(n) entry, mid-function in the current 1ST: stubbed. 060700E4 is the exports slot of whichever of X012/X022 the state has: stubbed, its two arguments still compared */
  int iVar1;
  
  iVar1 = FUN_0601386c(2);
  (*(volatile u32 *)0x06023B94) = param_2 * 2 + iVar1 + 0x985U;
  x022_say(param_1,0x80);
  return;
}

ORIG(0x0605F2A8) undefined4 f_0605F2A8(void)
{
  /* funcdiff: --stub 0605F22C=0,06010C70=0 --nargs 0605F22C=0,06010C70=2 --stub-captured */
  /* 0605F22C is the scene start (library function, tested on its own; it runs on into the whole scene setup and both versions stop at the step limit apart). 06010C70 is an older 1ST's address, mid-function now (a clear call with 2 arguments): stubbed, arguments compared */
  f_0605F22C();
  FUN_06010c70(FN(0x0605FD04),0x100);
  FUN_06010c70(FN(0x060603D8),0x100);
  return 0;
}

ORIG(0x0605F2F4) int f_0605F2F4(ushort *param_1,ushort *param_2,int param_3,int param_4,int param_5)
{
  /* funcdiff: --stub 06014390=0,0601571E=0,060156F8=0,06015798=0 --nargs 06014390=3,0601571E=0,060156F8=0,06015798=3 --set 00290C00=FFFEFF00000000000001FF0000000000000200010000000000030100000000000004FF0000000000FFFF000000000000,00290D00=FFFEFF00000012340005FF010000000000060000000000002007FF00000000002008030100000000FFFF000000000000,00290D80=0001FF0000000000FFFF000000000000,00290DC0=0002FF0100000000FFFEFF0100000005FFFDFF0000000000FFFF000000000000 --args 0x290C00,0x290E00,0x10000,0x20000,0x30000;0x290D00,0x290F00,0x11000,0x21000,0x31000;0x290D80,0x291000,0,0,0;0x290DC0,0x291100,1,2,3 */
  /* older 1ST addresses, mid-function now: stubbed (0601571E and 060156F8 take no arguments: the registers the original has at those calls are leftovers), the others with their arguments compared. The arguments are four small object lists (8-byte entries: id, parent, kind, value; ended by ffff) written into work RAM and an output buffer, the way the viewer builds them; the grid's default values point into junk and the function loops to the step limit */
  u32 pipe_frame[21];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  uint uVar2;
  uint *puVar3;
  undefined4 *puVar4;
  int iVar5;
  
  (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)0x0;
  puVar4 = (undefined4 *)0x0;
  if (*param_1 == 0xffff) {
    iVar1 = -1;
  }
  else {
    (*(short * *)((u8 *)pipe_frame + 0x3C)) = &(*(short *)((u8 *)pipe_frame + 0x18));
    (*(short * *)((u8 *)pipe_frame + 0x40)) = &(*(short *)((u8 *)pipe_frame + 0x1A));
    (*(ushort * *)((u8 *)pipe_frame + 0x20)) = param_1;
    (*(int *)((u8 *)pipe_frame + 0x24)) = param_3;
    (*(int *)((u8 *)pipe_frame + 0x28)) = param_4;
    (*(ushort * *)((u8 *)pipe_frame + 0x44)) = param_1;
    (*(ushort * *)((u8 *)pipe_frame + 0x48)) = param_2;
    do {
      if (*(char *)((int)(*(ushort * *)((u8 *)pipe_frame + 0x44)) + 3) == '\x01') {
        (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)f_0605FC24();
        if ((*(int * *)((u8 *)pipe_frame + 0x2C)) != (int *)0x0) {
          *(int **)((*(ushort * *)((u8 *)pipe_frame + 0x48)) + 0x1a) = (*(int * *)((u8 *)pipe_frame + 0x2C));
          goto LAB_0605f3a4;
        }
        *(*(ushort * *)((u8 *)pipe_frame + 0x44)) = 0xfffd;
LAB_0605f396:
        FUN_06014390(0x605f2e0,0x18,0x18);
      }
      else {
        puVar4 = (undefined4 *)x005_obj_alloc();
        if (puVar4 == (undefined4 *)0x0) {
          *(*(ushort * *)((u8 *)pipe_frame + 0x44)) = 0xfffd;
          goto LAB_0605f396;
        }
        *(undefined4 **)((*(ushort * *)((u8 *)pipe_frame + 0x48)) + 0x1a) = puVar4;
LAB_0605f3a4:
        *(*(ushort * *)((u8 *)pipe_frame + 0x48)) = *(*(ushort * *)((u8 *)pipe_frame + 0x44));
        *(undefined1 *)((*(ushort * *)((u8 *)pipe_frame + 0x48)) + 1) = *(undefined1 *)((*(ushort * *)((u8 *)pipe_frame + 0x44)) + 1);
        *(undefined1 *)((int)(*(ushort * *)((u8 *)pipe_frame + 0x48)) + 3) = 0;
        if (*(*(ushort * *)((u8 *)pipe_frame + 0x44)) == 0xfffe) {
          puVar4[0x16] = 0;
          puVar4[3] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar4[4] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar4[5] = param_5;
          puVar4[0xf] = 0x80000000;
          puVar4[0x10] = 0x80000000;
          puVar4[0x11] = 0x80000000;
          puVar4[10] = 0;
          puVar4[0xb] = 0;
          puVar4[0xc] = 0;
          *(undefined2 *)((int)puVar4 + 6) = 0;
          *(word *)(puVar4 + 2) = 0x8000;
          *(undefined2 *)((int)puVar4 + 10) = 0;
          puVar4[7] = 0x10000;
          puVar4[8] = 0x10000;
          puVar4[9] = 0x10000;
          *puVar4 = *(undefined4 *)((*(ushort * *)((u8 *)pipe_frame + 0x44)) + 2);
          *(undefined2 *)(puVar4 + 1) = 0;
          *(undefined1 *)(puVar4 + 0x17) = 3;
          puVar4[0xd] = 0x40000;
          puVar4[0xe] = 0x20000;
          puVar4[0x13] = 0x20000;
          puVar4[0x12] = 0x4000;
          puVar4[0x14] = (*(int *)((u8 *)pipe_frame + 0x28));
        }
        else {
          uVar2 = (*(volatile u32 *)0x06063344);
          if ((*(*(ushort * *)((u8 *)pipe_frame + 0x44)) & 0x2000) != 0) {
            uVar2 = (*(volatile u32 *)0x0606355C);
          }
          if (uVar2 < 0x6000000) {
            uVar2 = uVar2 | 0x20000000;
          }
          puVar3 = (uint *)(uVar2 + ((int)(short)*(*(ushort * *)((u8 *)pipe_frame + 0x44)) & 0xdfffU) * 0x3c);
          if ((*(ushort *)((int)puVar3 + 0x3a) & 8) != 0) {
            *(byte *)((int)(*(ushort * *)((u8 *)pipe_frame + 0x48)) + 3) = *(byte *)((int)(*(ushort * *)((u8 *)pipe_frame + 0x48)) + 3) | 1;
          }
          (*(uint *)((u8 *)pipe_frame + 0x30)) = *puVar3;
          *puVar3 = (*(uint *)((u8 *)pipe_frame + 0x30)) | 0x80000000;
          if (*(char *)((*(ushort * *)((u8 *)pipe_frame + 0x44)) + 1) == -1) {
            (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar3 + 8) * -0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*(short *)((int)puVar3 + 0x22) << 0x10;
            (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar3 + 9) * -0x10000;
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)((int)puVar3 + 0x26);
            *(*(short * *)((u8 *)pipe_frame + 0x40)) = *(short *)(puVar3 + 10) + 0x8000;
LAB_0605f65e:
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar3 + 0x2a);
            (*(uint *)((u8 *)pipe_frame + 0xC)) = puVar3[0xb];
            (*(uint *)((u8 *)pipe_frame + 0x10)) = puVar3[0xc];
            (*(uint *)((u8 *)pipe_frame + 0x14)) = puVar3[0xd];
          }
          else {
            if ((*(ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(ushort * *)((u8 *)pipe_frame + 0x44)) + 1) * 4] == 0xfffe) {
              (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar3 + 8) * -0x10000 - (*(int *)((u8 *)pipe_frame + 0x24));
              (*(int *)((u8 *)pipe_frame + 0x4)) = *(short *)((int)puVar3 + 0x22) * 0x10000 - (*(int *)((u8 *)pipe_frame + 0x28));
              (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar3 + 9) * -0x10000 - param_5;
              FUN_0601571e();
              s1st_09ADC(-0x8000);
              s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
              FUN_060156f8();
              *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)((int)puVar3 + 0x26);
              *(*(short * *)((u8 *)pipe_frame + 0x40)) = *(short *)(puVar3 + 10);
              goto LAB_0605f65e;
            }
            uVar2 = (*(volatile u32 *)0x06063344);
            if (((*(ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(ushort * *)((u8 *)pipe_frame + 0x44)) + 1) * 4] & 0x2000) != 0) {
              uVar2 = (*(volatile u32 *)0x0606355C);
            }
            iVar5 = uVar2 + ((int)(short)(*(ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(ushort * *)((u8 *)pipe_frame + 0x44)) + 1) * 4] & 0xdfffU) * 0x3c;
            (*(int *)((u8 *)pipe_frame + 0x0)) = ((int)*(short *)(puVar3 + 8) - (int)*(short *)(iVar5 + 0x20)) * 0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = ((int)*(short *)((int)puVar3 + 0x22) - (int)*(short *)(iVar5 + 0x22)) *
                        0x10000;
            (*(int *)((u8 *)pipe_frame + 0x8)) = ((int)*(short *)(puVar3 + 9) - (int)*(short *)(iVar5 + 0x24)) * 0x10000;
            FUN_0601571e();
            (*(short * *)((u8 *)pipe_frame + 0x34)) = (short *)(iVar5 + 0x2a);
            s1st_09B54((int)*(*(short * *)((u8 *)pipe_frame + 0x34)));
            (*(short * *)((u8 *)pipe_frame + 0x38)) = (short *)(iVar5 + 0x28);
            s1st_09ADC((int)*(*(short * *)((u8 *)pipe_frame + 0x38)));
            s1st_09A64((int)*(short *)(iVar5 + 0x26));
            (*(int *)((u8 *)pipe_frame + 0x4C)) = s1st_slDivFX(*(int *)(iVar5 + 0x34),0x10000);
            (*(int *)((u8 *)pipe_frame + 0x50)) = s1st_slDivFX(*(int *)(iVar5 + 0x30),0x10000);
            iVar1 = s1st_slDivFX(*(int *)(iVar5 + 0x2c),0x10000);
            FUN_06015798(iVar1,(*(int *)((u8 *)pipe_frame + 0x50)),(*(int *)((u8 *)pipe_frame + 0x4C)));
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
            FUN_060156f8();
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)((int)puVar3 + 0x26) - *(short *)(iVar5 + 0x26);
            *(*(short * *)((u8 *)pipe_frame + 0x40)) = *(short *)(puVar3 + 10) - *(*(short * *)((u8 *)pipe_frame + 0x38));
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar3 + 0x2a) - *(*(short * *)((u8 *)pipe_frame + 0x34));
            (*(uint *)((u8 *)pipe_frame + 0xC)) = s1st_slDivFX(*(int *)(iVar5 + 0x2c),puVar3[0xb]);
            (*(uint *)((u8 *)pipe_frame + 0x10)) = s1st_slDivFX(*(int *)(iVar5 + 0x30),puVar3[0xc]);
            (*(uint *)((u8 *)pipe_frame + 0x14)) = s1st_slDivFX(*(int *)(iVar5 + 0x34),puVar3[0xd]);
          }
          if (*(char *)((int)(*(ushort * *)((u8 *)pipe_frame + 0x44)) + 3) == '\x01') {
            *(*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x0));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[1] = (*(int *)((u8 *)pipe_frame + 0x4));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[2] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 3) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((int)(*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xe) = *(*(short * *)((u8 *)pipe_frame + 0x40));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 4) = (*(short *)((u8 *)pipe_frame + 0x1C));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[5] = (*(uint *)((u8 *)pipe_frame + 0xC));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[6] = (*(uint *)((u8 *)pipe_frame + 0x10));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[7] = (*(uint *)((u8 *)pipe_frame + 0x14));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[8] = (*(uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
          }
          else {
            puVar4[3] = (*(int *)((u8 *)pipe_frame + 0x0));
            puVar4[4] = (*(int *)((u8 *)pipe_frame + 0x4));
            puVar4[5] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((int)puVar4 + 6) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)(puVar4 + 2) = *(*(short * *)((u8 *)pipe_frame + 0x40));
            *(short *)((int)puVar4 + 10) = (*(short *)((u8 *)pipe_frame + 0x1C));
            puVar4[7] = (*(uint *)((u8 *)pipe_frame + 0xC));
            puVar4[8] = (*(uint *)((u8 *)pipe_frame + 0x10));
            puVar4[9] = (*(uint *)((u8 *)pipe_frame + 0x14));
            puVar4[0x16] = (*(uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
            *puVar4 = *(undefined4 *)((*(ushort * *)((u8 *)pipe_frame + 0x44)) + 2);
            *(undefined2 *)(puVar4 + 1) = 0;
            *(undefined1 *)(puVar4 + 0x17) = 3;
            puVar4[0xd] = 0x40000;
            puVar4[0xe] = 0x20000;
            puVar4[0x13] = 0x20000;
            puVar4[0x12] = 0x4000;
            puVar4[0xf] = 0x80000000;
            puVar4[0x10] = 0x80000000;
            puVar4[0x11] = 0x80000000;
            puVar4[10] = 0;
            puVar4[0xb] = 0;
            puVar4[0xc] = 0;
            puVar4[0x14] = puVar4[4];
          }
        }
      }
      (*(ushort * *)((u8 *)pipe_frame + 0x44)) = (*(ushort * *)((u8 *)pipe_frame + 0x44)) + 4;
      (*(ushort * *)((u8 *)pipe_frame + 0x48)) = (*(ushort * *)((u8 *)pipe_frame + 0x48)) + 0x1c;
      iVar1 = (int)(short)*(*(ushort * *)((u8 *)pipe_frame + 0x44));
    } while (iVar1 != -1);
  }
  return iVar1;
}

ORIG(0x0605F884) void f_0605F884(short *param_1,int param_2)
{
  /* funcdiff: --stub 06015732=0,060156C8=0,060156F8=0,06015798=0 --nargs 06015732=1,060156C8=0,060156F8=0,06015798=3 --set 00290E00=0001FF01000000000002FF0000000000FFFD0000000000000003FF0100000000FFFF000000000000,00291000=0000FF0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000290F000000000100000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000290F400000FF0100000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000290F800000010000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000290FC0,00290F00=41B707EE3F1A28395FF03FC21A7F036E688F2EC7282423E320430002356E2A554AA032682E64629805B86A54258710A94D0156214FB54EF6505E7BF12D1D410B5BCE04D65DC002E70B5C323C3EEC58B540EC1BBC4B126E2E35AE5C4B578D179F519C2D28269E7B520C2967103CB040E96B4A0E107EAB354221D31B566FBE261E6B9624E82BE87CA27A8C4AF0674B1CC12DFF565C16FB45B810B6089C5D8F7C874BAE2D057980538C76935BB246B068B32CE65DAB245532B97A9014D52BD74D8A076428E12E702E1578732A1B2238515C7B6309D477B3612434795F0059CF47D11DBF099A189756965A426BD15EEF245061F4324417B300C31BA624A660DB6E73 --args 0x290E00,0x291000,0,0 */
  /* older 1ST addresses, mid-function now: stubbed, arguments compared. The arguments: an object list (8-byte entries, ended by ffff) and the 38-byte records, each pointing at an object, written into work RAM; the grid's junk pointers loop to the step limit */
  u32 pipe_frame[8];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023B78) - (*(volatile u32 *)0x06023B68),(*(volatile u32 *)0x06023B70) - (*(volatile u32 *)0x06023B60));
  FUN_06015732(0);
  s1st_slLookAt(0x6023b70,0x6023b60,(int)(*(volatile s16 *)0x06023AAC));
  FUN_060156c8();
  s1st_FAE8();
  s1st_0A274(0x6063520);
  FUN_060156f8();
  if (*param_1 != -1) {
    sVar2 = *param_1;
    iVar5 = param_2;
    do {
      if (sVar2 != -3) {
        if (*(char *)((int)param_1 + 3) == '\x01') {
          puVar3 = *(undefined4 **)(iVar5 + 0x34);
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *puVar3;
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = puVar3[1];
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = puVar3[2];
          (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = *(undefined2 *)(puVar3 + 3);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)((int)puVar3 + 0xe);
          (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(undefined2 *)(puVar3 + 4);
          (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = puVar3[5];
          (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = puVar3[6];
          (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = puVar3[7];
        }
        else {
          iVar4 = *(int *)(iVar5 + 0x34);
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *(undefined4 *)(iVar4 + 0xc);
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = *(undefined4 *)(iVar4 + 0x10);
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = *(undefined4 *)(iVar4 + 0x14);
          (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = *(undefined2 *)(iVar4 + 6);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)(iVar4 + 8);
          (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(undefined2 *)(iVar4 + 10);
          (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = *(undefined4 *)(iVar4 + 0x1c);
          (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = *(undefined4 *)(iVar4 + 0x20);
          (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = *(undefined4 *)(iVar4 + 0x24);
        }
        FUN_060156c8();
        if (*(char *)(iVar5 + 2) != -1) {
          s1st_CC60(param_2 + *(char *)(iVar5 + 2) * 0x38 + 4);
        }
        if (*(char *)(iVar5 + 3) != '\0') {
          (*(short *)((u8 *)pipe_frame + 0x1A)) = (*(short *)((u8 *)pipe_frame + 0x1A)) + (short)iVar1;
        }
        f_0605FB90(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)),&(*(undefined4 *)((u8 *)pipe_frame + 0xC)));
        s1st_0A274(iVar5 + 4);
        FUN_060156f8();
      }
      param_1 = param_1 + 4;
      sVar2 = *param_1;
      iVar5 = iVar5 + 0x38;
    } while (sVar2 != -1);
  }
  return;
}

ORIG(0x0605FB90) void f_0605FB90(int *param_1,short *param_2,undefined4 *param_3)
{
  /* funcdiff: --stub 06015798=0 --nargs 06015798=3 */
  /* 06015798 is an older 1ST's address (it reads 3 arguments), mid-function in the current 1ST: it runs on stack junk and writes the stack at different places; stubbed, arguments compared */
  s1st_slTranslate(*param_1,param_1[1],param_1[2]);
  if (param_2[2] != 0) {
    s1st_09B54((int)param_2[2]);
  }
  if (param_2[1] != 0) {
    s1st_09ADC((int)param_2[1]);
  }
  if (*param_2 != 0) {
    s1st_09A64((int)*param_2);
  }
  FUN_06015798(*param_3,param_3[1],param_3[2]);
  asm volatile("");
  return;
}

ORIG(0x0605FF8C) dword f_0605FF8C(int param_1)
{
  /* funcdiff: --stub 06014390=0,060143FC=0 --nargs 06014390=3,060143FC=3 */
  /* the two text-print calls go to an older 1ST's addresses, mid-function in the current 1ST: stubbed, their arguments compared */
  code *pcVar1;
  dword dVar2;
  int iVar3;
  
  if (param_1 < 0x4000) {
    pcVar1 = (code *)FN(0x0605FD48);
    iVar3 = (int)(short)param_1;
  }
  else {
    iVar3 = param_1 + -0x4000;
    pcVar1 = (code *)FN(0x0605FDA0);
  }
  dVar2 = (*pcVar1)(iVar3);
  if (dVar2 == 0) {
    FUN_06014390(0x605ff70,10,10);
    FUN_060143fc(param_1,10,0xb);
    dVar2 = 0x60632b8;
  }
  return dVar2;
}

ORIG(0x060601E4) void f_060601E4(int param_1,int *param_2,undefined4 *param_3,short *param_4)
{
  /* funcdiff: --stub 060156C8=0,06015798=0,060157E8=0,060156F8=0 --nargs 060156C8=0,06015798=3,060157E8=1,060156F8=0 */
  /* these four are an older 1ST's addresses, mid-function in the current 1ST: they run on stack junk and change memory at different places; stubbed, their arguments compared */
  if (param_1 != 0) {
    FUN_060156c8();
    s1st_slTranslate(*param_2,param_2[1],param_2[2]);
    if (param_4[2] != 0) {
      s1st_09B54((int)param_4[2]);
    }
    if (param_4[1] != 0) {
      s1st_09ADC((int)param_4[1]);
    }
    if (*param_4 != 0) {
      s1st_09A64((int)*param_4);
    }
    FUN_06015798(*param_3,param_3[1],param_3[2]);
    FUN_060157e8(param_1);
    FUN_060156f8();
  }
  return;
}

ORIG(0x0606027C) undefined4 f_0606027C(short param_1,undefined2 param_2)
{
  /* funcdiff: --stub 06016F7C=0 --nargs 06016F7C=3 */
  /* 06016F7C is an older 1ST's address (it reads 3 arguments), mid-function in the current 1ST: it ran on stack junk; stubbed, arguments compared */
  undefined4 uVar1;
  
  (*(volatile u16 *)0x0606332C) = param_2;
  (*(volatile u16 *)0x0606332E) = param_2;
  (*(volatile u16 *)0x06063330) = param_2;
  (*(volatile u16 *)0x06063332) = param_2;
  uVar1 = FUN_06016f7c(0x606332c,param_1 * 8 + 0x25c7ff00,8);
  return uVar1;
}

ORIG(0x06060A6C) void f_06060A6C(void)
{
  /* funcdiff: --stub 06014390=0,060143FC=0,06016EAC=0 --nargs 06014390=3,060143FC=3,06016EAC=3 */
  /* older 1ST addresses (two text prints and a copy), mid-function now: stubbed, arguments compared */
  int iVar1;
  
  if (((*(volatile s16 *)0x06021562) & 0x800) != 0) {
    (*(volatile s8 *)0x0606328C) = '\0';
    (*(volatile s8 *)0x0606328D) = '\0';
    (*(volatile s8 *)0x0606328E) = '\0';
  }
  if (((*(volatile s32 *)0x06063290) == 0) || (((*(volatile s16 *)0x06021562) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x06021562) & 0x40) == 0) {
      if (((*(volatile s16 *)0x06021562) & 0x400) != 0) {
        (*(volatile s8 *)0x0606328C) = (*(volatile s8 *)0x0606328C) + -1;
      }
    }
    else {
      (*(volatile s8 *)0x0606328C) = (*(volatile s8 *)0x0606328C) + '\x01';
    }
    (*(volatile s32 *)0x06063290) = 4;
  }
  if (((*(volatile s32 *)0x06063294) == 0) || (((*(volatile s16 *)0x06021562) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x06021562) & 0x20) == 0) {
      if (((*(volatile s16 *)0x06021562) & 0x100) != 0) {
        (*(volatile s8 *)0x0606328D) = (*(volatile s8 *)0x0606328D) + -1;
      }
    }
    else {
      (*(volatile s8 *)0x0606328D) = (*(volatile s8 *)0x0606328D) + '\x01';
    }
    (*(volatile s32 *)0x06063294) = 4;
  }
  if (((*(volatile s32 *)0x06063298) == 0) || (((*(volatile s16 *)0x06021562) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x06021562) & 0x10) == 0) {
      if (((*(volatile s16 *)0x06021562) & 0x200) != 0) {
        (*(volatile s8 *)0x0606328E) = (*(volatile s8 *)0x0606328E) + -1;
      }
    }
    else {
      (*(volatile s8 *)0x0606328E) = (*(volatile s8 *)0x0606328E) + '\x01';
    }
    (*(volatile s32 *)0x06063298) = 4;
  }
  if (0 < (*(volatile s32 *)0x06063290)) {
    (*(volatile s32 *)0x06063290) = (*(volatile s32 *)0x06063290) + -1;
  }
  if (0 < (*(volatile s32 *)0x06063294)) {
    (*(volatile s32 *)0x06063294) = (*(volatile s32 *)0x06063294) + -1;
  }
  if (0 < (*(volatile s32 *)0x06063298)) {
    (*(volatile s32 *)0x06063298) = (*(volatile s32 *)0x06063298) + -1;
  }
  FUN_06014390(0x6060a54,0x18,0x14);
  FUN_060143fc((int)(*(volatile s8 *)0x0606328C),0x18,0x15);
  FUN_06014390(0x6060a5c,0x18,0x16);
  FUN_060143fc((int)(*(volatile s8 *)0x0606328D),0x18,0x17);
  FUN_06014390(0x6060a64,0x18,0x18);
  FUN_060143fc((int)(*(volatile s8 *)0x0606328E),0x18,0x19);
  iVar1 = 0;
  FUN_06016eac(0x6063570,*(undefined4 *)((*(volatile u32 *)0x06063348) + 0x3c),0x200);
  do {
    f_060609BC((int)(*(volatile s8 *)0x0606328C),(int)(*(volatile s8 *)0x0606328D),(int)(*(volatile s8 *)0x0606328E),iVar1 * 2 + 0x6063570);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x100);
  return;
}

ORIG(0x06060C9C) void f_06060C9C(void)
{
  /* funcdiff: --stub 06014390=0,060143FC=0 --nargs 06014390=3,060143FC=3 */
  /* older 1ST addresses (text prints), mid-function now: stubbed, arguments compared */
  bool bVar1;
  short *psVar2;
  int iVar3;
  uint a1;
  uint a1_00;
  uint a1_01;
  
  bVar1 = **(short **)((*(volatile u32 *)0x06063348) + 0x1c) == -1;
  if (((*(volatile s16 *)0x06021562) & 0x800) != 0) {
    (*(volatile u8 *)0x0606329C) = '\0';
    (*(volatile u8 *)0x0606329D) = '\0';
    (*(volatile u8 *)0x0606329E) = '\0';
  }
  if (((*(volatile s32 *)0x060632A0) == 0) || (((*(volatile s16 *)0x06021562) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x06021562) & 0x40) == 0) {
      if (((*(volatile s16 *)0x06021562) & 0x400) != 0) {
        (*(volatile u8 *)0x0606329C) = (*(volatile u8 *)0x0606329C) + '\x01';
      }
    }
    else {
      (*(volatile u8 *)0x0606329C) = (*(volatile u8 *)0x0606329C) + -1;
    }
    (*(volatile s32 *)0x060632A0) = 4;
  }
  if (((*(volatile s32 *)0x060632A4) == 0) || (((*(volatile s16 *)0x06021562) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x06021562) & 0x20) == 0) {
      if (((*(volatile s16 *)0x06021562) & 0x100) != 0) {
        (*(volatile u8 *)0x0606329D) = (*(volatile u8 *)0x0606329D) + '\x01';
      }
    }
    else {
      (*(volatile u8 *)0x0606329D) = (*(volatile u8 *)0x0606329D) + -1;
    }
    (*(volatile s32 *)0x060632A4) = 4;
  }
  if (((*(volatile s32 *)0x060632A8) == 0) || (((*(volatile s16 *)0x06021562) & 0x80) != 0)) {
    if (((*(volatile s16 *)0x06021562) & 0x10) == 0) {
      if (((*(volatile s16 *)0x06021562) & 0x200) != 0) {
        (*(volatile u8 *)0x0606329E) = (*(volatile u8 *)0x0606329E) + '\x01';
      }
    }
    else {
      (*(volatile u8 *)0x0606329E) = (*(volatile u8 *)0x0606329E) + -1;
    }
    (*(volatile s32 *)0x060632A8) = 4;
  }
  if (0 < (*(volatile s32 *)0x060632A0)) {
    (*(volatile s32 *)0x060632A0) = (*(volatile s32 *)0x060632A0) + -1;
  }
  if (0 < (*(volatile s32 *)0x060632A4)) {
    (*(volatile s32 *)0x060632A4) = (*(volatile s32 *)0x060632A4) + -1;
  }
  if (0 < (*(volatile s32 *)0x060632A8)) {
    (*(volatile s32 *)0x060632A8) = (*(volatile s32 *)0x060632A8) + -1;
  }
  iVar3 = *(int *)((*(volatile u32 *)0x06063348) + 0x1c);
  a1 = (int)*(short *)(iVar3 + 0x12) + (int)(*(volatile u8 *)0x0606329C) & 0x1f;
  a1_00 = (int)*(short *)(iVar3 + 0x14) + (int)(*(volatile u8 *)0x0606329D) & 0x1f;
  if (bVar1) {
    psVar2 = (short *)(*(int *)((*(volatile u32 *)0x06063348) + 0xc) + 0xc);
  }
  else {
    psVar2 = (short *)(iVar3 + 0x16);
  }
  a1_01 = (int)*psVar2 + (int)(*(volatile u8 *)0x0606329E) & 0x1f;
  s1st_set_sys_byte(5,a1);
  s1st_set_sys_byte(1,a1_00);
  if (bVar1) {
    FUN_06014390(0x6060c78,0x18,0x14);
    FUN_060143fc(a1 + 1,0x18,0x15);
    FUN_060143fc(0x1f - a1,0x14,0x15);
    FUN_06014390(0x6060c84,0x18,0x16);
    FUN_060143fc(a1_00 + 1,0x18,0x17);
    FUN_060143fc(0x1f - a1_00,0x14,0x17);
    s1st_set_sys_byte(-5,a1_01);
  }
  else {
    s1st_set_sys_byte(-7,a1_01);
    FUN_06014390(0x6060c78,0x18,0x14);
    FUN_060143fc(a1 + 1,0x18,0x15);
    FUN_060143fc(0x1f - a1,0x14,0x15);
    FUN_06014390(0x6060c84,0x18,0x16);
    FUN_060143fc(a1_00 + 1,0x18,0x17);
    FUN_060143fc(0x1f - a1_00,0x14,0x17);
  }
  FUN_06014390(0x6060c90,0x18,0x18);
  FUN_060143fc(a1_01 + 1,0x18,0x19);
  FUN_060143fc(0x1f - a1_01,0x14,0x19);
  return;
}

ORIG(0x06061440) void f_06061440(void)
{
  /* funcdiff: --stub 06014390=0,060143FC=0,060143C4=0 --nargs 06014390=3,060143FC=3,060143C4=3 */
  /* older 1ST addresses (text prints), mid-function now: stubbed, arguments compared */
  bool bVar1;
  char cVar2;
  int iVar3;
  ushort uVar5;
  dword dVar4;
  
  if (((*(volatile u16 *)0x06021554) & 0x10) == 0) {
    (*(volatile s8 *)0x060632B5) = '\0';
  }
  else if ((*(volatile s8 *)0x060632B5) == '\0') {
    (*(volatile s8 *)0x060632B4) = (*(volatile s8 *)0x060632B4) == '\0';
    (*(volatile s8 *)0x060632B5) = '\x01';
  }
  cVar2 = '\0';
  if ((((*(volatile u16 *)0x06021554) & 0x200) != 0) && (cVar2 = (*(volatile s8 *)0x060632B7), (*(volatile s8 *)0x060632B7) == '\0')) {
    (*(volatile s8 *)0x060632B6) = (*(volatile s8 *)0x060632B6) == '\0';
    cVar2 = '\x01';
  }
  (*(volatile s8 *)0x060632B7) = cVar2;
  uVar5 = (*(volatile u16 *)0x06021554);
  if ((((*(volatile u16 *)0x06021554) & 8) == 0) && (uVar5 = (*(volatile u16 *)0x06021562), (*(volatile s8 *)0x060632B4) == '\0')) {
    f_060610D4((u16)((*(volatile u16 *)0x06021554)),(*(volatile u32 *)0x06063774));
    uVar5 = (*(volatile u16 *)0x06021562);
  }
  else {
    f_060610D4(uVar5,(*(volatile u32 *)0x06063774));
    uVar5 = (*(volatile u16 *)0x06021554);
  }
  f_060610D4((u16)(uVar5),(*(volatile u32 *)0x06063770));
  iVar3 = 7;
  if ((*(volatile s8 *)0x060632B6) == '\0') {
    if ((*(volatile s8 *)0x060632B4) == '\0') {
      FUN_06014390(0x606134c,0x15,7);
      dVar4 = 0x6061354;
    }
    else {
      FUN_06014390(0x6061354,0x15,7);
      dVar4 = 0x606134c;
    }
    FUN_06014390(dVar4,0x15,0xc);
    FUN_06014390(0x606135c,0x1c,7);
    iVar3 = *(int *)((*(volatile u32 *)0x06063770) + 0xc);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_060143fc((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,8);
    FUN_06014390(0x6061364,0x15,8);
    iVar3 = *(int *)((*(volatile u32 *)0x06063770) + 0x10);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_060143fc((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,9);
    FUN_06014390(0x606136c,0x15,9);
    iVar3 = *(int *)((*(volatile u32 *)0x06063770) + 0x14);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_060143fc((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,10);
    FUN_06014390(0x6061374,0x15,10);
    FUN_06014390(0x606137c,0x1c,0xc);
    iVar3 = *(int *)((*(volatile u32 *)0x06063774) + 0xc);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_060143fc((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,0xd);
    FUN_06014390(0x6061384,0x15,0xd);
    iVar3 = *(int *)((*(volatile u32 *)0x06063774) + 0x10);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_060143fc((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,0xe);
    FUN_06014390(0x606138c,0x15,0xe);
    iVar3 = *(int *)((*(volatile u32 *)0x06063774) + 0x14);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_060143fc((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,0xf);
    FUN_06014390(0x6061394,0x15,0xf);
    FUN_060143c4((int)*(*(s16 *volatile *)0x0603CA20),0x1c,0x11);
    FUN_06014390(0x606139c,0x10,0x11);
    FUN_060143c4((int)(*(s16 *volatile *)0x0603CA20)[1],0x1c,0x12);
    FUN_06014390(0x60613a8,0x10,0x12);
    iVar3 = *(*(s32 *volatile *)0x0603CA2C);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    FUN_060143fc((s16)((int)(short)((uint)iVar3 >> 0x10)),0x1c,0x13);
    FUN_06014390(0x60613b4,0x10,0x13);
    FUN_06014390(0x60613c0,0x10,0x15);
    FUN_06014390(0x60613d8,0x10,0x16);
    FUN_06014390(0x60613e8,0x10,0x17);
    FUN_06014390(0x60613fc,0x10,0x18);
    FUN_06014390(0x6061418,0x10,0x19);
    FUN_06014390(0x6061430,0x10,0x1a);
  }
  else {
    bVar1 = false;
    do {
      if (!bVar1) {
        FUN_06014390((*(u8 *volatile *)0x060632B0),0x10,iVar3);
      }
      iVar3 = iVar3 + 1;
      bVar1 = iVar3 == 0x16;
    } while (iVar3 < 0x1b);
    FUN_06014390(0x606133c,0x10,0x16);
  }
  return;
}

