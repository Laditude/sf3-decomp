/* X1BAKAIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
void f_0605E098(void);
void f_0605E11C(void);
int f_0605E1E4(void);
void f_0605E208(void);
void f_0605E330(void);
undefined4 f_0605E364(void);
void f_0605E3A8(void);
void f_0605E4A8(void);
undefined4 f_0605E4F4(int param_1);
void f_0605E534(void);
void f_0605E604(void);
int f_0605E6B4(void);
int f_0605E714(void);
int f_0605E774(void);
int f_0605E7D4(void);
void f_0605E834(void);
void f_0605EBAC(void);
void f_0605ECA8(void);

ORIG(0x0605E098) void f_0605E098(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  (*(volatile u32 *)0x06023B04) = 0x96c;
  x022_say_keep(0x3d,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96e;
  }
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E11C) void f_0605E11C(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x969;
  x022_actor_turn_toward(0x43,0);
  x022_say(0x43,0x80);
  x022_actor_turn_to(0x43,-0x8000);
  x022_say(0x43,0x80);
  x022_actor_turn_to(0x43,0x4000);
  x022_wait(0xf);
  x022_actor_turn_to(0x43,-0x8000);
  x022_wait(0xf);
  x022_actor_turn_to(0x43,-0x4000);
  x022_wait(0xf);
  x022_actor_hop(0x43,1);
  x022_actor_hop(0x43,1);
  x022_say(0x43,0x80);
  x022_actor_turn_to(0x43,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1E4) int f_0605E1E4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x463);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_0605E208)();
  }
  return iVar1;
}

ORIG(0x0605E208) void f_0605E208(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,0);
  iVar1 = x002_flag_test(0x463);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x981;
    x022_say_keep(0x47,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x982;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x983;
      x022_say_keep(0x47,0x80);
      iVar1 = x022_ask_yes_no(0,0);
      if (iVar1 == 0) {
        iVar1 = f_0605E4F4(100);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x987;
        }
        else {
          if (iVar1 != 2) {
            (*(volatile u32 *)0x06023B04) = 0x985;
            x022_say(0x47,0x80);
            x022_actor_set_pos(0xe,0x10000000,0x10000000);
            x002_flag_set(0x463);
            x022_say(0x47,0x80);
            goto LAB_0605e2da;
          }
          (*(volatile u32 *)0x06023B04) = 0x988;
        }
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x984;
      }
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x986;
  }
  x022_say(0x47,0x80);
LAB_0605e2da:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E330) void f_0605E330(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x461);
  if (iVar1 == 0) {
    f_0605E834();
    x002_flag_set(0x461);
  }
  return;
}

ORIG(0x0605E364) undefined4 f_0605E364(void)
{
  int iVar1;
  code *pcVar2;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x464);
  if (iVar1 == 0) {
    pcVar2 = (code *)FN(0x0605E3A8);
  }
  else {
    pcVar2 = (code *)FN(0x0605E4A8);
  }
  (*pcVar2)();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E3A8) void f_0605E3A8(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x3e);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x3e);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_set_pos(0x3e,0xe00000,0x2a00000);
  iVar1 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x3e);
  *(dword *)(iVar1 + 0x10) = 0xfff80000;
  x022_actor_run_script(0x3e,0x6060660);
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_set_pos(0x3f,0xc00000,0x2a00000);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0x10) = 0xfff80000;
  x022_actor_run_script(0x3f,0x6060660);
  iVar1 = x002_flag_test(0x462);
  if (iVar1 != 0) {
    x022_actor_set_pos(0xc,0x10000000,0x10000000);
  }
  f_0605E534();
  iVar1 = x002_flag_test(0x463);
  if (iVar1 != 0) {
    x022_actor_set_pos(0xe,0x10000000,0x10000000);
  }
  return;
}

ORIG(0x0605E4A8) void f_0605E4A8(void)
{
  int iVar1;
  
  x022_cutscene_start(0x606028c);
  x022_set_talk(0x60604d8);
  f_0605E604();
  iVar1 = (int)*(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (iVar1 == 4) {
    iVar1 = ((s32 (*)())f_0605EBAC)();
  }
  return;
}

ORIG(0x0605E4F4) undefined4 f_0605E4F4(int param_1)
{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = 1;
  if (param_1 <= *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
    iVar2 = x002_give_item_force(0xe1);
    if (iVar2 == -1) {
      uVar1 = 2;
    }
    else {
      uVar1 = 0;
      *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) - param_1;
    }
  }
  return uVar1;
}

ORIG(0x0605E534) void f_0605E534(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0xc,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
    x022_actor_set_pos(0x49,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
    x022_actor_set_pos(0xe,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
  }
  return;
}

ORIG(0x0605E604) void f_0605E604(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
  }
  return;
}

ORIG(0x0605E6B4) int f_0605E6B4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x48,0);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_set_class(0x48,6, 0x9a0, 0x997);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E714) int f_0605E714(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x46,0);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_set_class(0x46,0xb, 0x9a0, 0x997);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E774) int f_0605E774(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x49,0);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x49,0x6a, 0x9cd, 0x997);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E7D4) int f_0605E7D4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x47,0);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x47,0x6f, 0x9cd, 0x997);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E834) void f_0605E834(void)
{
  x002_cutscene_begin();
  x022_load_char_sprites(0x60605b0,0x278000);
  (*(volatile u32 *)0x06023B04) = 0x971;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  x022_wait(4);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1000000,0x2700000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0,0xc);
  x022_actor_turn_toward(0xc,0);
  x022_say(0xc,0x80);
  x022_actor_set_pos(0x4a,0x1000000,0x2700000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x1200000,0x2900000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_actor_turn_toward(0x4a,0xc);
  s1st_load_wait();
  x022_actors_add(0x606025c);
  x022_actor_set_pos(1,0x1000000,0x2700000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x1200000,0x2500000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_turn_toward(1,0xc);
  x022_wait(0xf);
  x022_actor_boing(0xc,2);
  x022_say(0xc,0x80);
  x022_actor_set_anim(0xc,3);
  x022_actor_wait_anim(0xc);
  x022_wait(0xf);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actor_boing(0,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0,1);
  x022_say(0,0x80);
  x022_actor_turn_toward(1,0);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actor_turn_toward(0,0xc);
  x022_actor_turn_toward(1,0xc);
  x022_say(1,0x80);
  x022_actor_set_anim(0xc,3);
  x022_actor_wait_anim(0xc);
  x022_say(0xc,0x80);
  x022_actor_set_anim(0x4a,4);
  x022_actor_wait_anim(0x4a);
  x022_say(0x4a,0x80);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(0xf);
  x022_actor_set_anim(0xc,4);
  x022_actor_wait_anim(0xc);
  x022_say(0xc,0x80);
  x022_actor_boing(0,2);
  x022_wait(0xf);
  x022_actors_face_each_other(0,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0,0xc);
  x022_actor_turn_toward(1,0xc);
  x022_say(1,0x80);
  x022_actor_boing(0xc,2);
  x022_wait(0xf);
  x022_actor_set_anim(0xc,4);
  x022_actor_wait_anim(0xc);
  x022_actor_set_anim(0xc,4);
  x022_actor_wait_anim(0xc);
  x022_say(0xc,0x80);
  x022_actor_boing(0xc,2);
  x022_wait(0xf);
  x022_actors_face_each_other(1,0x4a);
  x022_wait(0xf);
  x022_actor_turn_toward(0x4a,0xc);
  x022_actor_turn_toward(1,0xc);
  x022_say(1,0x80);
  x022_actor_boing(0xc,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0xc,0x4a);
  x022_wait(0xf);
  x022_actor_turn_toward(0xc,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0xc,3);
  x022_actor_wait_anim(0xc);
  x022_wait(0xf);
  x022_actor_boing(0,1);
  x022_actor_boing(0x4a,1);
  x022_wait(0xf);
  x022_actors_face_each_other(0,0x4a);
  x022_wait(0xf);
  x022_actor_set_anim(0xc,4);
  x022_actor_wait_anim(0xc);
  x022_say(0xc,0x80);
  x022_actor_turn_toward(0,0xc);
  x022_actor_turn_toward(0x4a,0xc);
  x022_actor_turn_to(0xc,-0x4000);
  x022_wait(0x1e);
  x022_actor_set_anim(0,4);
  x022_actor_set_anim(1,4);
  x022_actor_set_anim(0x4a,4);
  x022_actor_wait_anim(0x4a);
  x022_wait(0xf);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x1000000,0x2700000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x1000000,0x2700000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EBAC) void f_0605EBAC(void)
{
  x002_cutscene_begin();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0xf);
  x022_actor_turn_toward(0x42,0);
  x022_actor_turn_toward(0x43,0);
  x022_actor_boing(0x42,2);
  x022_actor_boing(0x43,2);
  (*(volatile u32 *)0x06023B04) = 0x991;
  x022_say(0x43,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECA8) void f_0605ECA8(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6060dec;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    (*(volatile u8 *)0x06060DF4) = 1;
    (*(volatile u8 *)0x06060DF5) = 1;
    goto LAB_0605ed1a;
  case 2:
    puVar2 = (undefined1 *)0x6060df8;
    break;
  case 3:
    puVar2 = (undefined1 *)0x6060df9;
    break;
  case 4:
    puVar2 = (undefined1 *)0x6060dfa;
    break;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6060dec;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605ed1a;
  }
  *puVar2 = 1;
LAB_0605ed1a:
  (*(volatile s16 *)0x06060DE8) = 4;
  (*(volatile s16 *)0x06060DE4) = 4;
  (*(volatile s16 *)0x06060DEA) = -1;
  (*(volatile s16 *)0x06060DE6) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6060dec);
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06060DE4)) {
          (*(volatile s16 *)0x06060DE4) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06060DE6) < iVar7) {
          (*(volatile s16 *)0x06060DE6) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x06060DE8)) {
          (*(volatile s16 *)0x06060DE8) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x06060DEA) < iVar5) {
          (*(volatile s16 *)0x06060DEA) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x06060DE4) == 3) {
    (*(volatile s16 *)0x06060DE8) = 0;
    (*(volatile s16 *)0x06060DE4) = 0;
    (*(volatile s16 *)0x06060DEA) = 0x800;
    (*(volatile s16 *)0x06060DE6) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06060DE4) = (*(volatile s16 *)0x06060DE4) * 0x200;
    (*(volatile s16 *)0x06060DE6) = ((*(volatile s16 *)0x06060DE6) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06060DEA);
    (*(volatile s16 *)0x06060DEA) = (4 - (*(volatile s16 *)0x06060DE8)) * 0x200;
    (*(volatile s16 *)0x06060DE8) = sVar1 * 0x200;
    s1st_0CE84(0x6060dec);
  }
  return;
}

