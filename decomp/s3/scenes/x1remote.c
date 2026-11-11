/* X1REMOTE.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-03: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E444 ((s32 (*)())FN(0x0605E444))
#define f_0605F07C ((s32 (*)())FN(0x0605F07C))
#define f_06060BA4 ((s32 (*)())FN(0x06060BA4))
#define f_06060CBC ((s32 (*)())FN(0x06060CBC))
undefined4 f_0605E06C(void);
void f_0605E0DC(void);
void f_0605E33C(void);
void f_0605E878(void);
void f_0605ECB8(void);
void f_0605EFA8(int *param_1,int *param_2,short param_3,int param_4);
void f_0605F0E4(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  code *pcVar2;
  
  x002_cutscene_begin();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    iVar1 = x002_flag_test(0xc9c);
    if (iVar1 != 0) goto LAB_0605e0a4;
    x002_flag_set(0xc9c);
    pcVar2 = (code *)FN(0x0605E878);
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) goto LAB_0605e0a4;
    pcVar2 = (code *)FN(0x0605ECB8);
  }
  (*pcVar2)();
LAB_0605e0a4:
  f_0605E0DC();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E0DC) void f_0605E0DC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(800);
  if (iVar1 != 0) {
    f_06060CBC(0x3b,0x36,10,0x30,1,4);
    f_06060CBC(0x3a,0x3c,0xd,0x32,4,1);
  }
  iVar1 = x002_flag_test(0x321);
  if (iVar1 != 0) {
    x002_flag_set(0x281);
    x002_flag_set(0x284);
    f_06060CBC(0x3d,0x36,10,0x30,1,4);
    f_06060CBC(0x3a,0x3e,0xd,0x32,4,1);
  }
  iVar1 = x002_flag_test(0x322);
  if (iVar1 != 0) {
    f_06060CBC(0x3a,0x18,6,0x33,4,1);
    f_06060CBC(0x3a,0x12,0xb,0x30,5,1);
    f_06060CBC(0x38,1,0x12,0x2f,1,1);
    f_06060CBC(0x37,1,0x11,0x2f,1,4);
    f_06060CBC(0x3a,8,0xf,0x33,1,4);
  }
  iVar1 = x002_flag_test(0x323);
  if (iVar1 != 0) {
    x002_flag_set(0x282);
    x002_flag_clear(0x284);
    f_06060CBC(0x39,0x15,5,0x33,6,1);
    f_06060CBC(0x39,0xf,10,0x30,6,1);
    f_06060CBC(0x3d,1,0x12,0x2f,1,1);
    f_06060CBC(0x3c,1,0x11,0x2f,1,4);
    f_06060CBC(0x3b,4,0x10,0x32,1,1);
    f_06060CBC(0x3d,7,0xf,0x32,1,6);
  }
  iVar1 = x002_flag_test(0x324);
  if (iVar1 != 0) {
    f_06060CBC(0x18,1,10,0x29,1,2);
    f_06060CBC(0x15,3,7,0x2b,4,1);
    f_06060CBC(0x15,4,7,0x2c,1,2);
    f_06060CBC(0x12,6,4,0x2e,4,1);
    f_06060CBC(0x1c,1,0xe,0x29,4,1);
    f_06060CBC(0x1c,2,0xe,0x2a,1,2);
  }
  iVar1 = x002_flag_test(0x325);
  if (iVar1 != 0) {
    x002_flag_set(0x283);
    f_06060CBC(8,1,10,0x29,1,2);
    f_06060CBC(5,3,7,0x2b,4,1);
    f_06060CBC(5,4,7,0x2c,1,2);
    f_06060CBC(2,6,4,0x2e,4,1);
    f_06060CBC(0xd,1,0xe,0x29,4,1);
    f_06060CBC(0xd,2,0xe,0x2a,1,2);
  }
  return;
}

ORIG(0x0605E33C) void f_0605E33C(void)
{
  u32 pipe_frame[6];   /* the stack locals at Ghidra's offsets */
  uint uVar1;
  dword a0;
  dword a2;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x7c;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 0x14;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0x26;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 0xffff;
  x002_cutscene_begin();
  uVar1 = *(uint *)((*(volatile u32 *)0x0602A06C) + 0x18) & 0xf;
  if (uVar1 == 1) {
    a2 = 0x2900000;
  }
  else {
    if (uVar1 == 2) {
      a2 = 0x3300000;
      a0 = 0x1b00000;
      goto LAB_0605e398;
    }
    a2 = 0x3300000;
  }
  a0 = 0x2100000;
