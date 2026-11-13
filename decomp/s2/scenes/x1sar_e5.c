/* X1SAR_E5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FA14 ((s32 (*)())FN(0x0605FA14))
#define f_06060A78 ((s32 (*)())FN(0x06060A78))
#define f_06060AF0 ((s32 (*)())FN(0x06060AF0))
void f_0605E3F4(void);
void f_0605E4E4(void);
void f_0605E58C(void);
void f_0605E608(void);
void f_0605E690(void);
void f_0605E79C(void);
void f_0605E890(void);
void f_0605E954(void);
void f_0605EA18(void);
void f_0605EAD4(void);
void f_0605EB98(void);
void f_0605EC5C(void);
void f_0605ED60(void);
void f_0605EE34(void);
void f_0605EEF8(void);
undefined4 f_0605EFDC(void);
void f_0605F028(void);
void f_0605F85C(void);
void f_0605F938(void);
void f_0605F98C(void);
undefined4 f_0605F9BC(void);
undefined4 f_0605FA54(short param_1,ushort param_2);
undefined4 f_0605FB38(short param_1,short param_2);
void f_0605FBCC(void);

ORIG(0x0605E3F4) void f_0605E3F4(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x8d3);
  if (iVar1 == 0) {
    x022_actor_turn_toward(0x41,0x14);
    (*(volatile u32 *)0x06023B04) = 0x97e;
    x022_say(0x41,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 == 0) {
      x022_say(0x41,0x80);
      iVar1 = x022_give_item_force(0xde,-1);
      if (iVar1 == -1) {
        s1st_sound_cmd(0x108);
        (*(volatile u32 *)0x06023B04) = 0x99d;
        x002_depot_add(0xde);
      }
      x002_flag_set(0x8d3);
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x981;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x980;
  }
  x022_say(0x41,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4E4) void f_0605E4E4(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x40,0x14);
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 1) {
    iVar1 = x002_flag_test(0x3be);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x97d;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x98a;
    }
  }
  else {
    iVar1 = x002_flag_test(0x3be);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x97c;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x989;
    }
  }
  x022_say(0x40,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E58C) void f_0605E58C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,0x14);
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x983;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x982;
  }
  x022_say(0x42,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E608) void f_0605E608(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0x14);
  (*(volatile u32 *)0x06023B04) = 0x98d;
  x022_say(0x43,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  x022_say(0x43,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E690) void f_0605E690(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0x14);
  iVar1 = x002_flag_test(0x8dc);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x413);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x990;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x991;
      x022_say(0x44,0x80);
      x022_wait(10);
      iVar1 = x022_give_item_force(0x5f,0);
      if (iVar1 == -1) {
        (*(volatile u32 *)0x06023B04) = 0x99f;
        x022_say(-1,0x80);
        s1st_sound_cmd(0x108);
        (*(volatile u32 *)0x06023B04) = 0x99c;
        x022_say(0x44,0x80);
        x002_depot_add(0x5f);
        (*(volatile u32 *)0x06023B04) = 0x992;
      }
      x002_flag_set(0x8dc);
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x992;
  }
  x022_say(0x44,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E79C) void f_0605E79C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x8d4);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0605F028();
    x002_flag_set(0x8d4);
  }
  else {
    x002_flag_set(0x138);
    x002_cutscene_begin();
    x002_prefetch_exit(1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
    f_06060A78(299,0x60631dc);
    f_06060A78(0x12a,0x606323c);
    f_06060AF0(0x12a);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3e00000,0x2400000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E890) void f_0605E890(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  f_06060A78(0x178,0x606323c);
  f_06060AF0(0x178);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x49c0000,0x39c0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x305);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E954) void f_0605E954(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060A78(0x18d,0x60631dc);
  f_06060AF0(0x18d);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3e00000,0x3100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x304);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA18) void f_0605EA18(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  f_06060A78(399,0x60631dc);
  f_06060AF0(399);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3040000,0x2fc0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x309);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  return;
}

ORIG(0x0605EAD4) void f_0605EAD4(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060A78(0x282,0x60631dc);
  f_06060AF0(0x282);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2700000,0x1c00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x306);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB98) void f_0605EB98(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  f_06060A78(0x284,0x606323c);
  f_06060AF0(0x284);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2ba0000,0x2800000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x308);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC5C) void f_0605EC5C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x993;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(0xd);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7000;
    f_06060A78(0x165,0x60631dc);
    f_06060A78(0x166,0x606323c);
    f_06060AF0(0x166);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x4c10000,0x4620000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED60) void f_0605ED60(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060A78(0x147,0x60631dc);
  f_06060A78(0x146,0x606323c);
  f_06060AF0(0x146);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3d00000,0x4500000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x30b);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EE34) void f_0605EE34(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060A78(0x3a8,0x60631dc);
  f_06060AF0(0x3a8);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2500000,0x4900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x30d);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EEF8) void f_0605EEF8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060A78(0x341,0x60631dc);
  f_06060A78(0x340,0x606323c);
  f_06060AF0(0x340);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2400000,0x6500000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x300);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  return;
}

ORIG(0x0605EFDC) undefined4 f_0605EFDC(void)
{
  x002_cutscene_begin();
  s1st_debug_print(0x605efc0,0,0x14);
  f_0605F85C();
  s1st_task_add(FN(0x0605F98C),0x100);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F028) void f_0605F028(void)
{
  int iVar1;
  code *pcVar2;
  undefined4 uVar3;
  
  x022_load_char_sprites(0x60638f8,0x24a790);
  s1st_load_wait();
  x022_actors_add(0x60638b0);
  f_0605F938();
  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023B04) = 0x966;
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_yaw_to(0xffd30000,100);
  x022_wait(0x14);
  x022_say(0x16,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x200);
  x022_actor_balloon(0x14,7);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3700000,0x2500000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x14,0x16);
  s1st_sound_cmd(0xf1);
  s1st_sound_cmd(0x33);
  iVar1 = x022_actor_get(0x16);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x48);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x16);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_camera_set_speed(0x60000,0x30000);
  x022_camera_move(0x2700000,0,0x3a0000,1);
  x022_camera_rotate(0xb0000,0xb40000,0x78,0);
  x022_wait(0x28);
  x022_actor_set_speed(0x48,0x40000,0x20000);
  x022_actor_set_speed(0x16,0x40000,0x20000);
  x022_actor_walk_to(0x48,0x3100000,0x1900000);
  x022_actor_walk_to(0x16,0x3100000,0x1900000);
  x022_wait(0x1e);
  x022_camera_set_speed(0x50000,0x28000);
  iVar1 = x022_actor_get(0x14);
  uVar3 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = x022_actor_get(0x14);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,0,
                   (int)(short)((uint)uVar3 >> 0x10) << 0x10,1);   /* whole: an s16 cast made it 0 */
  x022_camera_rotate(0xfff60000,0xff1f0000,0x82,0);
  x022_actor_wait_move(0x16);
  x022_actor_run_script(0x48,0x606336c);
  x022_actor_hop(0x16,2);
  x022_actor_set_speed(0x16,0x80000,0x40000);
  x022_actor_walk_to(0x48,0x3700000,0x2100000);
  x022_actor_walk_to(0x16,0x3400000,0x2200000);
  iVar1 = x022_actor_get(0x16);
  *(undefined1 *)(iVar1 + 0x5d) = 3;
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
  x022_actor_wait_move(0x16);
  x022_camera_wait();
  x022_wait(0x28);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x48,0x14);
  x022_wait(10);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x16,1);
  x022_wait(10);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x48,1);
  x022_actor_turn_toward(0x48,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x48,4);
  x022_actor_wait_anim(0x48);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x48);
  x022_actor_turn_toward(0x48,0x16);
  x022_wait(10);
  x022_actor_boing(0x16,2);
  x022_actor_boing(0x48,2);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x48,0x14);
  x022_wait(10);
  x022_actor_boing(0x16,2);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x7000);
  x022_wait(10);
  x022_actor_run_script(0x14,0x60633ac);
  x022_wait(0x14);
  x022_actor_boing(0x16,2);
  x022_wait(10);
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x3500000,0x2300000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(10);
  x022_actor_boing(0x48,2);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_run_script(0x14,0x60626bc);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x1c) = 0x10000;
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x20) = 0x10000;
  x022_wait(10);
  x022_actor_turn_toward(0x48,0x16);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x16);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say_keep(0x16,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96f;
    pcVar2 = (code *)0x602a0a8;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x970;
    pcVar2 = (code *)0x602a09c;
  }
  (*pcVar2)(0x8de);
  x022_say(0x16,0x80);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x971;
  x022_actor_turn_toward(0x14,0x48);
  x022_actor_turn_toward(0x48,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x48,0x16);
  x022_wait(10);
  x022_actor_set_anim(0x48,4);
  x022_actor_wait_anim(0x48);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x48);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  iVar1 = f_0605F9BC();
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x16,0x80);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x974;
  x022_actor_turn_toward(0x48,0x16);
  x022_wait(10);
  x022_actor_boing(0x48,2);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(10);
  x022_actor_boing(0x16,1);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x48);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x48,4);
  x022_actor_wait_anim(0x48);
  x022_wait(10);
  x022_actor_turn_toward(0x48,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x48);
  x022_actor_boing(0x48,2);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x16);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x48);
  x022_actor_turn_toward(0x16,0x48);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_set_speed(0x48,0x60000,0x30000);
  x022_actor_run_script(0x48,0x606332c);
  x022_actor_walk_to(0x48,0x2700000,0x500000);
  x022_wait(0x1e);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfed40000;
  *(undefined4 *)(iVar1 + 0x10) = 0x80;
  x022_wait(100);
  x022_actor_turn_toward(0x14,0x16);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(0xf);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_set_speed(0x16,0x30000,0x10000);
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  iVar1 = x022_actor_get(0x14);
  uVar3 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = x022_actor_get(0x14);
  x022_actor_walk_to(0x16,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)uVar3 >> 0x10) << 0x10);   /* whole: an s16 cast made it 0 */
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  x022_actor_set_pos(0x48,0x10000000,0x10000000);
  f_0605FBCC();     /* S2's own call (12 Nov 2026: the patch wizard's Syntesis fix, which went through a routine it
                     * appended at 0x06063F80, taken out of the port) */
  return;
}

