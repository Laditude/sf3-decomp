/* X1DREAM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the PC's widescreen (W2): side bars (WIDE_BARS) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define s1st_vdp_queue ((s32 (*)())FN1ST(0x0601700C))
#define x022_face_prefetch ((s32 (*)())0x060704A4)
#define x022_portraits_close_all ((s32 (*)())0x060704E0)
#define x022_portraits_reset ((s32 (*)())0x0607048C)
#define f_0605E488 ((s32 (*)())FN(0x0605E488))
#define f_0605E518 ((s32 (*)())FN(0x0605E518))
#define f_06060784 ((s32 (*)())FN(0x06060784))
undefined4 f_0605E5D8(void);

ORIG(0x0605E5D8) undefined4 f_0605E5D8(void)
{
  word wVar1;
  bool bVar2;
  bool bVar3;
  undefined2 *puVar4;
  int iVar5;
  code *pcVar6;
  int iVar8;
  int iVar9;
  uint *puVar10;
  dword dVar11;
  uint uVar12;
  
  bVar3 = false;
  puVar10 = (uint *)0x6024340;
  (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
  bank_s1_file_load(0x9c,0x2d0000);
  iVar9 = 0;
  bank_s1_file_load(0x161,0x6088000);
  bank_s1_file_load(0x162,0x6078000);
  s1st_wait_frames(1);
  do {
    uVar12 = *puVar10 & 0xffff0000;
    if (((int)0x6045fff < (int)uVar12) && ((int)uVar12 < (int)0x6048d00)) {
      s1st_task_remove(*puVar10);
    }
    iVar9 = iVar9 + 1;
    puVar10 = puVar10 + 2;
  } while (0x13 >= iVar9);
  s1st_wait_frames((uint)(0x13 < iVar9));
  s1st_DEC0(1);
  s1st_DEC0(0x10);
  s1st_09D0C(1,2);
  s1st_09D0C(5,1);
  s1st_CD5C(0);
  s1st_09D0C(-7,2);
  s1st_09D0C(-5,1);
  s1st_09D0C(-6,2);
  s1st_A234(0,0);
  WIDE_BARS(1);   /* the PC's widescreen (W2): Gabriel's room, RBG0's 512 x 256 picture (320 wide shown): black side bars */
  iVar9 = 0;
  s1st_task_add(FN(0x0605E4B0),0x100);
  dVar11 = 0x280000;
  do {
    iVar5 = s1st_vdp1_slot_find_free();
    iVar8 = iVar9 * 4;
    *(int *)(iVar8 + 0x60623b4) = iVar5;
    s1st_vdp1_slot_alloc(iVar5,0x10,0x10,2,*(int *)(iVar8 + 0x6061ba8),0x40);
    iVar5 = iVar9 * 2;
    *(word *)(iVar5 + 0x60623c0) = 0xe00;
    *(undefined2 *)(iVar5 + 0x60623c8) = 0;
    *(word *)(iVar5 + 0x60623d0) = 0xf800;
    *(dword *)(iVar8 + 0x60623dc) = dVar11;
    iVar9 = iVar9 + 1;
    dVar11 = dVar11 + 0x40000;
  } while (iVar9 < 3);
  s1st_task_add(FN(0x0605E2C0),0x100);
  /* the pad 2 code B + X + Z (lib_xdisc.c sc_dream_0605E3D8, debug mode on): its task only with the debug code (OPT_STRIP_DEBUG) */
  if (OPT_DEBUG_PAD1 || DEBUG_ONLY((*(volatile s8 *)0x06023A10) != '\0')) {
    s1st_task_add(FN(0x0605E3E0),0x100);
  }
  s1st_load_wait();
  x002_cutscene_begin();
  s1st_task_add(FN(0x0605E140),0x178);
  x002_flag_clear(0x10f);
  iVar9 = x022_actor_get((u8)((uint)*(byte *)((*(u8 *volatile *)0x0602A054) + 0x40)));
  *(undefined1 *)(iVar9 + 0x5c) = 0;
  x022_camera_move(0,-1,0,0);
  puVar4 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0;
  puVar4[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar4;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  if (*(short *)((*(u8 *volatile *)0x0602A054) + 0x10) == 0xa0) {   /* the continue point's scene (12 Nov 2026: was +4) */
    f_0605E518();
    s1st_wait_frames(1);
    (*(volatile u32 *)0x06060968) = 0;
    (*(volatile u32 *)0x0606096C) = 1;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x98c;
    x022_say(0x3d,0x80);
LAB_0605eda0:
    do {
      (*(code *)0x6088120)();
      (*(code *)0x6088084)();
      iVar9 = (*(code *)0x6088078)(1,(*(*(u8 *volatile *)0x0602A054) & 0xf0) >> 4);
      s1st_task_add(FN(0x0605E42C),0x100);
      iVar9 = (*(code *)0x6088024)(0 < iVar9);
      s1st_task_remove(FN(0x0605E42C));
      s1st_wait_frames(3);
    } while (iVar9 == -1);
    switch(iVar9) {
    case 0:
      if (!bVar3) {
        (*(volatile u32 *)0x06060964) = 1;
        (*(volatile u32 *)0x0606096C) = 1;
        (*(volatile u32 *)0x06023B04) = 0x96d;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x0606096C) = 0;
        x003_msg_window(0x96e,0x88,0x28,0x81);
        (*(volatile u32 *)0x0606096C) = 1;
        (*(volatile u32 *)0x06023B04) = 0x96f;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06060964) = 0;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06060964) = 1;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x0606096C) = 0;
        x003_msg_window(0x972,0x88,0x28,0x81);
        (*(volatile u32 *)0x0606096C) = 1;
        (*(volatile u32 *)0x06023B04) = 0x973;
        x022_say(0x3d,0x80);
        bVar3 = true;
      }
      (*(volatile u32 *)0x06060964) = 0;
      x022_face_prefetch(0);
      x022_face_prefetch(7);
      x022_face_prefetch(0x14);
      x002_new_game();
      s1st_wait_frames(10);
      (*(volatile u32 *)0x06023B04) = 0x974;
      x022_say(0x3d,0x80);
      x022_portrait_open(0,0xa0,100,0x80);
      x022_portrait_set(0,0x1000);
      x022_say(0x3d,0x80);
      iVar9 = f_0605E488();
      x022_portrait_close(0);
      if (iVar9 == 0) goto LAB_0605ef52;
      while (iVar9 = (*(code *)0x6088000)(0), iVar9 != 3) {
LAB_0605ef52:
        (*(volatile u32 *)0x06023B04) = 0x976;
        x022_say(0x3d,0x80);
        x022_portrait_open(0x14,0xa0,100,0x80);
        x022_portrait_set(0x14,0x1000);
        x022_say(0x3d,0x80);
        iVar9 = f_0605E488();
        x022_portrait_close(0x14);
        if (iVar9 == 0) goto LAB_0605f030;
        while (iVar9 = (*(code *)0x6088000)(0x14), iVar9 != 3) {
          iVar9 = x002_get_unit_record(0x14);
          iVar5 = x002_get_unit_record(0);
          iVar9 = f_06060784(iVar5,iVar9);
          if (iVar9 == 0) {
            x003_msg_arg_set((uint)(iVar9 == 0),5);
            (*(volatile u32 *)0x06023B04) = 0x98d;
            x022_say(0x3d,0x80);
          }
          else {
LAB_0605f030:
            (*(volatile u32 *)0x06023B04) = 0x978;
            x022_say(0x3d,0x80);
            x022_portrait_open(7,0xa0,100,0x80);
            x022_portrait_set(7,0x1000);
            x022_say(0x3d,0x80);
            iVar9 = f_0605E488();
            x022_portrait_close(7);
            if (iVar9 == 0) {
LAB_0605f0c8:
              dVar11 = 0x97a;
              (*(volatile u32 *)0x06023B04) = 0x97a;
              x022_say(0x3d,0x80);
              goto LAB_0605f10a;
            }
            while (iVar9 = (*(code *)0x6088000)(7), iVar9 != 3) {
              iVar9 = x002_get_unit_record(7);
              iVar5 = x002_get_unit_record(0);
              iVar9 = f_06060784(iVar5,iVar9);
              if (iVar9 == 0) {
                uVar12 = (uint)(iVar9 == 0);
              }
              else {
                iVar9 = x002_get_unit_record(7);
                iVar5 = x002_get_unit_record(0x14);
                iVar9 = f_06060784(iVar5,iVar9);
                if (iVar9 != 0) goto LAB_0605f0c8;
                uVar12 = 2;
              }
              x003_msg_arg_set(uVar12,5);
              (*(volatile u32 *)0x06023B04) = 0x98d;
              x022_say(0x3d,0x80);
            }
          }
        }
      }
      x022_portraits_close_all();
      x022_portraits_reset();
      goto LAB_0605eda0;
    case 1:
      goto switchD_0605ee00_caseD_1;
    case 2:
    case 3:
      (*(code *)0x6088048)(0,iVar9);
      goto LAB_0605eda0;
    default:
      goto switchD_0605ee00_default;
    }
  }
  if (*(short *)((int)(*(u8 *volatile *)0x0602A054) + 0x12) == 2) {
    f_0605E518();
    s1st_wait_frames(1);
    (*(volatile u32 *)0x06060968) = 1;
    (*(volatile u32 *)0x0606096C) = 0;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    x022_actor_set_anim(0x3f,3);
    x022_actor_set_anim(0x40,3);
    x022_wait(0x14);
    x003_msg_window(0x97e,0x88,0x28,0x81);
    x003_msg_window(0x97f,0x88,0x28,0x81);
    x003_msg_window(0x980,0x88,0x28,0x81);
    iVar5 = 0;
    s1st_vdp_queue(0x6060a2c,0x25f00400,0x200);
    s1st_decompress(0x6060c2c,0x60b0000);
    s1st_dma_copy(0x25c60000,0x60b0000,0x1c20);
    iVar9 = s1st_vdp1_slot_find_free();
    s1st_vdp1_slot_alloc(iVar9,0x78,0x3c,2,0x60b0000,0x40);
    s1st_task_add(FN(0x0605E074),0x100);
    s1st_set_sys_byte(-5,0x1f);
    s1st_wait_frames(1);
    do {
      s1st_set_sys_byte(-5,(u16)(0x1fU - iVar5 & 0xffff));
      s1st_wait_frames(1);
      iVar5 = iVar5 + 1;
    } while (iVar5 < 0x20);
    x022_wait(0x1e);
    iVar9 = 0;
    do {
      if ((*(volatile u16 *)0x060214AC) != 0) break;
      s1st_wait_frames(1);
      iVar9 = iVar9 + 1;
    } while (iVar9 < 0x708);
    puVar10 = (*(u8 *volatile *)0x0602A054);
    *(undefined2 *)((*(u8 *volatile *)0x0602A054) + 0x10) = 2;   /* scene 2 entry 1 (12 Nov 2026: was +4) */
    *(undefined2 *)((int)puVar10 + 0x12) = 1;
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
    s1st_sound_cmd(0xf0);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
  }
  else {
    if (*(short *)((int)(*(u8 *volatile *)0x0602A054) + 0x12) < 3) {
      iVar9 = x022_actor_get(0x3f);
      *(dword *)(iVar9 + 0xc) = 0xffc00000;
      *(dword *)(iVar9 + 0x10) = 0xa00000;
      *(undefined4 *)(iVar9 + 0x14) = 0;
      *(dword *)(iVar9 + 0x3c) = 0x80000000;
      *(dword *)(iVar9 + 0x40) = 0x80000000;
      *(dword *)(iVar9 + 0x44) = 0x80000000;
      iVar9 = x022_actor_get(0x40);
      *(dword *)(iVar9 + 0xc) = 0xffc00000;
      *(dword *)(iVar9 + 0x10) = 0xa00000;
      *(undefined4 *)(iVar9 + 0x14) = 0;
      *(dword *)(iVar9 + 0x3c) = 0x80000000;
      *(dword *)(iVar9 + 0x40) = 0x80000000;
      *(dword *)(iVar9 + 0x44) = 0x80000000;
      x022_actor_set_anim(0x3f,1);
      x022_actor_set_anim(0x40,1);
      iVar9 = x022_actor_get(0x41);
      *(dword *)(iVar9 + 0xc) = 0x100000;
      *(dword *)(iVar9 + 0x10) = 0x200000;
      *(undefined4 *)(iVar9 + 0x14) = 0;
      *(dword *)(iVar9 + 0x3c) = 0x80000000;
      *(dword *)(iVar9 + 0x40) = 0x80000000;
      *(dword *)(iVar9 + 0x44) = 0x80000000;
      iVar9 = x022_actor_get(0x42);
      *(dword *)(iVar9 + 0xc) = 0x100000;
      *(dword *)(iVar9 + 0x10) = 0x200000;
      *(undefined4 *)(iVar9 + 0x14) = 0;
      *(dword *)(iVar9 + 0x3c) = 0x80000000;
      *(dword *)(iVar9 + 0x40) = 0x80000000;
      *(dword *)(iVar9 + 0x44) = 0x80000000;
      x022_actor_set_anim(0x41,2);
      x022_actor_set_anim(0x42,2);
      s1st_wait_frames(1);
      (*(volatile u32 *)0x06060968) = 1;
      (*(volatile u32 *)0x06060964) = 1;
      s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      s1st_fade_wait();
      s1st_load_wait();
      if (((((*(volatile u16 *)0x060214AC) & 0xf00) == 0) && (x022_wait(0xf), ((*(volatile u16 *)0x060214AC) & 0xf00) == 0)) &&
         (x022_wait(0x1e), ((*(volatile u16 *)0x060214AC) & 0xf00) == 0)) {
        x022_wait(0x1e);
        x022_actor_set_anim(0x41,3);
        x022_actor_set_anim(0x42,3);
        s1st_wait_frames(3);
        x022_actor_set_speed(0x41,0x100000,0x10000);
        x022_actor_set_speed(0x42,0x100000,0x10000);
        iVar9 = x022_actor_get(0x41);
        *(undefined1 *)(iVar9 + 0x5d) = 0;
        iVar9 = x022_actor_get(0x42);
        *(undefined1 *)(iVar9 + 0x5d) = 0;
        iVar9 = x022_actor_get(0x41);
        x005_obj_move_to(iVar9,0xffc00000,0x1400000,0x800000);
        iVar9 = x022_actor_get(0x42);
        x005_obj_move_to(iVar9,0xffc00000,0x1400000,0x800000);
        x022_wait(0xf);
        x022_actor_set_speed(0x3f,0x100000,0x10000);
        x022_actor_set_speed(0x40,0x100000,0x10000);
        iVar9 = x022_actor_get(0x3f);
        *(undefined1 *)(iVar9 + 0x5d) = 0;
        iVar9 = x022_actor_get(0x40);
        *(undefined1 *)(iVar9 + 0x5d) = 0;
        iVar9 = x022_actor_get(0x3f);
        *(undefined1 *)(iVar9 + 0x60) = 1;
        iVar9 = x022_actor_get(0x40);
        *(undefined1 *)(iVar9 + 0x60) = 1;
        x022_actor_set_anim(0x3f,2);
        x022_actor_set_anim(0x40,2);
        iVar9 = x022_actor_get(0x40);
        *(dword *)(iVar9 + 0x14) = 0x20000;
        iVar9 = x022_actor_get(0x3f);
        x005_obj_move_to(iVar9,0xffc00000,0xffd00000,0);
        iVar9 = x022_actor_get(0x40);
        x005_obj_move_to(iVar9,0xffc00000,0xffd00000,0);
        if (((*(volatile u16 *)0x060214AC) & 0xf00) == 0) {
          x022_wait(10);
          x022_actor_set_speed(0x3f,0x80000,0x40000);
          x022_actor_set_speed(0x40,0x80000,0x40000);
          x022_wait(5);
          x022_actor_set_speed(0x3f,0x60000,0x30000);
          x022_actor_set_speed(0x40,0x60000,0x30000);
          x022_wait(5);
          x022_actor_set_speed(0x3f,0x40000,0x20000);
          x022_actor_set_speed(0x40,0x40000,0x20000);
          x022_wait(5);
          x022_actor_set_speed(0x3f,0x20000,0x10000);
          x022_actor_set_speed(0x40,0x20000,0x10000);
          x022_wait(5);
          x022_actor_set_speed(0x3f,0x10000,0);
          x022_actor_set_speed(0x40,0x10000,0);
          x022_wait(5);
          x022_actor_set_speed(0x3f,0x8000,0x4000);
          x022_actor_set_speed(0x40,0x8000,0x4000);
          x022_actor_wait_move(0x41);
          if (((*(volatile u16 *)0x060214AC) & 0xf00) == 0) {
            iVar9 = x022_actor_get(0x3f);
            *(undefined1 *)(iVar9 + 0x5d) = 4;
            iVar9 = x022_actor_get(0x40);
            *(undefined1 *)(iVar9 + 0x5d) = 4;
            x022_wait(0x1e);
            x022_actor_set_anim(0x3f,3);
            x022_actor_set_anim(0x40,3);
            if ((((*(volatile u16 *)0x060214AC) & 0xf00) == 0) && (x022_wait(0x1e), ((*(volatile u16 *)0x060214AC) & 0xf00) == 0)) {
              x022_wait(0x1e);
              x022_actor_set_anim(0x3f,4);
              x022_actor_set_anim(0x40,4);
              x022_actor_set_speed(0x3f,0x80000,0x20000);
              x022_actor_set_speed(0x40,0x80000,0x20000);
              iVar9 = x022_actor_get(0x3f);
              *(undefined1 *)(iVar9 + 0x5d) = 0;
              iVar9 = x022_actor_get(0x40);
              *(undefined1 *)(iVar9 + 0x5d) = 0;
              iVar9 = x022_actor_get(0x3f);
              *(undefined1 *)(iVar9 + 0x60) = 0;
              iVar9 = x022_actor_get(0x40);
              *(undefined1 *)(iVar9 + 0x60) = 0;
              iVar9 = x022_actor_get(0x3f);
              x005_obj_move_to(iVar9,0x2c0000,0x100000,0);
              iVar9 = x022_actor_get(0x40);
              x005_obj_move_to(iVar9,0x2c0000,0x100000,0x20000);
              x022_actor_wait_move(0x40);
              if ((((*(volatile u16 *)0x060214AC) & 0xf00) == 0) && (x022_wait(0x1e), ((*(volatile u16 *)0x060214AC) & 0xf00) == 0)) {
                x022_wait(0x1e);
                (*(volatile u32 *)0x06060968) = 0;
                iVar9 = x022_actor_get(0x3f);
                *(undefined1 *)(iVar9 + 0x60) = 1;
                iVar9 = x022_actor_get(0x40);
                *(undefined1 *)(iVar9 + 0x60) = 1;
                iVar9 = x022_actor_get(0x3f);
                x005_obj_move_to(iVar9,0xffc00000,0xffd00000,0);
                iVar9 = x022_actor_get(0x40);
                x005_obj_move_to(iVar9,0xffc00000,0xffd00000,0);
                x022_actor_wait_move(0x40);
                x022_wait(2);
                iVar9 = x022_actor_get(0x3f);
                *(undefined1 *)(iVar9 + 0x5d) = 4;
                iVar9 = x022_actor_get(0x40);
                *(undefined1 *)(iVar9 + 0x5d) = 4;
                iVar9 = x022_actor_get(0x3f);
                *(undefined4 *)(iVar9 + 0x2c) = 0;
                iVar9 = x022_actor_get(0x40);
                *(undefined4 *)(iVar9 + 0x2c) = 0;
                if (((*(volatile u16 *)0x060214AC) & 0xf00) == 0) {
                  x022_wait(0x1e, 0x1F);
                  x022_actor_set_anim(0x3f,3);
                  x022_actor_set_anim(0x40,3);
                  if (((*(volatile u16 *)0x060214AC) & 0xf00) == 0) {
                    x022_wait(0x1e);
                  }
                }
              }
            }
          }
        }
      }
      (*(volatile u32 *)0x06060968) = 0;
      f_0605E518();
      (*(volatile u32 *)0x0606096C) = 1;
      (*(volatile u32 *)0x06023B04) = 0x968;
      x022_say(0x3d,0x80);
      if (((*(volatile u16 *)0x060214AC) & 0xf00) == 0) {
        (*(volatile u32 *)0x0606096C) = 0;
        x003_msg_window(0x969,0x88,0x28,0x81);
        if (((*(volatile u16 *)0x060214AC) & 0xf00) == 0) {
          x022_actor_set_anim(0x3f,3);
          x022_actor_set_anim(0x40,3);
          x003_msg_window(0x96a,0x88,0x28,0x81);
          bVar2 = ((*(volatile u16 *)0x060214AC) & 0xf00) == 0;
          if (bVar2) {
            (*(volatile u32 *)0x06060964) = 0;
            (*(volatile u32 *)0x06023B04) = 0x96b;
            (*(volatile u32 *)0x0606096C) = (uint)bVar2;
            x022_say(0x3d,0x80);
            if (((*(volatile u16 *)0x060214AC) & 0xf00) == 0) {
              x022_say(0x3d,0x80);
            }
          }
        }
      }
      goto LAB_0605eda0;
    }
    f_0605E518();
    s1st_wait_frames(1);
    (*(volatile u32 *)0x06060968) = 1;
    (*(volatile u32 *)0x0606096C) = 0;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    x003_msg_window(0x981,0x88,0x28,0x81);
    x003_msg_window(0x982,0x88,0x28,0x81);
    /* S1's COMPLETE save, as S1 has it: game state +0xFF 1, the continue point +0x10/+0x12 (this scene, 0xA0, entry 10),
     * X032 slot 9 (the save menu), +0xFF 0, then the closing lines and the logo (12 Nov 2026: SF3X's port called its
     * scene API 9 here, "go on to Scenario 2?", and left out the lines on Yes: taken out of the port; the draft's +4 for
     * +0x10 was a u32 index) */
    *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0xff) = 1;
    *(undefined2 *)((*(u8 *volatile *)0x0602A054) + 0x10) = 0xa0;
    *(undefined2 *)((*(u8 *volatile *)0x0602A054) + 0x12) = 10;
    (*(code *)0x608806c)();
    *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0xff) = 0;
    {
      (*(volatile u32 *)0x06060968) = 0;
      x022_wait(0xf);
      (*(volatile u32 *)0x06060968) = 1;
      x022_wait(5);
      (*(volatile u32 *)0x06060968) = 0;
      x022_wait(10);
      (*(volatile u32 *)0x06060968) = 1;
      x022_wait(5);
      (*(volatile u32 *)0x06060968) = 0;
      (*(volatile u32 *)0x0606096C) = 1;
      x022_wait(0x1e);
      (*(volatile u32 *)0x06023B04) = 0x983;
      x022_say(0x3d,0x80);
      x022_say(0x3d,0x80);
      (*(volatile u32 *)0x0606096C) = 0;
      x003_msg_window(0x985,0x88,0x28,0x81);
      (*(volatile u32 *)0x0606096C) = 1;
      (*(volatile u32 *)0x06023B04) = 0x986;
      x022_say(0x3d,0x80);
      (*(volatile u32 *)0x0606096C) = 0;
      x003_msg_window(0x987,0x88,0x28,0x81);
      (*(volatile u32 *)0x0606096C) = 1;
      (*(volatile u32 *)0x06023B04) = 0x988;
      x022_say(0x3d,0x80);
      (*(volatile u32 *)0x0606096C) = 0;
      x003_msg_window(0x989,0x88,0x28,0x81);
      (*(volatile u32 *)0x0606096C) = 1;
      (*(volatile u32 *)0x06023B04) = 0x98a;
      x022_say(0x3d,0x80);
      (*(volatile u32 *)0x0606096C) = 0;
      x003_msg_window(0x98b,0x88,0x28,0x81);
      (*(volatile u32 *)0x06023AF4) = 0x3c;
      s1st_sound_cmd(0xf0);
      s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      s1st_fade_wait();
      s1st_09D0C(5,0);
      s1st_09D0C(1,0);
      x002_flag_set(0x10f);
      x002_flag_set(0x113);
      s1st_callbacks_reset();
      bank_s1_file_load_wait(0x9a,0x25c30000);
      s1st_task_add(FN(0x0605E09C),0x100);
      s1st_sound_cmd(0x2c);
      x022_wait(1);
      s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      iVar9 = 0;
      s1st_fade_wait();
      x022_wait(300);
      do {
        if ((*(volatile u16 *)0x060214AC) != 0) break;
        s1st_wait_frames(1);
        iVar9 = iVar9 + 1;
      } while (iVar9 < 0x708);
    }
    puVar10 = (*(u8 *volatile *)0x0602A054);
    *(undefined2 *)((*(u8 *volatile *)0x0602A054) + 0x10) = 2;   /* scene 2 entry 1 (12 Nov 2026: was +4) */
    *(undefined2 *)((int)puVar10 + 0x12) = 1;
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
    s1st_sound_cmd(0xf0);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_flag_clear(0x10f);
    x002_flag_clear(0x113);
  }
  pcVar6 = (code *)0x602a33c;
  goto LAB_0605f682;
