/* X1HNKO00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())0x060152A0)
#define s1st_dsp_job_new ((s32 (*)())0x06015174)
#define s1st_tex_addr ((s32 (*)())0x06013BEC)
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define f_0605EFBC ((s32 (*)())0x0605EFBC)
#define f_0605F034 ((s32 (*)())0x0605F034)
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

ORIG(0x06060C48) int f_06060C48(void)
{
  uint uVar1;
  uint uVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar5 = 0;
  do {
    uVar1 = iVar5 - 0x48;
    uVar3 = 0;
    if (-1 < (int)uVar1) {
      if (((int)uVar1 < 0x32) && ((uVar1 & 4) == 0)) {
        uVar1 = iVar5 - 0x50;
      }
      uVar6 = ((int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1) - 8;
      if (0x1f < (int)uVar6) {
        uVar6 = 0x1f;
      }
      if ((int)uVar6 < 0) {
        uVar6 = 0;
      }
      uVar2 = uVar1;
      if ((int)uVar1 < 0) {
        uVar2 = uVar1 + 3;
      }
      iVar4 = ((int)uVar2 >> 2) + -8;
      if (0x1f < iVar4) {
        iVar4 = 0x1f;
      }
      if (iVar4 < 0) {
        iVar4 = 0;
      }
      uVar2 = uVar1;
      if ((int)uVar1 < 0) {
        uVar2 = uVar1 + 3;
      }
      uVar1 = (((int)uVar2 >> 2) + (uVar1 & 1)) - 8;
      if (0x1f < (int)uVar1) {
        uVar1 = 0x1f;
      }
      if ((int)uVar1 < 0) {
        uVar1 = 0;
      }
      uVar3 = (ushort)((uVar6 & 0x1f) << 10) | (ushort)((uVar1 & 0x1f) << 5) | (ushort)iVar4 & 0x1f
              | 0x8000;
    }
    *(ushort *)(iVar5 * 2 + 0x6062004) = uVar3;
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x80);
  return iVar5;
}

ORIG(0x06060D00) void f_06060D00(undefined4 param_1,uint param_2)
{
  undefined2 *puVar1;
  word *pwVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  if (param_2 == 0) {
    iVar4 = 0;
    iVar3 = 0;
    do {
      iVar5 = 0;
      pwVar2 = (word *)(iVar4 * 4 + 0x6062204);
      puVar1 = (undefined2 *)(iVar4 * 4 + 0x6062104);
      do {
        *puVar1 = 0;
        puVar1[1] = 0;
        *pwVar2 = 0xff;
        pwVar2[1] = 0x400;
        iVar5 = iVar5 + 1;
        pwVar2 = pwVar2 + 2;
        puVar1 = puVar1 + 2;
        iVar4 = iVar4 + 1;
      } while (iVar5 < 8);
      iVar3 = iVar3 + 1;
    } while (iVar3 < 8);
  }
  else {
    iVar3 = s1st_rand16();
    *(ushort *)(((param_2 & 7) + 0x38) * 4 + 0x6062106) = (ushort)iVar3 & 0xff;
  }
  return;
}

ORIG(0x06060D94) void f_06060D94(void)
{
  int iVar1;
  int iVar2;
  
  s1st_dsp_job_new(0x11,0x6061f18,0x6060d00,3);
  (*(volatile u32 *)0x06061F70) = s1st_tex_addr(0xf0);
  s1st_dsp_job_chain(0x22,0x6061f40,0);
  (*(volatile u32 *)0x06062308) = (*(volatile u32 *)0x06061F70);
  (*(volatile u32 *)0x06062304) = s1st_tex_addr(0xef);
  (*(volatile u32 *)0x0606230C) = s1st_tex_addr(4);
  (*(volatile u32 *)0x06062310) = 0x100;
  (*(volatile u32 *)0x06062314) = 3;
  (*(volatile u32 *)0x06062318) = 0;
  (*(volatile u32 *)0x06062320) = (*(volatile u32 *)0x06061F70);
  (*(volatile u32 *)0x0606231C) = s1st_tex_addr(0xfd);
  (*(volatile u32 *)0x06062324) = s1st_tex_addr(0xe);
  (*(volatile u32 *)0x06062324) = (*(volatile u32 *)0x06062324) + 0x600;
  (*(volatile u32 *)0x06062328) = 0x100;
  (*(volatile u32 *)0x0606232C) = 3;
  (*(volatile u32 *)0x06062330) = 0;
  (*(volatile u32 *)0x06062338) = (*(volatile u32 *)0x06061F70);
  (*(volatile u32 *)0x06062334) = s1st_tex_addr(0xfe);
  (*(volatile u32 *)0x0606233C) = s1st_tex_addr(0x82);
  (*(volatile u32 *)0x06062340) = 0x100;
  (*(volatile u32 *)0x06062344) = 3;
  (*(volatile u32 *)0x06062348) = 0;
  iVar2 = 0;
  iVar1 = 0;
  do {
    s1st_dsp_job_chain(0x33,iVar1 + 0x6062304,0);
    iVar2 = iVar2 + 1;
    iVar1 = iVar1 + 0x18;
  } while (iVar2 < 3);
  f_06060C48();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605EB90 ((s32 (*)())0x0605EB90)
#define f_0605EC10 ((s32 (*)())0x0605EC10)
#define f_0605F158 ((s32 (*)())0x0605F158)
#define f_0605F254 ((s32 (*)())0x0605F254)
#define f_0605F7F4 ((s32 (*)())0x0605F7F4)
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
  s1st_task_add(0x605ec9c,0x100);
  s1st_task_add(0x605f840,0x100);
  s1st_task_add(0x605f224,10);
  f_06060D94();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F1C4 ((s32 (*)())0x0605F1C4)
void f_0605E160(void);

ORIG(0x0605E160) void f_0605E160(void)
{
  f_0605F1C4(0x8000);
}

