/* X1F3BKUP.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the PC's widescreen (W2): side bars (WIDE_BARS) */
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_vdp_queue ((s32 (*)())FN1ST(0x0601700C))
#define x022_face_prefetch ((s32 (*)())0x060704A4)
#define x022_portraits_close_all ((s32 (*)())0x060704E0)
#define x022_portraits_reset ((s32 (*)())0x0607048C)
#define f_0605E3FC ((s32 (*)())FN(0x0605E3FC))
#define f_0605E47C ((s32 (*)())FN(0x0605E47C))
#define f_060617C0 ((s32 (*)())FN(0x060617C0))
void f_0605E53C(void);
void f_0605E6A4(void);
void f_0605E6D4(void);
void f_0605E738(void);
void f_0605EC90(void);
void f_0605FF10(void);
int f_060600F4(void);
void f_06060110(int param_1,int param_2);

void f_0605F3E4(void);
undefined4 f_0605F1BC(void);
#define s1st_09D0C ((s32 (*)())0x06009D0C)
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_CD5C ((s32 (*)())0x0600CD5C)
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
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
  bank_pd_file_load(0x1a1,0x6088000);
  bank_pd_file_load(0x1a2,0x6078000);
  return;
}

ORIG(0x0605E6D4) void f_0605E6D4(void)
{
  int iVar1;
  
  bank_pd_file_load(0x196,0x6088000);
  bank_pd_file_load(0xb7,0x2d0000);
  iVar1 = x002_chapter_file_id();
  bank_pd_s3_file_load_part_wait(iVar1,0x6062ef4,0,0x800);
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

ORIG(0x0605F3E4) void f_0605F3E4(void)
{
  dword *pdVar1;
  int iVar2;
  int iVar3;
  code *pcVar4;
  uint a0;
  undefined4 uVar5;
  
  (*(volatile u32 *)0x060619A0) = 0;
  (*(volatile u32 *)0x06023B04) = 0x96b;
  x022_say(0x3d,0x80);
  iVar2 = f_0605E3FC();
  if (iVar2 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a2;
    x022_say(0x3d,0x80);
    f_0605E6D4();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    return;
  }
LAB_0605f450:
  x022_wait(4, 0x80);
  (*(volatile u32 *)0x06023B04) = 0x96c;
  x002_new_game();
  iVar2 = x002_portrait_id(0);
  x022_face_prefetch(iVar2);
  iVar2 = x002_portrait_id(0x14);
  x022_face_prefetch(iVar2);
  iVar2 = x002_portrait_id(7);
  x022_face_prefetch(iVar2);
  pdVar1 = (*(u8 *volatile *)0x0602A054);
  iVar2 = 0;
  *(volatile u32 *)(*(volatile u32 *)0x0602A054) = 0xf331;      /* the save version word (a long) */
  *(undefined1 *)((int)pdVar1 + 0x102) = 3;
  *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0x101) = 3;
  do {
    x002_flag_clear(iVar2);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xf0);
  x002_force_join(7);
  x002_force_join(0x1f);
  x002_force_join(0x20);
  x002_force_join(0x28);
  x002_force_join(0x2a);
  *(undefined1 *)((*(u8 *volatile *)0x0602A054) + 0x100) = 7;
  x022_say(0x3d,0x80);
  s1st_wait_frames(10);
  f_0605E6A4();
  (*(volatile u32 *)0x06023B04) = 0x990;
  x022_say(0x3d,0x80);
  x022_portrait_open(0,0xa0,100,0x80);
  x022_portrait_set(0,0x1000);
  x022_say(0x3d,0x80);
  iVar2 = f_0605E3FC();
  x022_portrait_close(0);
  if (iVar2 == 0) goto LAB_0605f528;
  do {
    iVar2 = (*(code *)0x6088000)(0);
    if (iVar2 == 3) {
      x022_portraits_close_all();
      x022_portraits_reset();
    }
LAB_0605f528:
    (*(volatile u32 *)0x06023B04) = 0x992;
    x022_say(0x3d,0x80);
    x022_portrait_open(0x14,0xa0,100,0x80);
    x022_portrait_set(0x14,0x1000);
    x022_say(0x3d,0x80);
    iVar2 = f_0605E3FC();
    x022_portrait_close(0x14);
    if (iVar2 == 0) goto LAB_0605f61c;
    while (iVar2 = (*(code *)0x6088000)(0x14), iVar2 != 3) {
      iVar2 = x002_get_unit_record(0x14);
      iVar3 = x002_get_unit_record(0);
      iVar2 = f_060617C0(iVar3,iVar2);
      if (iVar2 == 0) {
        x003_msg_arg_set((uint)(iVar2 == 0),5);
        (*(volatile u32 *)0x06023B04) = 0x9a6;
        x022_say(0x3d,0x80);
      }
      else {
LAB_0605f61c:
        (*(volatile u32 *)0x06023B04) = 0x994;
        x022_say(0x3d,0x80);
        x022_portrait_open(7,0xa0,100,0x80);
        x022_portrait_set(7,0x1000);
        x022_say(0x3d,0x80);
        iVar2 = f_0605E3FC();
        x022_portrait_close(7);
        if (iVar2 == 0) {
LAB_0605f6b8:
          x033_earlier_force();
          (*(volatile u32 *)0x060619A0) = 0;
          (*(volatile u32 *)0x06023B04) = 0x96d;
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 != 0) {
            (*(volatile u32 *)0x06023B04) = 0x9a4;
            x022_say(0x3d,0x80);
            f_0605E6D4();
            *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
            pdVar1 = (*(u8 *volatile *)0x0602A054);
            *(undefined2 *)((*(u8 *volatile *)0x0602A054) + 0x10) = 0x1b;
            *(undefined2 *)((int)pdVar1 + 0x12) = 8;
            *(undefined1 *)((int)pdVar1 + 0x102) = 1;
            *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0x101) = 1;
            *(undefined1 *)((*(u8 *volatile *)0x0602A054) + 0x100) = 0;
            return;
          }
          (*(volatile u32 *)0x060619A0) = 1;
          (*(volatile u32 *)0x06023B04) = 0x96e;
          x022_say(0x3d,0x80);
          *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0x102) = 1;
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(4);
            f_06060110(4,0xf);
            pcVar4 = (code *)0x602a0a8;
          }
          else {
            pcVar4 = (code *)0x602a09c;
          }
          (*pcVar4)(0x413);
          *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0x102) = 2;
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_nibble_set(0x94,0);
            x002_force_join(0x24);
            pcVar4 = (code *)0x602a0a8;
          }
          else {
            x002_force_nibble_set(0x90,0);
            x002_force_join(0x25);
            pcVar4 = (code *)0x602a09c;
          }
          (*pcVar4)(0x412);
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a09c;
          }
          else {
            pcVar4 = (code *)0x602a0a8;
          }
          (*pcVar4)(0x405);
          *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0x102) = 1;
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(6);
            f_06060110(6,0xf);
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a0a8;
          }
          else {
            pcVar4 = (code *)0x602a09c;
          }
          (*pcVar4)(0x423);
          (*pcVar4)(0x424);
          (*pcVar4)(0x425);
          (*pcVar4)(0x426);
          (*pcVar4)(0x427);
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a09c;
          }
          else {
            pcVar4 = (code *)0x602a0a8;
          }
          (*pcVar4)(0x45e);
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0xb);
            pcVar4 = (code *)0x602a09c;
          }
          else {
            pcVar4 = (code *)0x602a0a8;
          }
          (*pcVar4)(0x42e);
          (*pcVar4)(0x859);
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0xc);
            x002_flag_set(0x461);
            x002_flag_set(0x462);
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0xd);
          }
          iVar2 = x002_flag_test(0x45e);
          if (iVar2 == 0) {
            x002_flag_clear(0x463);
            x002_flag_clear(0x46f);
            x002_flag_clear(0x46d);
            (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 2;
          }
          else {
            x022_say(0x3d,0x80);
            iVar2 = f_0605E3FC();
            if (iVar2 == 0) {
              x002_flag_set(0x463);
              x002_flag_set(0x46f);
              x022_say(0x3d,0x80);
              iVar2 = f_0605E3FC();
              if (iVar2 == 0) {
                x002_force_join(0xe);
                x002_flag_set(0x46d);
              }
            }
            else {
              x002_flag_clear(0x463);
              x002_flag_clear(0x46f);
              x002_flag_clear(0x46d);
              (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
            }
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0xf);
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a09c;
          }
          else {
            pcVar4 = (code *)0x602a0a8;
          }
          (*pcVar4)(0x489);
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0x10);
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a09c;
          }
          else {
            pcVar4 = (code *)0x602a0a8;
          }
          (*pcVar4)(0x518);
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0x11);
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a09c;
          }
          else {
            pcVar4 = (code *)0x602a0a8;
          }
          (*pcVar4)(0x52d);
          *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0x102) = 2;
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0x18);
            f_06060110(0x18,0x11);
            x022_say(0x3d,0x80);
            iVar2 = f_0605E3FC();
            if (iVar2 == 0) {
              x002_force_join(0x19);
              f_06060110(0x19,0x11);
            }
          }
          else {
            (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
          }
          iVar2 = x002_flag_test(0x405);
          if (iVar2 == 0) {
            (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
          }
          else {
            x022_say(0x3d,0x80);
            iVar2 = f_0605E3FC();
            if (iVar2 == 0) {
              x002_force_join(0x1a);
              f_06060110(0x1a,0x11);
            }
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a0a8;
          }
          else {
            pcVar4 = (code *)0x602a09c;
          }
          (*pcVar4)(0x81b);
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0x1c);
            f_06060110(0x1c,0x11);
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a09c;
          }
          else {
            pcVar4 = (code *)0x602a0a8;
          }
          (*pcVar4)(0x831);
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0x1e);
            f_06060110(0x1e,0x11);
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a0a8;
          }
          else {
            pcVar4 = (code *)0x602a09c;
          }
          (*pcVar4)(0x88a);
          (*pcVar4)(0x88c);
          (*pcVar4)(0x88d);
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_flag_clear(0x88e);
            pcVar4 = (code *)0x602a114;
            uVar5 = 0x21;
          }
          else {
            uVar5 = 0x88e;
            pcVar4 = (code *)0x602a09c;
          }
          (*pcVar4)(uVar5);
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a0a8;
          }
          else {
            pcVar4 = (code *)0x602a09c;
          }
          (*pcVar4)(0x88b);
          iVar2 = x002_flag_test(0x88a);
          if (iVar2 == 0) {
            x022_say(0x3d,0x80);
            iVar2 = f_0605E3FC();
            if (iVar2 == 0) {
              x002_force_join(0x22);
            }
          }
          else {
            (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0x23);
          }
          iVar2 = x002_flag_test(0x831);
          if (iVar2 == 0) {
            x002_flag_clear(0x8f3);
            (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
          }
          else {
            x022_say(0x3d,0x80);
            iVar2 = f_0605E3FC();
            if (iVar2 == 0) {
              x002_flag_set(0x8f3);
              x002_force_join(0x26);
            }
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            x002_force_join(0x27);
          }
          x022_say(0x3d,0x80);
          iVar2 = f_0605E3FC();
          if (iVar2 == 0) {
            pcVar4 = (code *)0x602a09c;
          }
          else {
            pcVar4 = (code *)0x602a0a8;
          }
          (*pcVar4)(0x944);
          x022_say(0x3d,0x80);
          x002_flag_set(0x16f);
          iVar2 = x002_flag_test(0x81b);
          if (iVar2 != 0) {
            x002_force_nibble_set(0xa8,0);
          }
          *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0x102) = 3;
          f_0605E53C();
          pdVar1 = (*(u8 *volatile *)0x0602A054);
          *(undefined2 *)((*(u8 *volatile *)0x0602A054) + 0x10) = 0x2b;
          *(undefined2 *)((int)pdVar1 + 0x12) = 4;
          *(undefined2 *)((int)pdVar1 + 0x14) = 0x2c;
          *(undefined2 *)((int)pdVar1 + 0x16) = 2;
          s1st_load_wait();
          (*(code *)0x6088148)();
          (*(volatile u32 *)0x06023B04) = 0x99d;
          x022_say(0x3d,0x80);
          iVar2 = (*(code *)0x608806c)();
          x002_flag_clear(0x109);
          *(undefined1 *)((*(volatile u32 *)0x0602A060) + 0xc) = 99;
          x003_windows_close_all();
          if (iVar2 == 0) {
            (*(volatile u32 *)0x06023B04) = 0x9a0;
            x022_say(0x3d,0x80);
            iVar2 = f_0605E3FC();
            if (iVar2 == 0) goto LAB_0605f450;
          }
          else {
            (*(volatile u32 *)0x06023B04) = 0x9a3;
            x022_say(0x3d,0x80);
          }
          f_0605E6D4();
          (*(volatile u32 *)0x06023B04) = 0x9a4;
          x022_say(0x3d,0x80);
          s1st_sound_cmd(0xf0);
          s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
          s1st_load_wait();
          *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
          pdVar1 = (*(u8 *volatile *)0x0602A054);
          *(undefined2 *)((*(u8 *volatile *)0x0602A054) + 0x10) = 0x1b;
          *(undefined2 *)((int)pdVar1 + 0x12) = 8;
          *(undefined1 *)((int)pdVar1 + 0x102) = 1;
          *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0x101) = 1;
          *(undefined1 *)((*(u8 *volatile *)0x0602A054) + 0x100) = 0;
          s1st_fade_wait();
          return;
        }
        while (iVar2 = (*(code *)0x6088000)(7), iVar2 != 3) {
          iVar2 = x002_get_unit_record(7);
          iVar3 = x002_get_unit_record(0);
          iVar2 = f_060617C0(iVar3,iVar2);
          if (iVar2 == 0) {
            a0 = (uint)(iVar2 == 0);
          }
          else {
            iVar2 = x002_get_unit_record(7);
            iVar3 = x002_get_unit_record(0x14);
            iVar2 = f_060617C0(iVar3,iVar2);
            if (iVar2 != 0) goto LAB_0605f6b8;
            a0 = 2;
          }
          x003_msg_arg_set(a0,5);
          (*(volatile u32 *)0x06023B04) = 0x9a6;
          x022_say(0x3d,0x80);
        }
      }
    }
  } while( true );
}

