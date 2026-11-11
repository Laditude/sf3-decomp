/* X1F3BKUP.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_vdp_queue ((s32 (*)())FN1ST(0x0601700C))
#define x022_face_prefetch ((s32 (*)())0x060704A4)
#define x022_portraits_close_all ((s32 (*)())0x060704E0)
#define x022_portraits_reset ((s32 (*)())0x0607048C)
#define f_0605E3FC ((s32 (*)())FN(0x0605E3FC))
#define f_0605E47C ((s32 (*)())0x0605E47C)
#define f_060617C0 ((s32 (*)())0x060617C0)
void f_0605E53C(void);
void f_0605E6A4(void);
void f_0605E6D4(void);
void f_0605E738(void);
void f_0605EC90(void);
void f_0605FF10(void);
int f_060600F4(void);
void f_06060110(int param_1,int param_2);

#define f_0605F3E4 ((s32 (*)())0x0605F3E4)
ORIG(0x0605E53C) void f_0605E53C(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x996;
  x022_say(0x3d,0x80);
  iVar1 = f_0605E3FC();
  if (iVar1 == 0) {
    x022_wait(4, 0x80);
    (*(volatile u32 *)0x06023B04) = 0x998;
    x022_say(0x3d,0x80);
    x022_say(0x3d,0x80);
    x022_portraits_close_all();
    x022_portraits_reset();
    (*(code *)0x6088000)(1);
    (*(code *)0x6088000)(2);
    (*(code *)0x6088000)(3);
    (*(code *)0x6088000)(4);
    (*(code *)0x6088000)(5);
    (*(code *)0x6088000)(6);
    (*(code *)0x6088000)(8);
    (*(code *)0x6088000)(9);
    (*(code *)0x6088000)(10);
    (*(code *)0x6088000)(0xb);
    (*(code *)0x6088000)(0xc);
    (*(code *)0x6088000)(0xd);
    (*(code *)0x6088000)(0xe);
    (*(code *)0x6088000)(0xf);
    (*(code *)0x6088000)(0x10);
    (*(code *)0x6088000)(0x11);
    (*(code *)0x6088000)(0x12);
    (*(code *)0x6088000)(0x13);
    x022_say(0x3d,0x80);
    (*(code *)0x6088000)(0x15);
    (*(code *)0x6088000)(0x16);
    (*(code *)0x6088000)(0x17);
    (*(code *)0x6088000)(0x18);
    (*(code *)0x6088000)(0x19);
    (*(code *)0x6088000)(0x1a);
    (*(code *)0x6088000)(0x1b);
    (*(code *)0x6088000)(0x1c);
    (*(code *)0x6088000)(0x1d);
    (*(code *)0x6088000)(0x1e);
    (*(code *)0x6088000)(0x21);
    (*(code *)0x6088000)(0x22);
    (*(code *)0x6088000)(0x23);
    (*(code *)0x6088000)(0x24);
    (*(code *)0x6088000)(0x25);
    (*(code *)0x6088000)(0x26);
    (*(code *)0x6088000)(0x27);
    x022_say(0x3d,0x80);
    (*(code *)0x6088000)(0x1f);
    (*(code *)0x6088000)(0x20);
    (*(code *)0x6088000)(0x28);
    (*(code *)0x6088000)(0x2a);
    (*(code *)0x6088000)(0x2b);
    (*(code *)0x6088000)(0x2c);
    (*(code *)0x6088000)(0x2d);
    (*(code *)0x6088000)(0x2e);
    (*(code *)0x6088000)(0x2f);
    (*(code *)0x6088000)(0x30);
    (*(code *)0x6088000)(0x31);
    (*(code *)0x6088000)(0x32);
    (*(code *)0x6088000)(0x33);
    (*(code *)0x6088000)(0x34);
    (*(code *)0x6088000)(0x36);
    (*(code *)0x6088000)(0x35);
    (*(code *)0x6088000)(0x38);
    (*(code *)0x6088000)(0x37);
    (*(code *)0x6088000)(0x39);
  }
  x022_say(0x3d,0x80);
  return;
}

ORIG(0x0605E6A4) void f_0605E6A4(void)
{
  (*(code *)0x2431290)(0x1a1,0x6088000);
  (*(code *)0x2431290)(0x1a2,0x6078000);
  return;
}

ORIG(0x0605E6D4) void f_0605E6D4(void)
{
  int iVar1;
  
  (*(code *)0x2431290)(0x196,0x6088000);
  (*(code *)0x2431290)(0xb7,0x2d0000);
  iVar1 = x002_chapter_file_id();
  (*(code *)0x24312a8)(iVar1,0x6062ef4,0,0x800);
  x003_window_palette(0x6062ef4);
  return;
}

ORIG(0x0605E738) void f_0605E738(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xa00000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  iVar1 = x022_actor_get(0x40);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xa00000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x40,1);
  iVar1 = x022_actor_get(0x41);
  *(dword *)(iVar1 + 0xc) = 0x100000;
  *(dword *)(iVar1 + 0x10) = 0x200000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  iVar1 = x022_actor_get(0x42);
  *(dword *)(iVar1 + 0xc) = 0x100000;
  *(dword *)(iVar1 + 0x10) = 0x200000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  x022_actor_set_anim(0x41,2);
  x022_actor_set_anim(0x42,2);
  s1st_wait_frames(1);
  (*(volatile u32 *)0x0606199C) = 1;
  (*(volatile u32 *)0x06061998) = 1;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_load_wait();
  if (((((*(volatile s16 *)0x060214AC) & 0xf00) == 0) && (x022_wait(0xf), ((*(volatile s16 *)0x060214AC) & 0xf00) == 0)) &&
     (x022_wait(0x1e), ((*(volatile s16 *)0x060214AC) & 0xf00) == 0)) {
    x022_wait(0x1e);
    x022_actor_set_anim(0x41,3);
    x022_actor_set_anim(0x42,3);
    s1st_wait_frames(3);
    x022_actor_set_speed(0x41,0x100000,0x20000);
    x022_actor_set_speed(0x42,0x100000,0x20000);
    iVar1 = x022_actor_get(0x41);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar1 = x022_actor_get(0x42);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar1 = x022_actor_get(0x41);
    x005_obj_move_to(iVar1,0xffc00000,0x1400000,0x800000);
    iVar1 = x022_actor_get(0x42);
    x005_obj_move_to(iVar1,0xffc00000,0x1400000,0x800000);
    x022_wait(0xf);
    x022_actor_set_speed(0x3f,0x100000,0x10000);
    x022_actor_set_speed(0x40,0x100000,0x10000);
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar1 = x022_actor_get(0x40);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x60) = 1;
    iVar1 = x022_actor_get(0x40);
    *(undefined1 *)(iVar1 + 0x60) = 1;
    x022_actor_set_anim(0x3f,2);
    x022_actor_set_anim(0x40,2);
    iVar1 = x022_actor_get(0x40);
    *(dword *)(iVar1 + 0x14) = 0x20000;
    iVar1 = x022_actor_get(0x3f);
    x005_obj_move_to(iVar1,0xffc00000,0xffd00000,0);
    iVar1 = x022_actor_get(0x40);
    x005_obj_move_to(iVar1,0xffc00000,0xffd00000,0);
    if (((*(volatile s16 *)0x060214AC) & 0xf00) == 0) {
      x022_wait(10);
      x022_actor_set_speed(0x3f,0x80000,0x40000);
      x022_actor_set_speed(0x40,0x80000,0x40000);
      x022_wait(9);
      x022_actor_set_speed(0x3f,0x60000,0x30000);
      x022_actor_set_speed(0x40,0x60000,0x30000);
      x022_wait(8);
      x022_actor_set_speed(0x3f,0x40000,0x20000);
      x022_actor_set_speed(0x40,0x40000,0x20000);
      x022_wait(7);
      x022_actor_set_speed(0x3f,0x20000,0x10000);
      x022_actor_set_speed(0x40,0x20000,0x10000);
      x022_wait(6);
      x022_actor_set_speed(0x3f,0x10000,0);
      x022_actor_set_speed(0x40,0x10000,0);
      x022_actor_wait_move(0x41);
      if (((*(volatile s16 *)0x060214AC) & 0xf00) == 0) {
        iVar1 = x022_actor_get(0x3f);
        *(undefined1 *)(iVar1 + 0x5d) = 4;
        iVar1 = x022_actor_get(0x40);
        *(undefined1 *)(iVar1 + 0x5d) = 4;
        x022_wait(0x1e);
        x022_actor_set_anim(0x3f,3);
        x022_actor_set_anim(0x40,3);
        if ((((*(volatile s16 *)0x060214AC) & 0xf00) == 0) && (x022_wait(0x1e), ((*(volatile s16 *)0x060214AC) & 0xf00) == 0)) {
          x022_wait(0x1e);
          x022_actor_set_anim(0x3f,4);
          x022_actor_set_anim(0x40,4);
          x022_actor_set_speed(0x3f,0x80000,0x20000);
          x022_actor_set_speed(0x40,0x80000,0x20000);
          iVar1 = x022_actor_get(0x3f);
          *(undefined1 *)(iVar1 + 0x5d) = 0;
          iVar1 = x022_actor_get(0x40);
          *(undefined1 *)(iVar1 + 0x5d) = 0;
          iVar1 = x022_actor_get(0x3f);
          *(undefined1 *)(iVar1 + 0x60) = 0;
          iVar1 = x022_actor_get(0x40);
          *(undefined1 *)(iVar1 + 0x60) = 0;
          iVar1 = x022_actor_get(0x3f);
          x005_obj_move_to(iVar1,0x2c0000,0x100000,0);
          iVar1 = x022_actor_get(0x40);
          x005_obj_move_to(iVar1,0x2c0000,0x100000,0x20000);
          x022_actor_wait_move(0x40);
          if ((((*(volatile s16 *)0x060214AC) & 0xf00) == 0) && (x022_wait(0x1e), ((*(volatile s16 *)0x060214AC) & 0xf00) == 0)) {
            x022_wait(0x1e);
            (*(volatile u32 *)0x0606199C) = 0;
            iVar1 = x022_actor_get(0x3f);
            *(undefined1 *)(iVar1 + 0x60) = 1;
            iVar1 = x022_actor_get(0x40);
            *(undefined1 *)(iVar1 + 0x60) = 1;
            iVar1 = x022_actor_get(0x3f);
            x005_obj_move_to(iVar1,0xffc00000,0xffd00000,0);
            iVar1 = x022_actor_get(0x40);
            x005_obj_move_to(iVar1,0xffc00000,0xffd00000,0);
            x022_actor_wait_move(0x40);
            x022_wait(2);
            iVar1 = x022_actor_get(0x3f);
            *(undefined1 *)(iVar1 + 0x5d) = 4;
            iVar1 = x022_actor_get(0x40);
            *(undefined1 *)(iVar1 + 0x5d) = 4;
            iVar1 = x022_actor_get(0x3f);
            *(undefined4 *)(iVar1 + 0x2c) = 0;
            iVar1 = x022_actor_get(0x40);
            *(undefined4 *)(iVar1 + 0x2c) = 0;
            if (((*(volatile s16 *)0x060214AC) & 0xf00) == 0) {
              x022_wait(0x1e);
              x022_actor_set_anim(0x3f,3);
              x022_actor_set_anim(0x40,3);
              if (((*(volatile s16 *)0x060214AC) & 0xf00) == 0) {
                x022_wait(0x1e);
              }
            }
          }
        }
      }
    }
  }
  (*(volatile u32 *)0x0606199C) = 0;
  f_0605E47C();
  (*(volatile u32 *)0x060619A0) = 1;
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x3d,0x80);
  (*(volatile u32 *)0x060619A0) = 0;
  x003_msg_window(0x967,0x88,0x28,0x81);
  x022_actor_set_anim(0x3f,3);
  x022_actor_set_anim(0x40,3);
  x003_msg_window(0x968,0x88,0x28,0x81);
  (*(volatile u32 *)0x06061998) = 0;
  (*(volatile u32 *)0x060619A0) = 1;
  (*(volatile u32 *)0x06023B04) = 0x969;
  x022_say(0x3d,0x80);
  x022_say(0x3d,0x80);
  return;
}

ORIG(0x0605EC90) void f_0605EC90(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xa00000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  iVar1 = x022_actor_get(0x40);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xa00000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x40,1);
  iVar1 = x022_actor_get(0x41);
  *(dword *)(iVar1 + 0xc) = 0x100000;
  *(dword *)(iVar1 + 0x10) = 0x200000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  iVar1 = x022_actor_get(0x42);
  *(dword *)(iVar1 + 0xc) = 0x100000;
  *(dword *)(iVar1 + 0x10) = 0x200000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  x022_actor_set_anim(0x41,2);
  x022_actor_set_anim(0x42,2);
  s1st_wait_frames(1);
  (*(volatile u32 *)0x0606199C) = 1;
  (*(volatile u32 *)0x06061998) = 1;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_load_wait();
  if (((((*(volatile s16 *)0x060214AC) & 0xf00) == 0) && (x022_wait(0xf), ((*(volatile s16 *)0x060214AC) & 0xf00) == 0)) &&
     (x022_wait(0x1e), ((*(volatile s16 *)0x060214AC) & 0xf00) == 0)) {
    x022_wait(0x1e);
    x022_actor_set_anim(0x41,3);
    x022_actor_set_anim(0x42,3);
    s1st_wait_frames(3);
    x022_actor_set_speed(0x41,0x100000,0x20000);
    x022_actor_set_speed(0x42,0x100000,0x20000);
    iVar1 = x022_actor_get(0x41);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar1 = x022_actor_get(0x42);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar1 = x022_actor_get(0x41);
    x005_obj_move_to(iVar1,0xffc00000,0x1400000,0x800000);
    iVar1 = x022_actor_get(0x42);
    x005_obj_move_to(iVar1,0xffc00000,0x1400000,0x800000);
    x022_wait(0xf);
    x022_actor_set_speed(0x3f,0x100000,0x10000);
    x022_actor_set_speed(0x40,0x100000,0x10000);
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar1 = x022_actor_get(0x40);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x60) = 1;
    iVar1 = x022_actor_get(0x40);
    *(undefined1 *)(iVar1 + 0x60) = 1;
    x022_actor_set_anim(0x3f,2);
    x022_actor_set_anim(0x40,2);
    iVar1 = x022_actor_get(0x40);
    *(dword *)(iVar1 + 0x14) = 0x20000;
    iVar1 = x022_actor_get(0x3f);
    x005_obj_move_to(iVar1,0xffc00000,0xffd00000,0);
    iVar1 = x022_actor_get(0x40);
    x005_obj_move_to(iVar1,0xffc00000,0xffd00000,0);
    if (((*(volatile s16 *)0x060214AC) & 0xf00) == 0) {
      x022_wait(10);
      x022_actor_set_speed(0x3f,0x80000,0x40000);
      x022_actor_set_speed(0x40,0x80000,0x40000);
      x022_wait(9);
      x022_actor_set_speed(0x3f,0x60000,0x30000);
      x022_actor_set_speed(0x40,0x60000,0x30000);
      x022_wait(8);
      x022_actor_set_speed(0x3f,0x40000,0x20000);
      x022_actor_set_speed(0x40,0x40000,0x20000);
      x022_wait(7);
      x022_actor_set_speed(0x3f,0x20000,0x10000);
      x022_actor_set_speed(0x40,0x20000,0x10000);
      x022_wait(6);
      x022_actor_set_speed(0x3f,0x10000,0);
      x022_actor_set_speed(0x40,0x10000,0);
      x022_actor_wait_move(0x41);
      if (((*(volatile s16 *)0x060214AC) & 0xf00) == 0) {
        iVar1 = x022_actor_get(0x3f);
        *(undefined1 *)(iVar1 + 0x5d) = 4;
        iVar1 = x022_actor_get(0x40);
        *(undefined1 *)(iVar1 + 0x5d) = 4;
        x022_wait(0x1e);
        x022_actor_set_anim(0x3f,3);
        x022_actor_set_anim(0x40,3);
        if ((((*(volatile s16 *)0x060214AC) & 0xf00) == 0) && (x022_wait(0x1e), ((*(volatile s16 *)0x060214AC) & 0xf00) == 0)) {
          x022_wait(0x1e);
          x022_actor_set_anim(0x3f,4);
          x022_actor_set_anim(0x40,4);
          x022_actor_set_speed(0x3f,0x80000,0x20000);
          x022_actor_set_speed(0x40,0x80000,0x20000);
          iVar1 = x022_actor_get(0x3f);
          *(undefined1 *)(iVar1 + 0x5d) = 0;
          iVar1 = x022_actor_get(0x40);
          *(undefined1 *)(iVar1 + 0x5d) = 0;
          iVar1 = x022_actor_get(0x3f);
          *(undefined1 *)(iVar1 + 0x60) = 0;
          iVar1 = x022_actor_get(0x40);
          *(undefined1 *)(iVar1 + 0x60) = 0;
          iVar1 = x022_actor_get(0x3f);
          x005_obj_move_to(iVar1,0x2c0000,0x100000,0);
          iVar1 = x022_actor_get(0x40);
          x005_obj_move_to(iVar1,0x2c0000,0x100000,0x20000);
          x022_actor_wait_move(0x40);
          if ((((*(volatile s16 *)0x060214AC) & 0xf00) == 0) && (x022_wait(0x1e), ((*(volatile s16 *)0x060214AC) & 0xf00) == 0)) {
            x022_wait(0x1e);
            (*(volatile u32 *)0x0606199C) = 0;
            iVar1 = x022_actor_get(0x3f);
            *(undefined1 *)(iVar1 + 0x60) = 1;
            iVar1 = x022_actor_get(0x40);
            *(undefined1 *)(iVar1 + 0x60) = 1;
            iVar1 = x022_actor_get(0x3f);
            x005_obj_move_to(iVar1,0xffc00000,0xffd00000,0);
            iVar1 = x022_actor_get(0x40);
            x005_obj_move_to(iVar1,0xffc00000,0xffd00000,0);
            x022_actor_wait_move(0x40);
            x022_wait(2);
            iVar1 = x022_actor_get(0x3f);
            *(undefined1 *)(iVar1 + 0x5d) = 4;
            iVar1 = x022_actor_get(0x40);
            *(undefined1 *)(iVar1 + 0x5d) = 4;
            iVar1 = x022_actor_get(0x3f);
            *(undefined4 *)(iVar1 + 0x2c) = 0;
            iVar1 = x022_actor_get(0x40);
            *(undefined4 *)(iVar1 + 0x2c) = 0;
            if (((*(volatile s16 *)0x060214AC) & 0xf00) == 0) {
              x022_wait(0x1e);
              x022_actor_set_anim(0x3f,3);
              x022_actor_set_anim(0x40,3);
              if (((*(volatile s16 *)0x060214AC) & 0xf00) == 0) {
                x022_wait(0x1e);
              }
            }
          }
        }
      }
    }
  }
  (*(volatile u32 *)0x0606199C) = 0;
  f_0605E47C();
  (*(volatile u32 *)0x060619A0) = 1;
  (*(volatile u32 *)0x06023B04) = 0x9a8;
  x022_say(0x3d,0x80);
  (*(volatile u32 *)0x060619A0) = 1;
  x022_say(0x3d,0x80);
  (*(volatile u32 *)0x0606199C) = 0;
  x022_wait(0xf);
  (*(volatile u32 *)0x0606199C) = 1;
  x022_wait(5);
  (*(volatile u32 *)0x0606199C) = 0;
  x022_wait(10);
  (*(volatile u32 *)0x0606199C) = 1;
  x022_wait(5);
  (*(volatile u32 *)0x0606199C) = 0;
  x022_say(0x3d,0x80);
  return;
}

/* 0x0605F3E4 stays original (5 Nov 2026): the new-game cutscene; it passed the grid only (every run ended without
 * returning) and the scene differs in lockstep with it (row 24: 0x06034AD5-7 take other values from change 395).
 * 0x0605F1BC, the scene's start-up (tasks removed, VDP1 slots, the task added), stays original too: it passed its
 * one captured call, where the frame waits are stubbed, and row 24 differs in lockstep with it (a fixer's packet). */

