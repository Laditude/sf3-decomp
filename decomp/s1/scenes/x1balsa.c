/* X1BALSA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_060605D8 ((s32 (*)())FN(0x060605D8))
#define f_06060650 ((s32 (*)())FN(0x06060650))
void f_0605E0BC(void);
void f_0605E10C(void);
void f_0605E1C0(void);
void f_0605E274(void);
void f_0605E32C(void);
void f_0605E3E4(void);
void f_0605E4A0(void);
void f_0605E554(void);
void f_0605E60C(void);
void f_0605E6C4(void);
int f_0605E778(void);
void f_0605E7C0(void);
void f_0605E864(void);
void f_0605E908(void);
void f_0605E9C0(void);
void f_0605EA78(void);
undefined4 f_0605EAF0(void);
void f_0605EBA0(void);
void f_0605EECC(void);
int f_0605F1F0(void);
int f_0605F254(void);
int f_0605F2B8(void);
int f_0605F31C(void);
int f_0605F380(void);
int f_0605F3E4(void);
int f_0605F448(void);
void f_0605F4AC(void);
int f_0605F53C(void);
int f_0605F5A0(void);
void f_0605F5E4(void);
void f_0605F66C(void);
void f_0605F918(void);

ORIG(0x0605E0BC) void f_0605E0BC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x408);
  if ((iVar1 != 0) && (iVar1 = x002_flag_test(0x402), iVar1 != 0)) {
    iVar1 = x002_flag_test(0x403);
    if (iVar1 == 0) {
      f_0605EECC();
      x002_flag_set(0x403);
      /* (BANK_SYNC, 13 Dec 2026, the owner's SY4) the Synchronology's switch after Obright joins (sync_cuts.h
       * S1_OBRIGHT): the cutscene over, a fade out before Synbios is under control; the move only names the switch
       * (BANK_TR_HOLD: S1 comes back at 58.2, the street door of the building under this roof, flag 0x403 set) */
      if (bank_cut_next(SYNC_CUT_S1_OBRIGHT)) {
        s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_fade_wait();
        bank_cut_move(255, 2);
      }
    }
  }
  return;
}

ORIG(0x0605E10C) void f_0605E10C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_060605D8(0x5c,0x6060c10);
  f_06060650(0x5c);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5580000,0x3700000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1C0) void f_0605E1C0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_060605D8(0x3a,0x6060c10);
  f_06060650(0x3a);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5800000,0x4d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E274) void f_0605E274(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  s1st_sound_cmd(0x234);
  f_060605D8(0x9b,0x6060c10);
  f_06060650(0x9b);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3100000,0x3c00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E32C) void f_0605E32C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0x10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_060605D8(0x119,0x6060c10);
  f_06060650(0x119);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2c00000,0x4100000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3E4) void f_0605E3E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c0;
  x022_say_keep(-1,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    x002_prefetch_exit(6);
    s1st_sound_cmd(0x20d);
    x022_wait(0xf);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2700000,0x3d00000);
    x022_actor_hop(0,2);
    x022_wait(0xf);
    iVar1 = x022_actor_get(0);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4A0) void f_0605E4A0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_060605D8(0x2f,0x6060c10);
  f_06060650(0x2f);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4100000,0x4800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E554) void f_0605E554(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_060605D8(0x97,0x6060c34);
  f_06060650(0x97);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3100000,0x2d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E60C) void f_0605E60C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  s1st_sound_cmd(0x234);
  f_060605D8(0xa2,0x6060c34);
  f_06060650(0xa2);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2c00000,0x2b00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6C4) void f_0605E6C4(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_060605D8(0x4a,0x6060c10);
  f_06060650(0x4a);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5600000,0x4100000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E778) int f_0605E778(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x236);
  (*(volatile u32 *)0x06023B04) = 0x9bf;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E7C0) void f_0605E7C0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x022_wait(0x1e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2a00000,0x4a00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E864) void f_0605E864(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_wait(0x1e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5b00000,0x2800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E908) void f_0605E908(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xd);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_060605D8(0x9f,0x6060c10);
  f_06060650(0x9f);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3d00000,0x2800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9C0) void f_0605E9C0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xe);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_060605D8(0xa0,0x6060c10);
  f_06060650(0xa0);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4700000,0x2a00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA78) void f_0605EA78(void)
{
  x002_cutscene_begin();
  x022_wait(4);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4200000,0x2100000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  (*(volatile u32 *)0x06023B04) = 0x97a;
  x022_say(1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAF0) undefined4 f_0605EAF0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x408);
  if (((iVar1 == 0) || (iVar1 = x002_flag_test(0x402), iVar1 == 0)) ||
     (iVar1 = x002_flag_test(0x403), iVar1 != 0)) {
    x022_actor_set_pos(5,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x407);
  if (iVar1 != 0) {
    iVar1 = x002_flag_test(0x408);
    if (iVar1 == 0) {
      f_0605F66C();
      x002_flag_set(0x408);
    }
  }
  iVar1 = x002_flag_test(0x400);
  if (iVar1 == 0) {
    f_0605EBA0();
    x002_flag_set(0x400);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0x10) {
    f_0605F918();
  }
  return 0;
}

