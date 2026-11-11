/* X1RINO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define f_0606034C ((s32 (*)())FN(0x0606034C))
#define f_060603C4 ((s32 (*)())FN(0x060603C4))
int f_0605E0CC(void);
void f_0605E104(void);
void f_0605E1AC(void);
void f_0605E2A8(void);
void f_0605E3A4(void);
void f_0605E450(void);
void f_0605E548(void);
void f_0605E650(void);
void f_0605E6F8(void);
void f_0605E7A4(void);
void f_0605E89C(void);
void f_0605E998(void);
void f_0605EA40(void);
void f_0605EB3C(void);
void f_0605EBE8(void);
void f_0605ECE4(void);
void f_0605F180(void);
int f_0605F280(void);
void f_0605F2B8(void);
void f_0605F37C(void);
undefined4 f_0605F488(void);
int f_0605F520(void);
int f_0605F580(void);
int f_0605F5C8(void);
void f_0606062C(void);
void f_06060AD4(void);

ORIG(0x0605E0CC) int f_0605E0CC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x967;
  x022_say(0x10,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E104) void f_0605E104(void)
{
  x002_prefetch_exit(2);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0606034C(0x1b5,0x6061e18);
  f_060603C4(0x1b5);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3b00000,0x2380000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605E1AC) void f_0605E1AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52b);
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(-1,0x80);
    x002_cutscene_end();
  }
  else {
    x002_prefetch_exit(3);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
    f_0606034C(0x1b3,0x6061e18);
    f_060603C4(0x1b3);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2700000,0x2300000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  return;
}

ORIG(0x0605E2A8) void f_0605E2A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52b);
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(-1,0x80);
    x002_cutscene_end();
  }
  else {
    x002_prefetch_exit(4);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    f_0606034C(0x1b4,0x6061e18);
    f_060603C4(0x1b4);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3180000,0x2d00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  }
  return;
}

ORIG(0x0605E3A4) void f_0605E3A4(void)
{
  x002_prefetch_exit(5);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0606034C(0x1b2,0x6061e18);
  f_060603C4(0x1b2);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2080000,0x3300000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  return;
}

ORIG(0x0605E450) void f_0605E450(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52b);
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(-1,0x80);
    x002_cutscene_end();
  }
  else {
    x002_prefetch_exit(8);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_0606034C(0x1ba,0x6061e18);
    f_060603C4(0x1ba);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x4900000,0x3b80000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  }
  return;
}

ORIG(0x0605E548) void f_0605E548(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52b);
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x98a;
    x022_say(-1,0x80);
    x002_cutscene_end();
  }
  else {
    x002_prefetch_exit(9);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_0606034C(0x1ad,0x6061e48);
    f_0606034C(0x1a6,0x6061e18);
    f_060603C4(0x1a6);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x4200000,0x6d80000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  }
  return;
}

ORIG(0x0605E650) void f_0605E650(void)
{
  x002_prefetch_exit(10);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0606034C(0x1bb,0x6061e18);
  f_060603C4(0x1bb);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5f00000,0x6180000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  return;
}

ORIG(0x0605E6F8) void f_0605E6F8(void)
{
  x002_prefetch_exit(0xb);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0606034C(0x1bc,0x6061e18);
  f_060603C4(0x1bc);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6380000,0x4d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  return;
}

ORIG(0x0605E7A4) void f_0605E7A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52b);
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(-1,0x80);
    x002_cutscene_end();
  }
  else {
    x002_prefetch_exit(0xc);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_0606034C(0x1b9,0x6061e18);
    f_060603C4(0x1b9);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x6500000,0x3980000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  }
  return;
}

ORIG(0x0605E89C) void f_0605E89C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52b);
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(-1,0x80);
    x002_cutscene_end();
  }
  else {
    x002_prefetch_exit(0xd);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    f_0606034C(0x1b7,0x6061e18);
    f_060603C4(0x1b7);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x6380000,0x1d00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  }
  return;
}

ORIG(0x0605E998) void f_0605E998(void)
{
  x002_prefetch_exit(0xe);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0606034C(0x1b6,0x6061e18);
  f_060603C4(0x1b6);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4f00000,0x2580000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  return;
}

ORIG(0x0605EA40) void f_0605EA40(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52b);
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(-1,0x80);
    x002_cutscene_end();
  }
  else {
    x002_prefetch_exit(0xf);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    f_0606034C(0x1bd,0x6061e18);
    f_060603C4(0x1bd);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3d00000,0x3080000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  }
  return;
}

ORIG(0x0605EB3C) void f_0605EB3C(void)
{
  x002_prefetch_exit(0x10);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0606034C(0x1bf,0x6061e18);
  f_060603C4(0x1bf);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4d00000,0x3480000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x10;
  return;
}

ORIG(0x0605EBE8) void f_0605EBE8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52b);
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(-1,0x80);
    x002_cutscene_end();
  }
  else {
    x002_prefetch_exit(0x11);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    f_0606034C(0x1b8,0x6061e18);
    f_060603C4(0x1b8);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5380000,0x2d00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x11;
  }
  return;
}

ORIG(0x0605ECE4) void f_0605ECE4(void)
{
  x002_prefetch_exit(0x12);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0606034C(0x1be,0x6061e18);
  f_060603C4(0x1be);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4200000,0x3e80000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x12;
  return;
}

ORIG(0x0605F180) void f_0605F180(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x512);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x989;
    x022_say(-1,0x80);
  }
  else {
    x022_actor_get(0);
    x022_actor_get(0);
    x002_prefetch_exit(7);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_0606034C(0x197,0x6061e48);
    f_0606034C(0x198,0x6061e18);
    f_060603C4(0x198);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3000000,0x6f40000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F280) int f_0605F280(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x989;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F2B8) void f_0605F2B8(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x022_actor_turn_toward(0x10,0);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x968;
  x022_say(0x10,0x80);
  x022_wait(10);
  (*(code *)0x27180e0)(0x10,1);
  x022_actor_set_anim(0x10,2);
  x022_actor_walk_to(0x10,0x1f00000,0x5300000);
  x022_actor_wait_move(0x10);
  x022_actor_set_anim(0x10,1);
  x022_actor_set_pos(0x10,0x10000000,0x10000000);
  x002_cutscene_end();
  x002_flag_set(0x51a);
  return;
}

ORIG(0x0605F37C) void f_0605F37C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_set_anim(0,1);
  iVar1 = x022_actor_get(0);
  if (iVar1 != 0) {
    x022_actor_set_pos(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x47e0000,0x1b00000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actors_face_each_other(1,0);
  (*(volatile u32 *)0x06023B04) = 0x988;
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x45e0000,0x1d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_set_anim(1,2);
  iVar1 = x022_actor_get(0);
  if (iVar1 != 0) {
    x022_actor_walk_to(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_wait_move(1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_turn_to(0,0);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F488) undefined4 f_0605F488(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x394);
  if (iVar1 == 0) {
    s1st_task_add(FN(0x0605F580),0x100);
  }
  else {
    x002_cutscene_begin();
    x022_cutscene_start(0x6060e18);
    x022_set_talk(0x606113c);
    x002_cutscene_end();
  }
  iVar1 = x002_flag_test(0x51a);
  if (iVar1 == 0) {
    s1st_task_add(FN(0x0605F520),0x100);
  }
  else {
    x022_actor_set_pos(0x10,0x10000000,0x10000000);
  }
  return 0;
}

ORIG(0x0605F520) int f_0605F520(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x51a);
  if (iVar1 == 0) {
    iVar1 = x022_actor_get(0x10);
    if ((*(int *)(iVar1 + 0xc) + 0xfdffffffU < 0x1fffff) &&
       (*(int *)(iVar1 + 0x14) + 0xfadfffffU < 0x1fffff)) {
      *(*(u32 *volatile *)0x0602A06C) = 100;
      iVar1 = s1st_task_remove(FN(0x0605F520));
    }
  }
  return iVar1;
}

ORIG(0x0605F580) int f_0605F580(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0);
  if ((*(int *)(iVar1 + 0xc) + 0xfbdfffffU < 0x7fffff) &&
     (*(int *)(iVar1 + 0x14) + 0xfe7fffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x65;
  }
  return iVar1;
}

ORIG(0x0605F5C8) int f_0605F5C8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(code *)0x2431250)(0x15d,0x6078000);
  x022_actors_face_each_other(0x43,0);
  s1st_load_wait();
  x033_level_to(0x43,0x6d, 0x9c2, 0x98c);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0606062C) void f_0606062C(void)
{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  iVar5 = 0;
  do {
    uVar7 = 0;
    do {
      if (iVar5 == 0) {
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        uVar6 = ((int)uVar1 >> 2) + 9;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = ((int)uVar1 >> 2) + 5;
        if (0x1f < iVar4) {
          iVar4 = 0x1f;
        }
        uVar3 = (ushort)iVar4;
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = (int)uVar1 >> 2;
        iVar2 = (uVar7 & 1) + 8;
LAB_06060750:
        uVar1 = iVar4 + iVar2;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar3 = (ushort)((uVar6 & 0x1f) << 10) | (ushort)((uVar1 & 0x1f) << 5) | uVar3 & 0x1f |
                0x8000;
      }
      else if (iVar5 == 1) {
        uVar1 = uVar7 - 0x40;
        uVar3 = 0;
        if ((-1 < (int)uVar1) && ((uVar1 & 8) != 0)) {
          iVar4 = (int)(uVar1 + ((uVar1 & 0x80000000) != 0)) >> 1;
          uVar6 = iVar4 + 0x15;
          if (0x1f < (int)uVar6) {
            uVar6 = 0x1f;
          }
          iVar2 = iVar4 + 0x10;
          if (0x1f < iVar2) {
            iVar2 = 0x1f;
          }
          uVar3 = (ushort)iVar2;
          iVar2 = (uVar1 & 1) + 0x13;
          goto LAB_06060750;
        }
      }
      else {
        uVar3 = 0xffff;
        if ((uVar7 + 10 & 0x20) == 0) {
          uVar3 = 0;
        }
      }
      *(ushort *)(iVar5 * 0x100 + 0x6061fccU + uVar7 * 2) = uVar3;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < 0x80);
    iVar5 = iVar5 + 1;
    if (0 < iVar5) {
      return;
    }
  } while( true );
}

ORIG(0x06060AD4) void f_06060AD4(void)
{
  uint uVar1;
  int iVar2;
  dword a1;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  do {
    uVar1 = s1st_vdp1_slot_find_free();
    *(short *)(iVar3 * 2 + 0x60651ec) = (short)uVar1;
    s1st_vdp1_slot_alloc((u16)(uVar1 & 0xffff),0x20,0x40,1,0,0x10);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 4);
  iVar3 = 0;
  a1 = 0x6061ec8;
  iVar4 = 0;
  do {
    s1st_dsp_job_new(0x11,iVar4 + 0x6061e78,FN(0x060607C0),1);
    iVar2 = s1st_tex_addr((u16)((int)*(undefined2 *)(iVar3 * 2 + 0x60651ec)));
    *(int *)(a1 + 0x30) = iVar2;
    s1st_dsp_job_chain(0x22,a1,0);
    a1 = a1 + 0x3c;
    iVar3 = iVar3 + 1;
    iVar4 = iVar4 + 0x28;
  } while (1 >= iVar3);
  s1st_dsp_job_new(0x33,0x60650cc,FN(0x06060914),((s32)(1 < iVar3)));
  (*(volatile u32 *)0x060650E0) = 0;
  iVar3 = 1;
  iVar4 = 0x18;
  do {
    s1st_dsp_job_chain(0x33,iVar4 + 0x60650cc,0);
    *(undefined4 *)(((u8 *)0x060650E0) + iVar4) = 0;
    iVar3 = iVar3 + 1;
    iVar4 = iVar4 + 0x18;
  } while (iVar3 < 5);
  f_0606062C();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_0600ff80 ((s32 (*)())FN1ST(0x0600FF80))
void f_06060914(undefined4 param_1,uint param_2);

ORIG(0x06060914) void f_06060914(undefined4 param_1,uint param_2)
{
  int pipe_sh0;
  int pipe_sh1;
  uint uVar1;
  int iVar2;


  int iVar3;
  
  FUN_0600ff80(0xf);
  uVar1 = param_2;
  if ((int)param_2 < 0) {
    uVar1 = param_2 + 3;
  }
  iVar2 = (int)uVar1 >> 2;
  pipe_sh0 = iVar2;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x3f;
  }
  iVar2 = (s32)(iVar2) >> 6;
  iVar3 = pipe_sh0 + iVar2 * -0x40;
  (*(volatile u32 *)0x060650CC) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651EC)));
  (*(volatile u32 *)0x060650D0) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651F0)));
  (*(volatile u32 *)0x060650D0) = (*(volatile u32 *)0x060650D0) + iVar3 * 0x40;
  (*(volatile u32 *)0x060650D4) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651F0)));
  (*(volatile u32 *)0x060650D4) = (*(volatile u32 *)0x060650D4) + iVar3 * 0x40;
  (*(volatile u32 *)0x060650D8) = (0x40 - iVar3) * 0x20;
  (*(volatile u32 *)0x060650DC) = 0;
  (*(volatile u32 *)0x060650E4) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651EC)));
  (*(volatile u32 *)0x060650E4) = (0x3f - iVar3) * 0x40 + (*(volatile u32 *)0x060650E4);
  (*(volatile u32 *)0x060650E8) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651F0)));
  (*(volatile u32 *)0x060650EC) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651F0)));
  (*(volatile u32 *)0x060650F4) = 0;
  iVar2 = (int)(((param_2 & 0x80000000) != 0) + param_2) >> 1;
  (*(volatile u32 *)0x060650F0) = iVar3 * 0x20;
  pipe_sh1 = iVar2;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x3f;
  }
  iVar2 = (s32)(iVar2) >> 6;
  iVar2 = pipe_sh1 + iVar2 * -0x40;
  (*(volatile u32 *)0x060650FC) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651EC)));
  (*(volatile u32 *)0x06065100) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651F0)));
  (*(volatile u32 *)0x06065100) = (*(volatile u32 *)0x06065100) + iVar2 * 0x40;
  (*(volatile u32 *)0x06065104) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651F2)));
  (*(volatile u32 *)0x06065104) = (*(volatile u32 *)0x06065104) + iVar2 * 0x40;
  (*(volatile u32 *)0x06065108) = (0x40 - iVar2) * 0x20;
  (*(volatile u32 *)0x0606510C) = 1;
  (*(volatile u32 *)0x06065114) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651EC)));
  (*(volatile u32 *)0x06065114) = (0x3f - iVar2) * 0x40 + (*(volatile u32 *)0x06065114);
  (*(volatile u32 *)0x06065118) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651F0)));
  (*(volatile u32 *)0x0606511C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651F2)));
  (*(volatile u32 *)0x06065120) = iVar2 * 0x20;
  (*(volatile u32 *)0x06065124) = 1;
  (*(volatile u32 *)0x0606512C) = s1st_tex_addr(0x5b);
  (*(volatile u32 *)0x06065130) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060651F2)));
  (*(volatile u32 *)0x06065134) = s1st_tex_addr(0x58);
  (*(volatile u32 *)0x06065138) = 0x800;
  (*(volatile u32 *)0x0606513C) = 3;
  (*(volatile u32 *)0x06065140) = 1;
  FUN_0600ff80(0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define f_06060C2C ((s32 (*)())FN(0x06060C2C))
void f_0605EE80(void);

ORIG(0x0605EE80) void f_0605EE80(void)
{
  /* funcdiff: --stub 06070150=0x060E0000,060701D4=0,06070168=0,060701A4=0,06070198=0,06070180=0,0607018C=0,0607027C=0,06070264=0,06070288=0,060700E4=0,06070000=0,0602A330=0,0602A33C=0,0603CAB0=0,0602A024=0,060128E8=0 --nargs 06070150=1,060701D4=2,06070168=2,060701A4=3,06070198=1,06070180=1,0607018C=3,0607027C=4,06070264=2,06070288=0,060700E4=2,06070000=1,0602A330=0,0602A33C=0,0603CAB0=2,0602A024=0,060128E8=1 */
  /* the x022 cutscene exports, the camera shake, cutscene begin/end and the sound command answer at once so the grid runs the whole sequence; their arguments are still compared */
  u32 pipe_frame[61];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  word *pwVar2;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x513);
  if (iVar1 == 0) {
    f_06060C2C(((undefined1 *)((u8 *)pipe_frame + 0x0)),0x605ed90,10);
    f_06060C2C(((undefined1 *)((u8 *)pipe_frame + 0x58)),0x605ede8,0xf);
    f_06060C2C(((undefined1 *)((u8 *)pipe_frame + 0x9C)),0x605ee2c,0xb);
    iVar1 = x022_actor_get(0);
    if ((short)(*(short *)(iVar1 + 8) + 0x2000U) < 0) {
      iVar1 = x022_actor_get(0);
      if (0x3fff < -(int)(short)(*(short *)(iVar1 + 8) + 0x2000)) goto LAB_0605f14e;
    }
    else {
      iVar1 = x022_actor_get(0);
      if ((short)0x3fff < (short)(*(short *)(iVar1 + 8) + 0x2000U)) goto LAB_0605f14e;
    }
    s1st_sound_cmd(0x1e);
    (*(word * *)((u8 *)pipe_frame + 0xF0)) = (word *)((*(volatile u32 *)0x0603CA80) + 0x14);
    pwVar2 = (word *)((*(volatile u32 *)0x0603CA80) + 2);
    *(*(word * *)((u8 *)pipe_frame + 0xF0)) = 0x71c7;
    *pwVar2 = 0xe000;
    x022_camera_move(0x1f00000,-1,0x6500000,1);
    x022_wait(0x3c);
    x022_actor_set_pos(0xe,0x1f00000,0x6500000);
    s1st_sound_cmd(0x223);
    x005_camera_shake(0xa0000,1);
    x022_wait(10);
    x005_camera_shake(0,0);
    x022_wait(0x14);
    s1st_sound_cmd(0x211);
    x022_actor_run_script(0xe,(int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
    x022_actor_wait_script(0xe);
    x022_camera_set_speed(0x3c0000,0x1e0000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    x022_camera_move(0x4200000,-1,0x5d00000,1);
    x022_camera_wait();
    x022_wait(0x14);
    x022_actor_run_script(0xe,(int)((undefined1 *)((u8 *)pipe_frame + 0x58)));
    x022_actor_wait_script(0xe);
    x022_wait(0x14);
    s1st_sound_cmd(0x212);
    x022_actor_run_script(0xe,(int)((undefined1 *)((u8 *)pipe_frame + 0x9C)));
    x022_actor_wait_script(0xe);
    x022_wait(10);
    iVar1 = x022_actor_get(0xe);
    *(undefined1 *)(iVar1 + 0x5d) = 2;
    x022_actor_hop(0xe,3);
    x022_actor_walk_to(0xe,0x4100000,0x56d0000);
    x022_wait(0x12);
    s1st_sound_cmd(0x249);
    x022_actor_wait_move(0xe);
    s1st_sound_cmd(0x249);
    x022_actor_hop(0xe,2);
    x022_actor_walk_to(0xe,0x4100000,0x52f0000);
    x022_wait(10);
    s1st_sound_cmd(0x249);
    x022_actor_wait_move(0xe);
    s1st_sound_cmd(0x249);
    x022_wait(10);
    x022_actor_hop(0xe,2);
    x022_actor_walk_to(0xe,0x4100000,0x4fa0000);
    x022_wait(10);
    s1st_sound_cmd(0x249);
    x022_actor_wait_move(0xe);
    s1st_sound_cmd(0x249);
    x022_wait(10);
    s1st_sound_cmd(0x249);
    x022_wait(8);
    s1st_sound_cmd(0x249);
    x022_wait(6);
    s1st_sound_cmd(0x249);
    x022_wait(4);
    s1st_sound_cmd(0x249);
    x022_wait(2);
    s1st_sound_cmd(0x249);
    x022_wait(1);
    x022_actor_set_pos(0xe,0x10000000,0x10000000);
    x002_flag_set(0x513);
    x002_play_scene_music();
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98b;
    x022_say(-1,0x80);
  }
LAB_0605f14e:
  x002_cutscene_end();
  return;
}

