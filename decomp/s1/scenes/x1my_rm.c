/* X1MY_RM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_0605F654 ((s32 (*)())FN(0x0605F654))
#define f_0605F680 ((s32 (*)())FN(0x0605F680))
#define f_0605FF94 ((s32 (*)())FN(0x0605FF94))
#define f_060602D0 ((s32 (*)())FN(0x060602D0))
#define f_06060318 ((s32 (*)())FN(0x06060318))
#define f_06060370 ((s32 (*)())FN(0x06060370))
#define f_06060438 ((s32 (*)())FN(0x06060438))
#define f_06060A9C ((s32 (*)())FN(0x06060A9C))
#define f_06060EE0 ((s32 (*)())FN(0x06060EE0))
#define f_06061004 ((s32 (*)())FN(0x06061004))
#define f_06061054 ((s32 (*)())FN(0x06061054))
#define f_0606131C ((s32 (*)())FN(0x0606131C))
#define f_06061480 ((s32 (*)())FN(0x06061480))
#define f_06061570 ((s32 (*)())FN(0x06061570))
#define f_06061A4C ((s32 (*)())FN(0x06061A4C))
void f_0605E0A8(void);
int f_0605E208(void);
int f_0605E234(void);
int f_0605E260(void);
int f_0605E28C(void);
undefined4 f_0605E2B8(void);
void f_0605E314(void);
int f_0605E41C(void);
int f_0605E484(void);
void f_0605E4E4(void);
void f_0605F730(int param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F874(void);
void f_0605FB20(void);
undefined4 f_0605FBD0(void);
void f_06062B78(uint param_1,short param_2,short param_3);
void f_06062E64(int param_1);

ORIG(0x0605E0A8) void f_0605E0A8(void)
{
  (*(volatile u32 *)0x06023B04) = 0x967;
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3e,-0x8000);
  return;
}

ORIG(0x0605E208) int f_0605E208(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06062E64(0x9a3);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E234) int f_0605E234(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06062E64(0x9a4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E260) int f_0605E260(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06062E64(0x9a5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E28C) int f_0605E28C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06062E64(0x9a6);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2B8) undefined4 f_0605E2B8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  if ((*(short *)((*(volatile u32 *)0x0602A054) + 0x12) < 10) && (6 < *(short *)((*(volatile u32 *)0x0602A054) + 0x12))) {
    s1st_sound_cmd(0x1d);
  }
  f_0605E314();
  iVar1 = x022_actor_get(0x4b);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E314) void f_0605E314(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
    }
    if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 4U)) {
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
    }
    if ((1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 7U)) &&
       (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 9)) {
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
      x022_actor_set_pos(0x49,0x10000000,0x10000000);
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    }
  }
  return;
}

ORIG(0x0605E41C) int f_0605E41C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x561);
  if (iVar1 != 0) {
    bank_s1_file_load(0x15d,0x6078000);
    s1st_load_wait();
    x033_set_class(0x46,7, 0x9b0, 0x9a7);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E484) int f_0605E484(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4a,0);
  bank_s1_file_load(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x4a,0x70, 0x9dd, 0x9a7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E4E4) void f_0605E4E4(void)
{
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4b,0);
  x022_face_load(0xdc);
  x022_portrait_open_face(0xdc,0x2a,0x34,1,0x80);
  f_0605F680(0x997);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F730) void f_0605F730(int param_1,undefined4 param_2,int param_3,int param_4)
{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = x002_item_equip_kind(param_3);
  iVar3 = x002_get_unit_record(param_1);
  uVar1 = *(undefined2 *)(iVar2 * 2 + iVar3 + 0x2c);
  iVar2 = x002_can_equip(param_1,param_3);
  if (iVar2 == 0) {
    iVar2 = (int)uVar1;
    iVar3 = x002_item_data((u8)(iVar2));
    if ((*(byte *)(iVar3 + 3) & 1) == 0) {
      iVar2 = x002_item_data((u8)(iVar2));
      if ((*(byte *)(iVar2 + 3) & 8) == 0) {
        x003_msg_arg_set(param_1,1);
        iVar2 = f_06061A4C(0x98c,0x70);
        if (iVar2 == 0) {
          x002_get_unit_record(param_1);
          x002_equip(param_1,param_4);
          iVar2 = x002_item_data(param_3);
          if ((*(byte *)(iVar2 + 3) & 1) != 0) {
            s1st_sound_cmd(0x104);
            iVar2 = x002_get_unit_record(param_1);
            *(undefined1 *)(iVar2 + 0xa6) = 1;
            x003_text_style_reset();
            x003_msg_arg_set(param_1,1);
            x003_msg_window(0x8bd,0xa0,0x70,1);
          }
          x003_window_remove_rect
                    ((*(volatile u32 *)0x0606417C),0,0,(int)*(short *)((*(volatile u32 *)0x0606417C) + 8),
                     (int)*(short *)((*(volatile u32 *)0x0606417C) + 10));
          f_06060A9C((*(volatile u32 *)0x0606417C),param_2,param_3,0,0);
        }
      }
    }
  }
  return;
}

ORIG(0x0605F874) void f_0605F874(void)
{
  bool bVar1;
  int iVar2;
  int iVar3;
  dword dVar4;
  int iVar5;
  int local_28;
  
  local_28 = 0;
  bVar1 = false;
  iVar5 = 0;
  if (0 < (*(volatile s16 *)0x06064944)) {
    do {
      iVar2 = x002_get_unit_record((int)*(short *)(iVar5 * 2 + 0x6064898));
      if (*(short *)(iVar2 + 0x36) == 0) {
        bVar1 = true;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < (*(volatile s16 *)0x06064944));
  }
  if (bVar1) {
    iVar5 = x002_flag_test(0x310);
    if (iVar5 == 0) {
      x003_msg_arg_set((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)),2);
      dVar4 = 0x985;
    }
    else {
      x003_msg_arg_set((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)),2);
      dVar4 = 0x984;
    }
    x003_msg_window(dVar4,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
    while (local_28 = f_06060438(5,local_28,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c))), local_28 != -1)
    {
      iVar2 = (int)*(short *)(local_28 * 2 + 0x6064898);
      x003_windows_close_all();
      iVar5 = x002_get_unit_record(iVar2);
      if (*(short *)(iVar5 + 0x36) == 0) {
        iVar5 = x002_can_equip(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
        if (iVar5 == 0) {
LAB_0605fa50:
          f_06061004();
          iVar5 = x002_give_item(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
          x003_window_remove_rect
                    ((*(volatile u32 *)0x0606417C),0,0,(int)*(short *)((*(volatile u32 *)0x0606417C) + 8),
                     (int)*(short *)((*(volatile u32 *)0x0606417C) + 10));
          f_06060A9C((*(volatile u32 *)0x0606417C),local_28,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c)),0,0);
          x003_msg_window(0x98b,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
          f_0605F730(iVar2,local_28,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c)),iVar5);
          f_06060EE0(1);
          *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c) = 0;
          x003_msg_window(0x98d,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
          return;
        }
        iVar5 = x002_get_unit_record(iVar2);
        CLS_TRY((u8 *)iVar5);
        iVar5 = x002_can_equip(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
        iVar3 = x002_get_unit_record(iVar2);
        CLS_UNDO((u8 *)iVar3);
        if (iVar5 == 0) goto LAB_0605fa50;
        x003_msg_arg_set(iVar2,1);
        iVar5 = f_06061A4C(0x988,0x5c);
        if (iVar5 == 0) goto LAB_0605fa50;
        dVar4 = 0x98a;
      }
      else {
        x003_msg_arg_set(iVar2,1);
        dVar4 = 0x987;
      }
      x003_msg_window(dVar4,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
      bank_s1_x008_tex_free();
    }
    f_06061004();
    f_06060EE0(1);
    x003_windows_close_all();
    dVar4 = 0x989;
  }
  else {
    dVar4 = 0x986;
  }
  x003_msg_window(dVar4,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
  return;
}

ORIG(0x0605FB20) void f_0605FB20(void)
{
  x003_msg_window(0x983,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
  return;
}

ORIG(0x0605FBD0) undefined4 f_0605FBD0(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  dword a0;
  undefined1 uVar5;
  int iVar6;
  int a0_00;
  int a0_01;
  
  iVar6 = 0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0;
  (*(volatile s16 *)0x0606475C) = 0x5a;
LAB_0605fbf0:
  a0 = 0x975;
  do {
    x003_msg_window(a0,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
    do {
      do {
        s1st_wait_frames(1);
        f_06061480(0);
        f_06061004();
        iVar6 = f_06060438(4,iVar6,0);
        if (iVar6 == -1) {
          f_06060EE0(1);
          x003_windows_close_all();
          x003_msg_window(0x976,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
          x003_msg_window(0x977,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
          goto LAB_0605ff3c;
        }
        a0_00 = (int)*(short *)(iVar6 * 2 + 0x6064898);
        iVar2 = f_06060370(a0_00);
      } while (iVar2 == 0);
      (*(int *)((u8 *)pipe_frame + 0xC)) = x002_get_unit_record(a0_00);
      s1st_debug_print_dec(a0_00,0x19,5);
      f_06060EE0(0);
      iVar2 = f_06061570(iVar6,4);
    } while (iVar2 == -1);
    x003_windows_close_all();
    uVar1 = *(undefined2 *)(iVar2 * 2 + (*(int *)((u8 *)pipe_frame + 0xC)) + 0x2c);
    uVar5 = (undefined1)uVar1;
    s1st_debug_print_dec(iVar2,0x19,6);
    iVar4 = (int)uVar1;
    s1st_debug_print_dec((u8)(iVar4),0x14,7);
    iVar3 = f_06060318((u8)(uVar5));
    if (iVar3 == 1) {
      x003_msg_window(0x97a,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
      x003_msg_window(0x982,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
      f_06061480(0);
      f_06061004();
      iVar3 = f_06060438(4,iVar6,0);
      if (iVar3 == -1) {
        f_06060EE0(1);
        x003_windows_close_all();
        iVar6 = 0x97b;
      }
      else {
        a0_01 = (int)*(short *)(iVar3 * 2 + 0x6064898);
        (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = f_0605FF94((u8)(uVar5),a0_01,&(*(int *)((u8 *)pipe_frame + 0x0)));
        if ((*(undefined4 *)((u8 *)pipe_frame + 0x4)) != 0) {
          f_0606131C(0,1);
          f_06061054(0);
          x003_windows_close_all();
          x003_msg_arg_set(a0_01,1);
          x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0x0)),5);
          iVar4 = f_06061A4C(0x97c,0x50);
          if (iVar4 == 0) {
            if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < (*(int *)((u8 *)pipe_frame + 0x0))) {
              iVar6 = 0x97e;
              goto LAB_0605feb2;
            }
            x003_msg_window(0x97f,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
            if (iVar2 < 2) {
              *(undefined2 *)(iVar2 * 2 + (*(int *)((u8 *)pipe_frame + 0xC)) + 0x2c) = 0;
              x002_unit_recalc(a0_00);
            }
            else {
              x002_remove_item(a0_00,iVar2 + -2);
            }
            x003_window_remove_rect
                      ((*(volatile u32 *)0x0606417C),0,0,(int)*(short *)((*(volatile u32 *)0x0606417C) + 8),
                       (int)*(short *)((*(volatile u32 *)0x0606417C) + 10));
            f_0605F654(-(*(int *)((u8 *)pipe_frame + 0x0)));
            f_0606131C(0,1);
            if (iVar3 == iVar6) {
              f_06060A9C((*(volatile u32 *)0x0606417C),iVar6,(u8)(uVar5),0,0);
            }
            x003_msg_window(0x980,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
            f_06060EE0(1);
            (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 1;
            *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c) = (undefined1)(*(undefined4 *)((u8 *)pipe_frame + 0x4));
          }
          else {
            f_06061004();
            f_06060EE0(1);
            iVar6 = 0x97d;
LAB_0605feb2:
            x003_msg_window(iVar6,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
          }
          f_06061004();
          goto LAB_0605ff3c;
        }
        x003_windows_close_all();
        x003_msg_arg_set(a0_01,1);
        x003_msg_arg_set(iVar4,2);
        iVar6 = 0x981;
      }
      x003_msg_window(iVar6,(int)(*(volatile s16 *)0x0606475C),0x14,0x81);
LAB_0605ff3c:
      f_06061004();
      f_06060EE0(1);
      x003_windows_close_all();
      return (*(undefined4 *)((u8 *)pipe_frame + 0x8));
    }
    if (iVar3 == 2) break;
    a0 = 0x978;
  } while( true );
  f_060602D0((u8)(uVar5),0,0,&(*(int *)((u8 *)pipe_frame + 0x0)));
  goto LAB_0605fbf0;
}

ORIG(0x06062B78) void f_06062B78(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0xa5c,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0xa5b,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06062E64) void f_06062E64(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6064578) + 0xa5b;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