switchD_0605ee00_caseD_1:
  iVar9 = (*(code *)0x6088048)(0,iVar9);
  if (iVar9 != -1) goto LAB_0605f0f0;
  goto LAB_0605eda0;
LAB_0605f0f0:
  (*(volatile u32 *)0x06060964) = 1;
  (*(volatile u32 *)0x0606096C) = 1;
  dVar11 = 0x97c;
  (*(volatile u32 *)0x06023B04) = 0x97c;
  x022_say(0x3d,0x80);
LAB_0605f10a:
  (*(volatile u32 *)0x0606096C) = 0;
  x003_msg_window(dVar11 + 1,0x88,0x28,0x81);
switchD_0605ee00_default:
  iVar9 = x002_chapter_file_id();
  bank_s1_s3_file_load_part_wait(iVar9,0x6061bb4,0,0x800);
  x003_window_palette(0x6061bb4);
  if (*(char *)((int)(*(u8 *volatile *)0x0602A054) + 0xfd) == '\0') {
    wVar1 = 0xf5;
  }
  else {
    wVar1 = 0xf4;
  }
  s1st_sound_cmd((int)(short)wVar1);
  (*(volatile u32 *)0x060214CC) = (*(u8 *volatile *)0x0602A054)[1];
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_sound_cmd(0xf0);
  (*(code *)0x60880cc)((u8)(*(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0x102)));
  bank_s1_file_load_wait(0x158,0x6088000);
  pcVar6 = (code *)FN1ST(0x06014090);
