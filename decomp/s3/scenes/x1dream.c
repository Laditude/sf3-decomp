/* X1DREAM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#define f_0605E0BC sc_dream_0605E0BC   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E138 sc_dream_0605E138   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E2B8 sc_dream_0605E2B8   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E3D8 sc_dream_0605E3D8   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E424 sc_dream_0605E424   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())0x06009B54)
#define s1st_09D0C ((s32 (*)())0x06009D0C)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_load_at ((s32 (*)())0x06012510)
#define x022_face_prefetch ((s32 (*)())0x060704A4)
#define x022_portraits_close_all ((s32 (*)())0x060704E0)
#define x022_portraits_reset ((s32 (*)())0x0607048C)
#define FUN_06009906 ((s32 (*)())0x06009906)
#define f_06060464 ((s32 (*)())0x06060464)
#define f_06060584 ((s32 (*)())0x06060584)
void f_0605E0BC(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
void f_0605E2B8(void);
void f_0605E3D8(void);
void f_0605E424(void);
undefined4 f_0605E480(void);
void f_0605E510(void);
void f_0605E5D0(void);
void f_060603D4(void);
int f_06061AF4(byte *param_1,byte *param_2);





ORIG(0x0605E480) undefined4 f_0605E480(void)
{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x6068090)();
  x003_windows_close_all();
  return uVar1;
}

ORIG(0x0605E510) void f_0605E510(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xffd00000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  iVar1 = x022_actor_get(0x40);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xffd00000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x40,1);
  iVar1 = x022_actor_get(0x41);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xe5000000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  iVar1 = x022_actor_get(0x42);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xe5000000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  return;
}

ORIG(0x0605E5D0) void f_0605E5D0(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x99e;
  x022_say(0x3d,0x80);
  iVar1 = f_0605E480();
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a0;
    x022_say(0x3d,0x80);
    x022_say(0x3d,0x80);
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

ORIG(0x060603D4) void f_060603D4(void)
{
  word wVar1;
  int iVar2;
  int iVar3;
  code *pcVar4;
  undefined4 uVar5;
  dword dVar6;
  uint uVar7;
  int in_stack_00000000;
  int in_stack_00000004;
  
  f_0605E510();
  s1st_wait_frames(1);
  (*(volatile u32 *)0x06061D00) = 0;
  (*(volatile u32 *)0x06061D04) = 1;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_load_wait();
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x9ca;
  x022_say(0x3d,0x80);
  do {
    (*(code *)0x6088084)();
    do {
      (*(code *)0x6088120)();
      iVar2 = (*(code *)0x6088078)(1,(*(*(u32 *volatile *)0x0602A054) & 0xf0) >> 4);
      s1st_task_add(0x605e424,0x100);
      iVar2 = (*(code *)0x6088024)(0 < iVar2);
      s1st_task_remove(0x605e424);
      s1st_wait_frames(3);
    } while (iVar2 == -1);
    switch(iVar2) {
    case 0:
      do {
        x002_new_game();
        iVar2 = (*(code *)0x6088138)();
        if (iVar2 == 0) goto LAB_0605f010;
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x96d,0x88,0x28,0x81);
        iVar2 = f_0605E480();
        if (iVar2 != 0) goto LAB_0605f010;
        iVar2 = (*(code *)0x6088048)(0,9);
      } while (iVar2 == -1);
      f_06060584(*(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102));
      *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 3;
      in_stack_00000004 = 1;
LAB_0605f010:
      if (in_stack_00000004 != 0) {
        iVar2 = x002_chapter_file_id();
        s1st_load_at(iVar2,0x606325c,0,0x800);
        x003_window_palette(0x606325c);
        x033_earlier_force();
        (*(volatile u32 *)0x06061D04) = 1;
        (*(volatile u32 *)0x06023B04) = 0x9aa;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x9ab,0x88,0x28,0x81);
        (*(volatile u32 *)0x06061D04) = 1;
        (*(volatile u32 *)0x06023B04) = 0x9ac;
        x022_say(0x3d,0x80);
        x022_say(0x3d,0x80);
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x9af,0x88,0x28,0x81);
        (*(volatile u32 *)0x06061D04) = 1;
        (*(volatile u32 *)0x06023B04) = 0x9b0;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06023B04) = 0x9b1;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x9b2,0x88,0x28,0x81);
        goto switchD_0605ef50_default;
      }
      uVar7 = (uint)(in_stack_00000000 == 0);
      if (in_stack_00000000 == 0) {
        (*(volatile u8 *)0x06061CFC) = 1;
        (*(volatile u32 *)0x06061D04) = 1;
        (*(volatile u32 *)0x06023B04) = 0x991;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x992,0x88,0x28,0x81);
        (*(volatile u32 *)0x06023B04) = 0x993;
        (*(volatile u32 *)0x06061D04) = uVar7;
        x022_say(0x3d,0x80);
        (*(volatile u8 *)0x06061CFC) = 0;
        x022_say(0x3d,0x80);
        (*(volatile u8 *)0x06061CFC) = uVar7;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(0x996,0x88,0x28,0x81);
        (*(volatile u32 *)0x06023B04) = 0x997;
        (*(volatile u32 *)0x06061D04) = uVar7;
        x022_say(0x3d,0x80);
        in_stack_00000000 = 1;
      }
      (*(volatile u8 *)0x06061CFC) = 0;
      iVar2 = x002_portrait_id(0);
      x022_face_prefetch(iVar2);
      iVar2 = x002_portrait_id(0x14);
      x022_face_prefetch(iVar2);
      iVar2 = x002_portrait_id(7);
      x022_face_prefetch(iVar2);
      s1st_wait_frames(10);
      (*(volatile u32 *)0x06023B04) = 0x998;
      x022_say(0x3d,0x80);
      x022_portrait_open(0,0xa0,100,0x80);
      x022_portrait_set(0,0x1000);
      x022_say(0x3d,0x80);
      iVar2 = f_0605E480();
      x022_portrait_close(0);
      if (iVar2 == 0) goto LAB_0605f204;
      while (iVar2 = (*(code *)0x6088000)(0), iVar2 != 3) {
LAB_0605f204:
        (*(volatile u32 *)0x06023B04) = 0x99a;
        x022_say(0x3d,0x80);
        x022_portrait_open(0x14,0xa0,100,0x80);
        x022_portrait_set(0x14,0x1000);
        x022_say(0x3d,0x80);
        iVar2 = f_0605E480();
        x022_portrait_close(0x14);
        if (iVar2 == 0) goto LAB_0605f2e4;
        while (iVar2 = (*(code *)0x6088000)(0x14), iVar2 != 3) {
          iVar2 = x002_get_unit_record(0x14);
          iVar3 = x002_get_unit_record(0);
          iVar2 = f_06061AF4(iVar3,iVar2);
          if (iVar2 == 0) {
            x003_msg_arg_set((uint)(iVar2 == 0),5);
            (*(volatile u32 *)0x06023B04) = 0x9cb;
            x022_say(0x3d,0x80);
          }
          else {
LAB_0605f2e4:
            (*(volatile u32 *)0x06023B04) = 0x99c;
            x022_say(0x3d,0x80);
            x022_portrait_open(7,0xa0,100,0x80);
            x022_portrait_set(7,0x1000);
            x022_say(0x3d,0x80);
            iVar2 = f_0605E480();
            x022_portrait_close(7);
            if (iVar2 == 0) {
LAB_0605f37c:
              iVar2 = -1;
              x033_earlier_force();
              if ((*(volatile u8 *)0x06023A1E) != '\0') {
                (*(volatile u32 *)0x06061D04) = 0;
                x003_msg_window(0x96e,0x88,0x28,0x81);
                iVar2 = f_0605E480();
              }
              if (iVar2 == 0) {
                (*(volatile u32 *)0x06061D04) = 1;
                (*(volatile u32 *)0x06023B04) = 0x96f;
                x022_say(0x3d,0x80);
                *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 1;
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(4);
                  pcVar4 = (code *)0x602a0a8;
                }
                else {
                  pcVar4 = (code *)0x602a09c;
                }
                (*pcVar4)(0x413);
                *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 2;
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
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
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x405);
                *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 1;
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(6);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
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
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x45e);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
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
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0xb);
                  x002_flag_set(0x461);
                  x002_flag_set(0x462);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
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
                  iVar2 = f_0605E480();
                  if (iVar2 == 0) {
                    x002_flag_set(0x463);
                    x002_flag_set(0x46f);
                    x022_say(0x3d,0x80);
                    iVar2 = f_0605E480();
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
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0xf);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x489);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x10);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x518);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x11);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x52d);
                *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 2;
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x18);
                  x022_say(0x3d,0x80);
                  iVar2 = f_0605E480();
                  if (iVar2 == 0) {
                    x002_force_join(0x19);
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
                  iVar2 = f_0605E480();
                  if (iVar2 == 0) {
                    x002_force_join(0x1a);
                  }
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x81b);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x1c);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x831);
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x1e);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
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
                iVar2 = f_0605E480();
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
                iVar2 = f_0605E480();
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
                  iVar2 = f_0605E480();
                  if (iVar2 == 0) {
                    x002_force_join(0x22);
                  }
                }
                else {
                  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x23);
                }
                iVar2 = x002_flag_test(0x831);
                if (iVar2 == 0) {
                  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
                }
                else {
                  x022_say(0x3d,0x80);
                  iVar2 = f_0605E480();
                  if (iVar2 == 0) {
                    x002_force_join(0x26);
                  }
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  x002_force_join(0x27);
                }
                x022_say(0x3d,0x80);
                iVar2 = f_0605E480();
                if (iVar2 == 0) {
                  pcVar4 = (code *)0x602a09c;
                }
                else {
                  pcVar4 = (code *)0x602a0a8;
                }
                (*pcVar4)(0x944);
                x022_say(0x3d,0x80);
                x002_flag_set(0x16f);
                *(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102) = 3;
                f_0605E5D0();
              }
              dVar6 = 0x9a8;
              (*(volatile u32 *)0x06023B04) = 0x9a8;
              x022_say(0x3d,0x80);
              goto LAB_0605fa5a;
            }
            while (iVar2 = (*(code *)0x6088000)(7), iVar2 != 3) {
              iVar2 = x002_get_unit_record(7);
              iVar3 = x002_get_unit_record(0);
              iVar2 = f_06061AF4(iVar3,iVar2);
              if (iVar2 == 0) {
                uVar7 = (uint)(iVar2 == 0);
              }
              else {
                iVar2 = x002_get_unit_record(7);
                iVar3 = x002_get_unit_record(0x14);
                iVar2 = f_06061AF4(iVar3,iVar2);
                if (iVar2 != 0) goto LAB_0605f37c;
                uVar7 = 2;
              }
              x003_msg_arg_set(uVar7,5);
              (*(volatile u32 *)0x06023B04) = 0x9cb;
              x022_say(0x3d,0x80);
            }
          }
        }
      }
      x022_portraits_close_all();
      x022_portraits_reset();
      break;
    case 1:
      (*(volatile u8 *)0x06061CFC) = (*(code *)0x6088048)(0,iVar2);
      s1st_debug_print_dec((*(volatile u8 *)0x06061CFC),10,10);
      if ((*(volatile u8 *)0x06061CFC) != 0xffffffff) {
        iVar2 = x002_chapter_file_id();
        s1st_load_at(iVar2,0x606325c,0,0x800);
        x003_window_palette(0x606325c);
        if (((*(volatile u8 *)0x06023A1E) != '\0') && ((*(volatile u8 *)0x060214BA) != 0)) {
          (*(code *)0x6088000)(0);
          (*(code *)0x6088000)(0x14);
          (*(code *)0x6088000)(7);
        }
        (*(volatile u8 *)0x06061CFC) = 1;
        (*(volatile u32 *)0x06061D04) = 1;
        dVar6 = 0x9b3;
        (*(volatile u32 *)0x06023B04) = 0x9b3;
        x022_say(0x3d,0x80);
LAB_0605fa5a:
        (*(volatile u32 *)0x06061D04) = 0;
        x003_msg_window(dVar6 + 1,0x88,0x28,0x81);
switchD_0605ef50_default:
        if (*(char *)((int)(*(u32 *volatile *)0x0602A054) + 0xfd) == '\0') {
          wVar1 = 0xf5;
        }
        else {
          wVar1 = 0xf4;
        }
        s1st_sound_cmd((int)(short)wVar1);
        (*(volatile u8 *)0x060214CC) = (*(u32 *volatile *)0x0602A054)[1];
        *(undefined4 *)((*(volatile u8 *)0x0602A06C) + 4) = 999;
        s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_sound_cmd(0xf0);
        (*(code *)0x60880cc)(*(undefined1 *)((int)(*(u32 *volatile *)0x0602A054) + 0x102));
        s1st_file_load_wait(0x1d3,0x6088000);
        s1st_fade_wait();
        f_06060464();
        return;
      }
      break;
    case 2:
    case 3:
      (*(code *)0x6088048)(0,iVar2);
      break;
    default:
      goto switchD_0605ef50_default;
    }
  } while( true );
}

ORIG(0x06061AF4) int f_06061AF4(byte *param_1,byte *param_2)
{
  byte bVar1;
  byte bVar2;
  
  do {
    bVar1 = *param_1;
    param_1 = param_1 + 1;
    bVar2 = *param_2;
    param_2 = param_2 + 1;
    if (bVar1 != bVar2) break;
  } while (bVar1 != 0);
  return (uint)bVar1 - (uint)bVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E138(void);


