/* X1SHIEF2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define f_0605EE98 ((s32 (*)())FN(0x0605EE98))
#define f_0605EF10 ((s32 (*)())FN(0x0605EF10))
undefined4 f_0605E07C(void);
void f_0605F178(void);
void f_0605F404(void);

ORIG(0x0605E07C) undefined4 f_0605E07C(void)
{
  int iVar1;
  
  f_0605EE98(0x28,0x605f4b8);
  f_0605EE98(0x5a,0x605f4b8);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    x002_prefetch_exit(1);
    x002_cutscene_begin();
    x022_actor_set_pos(0,0x1d00000,0x2700000);
    x022_actor_turn_to(0,0);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
    x022_camera_follow(0,0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_wait(0x1e);
    x022_actor_turn_to(0,0x4000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x022_wait(0x3c);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x022_wait(0x14);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1f00000,0x2700000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_hop(0,3);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2380000,0x2700000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_hop(0,3);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x29b0000,0x2700000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x39e0000,0x2700000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    f_0605EE98(0x5a,0x605f864);
    f_0605EF10(0x5a);
    f_0605EE98(0x5a,0x605f8b8);
    iVar1 = (*(volatile u32 *)0x0603CA80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x38e;
    *(word *)(iVar1 + 2) = 0x1000;
    f_0605EE98(0x5b,0x605f4e0);
    f_0605EF10(0x5b);
    f_0605EE98(0x5b,0x605f4b8);
    x022_wait(0x14);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3f90000,0x2700000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  return 0;
}

ORIG(0x0605F178) void f_0605F178(void)
{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uColor;
  uint uVar4;
  undefined2 *puVar5;
  int iVar6;
  undefined2 *puVar7;
  
  iVar6 = 0;
  puVar7 = (undefined2 *)0x60602b0;
  do {
    uVar4 = 0;
    puVar5 = puVar7;
    do {
      if (iVar6 == 0) {
        uVar1 = uVar4;
        if ((int)uVar4 < 0) {
          uVar1 = uVar4 + 3;
        }
        uVar1 = ((int)uVar1 >> 2) + 9;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar2 = uVar4;
        if ((int)uVar4 < 0) {
          uVar2 = uVar4 + 3;
        }
        uVar2 = ((int)uVar2 >> 2) + 5;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        uVar3 = uVar4;
        if ((int)uVar4 < 0) {
          uVar3 = uVar4 + 3;
        }
        uVar3 = ((int)uVar3 >> 2) + (uVar4 & 1) + 8;
        if (0x1f < (int)uVar3) {
          uVar3 = 0x1f;
        }
        uColor = (uVar1 & 0x1f) << 10 | (uVar3 & 0x1f) << 5 | uVar2 & 0x1f | 0x8000;
      }
      *puVar5 = (short)uColor;
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 1;
    } while ((int)uVar4 < 0x80);
    iVar6 = iVar6 + 1;
    puVar7 = puVar7 + 0x80;
  } while (iVar6 < 1);
  return;
}

ORIG(0x0605F404) void f_0605F404(void)
{
  int iVar1;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u16 *)0x06060BC8) = (short)iVar1;
  s1st_vdp1_slot_alloc((u16)((int)iVar1),0x20,0x20,1,0,0x10);
  s1st_dsp_job_new(0x11,0x60601d8,FN(0x0605F2B0),1);
  (*(volatile u32 *)0x06060230) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06060BC8)));
  s1st_dsp_job_chain(0x22,0x6060200,0);
  (*(volatile u32 *)0x06060BB0) = s1st_tex_addr(0x19);
  (*(volatile u32 *)0x06060BB4) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06060BC8)));
  (*(volatile u32 *)0x06060BB8) = s1st_tex_addr(0x13);
  (*(volatile u32 *)0x06060BBC) = 0x400;
  (*(volatile u32 *)0x06060BC0) = 2;
  (*(volatile u32 *)0x06060BC4) = 1;
  s1st_dsp_job_chain(0x33,0x6060bb0,0);
  f_0605F178();
  return;
}

