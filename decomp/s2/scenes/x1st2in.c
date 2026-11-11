/* X1ST2IN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define s1st_E06C ((s32 (*)())FN1ST(0x0600E06C))
#define f_0605E918 ((s32 (*)())FN(0x0605E918))
#define f_0605E954 ((s32 (*)())FN(0x0605E954))
#define f_0605FBB8 ((s32 (*)())FN(0x0605FBB8))
#define f_0605FC38 ((s32 (*)())FN(0x0605FC38))
#define f_0605FF4C ((s32 (*)())FN(0x0605FF4C))
#define f_0605FFE4 ((s32 (*)())FN(0x0605FFE4))
#define f_0606005C ((s32 (*)())FN(0x0606005C))
#define f_0606027C ((s32 (*)())FN(0x0606027C))
#define f_06060370 ((s32 (*)())FN(0x06060370))
#define f_060607D4 ((s32 (*)())FN(0x060607D4))
#define f_060614A8 ((s32 (*)())FN(0x060614A8))
void f_0605E06C(void);
void f_0605E0E8(void);
void f_0605E194(void);
void f_0605E210(void);
void f_0605E2B4(void);
void f_0605E330(void);
void f_0605E3AC(void);
void f_0605E480(void);
void f_0605E5B0(void);
void f_0605E6E0(void);
void f_0605E7F8(void);
void f_0605E990(void);
void f_0605EA14(void);
void f_0605EA98(void);
void f_0605EB1C(void);
void f_0605EBC4(void);
void f_0605EC6C(void);
void f_0605ECF0(void);
undefined4 f_0605ED74(void);
undefined4 f_0605ED8C(void);
undefined4 f_0605EDA4(void);
undefined4 f_0605EDBC(void);
undefined4 f_0605EDD4(void);
void f_0605EE70(void);
void f_0605EEE0(void);
void f_0605F004(void);
void f_0605F094(void);
void f_06061328(int param_1,dword param_2);
void f_060613E0(uint param_1,short param_2,short param_3);
void f_060615CC(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_060616CC(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x56,0x14);
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x995;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b7;
  }
  x022_say(0x56,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0E8) void f_0605E0E8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x49,0x14);
  iVar1 = f_0605E918();
  if (iVar1 == 1) {
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x973;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a7;
    }
  }
  else {
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x974;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a8;
    }
  }
  x022_say(0x49,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E194) void f_0605E194(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x14,0x4f);
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ae;
  }
  x022_say(0x4f,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E210) void f_0605E210(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x14,0x50);
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9af;
  }
  x022_say(0x50,0x80);
  x022_wait(5);
  x022_actor_boing(0x50,2);
  x022_wait(10);
  x022_say(0x50,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2B4) void f_0605E2B4(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x14,0x51);
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b2;
  }
  x022_say(0x51,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E330) void f_0605E330(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x14,0x52);
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x991;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b3;
  }
  x022_say(0x52,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3AC) void f_0605E3AC(void)
{
  int iVar1;
  int iVar2;
  short sVar3;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4a,0x14);
  iVar1 = f_0605E954();
  sVar3 = 0;
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x975;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a9;
    }
  }
  else {
    iVar1 = 0x424;
    do {
      iVar2 = x002_flag_test(iVar1);
      if (iVar2 == 1) {
        sVar3 = sVar3 + 1;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 0x428);
    if (sVar3 == 4) {
      (*(volatile u32 *)0x06023B04) = 0x98b;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x986;
    }
  }
  x022_say(0x4a,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E480) void f_0605E480(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = f_0605E954();
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x976;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9aa;
    }
  }
  else {
    iVar1 = x002_flag_test(0x425);
    if (iVar1 == 1) {
      (*(volatile u32 *)0x06023B04) = 0x97b;
    }
    else {
      iVar1 = x002_flag_test(0x426);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x427), iVar1 == 0)) {
        x022_actor_turn_toward(0x4b,0xd000);
        (*(volatile u32 *)0x06023B04) = 0x97c;
      }
      else {
        iVar1 = x002_flag_test(0x427);
        if ((iVar1 != 1) || (iVar1 = x002_flag_test(0x426), iVar1 != 0)) {
          iVar1 = x002_flag_test(0x423);
          if (iVar1 == 1) {
            (*(volatile u32 *)0x06023B04) = 0x982;
          }
          else {
            (*(volatile u32 *)0x06023B04) = 0x987;
          }
          goto LAB_0605e53e;
        }
        x022_actor_turn_toward(0x4b,0xd000);
        (*(volatile u32 *)0x06023B04) = 0x97f;
      }
      x022_wait(10);
    }
  }
LAB_0605e53e:
  x022_actor_turn_toward(0x4b,0x14);
  x022_say(0x4b,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5B0) void f_0605E5B0(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = f_0605E954();
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x977;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9ab;
    }
  }
  else {
    iVar1 = x002_flag_test(0x424);
    if (iVar1 == 1) {
      (*(volatile u32 *)0x06023B04) = 0x97a;
    }
    else {
      iVar1 = x002_flag_test(0x426);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x427), iVar1 == 0)) {
        x022_actor_turn_toward(0x4c,0xd000);
        (*(volatile u32 *)0x06023B04) = 0x97d;
      }
      else {
        iVar1 = x002_flag_test(0x427);
        if ((iVar1 != 1) || (iVar1 = x002_flag_test(0x426), iVar1 != 0)) {
          iVar1 = x002_flag_test(0x423);
          if (iVar1 == 1) {
            (*(volatile u32 *)0x06023B04) = 0x983;
          }
          else {
            (*(volatile u32 *)0x06023B04) = 0x988;
          }
          goto LAB_0605e66e;
        }
        x022_actor_turn_toward(0x4c,0xd000);
        (*(volatile u32 *)0x06023B04) = 0x980;
      }
      x022_wait(10);
    }
  }
LAB_0605e66e:
  x022_actor_turn_toward(0x4c,0x14);
  x022_say(0x4c,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6E0) void f_0605E6E0(void)
{
  bool bVar1;
  int iVar2;
  
  bVar1 = false;
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar2 = f_0605E954();
  if (iVar2 == 0) {
    iVar2 = x002_flag_test(0x3c3);
    if (iVar2 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x978;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9ac;
    }
  }
  else {
    iVar2 = x002_flag_test(0x427);
    if (iVar2 == 1) {
      (*(volatile u32 *)0x06023B04) = 0x981;
    }
    else {
      iVar2 = x002_flag_test(0x423);
      if (((iVar2 == 1) && (iVar2 = x002_flag_test(0x424), iVar2 == 0)) &&
         (iVar2 = x002_flag_test(0x425), iVar2 == 0)) {
        x022_actor_turn_toward(0x4d,0x14);
        (*(volatile u32 *)0x06023B04) = 0x984;
        bVar1 = true;
      }
      else {
        x022_actor_turn_toward(0x4d,0x14);
        (*(volatile u32 *)0x06023B04) = 0x989;
      }
    }
  }
  x022_actor_boing(0x4d,3);
  x022_wait(10);
  x022_say(0x4d,0x80);
  if (bVar1) {
    x022_actor_turn_to(0x4d,0x4000);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7F8) void f_0605E7F8(void)
{
  bool bVar1;
  int iVar2;
  
  bVar1 = false;
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar2 = f_0605E954();
  if (iVar2 == 0) {
    iVar2 = x002_flag_test(0x3c3);
    if (iVar2 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x979;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9ad;
    }
  }
  else {
    iVar2 = x002_flag_test(0x426);
    if (iVar2 == 1) {
      x022_actor_turn_toward(0x4e,0x14);
      (*(volatile u32 *)0x06023B04) = 0x97e;
      bVar1 = true;
    }
    else {
      iVar2 = x002_flag_test(0x423);
      if (((iVar2 == 1) && (iVar2 = x002_flag_test(0x424), iVar2 == 0)) &&
         (iVar2 = x002_flag_test(0x425), iVar2 == 0)) {
        x022_actor_turn_toward(0x4e,0x14);
        (*(volatile u32 *)0x06023B04) = 0x985;
      }
      else {
        x022_actor_turn_toward(0x4e,0x14);
        (*(volatile u32 *)0x06023B04) = 0x98a;
      }
    }
  }
  x022_actor_boing(0x4e,2);
  x022_wait(10);
  x022_say(0x4e,0x80);
  if (bVar1) {
    x022_actor_turn_to(0x4e,-0x4000);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E990) void f_0605E990(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FFE4(0x1b1,0x6062b3c);
    f_0606005C(0x1b1);
    iVar1 = f_0605FF4C(0x1b1);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x201);
  }
  return;
}

ORIG(0x0605EA14) void f_0605EA14(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FFE4(0x1b2,0x6062b3c);
    f_0606005C(0x1b2);
    iVar1 = f_0605FF4C(0x1b2);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605EA98) void f_0605EA98(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FFE4(0x1b3,0x6062b3c);
    f_0606005C(0x1b3);
    iVar1 = f_0605FF4C(0x1b3);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605EB1C) void f_0605EB1C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FFE4(0x1b5,0x6062b9c);
    f_0605FFE4(0x1b4,0x6062b3c);
    f_0606005C(0x1b4);
    iVar1 = f_0605FF4C(0x1b5);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605FF4C(0x1b4);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605EBC4) void f_0605EBC4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FFE4(0x1b5,0x6062b3c);
    f_0605FFE4(0x1b4,0x6062b9c);
    f_0606005C(0x1b4);
    iVar1 = f_0605FF4C(0x1b5);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605FF4C(0x1b4);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605EC6C) void f_0605EC6C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FFE4(0x1b6,0x6062b3c);
    f_0606005C(0x1b6);
    iVar1 = f_0605FF4C(0x1b6);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x206);
  }
  return;
}

ORIG(0x0605ECF0) void f_0605ECF0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FFE4(0x1b7,0x6062b3c);
    f_0606005C(0x1b7);
    iVar1 = f_0605FF4C(0x1b7);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x207);
  }
  return;
}

ORIG(0x0605ED74) undefined4 f_0605ED74(void)
{
  undefined4 uVar1;
  
  uVar1 = f_060616CC(0x9bc);
  return uVar1;
}

ORIG(0x0605ED8C) undefined4 f_0605ED8C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_060616CC(0x9bd);
  return uVar1;
}

ORIG(0x0605EDA4) undefined4 f_0605EDA4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_060616CC(0x9be);
  return uVar1;
}

ORIG(0x0605EDBC) undefined4 f_0605EDBC(void)
{
  undefined4 uVar1;
  
  uVar1 = f_060616CC(0x9bf);
  return uVar1;
}

ORIG(0x0605EDD4) undefined4 f_0605EDD4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_060616CC(0x9c0);
  return uVar1;
}

ORIG(0x0605EE70) void f_0605EE70(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_060614A8(2,1000,0xb9c);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EEE0) void f_0605EEE0(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x4f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x4f);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_actor_get(0x50);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x50);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_actor_get(0x51);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x51);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_actor_get(0x52);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x52);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_run_script(0x4f,0x6061764);
  x022_actor_run_script(0x50,0x6061764);
  x022_actor_run_script(0x51,0x6061764);
  x022_actor_run_script(0x52,0x6061764);
  iVar1 = x002_flag_test(0x423);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x424);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x425);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x426);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x4d,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x427);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x4e,0x10000000,0x10000000);
  }
  return;
}

ORIG(0x0605F004) void f_0605F004(void)
{
  undefined4 pipe_r0;
  
  (*(char *volatile *)0x06062F08) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x06062F08) & 2U) == 0) || (((int)*(*(char *volatile *)0x06062F08) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06062F04) = 0x29210c;
    (*(volatile u16 *)0x06062F00) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06062F04) = 0x60a000c;
    (*(volatile u16 *)0x06062F00) = (*(volatile s16 *)0x060A0008);
  }
  f_0605FBB8();
  f_0605FC38(0x6061f70);
  f_0606027C();
  f_060607D4();
  pipe_r0 = ((s32 (*)())s1st_E06C)(2);
  return;
}

ORIG(0x0605F094) void f_0605F094(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6062e68;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6062e68;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
  }
  else {
    (*(volatile u8 *)0x06062E68) = 1;
    (*(volatile u8 *)0x06062E69) = 1;
    (*(volatile u8 *)0x06062E6A) = 1;
    (*(volatile u8 *)0x06062E6B) = 1;
    (*(volatile u8 *)0x06062E6C) = 1;
    (*(volatile u8 *)0x06062E6D) = 1;
    (*(volatile u8 *)0x06062E6E) = 1;
    (*(volatile u8 *)0x06062E6F) = 1;
    (*(volatile u8 *)0x06062E70) = 1;
    (*(volatile u8 *)0x06062E71) = 1;
    (*(volatile u8 *)0x06062E72) = 1;
    (*(volatile u8 *)0x06062E73) = 1;
  }
  (*(volatile s16 *)0x06062E64) = 4;
  (*(volatile s16 *)0x06062E60) = 4;
  (*(volatile s16 *)0x06062E66) = -1;
  (*(volatile s16 *)0x06062E62) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6062e68);
      if (*pcVar4 == '\0') {
        cVar3 = -0x10;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06062E60)) {
          (*(volatile s16 *)0x06062E60) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06062E62) < iVar7) {
          (*(volatile s16 *)0x06062E62) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x06062E64)) {
          (*(volatile s16 *)0x06062E64) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x06062E66) < iVar5) {
          (*(volatile s16 *)0x06062E66) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x06062E60) == 4) {
    (*(volatile s16 *)0x06062E64) = 0;
    (*(volatile s16 *)0x06062E60) = 0;
    (*(volatile s16 *)0x06062E66) = 0x800;
    (*(volatile s16 *)0x06062E62) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06062E60) = (*(volatile s16 *)0x06062E60) * 0x200;
    (*(volatile s16 *)0x06062E62) = ((*(volatile s16 *)0x06062E62) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06062E66);
    (*(volatile s16 *)0x06062E66) = (4 - (*(volatile s16 *)0x06062E64)) * 0x200;
    (*(volatile s16 *)0x06062E64) = sVar1 * 0x200;
    s1st_0CE84(0x6062e68);
  }
  return;
}

ORIG(0x06061328) void f_06061328(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x9c3;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

ORIG(0x060613E0) void f_060613E0(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0x9c2,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0x9c1,0xa0,0x90,1);
  }
  return;
}

ORIG(0x060615CC) void f_060615CC(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x9c3;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06062014) = 0;
  s1st_task_add(FN(0x060603EC),0x100);
  (*(volatile u32 *)0x06062E40) = param_2;
  (*(volatile u32 *)0x06062E44) = param_3;
  (*(volatile u32 *)0x06062E48) = param_4;
  f_06060370(0x6062e40);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06062E44) = param_4;
  (*(volatile u32 *)0x06062E48) = param_3;
  f_06060370(0x6062e40);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x060603EC));
  return;
}

ORIG(0x060616CC) int f_060616CC(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6062e54) + 0x9c1;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

