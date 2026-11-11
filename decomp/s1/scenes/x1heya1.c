/* X1HEYA1.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x008_object_clear92 ((s32 (*)())0x06054548)
#define f_0605F8C4 ((s32 (*)())FN(0x0605F8C4))
int f_0605E0B8(void);
int f_0605E124(void);
undefined4 f_0605E150(void);
void f_0605E1D4(void);
int f_0605E344(void);
int f_0605E3A4(void);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E478(void);
void f_0605F7FC(uint param_1,short param_2,short param_3);
int f_0605FAE8(int param_1);

ORIG(0x0605E0B8) int f_0605E0B8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0);
  (*(volatile u32 *)0x06023B04) = 0x969;
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E124) int f_0605E124(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F8C4(5,0x14,0x7a6);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E150) undefined4 f_0605E150(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x4d);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x4d);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_set_pos(0x4d,0x7080000,0x1440000);
  iVar1 = x022_actor_get(0x4d);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x4d);
  *(dword *)(iVar1 + 0x10) = 0xffc00000;
  x022_actor_run_script(0x4d,0x6060250);
  x022_actor_set_anim(0x3f,2);
  f_0605E1D4();
  return 0;
}

ORIG(0x0605E1D4) void f_0605E1D4(void)
{
  int iVar1;
  int pipe_r0;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    iVar1 = 0;
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
      x008_object_clear92(0xf);
    }
    if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 3U)) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7) {
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 8) {
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 9) {
      x022_actor_set_pos(0x49,0x10000000,0x10000000);
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 10) {
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
      x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xb) {
      x022_actor_set_pos(0x4d,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xc) {
      x022_actor_set_pos(0x4e,0x10000000,0x10000000);
    }
    iVar1 = (int)*(short *)((*(volatile u32 *)0x0602A054) + 0x12);
    if (iVar1 != 0xd) {
      pipe_r0 = ((s32 (*)())x022_actor_set_pos)(0x4f,0x10000000,0x10000000);
      iVar1 = pipe_r0;
    }
  }
  return;
}

ORIG(0x0605E344) int f_0605E344(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x4e,0);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_set_class(0x4e,3, 0x982, 0x979);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3A4) int f_0605E3A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x4f,0);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x4f,0x67, 0x9af, 0x979);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E478) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E478(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x60609dc;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    puVar2 = (undefined1 *)0x60609dd;
    break;
  case 2:
    puVar2 = (undefined1 *)0x60609e1;
    break;
  case 3:
  case 4:
    puVar2 = (undefined1 *)0x60609e4;
    break;
  case 5:
    puVar2 = (undefined1 *)0x60609e8;
    break;
  case 6:
    puVar2 = (undefined1 *)0x60609dc;
    break;
  case 7:
    puVar2 = (undefined1 *)0x60609de;
    break;
  case 8:
    puVar2 = (undefined1 *)0x60609e2;
    break;
  case 9:
    puVar2 = (undefined1 *)0x60609e6;
    break;
  case 10:
    puVar2 = (undefined1 *)0x60609ea;
    break;
  case 0xb:
    puVar2 = (undefined1 *)0x60609eb;
    break;
  case 0xc:
    puVar2 = (undefined1 *)0x60609e5;
    break;
  case 0xd:
    puVar2 = (undefined1 *)0x60609e9;
    break;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x60609dc;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e522;
  }
  *puVar2 = 1;
LAB_0605e522:
  (*(volatile s16 *)0x060609D8) = 4;
  (*(volatile s16 *)0x060609D4) = 4;
  (*(volatile s16 *)0x060609DA) = -1;
  (*(volatile s16 *)0x060609D6) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x60609dc);
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x060609D4)) {
          (*(volatile s16 *)0x060609D4) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x060609D6) < iVar7) {
          (*(volatile s16 *)0x060609D6) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x060609D8)) {
          (*(volatile s16 *)0x060609D8) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x060609DA) < iVar5) {
          (*(volatile s16 *)0x060609DA) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x060609D4) == 4) {
    (*(volatile s16 *)0x060609D8) = 0;
    (*(volatile s16 *)0x060609D4) = 0;
    (*(volatile s16 *)0x060609DA) = 0x800;
    (*(volatile s16 *)0x060609D6) = 0x800;
  }
  else {
    (*(volatile s16 *)0x060609D4) = (*(volatile s16 *)0x060609D4) * 0x200;
    (*(volatile s16 *)0x060609D6) = ((*(volatile s16 *)0x060609D6) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x060609DA);
    (*(volatile s16 *)0x060609DA) = (4 - (*(volatile s16 *)0x060609D8)) * 0x200;
    (*(volatile s16 *)0x060609D8) = sVar1 * 0x200;
    s1st_0CE84(0x60609dc);
  }
  return;
}

ORIG(0x0605F7FC) void f_0605F7FC(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0xa2e,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0xa2d,0xa0,0x90,1);
  }
  return;
}

ORIG(0x0605FAE8) int f_0605FAE8(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x60601b8) + 0xa2d;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