ORIG(0x0605FF10) void f_0605FF10(void)
{
  int iVar1;
  short sVar2;
  int iVar3;
  
  f_0605E47C();
  s1st_wait_frames(1);
  (*(volatile u32 *)0x0606199C) = 1;
  (*(volatile u32 *)0x060619A0) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_load_wait();
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,3);
  x022_actor_set_anim(0x40,3);
  x022_wait(0x14);
  x003_msg_window(0x9bc,0x88,0x28,0x81);
  x003_msg_window(0x9bd,0x88,0x28,0x81);
  x003_msg_window(0x9be,0x88,0x28,0x81);
  iVar3 = 0;
  s1st_vdp_queue(0x6061d6c,0x25f00400,0x200);
  s1st_decompress(0x6061f6c,0x60b0000);
  s1st_dma_copy(0x25c60000,0x60b0000,0x1c20);
  iVar1 = s1st_vdp1_slot_find_free();
  s1st_vdp1_slot_alloc(iVar1,0x78,0x3c,2,0x60b0000,0x40);
  s1st_task_add(0x605e06c,0x100);
  s1st_set_sys_byte(-5,0x1f);
  s1st_wait_frames(1);
  do {
    s1st_set_sys_byte(-5,0x1fU - iVar3 & 0xffff);
    s1st_wait_frames(1);
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x20);
  x022_wait(0x1e, 0x1F);
  sVar2 = 0;
  do {
    if ((*(volatile u16 *)0x060214AC) != 0) break;
    s1st_wait_frames(1);
    sVar2 = sVar2 + 1;
  } while (sVar2 < (short)0x708);
  iVar1 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x1b;
  *(undefined2 *)(iVar1 + 0x12) = 1;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  return;
}

