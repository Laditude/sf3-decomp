/* X1HNKO00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#define f_06060C48 sc_hnko00_06060C48   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_06060D00 sc_hnko00_06060D00   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_06060D94 sc_hnko00_06060D94   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define f_0605EFBC ((s32 (*)())FN(0x0605EFBC))
#define f_0605F034 ((s32 (*)())FN(0x0605F034))
void f_0605E06C(void);
undefined4 f_0605E120(void);
int f_06060C48(void);
void f_06060D00(undefined4 param_1,uint param_2);
void f_06060D94(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  f_0605EFBC(0x26,0x6061c7c);
  f_0605F034(0x26);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x35c0000,0x3d20000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E120) undefined4 f_0605E120(void)
{
  x006_invalidate_stream();
  x006_rebuild_blocks();
  x002_cutscene_begin();
  (*(volatile u8 *)0x060B8BC4) = 0x21;
  (*(volatile u8 *)0x060B8BC3) = 0x21;
  x002_cutscene_end();
  return 0;
}




/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605EB90 ((s32 (*)())FN(0x0605EB90))
#define f_0605EC10 ((s32 (*)())FN(0x0605EC10))
#define f_0605F158 ((s32 (*)())FN(0x0605F158))
#define f_0605F254 ((s32 (*)())FN(0x0605F254))
#define f_0605F7F4 ((s32 (*)())FN(0x0605F7F4))
undefined4 f_0605E178(void);
undefined4 f_0605E22C(void);

ORIG(0x0605E178) undefined4 f_0605E178(void)
{
  undefined4 uVar1;
  
  (*(u8 *volatile *)0x06062358) = (u8 *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(u8 *volatile *)0x06062358) & 2U) == 0) || (((int)*(*(u8 *volatile *)0x06062358) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06062354) = 0x29210c;
    (*(volatile u16 *)0x06062350) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06062354) = 0x60a000c;
    (*(volatile u16 *)0x06062350) = (*(volatile u16 *)0x060A0008);
  }
  f_0605EB90();
  f_0605EC10(0x6061028);
  f_0605F254((int)(char)*(undefined2 *)(*(int *)((*(u8 *volatile *)0x06062358) + 0xc) + 0xc));
  f_0605F158(0x189,0x20000);
  x006_set_hooks(0x6061050);
  uVar1 = f_0605F7F4();
  return uVar1;
}

ORIG(0x0605E22C) undefined4 f_0605E22C(void)
{
  f_0605E178();
  s1st_task_add(FN(0x0605EC9C),0x100);
  s1st_task_add(FN(0x0605F840),0x100);
  s1st_task_add(FN(0x0605F224),10);
  f_06060D94();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F1C4 ((s32 (*)())FN(0x0605F1C4))
void f_0605E160(void);

ORIG(0x0605E160) void f_0605E160(void)
{
  f_0605F1C4(0x8000);
}

