/* X1KANSHO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_C91C ((s32 (*)())0x0600C91C)
#define s1st_CC60 ((s32 (*)())0x0600CC60)
#define s1st_isqrt ((s32 (*)())0x0600A6B8)
#define s1st_sqrtfx ((s32 (*)())0x0600A6E4)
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
#define f_0605EBB8 ((s32 (*)())0x0605EBB8)
#define f_0605ECD0 ((s32 (*)())FN(0x0605ECD0))
#define f_0605ED00 ((s32 (*)())0x0605ED00)
#define f_0605ED78 ((s32 (*)())0x0605ED78)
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
      x033_apply_pending_exp(param_2 + 1);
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
    uVar2 = f_0605EB38();
    return uVar2;
  }
  return 0;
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
  FUN_06010c70(0x6061440,0x100);
  while (((*(volatile u16 *)0x06021554) & 0x800) == 0) {
    FUN_060111bc(1);
  }
  iVar1 = 7;
  do {
    FUN_06014390((*(u8 *volatile *)0x060632B0),0x10,iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x1b);
  FUN_06010d20(0x6061440);
  x022_camrig_stop();
  x002_cutscene_end();
  return;
}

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
  FUN_06010c70(0x6061440,0x100);
  while (((*(volatile u16 *)0x06021554) & 0x800) == 0) {
    FUN_060111bc(1);
  }
  iVar1 = 7;
  do {
    FUN_06014390((*(u8 *volatile *)0x060632B0),0x10,iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x1b);
  FUN_06010d20(0x6061440);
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
#define s1st_FAE8 ((s32 (*)())0x0600FAE8)
#define FUN_06013d24 ((s32 (*)())0x06013D24)
#define FUN_060143c4 ((s32 (*)())0x060143C4)
#define FUN_060143fc ((s32 (*)())0x060143FC)
#define FUN_06044144 ((s32 (*)())0x06044144)
#define f_060601E4 ((s32 (*)())0x060601E4)
#define f_060602BC ((s32 (*)())FN(0x060602BC))
#define f_060602FC ((s32 (*)())FN(0x060602FC))
#define f_06060A6C ((s32 (*)())0x06060A6C)
#define f_06060C9C ((s32 (*)())0x06060C9C)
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

