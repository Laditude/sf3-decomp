/* X1TOUE00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E830 ((s32 (*)())FN(0x0605E830))
#define f_0605EFF4 ((s32 (*)())FN(0x0605EFF4))
#define f_0605FC08 ((s32 (*)())FN(0x0605FC08))
#define f_0605FC88 ((s32 (*)())FN(0x0605FC88))
#define f_06060030 ((s32 (*)())FN(0x06060030))
void f_0605E07C(void);
void f_0605E120(void);
void f_0605E1C4(void);
void f_0605E268(void);
void f_0605E30C(void);
void f_0605E3AC(void);
void f_0605E44C(void);
void f_0605E4EC(void);
void f_0605E58C(void);
void f_0605E598(void);
void f_0605E610(void);
void f_0605E634(void);
undefined4 f_0605E69C(void);
void f_0605E6C0(void);
void f_0605EE18(void);
void f_06060388(void);
void f_060607C0(void);

ORIG(0x0605E07C) void f_0605E07C(void)
{
  if ((*(volatile u32 *)0x06060928) == 0) {
    (*(volatile u32 *)0x06060928) = 1;
    x002_cutscene_begin();
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1300000,0x2d00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,0);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x022_wait(5);
    x022_camera_wait();
    f_0605EFF4(0,0x968);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E120) void f_0605E120(void)
{
  if ((*(volatile u32 *)0x06060928) == 0) {
    (*(volatile u32 *)0x06060928) = 1;
    x002_cutscene_begin();
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2d00000,0x1d00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,0x4000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x022_wait(5);
    x022_camera_wait();
    f_0605EFF4(3,0x969);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E1C4) void f_0605E1C4(void)
{
  if ((*(volatile u32 *)0x06060928) == 0) {
    (*(volatile u32 *)0x06060928) = 1;
    x002_cutscene_begin();
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1d00000,0x300000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,-0x8000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    x022_wait(5);
    x022_camera_wait();
    f_0605EFF4(2,0x96a);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E268) void f_0605E268(void)
{
  if ((*(volatile u32 *)0x06060928) == 0) {
    (*(volatile u32 *)0x06060928) = 1;
    x002_cutscene_begin();
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x300000,0x1300000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,-0x4000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    x022_wait(5);
    x022_camera_wait();
    f_0605EFF4(1,0x96b);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E30C) void f_0605E30C(void)
{
  if ((*(volatile u32 *)0x06060928) == 0) {
    (*(volatile u32 *)0x06060928) = 1;
    x002_cutscene_begin();
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1300000,0x2d00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,0);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x022_wait(5);
    x022_camera_wait();
    f_0605EFF4(0,0xffffffff);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E3AC) void f_0605E3AC(void)
{
  if ((*(volatile u32 *)0x06060928) == 0) {
    (*(volatile u32 *)0x06060928) = 1;
    x002_cutscene_begin();
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2d00000,0x1d00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,0x4000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x022_wait(5);
    x022_camera_wait();
    f_0605EFF4(3,0xffffffff);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E44C) void f_0605E44C(void)
{
  if ((*(volatile u32 *)0x06060928) == 0) {
    (*(volatile u32 *)0x06060928) = 1;
    x002_cutscene_begin();
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1d00000,0x300000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,-0x8000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    x022_wait(5);
    x022_camera_wait();
    f_0605EFF4(2,0xffffffff);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E4EC) void f_0605E4EC(void)
{
  if ((*(volatile u32 *)0x06060928) == 0) {
    (*(volatile u32 *)0x06060928) = 1;
    x002_cutscene_begin();
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x300000,0x1300000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,-0x4000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    x022_wait(5);
    x022_camera_wait();
    f_0605EFF4(1,0xffffffff);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E58C) void f_0605E58C(void)
{
  (*(volatile u32 *)0x06060928) = 0;
  return;
}

ORIG(0x0605E598) void f_0605E598(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x967;
  x022_say(0x3d,0x80);
  x022_wait(5);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x700000,0xd00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E610) void f_0605E610(void)
{
  undefined4 pipe_r0;
  
  (*(volatile u32 *)0x06023B04) = 0x96c;
  pipe_r0 = ((s32 (*)())x022_say)(0x3d,0x80);
  return;
}

ORIG(0x0605E634) void f_0605E634(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x96d;
  x022_say_keep(0x3d,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96f;
    x022_say(0x3d,0x80);
    f_0605E830();
  }
  else {
    x022_say(0x3d,0x80);
  }
  return;
}

ORIG(0x0605E69C) undefined4 f_0605E69C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x501);
  if (iVar1 == 0) {
    f_0605E6C0();
  }
  return 0;
}

ORIG(0x0605E6C0) void f_0605E6C0(void)
{
  x002_cutscene_begin();
  x022_set_talk(0x6060a94);
  x022_cutscene_start(0x6060974);
  x022_actor_set_pos(0,0x700000,0xd00000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  x022_camera_move(0x1700000,0xffec0000,0x2f00000,0);
  *(*(u16 *volatile *)0x0603CA20) = *(*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  (*(volatile u32 *)0x06023B04) = 0x966;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_camera_move(0x8c0000,0xffc40000,0x1e00000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x6000;
  x022_camera_wait();
  x022_camera_move(0x3c0000,0xff9c0000,0xd00000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
  x022_camera_wait();
  x022_actor_run_script(0,0x6060f7c);
  x022_actor_boing(0x3d,1);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x3d,0,0x6060ca8);
  x022_actor_set_speed(0x3d,0x80000,0x40000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EE18) void f_0605EE18(void)
{
  undefined4 pipe_r0;
  
  (*(byte *volatile *)0x06062A50) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06062A50) & 2) == 0) {
    (*(volatile u32 *)0x06062A4C) = 0x29210c;
    (*(volatile u16 *)0x06062A48) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06062A4C) = 0x60a000c;
    (*(volatile u16 *)0x06062A48) = (*(volatile s16 *)0x060A0008);
  }
  f_0605FC08();
  f_0605FC88(0x6060b48);
  f_06060030(0x106,0xc0000);
  pipe_r0 = ((s32 (*)())x006_set_hooks)(0x6060b7c);
  return;
}

ORIG(0x06060388) void f_06060388(void)
{
  int iVar1;
  int iVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  ushort *puVar6;
  int iVar7;
  ushort uVar8;
  int iVar9;
  ushort *puVar10;
  
  iVar9 = 0;
  puVar10 = (ushort *)0x6061654;
  do {
    iVar7 = 0;
    puVar6 = puVar10;
    do {
      if (iVar9 == 0) {
        iVar1 = iVar7 * 3;
        if (iVar1 < 0) {
          iVar1 = iVar1 + 0xf;
        }
        iVar1 = iVar1 >> 4;
        iVar2 = iVar7;
        if (iVar7 < 0) {
          iVar2 = iVar7 + 3;
        }
        uVar4 = iVar2 >> 2;
        iVar2 = iVar7;
        if (iVar7 < 0) {
          iVar2 = iVar7 + 3;
        }
        if (iVar1 < 0) {
          iVar1 = 0;
        }
        if (0x1f < iVar1) {
          iVar1 = 0x1f;
        }
        uVar8 = (ushort)iVar1;
        uVar5 = uVar4;
        if ((int)uVar4 < 0) {
          uVar5 = 0;
        }
        if (0x1f < (int)uVar5) {
          uVar5 = 0x1f;
        }
        if (iVar2 >> 2 < 0) {
          uVar4 = 0;
        }
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        uVar3 = (ushort)((uVar4 & 0x1f) << 10) | (ushort)((uVar5 & 0x1f) << 5);
      }
      else {
        uVar4 = iVar7 - 0x40;
        if ((int)uVar4 < 0) {
          uVar4 = 0;
        }
        iVar1 = uVar4 * 3;
        if (iVar1 < 0) {
          iVar1 = iVar1 + 3;
        }
        uVar5 = iVar1 >> 2;
        if (0x1f < (int)uVar5) {
          uVar5 = 0x1f;
        }
        uVar4 = (int)(uVar4 + ((uVar4 & 0x80000000) != 0)) >> 1;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        uVar3 = (ushort)((uVar4 & 0x1f) << 10) | (ushort)((uVar5 & 0x1f) << 5);
        uVar8 = (ushort)uVar4;
      }
      *puVar6 = uVar3 | uVar8 & 0x1f | 0x8000;
      iVar7 = iVar7 + 1;
      puVar6 = puVar6 + 1;
    } while (0x7f >= iVar7);
    puVar10 = puVar10 + 0x80;
    iVar9 = iVar9 + 1;
  } while (iVar9 <= (int)(uint)(0x7f < iVar7));
  return;
}

ORIG(0x060607C0) void f_060607C0(void)
{
  dword a1;
  int iVar1;
  
  f_06060388();
  s1st_dsp_job_new(0x11,0x60613a4,FN(0x060605C8),1);
  s1st_dsp_job_new(0x11,0x60613cc,FN(0x06060494),1);
  s1st_dsp_job_chain(0x22,0x60613f4,0);
  (*(volatile u32 *)0x06061424) = s1st_tex_addr(0x5d);
  s1st_dsp_job_chain(0x22,0x6061430,0);
  (*(volatile u32 *)0x06061460) = s1st_tex_addr(0x60);
  s1st_dsp_job_chain(0x22,0x606146c,0);
  (*(volatile u32 *)0x0606149C) = s1st_tex_addr(0x5e);
  s1st_dsp_job_chain(0x22,0x60614a8,0);
  (*(volatile u32 *)0x060614D8) = s1st_tex_addr(0x5f);
  iVar1 = 0;
  a1 = 0x6062954;
  do {
    *(undefined4 *)(a1 + 0x14) = 0;
    s1st_dsp_job_chain(0x33,a1,0);
    iVar1 = iVar1 + 1;
    a1 = a1 + 0x18;
  } while (iVar1 < 4);
  (*(volatile u32 *)0x06062954) = s1st_tex_addr(0x5c);
  (*(volatile u32 *)0x06062958) = s1st_tex_addr(0x5f);
  (*(volatile u32 *)0x0606295C) = s1st_tex_addr(0x14);
  (*(volatile u32 *)0x06062960) = 0x100;
  (*(volatile u32 *)0x06062964) = 1;
  (*(volatile u32 *)0x0606296C) = s1st_tex_addr(0x88);
  (*(volatile u32 *)0x0606296C) = (*(volatile u32 *)0x0606296C) + 0x1800;
  (*(volatile u32 *)0x06062970) = s1st_tex_addr(0x60);
  (*(volatile u32 *)0x06062974) = s1st_tex_addr(0x11);
  (*(volatile u32 *)0x06062974) = (*(volatile u32 *)0x06062974) + 0x1800;
  (*(volatile u32 *)0x06062978) = 0xc00;
  (*(volatile u32 *)0x0606297C) = 2;
  (*(volatile u32 *)0x06062984) = s1st_tex_addr(0x5a);
  (*(volatile u32 *)0x06062988) = s1st_tex_addr(0x5d);
  (*(volatile u32 *)0x0606298C) = s1st_tex_addr(2);
  (*(volatile u32 *)0x06062990) = 0x400;
  (*(volatile u32 *)0x06062994) = 3;
  (*(volatile u32 *)0x0606299C) = s1st_tex_addr(0x5b);
  (*(volatile u32 *)0x060629A0) = s1st_tex_addr(0x5e);
  (*(volatile u32 *)0x060629A4) = s1st_tex_addr(3);
  (*(volatile u32 *)0x060629A8) = 0x400;
  (*(volatile u32 *)0x060629AC) = 2;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E830
void f_0605E830(void);

ORIG(0x0605E830) void f_0605E830(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_cutscene_start(0x60609a4);
  x022_camera_move(0x1560000,0xff9c0000,0xc30000,1);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfeaaaaab;
  *(word *)(iVar1 + 2) = 0x2000;
  x022_camera_wait();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x970;
  x022_wait(5);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(5);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,1);
  x022_wait(5);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_wait(5);
  x022_actor_turn_toward(0x3d,0);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(3,1);
  x022_actor_boing(2,1);
  x022_wait(5);
  x022_actors_face_each_other(2,3);
  x022_wait(5);
  x022_actor_turn_toward(2,0x3d);
  x022_actor_turn_toward(3,0x3d);
  x022_wait(5);
  x022_say(3,0x80);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_wait(5);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_actor_boing(0,2);
  x022_wait(5);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(3,1);
  x022_actor_boing(2,1);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(5);
  x022_say(1,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(2,3);
  x022_actors_face_each_other(1,0);
  x022_wait(5);
  x022_actor_turn_toward(2,0x3d);
  x022_actor_turn_toward(3,0x3d);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(5);
  x022_say(2,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_wait(5);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(2,1);
  x022_wait(5);
  x022_say(2,0x80);
  x022_wait(10);
  x022_actor_set_anim(3,4);
  x022_actor_wait_anim(3);
  x022_wait(5);
  x022_say(3,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0);
  x022_camera_move(0x17c0000,0xff9c0000,0x1660000,1);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  *(dword *)(iVar1 + 4) = 0xfe000000;
  x022_camera_wait();
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_camera_move(0x1560000,0xff9c0000,0xc30000,1);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  *(dword *)(iVar1 + 4) = 0xfeaaaaab;
  x022_camera_wait();
  x022_actor_boing(1,1);
  x022_wait(5);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_actor_boing(0,1);
  x022_wait(5);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(3,2);
  x022_actor_boing(2,2);
  x022_actor_boing(0,2);
  x022_actor_boing(1,2);
  x022_actors_face_each_other(2,3);
  x022_actors_face_each_other(1,0);
  x022_wait(5);
  x022_actor_turn_toward(2,0x3d);
  x022_actor_turn_toward(3,0x3d);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(1,0);
  x022_wait(5);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(5);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(2,3);
  x022_actors_face_each_other(1,0);
  x022_wait(5);
  x022_actor_set_anim(2,3);
  x022_actor_set_anim(3,3);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_wait(5);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_actor_turn_toward(2,0x3d);
  x022_actor_turn_toward(3,0x3d);
  x022_wait(5);
  x022_actor_set_anim(2,3);
  x022_actor_set_anim(3,3);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_wait(5);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x1800000,0xf00000);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0x1800000,0xf00000);
  x022_actor_set_anim(3,2);
  x022_actor_walk_to(3,0x1800000,0xf00000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1800000,0xf00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_wait_move(1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_wait_move(3);
  x022_actor_set_pos(3,0x10000000,0x10000000);
  x022_actor_wait_move(2);
  x022_actor_set_pos(2,0x10000000,0x10000000);
  x002_flag_set(0x501);
  x022_set_talk(0x6060a34);
  x002_cutscene_end();
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605EFB0) void sc_list_draw_0605EFB0(void)
{
    s1st_05544(0x060615A0, MEM32(0x06023A18) + 0xA0000);
}