ORIG(0x0605F85C) void f_0605F85C(void)
{
  int iVar1;
  
  x022_actor_set_speed(0x45,0x90000,0x40000);
  x022_actor_set_speed(0x46,0x90000,0x40000);
  x022_actor_set_speed(0x47,0x90000,0x40000);
  iVar1 = x022_actor_get(0x45);
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  iVar1 = x022_actor_get(0x46);
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  iVar1 = x022_actor_get(0x47);
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  iVar1 = x022_actor_get(0x45);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x45);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_actor_get(0x46);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x46);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_actor_get(0x47);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x47);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_run_script(0x45,0x60632a0);
  x022_actor_run_script(0x46,0x60632bc);
  x022_actor_run_script(0x47,0x60632d8);
  return;
}

ORIG(0x0605F938) void f_0605F938(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x48);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x16);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_run_script(0x48,0x60632ec);
  x022_actor_run_script(0x16,0x606332c);
  return;
}

ORIG(0x0605F98C) void f_0605F98C(void)
{
  undefined4 pipe_r0;
  
  s1st_debug_print(0x605f97c,0,0x12);
  pipe_r0 = ((s32 (*)())s1st_debug_print_hex)((int)*(*(s16 *volatile *)0x0603CA80),0,0x13);
  return;
}