ORIG(0x0605F1BC) 
undefined4 f_0605F1BC(void)

{
  undefined2 *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  dword dVar7;
  
  puVar5 = (uint *)0x6024340;
  (*(volatile u32 *)0x060214C8) = 0x6011684;
  iVar4 = 0;
  do {
    uVar3 = *puVar5 & 0xffff0000;
    if (((int)0x6043cff < (int)uVar3) && ((int)uVar3 < (int)0x6048d00)) {
      s1st_task_remove(*puVar5);
    }
    iVar4 = iVar4 + 1;
    puVar5 = puVar5 + 2;
  } while (0x13 >= iVar4);
  s1st_wait_frames((uint)(0x13 < iVar4));
  s1st_DEC0(1);
  s1st_DEC0(0x10);
  s1st_09D0C(1,2);
  s1st_09D0C(5,1);
  s1st_CD5C(0);
  s1st_09D0C(-7,2);
  s1st_09D0C(-5,1);
  s1st_09D0C(-6,2);
  s1st_A234(0,0);
  WIDE_BARS(1);   /* the PC's widescreen (W2): Gabriel's room, RBG0's 512 x 256 picture (320 wide shown): black side bars (off: x002_main) */
  iVar4 = 0;
  s1st_task_add(FN(0x0605E420),0x100);
  dVar7 = 0x280000;
  do {
    iVar2 = s1st_vdp1_slot_find_free();
    iVar6 = iVar4 * 4;
    *(int *)(iVar6 + 0x60636f4) = iVar2;
    s1st_vdp1_slot_alloc(iVar2,0x10,0x10,2,*(int *)(iVar6 + 0x6062ee8),0x20);
    iVar2 = iVar4 * 2;
    *(word *)(iVar2 + 0x6063700) = 0xe00;
    *(undefined2 *)(iVar2 + 0x6063708) = 0;
    *(word *)(iVar2 + 0x6063710) = 0xf800;
    *(dword *)(iVar6 + 0x606371c) = dVar7;
    dVar7 = dVar7 + 0x40000;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 3);
  s1st_task_add(FN(0x0605E290),0x100);
  /* the pad 2 code B + X + Z (lib_xdisc.c sc_dream_0605E3D8, debug mode on): its task only with the debug code (OPT_STRIP_DEBUG) */
  if (OPT_DEBUG_PAD1 || DEBUG_ONLY((*(volatile s8 *)0x06023A10) != '\0')) {
    s1st_task_add(FN(0x0605E3B0),0x100);
  }
  s1st_load_wait();
  x002_cutscene_begin();
  s1st_task_add(FN(0x0605E110),0x178);
  x002_flag_clear(0x10f);
  iVar4 = x022_actor_get((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x100));
  *(undefined1 *)(iVar4 + 0x5c) = 0;
  x022_camera_move(0,-1,0,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0;
  puVar1[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  f_0605E6A4();
  s1st_wait_frames(1);
  f_0605E738();
  f_0605F3E4();
  s1st_callbacks_reset();
  return 0;
}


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
  s1st_task_add(FN(0x0605E06C),0x100);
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
  if (CLS_LE31(CLS_REC((u8 *)iVar1))) {
    bVar2 = *(byte *)(iVar1 + 0x13);
    while (bVar2 < 10) {
      *(undefined1 *)(iVar1 + 0x95) = 100;
      x033_weapon_exp(param_1);
      bVar2 = *(byte *)(iVar1 + 0x13);
    }
    x033_set_class(param_1,CLS_PROMO1(WIDE_SEL(CLASSES, (s32)bVar3, CLS_REC((u8 *)iVar1))));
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

/* The pad code B + X + Z (lib_xdisc.c sc_dream_0605E3D8's copy at 0x0605E3B0) read on pad 1 as well as pad 2 (OPT_DEBUG_PAD1, the
 * Tweak Retail debug mode; the user, 23 Nov 2026: "Have the controller combination work for controller 1 since it's an enabled
 * option so the controller 2 barrier is unneccessary"): pad 1's held word 0x060214AC has the buttons as pad 2's 0x060214BA does.
 * The rest is the original's: debug mode off, then the byte, 0x06023AC2, SGL 0x06009D0C(3, 6) and sound 0x246 */
#if OPT_DEBUG_PAD1
ORIG(0x0605E3B0) void dream_debug_code(void)
{
  if (((*(volatile u8 *)0x06023A1E) == ' ') && ((*(volatile u16 *)0x060214BA) == 0x150 || (*(volatile u16 *)0x060214AC) == 0x150)) {
    (*(volatile u8 *)0x06023A1E) = 1;
    (*(volatile u8 *)0x06023AC2) = 1;
    ((s32 (*)())FN1ST(0x06009D0C))(3, 6);
    s1st_sound_cmd(0x246);
  }
}
#endif