LAB_0605e398:
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  x022_camera_move(a0,-1,a2,1);
  x022_camera_wait();
  x022_wait(0x3c);
  (*(volatile u32 *)0x060647F4) = 0x290;
  (*(volatile u32 *)0x06064800) = 0x10;
  (*(volatile u32 *)0x060647FC) = 0x330;
  s1st_sound_cmd(0x261);
  f_06060BA4(&(*(undefined2 *)((u8 *)pipe_frame + 0x0)));
  f_0605E444();
  x022_wait(3);
  (*(volatile u8 *)0x060647F8) = 0xff;
  x022_wait(0x3c);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E878) void f_0605E878(void)
{
  u32 pipe_frame[26];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0x1f;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0x3d;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = 0x28;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x2b;
  (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = 0x170;
  (*(undefined4 *)((u8 *)pipe_frame + 0x18)) = 0x70;
  (*(undefined4 *)((u8 *)pipe_frame + 0x1C)) = 0x1b0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x20)) = 0x70;
  (*(undefined4 *)((u8 *)pipe_frame + 0x28)) = 0x50;
  (*(undefined4 *)((u8 *)pipe_frame + 0x30)) = 0x50;
  (*(undefined4 *)((u8 *)pipe_frame + 0x34)) = 400;
  (*(undefined4 *)((u8 *)pipe_frame + 0x38)) = 0x50;
  (*(undefined4 *)((u8 *)pipe_frame + 0x3C)) = 0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x24)) = (*(undefined4 *)((u8 *)pipe_frame + 0x1C));
  (*(undefined4 *)((u8 *)pipe_frame + 0x2C)) = (*(undefined4 *)((u8 *)pipe_frame + 0x14));
  s1st_DEC0(1);
  s1st_set_sys_byte(1,1);
  (*(volatile u32 *)0x06023B04) = 0xa44;
  x022_load_char_sprites(0x6062e14,0x240000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x022_actors_add(0x6062e24);
  x022_camera_move(0x1900000,-1,0xf00000,0);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xfe5c0000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1900000,0x700000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  f_0605EFA8(&(*(undefined4 *)((u8 *)pipe_frame + 0x14)),&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),0,5);
  x022_actor_run_script(0x28,0x6062cbc);
  s1st_wait_frames(10);
  x022_actor_run_script(0x28,0x6062cbc);
  x022_wait(8);
  x022_actor_stop(0x28);
  x022_actor_turn_to(0x28,0);
  (*(volatile u8 *)0x06065640) = 2;
  x022_actor_balloon(0x28,0);
  s1st_wait_frames(8);
  x022_say(0x28,0x80);
  f_0605F0E4();
  s1st_DEC0(0x10000);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  s1st_wait_frames(8);
  x022_say(0x2b,0x80);
  s1st_wait_frames(8);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x14);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_to(0x2b,0);
  x022_actor_turn_to(0x28,0);
  iVar2 = x022_actor_get(0x3e);
  uVar3 = *(undefined4 *)(iVar2 + 0x14);
  iVar2 = x022_actor_get(0x3e);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,-1,
                   (int)(short)((uint)uVar3 >> 0x10) << 0x10,1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x2000;
  x022_camera_wait();
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_balloon(0x3e,0);
  x022_wait(0xf);
  x022_say(0x3e,0x80);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_say(7,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_say(7,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  iVar2 = x022_actor_get(7);
  uVar3 = *(undefined4 *)(iVar2 + 0x14);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,-1,
                   (int)(short)((uint)uVar3 >> 0x10) << 0x10,1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6000;
  x022_camera_wait();
  x022_actor_turn_toward(0x1f,7);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605ECB8) void f_0605ECB8(void)
{
  u32 pipe_frame[15];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0x1f;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0x3d;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = 0x28;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x2b;
  s1st_sound_cmd(0x19);
  x022_wait(10);
  x022_load_char_sprites(0x6062ecc,0x240000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x022_actors_add(0x6062edc);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0xa58;
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x2b,4);
  x022_say(0x2b,0x80);
  x022_actor_wait_anim_id(0x2b,4);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x28,0x2b);
  x022_say(0x28,0x80);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_actor_set_anim(0x2b,4);
  x022_actor_wait_anim(0x2b);
  x022_say(0x2b,0x80);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_actor_turn_toward(0x2b,7);
  x022_say_keep(0x2b,0x80);
  x022_actor_turn_toward(7,0x2b);
  iVar2 = x022_ask_yes_no(7,0);
  if (iVar2 == 0) {
    x022_actor_turn_toward(0x1f,0x2b);
    x022_actor_set_anim(0x1f,3);
    x022_say(0x1f,0x80);
    x022_actor_wait_anim_id(0x1f,3);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0xa5f;
    x022_actor_turn_toward(0x1f,0x2b);
    x022_actor_set_anim(0x1f,4);
    x022_say(0x1f,0x80);
    x022_actor_wait_anim_id(0x1f,4);
  }
  (*(volatile u32 *)0x06023B04) = 0xa60;
  x022_actor_turn_toward(7,0x1f);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_actor_turn_toward(0x1f,7);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,0);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  f_0605F07C(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),5);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1900000,0x3900000);
  x022_wait(0x1c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605EFA8) void f_0605EFA8(int *param_1,int *param_2,short param_3,int param_4)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  piVar2 = param_2;
  if (0 < param_4) {
    do {
      x022_actor_set_speed(*piVar2,0x40000,0x20000);
      iVar1 = x022_actor_get(7);
      if (iVar1 != 0) {
        x022_actor_set_pos(*piVar2,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
      }
      iVar1 = x022_actor_get(*piVar2);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
      x022_actor_walk_to(*piVar2,*param_1 << 0x10,param_1[1] << 0x10);
      iVar3 = iVar3 + 1;
      param_1 = param_1 + 2;
      piVar2 = piVar2 + 1;
    } while (iVar3 < param_4);
  }
  iVar3 = 0;
  if (0 < param_4) {
    do {
      x022_actor_wait_move(*param_2);
      iVar1 = x022_actor_get(*param_2);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
      x022_actor_set_anim(*param_2,1);
      iVar1 = *param_2;
      param_2 = param_2 + 1;
      x022_actor_turn_to(iVar1,(int)param_3);
      iVar3 = iVar3 + 1;
    } while (iVar3 < param_4);
  }
  return;
}

