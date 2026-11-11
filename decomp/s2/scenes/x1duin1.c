/* X1DUIN1.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EDB8 ((s32 (*)())FN(0x0605EDB8))
#define f_0605F210 ((s32 (*)())FN(0x0605F210))
#define f_0605FFA4 ((s32 (*)())FN(0x0605FFA4))
#define f_0606003C ((s32 (*)())FN(0x0606003C))
#define f_060600B4 ((s32 (*)())FN(0x060600B4))
#define f_06061500 ((s32 (*)())FN(0x06061500))
void f_0605E06C(void);
void f_0605E100(void);
void f_0605E15C(void);
void f_0605E1B8(void);
void f_0605E2EC(void);
void f_0605E3F0(void);
void f_0605E474(void);
void f_0605E4F8(void);
void f_0605E57C(void);
void f_0605E600(void);
void f_0605E684(void);
void f_0605E708(void);
void f_0605E78C(void);
void f_0605E810(void);
void f_0605E894(void);
void f_0605E918(void);
void f_0605E99C(void);
void f_0605EAA4(void);
void f_0605EBA8(void);
void f_0605ECB0(void);
void f_0605EDF8(void);
void f_0605EE68(void);
undefined4 f_0605EED0(void);
void f_0605EF04(undefined1 param_1);
void f_0605F0A4(undefined1 param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0x14);
  (*(volatile u32 *)0x06023B04) = 0x975;
  x022_say(0x45,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  x022_say(0x45,0x80);
  x022_actor_turn_to(0x45,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E100) void f_0605E100(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x14,0x4c);
  (*(volatile u32 *)0x06023B04) = 0x97e;
  x022_say(0x4c,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E15C) void f_0605E15C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x14,0x4d);
  (*(volatile u32 *)0x06023B04) = 0x97f;
  x022_say(0x4d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1B8) void f_0605E1B8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x14,0x4e);
  (*(volatile u32 *)0x06023B04) = 0x980;
  x022_say(0x4e,0x80);
  x022_actor_boing(0x4e,3);
  x022_wait(0x20);
  x022_say(0x4e,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2EC) void f_0605E2EC(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06061500(2,100,0xb8d);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3F0) void f_0605E3F0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1a0,0x6062ab0);
    f_060600B4(0x1a0);
    iVar1 = f_0605FFA4(0x1a0);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E474) void f_0605E474(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1a1,0x6062ab0);
    f_060600B4(0x1a1);
    iVar1 = f_0605FFA4(0x1a1);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605E4F8) void f_0605E4F8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1a2,0x6062ab0);
    f_060600B4(0x1a2);
    iVar1 = f_0605FFA4(0x1a2);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605E57C) void f_0605E57C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1a5,0x6062ab0);
    f_060600B4(0x1a5);
    iVar1 = f_0605FFA4(0x1a5);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605E600) void f_0605E600(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1a6,0x6062ab0);
    f_060600B4(0x1a6);
    iVar1 = f_0605FFA4(0x1a6);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x205);
  }
  return;
}

ORIG(0x0605E684) void f_0605E684(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1a7,0x6062ab0);
    f_060600B4(0x1a7);
    iVar1 = f_0605FFA4(0x1a7);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x206);
  }
  return;
}

ORIG(0x0605E708) void f_0605E708(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1bb,0x6062ab0);
    f_060600B4(0x1bb);
    iVar1 = f_0605FFA4(0x1bb);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x207);
  }
  return;
}

ORIG(0x0605E78C) void f_0605E78C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x208);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1bc,0x6062ab0);
    f_060600B4(0x1bc);
    iVar1 = f_0605FFA4(0x1bc);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x208);
  }
  return;
}

ORIG(0x0605E810) void f_0605E810(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x209);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1bd,0x6062ab0);
    f_060600B4(0x1bd);
    iVar1 = f_0605FFA4(0x1bd);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x209);
  }
  return;
}

ORIG(0x0605E894) void f_0605E894(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20a);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1be,0x6062ab0);
    f_060600B4(0x1be);
    iVar1 = f_0605FFA4(0x1be);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x20a);
  }
  return;
}

ORIG(0x0605E918) void f_0605E918(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20b);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606003C(0x1bf,0x6062ab0);
    f_060600B4(0x1bf);
    iVar1 = f_0605FFA4(0x1bf);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x20b);
  }
  return;
}

ORIG(0x0605E99C) void f_0605E99C(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F1B8));
  f_0605F210(2);
  x022_actor_set_pos(0x14,0xd00000,0x3a00000);
  x022_actor_turn_to(0x14,-0x4000);
  f_0605EDF8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAA4) void f_0605EAA4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F1B8));
  f_0605F210(1);
  x022_actor_set_pos(0x14,0x1400000,0x7500000);
  x022_actor_turn_to(0x14,-0x8000);
  f_0605EDF8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EBA8) void f_0605EBA8(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F1B8));
  f_0605F210(3);
  x022_actor_set_pos(0x14,0x7000000,0x3300000);
  x022_actor_turn_to(0x14,-0x8000);
  f_0605EDF8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECB0) void f_0605ECB0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F1B8));
  f_0605F210(4);
  x022_actor_set_pos(0x14,0x6900000,0x7c00000);
  x022_actor_turn_to(0x14,-0x4000);
  f_0605EDF8();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EDF8) void f_0605EDF8(void)
{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  do {
    iVar4 = iVar3 * 4;
    puVar2 = (undefined4 *)(iVar4 + 0x6061ac8);
    iVar1 = f_0605FFA4(*puVar2);
    *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(iVar3 * 2 + 0x6062e80);
    iVar1 = f_0605FFA4(*puVar2);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar3 = iVar3 + 1;
    x002_flag_clear(*(int *)(iVar4 + 0x6061af4));
  } while (iVar3 < 0xb);
  return;
}

ORIG(0x0605EE68) void f_0605EE68(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0x4c);
  *(dword *)(iVar1 + 0x18) = 0x10000;
  iVar1 = x022_actor_get(0x4d);
  *(dword *)(iVar1 + 0x18) = 0x10000;
  iVar1 = x022_actor_get(0x4e);
  *(dword *)(iVar1 + 0x18) = 0x10000;
  x022_actor_run_script(0x4c,0x60617bc);
  x022_actor_run_script(0x4d,0x60617bc);
  x022_actor_run_script(0x4e,0x60617bc);
  x022_actor_run_script(0x43,0x60617ec);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EED0) undefined4 f_0605EED0(void)
{
  f_0605F210((s8)((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)));
  f_0605EDB8();
  f_0605EE68();
  return 0;
}

ORIG(0x0605EF04) void f_0605EF04(undefined1 param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  char cVar5;
  char *pcVar6;
  undefined4 uVar7;
  int iVar8;
  
  iVar2 = 0;
  puVar4 = (undefined1 *)0x6062ddc;
  do {
    *puVar4 = 0;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  switch(param_1) {
  case 1:
  case 5:
    (*(volatile u8 *)0x06062DDC) = 1;
    (*(volatile u8 *)0x06062DDD) = 1;
    (*(volatile u8 *)0x06062DE0) = 1;
    (*(volatile u8 *)0x06062DE1) = 1;
    uVar7 = 1;
    break;
  case 2:
    (*(volatile u8 *)0x06062DE4) = 1;
    (*(volatile u8 *)0x06062DE5) = 1;
    (*(volatile u8 *)0x06062DE8) = 1;
    (*(volatile u8 *)0x06062DE9) = 1;
    uVar7 = 2;
    break;
  case 3:
    (*(volatile u8 *)0x06062DE6) = 1;
    (*(volatile u8 *)0x06062DE7) = 1;
    (*(volatile u8 *)0x06062DEA) = 1;
    (*(volatile u8 *)0x06062DEB) = 1;
    uVar7 = 4;
    break;
  case 4:
    (*(volatile u8 *)0x06062DDE) = 1;
    (*(volatile u8 *)0x06062DDF) = 1;
    (*(volatile u8 *)0x06062DE2) = 1;
    (*(volatile u8 *)0x06062DE3) = 1;
    uVar7 = 3;
    break;
  default:
    goto switchD_0605ef30_default;
  }
  f_0605F0A4(uVar7);
switchD_0605ef30_default:
  (*(volatile s16 *)0x06062DD8) = 4;
  (*(volatile s16 *)0x06062DD4) = 4;
  (*(volatile s16 *)0x06062DDA) = -1;
  (*(volatile s16 *)0x06062DD6) = -1;
  iVar2 = 0;
  do {
    iVar8 = 0;
    do {
      iVar3 = iVar2 * 4 + iVar8;
      pcVar6 = (char *)(iVar3 + 0x6062ddc);
      if (*pcVar6 == '\0') {
        cVar5 = -0x24;
      }
      else {
        if (iVar8 < (*(volatile s16 *)0x06062DD4)) {
          (*(volatile s16 *)0x06062DD4) = (short)iVar8;
        }
        if ((short)(*(volatile s16 *)0x06062DD6) < iVar8) {
          (*(volatile s16 *)0x06062DD6) = (short)iVar8;
        }
        if (iVar2 < (*(volatile s16 *)0x06062DD8)) {
          (*(volatile s16 *)0x06062DD8) = (short)iVar2;
        }
        if ((short)(*(volatile s16 *)0x06062DDA) < iVar2) {
          (*(volatile s16 *)0x06062DDA) = (short)iVar2;
        }
        cVar5 = (char)iVar3 * '\x04' + -0x40;
      }
      iVar8 = iVar8 + 1;
      *pcVar6 = cVar5;
    } while (iVar8 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile s16 *)0x06062DD4) == 4) {
    (*(volatile s16 *)0x06062DD8) = 0;
    (*(volatile s16 *)0x06062DD4) = 0;
    (*(volatile s16 *)0x06062DDA) = 0x800;
    (*(volatile s16 *)0x06062DD6) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06062DD4) = (*(volatile s16 *)0x06062DD4) * 0x200;
    (*(volatile s16 *)0x06062DD6) = ((*(volatile s16 *)0x06062DD6) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06062DDA);
    (*(volatile s16 *)0x06062DDA) = (4 - (*(volatile s16 *)0x06062DD8)) * 0x200;
    (*(volatile s16 *)0x06062DD8) = sVar1 * 0x200;
    s1st_0CE84(0x6062ddc);
  }
  return;
}

ORIG(0x0605F0A4) void f_0605F0A4(undefined1 param_1)
{
  int iVar1;
  int iVar2;
  
  x002_cutscene_begin();
  iVar2 = 0;
  do {
    iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x6061d90));
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0x12);
  switch(param_1) {
  case 1:
    iVar2 = 0;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x6061d90));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 4);
    break;
  case 2:
    iVar2 = 4;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x6061d90));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 8);
    break;
  case 3:
    iVar2 = 8;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x6061d90));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 0xf);
    break;
  case 4:
    iVar2 = 0xf;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x6061d90));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 0x12);
  }
  x002_cutscene_end();
  return;
}

