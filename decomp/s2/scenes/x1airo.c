/* X1AIRO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_06060428 ((s32 (*)())FN(0x06060428))
#define f_060604C0 ((s32 (*)())FN(0x060604C0))
#define f_06060538 ((s32 (*)())FN(0x06060538))
void f_0605E06C(void);
void f_0605E0F4(void);
void f_0605E200(void);
void f_0605E26C(void);
void f_0605E2D8(void);
void f_0605E344(void);
void f_0605E3F0(void);
void f_0605E49C(void);
void f_0605E548(int param_1);
void f_0605E5A8(void);
void f_0605E66C(void);
void f_0605E730(void);
void f_0605E7F4(void);
void f_0605E8B8(void);
void f_0605E97C(void);
void f_0605EA40(void);
void f_0605EB04(void);
void f_0605EBC8(void);
void f_0605EC8C(void);
void f_0605ED50(void);
void f_0605EDF8(void);
undefined4 f_0605EEA0(void);
void f_0605EF24(void);
void f_0605F27C(void);
void f_0605F2D8(void);
void f_0605F520(void);
void f_06060B08(void);
void f_06060DF8(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,0x14);
  (*(volatile u32 *)0x06023B04) = 0x971;
  x022_say(0x42,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x42,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0F4) void f_0605E0F4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x8f1);
  if (iVar1 != 1) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actor_turn_toward(0x44,0x14);
    (*(volatile u32 *)0x06023B04) = 0x977;
    x022_say(0x44,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x979;
      x022_say(0x44,0x80);
      iVar1 = x022_give_item_force(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_5),0);
      if (iVar1 == -1) {
        (*(volatile u32 *)0x06023B04) = 0x988;
        x022_say(-1,0x80);
        s1st_sound_cmd(0x108);
        (*(volatile u32 *)0x06023B04) = 0x986;
        x022_say(0x44,0x80);
        x002_depot_add(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_5));
      }
      (*(volatile u32 *)0x06023B04) = 0x97a;
      x022_say(0x44,0x80);
      x002_flag_set(0x8f1);
      x002_flag_set(0x140);
    }
    else {
      x022_say(0x44,0x80);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E200) void f_0605E200(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = s1st_rand_n(3);
  x022_actor_turn_toward(0x47,0x14);
  (*(volatile u32 *)0x06023B04) = (int)(short)iVar1 + 0x97d;
  x022_say(0x47,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E26C) void f_0605E26C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = s1st_rand_n(3);
  x022_actor_turn_toward(0x48,0x14);
  (*(volatile u32 *)0x06023B04) = (int)(short)iVar1 + 0x97d;
  x022_say(0x48,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2D8) void f_0605E2D8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = s1st_rand_n(3);
  x022_actor_turn_toward(0x49,0x14);
  (*(volatile u32 *)0x06023B04) = (int)(short)iVar1 + 0x97d;
  x022_say(0x49,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E344) void f_0605E344(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = s1st_rand_n(3);
  x022_actor_turn_toward(0x4a,0x14);
  (*(volatile u32 *)0x06023B04) = (int)(short)iVar1 + 0x980;
  x022_say(0x4a,0x80);
  iVar1 = x002_flag_test(0x200);
  if (iVar1 == 0) {
    f_0605E548(0x4a);
    x002_flag_set(0x200);
  }
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 1) {
    x022_actor_turn_to(0x4a,0x4000);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3F0) void f_0605E3F0(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = s1st_rand_n(3);
  x022_actor_turn_toward(0x4b,0x14);
  (*(volatile u32 *)0x06023B04) = (int)(short)iVar1 + 0x980;
  x022_say(0x4b,0x80);
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    f_0605E548(0x4b);
    x002_flag_set(0x201);
  }
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 1) {
    x022_actor_turn_to(0x4b,0);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E49C) void f_0605E49C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = s1st_rand_n(3);
  x022_actor_turn_toward(0x4c,0x14);
  (*(volatile u32 *)0x06023B04) = (int)(short)iVar1 + 0x980;
  x022_say(0x4c,0x80);
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    f_0605E548(0x4c);
    x002_flag_set(0x202);
  }
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 1) {
    x022_actor_turn_to(0x4c,-0x4000);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E548) void f_0605E548(int param_1)
{
  int iVar1;
  int *piVar2;
  
  iVar1 = 0;
  piVar2 = (int *)0x60645f0;
  do {
    if (*piVar2 == 0) break;
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar1 < 3);
  if (iVar1 == 0) {
    x022_actor_run_script_tgt(param_1,0x14,0x606271c);
    (*(volatile u32 *)0x060645F0) = param_1;
  }
  else {
    x022_actor_run_script_tgt(param_1,*(int *)(iVar1 * 4 + 0x60645ec),0x606271c);
    *(int *)(iVar1 * 4 + 0x60645f0) = param_1;
  }
  return;
}

ORIG(0x0605E5A8) void f_0605E5A8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060604C0(0x145,0x6062fa8);
  f_06060538(0x145);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3500000,0x6700000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E66C) void f_0605E66C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  f_060604C0(0x14a,0x6062fa8);
  f_06060538(0x14a);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0xfe0000,0x52c0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E730) void f_0605E730(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060604C0(0x146,0x6062fa8);
  f_06060538(0x146);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2b00000,0x6900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7F4) void f_0605E7F4(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060604C0(0x148,0x6062fa8);
  f_06060538(0x148);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1d00000,0x4f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8B8) void f_0605E8B8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060604C0(0x147,0x6062fa8);
  f_06060538(0x147);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2500000,0x4f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E97C) void f_0605E97C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060604C0(0x149,0x6062fa8);
  f_06060538(0x149);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2100000,0x4700000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA40) void f_0605EA40(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_060604C0(0x14c,0x6062fa8);
  f_06060538(0x14c);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1d00000,0x6f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB04) void f_0605EB04(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_060604C0(0x14b,0x6062fa8);
  f_06060538(0x14b);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0xb00000,0x6100000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EBC8) void f_0605EBC8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060604C0(0x142,0x6062fa8);
  f_06060538(0x142);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3500000,0x5900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC8C) void f_0605EC8C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060604C0(0x144,0x6062fa8);
  f_06060538(0x144);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3700000,0x5300000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED50) void f_0605ED50(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20b);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060604C0(0x15c,0x6062f48);
    f_060604C0(0x15b,0x6062fa8);
    f_06060538(0x15b);
    iVar1 = f_06060428(0x15c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_06060428(0x15b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x20b);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EDF8) void f_0605EDF8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20b);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_060604C0(0x15c,0x6062fa8);
    f_060604C0(0x15b,0x6062f48);
    f_06060538(0x15b);
    iVar1 = f_06060428(0x15c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_06060428(0x15b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x20b);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EEA0) undefined4 f_0605EEA0(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x060645F0) = 0;
  (*(volatile u32 *)0x060645F4) = 0;
  (*(volatile u32 *)0x060645F8) = 0;
  x002_cutscene_begin();
  x022_actor_set_pos(0xe,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0x8f0);
  if (iVar1 == 0) {
    f_0605EF24();
    x002_flag_set(0x8f0);
  }
  else {
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
    x022_actor_set_pos(0x4d,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EF24) void f_0605EF24(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x022_actor_set_pos(0x14,0x3d00000,0x6100000);
  x022_actor_set_pos(0x15,0x3d00000,0x6100000);
  x022_actor_set_pos(0x4d,0x3d00000,0x6100000);
  iVar2 = x022_actor_get(0x15);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x4d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_turn_to(0x14,-0x4000);
  x022_actor_turn_to(0x15,-0x4000);
  x022_actor_turn_to(0x4d,-0x4000);
  x022_camera_move(0xb20000,-1,0x76c0000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  x022_camera_set_speed(0x40000,0x20000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  (*(s16 *volatile *)0x0603CA80)[10] = 0x71c;
  x022_camera_follow(0x14,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  x022_camera_wait();
  x022_wait(0x50);
  x022_actor_set_speed(0x15,0x40000,0x20000);
  x022_actor_set_speed(0x4d,0x40000,0x20000);
  iVar2 = x022_actor_get(0x15);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x4d);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x15,0x3b00000,0x6300000);
  iVar2 = x022_actor_get(0x4d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x4d,2);
  x022_actor_walk_to(0x4d,0x3b00000,0x5f00000);
  x022_actor_wait_move(0x4d);
  x022_actor_set_anim(0x4d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x4d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_set_anim(0x15,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  iVar2 = x002_flag_test(0x412);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x966;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x967;
  }
  x022_say(0x15,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x968;
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_boing(0x4d,2);
  x022_wait(0x14);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x15,0x3d00000,0x6100000);
  iVar2 = x022_actor_get(0x4d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x4d,2);
  x022_actor_walk_to(0x4d,0x3d00000,0x6100000);
  x022_actor_wait_move(0x4d);
  x022_actor_set_anim(0x4d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x4d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x4d,0x10000000,0x10000000);
  return;
}

ORIG(0x0605F27C) void f_0605F27C(void)
{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = x002_flag_test(0x831);
  if ((iVar1 != 0) && (iVar1 = x002_flag_test(0x8f2), iVar1 != 1)) {
    iVar1 = x002_flag_test(0x280);
    iVar2 = 0;
    if (iVar1 != 1) {
      piVar3 = (int *)0x60645f0;
      do {
        if (*piVar3 == 0) break;
        iVar2 = iVar2 + 1;
        piVar3 = piVar3 + 1;
      } while (iVar2 < 3);
      if (iVar2 == 3) {
        f_0605F2D8();
      }
    }
  }
  return;
}

ORIG(0x0605F2D8) void f_0605F2D8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0,0x3c);
  x022_actor_run_script(0x4a,0x6062428);
  x022_actor_run_script(0x4b,0x6062428);
  x022_actor_run_script(0x4c,0x6062428);
  x022_actor_boing(0x4a,3);
  x022_actor_boing(0x4b,3);
  x022_actor_boing(0x4c,3);
  x022_wait(0x14);
  x022_actor_balloon(0x4a,0);
  x022_actor_balloon(0x4b,0);
  x022_actor_balloon(0x4c,0);
  x022_wait(0x1e);
  x022_actor_walk_to(0x4a,0x1700000,0x6900000);
  x022_actor_walk_to(0x4b,0x1700000,0x6900000);
  x022_actor_walk_to(0x4c,0x1700000,0x6900000);
  x022_actor_wait_move(0x4a);
  x022_actor_wait_move(0x4b);
  x022_actor_wait_move(0x4c);
  x022_actor_set_speed(0x4a,0xa0000,0x50000);
  x022_actor_set_speed(0x4b,0xa0000,0x50000);
  x022_actor_set_speed(0x4c,0xa0000,0x50000);
  x022_actor_walk_to(0x4a,0x1500000,0x7300000);
  x022_actor_walk_to(0x4b,0x1700000,0x7100000);
  x022_actor_walk_to(0x4c,0x1900000,0x7300000);
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x4a,3);
  x022_actor_hop(0x4b,3);
  x022_actor_hop(0x4c,3);
  iVar1 = x022_actor_get(0x4a);
  *(dword *)(iVar1 + 0x2c) = 0xffec0000;
  iVar1 = x022_actor_get(0x4b);
  *(dword *)(iVar1 + 0x2c) = 0xffec0000;
  iVar1 = x022_actor_get(0x4c);
  *(dword *)(iVar1 + 0x2c) = 0xffec0000;
  x022_wait(0x28);
  x022_actor_turn_to(0x4a,0x4000);
  x022_actor_turn_to(0x4b,0);
  x022_actor_turn_to(0x4c,-0x4000);
  x022_wait(10);
  x022_actor_run_script(0x4a,0x6061c54);
  x022_actor_run_script(0x4b,0x6061c54);
  x022_actor_run_script(0x4c,0x6061c54);
  iVar1 = x022_actor_get(0x4a);
  *(undefined1 *)(iVar1 + 0x61) = 1;
  iVar1 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar1 + 0x61) = 1;
  iVar1 = x022_actor_get(0x4c);
  *(undefined1 *)(iVar1 + 0x61) = 1;
  (*(volatile u8 *)0x060B8E4B) = 0x31;
  x002_flag_set(0x280);
  x022_actor_set_pos(0xe,0x1700000,0x7300000);
  iVar1 = x022_actor_get(0xe);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0xe);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_actor_get(0xe);
  *(dword *)(iVar1 + 0x18) = 0x1e0000;
  x022_actor_run_script(0xe,0x6062db8);
  x022_actor_wait_script(0xe);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F520) void f_0605F520(void)
{
  int iVar1;
  undefined4 *puVar2;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0x14);
  x022_actor_walk_to(0xe,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0xe,3);
  x022_actor_wait_move(0xe);
  x022_wait(0x14);
  x022_actor_set_pos(0xe,0x10000000,0x10000000);
  x002_flag_set(0x8f2);
  iVar1 = x022_give_item_force(0xe1,0);
  if (iVar1 == -1) {
    (*(volatile u32 *)0x06023B04) = 0x987;
    x022_say(-1,0x80);
    s1st_sound_cmd(0x108);
    (*(volatile u32 *)0x06023B04) = 0x985;
    x022_say(0x8b4,0x80);
    x002_depot_add(0xe1);
  }
  iVar1 = 0;
  puVar2 = (undefined4 *)0x60645f0;
  do {
    *puVar2 = 0;
    iVar1 = iVar1 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar1 < 3);
  x002_flag_clear(0x200);
  x002_flag_clear(0x201);
  x002_flag_clear(0x202);
  x002_cutscene_end();
  return;
}

ORIG(0x06060B08) void f_06060B08(void)
{
  uint uVar1;
  uint uVar2;
  int iVar3;
  ushort uVar6;
  uint uVar4;
  uint uVar5;
  int iVar7;
  
  iVar7 = 0;
  do {
    uVar2 = 0;
    do {
      if (iVar7 == 0) {
        uVar1 = uVar2;
        if ((int)uVar2 < 0) {
          uVar1 = uVar2 + 3;
        }
        uVar1 = ((int)uVar1 >> 2) + 0xb;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar4 = uVar2 & 1;
        if (uVar4 == 0) {
          uVar1 = uVar1 - 2;
        }
        uVar5 = uVar2;
        if ((int)uVar2 < 0) {
          uVar5 = uVar2 + 3;
        }
        iVar3 = ((int)uVar5 >> 2) + 3;
        if (0x1f < iVar3) {
          iVar3 = 0x1f;
        }
        uVar6 = (ushort)iVar3;
        if (uVar4 == 0) {
          uVar6 = uVar6 - 2;
        }
        uVar5 = uVar2;
        if ((int)uVar2 < 0) {
          uVar5 = uVar2 + 3;
        }
        uVar5 = ((int)uVar5 >> 2) + 6;
        if (0x1f < (int)uVar5) {
          uVar5 = 0x1f;
        }
        if (uVar4 == 0) {
          uVar5 = uVar5 - 2;
        }
        uVar6 = (ushort)((uVar1 & 0x1f) << 10) | (ushort)((uVar5 & 0x1f) << 5) | uVar6 & 0x1f |
                0x8000;
      }
      else {
        uVar1 = uVar2;
        if ((int)uVar2 < 0) {
          uVar1 = 0;
        }
        uVar4 = (int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        uVar5 = uVar4;
        if ((uVar1 & 1) == 0) {
          uVar5 = uVar4 - 8;
          uVar4 = uVar4 - 6;
        }
        if ((int)uVar5 < 0) {
          uVar5 = 0;
        }
        if ((int)uVar4 < 0) {
          uVar4 = 0;
        }
        uVar1 = (uVar4 & 0x1f) << 10 | (uVar4 & 0x1f) << 5 | uVar5 & 0x1f | 0x8000;
        uVar6 = (ushort)uVar1;
        if (uVar1 == 0x8000) {
          uVar6 = 0;
        }
      }
      *(ushort *)(iVar7 * 0x100 + 0x60633b4U + uVar2 * 2) = uVar6;
      uVar2 = uVar2 + 1;
    } while ((int)uVar2 < 0x80);
    iVar7 = iVar7 + 1;
  } while (iVar7 < 2);
  return;
}

ORIG(0x06060DF8) void f_06060DF8(void)
{
  int iVar1;
  uint uVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063060) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  s1st_dsp_job_new(0x11,0x6063008,FN(0x06060CCC),1);
  s1st_dsp_job_chain(0x22,0x6063030,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060630C4) = s1st_vdp1_slot_alloc(iVar1,0x30,0xc,1,0,0x10);
  s1st_dsp_job_chain(0x11,0x606306c,FN(0x06060CCC));
  s1st_dsp_job_chain(0x22,0x6063094,0);
  f_06060B08();
  (*(volatile u32 *)0x060644B8) = (*(volatile u32 *)0x06063060);
  (*(volatile u32 *)0x060644B4) = s1st_tex_addr(0x37);
  (*(volatile u32 *)0x060644BC) = s1st_tex_addr(0x1e);
  (*(volatile u32 *)0x060644C0) = 0x240;
  (*(volatile u32 *)0x060644C4) = 3;
  (*(volatile u32 *)0x060644C8) = 1;
  (*(volatile u32 *)0x060644D0) = (*(volatile u32 *)0x060630C4);
  (*(volatile u32 *)0x060644CC) = s1st_tex_addr(0x38);
  (*(volatile u32 *)0x060644D4) = s1st_tex_addr(0x1f);
  (*(volatile u32 *)0x060644D4) = (*(volatile u32 *)0x060644D4) + 0x480;
  (*(volatile u32 *)0x060644D8) = 0x240;
  (*(volatile u32 *)0x060644DC) = 3;
  (*(volatile u32 *)0x060644E0) = 1;
  uVar2 = 0;
  iVar1 = 0;
  do {
    s1st_dsp_job_chain(0x33,iVar1 + 0x60644b4,0);
    uVar2 = uVar2 + 1;
    iVar1 = iVar1 + 0x18;
  } while (uVar2 < 2);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
void f_0605F65C(int param_1);

ORIG(0x0605F65C) void f_0605F65C(int param_1)
{
  int iVar1;

  /* cos(angle) / 720 (multiply-high then the >> 9 helper, plus 1 for a negative cosine) added to the halfword at +6, plus 0x16C */
  param_1 += 6;
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x0606333C));
  *(s16 *)param_1 = *(s16 *)param_1 + 0x16C + iVar1 / 720;
  (*(volatile s16 *)0x0606333C) = (*(volatile s16 *)0x0606333C) + 0x80;
  return;
}

