/* X1OBAKEN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06020dfc ((s32 (*)())0x06020DFC)
#define FUN_06020e00 ((s32 (*)())0x06020E00)
#define f_06060478 ((s32 (*)())0x06060478)
int f_0605E4BC(void);
void f_0605F454(void);
void f_0605F624(undefined4 param_1,int param_2,int param_3,int param_4);
undefined4 f_0605F8DC(void);

ORIG(0x0605E4BC) int f_0605E4BC(void)
{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  int extraout_r1;
  uint extraout_r1_00;
  uint extraout_r1_01;
  uint extraout_r1_02;
  int extraout_r1_03;
  uint extraout_r1_04;
  uint extraout_r1_05;
  uint extraout_r1_06;
  int extraout_r1_07;
  uint extraout_r1_08;
  uint extraout_r1_09;
  uint extraout_r1_10;
  uint extraout_r2;
  uint extraout_r2_00;
  uint extraout_r2_01;
  short sVar20;
  short *psVar21;
  short *psVar22;
  short *psVar23;
  short *psVar24;
  int iStack_3c;
  int local_38;
  
  iVar10 = x002_flag_test(0x438);
  if ((iVar10 == 0) && (iVar10 = x002_flag_test(0x437), iVar10 == 0)) {
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
    x022_camera_move(0x3dd0000,-1,0x32f0000,1);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,-0x8000);
    iVar10 = f_06060478(0x10f);
    iVar11 = f_06060478(0x10d);
    iVar12 = f_06060478(0x10e);
    *(undefined1 *)(iVar10 + 0x5d) = 0;
    *(undefined1 *)(iVar11 + 0x5d) = 0;
    *(undefined1 *)(iVar12 + 0x5d) = 0;
    iVar17 = *(int *)(iVar10 + 0x10);
    uVar1 = *(undefined2 *)(iVar10 + 6);
    uVar2 = *(undefined2 *)(iVar10 + 8);
    uVar3 = *(undefined2 *)(iVar10 + 10);
    iVar18 = *(int *)(iVar11 + 0x10);
    uVar4 = *(undefined2 *)(iVar11 + 6);
    uVar5 = *(undefined2 *)(iVar11 + 8);
    sVar6 = *(short *)(iVar11 + 10);
    iVar19 = *(int *)(iVar12 + 0x10);
    sVar7 = *(short *)(iVar12 + 6);
    sVar8 = *(short *)(iVar12 + 8);
    sVar9 = *(short *)(iVar12 + 10);
    s1st_sound_cmd(0x22c);
    x022_wait(0xf);
    x022_flash(3);
    s1st_sound_cmd(0x21c);
    local_38 = 0;
    iStack_3c = 0;
    do {
      if (0 < local_38) {
        local_38 = local_38 + -1;
      }
      uVar13 = s1st_rand16();
      uVar14 = s1st_rand16();
      uVar13 = ((int)uVar13 >> 4) +
               (((int)uVar13 >> 4) / 300 + ((int)uVar13 >> 0x1f) +
               (uint)((uVar13 & 0x80000000) != 0)) * -300 +
               ((int)uVar14 >> 4) +
               (((int)uVar14 >> 4) / 300 + ((int)uVar14 >> 0x1f) +
               (uint)((uVar14 & 0x80000000) != 0)) * -300;
      if (0xfa < (int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) {
        s1st_sound_cmd(0x22c);
        local_38 = 10;
      }
      if (local_38 == 0) {
        uVar13 = s1st_rand16();
        uVar14 = s1st_rand16();
        uVar13 = ((int)uVar13 >> 4) +
                 (((int)uVar13 >> 4) / 300 + ((int)uVar13 >> 0x1f) +
                 (uint)((uVar13 & 0x80000000) != 0)) * -300 +
                 ((int)uVar14 >> 4) +
                 (((int)uVar14 >> 4) / 300 + ((int)uVar14 >> 0x1f) +
                 (uint)((uVar14 & 0x80000000) != 0)) * -300;
        if (0xfa < (int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) {
          x022_flash(3);
          s1st_sound_cmd(0x21c);
        }
      }
      uVar13 = s1st_rand16();
      uVar14 = s1st_rand16();
      uVar13 = ((int)uVar13 >> 4) +
               (((int)uVar13 >> 4) / 300 + ((int)uVar13 >> 0x1f) +
               (uint)((uVar13 & 0x80000000) != 0)) * -300 +
               ((int)uVar14 >> 4) +
               (((int)uVar14 >> 4) / 300 + ((int)uVar14 >> 0x1f) +
               (uint)((uVar14 & 0x80000000) != 0)) * -300;
      if (0xfa < (int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) {
        x022_flash(3);
      }
      iVar15 = s1st_rand16();
      iVar15 = (int)((ulonglong)((longlong)(iVar15 >> 4) * 0xb60b60b7) >> 0x20);
      FUN_06020e00();
      *(uint *)(iVar10 + 0x40) =
           (extraout_r1 + (iVar15 + (uint)((extraout_r2 & 0x80000000) != 0)) * -0x5a) * -0x10000;
      iVar15 = s1st_rand16();
      iVar16 = s1st_rand16();
      psVar21 = (short *)(iVar10 + 6);
      uVar13 = (iVar16 >> 4) % 4 + (iVar15 >> 4) % 4;
      sVar20 = (short)((ulonglong)
                       ((longlong)
                        ((((int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) + -2) * 0x10000) *
                       0xb60b60b7) >> 0x20);
      FUN_06020dfc();
      *psVar21 = *psVar21 + sVar20 + (ushort)((extraout_r1_00 & 0x80000000) != 0);
      iVar15 = s1st_rand16();
      iVar16 = s1st_rand16();
      psVar21 = (short *)(iVar10 + 8);
      uVar13 = (iVar16 >> 4) % 4 + (iVar15 >> 4) % 4;
      sVar20 = (short)((ulonglong)
                       ((longlong)
                        ((((int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) + -2) * 0x10000) *
                       0xb60b60b7) >> 0x20);
      FUN_06020dfc();
      *psVar21 = *psVar21 + sVar20 + (ushort)((extraout_r1_01 & 0x80000000) != 0);
      iVar15 = s1st_rand16();
      iVar16 = s1st_rand16();
      psVar21 = (short *)(iVar10 + 10);
      uVar13 = (iVar16 >> 4) % 4 + (iVar15 >> 4) % 4;
      sVar20 = (short)((ulonglong)
                       ((longlong)
                        ((((int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) + -2) * 0x10000) *
                       0xb60b60b7) >> 0x20);
      FUN_06020dfc();
      *psVar21 = *psVar21 + sVar20 + (ushort)((extraout_r1_02 & 0x80000000) != 0);
      iVar15 = s1st_rand16();
      iVar15 = (int)((ulonglong)((longlong)(iVar15 >> 4) * 0xb60b60b7) >> 0x20);
      FUN_06020e00();
      *(uint *)(iVar11 + 0x40) =
           (extraout_r1_03 + (iVar15 + (uint)((extraout_r2_00 & 0x80000000) != 0)) * -0x5a) *
           -0x10000;
      iVar15 = s1st_rand16();
      iVar16 = s1st_rand16();
      psVar21 = (short *)(iVar11 + 6);
      uVar13 = (iVar16 >> 4) % 4 + (iVar15 >> 4) % 4;
      sVar20 = (short)((ulonglong)
                       ((longlong)
                        ((((int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) + -2) * 0x10000) *
                       0xb60b60b7) >> 0x20);
      FUN_06020dfc();
      *psVar21 = *psVar21 + sVar20 + (ushort)((extraout_r1_04 & 0x80000000) != 0);
      iVar15 = s1st_rand16();
      iVar16 = s1st_rand16();
      psVar21 = (short *)(iVar11 + 8);
      uVar13 = (iVar16 >> 4) % 4 + (iVar15 >> 4) % 4;
      sVar20 = (short)((ulonglong)
                       ((longlong)
                        ((((int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) + -2) * 0x10000) *
                       0xb60b60b7) >> 0x20);
      FUN_06020dfc();
      *psVar21 = *psVar21 + sVar20 + (ushort)((extraout_r1_05 & 0x80000000) != 0);
      iVar15 = s1st_rand16();
      iVar16 = s1st_rand16();
      psVar22 = (short *)(iVar11 + 10);
      uVar13 = (iVar16 >> 4) % 4 + (iVar15 >> 4) % 4;
      sVar20 = (short)((ulonglong)
                       ((longlong)
                        ((((int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) + -2) * 0x10000) *
                       0xb60b60b7) >> 0x20);
      FUN_06020dfc();
      *psVar22 = *psVar22 + sVar20 + (ushort)((extraout_r1_06 & 0x80000000) != 0);
      iVar15 = s1st_rand16();
      iVar15 = (int)((ulonglong)((longlong)(iVar15 >> 4) * 0xb60b60b7) >> 0x20);
      FUN_06020e00();
      *(int *)(iVar12 + 0x40) =
           (extraout_r1_07 + (iVar15 + (uint)((extraout_r2_01 & 0x80000000) != 0)) * -0x5a) *
           -0x10000;
      iVar15 = s1st_rand16();
      iVar16 = s1st_rand16();
      psVar23 = (short *)(iVar12 + 6);
      uVar13 = (iVar16 >> 4) % 4 + (iVar15 >> 4) % 4;
      sVar20 = (short)((ulonglong)
                       ((longlong)
                        ((((int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) + -2) * 0x10000) *
                       0xb60b60b7) >> 0x20);
      FUN_06020dfc();
      *psVar23 = *psVar23 + sVar20 + (ushort)((extraout_r1_08 & 0x80000000) != 0);
      iVar15 = s1st_rand16();
      iVar16 = s1st_rand16();
      psVar24 = (short *)(iVar12 + 8);
      uVar13 = (iVar16 >> 4) % 4 + (iVar15 >> 4) % 4;
      sVar20 = (short)((ulonglong)
                       ((longlong)
                        ((((int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) + -2) * 0x10000) *
                       0xb60b60b7) >> 0x20);
      FUN_06020dfc();
      *psVar24 = *psVar24 + sVar20 + (ushort)((extraout_r1_09 & 0x80000000) != 0);
      iVar15 = s1st_rand16();
      iVar16 = s1st_rand16();
      psVar21 = (short *)(iVar12 + 10);
      uVar13 = (iVar16 >> 4) % 4 + (iVar15 >> 4) % 4;
      sVar20 = (short)((ulonglong)
                       ((longlong)
                        ((((int)(uVar13 + ((uVar13 & 0x80000000) != 0)) >> 1) + -2) * 0x10000) *
                       0xb60b60b7) >> 0x20);
      FUN_06020dfc();
      *psVar21 = *psVar21 + sVar20 + (ushort)((extraout_r1_10 & 0x80000000) != 0);
      x022_wait(1);
      iStack_3c = iStack_3c + 1;
    } while (iStack_3c < 300);
    *(int *)(iVar10 + 0x40) = iVar17;
    *(undefined2 *)(iVar10 + 6) = uVar1;
    *(undefined2 *)(iVar10 + 8) = uVar2;
    *(undefined2 *)(iVar10 + 10) = uVar3;
    *(int *)(iVar11 + 0x40) = iVar18;
    *(undefined2 *)(iVar11 + 6) = uVar4;
    *(undefined2 *)(iVar11 + 8) = uVar5;
    *psVar22 = sVar6;
    *(int *)(iVar12 + 0x40) = iVar19;
    *psVar23 = sVar7;
    *psVar24 = sVar8;
    *psVar21 = sVar9;
    s1st_sound_cmd(0x224);
    while (*(int *)(iVar10 + 0x10) <= (int)(iVar17 - 0x20000U)) {
      x022_wait(1);
    }
    *(int *)(iVar10 + 0x10) = iVar17;
    *(undefined4 *)(iVar10 + 0x2c) = 0;
    *(dword *)(iVar10 + 0x40) = 0x80000000;
    *(undefined1 *)(iVar10 + 0x5d) = 1;
    s1st_sound_cmd(0x224);
    while (*(int *)(iVar11 + 0x10) <= (int)(iVar18 - 0x20000U)) {
      x022_wait(1);
    }
    *(int *)(iVar11 + 0x10) = iVar18;
    *(undefined4 *)(iVar11 + 0x2c) = 0;
    *(dword *)(iVar11 + 0x40) = 0x80000000;
    *(undefined1 *)(iVar11 + 0x5d) = 1;
    s1st_sound_cmd(0x224);
    while (*(int *)(iVar12 + 0x10) <= (int)(iVar19 - 0x20000U)) {
      x022_wait(1);
    }
    *(int *)(iVar12 + 0x10) = iVar19;
    *(undefined4 *)(iVar12 + 0x2c) = 0;
    *(dword *)(iVar12 + 0x40) = 0x80000000;
    *(undefined1 *)(iVar12 + 0x5d) = 1;
    s1st_sound_cmd(0x22c);
    x022_wait(0xf);
    x022_flash(3);
    s1st_sound_cmd(0x21c);
    x022_actor_boing(0,2);
    x022_wait(10);
    x022_actor_turn_to(0,-0x4000);
    x022_wait(0xf);
    x022_actor_turn_to(0,0x4000);
    x022_wait(0x1e);
    x022_actor_turn_to(0,-0x8000);
    x022_wait(0x14);
    x022_actor_hop(0,1);
    x002_cutscene_end();
    iVar10 = x002_flag_set(0x438);
  }
  return iVar10;
}

ORIG(0x0605F454) void f_0605F454(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x38b);
  if (iVar1 == 0) {
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x4c00000,0xf20000);
    x022_actor_wait_move(3);
    x022_actor_set_anim(3,1);
    iVar1 = 3;
  }
  else {
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x4c00000,0xf20000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    iVar1 = 0x3d;
  }
  x022_actors_face_each_other(iVar1,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x38b);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97b;
    iVar1 = 3;
  }
  else {
    iVar1 = 0x3d;
    (*(volatile u32 *)0x06023B04) = 0x97c;
  }
  x022_say(iVar1,0x80);
  x022_wait(10);
  iVar1 = x002_flag_test(0x38b);
  if (iVar1 == 0) {
    x022_actor_set_anim(3,2);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(3);
    iVar1 = 3;
  }
  else {
    x022_actor_set_anim(0x3d,2);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(0x3d);
    iVar1 = 0x3d;
  }
  x022_actor_set_pos(iVar1,0x10000000,0x10000000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4c90000,0x1640000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_to(0,0);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F624) void f_0605F624(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int a0;
  int iVar1;
  int iVar2;
  char cVar3;
  int a0_00;
  int iVar4;
  int a1;
  int iStack_28;
  
  a0 = f_06060478();
  a0_00 = param_2 * 0x10000 - *(int *)(a0 + 0xc);
  a1 = param_4 << 4;
  iVar2 = param_3;
  iVar1 = s1st___sdivsi3(a0_00,a1);
  iVar4 = iVar2 * 0x10000 - *(int *)(a0 + 0x14);
  iVar2 = s1st___sdivsi3(iVar4,a1);
  iVar4 = s1st_slAtan(iVar4,a0_00);
  if (a0 != 0) {
    x005_obj_stop(a0);
    *(undefined4 *)(a0 + 0x28) = 0;
    *(undefined4 *)(a0 + 0x2c) = 0;
    *(undefined4 *)(a0 + 0x30) = 0;
    *(dword *)(a0 + 0x3c) = 0x80000000;
    *(dword *)(a0 + 0x40) = 0x80000000;
    *(dword *)(a0 + 0x44) = 0x80000000;
    *(short *)(a0 + 8) = (short)iVar4;
    iStack_28 = 0;
    if (0 < param_4) {
      do {
        cVar3 = '\0';
        do {
          *(int *)(a0 + 0x1c) = *(int *)(a0 + 0x1c) + 0x2000;
          *(int *)(a0 + 0x20) = *(int *)(a0 + 0x20) + -0x2000;
          *(int *)(a0 + 0x24) = *(int *)(a0 + 0x24) + 0x2000;
          s1st_wait_frames(2);
          cVar3 = cVar3 + '\x01';
        } while (cVar3 < '\x04');
        cVar3 = '\0';
        s1st_wait_frames(3);
        do {
          *(int *)(a0 + 0x1c) = *(int *)(a0 + 0x1c) + -0x4000;
          *(int *)(a0 + 0x20) = *(int *)(a0 + 0x20) + 0x4000;
          *(int *)(a0 + 0x24) = *(int *)(a0 + 0x24) + -0x4000;
          s1st_wait_frames(2);
          cVar3 = cVar3 + '\x01';
        } while (cVar3 < '\x02');
        cVar3 = '\0';
        s1st_sound_cmd(0x20d);
        *(int *)(a0 + 0x1c) = *(int *)(a0 + 0x1c) + -0x2000;
        *(int *)(a0 + 0x20) = *(int *)(a0 + 0x20) + 0x2000;
        *(int *)(a0 + 0x24) = *(int *)(a0 + 0x24) + -0x2000;
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(dword *)(a0 + 0x10) = *(int *)(a0 + 0x10) - 0xa0000;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames(1);
        *(int *)(a0 + 0x1c) = *(int *)(a0 + 0x1c) + -0x2000;
        *(int *)(a0 + 0x20) = *(int *)(a0 + 0x20) + 0x2000;
        *(int *)(a0 + 0x24) = *(int *)(a0 + 0x24) + -0x2000;
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(dword *)(a0 + 0x10) = *(int *)(a0 + 0x10) - 0x40000;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames(1);
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames(1);
        do {
          *(int *)(a0 + 0x1c) = *(int *)(a0 + 0x1c) + 0x2000;
          *(int *)(a0 + 0x20) = *(int *)(a0 + 0x20) + -0x2000;
          *(int *)(a0 + 0x24) = *(int *)(a0 + 0x24) + 0x2000;
          *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
          *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
          s1st_wait_frames(1);
          cVar3 = cVar3 + '\x01';
        } while (cVar3 < '\x02');
        cVar3 = '\0';
        do {
          *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
          *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
          s1st_wait_frames(1);
          cVar3 = cVar3 + '\x01';
        } while ('\x02' >= cVar3);
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(dword *)(a0 + 0x10) = *(int *)(a0 + 0x10) + 0x10000;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames((uint)('\x02' < cVar3));
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames(1);
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames(1);
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(dword *)(a0 + 0x10) = *(int *)(a0 + 0x10) + 0x20000;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames(1);
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames(1);
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(dword *)(a0 + 0x10) = *(int *)(a0 + 0x10) + 0x40000;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames(1);
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(dword *)(a0 + 0x10) = *(int *)(a0 + 0x10) + 0x70000;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames(1);
        *(int *)(a0 + 0xc) = *(int *)(a0 + 0xc) + iVar1;
        *(int *)(a0 + 0x14) = *(int *)(a0 + 0x14) + iVar2;
        s1st_wait_frames(1);
        iStack_28 = iStack_28 + 1;
      } while (iStack_28 < param_4);
    }
    *(int *)(a0 + 0xc) = param_2 << 0x10;
    *(int *)(a0 + 0x14) = param_3 << 0x10;
    s1st_wait_frames(1);
  }
  return;
}

ORIG(0x0605F8DC) undefined4 f_0605F8DC(void)
{
  x022_set_color_base(0,0,0);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060510 ((s32 (*)())0x06060510)
int f_0605EEA8(void);
int f_0605F200(void);

ORIG(0x0605EEA8) int f_0605EEA8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x439);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x437), iVar1 == 0)) {
    x002_cutscene_begin();
    x022_camera_move(0x5390000,-1,0x3e20000,1);
    iVar1 = (*(volatile u32 *)0x0603CA80);
    *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfd000000;
    *(word *)(iVar1 + 2) = 0x5000;
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,0x2000);
    f_0605F624(0xdd,0x518,0x3d9,1);
    x022_actor_turn_to(0,-0x2000);
    f_0605F624(0xde,0x563,0x43e,1);
    x022_actor_turn_to(0,0);
    f_0605F624(0xdc,0x596,0x44c,1);
    x022_actor_turn_to(0,0x2000);
    x022_wait(0x14);
    f_0605F624(0xdd,0x4de,0x426,1);
    x022_actor_turn_to(0,-0x2000);
    f_0605F624(0xde,0x550,0x402,1);
    x022_actor_turn_to(0,0);
    x022_wait(10);
    f_0605F624(0xdc,0x5b0,0x460,1);
    x022_actor_turn_to(0,0x2000);
    x022_wait(0x14);
    f_0605F624(0xdd,0x549,0x451,1);
    x022_actor_turn_to(0,0);
    f_0605F624(0xde,0x563,0x3d7,1);
    f_0605F624(0xdc,0x5d9,0x42b,1);
    x022_actor_turn_to(0,0x2000);
    x022_wait(0x14);
    f_0605F624(0xdd,0x570,0x410,1);
    iVar1 = f_06060478(0xdd);
    *(undefined2 *)(iVar1 + 8) = 0;
    x022_wait(1);
    f_0605F624(0xde,0x590,0x410,1);
    iVar1 = f_06060478(0xde);
    *(undefined2 *)(iVar1 + 8) = 0;
    x022_wait(1);
    f_0605F624(0xdc,0x590,0x3f0,1);
    iVar1 = f_06060478(0xdc);
    *(undefined2 *)(iVar1 + 8) = 0;
    x022_wait(0x1e);
    *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5700000,0x3f00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,0);
    x022_wait(10);
    x022_actor_turn_to(0,0x4000);
    x022_wait(10);
    x022_actor_turn_to(0,0);
    x022_wait(10);
    x022_actor_turn_to(0,0x4000);
    x022_wait(10);
    x022_actor_turn_to(0,0);
    x022_wait(0x14);
    x022_actor_boing(0,2);
    x022_wait(0x14);
    x022_actor_turn_to(0,0x4000);
    x022_wait(0x14);
    x022_actor_boing(0,2);
    x022_wait(0x14);
    x022_actor_turn_to(0,-0x4000);
    x022_wait(0x14);
    x022_actor_set_anim(0,4);
    x022_actor_wait_anim(0);
    x022_wait(0x14);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x55b0000,0x3c20000);
    x022_actor_wait_move(3);
    x022_actor_set_anim(3,1);
    x022_actors_face_each_other(3,0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x9a3;
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_set_anim(3,2);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(3);
    x022_actor_set_pos(3,0x10000000,0x10000000);
    s1st_sound_cmd(0x261);
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x439);
  }
  return iVar1;
}

ORIG(0x0605F200) int f_0605F200(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x43a);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x437), iVar1 == 0)) {
    x002_cutscene_begin();
    x022_portrait_preload(3);
    x022_actor_set_anim(0,1);
    f_06060510(0xd7,0x6061b5c);
    x022_wait(5);
    s1st_sound_cmd(0x234);
    x022_actor_turn_to(0,0x6000);
    x022_camera_move(0x5600000,-1,0x2540000,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
    x022_wait(0x28);
    f_06060510(0xd7,0x6061b2c);
    x022_wait(0x1e);
    s1st_sound_cmd(0x235);
    s1st_sound_cmd(0x242);
    x022_wait(0xf);
    s1st_sound_cmd(0x242);
    x022_wait(5);
    s1st_sound_cmd(0x245);
    x022_wait(10);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x245);
    x022_wait(4);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x224);
    x022_camera_follow(0,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    x022_wait(0x14);
    s1st_sound_cmd(0x242);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x5910000,0x2920000);
    x022_actor_wait_move(3);
    x022_actor_set_anim(3,1);
    x022_actor_turn_toward(3,0);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x9a4;
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_set_anim(3,2);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(3);
    x022_actor_set_pos(3,0x10000000,0x10000000);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x245);
    x022_wait(4);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x245);
    x022_wait(2);
    s1st_sound_cmd(0x245);
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x43a);
  }
  return iVar1;
}

