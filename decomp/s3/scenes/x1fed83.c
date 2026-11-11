/* X1FED83.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_caminfo_track_off ((s32 (*)())0x0607030C)
#define f_0605F7C4 ((s32 (*)())FN(0x0605F7C4))
#define f_0605FEEC ((s32 (*)())FN(0x0605FEEC))
#define f_0606100C ((s32 (*)())FN(0x0606100C))
undefined4 f_0605E06C(void);
void f_0605E0C4(void);
void f_0605E2BC(void);
void f_0605E44C(void);
void f_0605E4D0(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  short sVar1;
  
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 4) {
    f_0605E0C4();
  }
  else if (sVar1 < 5) {
    if (sVar1 == 1) {
      f_0605E4D0();
    }
  }
  else if (sVar1 == 10) {
    f_0606100C();
  }
  return 0;
}

ORIG(0x0605E0C4) void f_0605E0C4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = f_0605F7C4(0x4000);
  (*(volatile u32 *)0x06062AE8) = iVar1;
  *(dword *)(iVar1 + 0xc) = 0x58c0000;
  *(dword *)(iVar1 + 0x10) = 0xff4c0000;
  *(dword *)(iVar1 + 0x14) = 0x8160000;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  *(undefined2 *)(iVar1 + 8) = 0;
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  (*(volatile u32 *)0x06062AEC) = x022_actor_get(0x3d);
  (*(volatile u32 *)0x06062AE4) = x022_actor_get(0x3e);
  *(undefined1 *)((*(volatile u32 *)0x06062AEC) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06062AE4) + 0x5d) = 0;
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x06062AEC),(*(volatile u32 *)0x06062AE4),0);
  x022_obj_set_pos3((*(volatile u32 *)0x06062AEC),0x3940000,0xfe980000,0x30c0000);
  x022_obj_set_pos3((*(volatile u32 *)0x06062AE4),0x3880000,0xff1d0000,0x43d0000);
  s1st_wait_frames(1);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_camrig_hold();
  x022_camera_rotate(0,0xff1f0000,0xa0,0);
  x022_wait(0xa0);
  s1st_sound_cmd(0x271);
  x022_wait(0x28);
  x022_caminfo_track_off();
  x022_obj_move_frames((*(volatile u32 *)0x06062AEC),0x26d0000,0xfee40000,0x3a30000,0x28);
  x022_obj_move_frames((*(volatile u32 *)0x06062AE4),0x58c0000,0xff4c0000,0x8160000,0x28);
  x022_obj_wait_move((*(volatile u32 *)0x06062AE4));
  x002_prefetch_exit(1);
  f_0605E2BC();
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_camrig_stop();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_flag_set(0x11a);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2BC) void f_0605E2BC(void)
{
  u32 pipe_frame[9];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  
  iVar2 = (*(volatile u32 *)0x06062AE8);
  (*(volatile u32 *)0x060629EC) = 0x58c0000;
  (*(volatile u32 *)0x060629F0) = 0xff4c0000;
  (*(volatile u32 *)0x060629F4) = 0x8160000;
  (*(volatile u32 *)0x060629F8) = 0x6d60000;
  (*(volatile u32 *)0x060629FC) = 0xff4c0000;
  (*(volatile u32 *)0x06062A00) = 0x70c0000;
  (*(volatile u32 *)0x06062A04) = 0x6750000;
  (*(volatile u32 *)0x06062A08) = 0xff4c0000;
  (*(volatile u32 *)0x06062A0C) = 0x4e20000;
  (*(volatile u32 *)0x06062A10) = 0x4470000;
  (*(volatile u32 *)0x06062A14) = 0xff4c0000;
  (*(volatile u32 *)0x06062A18) = 0x47e0000;
  *(dword *)((*(volatile u32 *)0x06062AE8) + 0x34) = 0x30000;
  *(dword *)(iVar2 + 0x38) = 0x10000;
  iVar2 = (*(volatile u32 *)0x06062AE4);
  *(dword *)((*(volatile u32 *)0x06062AE4) + 0x34) = 0x30000;
  *(dword *)(iVar2 + 0x38) = 0x10000;
  s1st_task_add(FN(0x0605E44C),0x100);
  if (((*(volatile u32 *)0x06062AE8) != 0) && ((*(volatile u32 *)0x06062AE4) != 0)) {
    while (iVar2 = f_0605FEEC(0x60629ec,4,0x1c,&(*(int *)((u8 *)pipe_frame + 0x0))), iVar2 == 0) {
      x005_obj_move_to((*(volatile u32 *)0x06062AE8),(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)));
      x005_obj_move_to((*(volatile u32 *)0x06062AE4),(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)));
      while (((*(dword *)((*(volatile u32 *)0x06062AE8) + 0x3c) != 0x80000000 ||
              (*(dword *)((*(volatile u32 *)0x06062AE8) + 0x40) != 0x80000000)) ||
             (*(dword *)((*(volatile u32 *)0x06062AE8) + 0x44) != 0x80000000))) {
        s1st_wait_frames(1);
      }
    }
    (*(volatile u32 *)0x06023AF4) = 0x5a;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x5a);
    x005_obj_move_to((*(volatile u32 *)0x06062AE8),(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)));
    x005_obj_move_to((*(volatile u32 *)0x06062AE4),(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)));
    while (((iVar1 = (*(volatile u32 *)0x06062AE8), iVar2 = (*(volatile u32 *)0x06062AE4),
            *(dword *)((*(volatile u32 *)0x06062AE8) + 0x3c) != 0x80000000 ||
            (*(dword *)((*(volatile u32 *)0x06062AE8) + 0x40) != 0x80000000)) ||
           (*(dword *)((*(volatile u32 *)0x06062AE8) + 0x44) != 0x80000000))) {
      s1st_wait_frames(1);
    }
    *(dword *)((*(volatile u32 *)0x06062AE4) + 0x3c) = 0x80000000;
    *(dword *)(iVar2 + 0x40) = 0x80000000;
    *(dword *)(iVar2 + 0x44) = 0x80000000;
    *(undefined4 *)(iVar2 + 0x28) = 0;
    *(undefined4 *)(iVar2 + 0x2c) = 0;
    *(undefined4 *)(iVar2 + 0x30) = 0;
    *(undefined4 *)(iVar1 + 0x28) = 0;
    *(undefined4 *)(iVar1 + 0x2c) = 0;
    *(undefined4 *)(iVar1 + 0x30) = 0;
    s1st_task_remove(FN(0x0605E44C));
  }
  return;
}

ORIG(0x0605E44C) void f_0605E44C(void)
{
  int iVar1;
  short *psVar2;
  
  iVar1 = s1st_slAtan(*(int *)((*(volatile u32 *)0x06062AE8) + 0x14) - (*(volatile u32 *)0x060619B0),
                      *(int *)((*(volatile u32 *)0x06062AE8) + 0xc) - (*(volatile u32 *)0x060619AC));
  psVar2 = (short *)((*(volatile u32 *)0x06062AE8) + 8);
  (*(volatile u16 *)0x06062A1C) = ((short)iVar1 + 0xc000U) - *psVar2;
  if ((short)0x300 < (*(volatile s16 *)0x06062A1C)) {
    *psVar2 = *psVar2 + 0x80;
  }
  if ((*(volatile s16 *)0x06062A1C) < (short)0xfd00) {
    *(short *)((*(volatile u32 *)0x06062AE8) + 8) = *(short *)((*(volatile u32 *)0x06062AE8) + 8) + -0x80;
  }
  (*(volatile u32 *)0x060619AC) = *(undefined4 *)((*(volatile u32 *)0x06062AE8) + 0xc);
  (*(volatile u32 *)0x060619B0) = *(undefined4 *)((*(volatile u32 *)0x06062AE8) + 0x14);
  return;
}

ORIG(0x0605E4D0) void f_0605E4D0(void)
{
  undefined2 *puVar1;
  int iVar2;
  dword a2;
  
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  x022_actor_set_pos(7,0x4ae0000,0x3ed0000);
  iVar2 = x022_actor_get(7);
  *(word *)(iVar2 + 8) = 0x4000;
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xcc4e;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x4ae0000,0xff3a0000,0x3ed0000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x800;
  puVar1[1] = 0x8c4e;
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_follow(7,1);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_run_script(7,0x60619b4);
  x022_actor_wait_script(7);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8c4e;
  x022_camera_set_speed(0x60000,0x30000);
  x022_camera_move(0x4950000,0xff080000,0x2330000,1);
  iVar2 = x002_flag_test(0x3d3);
  if (iVar2 == 0) {
    a2 = 0x2360000;
  }
  else {
    a2 = 0x1920000;
  }
  x022_actor_walk_to(7,0x4900000,a2);
  x022_actor_wait_move(7);
  s1st_sound_cmd(0x20c);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605F430 ((s32 (*)())FN(0x0605F430))
#define f_0605F4B0 ((s32 (*)())FN(0x0605F4B0))
#define f_0605F9F8 ((s32 (*)())FN(0x0605F9F8))
#define f_0605FAF4 ((s32 (*)())FN(0x0605FAF4))
#define f_06060410 ((s32 (*)())FN(0x06060410))
void f_0605E788(void);

ORIG(0x0605E788) void f_0605E788(void)
{
  int iVar1;
  int iVar2;
  
  (*(u32 *volatile *)0x06062D04) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(u32 *volatile *)0x06062D04) & 2U) == 0) || (((int)*(*(u32 *volatile *)0x06062D04) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06062D00) = 0x29210c;
    (*(volatile u16 *)0x06062AF0) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06062D00) = 0x60a000c;
    (*(volatile u16 *)0x06062AF0) = (*(volatile u16 *)0x060A0008);
  }
  f_0605F430();
  f_0605F4B0(0x6061a7c);
  f_0605FAF4((int)(char)*(undefined2 *)(*(int *)(*(int *volatile *)0x06062D04 + 3) + 0xc));
  f_0605F9F8(0x66,0x200000);
  x006_set_hooks(0x6061b14);
  s1st_DEC0(1);
  f_06060410();
  iVar2 = f_0605F7C4(0x71);
  iVar1 = s1st_rand16();
  *(short *)(iVar2 + 0x68) = (short)(iVar1 % 0x8000);
  iVar2 = f_0605F7C4(0x70);
  iVar1 = s1st_rand16();
  *(short *)(iVar2 + 0x68) = (short)(iVar1 % 0x8000);
  iVar2 = f_0605F7C4(0x6f);
  iVar1 = s1st_rand16();
  *(short *)(iVar2 + 0x68) = (short)(iVar1 % 0x8000);
  iVar2 = f_0605F7C4(0x6e);
  iVar1 = s1st_rand16();
  *(short *)(iVar2 + 0x68) = (short)(iVar1 % 0x8000);
  iVar2 = f_0605F7C4(8);
  iVar1 = s1st_rand16();
  *(short *)(iVar2 + 0x68) = (short)(iVar1 % 0x8000);
  return;
}

