/* X1STAMP2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define f_0605ED9C ((s32 (*)())FN(0x0605ED9C))
#define f_0605FD48 ((s32 (*)())FN(0x0605FD48))
#define f_0605FDE0 ((s32 (*)())FN(0x0605FDE0))
void f_0605E06C(void);
void f_0605E1B8(void);
void f_0605E304(void);
undefined4 f_0605E480(void);
void f_0605E4F8(void);
void f_0605E5C0(void);
void f_0605E688(void);
void f_0605E798(void);
void f_0605E898(void);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) void f_0605EE2C(void);
undefined4 f_0605F030(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1700000,0x2100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_turn_to(0x14,-0x4000);
  x022_wait(10);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1800000,0x2100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_run_script(0x14,0x6061124);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1B8) void f_0605E1B8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2900000,0x2100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_turn_to(0x14,0x4000);
  x022_wait(10);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2800000,0x2100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_run_script(0x14,0x6061124);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E304) void f_0605E304(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  iVar1 = x002_flag_test(0x873);
  if (iVar1 == 0) {
    s1st_task_add(FN(0x0605E688),0x100);
    x002_flag_set(0x873);
  }
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3800000,0x1500000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_turn_to(0x14,0);
  x022_wait(10);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3800000,0x1400000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_run_script(0x14,0x6061124);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E480) undefined4 f_0605E480(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_debug_print(0x605e478,0,10);
  iVar1 = x022_actor_get(0x14);
  s1st_debug_print_hex(*(int *)(iVar1 + 0x18),0,0xb);
  iVar1 = x002_flag_test(0x873);
  if (iVar1 == 1) {
    f_0605E898();
    s1st_task_add(FN(0x0605E798),0x100);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E4F8) void f_0605E4F8(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int a0;
  undefined2 *puVar3;
  short *psVar4;
  short sVar5;
  int a1;
  int iVar6;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x204;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x208;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x209;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x20a;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x20b;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x20c;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x20d;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0xffff;
  iVar6 = 0;
  a1 = 0x40;
  sVar5 = 0;
  do {
    sVar1 = *psVar4;
    psVar4 = psVar4 + 1;
    iVar2 = f_0605FD48((int)sVar1);
    a0 = s1st_cos((s16)((int)(short)((*(volatile s16 *)0x0606134C) + sVar5)));
    puVar3 = (undefined2 *)(iVar2 + 10);
    iVar2 = s1st___sdivsi3(a0,a1);
    *puVar3 = (short)iVar2;
    a1 = a1 + 0x18;
    iVar6 = iVar6 + 1;
    sVar5 = sVar5 + 0xc00;
  } while (iVar6 < 7);
  (*(volatile s16 *)0x0606134C) = (*(volatile s16 *)0x0606134C) + 0x2d8;
  return;
}

ORIG(0x0605E5C0) void f_0605E5C0(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int a0;
  undefined2 *puVar3;
  short *psVar4;
  short sVar5;
  int a1;
  int iVar6;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x205;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x20e;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x20f;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x210;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x211;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x212;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x213;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0xffff;
  iVar6 = 0;
  a1 = 0x40;
  sVar5 = 0;
  do {
    sVar1 = *psVar4;
    psVar4 = psVar4 + 1;
    iVar2 = f_0605FD48((int)sVar1);
    a0 = s1st_cos((s16)((int)(short)((*(volatile s16 *)0x0606134E) + sVar5)));
    puVar3 = (undefined2 *)(iVar2 + 10);
    iVar2 = s1st___sdivsi3(a0,a1);
    *puVar3 = (short)iVar2;
    a1 = a1 + 0x18;
    iVar6 = iVar6 + 1;
    sVar5 = sVar5 + 0xc00;
  } while (iVar6 < 7);
  (*(volatile s16 *)0x0606134E) = (*(volatile s16 *)0x0606134E) + 0x2d8;
  return;
}

ORIG(0x0605E688) void f_0605E688(void)
{
  u32 pipe_frame[11];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x22b;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x22c;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x22d;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x22e;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x22f;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x230;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x231;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0x232;
  ((short *)((u8 *)pipe_frame + 0x0))[8] = 0x233;
  ((short *)((u8 *)pipe_frame + 0x0))[9] = 0x234;
  ((short *)((u8 *)pipe_frame + 0x0))[10] = 0x235;
  ((short *)((u8 *)pipe_frame + 0x0))[0xb] = 0x236;
  ((short *)((u8 *)pipe_frame + 0x0))[0xc] = 0xffff;
  if ((*(volatile s16 *)0x0606144C) == 0) {
    f_0605FDE0(0x400e,0x6061378);
  }
  iVar1 = (int)(short)(*(volatile s16 *)0x0606144C);
  if ((((*(volatile s16 *)0x0606144C) & 3) == 0) && (iVar1 < 0x30)) {
    if (iVar1 < 0) {
      iVar1 = iVar1 + 3;
    }
    f_0605FDE0((int)((short *)((u8 *)pipe_frame + 0x0))[(short)(iVar1 >> 2)],0x60613d0);
  }
  (*(volatile s16 *)0x0606144C) = (*(volatile s16 *)0x0606144C) + 1;
  if ((short)0x8a < (short)(*(volatile s16 *)0x0606144C)) {
    s1st_task_remove(FN(0x0605E688));
    s1st_task_add(FN(0x0605E798),0x100);
  }
  return;
}

ORIG(0x0605E798) void f_0605E798(void)
{
  u32 pipe_frame[17];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int iVar3;
  undefined2 *puVar4;
  short *psVar5;
  short sVar6;
  int a1;
  int iVar7;
  
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x22b;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x22c;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x22d;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x22e;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x22f;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x230;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x231;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0x232;
  ((short *)((u8 *)pipe_frame + 0x0))[8] = 0x233;
  ((short *)((u8 *)pipe_frame + 0x0))[9] = 0x234;
  ((short *)((u8 *)pipe_frame + 0x0))[10] = 0x235;
  ((short *)((u8 *)pipe_frame + 0x0))[0xb] = 0x236;
  ((short *)((u8 *)pipe_frame + 0x0))[0xc] = 0xffff;
  iVar7 = 0;
  a1 = 0x60;
  sVar6 = 0;
  do {
    sVar1 = *psVar5;
    psVar5 = psVar5 + 1;
    iVar2 = f_0605FD48((int)sVar1);
    iVar3 = s1st_cos((s16)((int)(short)((*(volatile s16 *)0x0606144E) + sVar6)));
    puVar4 = (undefined2 *)(iVar2 + 10);
    iVar3 = s1st___sdivsi3(iVar3,a1);
    *puVar4 = (short)iVar3;
    *(dword *)(iVar2 + 0x20) = 0x10000;
    a1 = a1 + 0x40;
    iVar7 = iVar7 + 1;
    sVar6 = sVar6 + 0xc00;
  } while (iVar7 < 0xc);
  (*(volatile s16 *)0x0606144E) = (*(volatile s16 *)0x0606144E) + 0x16c;
  return;
}

ORIG(0x0605E898) void f_0605E898(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x22b;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x22c;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x22d;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x22e;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x22f;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x230;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x231;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0x232;
  ((short *)((u8 *)pipe_frame + 0x0))[8] = 0x233;
  ((short *)((u8 *)pipe_frame + 0x0))[9] = 0x234;
  ((short *)((u8 *)pipe_frame + 0x0))[10] = 0x235;
  ((short *)((u8 *)pipe_frame + 0x0))[0xb] = 0x236;
  ((short *)((u8 *)pipe_frame + 0x0))[0xc] = 0xffff;
  iVar2 = f_0605FD48(0x400e);
  *(dword *)(iVar2 + 0x1c) = 0x10000;
  *(dword *)(iVar2 + 0x20) = 0xc000;
  *(dword *)(iVar2 + 0x24) = 0x10000;
  iVar2 = 0;
  do {
    sVar1 = *psVar4;
    psVar4 = psVar4 + 1;
    iVar3 = f_0605FD48((int)sVar1);
    *(dword *)(iVar3 + 0x20) = 0x10000;
    *(undefined2 *)(iVar3 + 6) = 0;
    *(undefined2 *)(iVar3 + 8) = 0;
    *(undefined2 *)(iVar3 + 10) = 0;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xc);
  return;
}

ORIG(0x0605EE2C) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) void f_0605EE2C(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x606260c;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 8:
  case 9:
  case 0xb:
  case 0xc:
  case 0xd:
    (*(volatile u8 *)0x06062614) = 1;
    (*(volatile u8 *)0x06062615) = 1;
    (*(volatile u8 *)0x06062616) = 1;
    (*(volatile u8 *)0x06062617) = 1;
    (*(volatile u8 *)0x06062618) = 1;
    (*(volatile u8 *)0x06062619) = 1;
    (*(volatile u8 *)0x0606261A) = 1;
    (*(volatile u8 *)0x0606261B) = 1;
    break;
  case 7:
  case 10:
    (*(volatile u8 *)0x0606260C) = 1;
    (*(volatile u8 *)0x0606260D) = 1;
    (*(volatile u8 *)0x0606260E) = 1;
    (*(volatile u8 *)0x0606260F) = 1;
    (*(volatile u8 *)0x06062610) = 1;
    (*(volatile u8 *)0x06062611) = 1;
    (*(volatile u8 *)0x06062612) = 1;
    (*(volatile u8 *)0x06062613) = 1;
    break;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x606260c;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
  }
  (*(volatile s16 *)0x06062608) = 4;
  (*(volatile s16 *)0x06062604) = 4;
  (*(volatile s16 *)0x0606260A) = -1;
  (*(volatile s16 *)0x06062606) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x606260c);
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06062604)) {
          (*(volatile s16 *)0x06062604) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06062606) < iVar7) {
          (*(volatile s16 *)0x06062606) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x06062608)) {
          (*(volatile s16 *)0x06062608) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x0606260A) < iVar5) {
          (*(volatile s16 *)0x0606260A) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x06062604) == 4) {
    (*(volatile s16 *)0x06062608) = 0;
    (*(volatile s16 *)0x06062604) = 0;
    (*(volatile s16 *)0x0606260A) = 0x800;
    (*(volatile s16 *)0x06062606) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06062604) = (*(volatile s16 *)0x06062604) * 0x200;
    (*(volatile s16 *)0x06062606) = ((*(volatile s16 *)0x06062606) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x0606260A);
    (*(volatile s16 *)0x0606260A) = (4 - (*(volatile s16 *)0x06062608)) * 0x200;
    (*(volatile s16 *)0x06062608) = sVar1 * 0x200;
    s1st_0CE84(0x606260c);
  }
  return;
}

ORIG(0x0605F030) undefined4 f_0605F030(void)
{
  f_0605ED9C();
  s1st_task_add(FN(0x0605FAC0),0x100);
  s1st_task_add(FN(0x0606061C),0x100);
  s1st_task_add(FN(0x0605E4F8),0x100);
  s1st_task_add(FN(0x0605E5C0),0x100);
  s1st_task_add(FN(0x0605EA98),0x100);
  f_0605EE2C();
  s1st_task_add(FN(0x0605EFD8),0x100);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_shl ((s32 (*)())0x06020C6C)
#define s1st_shr ((s32 (*)())0x06020D3C)
#define x008_unit_obj ((s32 (*)())0x0605450C)
undefined4 f_0605EA98(void);

ORIG(0x0605EA98) undefined4 f_0605EA98(void)
{
  /* funcdiff: --steps 4000000 */  /* twelve objects each moved (X005's obj_move_to) and placed: the captured call's original ran past the grid's 500,000 steps (10 Nov 2026) */
  u32 pipe_frame[25];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 pipe_r0;
  undefined4 uVar8;
  int iVar9;
  int a2;
  int a1;
  
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x4002;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x4003;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x4004;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x4005;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x4006;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x4007;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x4008;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0x4009;
  ((short *)((u8 *)pipe_frame + 0x0))[8] = 0x400a;
  ((short *)((u8 *)pipe_frame + 0x0))[9] = 0x400b;
  ((short *)((u8 *)pipe_frame + 0x0))[10] = 0x400c;
  ((short *)((u8 *)pipe_frame + 0x0))[0xb] = 0x400d;
  ((short *)((u8 *)pipe_frame + 0x0))[0xc] = 0xffff;
  iVar2 = x008_unit_obj(0x14);
  if (iVar2 == 0) {
    uVar8 = 0;
  }
  else {
    a1 = 0;
    s1st_15620();
    s1st_1568A(0);
    s1st_slTranslate(*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x10),*(int *)(iVar2 + 0x14));
    s1st_0A274((int)((undefined1 *)((u8 *)pipe_frame + 0x28)));
    (*(int * *)((u8 *)pipe_frame + 0x58)) = ((int *)((u8 *)pipe_frame + 0x1C));
    (*(undefined4 *)((u8 *)pipe_frame + 0x5C)) = 0;
    (*(short * *)((u8 *)pipe_frame + 0x60)) = ((short *)((u8 *)pipe_frame + 0x0));
    do {
      iVar2 = f_0605FD48((int)*(*(short * *)((u8 *)pipe_frame + 0x60)));
      uVar3 = s1st_rand16();
      *(uint *)(iVar2 + 0x4c) =
           (int)uVar3 / 0x14 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0);
      *(short *)(iVar2 + 6) = *(short *)(iVar2 + 6) + (((ushort)a1 & 1) + 1) * 0x2d8;
      *(short *)(iVar2 + 10) = *(short *)(iVar2 + 10) + (((ushort)a1 & 4) + 1) * 0xb6;
      if (((int)0x2000000 < *(int *)(iVar2 + 0x10)) && (*(short *)(iVar2 + 0x66) == 0)) {
        *(dword *)(iVar2 + 0x10) = 0xfe800000;
        *(dword *)(iVar2 + 0x40) = 0xfe800000;
        *(undefined4 *)(iVar2 + 0x2c) = 0;
        s1st_CC60((int)((undefined1 *)((u8 *)pipe_frame + 0x28)));
        sVar1 = (short)(*(undefined4 *)((u8 *)pipe_frame + 0x5C));
        if (5 < a1) {
          sVar1 = (short)(*(undefined4 *)((u8 *)pipe_frame + 0x5C)) + 0x1555;
        }
        s1st_09ADC((int)sVar1);
        uVar3 = s1st_shr((u16)((int)(*(volatile u16 *)0x06062B2C)),a1);
        if ((uVar3 & 1) == 0) {
          iVar4 = s1st_rand16();
          iVar5 = s1st_rand16();
          s1st_slCalcPoint((iVar4 + iVar5) * 0x180 + 0x800000,0xfff00000,0,(int)(*(int * *)((u8 *)pipe_frame + 0x58)));
          *(dword *)(iVar2 + 0xc) = ((int *)((u8 *)pipe_frame + 0x1C))[0] + 0xfe000000;
          iVar4 = (*(int *)((u8 *)pipe_frame + 0x24)) + 0x2000000;
        }
        else {
          iVar4 = s1st_rand16();
          iVar5 = s1st_rand16();
          s1st_slCalcPoint((iVar4 + iVar5) * 0x40 + 0x800000,0xfff00000,0,(int)(*(int * *)((u8 *)pipe_frame + 0x58)));
          iVar4 = s1st_shl(1,a1);
          (*(volatile u16 *)0x06062B2C) = (*(volatile u16 *)0x06062B2C) & ~(ushort)iVar4;
          *(dword *)(iVar2 + 0x10) = 0xff000000;
          *(dword *)(iVar2 + 0x40) = 0xff000000;
          *(int *)(iVar2 + 0xc) = ((int *)((u8 *)pipe_frame + 0x1C))[0];
          iVar4 = (*(int *)((u8 *)pipe_frame + 0x24));
        }
        *(int *)(iVar2 + 0x14) = iVar4;
        iVar4 = s1st_rand16();
        iVar5 = s1st_rand16();
        uVar3 = (iVar4 + iVar5) * 3;
        iVar4 = ((int)(uVar3 + ((uVar3 & 0x80000000) != 0)) >> 1) + 0x18000;
        *(int *)(iVar2 + 0x34) = iVar4;
        *(int *)(iVar2 + 0x38) = iVar4;
        iVar4 = s1st_rand16();
        iVar5 = s1st_rand16();
        iVar9 = *(int *)(iVar2 + 0x14) - ((iVar4 + iVar5) * 0x100 + 0x4000000U);
        a2 = *(int *)(iVar2 + 0x10);
        iVar6 = s1st_rand16();
        iVar7 = s1st_rand16();
        x005_obj_move_to(iVar2,*(int *)(iVar2 + 0xc) + (iVar6 + iVar7) * 0x100 + 0x4000000U,a2,
                         iVar9);
      }
      a1 = a1 + 1;
      (*(undefined4 *)((u8 *)pipe_frame + 0x5C)) = (*(undefined4 *)((u8 *)pipe_frame + 0x5C)) + 0x2aaa;
      (*(short * *)((u8 *)pipe_frame + 0x60)) = (*(short * *)((u8 *)pipe_frame + 0x60)) + 1;
    } while (a1 < 0xc);
    pipe_r0 = ((s32 (*)())s1st_15650)();
    uVar8 = pipe_r0;
  }
  return uVar8;
}