ORIG(0x060600F4) int f_060600F4(void)
{
  int iVar1;
  
  f_0605E6D4();
  iVar1 = s1st_load_wait();
  return iVar1;
}

ORIG(0x06060110) void f_06060110(int param_1,int param_2)
{
  int iVar1;
  byte bVar2;
  byte bVar3;
  
  iVar1 = x002_get_unit_record(param_1);
  bVar3 = *(byte *)(iVar1 + 0x78);
  if (bVar3 < 0x20) {
    bVar2 = *(byte *)(iVar1 + 0x13);
    while (bVar2 < 10) {
      *(undefined1 *)(iVar1 + 0x95) = 100;
      x033_weapon_exp(param_1);
      bVar2 = *(byte *)(iVar1 + 0x13);
    }
    x033_set_class(param_1,bVar3 + 0x20);
    iVar1 = x002_get_unit_record(param_1);
    bVar3 = *(byte *)(iVar1 + 0x13);
    while ((int)(uint)bVar3 < param_2) {
      *(undefined1 *)(iVar1 + 0x95) = 100;
      x033_weapon_exp(param_1);
      bVar3 = *(byte *)(iVar1 + 0x13);
    }
  }
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605E06C) void sc_list_draw_0605E06C(void)
{
    s1st_05544(0x0606180C, MEM32(0x06023A18) + 0xA0000);
}