ORIG(0x0605F9BC) undefined4 f_0605F9BC(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = f_0605FA14(0x14,0xf2);
  uVar2 = 0;
  if (iVar1 == -1) {
    iVar1 = f_0605FA14(0x16,0xf2);
    uVar2 = 1;
    if (iVar1 == -1) {
      iVar1 = f_0605FA54(0x16,0xf2);
      uVar2 = 1;
      if (iVar1 == -1) {
        iVar1 = f_0605FB38(0x16,0xf2);
        uVar2 = 1;
        if (iVar1 == -1) {
          uVar2 = 0xffffffff;
        }
      }
    }
  }
  return uVar2;
}

ORIG(0x0605FA54) undefined4 f_0605FA54(short param_1,ushort param_2)
{
  u32 pipe_frame[42];   /* the stack locals at Ghidra's offsets */
  char cVar3;
  int iVar1;
  int iVar2;
  ushort *puVar4;
  int iVar5;
  int iVar6;
  
  cVar3 = f_0605FA14((s16)((int)param_1),0);
  iVar1 = x002_get_unit_record((s16)((int)param_1));
  (*(int *)((u8 *)pipe_frame + 0x7C)) = bank_s2_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar6 = 0;
  if (0 < (*(int *)((u8 *)pipe_frame + 0x7C))) {
    (*(int *)((u8 *)pipe_frame + 0x78)) = cVar3 * 2;
    do {
      iVar2 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar6]);
      iVar5 = 0;
      do {
        puVar4 = (ushort *)(iVar5 * 2 + iVar2 + 0x30);
        if (param_2 == (*puVar4 & 0x1ff)) {
          if (cVar3 == -1) {
            *puVar4 = *(ushort *)(iVar1 + 0x30);
            *(ushort *)(iVar1 + 0x30) = param_2;
          }
          else {
            *puVar4 = 0;
            *(ushort *)((*(int *)((u8 *)pipe_frame + 0x78)) + iVar1 + 0x30) = param_2;
          }
          return 1;
        }
        iVar5 = (int)(short)((short)iVar5 + 1);
      } while (iVar5 < 4);
      iVar6 = (int)(short)((short)iVar6 + 1);
    } while (iVar6 < (*(int *)((u8 *)pipe_frame + 0x7C)));
  }
  return 0xffffffff;
}

