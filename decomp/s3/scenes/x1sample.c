/* X1SAMPLE.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#define f_0605E078 sc_sample_0605E078   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605F328 sc_sample_0605F328   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605F42C sc_sample_0605F42C   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605F5B4 sc_sample_0605F5B4   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605F610 sc_sample_0605F610   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605F7AC sc_sample_0605F7AC   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605F8C8 sc_sample_0605F8C8   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605FA4C sc_sample_0605FA4C   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605FC38 sc_sample_0605FC38   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_kill ((s32 (*)())FN1ST(0x060152E8))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x002_scenario ((s32 (*)())0x0602A3E4)
int f_0605E078(void);
void f_0605E08C(void);
void f_0605F328(void);
bool f_0605F42C(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, undefined4 param_7,int param_8);
bool f_0605F5B4(int param_1);
void f_0605F610(int *param_1,int param_2);
void f_0605F7AC(void);
void f_0605F8C8(int *param_1,int param_2);
void f_0605FA4C(undefined4 param_1,uint param_2);
void f_0605FC38(void);


ORIG(0x0605E08C) void f_0605E08C(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    x002_scenario(1);
    iVar1 = (*(volatile u32 *)0x0602A054);
    *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x1f;
    *(undefined2 *)(iVar1 + 0x12) = 1;
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  }
  return;
}









