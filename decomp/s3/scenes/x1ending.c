/* X1ENDING.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#define f_0605EBE4 sc_ending_0605EBE4   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605ECCC sc_ending_0605ECCC   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605ED00 sc_ending_0605ED00   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605ED74 sc_ending_0605ED74   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605EE34 sc_ending_0605EE34   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605EF18 sc_ending_0605EF18   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_9CF8 ((s32 (*)())FN1ST(0x06009CF8))
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_CF84 ((s32 (*)())FN1ST(0x0600CF84))
#define s1st_D108 ((s32 (*)())FN1ST(0x0600D108))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_vdp_queue ((s32 (*)())FN1ST(0x0601700C))
#define FUN_06020df6 ((s32 (*)())0x06020DF6)
#define f_0605EE34 ((s32 (*)())FN(0x0605EE34))
void f_0605EBE4(void);
void f_0605ECCC(uint param_1);
int f_0605ED00(int param_1);
int f_0605ED74(int param_1,int param_2,int param_3);
void f_0605EF18(int param_1,char param_2);
void f_0605F09C(void);
undefined4 f_0605F140(undefined2 param_1,short param_2);
void f_0605F188(void);
undefined4 f_0605F280(void);






ORIG(0x0605F09C) void f_0605F09C(void)
{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  int *piVar4;
  
  piVar4 = (int *)0x60618dc;
  iVar1 = (*(volatile u32 *)0x060618DC) + -1;
  if ((*(volatile u32 *)0x060618DC) == 0) {
    (*(volatile u32 *)0x060618CC) = (*(volatile u32 *)0x060618CC) + 0x4000;
    s1st_A234((*(volatile u32 *)0x060618C8),(*(volatile u32 *)0x060618CC));
    if (((*(volatile u32 *)0x060618CC) & 0xffff) != 0) {
      return;
    }
    uVar2 = (*(volatile u32 *)0x060618CC);
    if ((int)(*(volatile s32 *)0x060618CC) < 0) {
      uVar2 = (*(volatile u32 *)0x060618CC) + 0xffff;
    }
    puVar3 = (undefined4 *)(((int)(short)(uVar2 >> 0x10) - 0x7cU & 0xff) * 0x200 + 0x25e60000);
    iVar1 = 0;
    do {
      *puVar3 = 0;
      iVar1 = iVar1 + 1;
      puVar3 = (undefined4 *)((uint)(puVar3 + 1) & 0x1ffff | 0x25e60000);
    } while (iVar1 < 0x80);
    if ((*(volatile u32 *)0x060618D8) + 1 != 9) {
      (*(volatile u32 *)0x060618D8) = (*(volatile u32 *)0x060618D8) + 1;
      return;
    }
    (*(volatile u32 *)0x060618D8) = 0;
    piVar4 = (int *)0x60618d4;
    iVar1 = (*(volatile u32 *)0x060618D4) + 1;
  }
  *piVar4 = iVar1;
  return;
}

ORIG(0x0605F140) undefined4 f_0605F140(undefined2 param_1,short param_2)
{
  undefined4 pipe_r0;
  
  (*(volatile u16 *)0x06061906) = param_2 + 1;
  (*(volatile u16 *)0x060618F6) = param_1;
  (*(volatile u16 *)0x060618FE) = param_2;
  (*(volatile u16 *)0x06061902) = param_2;
  (*(volatile u16 *)0x0606190A) = (*(volatile u16 *)0x06061906);
  pipe_r0 = ((s32 (*)())s1st_05544)(0x60618f0,(*(volatile u32 *)0x06023A18) + 0xa0000);
  return pipe_r0;
}

ORIG(0x0605F188) void f_0605F188(void)
{
  if ((*(volatile u32 *)0x060618D4) != 0) {
    (*(volatile u32 *)0x060618D4) = (*(volatile u32 *)0x060618D4) + -1;
    f_0605EF18((*(volatile u32 *)0x060618E0),(*(volatile u32 *)0x060618E0) * 9);
    (*(volatile u32 *)0x060618E0) = (*(volatile u32 *)0x060618E0) + 1;
  }
  f_0605F140(0x1c08,0x18);
  f_0605F140(0x408,0x16);
  f_0605F140(0x1808,0x14);
  f_0605F140(0x1408,0x12);
  f_0605F140(0x1008,0x10);
  f_0605F140(0xc08,0xe);
  f_0605F140(0x808,0xc);
  f_0605F140(0x808,10);
  f_0605F140(0x1c08,0x60);
  f_0605F140(0x408,0x62);
  f_0605F140(0x1808,100);
  f_0605F140(0x1408,0x66);
  f_0605F140(0x1008,0x68);
  f_0605F140(0xc08,0x6a);
  f_0605F140(0x808,0x6c);
  f_0605F140(0x808,0x6e);
  f_0605F140(0x808,0x70);
  f_0605F140(0x808,0x72);
  f_0605F140(0x808,0x74);
  f_0605F140(0x808,0x76);
  f_0605F140(0x808,0x78);
  f_0605F140(0x808,0x7a);
  f_0605F140(0x808,0x7c);
  return;
}

ORIG(0x0605F280) undefined4 f_0605F280(void)
{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  dword dVar4;
  int iVar5;
  uint *puVar6;
  
  puVar6 = (uint *)0x6024340;
  x002_cutscene_begin();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  iVar5 = 0;
  do {
    uVar3 = *puVar6 & 0xffff0000;
    if (((int)0x6043cff < (int)uVar3) && ((int)uVar3 < (int)0x6048d00)) {
      s1st_task_remove(*puVar6);
    }
    iVar5 = iVar5 + 1;
    puVar6 = puVar6 + 2;
  } while (0x13 >= iVar5);
  s1st_DEC0((uint)(0x13 < iVar5));
  s1st_DEC0(0x10);
  s1st_09D0C(1,1);
  s1st_09D0C(5,0);
  s1st_CD5C(0);
  s1st_D108(1,0);
  s1st_A234(0,0);
  s1st_set_sys_byte(1,2);
  s1st_CF84(0x10,2,0x25e60000);
  s1st_9CF8(1,2);
  s1st_set_sys_byte(-5,4);
  s1st_set_sys_byte(-6,8);
  s1st_set_sys_byte(-3,0xc);
  s1st_set_sys_byte(-4,0x10);
  s1st_set_sys_byte(-1,0x14);
  s1st_set_sys_byte(-2,0x1c);
  iVar5 = 0;
  f_0605EBE4();
  do {
    f_0605ECCC(iVar5);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x100);
  s1st_fade_in(0x73,0x1e);
  s1st_wait_frames(0x5a);
  puVar2 = (undefined4 *)0x6048d00;
  iVar5 = 0;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x2e00);
  s1st_file_load_wait(0x1e6,0x6048d00);
  s1st_wait_frames(0x1e);
  (*(volatile u32 *)0x0606307C) = 0;
  s1st_task_add(FN(0x0605F09C),0);
  s1st_task_add(FN(0x0605F188),0x100);
  s1st_wait_frames(0x96);
  iVar5 = s1st_vdp1_slot_find_free();
  (*(code *)0x6048d00)(199,0,iVar5,0,0,0);
  (*(code *)0x6048d00)(199,FILM_END_OFS1,iVar5,0,0,0);
  (*(code *)0x6048d00)(199,FILM_END_OFS2,iVar5,0,0,0);
  (*(code *)0x6048d00)(199,FILM_END_OFS3,iVar5,0,0,0);
  (*(code *)0x6048d00)(199,FILM_END_OFS4,iVar5,0,0,0);
  (*(code *)0x6048d00)(199,FILM_END_OFS5,iVar5,0,0,0);
  iVar1 = x002_flag_test(0xcf1);
  if (iVar1 == 0) {
    dVar4 = FILM_END_OFS6;
  }
  else {
    dVar4 = FILM_END_OFS7;
  }
  (*(code *)0x6048d00)(199,dVar4,iVar5,0,0,0);
  while ((*(volatile u32 *)0x0606307C) == 0) {
    s1st_wait_frames(1);
  }
  s1st_wait_frames(0x3c);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(10);
  s1st_sound_cmd(0);
  s1st_fade_in(0x73,1);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  s1st_09D0C(1,0);
  s1st_file_load(0x1cf,0x6080000);
  s1st_file_load(0x1d3,0x6088000);
  s1st_file_load_wait(0x1e1,0x60c0100);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605EE34
dword f_0605EE34(int param_1);


