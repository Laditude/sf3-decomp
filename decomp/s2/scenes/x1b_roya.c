/* X1B_ROYA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_170DC ((s32 (*)())FN1ST(0x060170DC))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define f_0605FCCC ((s32 (*)())FN(0x0605FCCC))
#define f_060607D0 ((s32 (*)())FN(0x060607D0))
#define f_060612DC ((s32 (*)())FN(0x060612DC))
#define f_0606135C ((s32 (*)())FN(0x0606135C))
#define f_06061670 ((s32 (*)())FN(0x06061670))
#define f_06061708 ((s32 (*)())FN(0x06061708))
#define f_06061780 ((s32 (*)())FN(0x06061780))
#define f_06061838 ((s32 (*)())FN(0x06061838))
#define f_060619A0 ((s32 (*)())FN(0x060619A0))
#define f_06061EF8 ((s32 (*)())FN(0x06061EF8))
void f_0605E06C(void);
void f_0605E128(void);
int f_0605E200(void);
void f_0605E260(void);
void f_0605E328(void);
void f_0605E400(word param_1);
void f_0605E4AC(void);
void f_0605E4FC(word param_1);
void f_0605E59C(word param_1);
void f_0605E628(void);
int f_0605E6F8(void);
void f_0605E748(void);
void f_0605EAD0(void);
void f_0605EB90(void);
void f_0605ED88(void);
void f_0605EFFC(void);
void f_0605F04C(void);
undefined4 f_0605F0D0(void);
void f_0605FC9C(word param_1);
void f_06060238(void);
void f_06060350(void);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) void f_06060434(void);
void f_06060620(undefined1 param_1);
void f_060607F8(void);
void f_060608CC(int param_1,uint param_2,ushort param_3);
void f_06060910(void);
void f_06062A4C(void);
void f_06062D70(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x862);
  if (iVar1 != 0) {
    x002_cutscene_begin();
    x022_actor_set_speed(0x20,0x40000,0x20000);
    (*(volatile u32 *)0x06023B04) = 0x9b0;
    x022_actor_set_anim(0x20,2);
    x022_actor_walk_to(0x20,0x1b00000,0x5d00000);
    x022_actor_wait_move(0x20);
    x022_actor_set_anim(0x20,1);
    x022_actor_turn_toward(0x20,0x14);
    x022_wait(5);
    x022_say(0x20,0x80);
    x022_actor_turn_to(0x20,0x4000);
    x022_wait(5);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E128) void f_0605E128(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_actor_run_script(0x3d,0x606379c);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  (*(volatile u32 *)0x06023B04) = 0x976;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0xd00000,0x6b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,0x4000);
  x022_actor_run_script(0x3d,0x60637ac);
  x022_wait(5);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E200) int f_0605E200(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0x14);
  (*(volatile u32 *)0x06023B04) = 0x977;
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E260) void f_0605E260(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x978;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x1900000,0x6f00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_turn_toward(0x3f,0x14);
  x022_wait(5);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x1900000,0x6d00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_turn_to(0x3f,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E328) void f_0605E328(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_actor_run_script(0x40,0x606379c);
  x022_actor_set_speed(0x40,0x40000,0x20000);
  (*(volatile u32 *)0x06023B04) = 0x979;
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x1900000,0x6700000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(0x40,0x14);
  x022_wait(5);
  x022_actor_turn_to(0x40,-0x4000);
  x022_actor_run_script(0x40,0x60637ac);
  x022_wait(5);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E400) void f_0605E400(word param_1)
{
  int iVar1;
  uint uVar2;
  
  if (param_1 != 0xf0) {
    return;
  }
  x002_cutscene_begin();
  iVar1 = s1st_rand_n(4);
  (*(volatile u32 *)0x06023B04) = (int)(short)iVar1 + 0x9aa;
  switch((int)(short)iVar1) {
  case 0:
    uVar2 = 0x3c;
    goto LAB_0605e47a;
  case 1:
    iVar1 = x002_promotion_tier(0x16);
    uVar2 = 0x52;
    if (iVar1 == 0) {
      uVar2 = 0x16;
    }
    break;
  case 2:
    iVar1 = x002_promotion_tier(0x15);
    uVar2 = 0x51;
    if (iVar1 == 0) {
      uVar2 = 0x15;
    }
    break;
  case 3:
    iVar1 = x002_promotion_tier(0x17);
    uVar2 = 0x53;
    if (iVar1 == 0) {
      uVar2 = 0x17;
    }
    break;
  default:
    goto switchD_0605e430_default;
  }
  uVar2 = uVar2 | 0x800;
LAB_0605e47a:
  x022_say(uVar2,0x80);
switchD_0605e430_default:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4AC) void f_0605E4AC(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9b8;
  x022_say(-1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4FC) void f_0605E4FC(word param_1)
{
  int iVar1;
  
  if (param_1 == 0xf0) {
    iVar1 = x002_flag_test(0x202);
    if (iVar1 == 0) {
      x002_flag_set(0x138);
      x002_flag_set(0x137);
      x002_cutscene_begin();
      f_06061708(0xe8,0x6062eb4);
      f_06061780(0xe8);
      iVar1 = f_06061670(0xe8);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      x002_flag_set(0x202);
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x002_cutscene_end();
    }
  }
  return;
}

ORIG(0x0605E59C) void f_0605E59C(word param_1)
{
  int iVar1;
  
  if (param_1 == 0xf0) {
    iVar1 = x002_flag_test(0x203);
    if (iVar1 == 0) {
      x002_flag_set(0x138);
      x002_flag_set(0x137);
      x002_cutscene_begin();
      f_06061708(0xef,0x6062eb4);
      f_06061780(0xef);
      iVar1 = f_06061670(0xef);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      x002_cutscene_end();
      x002_flag_set(0x203);
    }
  }
  return;
}

ORIG(0x0605E628) void f_0605E628(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0xa00000,0x7600000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0xa00000,0x7500000);
  x022_wait(0x14);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6F8) int f_0605E6F8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E748) void f_0605E748(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_flag_set(0x865);
  x002_prefetch_exit(3);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_actor_turn_to(0x14,0);
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xfffb0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6062f24);
  x002_prefetch_exit(3);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAD0) void f_0605EAD0(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x022_actor_turn_to(0x14,0x4000);
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xfffb0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6062f24);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB90) void f_0605EB90(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  x022_actor_turn_to(0x14,-0x8000);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x2c) = 0xfffb0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6062f24);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  iVar2 = x022_actor_get(0x14);
  *(undefined1 *)(iVar2 + 0x5d) = 3;
  s1st_task_remove(FN(0x06060778));
  iVar2 = x002_flag_test(0x863);
  if (iVar2 != 0) {
    x002_flag_set(0x201);
    f_06061838(0x11b,0x10000000,0x10000000);
    f_06061838(0x11c,0x10000000,0x10000000);
    f_06061838(0x129,0x10000000,0x10000000);
  }
  f_060607D0(iVar2 != 0);
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x1c) = 0x10000;
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x20) = 0x10000;
  x022_actor_set_pos(0x14,0xd00000,0x5b00000);
  x022_actor_turn_to(0x14,0x4000);
  f_0605F04C();
  x022_actor_set_pos(0x45,0x1b00000,0x5b00000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0x20c);
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED88) void f_0605ED88(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  x022_actor_set_speed(0x14,0x80000,0x40000);
  x022_actor_walk_to(0x14,0xb00000,0x5b00000);
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x2c) = 0xffec0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6062f64);
  x022_wait(10);
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x06060778));
  f_060607D0(3);
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x1c) = 0x10000;
  iVar2 = x022_actor_get(0x14);
  *(dword *)(iVar2 + 0x20) = 0x10000;
  x022_actor_set_pos(0x14,0x2700000,0x2500000);
  x022_actor_turn_to(0x14,0);
  f_0605F04C();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EFFC) void f_0605EFFC(void)
{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar4 = 0;
  puVar3 = (undefined4 *)0x60658f0;
  do {
    puVar2 = (undefined4 *)(iVar4 * 4 + 0x60632b8);
    iVar1 = f_06061670(*puVar2);
    *puVar3 = *(undefined4 *)(iVar1 + 0x10);
    iVar1 = f_06061670(*puVar2);
    iVar4 = iVar4 + 1;
    puVar3[1] = *(undefined4 *)(iVar1 + 0x40);
    puVar3 = puVar3 + 2;
  } while (iVar4 < 2);
  return;
}

ORIG(0x0605F04C) void f_0605F04C(void)
{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar3 = 0;
  do {
    puVar2 = (undefined4 *)(iVar3 * 4 + 0x60632b8);
    iVar1 = f_06061670(*puVar2);
    *(undefined4 *)(iVar1 + 0x10) = *(undefined4 *)(iVar4 + 0x60658f0);
    iVar1 = f_06061670(*puVar2);
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(((u8 *)0x060658F4) + iVar4);
    iVar1 = f_06061670(*puVar2);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar4 = iVar4 + 8;
    x002_flag_clear(*(int *)(iVar3 * 4 + 0x60632c8));
    iVar3 = iVar3 + 1;
  } while (iVar3 < 2);
  return;
}

ORIG(0x0605F0D0) undefined4 f_0605F0D0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x863);
  if (iVar1 == 0) {
    f_06061708(0x1cd,0x6062fc8);
    f_06061708(0x1ce,0x6062fc8);
    f_06061780(0x1ce);
  }
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x42);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x43);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x44);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x45);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_set_pos(0x46,0x10000000,0x10000000);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0x862);
  if (iVar1 == 0) {
    iVar1 = x022_actor_get(0x47);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar1 = x022_actor_get(0x47);
    *(dword *)(iVar1 + 0x10) = 0xffd00000;
    iVar1 = x022_actor_get(0x47);
    *(dword *)(iVar1 + 0x40) = 0xffd00000;
    x022_actor_set_pos(0x20,0x1c00000,0x6100000);
    x022_actor_run_script(0x20,0x6063054);
    x022_actor_set_anim(0x20,5);
    x022_actor_set_anim(0x47,5);
    x022_actor_run_script(0x47,0x6062fec);
    x022_actor_set_anim(0x20,5);
  }
  else {
    iVar1 = x002_flag_test(0x863);
    if (iVar1 == 0) {
      x022_actor_set_pos(0x20,0x1b00000,0x5d00000);
      x022_actor_turn_to(0x20,-0x8000);
    }
    else {
      x022_actor_set_pos(0x20,0x10000000,0x10000000);
    }
    iVar1 = x022_actor_get(0x47);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  f_0605EFFC();
  iVar1 = x002_flag_test(0x863);
  if (iVar1 == 0) {
    iVar1 = (int)(char)*(short *)((*(volatile u32 *)0x0602A054) + 0x12);
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
      iVar1 = 0;
    }
  }
  else {
    x002_flag_set(0x201);
    f_06061838(0x11b,0x10000000,0x10000000);
    f_06061838(0x11c,0x10000000,0x10000000);
    f_06061838(0x129,0x10000000,0x10000000);
    iVar1 = (int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12);
  }
  f_060607D0(iVar1);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605FC9C) void f_0605FC9C(word param_1)
{
  if (param_1 == 0xf0) {
    x002_cutscene_begin();
    f_0605FCCC();
    x002_cutscene_end();
  }
  return;
}

ORIG(0x06060238) void f_06060238(void)
{
  s1st_decompress(0x60645ac,0x60a0000);
  (*(volatile u32 *)0x060658E0) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060658D0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060658E0),0x18,0x18,1,0x60a0000,0);
  (*(volatile u32 *)0x060658E4) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060658D4) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060658E4),0x18,0x18,1,0x60a0d80,0);
  (*(volatile u32 *)0x060658E8) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060658D8) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060658E8),0x18,0x18,1,0x60a1f80,0);
  (*(volatile u16 *)0x06063456) = (undefined2)(*(volatile u32 *)0x060658E0);
  (*(volatile u16 *)0x06063462) = (undefined2)(*(volatile u32 *)0x060658E4);
  (*(volatile u16 *)0x0606346E) = (undefined2)(*(volatile u32 *)0x060658E8);
  (*(volatile u8 *)0x060658EC) = 0;
  (*(volatile u8 *)0x060658ED) = 3;
  (*(volatile u8 *)0x060658EE) = 7;
  s1st_task_add(FN(0x06060350),0x100);
  s1st_task_add(FN(0x06060434),0x100);
  return;
}

ORIG(0x06060350) void f_06060350(void)
{
  int a4;
  int a4_00;
  
  (*(volatile u8 *)0x060635A4) = (*(volatile u8 *)0x060635A4) + '\x01';
  if ((*(volatile u8 *)0x060635A4) == '\x02') {
    (*(volatile u8 *)0x060635A4) = '\0';
    (*(volatile u8 *)0x060658EC) = (*(volatile u8 *)0x060658EC) + 1;
    (*(volatile u8 *)0x060658ED) = (*(volatile u8 *)0x060658ED) + 1;
    (*(volatile u8 *)0x060658EE) = (*(volatile u8 *)0x060658EE) + 1;
    if (8 < (*(volatile u8 *)0x060658EC)) {
      (*(volatile u8 *)0x060658EC) = 0;
    }
    if (8 < (*(volatile u8 *)0x060658ED)) {
      (*(volatile u8 *)0x060658ED) = 0;
    }
    if (8 < (*(volatile u8 *)0x060658EE)) {
      (*(volatile u8 *)0x060658EE) = 0;
    }
  }
  a4 = (uint)(*(volatile u8 *)0x060658ED) * 0x480 + 0x60a0000;
  a4_00 = (uint)(*(volatile u8 *)0x060658EE) * 0x480 + 0x60a0000;
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x060658E0),0x18,0x18,1,(uint)(*(volatile u8 *)0x060658EC) * 0x480 + 0x60a0000,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x060658E4),0x18,0x18,1,a4,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x060658E8),0x18,0x18,1,a4_00,0);
  return;
}

ORIG(0x06060434) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) void f_06060434(void)
{
  int iVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06064CAC) = 0x2200000;
  iVar2 = x022_actor_get(0x14);
  (*(volatile u32 *)0x06064CB0) = *(int *)(iVar2 + 0x10);
  (*(volatile u32 *)0x06064CB4) = 0x5300000;
  (*(volatile s16 *)0x06064CA8) = 0;
  (*(volatile s16 *)0x06064CA4) = 0;
  (*(volatile u32 *)0x06064CC4) = 0x10000;
  (*(volatile u32 *)0x06064CC0) = 0x10000;
  (*(volatile u32 *)0x06064CBC) = 0x10000;
  if ((*(volatile s16 *)0x060635A6) < (short)0xb4) {
    (*(volatile s16 *)0x060635A6) = (*(volatile s16 *)0x060635A6) + 1;
  }
  else {
    (*(volatile u32 *)0x060635A8) = (*(volatile u32 *)0x060635A8) + 0xa3d;
  }
  s1st_15620();
  iVar2 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_slTranslate((*(volatile u32 *)0x06064CAC),(*(volatile u32 *)0x06064CB0),(*(volatile u32 *)0x06064CB4));
  s1st_09A64((int)(*(volatile s16 *)0x06064CA4));
  s1st_09ADC((s16)((int)(short)((*(volatile s16 *)0x06064CA6) + (short)iVar2)));
  s1st_09B54((int)(*(volatile s16 *)0x06064CA8));
  s1st_slScale((*(volatile u32 *)0x06064CBC),(*(volatile u32 *)0x06064CC0),(*(volatile u32 *)0x06064CC4));
  iVar2 = 0;
  do {
    s1st_15620();
    iVar1 = (int)(short)iVar2;
    s1st_slTranslate(*(int *)(iVar1 * 0xc + 0x60634b4),(&(*(volatile u32 *)0x060634B8))[iVar1 * 3],
                     (&(*(volatile u32 *)0x060634BC))[iVar1 * 3]);
    s1st_slScale(*(int *)(iVar2 * 8 + 0x6063544) - (*(volatile u32 *)0x060635A8),
                 (&(*(volatile u32 *)0x06063548))[iVar2 * 2] - (*(volatile u32 *)0x060635A8),0x10000);
    if ((((iVar2 == 0) || (iVar2 == 4)) || (iVar2 == 7)) || (iVar2 == 2)) {
      s1st_170DC(0x6063478);
    }
    if ((iVar2 == 3) || (iVar2 == 6)) {
LAB_0606057e:
      s1st_170DC(0x606348c);
    }
    else if ((iVar2 == 9) || (iVar2 == 0xb)) goto LAB_0606057e;
    if (((iVar2 == 1) || (iVar2 == 5)) || ((iVar2 == 8 || (iVar2 == 10)))) {
      s1st_170DC(0x60634a0);
    }
    s1st_15650();
    iVar2 = (int)(short)((short)iVar2 + 1);
    if (0xb < iVar2) {
      s1st_15650();
      return;
    }
  } while( true );
}

ORIG(0x06060620) void f_06060620(undefined1 param_1)
{
  undefined4 pipe_r0;
  undefined1 *puVar1;
  int iVar2;
  
  iVar2 = 0;
  puVar1 = (undefined1 *)0x6064cd4;
  do {
    *puVar1 = 0xcc;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 0x10);
  switch(param_1) {
  case 0:
    (*(volatile u8 *)0x06064CD4) = 0xe8;
    (*(volatile u8 *)0x06064CD5) = 0xec;
    (*(volatile u8 *)0x06064CD8) = 0xf8;
    (*(volatile u8 *)0x06064CD9) = 0xfc;
    (*(volatile u16 *)0x06064CCC) = 0x539;
    (*(volatile u16 *)0x06064CCA) = 0x276;
    break;
  case 1:
  case 7:
switchD_06060646_caseD_1:
    (*(volatile u8 *)0x06064CD4) = 0xc0;
    (*(volatile u8 *)0x06064CD5) = 0xc4;
    (*(volatile u8 *)0x06064CD8) = 0xd0;
    (*(volatile u8 *)0x06064CD9) = 0xd4;
    (*(volatile u16 *)0x06064CCC) = 0x481;
    (*(volatile u16 *)0x06064CCA) = 0x400;
    break;
  case 2:
  case 4:
    (*(volatile u8 *)0x06064CDC) = 0xe0;
    (*(volatile u16 *)0x06064CC8) = 0;
    (*(volatile u16 *)0x06064CCC) = 0x200;
    (*(volatile u16 *)0x06064CCA) = 0x200;
    (*(volatile u16 *)0x06064CCE) = 0x400;
    goto switchD_06060646_default;
  case 3:
  case 5:
    (*(volatile u8 *)0x06064CDD) = 0xe4;
    (*(volatile u16 *)0x06064CC8) = 0x200;
    (*(volatile u16 *)0x06064CCC) = 0x200;
    (*(volatile u16 *)0x06064CCA) = 0x400;
    (*(volatile u16 *)0x06064CCE) = 0x400;
    goto switchD_06060646_default;
  case 6:
    iVar2 = x002_flag_test(0x863);
    if (iVar2 != 0) goto switchD_06060646_caseD_1;
    (*(volatile u8 *)0x06064CD4) = 0xe8;
    (*(volatile u8 *)0x06064CD5) = 0xec;
    (*(volatile u8 *)0x06064CD8) = 0xf8;
    (*(volatile u8 *)0x06064CD9) = 0xfc;
    (*(volatile u16 *)0x06064CCC) = 0x539;
    (*(volatile u16 *)0x06064CCA) = 0x276;
    break;
  default:
    goto switchD_06060646_default;
  }
  (*(volatile u16 *)0x06064CC8) = 0;
  (*(volatile u16 *)0x06064CCE) = 0x800;
switchD_06060646_default:
  pipe_r0 = ((s32 (*)())s1st_0CE84)(0x6064cd4);
  return;
}

ORIG(0x060607F8) void f_060607F8(void)
{
  undefined4 uVar1;
  
  (*(char *volatile *)0x0606591C) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x0606591C) & 2U) == 0) || (((int)*(*(char *volatile *)0x0606591C) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06065914) = 0x29210c;
    (*(volatile u16 *)0x06065910) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06065914) = 0x60a000c;
    (*(volatile u16 *)0x06065910) = (*(volatile s16 *)0x060A0008);
  }
  f_060612DC();
  f_0606135C(0x6063648);
  f_060619A0();
  uVar1 = f_06061EF8();
  (*(volatile u8 *)0x06065918) = 0xff;
  return;
}

ORIG(0x060608CC) void f_060608CC(int param_1,uint param_2,ushort param_3)
{
  int iVar1;
  int *piVar2;
  ushort *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = 0;
  piVar2 = (int *)((*(volatile u32 *)0x06065914) + param_1 * 0x3c);
  do {
    iVar4 = *(int *)(*piVar2 + 0xc);
    iVar5 = 0;
    if (0 < iVar4) {
      puVar3 = (ushort *)(*(int *)(*piVar2 + 0x10) + 2);
      do {
        if (*puVar3 == param_2) {
          *puVar3 = param_3;
        }
        iVar5 = iVar5 + 1;
        puVar3 = puVar3 + 6;
      } while (iVar5 < iVar4);
    }
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar1 < 8);
  return;
}

ORIG(0x06060910) void f_06060910(void)
{
  if ((*(volatile s8 *)0x06065918) != -1) {
    if ((*(volatile s8 *)0x06065918) == '\x01') {
      (*(volatile s16 *)0x0606378C) = 0;
      (*(volatile s32 *)0x06063788) = 4;
      (*(volatile s8 *)0x06065918) = '\x02';
    }
    if ((*(volatile s32 *)0x06063788) == 0) {
      f_060608CC(0x118,(&(*(volatile u32 *)0x06063710))[(*(volatile s16 *)0x0606378C) * 2],
                 *(undefined4 *)((*(volatile s16 *)0x0606378C) * 8 + 0x6063718));
      f_060608CC(0x118,(&(*(volatile u32 *)0x0606374C))[(*(volatile s16 *)0x0606378C) * 2],
                 *(undefined4 *)((*(volatile s16 *)0x0606378C) * 8 + 0x6063754));
      (*(volatile s32 *)0x06063788) = 4;
      (*(volatile s16 *)0x0606378C) = (*(volatile s16 *)0x0606378C) + 1;
    }
    if ((5 < (*(volatile s16 *)0x0606378C)) && ((*(volatile s16 *)0x0606378C) = 0, (*(volatile s8 *)0x06065918) == '\0')) {
      (*(volatile s8 *)0x06065918) = -1;
    }
    if (0 < (*(volatile s32 *)0x06063788)) {
      (*(volatile s32 *)0x06063788) = (*(volatile s32 *)0x06063788) + -1;
    }
  }
  return;
}

ORIG(0x06062A4C) void f_06062A4C(void)
{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  ushort uVar7;
  uint uVar6;
  int iVar8;
  
  iVar8 = 0;
  do {
    uVar4 = 0;
    do {
      if (iVar8 == 0) {
        uVar3 = uVar4;
        if ((int)uVar4 < 0) {
          uVar3 = uVar4 + 3;
        }
        uVar3 = ((int)uVar3 >> 2) + 7;
        if (0x1f < (int)uVar3) {
          uVar3 = 0x1f;
        }
        uVar2 = uVar4 & 1;
        if (uVar2 == 0) {
          uVar3 = uVar3 - 2;
        }
        uVar6 = uVar4;
        if ((int)uVar4 < 0) {
          uVar6 = uVar4 + 3;
        }
        iVar5 = ((int)uVar6 >> 2) + 3;
        if (0x1f < iVar5) {
          iVar5 = 0x1f;
        }
        uVar7 = (ushort)iVar5;
        if (uVar2 == 0) {
          uVar7 = uVar7 - 2;
        }
        uVar6 = uVar4;
        if ((int)uVar4 < 0) {
          uVar6 = uVar4 + 3;
        }
        uVar6 = ((int)uVar6 >> 2) + 6;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        if (uVar2 == 0) {
          uVar6 = uVar6 - 2;
        }
        uVar7 = (ushort)((uVar3 & 0x1f) << 10) | (ushort)((uVar6 & 0x1f) << 5) | uVar7 & 0x1f |
                0x8000;
      }
      else {
        uVar3 = uVar4;
        if ((int)uVar4 < 0) {
          uVar3 = 0;
        }
        uVar2 = (int)(((uVar3 & 0x80000000) != 0) + uVar3) >> 1;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        uVar6 = uVar2;
        if ((uVar3 & 1) == 0) {
          uVar6 = uVar2 - 8;
          uVar2 = uVar2 - 6;
        }
        if (((((int)uVar3 < 0x46) || (((int)uVar3 < 0x50 && ((uVar3 & 3) != 0)))) ||
            (((int)uVar3 < 100 && ((uVar3 & 1) != 0)))) ||
           (bVar1 = -1 < (int)uVar6, (uVar3 & 3) == 0)) {
          uVar2 = 0;
          uVar6 = 0;
          bVar1 = true;
        }
        if (!bVar1) {
          uVar6 = 0;
        }
        if ((int)uVar2 < 0) {
          uVar2 = 0;
        }
        uVar3 = (uVar2 & 0x1f) << 10 | (uVar2 & 0x1f) << 5 | uVar6 & 0x1f | 0x8000;
        uVar7 = (ushort)uVar3;
        if (uVar3 == 0x8000) {
          uVar7 = 0;
        }
      }
      *(ushort *)(iVar8 * 0x100 + 0x6064d6cU + uVar4 * 2) = uVar7;
      uVar4 = uVar4 + 1;
    } while ((int)uVar4 < 0x80);
    iVar8 = iVar8 + 1;
  } while (iVar8 < 1);
  return;
}

ORIG(0x06062D70) void f_06062D70(void)
{
  (*(volatile u32 *)0x06064C98) = s1st_tex_addr(0x43);
  s1st_dsp_job_new(0x11,0x6064c40,FN(0x06062C44),1);
  s1st_dsp_job_chain(0x22,0x6064c68,0);
  (*(volatile u32 *)0x060657B0) = (*(volatile u32 *)0x06064C98);
  (*(volatile u32 *)0x060657AC) = s1st_tex_addr(0x42);
  (*(volatile u32 *)0x060657B4) = s1st_tex_addr(0x33);
  (*(volatile u32 *)0x060657B8) = 0x240;
  (*(volatile u32 *)0x060657BC) = 3;
  (*(volatile u32 *)0x060657C0) = 1;
  (*(volatile u32 *)0x060657C8) = (*(volatile u32 *)0x06064C98);
  (*(volatile u32 *)0x060657C4) = s1st_tex_addr(0x44);
  (*(volatile u32 *)0x060657CC) = s1st_tex_addr(0x34);
  (*(volatile u32 *)0x060657D0) = 0x240;
  (*(volatile u32 *)0x060657D4) = 3;
  (*(volatile u32 *)0x060657D8) = 1;
  s1st_dsp_job_chain(0x33,0x60657ac,0);
  s1st_dsp_job_chain(0x33,0x60657c4,0);
  f_06062A4C();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define f_0606032C ((s32 (*)())FN(0x0606032C))
#undef f_0605FCCC
void f_0605E814(void);
void f_0605EF20(void);
void f_0605F308(void);
void f_0605FCCC(void);

ORIG(0x0605E814) void f_0605E814(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,060701D4=0,060701B0=0,060701A4=0,0607015C=0,060701F8=0,060701BC=0,06070198=0,0607018C=0,060700C0=0,060700E4=0,06070000=0,06014090=0 --nargs 060701E0=2,06070150=1,060701D4=2,060701B0=2,060701A4=3,0607015C=3,060701F8=2,060701BC=1,06070198=1,0607018C=3,060700C0=1,060700E4=2,06070000=1 */
  /* cutscene: its X022 exports are stubbed (actor lookup answers a scratch address), so the grid runs the whole sequence and compares each call's arguments */
  int iVar1;
  int a0;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x2fd);
  if (iVar1 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x9a9;
  }
  else {
    iVar1 = x002_flag_test(0x2fe);
    if (iVar1 == 1) {
      (*(volatile u32 *)0x06023B04) = 0x9a8;
    }
    else {
      iVar1 = x002_flag_test(0x2ff);
      if (iVar1 == 1) {
        (*(volatile u32 *)0x06023B04) = 0x9a7;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x9a6;
      }
    }
  }
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0xf00000,0x2400000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0xf00000,0x2700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x16,0xf00000,0x2700000);
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x1100000,0x2700000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x14,0x16);
  x022_wait(10);
  x022_portrait_preload(0x16);
  iVar1 = x002_flag_test(0x2fd);
  if (iVar1 == 1) {
    s1st_sound_cmd(0x22e);
    x022_actor_hop(0x16,1);
    x022_wait(10);
    s1st_sound_cmd(0x218);
  }
  else {
    x022_actor_boing(0x16,2);
    x022_wait(10);
  }
  x022_say(0x16,0x80);
  x022_wait(10);
  iVar1 = x002_flag_test(0x2fd);
  if (iVar1 == 1) {
    x022_actor_boing(0x14,3);
    x022_wait(10);
  }
  else {
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
  }
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0xf00000,0x2700000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  a0 = 0x2ff;
  iVar1 = x002_flag_test(0x2ff);
  if (iVar1 != 0) {
    a0 = 0x2fe;
    iVar1 = x002_flag_test(0x2fe);
    if (iVar1 != 0) {
      a0 = 0x2fd;
      iVar1 = x002_flag_test(0x2fd);
      if (iVar1 != 0) goto LAB_0605ea72;
    }
  }
  x002_flag_set(a0);