LAB_0605f682:
  (*pcVar6)();
  WIDE_BARS(0);
  return 0;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605E074) void sc_list_draw_0605E074(void)
{
    s1st_05544(0x060607B8, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605E09C) void sc_list_draw_0605E09C(void)
{
    s1st_05544(0x060607D8, MEM32(0x06023A18) + 0xA0000);
}

/* The pad code B + X + Z (lib_xdisc.c sc_dream_0605E3D8's copy at 0x0605E3E0) read on pad 1 as well as pad 2 (OPT_DEBUG_PAD1, the
 * Tweak Retail debug mode; the user, 23 Nov 2026: "Have the controller combination work for controller 1 since it's an enabled
 * option so the controller 2 barrier is unneccessary"): pad 1's held word 0x060214AC has the buttons as pad 2's 0x060214BA does.
 * The rest is the original's: debug mode off, then the byte, 0x06023AC2, SGL 0x06009D0C(3, 6) and sound 0x246 */
#if OPT_DEBUG_PAD1
ORIG(0x0605E3E0) void dream_debug_code(void)
{
  if (((*(volatile u8 *)0x06023A1E) == ' ') && ((*(volatile u16 *)0x060214BA) == 0x150 || (*(volatile u16 *)0x060214AC) == 0x150)) {
    (*(volatile u8 *)0x06023A1E) = 1;
    (*(volatile u8 *)0x06023AC2) = 1;
    ((s32 (*)())FN1ST(0x06009D0C))(3, 6);
    s1st_sound_cmd(0x246);
  }
}
#endif