ORIG(0x0605FB38) undefined4 f_0605FB38(short param_1,short param_2)
{
  int iVar1;
  undefined4 uVar2;
  char cVar3;
  int a0;
  
  a0 = (int)param_2;
  iVar1 = x002_depot_count((s16)(a0),0);
  if (iVar1 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    cVar3 = f_0605FA14((s16)((int)param_1),0);
    iVar1 = x002_get_unit_record((s16)((int)param_1));
    x002_depot_remove((s16)(a0));
    if (cVar3 == -1) {
      x002_depot_remove((s16)(a0));
      x002_depot_add((int)*(short *)(iVar1 + 0x30));
      *(short *)(iVar1 + 0x30) = param_2;
    }
    else {
      *(short *)(cVar3 * 2 + iVar1 + 0x30) = param_2;
    }
    uVar2 = 1;
  }
  return uVar2;
}

ORIG(0x0605FBCC) void f_0605FBCC(void)
{
  u32 pipe_frame[38];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  
  iVar1 = bank_s2_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar4 = 0;
  if (0 < iVar1) {
    do {
      psVar3 = ((short *)((u8 *)pipe_frame + 0x0)) + iVar4;
      iVar2 = (int)*psVar3;
      /* option FIX_SYNTESIS_KEY: the party-clearing below leaves Syntesis (0x16) as he is; in the reserve (nibble 10: this
       * group, benched) he stays out of the party that goes on with the Secret Key (0xF2) in his bag. He is made active
       * (2) here: the main party for the arrest, as the item says */
      if (OPT_FIX_SYNTESIS_KEY && iVar2 == 0x16 && x002_force_nibble_get(0x16 << 2) == 10) {
        x002_force_nibble_set(0x16 << 2,2);
      }
      if ((((iVar2 != 0x14) && (iVar2 != 0x16)) && (iVar2 != 0x23)) &&
         (((iVar2 = x002_force_nibble_get(iVar2 << 2), iVar2 == 2 ||
           (iVar2 = x002_force_nibble_get((int)*psVar3 << 2), iVar2 == 10)) &&
          (x002_force_nibble_set((int)*psVar3 << 2,3), *psVar3 == 0x1f)))) {
        s1st_debug_print(0x605fbbc,0,0xf);
      }
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < iVar1);
  }
  return;
}