LAB_0605ea72:
  x002_cutscene_end();
  return;
}

ORIG(0x0605EF20) void f_0605EF20(void)
{
  /* funcdiff: --stub 0607009C=0xffffffff,060700E4=0,06014090=0 --nargs 0607009C=2,060700E4=2 */
  /* cutscene: the say and give-item exports are stubbed, so the grid runs the whole sequence and compares each call's arguments (the item call answers -1: inventory full) */
  int iVar1;
  int a0;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x862);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9af;
    a0 = 0x8b4;
  }
  else {
    iVar1 = x002_flag_test(0x864);
    a0 = 0x46;
    if (iVar1 == 0) {
      iVar1 = x022_give_item_force(0xf0,0);
      if (iVar1 == -1) {
        (*(volatile u32 *)0x06023B04) = 0x9b9;
        x022_say(-1,0x80);
        s1st_sound_cmd(0x108);
        x022_say(0x8b4,0x80);
        x002_depot_add(0xf0);
      }
      x002_flag_set(0x864);
      goto LAB_0605efaa;
    }
    (*(volatile u32 *)0x06023B04) = 0x9b4;
  }
  x022_say(a0,0x80);
LAB_0605efaa:
  x002_cutscene_end();
  return;
}

ORIG(0x0605F308) void f_0605F308(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,060701D4=0,060701B0=0,060701A4=0,0607015C=0,06070210=0,060701F8=0,060701BC=0,06070198=0,0607018C=0,0607024C=0,060700E4=0,06070000=0,06014090=0 --nargs 060701E0=2,06070150=1,060701D4=2,060701B0=2,060701A4=3,0607015C=3,06070210=2,060701F8=2,060701BC=1,06070198=1,0607018C=3,0607024C=2,060700E4=2,06070000=1 */
  /* cutscene: its X022 exports are stubbed (actor lookup answers a scratch address), so the grid runs the whole sequence and compares each call's arguments */
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x97a;
  x022_camera_follow(0x14,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1900000,0x5700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_pos(0x46,0x1900000,0x5700000);
  x022_actor_set_pos(0x15,0x1900000,0x5700000);
  x022_actor_set_pos(0x17,0x1900000,0x5700000);
  x022_actor_set_pos(0x16,0x1900000,0x5700000);
  x022_actor_set_speed(0x46,0x20000,0x10000);
  x022_actor_set_speed(0x15,0x20000,0x10000);
  x022_actor_set_speed(0x17,0x20000,0x10000);
  x022_actor_set_speed(0x16,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1900000,0x5900000);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x1b00000,0x5700000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x1900000,0x5500000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x1700000,0x5800000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x1700000,0x5600000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0x46,1);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_anim(0x15,1);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x46,-0x4000);
  x022_actor_turn_to(0x17,0);
  x022_actor_turn_to(0x15,0x5000);
  x022_actor_turn_to(0x16,0x3000);
  x022_wait(10);
  x022_actor_turn_to(0x14,0);
  x022_actor_turn_to(0x46,0x4000);
  x022_actor_turn_to(0x15,-0x4000);
  x022_actor_turn_to(0x17,-0x8000);
  x022_actor_turn_to(0x16,-0x4000);
  x022_wait(10);
  x022_actor_turn_to(0x14,0x4000);
  x022_actor_turn_to(0x46,-0x8000);
  x022_actor_turn_to(0x15,0);
  x022_actor_turn_to(0x17,-0x4000);
  x022_actor_turn_to(0x16,-0x8000);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x4000);
  x022_actor_turn_to(0x46,0);
  x022_actor_turn_to(0x15,-0x8000);
  x022_actor_turn_to(0x17,0x4000);
  x022_actor_turn_to(0x16,0);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x46,-0x4000);
  x022_actor_turn_to(0x15,0x5000);
  x022_actor_turn_to(0x17,0);
  x022_actor_turn_to(0x16,0x3000);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(0x16,2);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x17);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  x022_actor_turn_toward(0x46,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x46,3);
  x022_actor_wait_anim(0x46);
  x022_wait(10);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x1d);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x46,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x17,2);
  x022_actor_boing(0x16,2);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x20);
  x022_actor_turn_toward(0x15,0x20);
  x022_actor_turn_toward(0x46,0x20);
  x022_actor_turn_toward(0x17,0x20);
  x022_actor_turn_toward(0x16,0x20);
  x022_wait(10);
  iVar1 = x022_actor_get(0x47);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_set_anim(0x20,1);
  iVar1 = x022_actor_get(0x20);
  *(undefined1 *)(iVar1 + 0x5d) = 3;
  x022_actor_set_pos(0x20,0x1b00000,0x5f00000);
  x022_actor_turn_to(0x20,-0x8000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  x022_wait(0x32);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x46);
  x022_actor_turn_toward(0x15,0x46);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x20);
  x022_actor_turn_toward(0x15,0x20);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x1b00000,0x5f00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_toward(0x20,0x46);
  x022_wait(10);
  x022_actor_boing(0x20,3);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x46);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  x022_actor_set_anim(0x46,4);
  x022_actor_wait_anim(0x46);
  x022_wait(10);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x20);
  x022_actor_turn_toward(0x16,0x20);
  x022_wait(10);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x20);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x46,3);
  x022_actor_wait_anim(0x46);
  x022_wait(10);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_turn_toward(0x46,0x14);
  x022_actor_turn_toward(0x14,0x46);
  x022_wait(0x14);
  x022_actor_turn_toward(0x46,0x20);
  x022_actor_turn_toward(0x14,0x20);
  x022_wait(10);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_turn_to(0x20,0);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  x022_actor_set_anim(0x46,3);
  x022_actor_wait_anim(0x46);
  x022_wait(10);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,3);
  x022_wait(10);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(0x16,2);
  x022_wait(10);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,3);
  x022_wait(10);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x1b00000,0x5d00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(5);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x16,1);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x20);
  x022_actor_turn_toward(0x15,0x20);
  x022_actor_turn_toward(0x16,0x20);
  x022_actor_turn_toward(0x17,0x20);
  x022_wait(10);
  x022_actor_set_anim(0x46,3);
  x022_actor_wait_anim(0x46);
  x022_wait(10);
  x022_say(0x46,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x46,-0x4000);
  x022_actor_turn_to(0x15,0);
  x022_actor_turn_to(0x17,0x5000);
  x022_actor_turn_to(0x16,0x3000);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x46,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x16,2);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  s1st_sound_cmd(0xf0);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1900000,0x5900000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x1900000,0x5900000);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x1900000,0x5900000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x1900000,0x5900000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x1900000,0x5900000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x46,0x10000000,0x10000000);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  x022_wait(10);
  x002_play_scene_music();
  x002_flag_set(0x862);
  return;
}

