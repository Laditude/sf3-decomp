/* X1DREAM.BIN: the scene's own code (the rest is the library's) */
#include "scene.h"
#include "widescreen.h"    /* the PC's widescreen (W2): side bars (WIDE_BARS) */

/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605E06C) void sc_list_draw_0605E06C(void)
{
    s1st_05544(0x06060CFC, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605E094) void sc_list_draw_0605E094(void)
{
    s1st_05544(0x06060D1C, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F84C(void);

ORIG(0x0605F84C) void f_0605F84C(void)
{
  int gold;
  u8 *pa;
  u8 *pb;
  int id;
  int found;
  int n;
  s16 *p;
  u16 *item;
  int total;
  int use;
  s32 (*fn)();

  gold = *(int *)((*(volatile u32 *)0x0602A054) + 0xc);
  pa = (u8 *)(*(volatile u32 *)0x0602A390);
  pb = (u8 *)(*(volatile u32 *)0x0602A39C);
#if OPT_FIX_CARRY_ITEM_SHIFT
  /* item k's count is byte k (the original reads byte k - 1); byte 0 is cleared as it was */
  *pa = 0;
  *pb = 0;
  pa = pa + 1;
  pb = pb + 1;
#endif
  id = 1;
  do {
    found = 0;
    n = 0;
    p = (s16 *)0x06060f34;
    do {
      if (*p == -1) break;
      n = n + 1;
      if (*p == id) {
        found = 1;
        break;
      }
      p = p + 3;
    } while (n < 0x100);
    total = *pa + *pb;
    s1st_debug_print_dec(*pa, 10, 8);
    s1st_debug_print_dec(*pb, 10, 9);
    item = (u16 *)x002_item_data(id);
    s1st_debug_print_dec(id, 10, 10);
    s1st_debug_print(0x605f82c, 10, 10);
    if (found) {
      use = total;
      if (total > p[2]) {
        use = p[2];
      }
      if (p[2] < 0x10) {
        s1st_debug_print_dec(use, 10, 0xb);
        s1st_debug_print(0x605f834, 10, 0xb);
        fn = (s32 (*)())0x0602a108;
      }
      else {
        s1st_debug_print_dec(use, 10, 0xb);
        s1st_debug_print(0x605f83c, 10, 0xb);
        fn = (s32 (*)())0x0602a0cc;
      }
      fn(p[1], use);
      total = total - use;
    }
    else {
      s1st_debug_print_dec(total, 10, 0xb);
    }
    if (!found || total > 0) {
      gold = gold + ((int)(*item * total * 4)) / 3;
    }
    *pa = 0;
    pa = pa + 1;
    *pb = 0;
    s1st_debug_print(0x605f844, 10, 0xc);
    s1st_debug_print_dec(gold, 10, 0xd);
    pb = pb + 1;
    if (DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) != 0) {
      s1st_wait_frames(10);
    }
    id = id + 1;
  } while (id <= 0xfe);
  x002_flagbyte_set(0x6c0, gold & 0xff);
  x002_flagbyte_set(0x6c8, (gold >> 8) & 0xff);
  x002_flagbyte_set(0x6d0, (gold >> 16) & 0xff);
  x002_flagbyte_set(0x6d8, (gold >> 24) & 0xff);
  *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = 500;
  id = 0x600;
  do {
    x002_flag_clear(id);
    id = id + 1;
  } while (id < 0x67f);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-22: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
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
#define f_0605E480 ((s32 (*)())FN(0x0605E480))
#define f_0605E510 ((s32 (*)())FN(0x0605E510))
#define f_06060CA0 ((s32 (*)())FN(0x06060CA0))
undefined4 f_0605E5D0(void);

ORIG(0x0605E5D0) undefined4 f_0605E5D0(void)
{
  word wVar1;
  bool bVar2;
  volatile int bVar3;
  undefined2 *puVar4;
  int iVar5;
  code *pcVar6;
  int iVar8;
  int iVar9;
  uint uVar10;
  dword dVar11;
  uint *puVar12;
  
  bVar3 = 0;
  puVar12 = (uint *)0x6024340;
  (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
  bank_s2_file_load(0x179,0x6088000);
  iVar9 = 0;
  bank_s2_file_load(0x17a,0x6078000);
  s1st_wait_frames(1);
  do {
    uVar10 = *puVar12 & 0xffff0000;
    if (((int)0x6043cff < (int)uVar10) && ((int)uVar10 < (int)0x6049000)) {
      s1st_task_remove(*puVar12);
    }
    iVar9 = iVar9 + 1;
    puVar12 = puVar12 + 2;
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
  s1st_task_add(FN(0x0605E4A8),0x100);
  dVar11 = 0x280000;
  do {
    iVar5 = s1st_vdp1_slot_find_free();
    iVar8 = iVar9 * 4;
    *(int *)(iVar8 + 0x6062a68) = iVar5;
    s1st_vdp1_slot_alloc(iVar5,0x10,0x10,2,*(int *)(iVar8 + 0x606225c),0x40);
    iVar5 = iVar9 * 2;
    *(word *)(iVar5 + 0x6062a74) = 0xe00;
    *(undefined2 *)(iVar5 + 0x6062a7c) = 0;
    *(word *)(iVar5 + 0x6062a84) = 0xf800;
    *(dword *)(iVar8 + 0x6062a90) = dVar11;
    iVar9 = iVar9 + 1;
    dVar11 = dVar11 + 0x40000;
  } while (iVar9 < 3);
  s1st_task_add(FN(0x0605E2B8),0x100);
  /* the pad 2 code B + X + Z (lib_xdisc.c sc_dream_0605E3D8, debug mode on): its task only with the debug code (OPT_STRIP_DEBUG) */
  if (OPT_DEBUG_PAD1 || DEBUG_ONLY((*(volatile s8 *)0x06023A10) != '\0')) {
    s1st_task_add(FN(0x0605E3D8),0x100);
  }
  s1st_load_wait();
  x002_cutscene_begin();
  s1st_task_add(FN(0x0605E138),0x178);
  x002_flag_clear(0x10f);
  iVar9 = x022_actor_get((*(u8 **)0x0602A054)[0x100]);
  *(undefined1 *)(iVar9 + 0x5c) = 0;
  x022_camera_move(0,-1,0,0);
  puVar4 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0;
  puVar4[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar4;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  if (*(s16 *)((*(u8 **)0x0602A054) + 0x10) == 5) {
    f_0605E510();
    s1st_wait_frames(1);
    (*(volatile u32 *)0x06060EAC) = 0;
    (*(volatile u32 *)0x06060EB0) = 1;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x995;
    x022_say(0x3d,0x80);
LAB_0605ed80:
    do {
      (*(code *)0x6088120)();
      (*(code *)0x6088084)();
      iVar9 = (*(code *)0x6088078)(1,(**(u32 **)0x0602A054 & 0xf0) >> 4);
      s1st_task_add(FN(0x0605E424),0x100);
      iVar9 = (*(code *)0x6088024)(0 < iVar9);
      s1st_task_remove(FN(0x0605E424));
      s1st_wait_frames(3);
    } while (iVar9 == -1);
    switch(iVar9) {
    case 0:
      while( true ) {
        x002_new_game();
        iVar9 = (*(code *)0x6088078)(2,0);
        if (iVar9 == 0) break;
        (*(volatile u32 *)0x06060EB0) = 0;
        x003_msg_window(0x972,0x88,0x28,0x81);
        iVar9 = f_0605E480();
        if (iVar9 != 0) break;
        iVar9 = (*(code *)0x6088048)(0,9);
        if (iVar9 != -1) {
          f_0605F84C();
          (*(volatile u32 *)0x06060EB0) = 1;
          (*(volatile u32 *)0x06023B04) = 0x97b;
          x022_say(0x3d,0x80);
          (*(volatile u32 *)0x06060EB0) = 0;
          x003_msg_window(0x97c,0x88,0x28,0x81);
          (*(volatile u32 *)0x06060EB0) = 1;
          (*(volatile u32 *)0x06023B04) = 0x97d;
          x022_say(0x3d,0x80);
          x022_say(0x3d,0x80);
          x022_say(0x3d,0x80);
          (*(volatile u32 *)0x06060EB0) = 0;
          x003_msg_window(0x980,0x88,0x28,0x81);
          (*(volatile u32 *)0x06060EB0) = 1;
          (*(volatile u32 *)0x06023B04) = 0x981;
          x022_say(0x3d,0x80);
          x022_say(0x3d,0x80);
          (*(volatile u32 *)0x06060EB0) = 0;
          x003_msg_window(0x983,0x88,0x28,0x81);
          goto switchD_0605ede0_default;
        }
      }
      uVar10 = (uint)!bVar3;
      if (!bVar3) {
        (*(volatile u32 *)0x06060EA8) = 1;
        (*(volatile u32 *)0x06060EB0) = 1;
        (*(volatile u32 *)0x06023B04) = 0x96b;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06060EB0) = 0;
        x003_msg_window(0x96c,0x88,0x28,0x81);
        (*(volatile u32 *)0x06023B04) = 0x96d;
        (*(volatile u32 *)0x06060EB0) = uVar10;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06060EA8) = 0;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06060EA8) = uVar10;
        x022_say(0x3d,0x80);
        (*(volatile u32 *)0x06060EB0) = 0;
        x003_msg_window(0x970,0x88,0x28,0x81);
        (*(volatile u32 *)0x06023B04) = 0x971;
        (*(volatile u32 *)0x06060EB0) = uVar10;
        x022_say(0x3d,0x80);
        bVar3 = 1;
      }
      (*(volatile u32 *)0x06060EA8) = 0;
      x022_face_prefetch(0);
      x022_face_prefetch(0x14);
      x022_face_prefetch(7);
      s1st_wait_frames(10);
      (*(volatile u32 *)0x06023B04) = 0x973;
      x022_say(0x3d,0x80);
      x022_portrait_open(0,0xa0,100,0x80);
      x022_portrait_set(0,0x1000);
      x022_say(0x3d,0x80);
      iVar9 = f_0605E480();
      x022_portrait_close(0);
      if (iVar9 == 0) goto LAB_0605f01c;
      while (iVar9 = (*(code *)0x6088000)(0), iVar9 != 3) {
LAB_0605f01c:
        (*(volatile u32 *)0x06023B04) = 0x975;
        x022_say(0x3d,0x80);
        x022_portrait_open(0x14,0xa0,100,0x80);
        x022_portrait_set(0x14,0x1000);
        x022_say(0x3d,0x80);
        iVar9 = f_0605E480();
        x022_portrait_close(0x14);
        if (iVar9 == 0) goto LAB_0605f0f8;
        while (iVar9 = (*(code *)0x6088000)(0x14), iVar9 != 3) {
          iVar9 = x002_get_unit_record(0x14);
          iVar5 = x002_get_unit_record(0);
          iVar9 = f_06060CA0(iVar5,iVar9);
          if (iVar9 == 0) {
            x003_msg_arg_set((uint)(iVar9 == 0),5);
            (*(volatile u32 *)0x06023B04) = 0x996;
            x022_say(0x3d,0x80);
          }
          else {
LAB_0605f0f8:
            (*(volatile u32 *)0x06023B04) = 0x977;
            x022_say(0x3d,0x80);
            x022_portrait_open(7,0xa0,100,0x80);
            x022_portrait_set(7,0x1000);
            x022_say(0x3d,0x80);
            iVar9 = f_0605E480();
            x022_portrait_close(7);
            if (iVar9 == 0) {
LAB_0605f190:
              x033_earlier_force();
              dVar11 = 0x979;
              (*(volatile u32 *)0x06023B04) = 0x979;
              x022_say(0x3d,0x80);
              goto LAB_0605f204;
            }
            while (iVar9 = (*(code *)0x6088000)(0x1f), iVar9 != 3) {
              iVar9 = x002_get_unit_record(7);
              iVar5 = x002_get_unit_record(0);
              iVar9 = f_06060CA0(iVar5,iVar9);
              if (iVar9 == 0) {
                uVar10 = (uint)(iVar9 == 0);
              }
              else {
                iVar9 = x002_get_unit_record(7);
                iVar5 = x002_get_unit_record(0x14);
                iVar9 = f_06060CA0(iVar5,iVar9);
                if (iVar9 != 0) goto LAB_0605f190;
                uVar10 = 2;
              }
              x003_msg_arg_set(uVar10,5);
              (*(volatile u32 *)0x06023B04) = 0x996;
              x022_say(0x3d,0x80);
            }
          }
        }
      }
      x022_portraits_close_all();
      x022_portraits_reset();
      goto LAB_0605ed80;
    case 1:
      goto switchD_0605ede0_caseD_1;
    case 2:
    case 3:
      (*(code *)0x6088048)(0,iVar9);
      goto LAB_0605ed80;
    default:
      goto switchD_0605ede0_default;
    }
  }
  if (*(s16 *)((*(u8 **)0x0602A054) + 0x12) == 2) {
    f_0605E510();
    s1st_wait_frames(1);
    (*(volatile u32 *)0x06060EAC) = 1;
    (*(volatile u32 *)0x06060EB0) = 0;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    x022_actor_set_anim(0x3f,3);
    x022_actor_set_anim(0x40,3);
    x022_wait(0x14);
    x003_msg_window(0x986,0x88,0x28,0x81);
    x003_msg_window(0x987,0x88,0x28,0x81);
    x003_msg_window(0x988,0x88,0x28,0x81);
    iVar5 = 0;
    s1st_vdp_queue(0x60610e0,0x25f00400,0x200);
    s1st_decompress(0x60612e0,0x60b0000);
    s1st_dma_copy(0x25c60000,0x60b0000,0x1c20);
    iVar9 = s1st_vdp1_slot_find_free();
    s1st_vdp1_slot_alloc(iVar9,0x78,0x3c,2,0x60b0000,0x40);
    s1st_task_add(FN(0x0605E06C),0x100);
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
    *(s16 *)((*(u8 **)0x0602A054) + 0x10) = 2;
    *(s16 *)((*(u8 **)0x0602A054) + 0x12) = 1;
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
    s1st_sound_cmd(0xf0);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
  }
  else {
    if (*(s16 *)((*(u8 **)0x0602A054) + 0x12) < 3) {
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
      (*(volatile u32 *)0x06060EAC) = 1;
      (*(volatile u32 *)0x06060EA8) = 1;
      s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      s1st_fade_wait();
      s1st_load_wait();
      if (((((*(volatile u16 *)0x060214AC) & 0xf00) == 0) && (x022_wait(0xf), ((*(volatile u16 *)0x060214AC) & 0xf00) == 0)) &&
         (x022_wait(0x1e), ((*(volatile u16 *)0x060214AC) & 0xf00) == 0)) {
        x022_wait(0x1e);
        x022_actor_set_anim(0x41,3);
        x022_actor_set_anim(0x42,3);
        s1st_wait_frames(3);
        x022_actor_set_speed(0x41,0x100000,0x20000);
        x022_actor_set_speed(0x42,0x100000,0x20000);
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
                (*(volatile u32 *)0x06060EAC) = 0;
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
                  x022_wait(0x1e);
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
      (*(volatile u32 *)0x06060EAC) = 0;
      f_0605E510();
      (*(volatile u32 *)0x06060EB0) = 1;
      (*(volatile u32 *)0x06023B04) = 0x966;
      x022_say(0x3d,0x80);
      if (((*(volatile u16 *)0x060214AC) & 0x800) == 0) {
        (*(volatile u32 *)0x06060EB0) = 0;
        x003_msg_window(0x967,0x88,0x28,0x81);
        if (((*(volatile u16 *)0x060214AC) & 0x800) == 0) {
          x022_actor_set_anim(0x3f,3);
          x022_actor_set_anim(0x40,3);
          x003_msg_window(0x968,0x88,0x28,0x81);
          bVar2 = ((*(volatile u16 *)0x060214AC) & 0x800) == 0;
          if (bVar2) {
            (*(volatile u32 *)0x06060EA8) = 0;
            (*(volatile u32 *)0x06023B04) = 0x969;
            (*(volatile u32 *)0x06060EB0) = (uint)bVar2;
            x022_say(0x3d,0x80);
            if (((*(volatile u16 *)0x060214AC) & 0x800) == 0) {
              x022_say(0x3d,0x80);
            }
          }
        }
      }
      goto LAB_0605ed80;
    }
    f_0605E510();
    s1st_wait_frames(1);
    (*(volatile u32 *)0x06060EAC) = 1;
    (*(volatile u32 *)0x06060EB0) = 0;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    x003_msg_window(0x989,0x88,0x28,0x81);
    x003_msg_window(0x98a,0x88,0x28,0x81);
    /* S2's COMPLETE save, as the Japanese disc has it (23 Nov 2026; the earlier draft came from an image with SF3X's patch:
     * its scene API 0x0243132C "go on to Scenario 3?" and a +0x12 that was a pointer): game state +0xFF 1, the continue
     * point +0x10 = 5 (the scene), +0x12 = 10 (the entry), X032 slot 9 (the save menu, 0x0608806C), +0xFF 0, then the
     * closing lines */
    *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0xff) = 1;
    *(undefined2 *)((*(u8 *volatile *)0x0602A054) + 0x10) = 5;
    *(undefined2 *)((*(u8 *volatile *)0x0602A054) + 0x12) = 10;
    (*(code *)0x608806c)();
    *(undefined1 *)((int)(*(u8 *volatile *)0x0602A054) + 0xff) = 0;
    {
      (*(volatile u32 *)0x06060EAC) = 0;
      x022_wait(0xf);
      (*(volatile u32 *)0x06060EAC) = 1;
      x022_wait(5);
      (*(volatile u32 *)0x06060EAC) = 0;
      x022_wait(10);
      (*(volatile u32 *)0x06060EAC) = 1;
      x022_wait(5);
      (*(volatile u32 *)0x06060EAC) = 0;
      (*(volatile u32 *)0x06060EB0) = 1;
      x022_wait(0x1e);
      (*(volatile u32 *)0x06023B04) = 0x98b;
      x022_say(0x3d,0x80);
      (*(volatile u32 *)0x06060EB0) = 0;
      x003_msg_window(0x98c,0x88,0x28,0x81);
      (*(volatile u32 *)0x06060EB0) = 1;
      (*(volatile u32 *)0x06023B04) = 0x98d;
      x022_say(0x3d,0x80);
      (*(volatile u32 *)0x06060EB0) = 0;
      x003_msg_window(0x98e,0x88,0x28,0x81);
      (*(volatile u32 *)0x06060EB0) = 1;
      (*(volatile u32 *)0x06023B04) = 0x98f;
      x022_say(0x3d,0x80);
      (*(volatile u32 *)0x06060EB0) = 0;
      x003_msg_window(0x990,0x88,0x28,0x81);
      (*(volatile u32 *)0x06060EB0) = 1;
      (*(volatile u32 *)0x06023B04) = 0x991;
      x022_say(0x3d,0x80);
      (*(volatile u32 *)0x06060EB0) = 0;
      x003_msg_window(0x992,0x88,0x28,0x81);
      x003_msg_window(0x993,0x88,0x28,0x81);
      x003_msg_window(0x994,0x88,0x28,0x81);
      (*(volatile u32 *)0x06023AF4) = 0x3c;
      s1st_sound_cmd(0xf0);
      s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      s1st_fade_wait();
      s1st_09D0C(5,0);
      s1st_09D0C(1,0);
      x002_flag_set(0x10f);
      x002_flag_set(0x113);
      s1st_callbacks_reset();
      bank_s2_file_load_wait(0x7f,0x25c30000);
      s1st_task_add(FN(0x0605E094),0x100);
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
    *(s16 *)((*(u8 **)0x0602A054) + 0x10) = 2;
    *(s16 *)((*(u8 **)0x0602A054) + 0x12) = 1;
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
    s1st_sound_cmd(0xf0);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_flag_clear(0x10f);
    x002_flag_clear(0x113);
  }
  pcVar6 = (code *)0x602a33c;
  goto LAB_0605f77c;
switchD_0605ede0_caseD_1:
  (*(volatile u32 *)0x06060EA8) = (*(code *)0x6088048)(0,iVar9);
  s1st_debug_print_dec((*(volatile u32 *)0x06060EA8),10,10);
  if ((*(volatile u32 *)0x06060EA8) != 0xffffffff) goto LAB_0605f1cc;
  goto LAB_0605ed80;
LAB_0605f1cc:
  iVar9 = x002_chapter_file_id();
  bank_s2_s3_file_load_part_wait(iVar9,0x6062268,0,0x800);
  x003_window_palette(0x6062268);
  (*(volatile u32 *)0x06060EA8) = 1;
  (*(volatile u32 *)0x06060EB0) = 1;
  dVar11 = 0x984;
  (*(volatile u32 *)0x06023B04) = 0x984;
  x022_say(0x3d,0x80);
LAB_0605f204:
  (*(volatile u32 *)0x06060EB0) = 0;
  x003_msg_window(dVar11 + 1,0x88,0x28,0x81);
switchD_0605ede0_default:
  if (*(s8 *)((*(u8 **)0x0602A054) + 0xfd) == '\0') {
    wVar1 = 0xf5;
  }
  else {
    wVar1 = 0xf4;
  }
  s1st_sound_cmd((int)(short)wVar1);
  (*(volatile u32 *)0x060214CC) = *(u32 *)((*(u8 **)0x0602A054) + 4);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_sound_cmd(0xf0);
  (*(code *)0x60880cc)((*(u8 **)0x0602A054)[0x102]);
  bank_s2_file_load_wait(0x16f,0x6088000);
  pcVar6 = (code *)FN1ST(0x06014090);
LAB_0605f77c:
  (*pcVar6)();
  WIDE_BARS(0);
  return 0;
}


/* The pad code B + X + Z (lib_xdisc.c sc_dream_0605E3D8's copy at 0x0605E3D8) read on pad 1 as well as pad 2 (OPT_DEBUG_PAD1, the
 * Tweak Retail debug mode; the user, 23 Nov 2026: "Have the controller combination work for controller 1 since it's an enabled
 * option so the controller 2 barrier is unneccessary"): pad 1's held word 0x060214AC has the buttons as pad 2's 0x060214BA does.
 * The rest is the original's: debug mode off, then the byte, 0x06023AC2, SGL 0x06009D0C(3, 6) and sound 0x246 */
#if OPT_DEBUG_PAD1
ORIG(0x0605E3D8) void dream_debug_code(void)
{
  if (((*(volatile u8 *)0x06023A1E) == ' ') && ((*(volatile u16 *)0x060214BA) == 0x150 || (*(volatile u16 *)0x060214AC) == 0x150)) {
    (*(volatile u8 *)0x06023A1E) = 1;
    (*(volatile u8 *)0x06023AC2) = 1;
    ((s32 (*)())FN1ST(0x06009D0C))(3, 6);
    s1st_sound_cmd(0x246);
  }
}
#endif
