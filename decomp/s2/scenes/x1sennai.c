/* X1SENNAI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605FFC0 ((s32 (*)())FN(0x0605FFC0))
undefined4 f_0605E0E4(void);
void f_0605E194(void);
void f_0605E570(void);
void f_0605EAD8(void);

ORIG(0x0605E0E4) undefined4 f_0605E0E4(void)
{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 2) {
    s1st_sound_cmd(0x27f);
    f_0605E194();
    uVar2 = 3;
  }
  else if (sVar1 == 3) {
    iVar3 = 0;
    do {
      f_0605FFC0(iVar3 + 0x4000,0x606170c);
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0xb);
    f_0605E570();
    uVar2 = 4;
  }
  else {
    iVar3 = 0;
    if (sVar1 != 5) {
      return 0;
    }
    do {
      f_0605FFC0(iVar3 + 0x4000,0x606170c);
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0xb);
    f_0605EAD8();
    uVar2 = 6;
  }
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = uVar2;
  return 0;
}

ORIG(0x0605E194) void f_0605E194(void)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  word *pwVar4;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x1d;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0xffff;
  x002_cutscene_begin();
  x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x278000);
  s1st_load_wait();
  x022_cutscene_start(0x606107c);
  x022_camera_move(0x1f00000,-1,0x1f00000,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0x7777;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar3 = x022_camera_obj();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  iVar3 = x022_actor_get(0x1d);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x1d);
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  iVar3 = x022_actor_get(0x1d);
  *(dword *)(iVar3 + 0x10) = 0xff800000;
  iVar3 = x022_actor_get(0x14);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x38);
  (*(volatile u32 *)0x06023B04) = 0x9ce;
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0xf00000,0xff800000,0x2300000,1);
  x022_camera_yaw_to(0xffb80000,0x20);
  x022_camera_wait();
  x022_camera_wait_rotate();
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_to(0x3e,0);
  x022_wait(0x10);
  x022_actor_turn_toward(0x3d,0x3f);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_camera_set_speed(0x100000,0x80000);
  x022_camera_move(0x2f00000,0xff800000,0x2300000,1);
  x022_camera_yaw_to(0x480000,0x20);
  x022_camera_wait();
  x022_camera_wait_rotate();
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_actor_turn_to(0x3e,0);
  x022_wait(0x10);
  x022_camera_move(0x1f00000,0xffe00000,0x1f00000,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0x7777;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1f00000,0x2300000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x1d);
  x022_camera_set_speed(0xc0000,0x60000);
  x022_camera_move(0x1f00000,0xffe00000,0x500000,1);
  x022_camera_yaw_to(0xa80000,0x23);
  x022_camera_wait();
  x022_camera_wait_rotate();
  x022_say(0x1d,0x80);
  x022_actor_run_script(0x1d,0x6061028);
  x022_actor_wait_script(0x1d);
  x022_wait(0x20);
  x022_actor_turn_to(0x1d,0);
  x022_say(0x1d,0x80);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_wait(0x18);
  x022_say(0x3d,0x80);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E570) void f_0605E570(void)
{
  u32 pipe_frame[22];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  short *psVar4;
  short *psVar5;
  int iVar6;
  word *pwVar7;
  short *psVar8;
  short *psVar9;
  int iVar10;
  int iVar11;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0x1d;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1E)) = 1;
  psVar9 = ((short *)((u8 *)pipe_frame + 0x20));
  ((short *)((u8 *)pipe_frame + 0x20))[0] = 0x1d;
  ((short *)((u8 *)pipe_frame + 0x20))[1] = 0;
  ((short *)((u8 *)pipe_frame + 0x20))[2] = 0x1d;
  ((short *)((u8 *)pipe_frame + 0x20))[3] = 0;
  ((short *)((u8 *)pipe_frame + 0x20))[4] = 0x1d;
  ((short *)((u8 *)pipe_frame + 0x20))[5] = 0;
  ((short *)((u8 *)pipe_frame + 0x20))[6] = 0xffff;
  iVar11 = 0;
  x002_cutscene_begin();
  (*(code *)0x2431230)(2,((short *)((u8 *)pipe_frame + 0x0)));
  ((short *)((u8 *)pipe_frame + 0x14))[0] = 0xffff;
  ((short *)((u8 *)pipe_frame + 0x14))[1] = 0xffff;
  ((short *)((u8 *)pipe_frame + 0x14))[2] = 0xffff;
  iVar10 = 0;
  iVar6 = 0x78;
  do {
    sVar1 = *psVar5;
    if ((sVar1 == -1) || (iVar11 == 3)) break;
    if ((sVar1 != 0x1d) && ((ushort)(sVar1 - 0x15U) < 0x13)) {
      *(short *)((int)psVar4 + 0x14) = sVar1;
      *(short *)(iVar6 + 0x6061190) = sVar1;
      *psVar9 = sVar1;
      psVar9 = psVar9 + 2;
      iVar6 = iVar6 + 0x18;
      psVar4 = (short *)((int)psVar4 + 2);
      iVar11 = iVar11 + 1;
    }
    iVar10 = iVar10 + 1;
    psVar5 = psVar5 + 1;
  } while (iVar10 < 10);
  *(undefined2 *)((iVar11 + 5) * 0x18 + 0x6061190) = 0xffff;
  ((short *)((u8 *)pipe_frame + 0x20))[iVar11 * 2] = -1;
  x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x1C)),0x250000);
  s1st_load_wait();
  x022_cutscene_start(0x6061190);
  x022_camera_move(0x1f00000,-1,0x2b00000,0);
  puVar3 = (*(s16 *volatile *)0x0603CA80);
  pwVar7 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar7 = 0;
  puVar2 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar7 = 0x1111;
  *puVar2 = *puVar3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar6 = x022_camera_obj();
  *(undefined1 *)(iVar6 + 0x5d) = 0;
  iVar6 = x022_actor_get(0x14);
  *(undefined1 *)(iVar6 + 0x5c) = 0;
  iVar6 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar6 + 0x5c) = 0;
  iVar6 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar6 + 0x5c) = 0;
  iVar6 = x022_actor_get(0x40);
  *(undefined1 *)(iVar6 + 0x5c) = 0;
  x022_actor_set_anim(0x3e,3);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9f9;
  x022_say(0x3d,0x80);
  x022_say(0x1d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_actor_boing(0x3e,3);
  x022_actor_wait_script(0x3e);
  x022_say(0x3d,0x80);
  iVar6 = 0;
  if (0 < iVar11) {
    do {
      x022_actor_boing((int)*(short *)((int)psVar8 + 0x14),1);
      iVar6 = iVar6 + 1;
      psVar8 = (short *)((int)psVar8 + 2);
    } while (iVar6 < iVar11);
  }
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_say(0x1d,0x80);
  x022_actor_boing(0x3e,3);
  x022_say(0x3d,0x80);
  s1st_sound_cmd(0x33);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_actor_set_anim(0x3e,2);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_wait(0x22);
  x022_actor_boing(0x3e,2);
  x022_wait(0x22);
  iVar6 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar6 + 0x5c) = 1;
  iVar6 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar6 + 0x5c) = 0;
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_set_speed(0x1d,0x80000,0x40000);
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x1f00000,0x2d00000);
  x022_actor_wait_move(0x1d);
  x022_actor_set_anim(0x1d,1);
  x022_actor_boing(0x3e,1);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_say(0x1d,0x80);
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x1f00000,0x2c00000);
  x022_actor_wait_move(0x1d);
  x022_actor_set_anim(0x1d,1);
  s1st_sound_cmd(0x222);
  iVar6 = x022_actor_get(0x40);
  *(undefined1 *)(iVar6 + 0x5c) = 1;
  x022_actor_set_anim(0x40,0);
  x022_wait(4);
  x022_actor_set_anim(0x40,1);
  x022_wait(9);
  iVar6 = x022_actor_get(0x40);
  *(undefined1 *)(iVar6 + 0x5c) = 0;
  x022_wait(0x18);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  iVar6 = x022_actor_get(0x1d);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x1f00000,0x2d00000);
  x022_actor_wait_move(0x1d);
  x022_actor_set_anim(0x1d,1);
  x022_wait(1);
  iVar6 = x022_actor_get(0x1d);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  x022_actor_turn_to(0x1d,0);
  x022_wait(0x18);
  x022_say(0x1d,0x80);
  s1st_sound_cmd(0x222);
  iVar6 = x022_actor_get(0x40);
  *(undefined1 *)(iVar6 + 0x5c) = 1;
  x022_actor_set_anim(0x40,0);
  x022_wait(4);
  x022_actor_set_anim(0x40,1);
  x022_wait(9);
  iVar6 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar6 + 0x5c) = 1;
  iVar6 = x022_actor_get(0x40);
  *(undefined1 *)(iVar6 + 0x5c) = 0;
  x022_wait(0x1e);
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_wait(0x10);
  x022_actor_turn_to(0x3f,-0x2000);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(0x20);
  x022_actor_set_speed(0x3d,0x20000,0x10000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1f00000,0x3500000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1d00000,0x3700000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1d00000,0x3900000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1f00000,0x3900000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3d,0);
  x022_wait(0x20);
  x022_say(0x1d,0x80);
  s1st_sound_cmd(0xf0);
  x022_wait(0x20);
  x002_flag_set(0x11a);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAD8) void f_0605EAD8(void)
{
  u32 pipe_frame[22];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  short *psVar4;
  short *psVar5;
  int iVar6;
  word *pwVar7;
  int a0;
  short *psVar8;
  short *psVar9;
  int iVar10;
  int iVar11;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0x1d;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1E)) = 1;
  psVar9 = ((short *)((u8 *)pipe_frame + 0x20));
  ((short *)((u8 *)pipe_frame + 0x20))[0] = 0x1d;
  ((short *)((u8 *)pipe_frame + 0x20))[1] = 0;
  ((short *)((u8 *)pipe_frame + 0x20))[2] = 0x1d;
  ((short *)((u8 *)pipe_frame + 0x20))[3] = 0;
  ((short *)((u8 *)pipe_frame + 0x20))[4] = 0x1d;
  ((short *)((u8 *)pipe_frame + 0x20))[5] = 0;
  ((short *)((u8 *)pipe_frame + 0x20))[6] = 0xffff;
  iVar11 = 0;
  x002_cutscene_begin();
  s1st_sound_cmd(0x31);
  (*(code *)0x2431230)(2,((short *)((u8 *)pipe_frame + 0x0)));
  ((short *)((u8 *)pipe_frame + 0x14))[0] = -1;
  ((short *)((u8 *)pipe_frame + 0x14))[1] = 0xffff;
  ((short *)((u8 *)pipe_frame + 0x14))[2] = 0xffff;
  iVar10 = 0;
  iVar6 = 0x150;
  do {
    sVar1 = *psVar5;
    if ((sVar1 == -1) || (iVar11 == 3)) break;
    if ((sVar1 != 0x1d) && ((ushort)(sVar1 - 0x15U) < 0x13)) {
      *(short *)((int)psVar4 + 0x14) = sVar1;
      *(short *)(iVar6 + 0x6061290) = sVar1;
      *psVar9 = sVar1;
      psVar9 = psVar9 + 2;
      iVar6 = iVar6 + 0x18;
      psVar4 = (short *)((int)psVar4 + 2);
      iVar11 = iVar11 + 1;
    }
    iVar10 = iVar10 + 1;
    psVar5 = psVar5 + 1;
  } while (iVar10 < 10);
  *(undefined2 *)((iVar11 + 0xe) * 0x18 + 0x6061290) = 0xffff;
  ((short *)((u8 *)pipe_frame + 0x20))[iVar11 * 2] = -1;
  x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x1C)),0x250000);
  iVar10 = 0;
  s1st_load_wait();
  x022_cutscene_start(0x6061290);
  x022_camera_move(0x1f00000,-1,0x2b00000,0);
  puVar3 = (*(s16 *volatile *)0x0603CA80);
  pwVar7 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar7 = 0;
  puVar2 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar7 = 0x888;
  *puVar2 = *puVar3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar6 = x022_camera_obj();
  *(undefined1 *)(iVar6 + 0x5d) = 0;
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  do {
    a0 = iVar10 + 0x3f;
    x022_actor_set_anim(a0,0);
    iVar6 = x022_actor_get(a0);
    *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 2;
    iVar6 = x022_actor_get(a0);
    iVar10 = iVar10 + 1;
    *(byte *)(iVar6 + 0x5c) = *(byte *)(iVar6 + 0x5c) | 0x40;
  } while (iVar10 < 0xb);
  iVar6 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar6 + 0x5d) = 0;
  iVar6 = x022_actor_get(0x3f);
  *(dword *)(iVar6 + 0x10) = *(int *)(iVar6 + 0x10) - 0x400000;
  iVar6 = x022_actor_get(0x40);
  *(undefined1 *)(iVar6 + 0x5d) = 0;
  iVar6 = x022_actor_get(0x40);
  *(dword *)(iVar6 + 0x10) = *(int *)(iVar6 + 0x10) + 0x600000;
  iVar6 = x022_actor_get(0x41);
  *(undefined1 *)(iVar6 + 0x5d) = 0;
  iVar6 = x022_actor_get(0x42);
  *(dword *)(iVar6 + 0x10) = *(int *)(iVar6 + 0x10) - 0x400000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0xa0e;
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x1d,0x80);
  s1st_sound_cmd(0x282);
  x022_wait(0x4e);
  x005_camera_shake(0x10000,8);
  s1st_sound_cmd(0x27f);
  f_0605FFC0(0x4000,0x60614e4);
  f_0605FFC0(0x4001,0x60614e4);
  f_0605FFC0(0x4002,0x6061484);
  f_0605FFC0(0x4003,0x60614a4);
  f_0605FFC0(0x4004,0x6061484);
  f_0605FFC0(0x4005,0x60614e4);
  f_0605FFC0(0x4006,0x6061444);
  f_0605FFC0(0x4007,0x6061484);
  f_0605FFC0(0x4008,0x60614e4);
  f_0605FFC0(0x4009,0x60614e4);
  f_0605FFC0(0x400a,0x6061484);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move(0x1f00000,-1,0x3700000,1);
  x022_camera_yaw_to(0xa80000,0x30);
  x022_camera_wait();
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_say(0x1d,0x80);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_say(0x1d,0x80);
  s1st_sound_cmd(0x26b);
  x022_wait(0x20);
  s1st_sound_cmd(0x26b);
  x022_actor_balloon(0x1d,7);
  x022_wait(0x20);
  x022_camera_move(0x1f00000,-1,0x2b00000,1);
  x022_camera_yaw_to(0xc0000,0x30);
  s1st_sound_cmd(0x26b);
  x022_actor_run_script(0x1d,0x6060fac);
  iVar6 = 0;
  if (0 < iVar11) {
    do {
      x022_actor_run_script((int)*(short *)((int)psVar8 + 0x14),0x6060fac);
      iVar6 = iVar6 + 1;
      psVar8 = (short *)((int)psVar8 + 2);
    } while (iVar6 < iVar11);
  }
  x022_wait(0x20);
  s1st_sound_cmd(0x26b);
  x022_wait(0x20);
  s1st_sound_cmd(0x26b);
  x022_wait(0x20);
  x022_actor_run_script(0x1d,0x606170c);
  x022_actor_turn_to(0x1d,0);
  iVar6 = 0;
  if (0 < iVar11) {
    do {
      x022_actor_run_script((int)((short *)((u8 *)pipe_frame + 0x14))[iVar6],0x606170c);
      x022_actor_turn_to((int)((short *)((u8 *)pipe_frame + 0x14))[iVar6],0);
      iVar6 = iVar6 + 1;
    } while (iVar6 < iVar11);
  }
  x022_say(0x1d,0x80);
  x022_say(0x3d,0x80);
  s1st_sound_cmd(0x26f);
  x022_wait(0xf);
  x022_actor_boing(0x1d,1);
  x022_wait(0x2d);
  x022_say(0x1d,0x80);
  iVar6 = 0;
  do {
    iVar6 = iVar6 + 1;
    s1st_sound_cmd(0x277);
    x022_wait(0x10);
  } while (5 >= iVar6);
  x022_actor_boing(0x1d,((s32)(5 < iVar6)));
  x022_actor_wait_script(0x1d);
  s1st_sound_cmd(0xf0);
  x022_say(0x1d,0x80);
  x022_say(0x3d,0x80);
  s1st_sound_cmd(0x16);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x10);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x10);
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x1d00000,0x2d00000);
  x022_actor_set_speed(0x3e,0x80000,0x40000);
  iVar6 = x022_actor_get(0x3e);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x1d00000,0x2f00000);
  x022_actor_wait_move(0x1d);
  x022_actor_turn_to(0x1d,0);
  x022_actor_set_anim(0x1d,1);
  iVar6 = x022_actor_get(0x3e);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x10);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  iVar6 = 0;
  s1st_sound_cmd(0xf0);
  x022_wait(0x10);
  s1st_sound_cmd(0x280);
  x022_wait(0x28);
  s1st_sound_cmd(0x281);
  x005_camera_shake(0x50000,8);
  do {
    x022_actor_run_script(iVar6 + 0x3f,0x6061268);
    x022_wait(4);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xb);
  x022_say(0x1d,0x80);
  (*(volatile u32 *)0x06023AF4) = 0x18;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),0x18);
  s1st_fade_wait();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  x022_wait(0x3c);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x002_flag_set(0x11a);
  x002_cutscene_end();
  return;
}