ORIG(0x0605FCCC) void f_0605FCCC(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,060701B0=0,060701A4=0,0607015C=0,06070210=0,060701F8=0,060701BC=0,06070198=0,0607018C=0,0607024C=0,06070288=0,060700E4=0,06070000=0,06014090=0,06061708=0,06061780=0,06061670=0x060E0000,06061838=0,06060238=0,060607D0=0,0606032C=0,0603CAB0=0 --nargs 060701E0=2,06070150=1,060701B0=2,060701A4=3,0607015C=3,06070210=2,060701F8=2,060701BC=1,06070198=1,0607018C=3,0607024C=2,06070288=0,060700E4=2,06070000=1,06061708=2,06061780=1,06061670=1,06061838=3,06060238=0,060607D0=1,0606032C=0,0603CAB0=2 */
  /* cutscene: its X022 exports and the in-file helpers are stubbed (lookups answer a scratch address), so the grid runs the whole sequence and compares each call's arguments */
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x99e;
  x022_camera_follow(0x14,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_actor_turn_toward(0x20,0x14);
  f_06061708(0xe8,0x6062eb4);
  f_06061780(0xe8);
  iVar1 = f_06061670(0xe8);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x002_flag_set(0x202);
  x022_actor_set_pos(0x45,0x10000000,0x10000000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1b00000,0x5700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0);
  x022_wait(10);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x1b00000,0x5d00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x1c00000,0x5f00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_to(0x20,0);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  s1st_sound_cmd(0x108);
  x022_say(-1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x1b00000,0x5a00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_toward(0x14,0x20);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x14);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_camera_follow(0x20,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x2300000,0x5700000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_toward(0x14,0x20);
  x022_actor_turn_to(0x20,0x4000);
  x022_wait(0x14);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  s1st_sound_cmd(0x216);
  x022_wait(10);
  s1st_task_add(FN(0x06060910),0x100);
  (*(volatile u8 *)0x06065918) = 1;
  s1st_sound_cmd(0x21d);
  x022_say(-1,0x80);
  x022_wait(10);
  (*(volatile u8 *)0x06065918) = 0;
  x005_camera_shake(0x30000,1);
  s1st_sound_cmd(0x21f);
  x022_wait(10);
  f_06061708(0x11b,0x6062e24);
  f_06061708(0x11c,0x6062e24);
  f_06061708(0x129,0x6062e24);
  f_06060238();
  f_060607D0(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_wait(0xf0);
  f_06061780(0x129);
  f_06061838(0x11b,0x10000000,0x10000000);
  f_06061838(0x11c,0x10000000,0x10000000);
  f_06061838(0x129,0x10000000,0x10000000);
  f_0606032C();
  x005_camera_shake(0,0);
  s1st_sound_cmd(0x220);
  (*(volatile u8 *)0x06065918) = 0;
  x022_actor_turn_toward(0x20,0x14);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_set_speed(0x20,0x80000,0x40000);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x2100000,0x4d00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_to(0x20,-0x8000);
  x022_wait(10);
  x022_actor_boing(0x20,3);
  x022_wait(10);
  f_06061708(0x1ce,0x6062f98);
  f_06061780(0x1ce);
  iVar1 = x022_actor_get(0x20);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x2300000,0x4d00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x20);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_boing(0x20,3);
  x022_wait(10);
  f_06061708(0x1cd,0x6062f98);
  f_06061780(0x1cd);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x2c00000,0x4e00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x2c00000,0x6000000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x3300000,0x6000000);
  x022_wait(0x14);
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  s1st_task_remove(FN(0x06060910));
  x002_flag_set(0x201);
  x002_flag_set(0x863);
  return;
}

