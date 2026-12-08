/* X1STAMP.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_0605E078 ((s32 (*)())FN(0x0605E078))
#define f_0605EBE0 ((s32 (*)())FN(0x0605EBE0))
#define f_0605F3E0 ((s32 (*)())FN(0x0605F3E0))
#define f_06060854 ((s32 (*)())FN(0x06060854))
#define f_060608EC ((s32 (*)())FN(0x060608EC))
#define f_06060964 ((s32 (*)())FN(0x06060964))
#define f_06060A1C ((s32 (*)())FN(0x06060A1C))
void f_0605E084(void);
void f_0605E0F4(void);
void f_0605E204(void);
void f_0605E314(void);
void f_0605E5AC(void);
void f_0605E670(void);
void f_0605E748(void);
void f_0605E7B8(void);
void f_0605E898(void);
void f_0605E978(void);
void f_0605EA20(void);
undefined4 f_0605EAD4(void);
void f_0605F1D0(int param_1,undefined4 param_2,undefined2 param_3);
void f_0605F234(void);

ORIG(0x0605E084) void f_0605E084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0x14);
  (*(volatile u32 *)0x06023B04) = 0x9a9;
  x022_say(0x41,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ab;
  }
  x022_say(0x41,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0F4) void f_0605E0F4(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060A1C(0xac,0x10000000,0x10000000);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2900000,0x4100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,-0x4000);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xfffb0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6061c30);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E204) void f_0605E204(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060A1C(0xa8,0x10000000,0x10000000);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3700000,0x4100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0x4000);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xfffb0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6061c30);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E314) void f_0605E314(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4700000,0x3700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xfffb0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  x022_actor_run_script(0x14,0x6061c30);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5AC) void f_0605E5AC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_060608EC(0xa2,0x6063158);
  f_06060964(0xa2);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4100000,0x4f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E670) void f_0605E670(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  f_060608EC(0xa6,0x60631b8);
  f_060608EC(0xa7,0x6063158);
  f_06060964(0xa6);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4100000,0x2f20000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E748) void f_0605E748(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x022_actor_get(0x14);
  iVar2 = x002_flag_test(0x2ff);
  if (((iVar2 == 0) && (*(int *)(iVar1 + 0xc) + 0xfcefffffU < 0x5fffff)) &&
     (*(int *)(iVar1 + 0x14) + 0xfb2fffffU < 0x5fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x10;
    (*(volatile u32 *)0x060620FC) = 0;
    s1st_task_remove(FN(0x0605E748));
  }
  return;
}

ORIG(0x0605E7B8) void f_0605E7B8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_set_speed(0x43,0x40000,0x20000);
  x022_actor_set_speed(0x44,0x40000,0x20000);
  x022_actor_set_speed(0x45,0x40000,0x20000);
  x022_actor_run_script(0x43,0x6061c70);
  x022_actor_run_script(0x44,0x6061c70);
  x022_actor_run_script(0x45,0x6061c70);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x3300000,0x5f00000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x2d00000,0x5900000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x3700000,0x4500000);
  x002_flag_set(0x2ff);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E898) void f_0605E898(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_set_speed(0x43,0x40000,0x20000);
  x022_actor_set_speed(0x44,0x40000,0x20000);
  x022_actor_set_speed(0x45,0x40000,0x20000);
  x022_actor_run_script(0x43,0x6061cdc);
  x022_actor_run_script(0x44,0x6061cdc);
  x022_actor_run_script(0x45,0x6061cdc);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x3300000,0x4f00000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x3300000,0x5100000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x3500000,0x4f00000);
  x002_flag_set(0x2fe);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E978) void f_0605E978(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2fe);
  if (iVar1 == 1) {
    iVar1 = x022_actor_get(0x43);
    if ((((int)0xfffaffff < *(int *)(iVar1 + 0x10)) &&
        (iVar1 = x022_actor_get(0x44), (int)0xfffaffff < *(int *)(iVar1 + 0x10))) &&
       (iVar1 = x022_actor_get(0x45), (int)0xfffaffff < *(int *)(iVar1 + 0x10))) {
      x002_flag_clear(0x2ff);
      x002_flag_clear(0x2fe);
      x022_actor_run_script(0x43,0x6061d84);
      x022_actor_run_script(0x44,0x6061d84);
      x022_actor_run_script(0x45,0x6061d84);
      iVar1 = x022_actor_get(0x43);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
      iVar1 = x022_actor_get(0x44);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
      iVar1 = x022_actor_get(0x45);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
    }
  }
  return;
}

ORIG(0x0605EA20) void f_0605EA20(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2ff);
  if (iVar1 == 1) {
    iVar1 = x022_actor_get(0x43);
    if (*(int *)(iVar1 + 0x10) < (int)0xff380001) {
      x022_actor_run_script(0x43,0x6061d3c);
      x022_actor_run_script(0x44,0x6061d3c);
      x022_actor_run_script(0x45,0x6061d3c);
      iVar1 = x022_actor_get(0x43);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      iVar1 = x022_actor_get(0x43);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      iVar1 = x022_actor_get(0x44);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      iVar1 = x022_actor_get(0x44);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      iVar1 = x022_actor_get(0x45);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      iVar1 = x022_actor_get(0x45);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    }
  }
  return;
}

ORIG(0x0605EAD4) undefined4 f_0605EAD4(void)
{
  int iVar1;
  
  iVar1 = f_06060854(0xe3);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_06060854(0xe2);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x002_cutscene_begin();
  s1st_debug_print(0x605eacc,0,9);
  iVar1 = x022_actor_get(0x43);
  s1st_debug_print_hex(*(int *)(iVar1 + 0x18),0,10);
  s1st_task_add(FN(0x0605E748),0x100);
  x002_cutscene_end();
  (*(volatile u16 *)0x060FFDA0) = 0x2024;
  f_0605E06C(0);
  s1st_E590(0x42);
  s1st_set_sys_byte(-7,0);
  s1st_set_sys_byte(5,0xf);
  x003_cursor_colour(0);
  f_0605F3E0(4,4,4);
  iVar1 = x002_flag_test(0x873);
  if (iVar1 == 0) {
    f_06060A1C(0x400e,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    f_0605EBE0();
  }
  return 0;
}

ORIG(0x0605F1D0) void f_0605F1D0(int param_1,undefined4 param_2,undefined2 param_3)
{
  int iVar1;
  undefined2 *puVar2;
  
  f_0605E078(0x25e59c00);
  s1st_E590(0x52);
  f_0605E06C(0x10);
  s1st_set_sys_byte(5,(u8)(param_1));
  x003_cursor_colour(1);
  puVar2 = (undefined2 *)0x25f00600;
  iVar1 = 0;
  do {
    *puVar2 = param_3;
    iVar1 = iVar1 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar1 < 0xf0);
  return;
}

ORIG(0x0605F234) void f_0605F234(void)
{
  (*(volatile u16 *)0x060FFDA0) = 0x2024;
  f_0605E06C(0);
  s1st_E590(0x42);
  s1st_set_sys_byte(-7,0);
  s1st_set_sys_byte(5,0);
  x003_cursor_colour(0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#undef f_0605EBE0
void f_0605EBE0(void);
void f_0605F27C(void);

ORIG(0x0605EBE0) void f_0605EBE0(void)
{
  /* funcdiff: --stub 06070474=0,060701E0=0,06070150=0x060E0000,060701D4=0,06070168=0,060701B0=0,0607015C=0,060701EC=0,060701F8=0,060701BC=0,06070198=0,06070180=0,0607018C=0,0607006C=0,06070204=0,0607027C=0,06070264=0,060702B8=0,06070354=0,06070030=0,060700E4=0,06070360=0,06070000=0,0602A330=0,0602A33C=0,06014260=0,06014090=0,06043D9C=0,0600E59C=0 --nargs 06070474=2,060701E0=2,06070150=1,060701D4=2,06070168=2,060701B0=2,0607015C=3,060701EC=2,060701F8=2,060701BC=1,06070198=1,06070180=1,0607018C=3,0607006C=1,06070204=2,0607027C=4,06070264=2,060702B8=2,06070354=3,06070030=2,060700E4=2,06070360=3,06070000=1,0602A330=0,0602A33C=0,06014260=2,06014090=0,06043D9C=1,0600E59C=2 */
  /* cutscene: the waits, camera and fades never finish in the grid; stubbed, every call's arguments are compared in order */
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  word *pwVar4;
  uint uVar5;
  dword dVar6;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x16;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0xffff;
  iVar3 = x002_get_unit_record(0x16);
  if (CLS_REC((u8 *)iVar3) == '$') {
    (*(volatile u16 *)0x06062184) = 0x9d;
    (*(volatile u16 *)0x0606219C) = 0x9e;
  }
  x002_flag_set(0x871);
  x002_cutscene_begin();
  x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x278000);
  s1st_load_wait();
  x022_actors_add(0x606216c);
  x022_camera_set_speed(0x10000,0x8000);
  x022_camera_move(0x2100000,-1,0x4e00000,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0xcccd;
  *puVar1 = *puVar2;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(puVar1 + 2) = 0xfe800000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe800000;
  iVar3 = x022_actor_get(0x14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x16);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x46);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x47);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x022_actor_run_script(0x3d,0x6062638);
  x022_actor_run_script(0x3e,0x6062638);
  x022_actor_run_script(0x3f,0x6062638);
  x022_actor_run_script(0x40,0x6062638);
  x022_actor_run_script(0x41,0x6062638);
  x022_actor_run_script(0x42,0x6062638);
  s1st_sound_cmd(0x27b);
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  x022_set_color_base(0xaa,0xb4,0xa0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x10);
  x022_fade_color(0,0,0);
  x022_wait(0x30);
  x022_actor_set_anim(0x46,0);
  x022_actor_set_anim(0x47,0);
  f_060608EC(0xa3,0x6063158);
  f_06060964(0xa3);
  iVar3 = x022_actor_get(0x16);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x16);
  *(dword *)(iVar3 + 0x34) = 0x18000;
  iVar3 = x022_actor_get(0x16);
  *(dword *)(iVar3 + 0x38) = 0x18000;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x2500000,0x4e00000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  iVar3 = x022_actor_get(0x16);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x46);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_set_anim(0x46,3);
  x022_wait(0x28);
  x022_actor_run_script(0x46,0x6062100);
  (*(volatile u32 *)0x06023B04) = 0x99e;
  x022_say(0x16,0x80);
  x022_wait(0x10);
  x022_actor_wait_script(0x46);
  iVar3 = x022_actor_get(0x46);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x16);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_wait(0x18);
  x022_actor_boing(0x16,1);
  x022_wait(0x20);
  x022_actor_turn_toward(0x16,0x3d);
  x022_wait(0xc);
  x022_actor_balloon(0x16,0);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x16,1);
  x022_wait(0x20);
  x022_camera_move(0x2500000,-1,0x4e00000,1);
  x022_camera_yaw_to(0xffdc0000,0x40);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  *(undefined4 *)((*(s16 *volatile *)0x0603CA80) + 8) = 0x20;
  *(dword *)(puVar1 + 2) = 0xfe000000;
  x022_wait(6);
  iVar3 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_wait(0x54);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actor_balloon(0x3d,7);
  x022_actor_balloon(0x3e,7);
  x022_wait(0x18);
  x022_actor_turn_toward(0x3d,0x16);
  x022_actor_turn_toward(0x3e,0x16);
  x022_wait(0x10);
  x022_actor_boing(0x16,1);
  x022_wait(0x20);
  iVar3 = x022_actor_get(0x16);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x47);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_set_anim(0x47,3);
  x022_wait(0x1e);
  x022_say(0x16,0x80);
  iVar3 = x022_actor_get(0x47);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x16);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_wait(0x10);
  x022_actors_face_each_other(0x3d,0x3e);
  x022_wait(0x20);
  f_0605F1D0(0,0,0x8000);
  uVar5 = 0;
  s1st_sound_cmd(0xf2);
  dVar6 = 0x10000;
  do {
    ((s32 (*)())0x06043D9C)(dVar6);
    s1st_set_sys_byte(5,(u16)(uVar5 & 0xffff));
    dVar6 = dVar6 - 0x800;
    if (uVar5 == 5) {
      x002_flag_set(0x111);
    }
    if (uVar5 == 8) {
      x022_actor_sprite_mode(0x3d,2);
      x022_actor_sprite_mode(0x3e,2);
      x022_actor_sprite_mode(0x3f,2);
      x022_actor_sprite_mode(0x40,2);
      x022_actor_sprite_mode(0x41,2);
      x022_actor_sprite_mode(0x42,2);
    }
    if (uVar5 == 10) {
      x002_flag_set(0x111);
    }
    x022_wait(2);
    uVar5 = uVar5 + 1;
    x002_flag_clear(0x111);
  } while ((int)uVar5 < 0x10);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  dVar6 = 0x8000;
  iVar3 = 0;
  do {
    ((s32 (*)())0x06043D9C)(dVar6);
    s1st_set_sys_byte(5,(u16)(0xfU - iVar3 & 0xffff));
    dVar6 = dVar6 + 0x800;
    if (iVar3 == 10) {
      x002_flag_set(0x111);
    }
    if (iVar3 == 8) {
      x022_actor_sprite_mode(0x3d,0);
      x022_actor_sprite_mode(0x3e,0);
      x022_actor_sprite_mode(0x3f,0);
      x022_actor_sprite_mode(0x40,0);
      x022_actor_sprite_mode(0x41,0);
      x022_actor_sprite_mode(0x42,0);
    }
    if (iVar3 == 0xf) {
      x002_flag_set(0x111);
    }
    x022_wait(1);
    iVar3 = iVar3 + 1;
    x002_flag_clear(0x111);
  } while (iVar3 < 0x10);
  s1st_sound_cmd(0xf3);
  f_0605F234();
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(0x10);
  x022_actor_set_speed(0x16,0x40000,0x20000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x1f00000,0x4e00000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  asm volatile("");
}

ORIG(0x0605F27C) void f_0605F27C(void)
{
  /* funcdiff: --stub 06070150=0x060E0000,060701B0=0,06070198=0,0607018C=0,060700E4=0,0602A330=0,0602A33C=0 --nargs 06070150=1,060701B0=2,06070198=1,0607018C=3,060700E4=2,0602A330=0,0602A33C=0 */
  /* cutscene: waits never finish in the grid; stubbed, every call's arguments are compared in order */
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_set_anim(0x14,1);
  iVar1 = x002_flag_test(0x3b3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a2;
  }
  else {
    iVar1 = x002_flag_test(0x3b4);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x9a3;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a4;
    }
  }
  x022_say(0x8b4,0x80);
  iVar1 = x022_actor_get(0x14);
  iVar1 = *(int *)(iVar1 + 0xc);
  x022_actor_set_anim(0x14,2);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  x022_actor_walk_to(0x14,(int)(short)((uint)iVar1 >> 0x10) << 0x10,0x6d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  asm volatile("");
}

