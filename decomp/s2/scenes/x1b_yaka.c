/* X1B_YAKA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E9D0 ((s32 (*)())FN(0x0605E9D0))
#define f_0605EA10 ((s32 (*)())FN(0x0605EA10))
#define f_0605EE08 ((s32 (*)())FN(0x0605EE08))
#define f_0605FB9C ((s32 (*)())FN(0x0605FB9C))
#define f_0605FC34 ((s32 (*)())FN(0x0605FC34))
#define f_0605FCAC ((s32 (*)())FN(0x0605FCAC))
#define f_060610F8 ((s32 (*)())FN(0x060610F8))
void f_0605E06C(void);
void f_0605E0F4(void);
void f_0605E24C(void);
void f_0605E2E0(void);
void f_0605E35C(void);
void f_0605E3D8(void);
void f_0605E45C(void);
void f_0605E554(void);
void f_0605E5DC(void);
void f_0605E67C(void);
void f_0605E6CC(void);
void f_0605E7D0(void);
void f_0605E904(void);
undefined4 f_0605EA80(void);
void f_0605EAC4(void);
void f_0605EB94(char param_1);
void f_0605ECC8(char param_1);
void f_06060F78(int param_1,dword param_2);
void f_06061030(uint param_1,short param_2,short param_3);
int f_0606131C(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0x14);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x96c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96d;
  }
  x022_say(0x41,0x80);
  x022_actor_turn_to(0x41,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0F4) void f_0605E0F4(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0x14);
  iVar1 = x002_flag_test(0x210);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
    x022_say(0x44,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 == 0) {
      x022_say(0x44,0x80);
      iVar1 = x022_ask_yes_no(0x14,0);
      if (iVar1 != 0) {
        (*(volatile u32 *)0x06023B04) = 0x974;
      }
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x972;
    }
    x022_say(0x44,0x80);
    (*(volatile u32 *)0x06023B04) = 0x975;
    x022_actor_turn_to(0x44,0);
    x022_wait(10);
    iVar1 = x022_actor_get(0x44);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(0x44,2);
    x022_actor_walk_to(0x44,0x5300000,0x7500000);
    x022_actor_wait_move(0x44);
    x022_actor_set_anim(0x44,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0x44);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    x002_flag_set(0x210);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_say(0x44,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E24C) void f_0605E24C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0x14);
  (*(volatile u32 *)0x06023B04) = 0x9b1;
  x022_say(0x45,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x45,2);
  x022_wait(10);
  x022_say(0x45,0x80);
  x022_actor_turn_to(0x45,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2E0) void f_0605E2E0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FC34(0x65,0x606228c);
    f_0605FCAC(0x65);
    iVar1 = f_0605FB9C(0x65);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E35C) void f_0605E35C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FC34(0x67,0x60622ec);
    f_0605FCAC(0x67);
    iVar1 = f_0605FB9C(0x67);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605E3D8) void f_0605E3D8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FC34(0xff,0x60622ec);
    f_0605FCAC(0xff);
    iVar1 = f_0605FB9C(0xff);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605E45C) void f_0605E45C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FC34(0x101,0x60622ec);
    f_0605FCAC(0x101);
    iVar1 = f_0605FB9C(0x101);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605E554) void f_0605E554(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_060610F8(1,300,0xb95);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5DC) void f_0605E5DC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5100000,0x7f00000);
  x022_actor_run_script(0x14,0x60613b4);
  x022_wait(0x14);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E67C) void f_0605E67C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9b3;
  x022_say(-1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6CC) void f_0605E6CC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605EDB0));
  f_0605EE08(2);
  x022_actor_set_pos(0x14,0x5800000,0x6500000);
  x022_actor_turn_to(0x14,0);
  f_0605EA10();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7D0) void f_0605E7D0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_flag_clear(0x210);
  x022_actor_set_pos(0x44,0x5300000,0x7700000);
  x022_actor_turn_to(0x44,0x4000);
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605EDB0));
  f_0605EE08(1);
  x022_actor_set_pos(0x14,0x1100000,0x5e00000);
  x022_actor_turn_to(0x14,-0x4000);
  f_0605EA10();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E904) void f_0605E904(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x800000,0x7a00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0xb00000,0x7b00000);
  x022_wait(10);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA80) undefined4 f_0605EA80(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605E9D0();
  iVar1 = x002_flag_test(0x861);
  if (iVar1 == 0) {
    f_0605EAC4();
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EAC4) void f_0605EAC4(void)
{
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_actor_balloon(0x3d,7);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x276);
  x022_actor_balloon(0x3d,6);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,-0x4000);
  x002_flag_set(0x861);
  return;
}

ORIG(0x0605EB94) void f_0605EB94(char param_1)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x60625b8;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  if (param_1 == '\x01') {
    (*(volatile u8 *)0x060625B8) = 1;
    (*(volatile u8 *)0x060625BC) = 1;
    uVar6 = 1;
  }
  else {
    if (param_1 != '\x02') goto LAB_0605ebe0;
    (*(volatile u8 *)0x060625BA) = 1;
    (*(volatile u8 *)0x060625BE) = 1;
    uVar6 = 2;
  }
  f_0605ECC8(uVar6);
LAB_0605ebe0:
  (*(volatile s16 *)0x060625B4) = 4;
  (*(volatile s16 *)0x060625B0) = 4;
  (*(volatile s16 *)0x060625B6) = -1;
  (*(volatile s16 *)0x060625B2) = -1;
  iVar5 = 0;
  do {
    iVar8 = 0;
    do {
      iVar7 = iVar5 * 4 + iVar8;
      pcVar4 = (char *)(iVar7 + 0x60625b8);
      if (*pcVar4 == '\0') {
        cVar3 = -0x24;
      }
      else {
        if (iVar8 < (*(volatile s16 *)0x060625B0)) {
          (*(volatile s16 *)0x060625B0) = (short)iVar8;
        }
        if ((short)(*(volatile s16 *)0x060625B2) < iVar8) {
          (*(volatile s16 *)0x060625B2) = (short)iVar8;
        }
        if (iVar5 < (*(volatile s16 *)0x060625B4)) {
          (*(volatile s16 *)0x060625B4) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x060625B6) < iVar5) {
          (*(volatile s16 *)0x060625B6) = (short)iVar5;
        }
        cVar3 = (char)iVar7 * '\x04' + -0x40;
      }
      iVar8 = iVar8 + 1;
      *pcVar4 = cVar3;
    } while (iVar8 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x060625B0) == 4) {
    (*(volatile s16 *)0x060625B4) = 0;
    (*(volatile s16 *)0x060625B0) = 0;
    (*(volatile s16 *)0x060625B6) = 0x800;
    (*(volatile s16 *)0x060625B2) = 0x800;
  }
  else {
    (*(volatile s16 *)0x060625B0) = (*(volatile s16 *)0x060625B0) * 0x200;
    (*(volatile s16 *)0x060625B2) = ((*(volatile s16 *)0x060625B2) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x060625B6);
    (*(volatile s16 *)0x060625B6) = (4 - (*(volatile s16 *)0x060625B4)) * 0x200;
    (*(volatile s16 *)0x060625B4) = sVar1 * 0x200;
    s1st_0CE84(0x60625b8);
  }
  return;
}

ORIG(0x0605ECC8) void f_0605ECC8(char param_1)
{
  int iVar1;
  
  x002_cutscene_begin();
  if (param_1 != '\x01') {
    iVar1 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x3e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x43);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x40);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = x022_actor_get(0x41);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = x022_actor_get(0x42);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = x022_actor_get(0x44);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
  }
  if (param_1 != '\x02') {
    iVar1 = x022_actor_get(0x40);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x41);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x42);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x44);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = x022_actor_get(0x3e);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = x022_actor_get(0x43);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x06060F78) void f_06060F78(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x9bd;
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

ORIG(0x06061030) void f_06061030(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0x9bc,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0x9bb,0xa0,0x90,1);
  }
  return;
}

ORIG(0x0606131C) int f_0606131C(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x60625a4) + 0x9bb;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FFC0 ((s32 (*)())FN(0x0605FFC0))
void f_0606121C(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);

ORIG(0x0606121C) void f_0606121C(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x9bd;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06061764) = 0;
  s1st_task_add(FN(0x0606003C),0x100);
  (*(volatile u32 *)0x06062590) = param_2;
  (*(volatile u32 *)0x06062594) = param_3;
  (*(volatile u32 *)0x06062598) = param_4;
  f_0605FFC0(0x6062590);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06062594) = param_4;
  (*(volatile u32 *)0x06062598) = param_3;
  f_0605FFC0(0x6062590);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x0606003C));
  return;
}

