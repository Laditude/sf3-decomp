/* X1HOME.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
void f_0605E0DC(void);

ORIG(0x0605E0DC) void f_0605E0DC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x022_actor_turn_toward(0x3e,0);
  x022_say_keep(0x3e,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,0);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EEE4 ((s32 (*)())FN(0x0605EEE4))
#define f_0605EF7C ((s32 (*)())FN(0x0605EF7C))
#define f_0605F0AC ((s32 (*)())FN(0x0605F0AC))
undefined4 f_0605E094(void);
void f_0605E160(void);

ORIG(0x0605E094) undefined4 f_0605E094(void)
{
  int iVar1;
  int a0;
  
  a0 = 0x419;
  iVar1 = x002_flag_test(0x419);
  if (iVar1 == 0) {
    f_0605E160();
  }
  else {
    a0 = 0x41b;
    iVar1 = x002_flag_test(0x41b);
    if (iVar1 != 0) {
      return 0;
    }
  }
  x002_flag_set(a0);
  return 0;
}

ORIG(0x0605E160) void f_0605E160(void)
{
  int iVar1;
  s32 t;
  word *pwVar3;
  undefined4 uVar4;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  *(*(s16 *volatile *)0x0603CA80) = 0xf200;
  x022_camera_set_speed(0xc0000,0x8000);
  iVar1 = f_0605EEE4(0xa6);
  uVar4 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = f_0605EEE4(0xa6);
  f_0605F0AC(0xa6,((short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) + -2000) * 0x10000,
             (int)(short)((uint)uVar4 >> 0x10) << 0x10);   /* whole (swap.w, exts.w, shll16); an s16 cast made it 0 */
  f_0605EF7C(0xa6,0x605f644);
  iVar1 = f_0605EEE4(0xa6);
  *(undefined2 *)(iVar1 + 0x66) = 0;
  x022_actor_set_anim(0x43,2);
  x022_actor_set_pos(0x43,0xf5700000,0x3d00000);
  x022_actor_run_script(0x43,0x605f680);
  iVar1 = x022_actor_get(0x43);
  *(undefined2 *)(iVar1 + 0x66) = 0;
  x022_camera_follow(0x43,0);
  s1st_sound_cmd(0x22b);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  (*(volatile s32 *)0x060602C0) = 0;
  do {
    if ((*(volatile s32 *)0x060602C0) == 0x1e) {
      s1st_sound_cmd(0x239);
    }
    if ((*(volatile s32 *)0x060602C0) == 0x10e) {
      s1st_sound_cmd(0x23a);
      s1st_sound_cmd(0xfb);
    }
    t = ((*(volatile s32 *)0x060602C0) - 0x168) * 0x10000;
    pwVar3 = (*(s16 *volatile *)0x0603CA80);
    pwVar3[1] = t / 360 + 0x6000;
    *(*(u16 *volatile *)0x0603CA20) = *pwVar3;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_wait(1);
    (*(volatile s32 *)0x060602C0) = (*(volatile s32 *)0x060602C0) + 1;
  } while ((*(volatile s32 *)0x060602C0) < 0x169);
  x022_wait(0x50);
  x022_actor_set_pos(0,0x5100000,0x3d00000);
  x002_flag_set(0x11a);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