ORIG(0x0605F0E4) void f_0605F0E4(void)
{
  s1st_set_sys_byte(1,1);
  s1st_wait_frames(0xc);
  s1st_set_sys_byte(1,2);
  s1st_wait_frames(0xc);
  s1st_set_sys_byte(1,3);
  s1st_wait_frames(0xc);
  s1st_set_sys_byte(1,4);
  s1st_wait_frames(0xc);
  (*(volatile u8 *)0x06065640) = 1;
  s1st_set_sys_byte(1,5);
  s1st_wait_frames(0xc);
  s1st_set_sys_byte(1,6);
  s1st_wait_frames(0xc);
  s1st_set_sys_byte(1,7);
  s1st_wait_frames(0xc);
  s1st_set_sys_byte(1,8);
  s1st_wait_frames(0xc);
  s1st_set_sys_byte(1,9);
  s1st_wait_frames(8);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_C9F4 ((s32 (*)())FN1ST(0x0600C9F4))
void f_0605E4C8(void);

ORIG(0x0605E4C8) void f_0605E4C8(void)
{
  int quad[8];
  int pt[3];
  int *wp;
  int *p;
  int i;
  int j;
  int k;
  int off;
  int ret;
  char *q;
  int iVar1;
  uint uVar2;
  int iVar3;
  word wVar4;
  char *pcVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  
  if ((*(volatile s8 *)0x060647F8) != -1) {
    i = 0;
    piVar6 = (int *)0x6063f30;
    do {
      if ((*(char *)(piVar6 + 6) == -1) && (iVar7 = s1st_rand_n(100), iVar7 < (*(volatile s8 *)0x060647F0) + 1)) {
        *piVar6 = (*(volatile u32 *)0x060647F4) << 0x10;
        piVar6[1] = (*(volatile u32 *)0x06064800) * -0x10000;
        piVar6[2] = (*(volatile u32 *)0x060647FC) << 0x10;
        uVar2 = s1st_rand16();
        piVar6[3] = (10 - (uVar2 + ((int)uVar2 / 0x14 + ((int)uVar2 >> 0x1f) +
                                   (uint)((uVar2 & 0x80000000) != 0)) * -0x14)) * 0x10000;
        uVar2 = s1st_rand16();
        piVar6[4] = (uVar2 + ((int)uVar2 / 5 + ((int)uVar2 >> 0x1f) +
                             (uint)((uVar2 & 0x80000000) != 0)) * -5 + 10) * -0x10000;
        uVar2 = s1st_rand16();
        piVar6[5] = (10 - (uVar2 + ((int)uVar2 / 0x14 + ((int)uVar2 >> 0x1f) +
                                   (uint)((uVar2 & 0x80000000) != 0)) * -0x14)) * 0x10000;
        uVar2 = s1st_rand16();
        *(char *)(piVar6 + 6) =
             (char)uVar2 +
             ((char)((int)uVar2 / 0x3c) + (char)((int)uVar2 >> 0x1f) + ((uVar2 & 0x80000000) != 0))
             * -0x3c + '\x1e';
        uVar2 = s1st_rand16();
        uVar2 = uVar2 + ((int)uVar2 / 5 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) * -5;
        if (uVar2 <= 4) {
          wVar4 = 0xd7b3;
          if (uVar2 == 0) wVar4 = 0xd314;
          __asm__ volatile("");
          if (uVar2 == 1) wVar4 = 0xfa92;
          __asm__ volatile("");
          if (uVar2 == 2) wVar4 = 0xfff4;
          __asm__ volatile("");
          if (uVar2 == 3) wVar4 = 0xd2b5;
          *(word *)((int)piVar6 + 0x1a) = wVar4;
        }
        if ('\0' < (*(volatile s8 *)0x060647F0)) {
          (*(volatile u8 *)0x060647F0) = (*(volatile u8 *)0x060647F0) + -1;
        }
        if ((*(volatile s8 *)0x060647F0) < '\0') {
          (*(volatile u8 *)0x060647F0) = '\0';
        }
      }
      piVar6 = piVar6 + 7;
      i = i + 1;
    } while (i < 0x50);
  }
  i = 0;
  j = 0;
  do {
    p = (int *)(0x6063f30 + j);
    if (-1 < *(char *)(0x6063f48 + j)) {
      p[0] = p[0] + p[3];
      p[1] = p[1] + p[4];
      p[2] = p[2] + p[5];
      p[4] = p[4] + 0x10000;
      s1st_15676();
      s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
      k = 0;
      off = 0;
      wp = quad;
      do {
        k = k + 1;
        s1st_15676();
        s1st_slTranslate(p[0],p[1],p[2]);
        iVar3 = s1st_rand16();
        s1st_09A64((int)(short)iVar3);
        iVar3 = s1st_rand16();
        s1st_09ADC((int)(short)iVar3);
        s1st_slCalcPoint(*(int *)(off + 0x6064810),0,*(int *)(off + 0x6064814),(int)pt);
        off = off + 8;
        s1st_15650();
        ret = s1st_C9F4((int)pt,(int)wp);
        wp = wp + 2;
      } while (k < 4);
      s1st_15650();
      (*(volatile u16 *)0x06062E00) = (u16)quad[0];
      (*(volatile u16 *)0x06062E02) = (u16)quad[1];
      (*(volatile u16 *)0x06062E04) = (u16)quad[2];
      (*(volatile u16 *)0x06062E06) = (u16)quad[3];
      (*(volatile u16 *)0x06062E08) = (u16)quad[4];
      (*(volatile u16 *)0x06062E0A) = (u16)quad[5];
      (*(volatile u16 *)0x06062E0C) = (u16)quad[6];
      (*(volatile u16 *)0x06062E0E) = (u16)quad[7];
      (*(volatile u16 *)0x06062DFA) = *(u16 *)((int)p + 0x1a);
      s1st_05544(0x6062df4,ret + 0x800000);
      if ((*(volatile s8 *)0x060647F8) == -1) {
        (*(volatile u8 *)0x060647F8) = -2;
      }
      if ((int)(*(volatile u32 *)0x06064800) * -0x10000 < p[1]) {
        *(char *)((int)p + 0x18) = 0xff;
      }
      q = (char *)((int)p + 0x18);
      if (-1 < *q) {
        *q = *q + -1;
      }
      if (((*(volatile s8 *)0x060647F8) == -2) && (*q == -1)) {
        (*(volatile u8 *)0x060647F8) = -1;
      }
    }
    j = j + 0x1c;
    i = i + 1;
  } while (i < 0x50);
  if ((*(volatile s8 *)0x060647F8) == -1) {
    s1st_task_remove(FN(0x0605E4C8));
  }
  if ((*(volatile s8 *)0x060647F8) == -2) {
    (*(volatile u8 *)0x060647F8) = -1;
  }
  return;
}

