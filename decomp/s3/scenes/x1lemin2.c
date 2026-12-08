/* X1LEMIN2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "blacksmith.h"   /* OPT_BLACKSMITH: BS_BACK_OF (the Gamble from behind the counter) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
void f_0605E1E4(void);
void f_0605E298(void);
void f_0605E31C(void);
void f_0605E3C8(void);

ORIG(0x0605E1E4) void f_0605E1E4(void)
{
  s32 bs_arg = BS_BACK_OF(0x4000);   /* the Blacksmith mod: spoken to from behind the counter */
  char cVar1;
  int a1;
  
  cVar1 = *(char *)((*(volatile u32 *)0x0602A054) + 0x102);
  a1 = 7;
  if (cVar1 == '\x01') {
    a1 = 0;
  }
  if (cVar1 == '\x02') {
    a1 = 0x14;
  }
  if (cVar1 == '\x03') {
    a1 = 7;
  }
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_file_load_wait(0x1dc,0x6078000);
  x022_actor_turn_toward(0x49,a1);
  x022_face_load(0x123);
  x022_portrait_open_face(0x123,0x2a,0x34,1,0x880);
  s1st_load_wait();
  x027_blacksmith(0xA0B | bs_arg);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E298) void f_0605E298(void)
{
  char cVar1;
  int a1;
  
  cVar1 = *(char *)((*(volatile u32 *)0x0602A054) + 0x102);
  a1 = 7;
  if (cVar1 == '\x01') {
    a1 = 0;
  }
  if (cVar1 == '\x02') {
    a1 = 0x14;
  }
  if (cVar1 == '\x03') {
    a1 = 7;
  }
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x988;
  x022_actors_face_each_other(0x45,a1);
  x022_wait(5);
  x022_say(0x45,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E31C) void f_0605E31C(void)
{
  char cVar1;
  int a1;
  
  cVar1 = *(char *)((*(volatile u32 *)0x0602A054) + 0x102);
  a1 = 7;
  if (cVar1 == '\x01') {
    a1 = 0;
  }
  if (cVar1 == '\x02') {
    a1 = 0x14;
  }
  if (cVar1 == '\x03') {
    a1 = 7;
  }
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x989;
  x022_actors_face_each_other(0x46,a1);
  x022_wait(5);
  x022_say(0x46,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3C8) void f_0605E3C8(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
  }
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 3U)) {
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
    x022_actor_set_pos(0x49,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7) {
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 9) {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E0BC(void);

ORIG(0x0605E0BC) void f_0605E0BC(void)
{
  char cVar1;
  int a1;
  
  cVar1 = *(char *)((*(volatile u32 *)0x0602A054) + 0x102);
  a1 = 7;
  if (cVar1 == '\x01') {
    a1 = 0;
  }
  if (cVar1 == '\x02') {
    a1 = 0x14;
  }
  if (cVar1 == '\x03') {
    a1 = 7;
  }
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,a1);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_set_class(0x47,0xd,0x9b0,0x9a7);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E150(void);

ORIG(0x0605E150) void f_0605E150(void)
{
  char cVar1;
  int a1;
  
  cVar1 = *(char *)((*(volatile u32 *)0x0602A054) + 0x102);
  a1 = 7;
  if (cVar1 == '\x01') {
    a1 = 0;
  }
  if (cVar1 == '\x02') {
    a1 = 0x14;
  }
  if (cVar1 == '\x03') {
    a1 = 7;
  }
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x48,a1);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_level_to(0x48,0x71,0x9dd,0x9a7);
  x002_cutscene_end();
  return;
}

