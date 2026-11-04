/* X1DLROOM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_0605F948 ((s32 (*)())0x0605F948)
#define f_0605F9E0 ((s32 (*)())0x0605F9E0)
#define f_0605FA58 ((s32 (*)())0x0605FA58)
#define f_060601F0 ((s32 (*)())0x060601F0)
undefined4 f_0605E0F4(void);
void f_0605E124(void);
void f_0605E1F8(void);
void f_0605E27C(void);
void f_0605E300(void);
void f_0605E384(void);
void f_0605E408(void);
void f_0605E594(void);
void f_0605E638(void);
undefined4 f_0605E6D4(void);
void f_0605E738(void);
void f_0605E87C(void);

ORIG(0x0605E0F4) undefined4 f_0605E0F4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_060601F0(3,0x5dc,0xf98);
  return uVar1;
}

ORIG(0x0605E124) void f_0605E124(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605F9E0(0x1ae,0x606326c);
  f_0605F9E0(0x1b0,0x606320c);
  f_0605FA58(0x1b0);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5800000,0x3f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1F8) void f_0605E1F8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F9E0(0x1bf,0x606320c);
    f_0605FA58(0x1bf);
    iVar1 = f_0605F948(0x1bf);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E27C) void f_0605E27C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F9E0(0x1bc,0x606326c);
    f_0605FA58(0x1bc);
    iVar1 = f_0605F948(0x1bc);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x202);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E300) void f_0605E300(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F9E0(0x1be,0x606320c);
    f_0605FA58(0x1be);
    iVar1 = f_0605F948(0x1be);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x203);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E384) void f_0605E384(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F9E0(0x1be,0x606326c);
    f_0605FA58(0x1be);
    iVar1 = f_0605F948(0x1be);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x203);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E408) void f_0605E408(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F9E0(0x1bd,0x606326c);
    f_0605FA58(0x1bd);
    iVar1 = f_0605F948(0x1bd);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x204);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E594) void f_0605E594(void)
{
  int iVar1;
  int a0;
  
  a0 = 0x4e;
  iVar1 = x002_flag_test(0xca1);
  if (iVar1 == 0) {
    a0 = 0x4d;
  }
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_file_load_wait(0x1dc,0x6078000);
  x022_actors_face_each_other(a0,7);
  x022_face_load(0x118);
  x022_portrait_open_face(0x118,0x2a,0x34,1,0x880);
  s1st_load_wait();
  x033_new_game();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E638) void f_0605E638(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xca1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
    x022_actors_face_each_other(7,0x44);
    x022_wait(5);
    iVar1 = 0x44;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x985;
    x022_actors_face_each_other(7,0x43);
    x022_wait(5);
    iVar1 = 0x43;
  }
  x022_say(iVar1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6D4) undefined4 f_0605E6D4(void)
{
  int iVar1;
  code *pcVar2;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xca1);
  if (iVar1 == 1) {
    x022_cutscene_start(0x6061e00);
    x022_set_talk(0x6062274);
    pcVar2 = (code *)0x605e87c;
  }
  else {
    pcVar2 = (code *)0x605e738;
  }
  (*pcVar2)();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E738) void f_0605E738(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
    iVar1 = x022_actor_get(0x4c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
    iVar1 = x022_actor_get(0x4b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7) {
    iVar1 = x022_actor_get(0x4d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 8U)) {
    iVar1 = x022_actor_get(0x44);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x45);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x46);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x47);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x48);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x49);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x4a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 10) {
    iVar1 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x3e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xb) {
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x40);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xc) {
    iVar1 = x022_actor_get(0x41);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x42);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 0xdU)) {
    iVar1 = x022_actor_get(0x43);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  return;
}

ORIG(0x0605E87C) void f_0605E87C(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
    iVar1 = x022_actor_get(0x4d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
    iVar1 = x022_actor_get(0x4c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7) {
    iVar1 = x022_actor_get(0x4e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 8U)) {
    iVar1 = x022_actor_get(0x43);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x44);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x45);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x46);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x47);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x48);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x49);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x4a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x4b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 10) {
    iVar1 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x3e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xb) {
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x40);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xc) {
    iVar1 = x022_actor_get(0x41);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x42);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 0xdU)) {
    iVar1 = x022_actor_get(0x4f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  return;
}

