/* X1DLMANT.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0D04C ((s32 (*)())0x0600D04C)
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define f_0605E06C ((s32 (*)())0x0605E06C)
#define f_0605EEAC ((s32 (*)())0x0605EEAC)
#define f_06060850 ((s32 (*)())0x06060850)
#define f_060608C8 ((s32 (*)())0x060608C8)
void f_0605E0AC(void);
void f_0605E150(void);
void f_0605E220(void);
void f_0605E2F0(void);
void f_0605E3C0(void);
void f_0605E490(void);
void f_0605E55C(void);
void f_0605E62C(void);
void f_0605E6FC(void);
void f_0605E7CC(void);
void f_0605E898(void);
void f_0605E968(void);
void f_0605EA38(void);
int f_0605EC08(void);
undefined4 f_0605EC4C(void);
void f_0605EE1C(void);
void f_0605F3A4(void);
void f_0605F4D8(void);
int f_0605F5BC(short param_1,ushort param_2);
void f_0605F5FC(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void f_0605F688(void);
void f_0605F6C4(void);
bool f_0605F7E4(int param_1);
void f_0605F864(void);
void f_0605F8E0(void);
void f_0605F95C(void);
void f_0605F9D8(void);

ORIG(0x0605E0AC) void f_0605E0AC(void)
{
  int iVar1;
  
  f_0605F688();
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5540000,0x3fe0000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x002_cutscene_end();
  iVar1 = x002_flag_test(0x200);
  if (iVar1 == 1) {
    iVar1 = x022_actor_get(7);
    f_0605F5FC(iVar1,0x3910000,0x2560000);
  }
  return;
}

ORIG(0x0605E150) void f_0605E150(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060850(0x212,0x6064604);
  f_060608C8(0x212);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3320000,0x4900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E220) void f_0605E220(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  f_06060850(0xe5,0x60645a4);
  f_060608C8(0xe5);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3640000,0x53a0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2F0) void f_0605E2F0(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  f_06060850(0x121,0x60645a4);
  f_060608C8(0x121);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3850000,0x3070000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3C0) void f_0605E3C0(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06060850(0x185,0x60645a4);
  f_060608C8(0x185);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4300000,0x2900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E490) void f_0605E490(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060850(0x188,0x60645a4);
  f_060608C8(0x188);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5300000,0x5f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E55C) void f_0605E55C(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06060850(0x18b,0x6064604);
  f_060608C8(0x18b);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5d00000,0x6500000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E62C) void f_0605E62C(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060850(0x184,0x6064604);
  f_060608C8(0x184);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3100000,0x3b00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6FC) void f_0605E6FC(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06060850(0x186,0x60645a4);
  f_060608C8(0x186);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5300000,0x2900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7CC) void f_0605E7CC(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060850(0x187,0x60645a4);
  f_060608C8(0x187);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4b00000,0x5f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E898) void f_0605E898(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xd);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  f_06060850(0x120,0x60645a4);
  f_060608C8(0x120);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3e90000,0x5b80000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E968) void f_0605E968(void)
{
  f_0605F688();
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xe);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  f_06060850(0x189,0x60645a4);
  f_060608C8(0x189);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x39c0000,0x6060000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA38) void f_0605EA38(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x39,7);
  x022_wait(5);
  iVar1 = f_0605F5BC(7,0x128);
  if (iVar1 == -1) {
    x002_flag_set(0xced);
    (*(volatile u32 *)0x06023B04) = 0x9a4;
    x022_say(0x39,0x80);
  }
  else {
    x002_flag_set(0xced);
    (*(volatile u32 *)0x06023B04) = 0x9a5;
    x022_say(0x39,0x80);
    x022_actor_run_script_tgt(0x39,7,0x6063ce8);
    x002_flag_set(0x200);
    (*(volatile u32 *)0x060667C8) = 0;
    (*(volatile u32 *)0x060667E0) = 0;
    s1st_task_add(0x605ebb8,0x100);
    iVar1 = x022_actor_get(7);
    f_0605F5FC(iVar1,0x3910000,0x2560000);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC08) int f_0605EC08(void)
{
  int iVar1;
  ushort *puVar2;
  int iVar3;
  
  iVar1 = x002_get_unit_record(7);
  iVar3 = 0;
  do {
    puVar2 = (ushort *)(iVar3 * 2 + iVar1 + 0x30);
    if ((*puVar2 & 0x1ff) == 0x128) {
      *puVar2 = 0;
      return iVar1;
    }
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 4);
  return iVar1;
}

ORIG(0x0605EC4C) undefined4 f_0605EC4C(void)
{
  int iVar1;
  uint uVar2;
  
  iVar1 = x002_flag_test(0xca1);
  if (iVar1 == 0) {
    f_0605E06C();
  }
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xca1);
  if (iVar1 == 1) {
    x022_cutscene_start(0x6063488);
    iVar1 = x022_actor_get(0);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x13);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x13);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(10);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(10);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x48);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x48);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  else {
    iVar1 = x022_actor_get(0x48);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x48);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x49);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x49);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x4a);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x4a);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x4b);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x4b);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x34);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x34);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    uVar2 = x002_force_nibble_get(0xd0);
    if ((uVar2 & 7) == 0) {
      x022_actor_set_pos(0x34,0x10000000,0x10000000);
    }
  }
  iVar1 = x002_flag_test(0xca2);
  if ((iVar1 == 1) || (iVar1 = x002_flag_test(0xca1), iVar1 == 0)) {
    x022_actor_set_pos(0x39,0x10000000,0x10000000);
  }
  iVar1 = x022_actor_get(0x47);
  *(undefined4 *)(iVar1 + 0x1c) = 0x1999;
  iVar1 = x022_actor_get(0x47);
  *(undefined4 *)(iVar1 + 0x20) = 0x1999;
  iVar1 = x022_actor_get(0x47);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EE1C) void f_0605EE1C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xced);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x200), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x9b7;
    x022_say(-1,0x80);
  }
  else {
    s1st_task_remove(0x605ebb8);
    f_0605F688();
    f_0605EEAC();
    x002_flag_set(0xca2);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F3A4) void f_0605F3A4(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x39);
  if (*(int *)(iVar1 + 0x14) < (int)0x2580000) {
    if (*(int *)(iVar1 + 0xc) < (int)0x3a20000) {
      if (*(int *)(iVar1 + 0xc) < (int)0x3840001) {
        s1st_debug_print(0x605f37c,10,0x12);
        x022_actor_run_script(0x39,0x6062fb4);
      }
      else {
        if ((int)0x2300000 < *(int *)(iVar1 + 0x14)) {
          return;
        }
        s1st_debug_print(0x605f390,10,0x12);
        x022_actor_run_script(0x39,0x6062f70);
        x022_actor_wait_script(0x39);
        x022_actor_run_script(0x39,0x6062fb4);
      }
    }
    else {
      s1st_debug_print(0x605f368,10,0x12);
      x022_actor_run_script(0x39,0x6062f2c);
    }
    x022_actor_wait_script(0x39);
    x022_actor_run_script(0x39,0x6062ee8);
    x022_actor_wait_script(0x39);
  }
  else {
    s1st_debug_print(0x605f354,10,0x12);
    x022_actor_run_script(0x39,0x6062ee8);
    x022_actor_wait_script(0x39);
  }
  return;
}

ORIG(0x0605F4D8) void f_0605F4D8(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(7);
  if (*(int *)(iVar1 + 0x14) < (int)0x2580000) {
    if (*(int *)(iVar1 + 0xc) < (int)0x3a20000) {
      if (*(int *)(iVar1 + 0xc) < (int)0x3840001) {
        s1st_debug_print(0x605f4b0,10,0x12);
        x022_actor_run_script(7,0x6062fb4);
      }
      else {
        if ((int)0x2300000 < *(int *)(iVar1 + 0x14)) {
          return;
        }
        s1st_debug_print(0x605f4c4,10,0x12);
        x022_actor_run_script(7,0x606303c);
        x022_actor_wait_script(7);
        x022_actor_run_script(7,0x6062f2c);
      }
    }
    else {
      s1st_debug_print(0x605f49c,10,0x12);
      x022_actor_run_script(7,0x6062f2c);
    }
    x022_actor_wait_script(7);
    x022_actor_run_script(7,0x6062ff8);
    x022_actor_wait_script(7);
  }
  else {
    s1st_debug_print(0x605f488,10,0x12);
    x022_actor_run_script(7,0x6062ff8);
    x022_actor_wait_script(7);
  }
  return;
}

ORIG(0x0605F5BC) int f_0605F5BC(short param_1,ushort param_2)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x002_get_unit_record((int)param_1);
  iVar2 = 0;
  do {
    if (param_2 == (*(ushort *)(iVar2 * 2 + iVar1 + 0x30) & 0x1ff)) {
      return iVar2;
    }
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 4);
  return -1;
}

ORIG(0x0605F5FC) void f_0605F5FC(undefined4 param_1,undefined4 param_2,undefined4 param_3)
{
  int iVar1;
  
  if (((*(volatile u8 *)0x060630B4) != '\x01') && (iVar1 = x002_flag_test(0x200), iVar1 != 0)) {
    (*(volatile u32 *)0x060667CC) = 0;
    (*(volatile u8 *)0x060667D4) = 0;
    (*(volatile u8 *)0x060630B4) = '\x01';
    (*(volatile u32 *)0x060667D0) = param_1;
    (*(volatile u32 *)0x060667D8) = param_3;
    (*(volatile u32 *)0x060667DC) = param_2;
    s1st_task_add(0x605f6c4,0x100);
  }
  return;
}

ORIG(0x0605F688) void f_0605F688(void)
{
  if ((*(volatile u8 *)0x060630B4) != '\0') {
    (*(volatile u8 *)0x060630B4) = '\0';
    s1st_task_remove(0x605f6c4);
    s1st_debug_print(0x605f67c,10,10);
  }
  return;
}

ORIG(0x0605F6C4) void f_0605F6C4(void)
{
  int iVar1;
  undefined4 uVar2;
  
  if ((*(volatile u8 *)0x060667D4) == '\0') {
    (*(volatile u32 *)0x060667CC) = (*(volatile u32 *)0x060667CC) + 1;
  }
  if ((*(volatile u32 *)0x060667CC) != 0x78) {
    return;
  }
  (*(volatile u8 *)0x060667D4) = 1;
  iVar1 = f_0605F7E4(0x3200000);
  if ((iVar1 == 1) && (iVar1 = f_0605F7E4(0x2000000), iVar1 == 0)) {
    if ((*(volatile u8 *)0x060630B4) != '\x01') {
      (*(volatile u32 *)0x060667CC) = 0;
      (*(volatile u8 *)0x060667D4) = 0;
      return;
    }
    uVar2 = 0x15;
  }
  else {
    iVar1 = f_0605F7E4(0x1e00000);
    if ((iVar1 == 1) && (iVar1 = f_0605F7E4(0x1600000), iVar1 == 0)) {
      if ((*(volatile u8 *)0x060630B4) != '\x01') {
        (*(volatile u32 *)0x060667CC) = 0;
        (*(volatile u8 *)0x060667D4) = 0;
        return;
      }
      uVar2 = 0x16;
    }
    else {
      iVar1 = f_0605F7E4(0x1400000);
      if ((iVar1 == 1) && (iVar1 = f_0605F7E4(0xc00000), iVar1 == 0)) {
        if ((*(volatile u8 *)0x060630B4) != '\x01') {
          (*(volatile u32 *)0x060667CC) = 0;
          (*(volatile u8 *)0x060667D4) = 0;
          return;
        }
        uVar2 = 0x17;
      }
      else {
        iVar1 = f_0605F7E4(0xa00000);
        if (iVar1 != 1) {
          return;
        }
        if ((*(volatile u8 *)0x060630B4) != '\x01') {
          (*(volatile u32 *)0x060667CC) = 0;
          (*(volatile u8 *)0x060667D4) = 0;
          return;
        }
        uVar2 = 0x18;
      }
    }
  }
  (*(volatile u8 *)0x060667D4) = 0;
  (*(volatile u32 *)0x060667CC) = 0;
  *(*(u32 *volatile *)0x0602A06C) = uVar2;
  return;
}

ORIG(0x0605F7E4) bool f_0605F7E4(int param_1)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *(undefined4 *)((*(volatile u32 *)0x060667D0) + 0xc);
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = *(undefined4 *)((*(volatile u32 *)0x060667D0) + 0x14);
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = (*(volatile u32 *)0x060667DC);
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = (*(volatile u32 *)0x060667D8);
  s1st_15620();
  iVar1 = s1st_0D04C((int)&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),*(int *)((*(volatile u32 *)0x060667D0) + 0x18),(int)&(*(undefined4 *)((u8 *)pipe_frame + 0xC)),param_1);
  s1st_15650();
  return iVar1 != -1;
}

ORIG(0x0605F864) void f_0605F864(void)
{
  int iVar1;
  
  f_0605F688();
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a7;
  x022_say(-1,0x80);
  x002_cutscene_end();
  iVar1 = x022_actor_get(7);
  f_0605F5FC(iVar1,0x3910000,0x2560000);
  return;
}

ORIG(0x0605F8E0) void f_0605F8E0(void)
{
  int iVar1;
  
  f_0605F688();
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a8;
  x022_say(-1,0x80);
  x002_cutscene_end();
  iVar1 = x022_actor_get(7);
  f_0605F5FC(iVar1,0x3910000,0x2560000);
  return;
}

ORIG(0x0605F95C) void f_0605F95C(void)
{
  int iVar1;
  
  f_0605F688();
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a9;
  x022_say(-1,0x80);
  x002_cutscene_end();
  iVar1 = x022_actor_get(7);
  f_0605F5FC(iVar1,0x3910000,0x2560000);
  return;
}

ORIG(0x0605F9D8) void f_0605F9D8(void)
{
  int iVar1;
  
  f_0605F688();
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9aa;
  x022_say(-1,0x80);
  x002_cutscene_end();
  iVar1 = x022_actor_get(7);
  f_0605F5FC(iVar1,0x3910000,0x2560000);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605EB34(void);
void f_0605EBB8(void);

ORIG(0x0605EB34) int f_0605EB34(void)
{
  int iVar1;
  
  f_0605F688();
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x39,7);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x9a6;
  x022_say(0x39,0x80);
  x022_actor_run_script(0x39,0x60639f4);
  x002_flag_clear(0x200);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EBB8) void f_0605EBB8(void)
{
  (*(volatile u32 *)0x060667C8) = (*(volatile u32 *)0x060667C8) + 1;
  if ((*(volatile u32 *)0x060667C8) == 0x708) {
    (*(volatile u32 *)0x060667C8) = 0;
    f_0605EC08();
    f_0605F688();
    *(*(u32 *volatile *)0x0602A06C) = 0x14;
    s1st_task_remove(0x605ebb8);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#undef f_0605EEAC
void f_0605EEAC(void);

ORIG(0x0605EEAC) void f_0605EEAC(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x9ab;
  x022_camera_yaw_to(0x280000,0x28);
  x022_wait(0x28);
  f_0605F3A4();
  f_0605F4D8();
  x022_wait(0x14);
  x022_actor_turn_to(7,-0x4000);
  x022_actor_turn_to(0x39,-0x4000);
  x022_actor_set_speed(0x47,0x80000,0x40000);
  x022_actor_run_script(0x47,0x6063080);
  iVar1 = x022_actor_get(0x47);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_walk_to(0x47,0x3800000,0x2810000,0x0602435C);
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x47,3);
  iVar1 = x022_actor_get(0x47);
  *(dword *)(iVar1 + 0x2c) = 0xffec0000;
  x022_wait(0x14);
  x022_actor_wait_script(0x47);
  iVar1 = x022_actor_get(0x47);
  *(dword *)(iVar1 + 0x1c) = 0x13333;
  iVar1 = x022_actor_get(0x47);
  *(dword *)(iVar1 + 0x20) = 0x13333;
  x022_actor_boing(7,2);
  x022_actor_boing(0x39,2);
  x022_wait(10);
  x022_actor_turn_toward(7,0x47);
  x022_actor_turn_toward(0x39,0x47);
  x022_wait(10);
  x022_actor_turn_toward(0x47,0x39);
  x022_wait(10);
  x022_actor_boing(0x47,2);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x39,7);
  x022_wait(10);
  x022_say(0x39,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(7,0x39);
  x022_wait(0x14);
  x022_actor_set_anim(0x39,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_turn_toward(7,0x47);
  x022_actor_turn_toward(0x39,0x47);
  x022_wait(10);
  x022_say(0x39,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x47,7);
  x022_wait(0x14);
  x022_actor_turn_toward(0x47,0x39);
  x022_wait(0x14);
  x022_actor_boing(0x47,2);
  x022_wait(0x14);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x39,4);
  x022_actor_set_anim(7,4);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_turn_toward(0x39,7);
  x022_wait(0x14);
  x022_say(0x39,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x39);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_say(7,0x80);
  x022_wait(0x14);
  x022_actor_balloon(0x39,7);
  x022_wait(0x14);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x39,2);
  x022_wait(0x14);
  x022_say(0x39,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x39,0x47);
  x022_wait(10);
  x022_actor_boing(0x39,3);
  x022_wait(10);
  x022_actor_turn_toward(0x47,0x39);
  x022_wait(10);
  x022_actor_boing(0x47,2);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x39,2);
  x022_wait(0x1e);
  x022_actor_set_anim(0x39,3);
  x022_actor_wait_anim(0x39);
  x022_wait(0x14);
  x022_actor_turn_toward(0x39,7);
  x022_wait(10);
  x022_say(0x39,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x47,7);
  x022_actor_turn_toward(0x39,7);
  x022_wait(10);
  x022_actor_set_anim(0x39,3);
  x022_actor_boing(0x47,2);
  x022_wait(10);
  x022_actor_turn_toward(7,0x47);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x39);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_boing(0x39,2);
  x022_wait(10);
  x022_say(0x39,0x80);
  x022_wait(0x14);
  x022_join_force(0x39,1);
  x022_actor_boing(0x39,2);
  x022_wait(10);
  x022_say(0x39,0x80);
  x022_wait(10);
  x022_actor_boing(0x47,2);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_actor_set_speed(0x39,0xc0000,0x60000);
  x022_actor_walk_to(0x39,0x3800000,0x2810000,0x0602435C);
  s1st_sound_cmd(0x22f);
  iVar1 = x022_actor_get(0x39);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x39);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_hop(0x39,3);
  iVar1 = x022_actor_get(0x39);
  *(dword *)(iVar1 + 0x2c) = 0xfff70000;
  x022_wait(6);
  iVar1 = x022_actor_get(0x39);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_wait(0x14);
  x022_actor_turn_to(0x39,0x1000);
  x022_actor_turn_to(0x47,0x1000);
  x022_actor_set_speed(0x39,0x80000,0x40000);
  x022_actor_set_speed(0x47,0x80000,0x40000);
  x022_actor_set_anim(0x39,2);
  x022_actor_walk_to(0x39,0x3d40000,0x2e20000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3d40000,0x2e20000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_anim(0x39,2);
  x022_actor_walk_to(0x39,0x39d0000,0x31c0000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x39d0000,0x31c0000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_pos(0x39,0x10000000,0x10000000);
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  return;
}

