/* X1OHRAL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FC74 ((s32 (*)())FN(0x0605FC74))
#define f_0605FCEC ((s32 (*)())FN(0x0605FCEC))
void f_0605E06C(void);
void f_0605E0F8(void);
void f_0605E1BC(void);
void f_0605E280(void);
void f_0605E344(void);
void f_0605E408(void);
void f_0605E4CC(void);
void f_0605E590(void);
void f_0605E654(void);
void f_0605E718(void);
void f_0605E7D8(void);
void f_0605E868(void);
undefined4 f_0605E8F8(void);
void f_0605E97C(void);
void f_06061900(void);
void f_06061AD4(undefined4 param_1,uint param_2);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x968;
  x022_say(0x8b4,0x80);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3e00000,0x2b00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0F8) void f_0605E0F8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FC74(0x175,0x6063448);
  f_0605FCEC(0x175);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2b00000,0x4f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1BC) void f_0605E1BC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FC74(0x171,0x6063448);
  f_0605FCEC(0x171);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2900000,0x4500000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E280) void f_0605E280(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FC74(0x170,0x6063448);
  f_0605FCEC(0x170);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2900000,0x3d00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E344) void f_0605E344(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605FC74(0x173,0x60633e8);
  f_0605FCEC(0x173);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5300000,0x3b00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E408) void f_0605E408(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605FC74(0x174,0x60633e8);
  f_0605FCEC(0x174);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5900000,0x4700000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4CC) void f_0605E4CC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605FC74(0x172,0x60633e8);
  f_0605FCEC(0x172);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5300000,0x4300000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E590) void f_0605E590(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  f_0605FC74(0x16c,0x6063448);
  f_0605FCEC(0x16c);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4b00000,0x2f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E654) void f_0605E654(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FC74(0x16f,0x6063448);
  f_0605FCEC(0x16f);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2900000,0x3500000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E718) void f_0605E718(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xd);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605FC74(0x16e,0x60633e8);
  f_0605FCEC(0x16e);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2f00000,0x2f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7D8) void f_0605E7D8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x977;
  x022_actor_turn_toward(0x45,7);
  x022_wait(5);
  x022_say(0x45,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x979;
  }
  x022_say(0x45,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E868) void f_0605E868(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,7);
  x022_wait(5);
  iVar1 = x002_flag_test(0xc5a);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97a;
    x002_flag_set(0xc5a);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97b;
  }
  x022_say(0x46,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8F8) undefined4 f_0605E8F8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xc59);
  if (iVar1 == 0) {
    x002_flag_clear(0x12f);
    x022_load_char_sprites(0x60623b8,0x25d000);
    s1st_load_wait();
    x022_actors_add(0x6062370);
    f_0605E97C();
    x002_flag_set(0xc59);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E97C) void f_0605E97C(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x3e00000,0,0x5b00000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_rotate(0x80000,0,1,0);
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_actor_set_pos(7,0x3e00000,0x2700000);
  iVar2 = x022_actor_get(0x46);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_rotate(0xfff20000,0,0x8c,0);
  x022_camera_move(0x3e00000,0,0x2f00000,1);
  x022_wait(0x8c);
  x022_camera_wait();
  iVar2 = x022_actor_get(0x46);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x71c;
  puVar1[1] = 0x9000;
  x022_wait(0x28);
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3e00000,0x2f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_wait(0x78);
  iVar2 = x022_actor_get(7);
  x022_actor_set_pos(0x47,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_pos(0x1f,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x4000000,0x2c00000);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3c00000,0x2c00000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(0x47,1);
  x022_actor_turn_to(0x47,0);
  x022_actor_turn_to(0x1f,0);
  x022_wait(0x28);
  x022_actor_boing(0x47,2);
  x022_wait(10);
  x022_actor_turn_toward(0x47,7);
  x022_wait(10);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_actor_boing(7,3);
  x022_actor_boing(0x1f,3);
  x022_wait(10);
  x022_actor_turn_toward(7,0x47);
  x022_actor_turn_toward(0x1f,0x47);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x47,0);
  x022_actor_turn_to(0x1f,0);
  x022_wait(10);
  iVar2 = x022_actor_get(7);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_wait(10);
  return;
}

ORIG(0x06061900) void f_06061900(void)
{
  uint uVar1;
  uint uVar2;
  ushort uVar3;
  uint uVar4;
  int iVar5;
  ushort *puVar6;
  int iVar7;
  ushort *puVar8;
  
  iVar5 = 0;
  puVar8 = (ushort *)0x606394c;
  do {
    uVar4 = 0;
    puVar6 = puVar8;
    do {
      if (iVar5 == 0) {
        uVar1 = uVar4;
        if ((int)uVar4 < 0) {
          uVar1 = uVar4 + 3;
        }
        uVar1 = ((int)uVar1 >> 2) + 0xe;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar2 = uVar4;
        if ((int)uVar4 < 0) {
          uVar2 = uVar4 + 3;
        }
        iVar7 = ((int)uVar2 >> 2) + 10;
        if (0x1f < iVar7) {
          iVar7 = 0x1f;
        }
        uVar2 = uVar4;
        if ((int)uVar4 < 0) {
          uVar2 = uVar4 + 3;
        }
        uVar2 = ((int)uVar2 >> 2) + (uVar4 & 1) + 0xd;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        uVar3 = (ushort)((uVar1 & 0x1f) << 10) | (ushort)((uVar2 & 0x1f) << 5) |
                (ushort)iVar7 & 0x1f | 0x8000;
      }
      else {
        uVar3 = 0xffff;
        if ((uVar4 + 10 & 0x20) == 0) {
          uVar3 = 0;
        }
      }
      *puVar6 = uVar3;
      uVar4 = uVar4 + 1;
      puVar6 = puVar6 + 1;
    } while (0x7f >= (int)uVar4);
    puVar8 = puVar8 + 0x80;
    iVar5 = iVar5 + 1;
  } while (iVar5 <= (int)(uint)(0x7f < (int)uVar4));
  return;
}

ORIG(0x06061AD4) void f_06061AD4(undefined4 param_1,uint param_2)
{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  uVar1 = (uint)((param_2 & 0x80000000) != 0);
  iVar3 = param_2 + ((int)param_2 / 0x18 + ((int)param_2 >> 0x1f) + uVar1) * -0x18;
  iVar5 = (0x18 - iVar3) * 0x30;
  iVar4 = iVar3 * 0x60;
  (*(volatile u32 *)0x06065FEC) = (*(volatile u32 *)0x0606387C);
  iVar2 = (0x17 - iVar3) * 0x60;
  (*(volatile u32 *)0x06066004) = (*(volatile u32 *)0x0606387C) + iVar2;
  (*(volatile u32 *)0x06065FF0) = (*(volatile u32 *)0x06063B4C) + iVar4;
  (*(volatile u32 *)0x06065FFC) = 0;
  (*(volatile u32 *)0x06066008) = (*(volatile u32 *)0x06063B4C);
  (*(volatile u32 *)0x0606600C) = (*(volatile u32 *)0x06063B4C);
  (*(volatile u32 *)0x06066014) = 0;
  (*(volatile u32 *)0x06066018) = 0;
  (*(volatile u32 *)0x0606601C) = (*(volatile u32 *)0x06063B4C);
  (*(volatile u32 *)0x06066020) = (*(volatile u32 *)0x06063B4C);
  (*(volatile u32 *)0x06066024) = (*(volatile u32 *)0x06063B50);
  (*(volatile u32 *)0x06066028) = 0x480;
  (*(volatile u32 *)0x0606602C) = 1;
  (*(volatile u32 *)0x06066030) = 0;
  (*(volatile u32 *)0x06066034) = (*(volatile u32 *)0x06063B50) + iVar4;
  (*(volatile u32 *)0x06066038) = (*(volatile u32 *)0x060638B8);
  (*(volatile u32 *)0x06065FF4) = (*(volatile u32 *)0x06065FF0);
  (*(volatile u32 *)0x06065FF8) = iVar5;
  (*(volatile u32 *)0x06066010) = iVar3 * 0x30;
  (*(volatile u32 *)0x0606603C) = s1st_tex_addr(0xe);
  (*(volatile u32 *)0x0606603C) = (*(volatile u32 *)0x0606603C) + iVar4;
  (*(volatile u32 *)0x06066044) = 4;
  (*(volatile u32 *)0x06066050) = (*(volatile u32 *)0x060638B8) + iVar2;
  (*(volatile u32 *)0x0606604C) = (*(volatile u32 *)0x06063B50);
  (*(volatile u32 *)0x06066040) = iVar5;
  (*(volatile u32 *)0x06066054) = s1st_tex_addr(0xe);
  (*(volatile u32 *)0x0606605C) = 4;
  (*(volatile u32 *)0x06066064) = (*(volatile u32 *)0x06063B4C);
  (*(volatile u32 *)0x06066068) = (*(volatile u32 *)0x06063B4C);
  (*(volatile u32 *)0x06066058) = iVar3 * 0x30;
  (*(volatile u32 *)0x0606606C) = s1st_tex_addr(0x62);
  (*(volatile u32 *)0x06066070) = 0x480;
  (*(volatile u32 *)0x06066074) = 1;
  (*(volatile u32 *)0x06066078) = 0;
  iVar4 = param_2 + ((int)param_2 / 0x30 + ((int)param_2 >> 0x1f) + uVar1) * -0x30;
  (*(volatile u32 *)0x060660A0) = iVar4 * 0x30;
  (*(volatile u32 *)0x06066088) = (0x30 - iVar4) * 0x30;
  (*(volatile u32 *)0x0606607C) = (*(volatile u32 *)0x0606373C);
  (*(volatile u32 *)0x06066080) = (*(volatile u32 *)0x06063B54) + iVar4 * 0x60;
  (*(volatile u32 *)0x0606608C) = 0;
  (*(volatile u32 *)0x06066094) = (*(volatile u32 *)0x0606373C) + (0x2f - iVar4) * 0x60;
  (*(volatile u32 *)0x06066098) = (*(volatile u32 *)0x06063B54);
  (*(volatile u32 *)0x0606609C) = (*(volatile u32 *)0x06063B54);
  (*(volatile u32 *)0x060660A4) = 0;
  (*(volatile u32 *)0x060660A8) = 0;
  (*(volatile u32 *)0x06066084) = (*(volatile u32 *)0x06066080);
  (*(volatile u32 *)0x060660AC) = s1st_tex_addr(0x5e);
  (*(volatile u32 *)0x060660B0) = (*(volatile u32 *)0x06063B54);
  (*(volatile u32 *)0x060660B4) = s1st_tex_addr(0x33);
  (*(volatile u32 *)0x060660B8) = 0x900;
  (*(volatile u32 *)0x060660BC) = 2;
  (*(volatile u32 *)0x060660C0) = 0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EEC0 ((s32 (*)())FN(0x0605EEC0))
#define f_0605F848 ((s32 (*)())FN(0x0605F848))
#define f_0605F8C8 ((s32 (*)())FN(0x0605F8C8))
#define f_0605FF0C ((s32 (*)())FN(0x0605FF0C))
#define f_060604AC ((s32 (*)())FN(0x060604AC))
undefined4 f_0605ED44(void);

ORIG(0x0605ED44) undefined4 f_0605ED44(void)
{
  undefined4 uVar1;
  u8 *rec;

  rec = *(u8 **)(*(u32 *)0x00290000);
  (*(u8 *volatile *)0x06066318) = rec;
  if (((rec[0] & 2) == 0) || ((rec[0] & 0x80) != 0)) {
    (*(volatile u32 *)0x06066314) = 0x29210c;
    (*(volatile u16 *)0x06066310) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06066314) = 0x60a000c;
    (*(volatile u16 *)0x06066310) = (*(volatile u16 *)0x060A0008);
  }
  f_0605F848();
  f_0605F8C8(0x6062728);
  f_0605FF0C((int)(s8)*(u16 *)(*(int *)((*(u8 *volatile *)0x06066318) + 0xc) + 0xc));
  f_060604AC();
  uVar1 = f_0605EEC0(4,3,4);
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
void f_06061D98(void);

ORIG(0x06061D98) void f_06061D98(void)
{
  int iVar1;
  dword a2;
  dword a1;
  uint uVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0606387C) = s1st_vdp1_slot_alloc(iVar1,0x30,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060638B8) = s1st_vdp1_slot_alloc(iVar1,0x30,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063B4C) = s1st_vdp1_slot_alloc(iVar1,0x30,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063B50) = s1st_vdp1_slot_alloc(iVar1,0x30,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063B54) = s1st_vdp1_slot_alloc(iVar1,0x30,0x30,1,0,0x10);
  s1st_dsp_job_new(0x11,0x6063824,FN(0x060619B4),1);
  s1st_dsp_job_chain(0x22,0x606384c,0);
  s1st_dsp_job_chain(0x22,0x6063888,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0606373C) = s1st_vdp1_slot_alloc(iVar1,0x30,0x30,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063778) = s1st_vdp1_slot_alloc(iVar1,0x30,0x18,1,0,0x10);
  s1st_dsp_job_new(0x11,0x60636e4,FN(0x060619B4),1);
  s1st_dsp_job_chain(0x22,0x606370c,0);
  s1st_dsp_job_chain(0x22,0x6063748,0);
  f_06061900();
  a1 = 0x6065f5c;
  (*(volatile u32 *)0x06065F60) = (*(volatile u32 *)0x0606373C);
  (*(volatile u32 *)0x06065F5C) = s1st_tex_addr(0x5b);
  (*(volatile u32 *)0x06065F64) = s1st_tex_addr(0x26);
  (*(volatile u32 *)0x06065F68) = 0x900;
  (*(volatile u32 *)0x06065F6C) = 3;
  (*(volatile u32 *)0x06065F70) = 1;
  (*(volatile u32 *)0x06065F78) = (*(volatile u32 *)0x0606373C);
  (*(volatile u32 *)0x06065F74) = s1st_tex_addr(0x5c);
  (*(volatile u32 *)0x06065F7C) = s1st_tex_addr(0x27);
  (*(volatile u32 *)0x06065F80) = 0x900;
  (*(volatile u32 *)0x06065F84) = 3;
  (*(volatile u32 *)0x06065F88) = 1;
  (*(volatile u32 *)0x06065F90) = (*(volatile u32 *)0x0606373C);
  (*(volatile u32 *)0x06065F8C) = s1st_tex_addr(0x5a);
  (*(volatile u32 *)0x06065F94) = s1st_tex_addr(0x2a);
  (*(volatile u32 *)0x06065F98) = 0x900;
  (*(volatile u32 *)0x06065F9C) = 3;
  (*(volatile u32 *)0x06065FA0) = 1;
  (*(volatile u32 *)0x06065FA8) = (*(volatile u32 *)0x06063778);
  (*(volatile u32 *)0x06065FA4) = s1st_tex_addr(0x5d);
  (*(volatile u32 *)0x06065FAC) = s1st_tex_addr(0x2c);
  (*(volatile u32 *)0x06065FB0) = 0x480;
  (*(volatile u32 *)0x06065FB4) = 3;
  (*(volatile u32 *)0x06065FB8) = 1;
  (*(volatile u32 *)0x06065FC0) = (*(volatile u32 *)0x06063778);
  (*(volatile u32 *)0x06065FBC) = s1st_tex_addr(0x58);
  (*(volatile u32 *)0x06065FC4) = s1st_tex_addr(0x28);
  (*(volatile u32 *)0x06065FC4) = (*(volatile u32 *)0x06065FC4) + 0x900;
  (*(volatile u32 *)0x06065FC8) = 0x480;
  (*(volatile u32 *)0x06065FCC) = 3;
  (*(volatile u32 *)0x06065FD0) = 1;
  (*(volatile u32 *)0x06065FD8) = (*(volatile u32 *)0x06063778);
  (*(volatile u32 *)0x06065FD4) = s1st_tex_addr(0x59);
  (*(volatile u32 *)0x06065FDC) = s1st_tex_addr(0x29);
  (*(volatile u32 *)0x06065FDC) = (*(volatile u32 *)0x06065FDC) + 0x900;
  (*(volatile u32 *)0x06065FE0) = 0x480;
  (*(volatile u32 *)0x06065FE4) = 3;
  (*(volatile u32 *)0x06065FE8) = 1;
  uVar2 = 0;
  do {
    a2 = 0;
    if (uVar2 == 6) {
      a2 = FN(0x06061AD4);
    }
    s1st_dsp_job_chain(0x33,a1,a2);
    uVar2 = uVar2 + 1;
    a1 = a1 + 0x18;
  } while (uVar2 < 0xf);
  return;
}


/* object callback: the object's halfword +6 set to (cos(angle) + 1.0) / divisor, the angle stepping 0x200 a call;
 * when it comes round to 0, a new divisor, 48 when rand_n(256) is over 160, else 64 (X1GUILD's two at 0x0605E9A8 and
 * 0x0605EA18 alike, with their own variables) */
ORIG(0x0605ECD4) void ohral_bob(u8 *o)
{
    s16 a;

    MEM16(o + 6) = s1st___sdivsi3(s1st_cos(MEMS16(0x06062638)) + 0x10000, MEMS32(0x0606263C));
    a = MEMS16(0x06062638) + 0x200;
    MEMS16(0x06062638) = a;
    if (a == 0)
        MEMS32(0x0606263C) = s1st_rand_n(0x100) > 0xA0 ? 0x30 : 0x40;
}