ORIG(0x0605EBA0) void f_0605EBA0(void)
{
  undefined2 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6061280,0x278000);
  s1st_load_wait();
  x022_actors_add(0x6060f98);
  x022_portrait_preload(1);
  x022_portrait_preload(0x48);
  x022_portrait_preload(0);
  (*(volatile u32 *)0x06023B04) = 0x975;
  x022_camera_follow(0x48,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_actor_set_pos(1,0x4000000,0x1d00000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_set_speed(0x49,0x20000,0x10000);
  x022_actor_run_script(0x49,0x6060c58);
  x022_wait(0x1e);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x800;
  while( true ) {
    piVar2 = (int *)x022_actor_get(0x49);
    iVar3 = x022_actor_get(0x49);
    if (*(int *)(*piVar2 + *(short *)(iVar3 + 4) * 4) == 0x10) break;
    iVar3 = x022_actor_get(0);
    iVar4 = x022_actor_get(0x49);
    iVar6 = *(int *)(iVar3 + 0xc);
    iVar5 = *(int *)(iVar4 + 0xc);
    iVar3 = x022_actor_get(0x49);
    iVar4 = x022_actor_get(0);
    iVar3 = s1st_slAtan((int)(short)((uint)(*(int *)(iVar3 + 0x14) - *(int *)(iVar4 + 0x14)) >> 0x10
                                    ),(int)(short)((uint)(iVar6 - iVar5) >> 0x10));
    (*(s16 *volatile *)0x0603CA80)[1] = (short)iVar3 + 0x4000;
    x022_actor_turn_toward(0,0x49);
    x022_actor_turn_toward(1,0x49);
    x022_actor_turn_toward(0x48,0x49);
    x022_wait(1);
  }
  x022_actor_run_script(0x49,0x6060c58);
  x022_wait(0x1e);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x2000;
  puVar1[1] = 0x9000;
  x022_wait(0x5a);
  x022_actor_boing(0,2);
  x022_actor_boing(1,2);
  x022_say(1,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(0,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x48,4);
  x022_actor_wait_anim(0x48);
  x022_wait(0x14);
  x022_actor_turn_toward(1,0x48);
  x022_actor_turn_toward(0,0x48);
  x022_actor_turn_toward(0x48,1);
  x022_say(0x48,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0,0x2000);
  x022_wait(0x14);
  x022_actor_set_anim(0,4);
  x022_actor_wait_anim(0);
  x022_say(0,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(1,0);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_say(0x48,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(1,0x48);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_wait(0x14);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x4200000,0x1f00000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x4200000,0x1f00000);
  x022_actor_wait_move(0x48);
  x022_actor_set_anim(0x48,1);
  x022_actor_set_pos(0x48,0x10000000,0x10000000);
  x022_actor_set_pos(0x49,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EECC) void f_0605EECC(void)
{
  x002_cutscene_begin();
  x022_load_char_sprites(0x6061280,0x278000);
  s1st_load_wait();
  x022_actors_add(0x6060f98);
  x022_portrait_preload(0);
  x022_portrait_preload(5);
  x022_portrait_preload(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  (*(volatile u32 *)0x06023B04) = 0x99d;
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5900000,0x3700000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0,5);
  x022_say(5,0x80);
  x022_wait(0x14);
  x022_actor_set_pos(1,0x5900000,0x3700000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x5800000,0x3800000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_turn_toward(1,5);
  x022_actor_set_pos(0x48,0x58e0000,0x3800000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x5800000,0x3500000);
  x022_actor_wait_move(0x48);
  x022_actor_set_anim(0x48,1);
  x022_actor_turn_toward(0x48,5);
  x022_wait(0x14);
  x022_actor_boing(5,2);
  x022_say(5,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(0,1);
  x022_wait(0x14);
  x022_actor_turn_toward(0,5);
  x022_actor_turn_toward(1,5);
  x022_say(1,0x80);
  x022_actor_turn_toward(5,0x48);
  x022_wait(0x14);
  x022_actor_boing(1,2);
  x022_say(1,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(5,3);
  x022_actor_wait_anim(5);
  x022_say(5,0x80);
  x022_say(0,0x80);
  x022_portrait_preload(0x48);
  x022_wait(0x14);
  x022_actor_set_anim(5,4);
  x022_actor_wait_anim(5);
  x022_say(5,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_say(0x48,0x80);
  x022_wait(0x14);
  x022_actor_boing(5,2);
  x022_say(5,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(0,1);
  x022_wait(0x14);
  x022_actor_turn_toward(0,0x48);
  x022_actor_turn_toward(1,0x48);
  x022_say(1,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x48,1);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_wait(0x14);
  x022_actor_turn_toward(0x48,5);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_say(5,0x80);
  bank_s1_x022_join(5,1);
  x022_wait(0x14);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(0x48,3);
  x022_actor_set_anim(5,3);
  x022_actor_wait_anim(5);
  x022_say(5,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x5900000,0x3700000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x5900000,0x3700000);
  x022_actor_wait_move(0x48);
  x022_actor_set_anim(0x48,1);
  x022_actor_set_pos(0x48,0x10000000,0x10000000);
  x022_actor_set_anim(5,2);
  x022_actor_walk_to(5,0x5900000,0x3700000);
  x022_actor_wait_move(5);
  x022_actor_set_anim(5,1);
  x022_actor_set_pos(5,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F1F0) int f_0605F1F0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97b;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x994;
  }
  x022_actor_turn_toward(0x3d,0);
  x022_say(0x3d,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F254) int f_0605F254(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x995;
  }
  x022_actor_turn_toward(0x3e,0);
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F2B8) int f_0605F2B8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x996;
  }
  x022_actor_turn_toward(0x3f,0);
  x022_say(0x3f,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F31C) int f_0605F31C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97e;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x997;
  }
  x022_actor_turn_toward(0x40,0);
  x022_say(0x40,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F380) int f_0605F380(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97f;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x998;
  }
  x022_actor_turn_toward(0x41,0);
  x022_say(0x41,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F3E4) int f_0605F3E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x980;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x999;
  }
  x022_actor_turn_toward(0x42,0);
  x022_say(0x42,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F448) int f_0605F448(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x983;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99a;
  }
  x022_actor_turn_toward(0x43,0);
  x022_say(0x43,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F4AC) void f_0605F4AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0);
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x984;
    x022_say_keep(0x44,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x985;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x986;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99b;
  }
  x022_say(0x44,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F53C) int f_0605F53C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x987;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99c;
  }
  x022_actor_turn_toward(0x45,0);
  x022_say(0x45,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F5A0) int f_0605F5A0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x988;
  x022_actor_turn_toward(0x46,0);
  x022_say(0x46,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F5E4) void f_0605F5E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x981;
    x022_actor_turn_toward(0x47,0);
    x022_say(0x47,0x80);
    x022_actor_turn_to(0x47,0x2000);
    x002_flag_set(0x280);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x982;
    x022_say(0x47,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F66C) void f_0605F66C(void)
{
  undefined2 *puVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6061286,0x220000);
  s1st_load_wait();
  x022_cutscene_start(0x6060fc8);
  x022_actor_set_pos(2,0x5300000,0x3f00000);
  x022_actor_set_pos(3,0x5500000,0x3f00000);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(volatile u32 *)0x06023B04) = 0x98d;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_set_pos(1,0x5700000,0x4d00000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x5700000,0x4b00000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_turn_to(1,-0x4000);
  x022_actor_set_pos(0x3d,0x5700000,0x4d00000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5500000,0x4f00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3d,-0x6000);
  x022_wait(0x1e);
  x022_actor_turn_toward(1,0);
  x022_say(1,0x80);
  x022_actors_face_each_other(0,0x3d);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x1e);
  x022_actor_turn_to(1,0x2000);
  x022_say(1,0x80);
  x022_wait(0x3c);
  x022_say(2,0x80);
  x022_actor_boing(1,1);
  x022_actor_boing(0,1);
  x022_actor_boing(0x3d,1);
  x022_actor_turn_toward(1,2);
  x022_actor_turn_toward(0,2);
  x022_actor_turn_toward(0x3d,2);
  x002_flag_set(0x10d);
  x022_camera_follow(3,1);
  x022_say(3,0x80);
  x022_camera_follow(0,1);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x1e);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0x1e);
  x022_actor_turn_toward(1,2);
  x022_say(1,0x80);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0x1e);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F918) void f_0605F918(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = x022_actor_get(0);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2900000,0x3d00000);
  x022_actor_hop(0,2);
  x022_wait(0x40);
  x022_actor_set_anim(0,4);
  x022_actor_wait_anim(0);
  x002_cutscene_end();
  return;
}

