/* X1S_RM51.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_debug_mark ((s32 (*)())FN1ST(0x060146C4))
#define x008_texts_free ((s32 (*)())0x06054590)
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_0605F950 ((s32 (*)())FN(0x0605F950))
#define f_0605F9C8 ((s32 (*)())FN(0x0605F9C8))
#define f_0605FA80 ((s32 (*)())FN(0x0605FA80))
#define f_0605FCDC ((s32 (*)())FN(0x0605FCDC))
#define f_060610D0 ((s32 (*)())FN(0x060610D0))
#define f_060610FC ((s32 (*)())FN(0x060610FC))
#define f_060615A4 ((s32 (*)())FN(0x060615A4))
#define f_06061828 ((s32 (*)())FN(0x06061828))
#define f_06061D2C ((s32 (*)())FN(0x06061D2C))
#define f_06062238 ((s32 (*)())FN(0x06062238))
#define f_06062290 ((s32 (*)())FN(0x06062290))
#define f_06062358 ((s32 (*)())FN(0x06062358))
#define f_060629D4 ((s32 (*)())FN(0x060629D4))
#define f_06062DE4 ((s32 (*)())FN(0x06062DE4))
#define f_06062F08 ((s32 (*)())FN(0x06062F08))
#define f_060632DC ((s32 (*)())FN(0x060632DC))
#define f_060633FC ((s32 (*)())FN(0x060633FC))
#define f_060634A4 ((s32 (*)())FN(0x060634A4))
#define f_06063978 ((s32 (*)())FN(0x06063978))
int f_0605E06C(void);
int f_0605E0E8(void);
void f_0605E158(void);
void f_0605E230(void);
void f_0605E340(void);
void f_0605E41C(void);
void f_0605E4F8(void);
void f_0605E5D4(void);
void f_0605E658(void);
void f_0605E6DC(void);
void f_0605E760(void);
void f_0605E7E4(void);
int f_0605E868(void);
undefined4 f_0605E95C(void);
void f_06060C94(int param_1,dword param_2);
void f_06060D4C(uint param_1,short param_2,short param_3);
void f_06060F38(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
void f_06061038(int param_1);
void f_060611B4(int param_1,undefined4 param_2,int param_3,int param_4);
void f_060612F0(void);
void f_06061584(void);
undefined4 f_06061630(void);
undefined4 f_06061D80(int param_1,int param_2,int param_3);
undefined4 f_06061F64(int param_1,int param_2,undefined4 param_3);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  bank_s2_file_load(0x174,0x6078000);
  s1st_load_wait();
  x033_set_class(0x3d,10, 0x9ae, 0x9a5);
  x022_actor_turn_to(0x3d,-0x8000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0E8) int f_0605E0E8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0x14);
  bank_s2_file_load(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x3e,0x6e, 0x9db, 0x9a5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E158) void f_0605E158(void)
{
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,0x14);
  x022_face_load(0xdc);
  x022_portrait_open_face(0xdc,0x2a,0x34,1,0x880);
  f_060610FC(0x98b);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E230) void f_0605E230(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0x14);
    if (0xdffe < (ushort)(*(short *)(iVar1 + 8) + 0xefffU)) {
      f_0605F950(0x1f5,0x60652d4);
      f_0605F950(0x1f7,0x6065274);
      f_0605F9C8(0x1f7);
      f_0605FA80(0x1f5,0x10000000,0x10000000);
      f_0605FA80(0x1f7,0x10000000,0x10000000);
      x002_flag_set(0x201);
    }
    if ((ushort)(*(short *)(iVar1 + 8) + 0x9000U) < 0x2001) {
      f_0605F950(0x1f5,0x6065274);
      f_0605F950(0x1f7,0x60652d4);
      f_0605F9C8(0x1f7);
      f_0605FA80(0x1f5,0x10000000,0x10000000);
      f_0605FA80(0x1f7,0x10000000,0x10000000);
      x002_flag_set(0x201);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E340) void f_0605E340(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0x14);
    if ((ushort)(*(short *)(iVar1 + 8) + 0xd000U) < 0x2001) {
      f_0605F950(0x1fb,0x60652d4);
      f_0605F9C8(0x1fb);
      f_0605FA80(0x1fb,0x10000000,0x10000000);
      x002_flag_set(0x202);
    }
    if ((ushort)(*(short *)(iVar1 + 8) + 0x5000U) < 0x2001) {
      f_0605F950(0x1fb,0x6065274);
      f_0605F9C8(0x1fb);
      f_0605FA80(0x1fb,0x10000000,0x10000000);
      x002_flag_set(0x202);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E41C) void f_0605E41C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0x14);
    if ((ushort)(*(short *)(iVar1 + 8) + 0xd000U) < 0x2001) {
      f_0605F950(0x1f9,0x60652d4);
      f_0605F9C8(0x1f9);
      f_0605FA80(0x1f9,0x10000000,0x10000000);
      x002_flag_set(0x203);
    }
    if ((ushort)(*(short *)(iVar1 + 8) + 0x5000U) < 0x2001) {
      f_0605F950(0x1f9,0x6065274);
      f_0605F9C8(0x1f9);
      f_0605FA80(0x1f9,0x10000000,0x10000000);
      x002_flag_set(0x203);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E4F8) void f_0605E4F8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0x14);
    if (0xdffe < (ushort)(*(short *)(iVar1 + 8) + 0xefffU)) {
      f_0605F950(0x1fd,0x60652d4);
      f_0605F9C8(0x1fd);
      f_0605FA80(0x1fd,0x10000000,0x10000000);
      x002_flag_set(0x204);
    }
    if ((ushort)(*(short *)(iVar1 + 8) + 0x9000U) < 0x2001) {
      f_0605F950(0x1fd,0x6065274);
      f_0605F9C8(0x1fd);
      f_0605FA80(0x1fd,0x10000000,0x10000000);
      x002_flag_set(0x204);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E5D4) void f_0605E5D4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F950(0x1ed,0x60652d4);
    f_0605F9C8(0x1ed);
    f_0605FA80(0x1ed,0x10000000,0x10000000);
    x002_flag_set(0x205);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E658) void f_0605E658(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F950(0x1e6,0x60652d4);
    f_0605F9C8(0x1e6);
    f_0605FA80(0x1e6,0x10000000,0x10000000);
    x002_flag_set(0x206);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E6DC) void f_0605E6DC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F950(0x1ef,0x60652d4);
    f_0605F9C8(0x1ef);
    f_0605FA80(0x1ef,0x10000000,0x10000000);
    x002_flag_set(0x207);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E760) void f_0605E760(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x208);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F950(499,0x60652d4);
    f_0605F9C8(499);
    f_0605FA80(499,0x10000000,0x10000000);
    x002_flag_set(0x208);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E7E4) void f_0605E7E4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x209);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F950(0x1f0,0x60652d4);
    f_0605F9C8(0x1f0);
    f_0605FA80(0x1f0,0x10000000,0x10000000);
    x002_flag_set(0x209);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E868) int f_0605E868(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060C94(1,0x9a4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E95C) undefined4 f_0605E95C(void)
{
  x002_cutscene_begin();
  s1st_debug_print(0x605e940,0,0x14);
  x002_flag_clear(0x201);
  x002_flag_clear(0x202);
  x002_flag_clear(0x203);
  x002_flag_clear(0x204);
  x002_flag_clear(0x205);
  x002_flag_clear(0x206);
  x002_flag_clear(0x207);
  x002_flag_clear(0x208);
  x002_flag_clear(0x209);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x06060C94) void f_06060C94(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa5c;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

ORIG(0x06060D4C) void f_06060D4C(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa5b,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa5a,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06060F38) void f_06060F38(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa5c;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x0606474C) = 0;
  s1st_task_add(FN(0x0605FD58),0x100);
  (*(volatile u32 *)0x06065578) = param_2;
  (*(volatile u32 *)0x0606557C) = param_3;
  (*(volatile u32 *)0x06065580) = param_4;
  f_0605FCDC(0x6065578);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x0606557C) = param_4;
  (*(volatile u32 *)0x06065580) = param_3;
  f_0605FCDC(0x6065578);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x0605FD58));
  return;
}

ORIG(0x06061038) void f_06061038(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x606558c) + 0xa5a;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

ORIG(0x060611B4) void f_060611B4(int param_1,undefined4 param_2,int param_3,int param_4)
{
  ushort uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = x002_item_equip_kind(param_3);
  iVar3 = x002_get_unit_record(param_1);
  uVar1 = *(ushort *)(iVar2 * 2 + iVar3 + 0x2c);
  iVar2 = x002_can_equip(param_1,param_3);
  if (iVar2 == 0) {
    iVar3 = (int)(short)(uVar1 & 0x1ff);
    iVar2 = x002_item_data(iVar3);
    if ((*(byte *)(iVar2 + 3) & 1) == 0) {
      iVar2 = x002_item_data(iVar3);
      if ((*(byte *)(iVar2 + 3) & 8) == 0) {
        x003_msg_arg_set(param_1,1);
        iVar2 = f_06063978(0x981,0x70);
        if (iVar2 == 0) {
          x002_get_unit_record(param_1);
          x002_equip(param_1,param_4);
          iVar2 = x002_item_data(param_3);
          if ((*(byte *)(iVar2 + 3) & 1) != 0) {
            s1st_sound_cmd(0x104);
            x003_text_style_reset();
            x003_msg_arg_set(param_1,1);
            x003_msg_window(0x8bd,0xa0,0x70,1);
          }
          x003_window_remove_rect
                    ((*(volatile u32 *)0x06065B08),0,0,(int)*(short *)((*(volatile u32 *)0x06065B08) + 8),
                     (int)*(short *)((*(volatile u32 *)0x06065B08) + 10));
          f_060629D4((*(volatile u32 *)0x06065B08),param_2,param_3,0,0);
        }
      }
    }
  }
  return;
}

ORIG(0x060612F0) void f_060612F0(void)
{
  bool bVar1;
  int iVar2;
  int iVar3;
  dword dVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  bVar1 = false;
  iVar5 = 0;
  if (0 < (*(volatile s16 *)0x0606783C)) {
    do {
      iVar2 = x002_get_unit_record((int)*(short *)(iVar5 * 2 + 0x6067790));
      if (*(short *)(iVar2 + 0x36) == 0) {
        bVar1 = true;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < (*(volatile s16 *)0x0606783C));
  }
  if (bVar1) {
    iVar5 = x002_flag_test(0x310);
    if (iVar5 == 0) {
      x003_msg_arg_set((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)),2);
      dVar4 = 0x97a;
    }
    else {
      x003_msg_arg_set((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)),2);
      dVar4 = 0x979;
    }
    x003_msg_window(dVar4,0x57,0x14,0x81);
    while (iVar6 = f_06062358(0,iVar6,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c))), iVar6 != -1) {
      iVar2 = (int)*(short *)(iVar6 * 2 + 0x6067790);
      x003_windows_close_all();
      iVar5 = x002_get_unit_record(iVar2);
      if (*(short *)(iVar5 + 0x36) == 0) {
        iVar5 = x002_can_equip(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
        if (iVar5 == 0) {
LAB_060614b8:
          f_06062F08();
          iVar5 = x002_give_item(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
          x003_window_remove_rect
                    ((*(volatile u32 *)0x06065B08),0,0,(int)*(short *)((*(volatile u32 *)0x06065B08) + 8),
                     (int)*(short *)((*(volatile u32 *)0x06065B08) + 10));
          f_060629D4((*(volatile u32 *)0x06065B08),iVar6,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c)),0,0);
          x003_msg_window(0x980,0x57,0x14,0x81);
          f_060611B4(iVar2,iVar6,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c)),iVar5);
          f_06062DE4(1);
          *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c) = 0;
          x003_msg_window(0x982,0x57,0x14,0x81);
          return;
        }
        iVar5 = x002_get_unit_record(iVar2);
        CLS_TRY((u8 *)iVar5);
        iVar5 = x002_can_equip(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
        iVar3 = x002_get_unit_record(iVar2);
        CLS_UNDO((u8 *)iVar3);
        if (iVar5 == 0) goto LAB_060614b8;
        x003_msg_arg_set(iVar2,1);
        iVar5 = f_06063978(0x97d,0x5c);
        if (iVar5 == 0) goto LAB_060614b8;
        dVar4 = 0x97f;
      }
      else {
        x003_msg_arg_set(iVar2,1);
        dVar4 = 0x97c;
      }
      x003_msg_window(dVar4,0x57,0x14,0x81);
      x008_texts_free();
    }
    f_06062F08();
    f_06062DE4(1);
    x003_windows_close_all();
    dVar4 = 0x97e;
  }
  else {
    dVar4 = 0x97b;
  }
  x003_msg_window(dVar4,0x57,0x14,0x81);
  return;
}

ORIG(0x06061584) void f_06061584(void)
{
  x003_msg_window(0x978,0x57,0x14,0x81);
  return;
}

ORIG(0x06061630) undefined4 f_06061630(void)
{
  int iVar1;
  int a0;
  code *pcVar2;
  dword a0_00;
  int a0_01;
  int a0_02;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = 0;
  uVar4 = 0;
  a0_00 = 0x96a;
  while( true ) {
    x003_msg_window(a0_00,0x57,0x14,0x81);
    do {
      do {
        s1st_debug_mark();
        s1st_wait_frames(2);
        (*(volatile u32 *)0x06066090) = 0;
        s1st_wait_frames(1);
        f_060633FC(0);
        f_06062F08();
        iVar3 = f_06062358(4,iVar3,0);
        if (iVar3 == -1) {
          f_06062DE4(1);
          x003_windows_close_all();
          x003_msg_window(0x96b,0x57,0x14,0x81);
          x003_msg_window(0x96c,0x57,0x14,0x81);
          goto LAB_06061756;
        }
        a0_02 = (int)*(short *)(iVar3 * 2 + 0x6067790);
        iVar1 = f_06062290(a0_02);
      } while (iVar1 == 0);
      iVar1 = x002_get_unit_record(a0_02);
      s1st_debug_print_dec(a0_02,0x19,5);
      f_06062DE4(0);
      a0 = f_060634A4(iVar3,4);
    } while (a0 == -1);
    x003_windows_close_all();
    a0_01 = (int)(short)(*(ushort *)(a0 * 2 + iVar1 + 0x2c) & 0x1ff);
    s1st_debug_print_dec(a0,0x19,6);
    s1st_debug_print_dec(a0_01,0x19,7);
    iVar1 = f_06062238(a0_01);
    s1st_debug_print_dec((*(volatile u32 *)0x06065B30),0x19,9);
    if (iVar1 == 2) break;
    if (iVar1 == 3) {
      pcVar2 = (code *)FN(0x06061F64);
LAB_0606174e:
      uVar4 = (*pcVar2)(a0_02,a0,a0_01);
LAB_06061756:
      f_06062F08();
      f_060633FC(1);
      x003_windows_close_all();
      return uVar4;
    }
    f_06062F08();
    f_060633FC(1);
    a0_00 = 0x96d;
  }
  pcVar2 = (code *)FN(0x06061D80);
  goto LAB_0606174e;
}

ORIG(0x06061D80) undefined4 f_06061D80(int param_1,int param_2,int param_3)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  dword a0;
  int a0_00;
  int iVar2;
  
  iVar2 = 0;
  (*(int *)((u8 *)pipe_frame + 0x4)) = x002_get_unit_record(param_1);
  x003_windows_close_all();
  f_060633FC(1);
  f_06062F08();
  x003_msg_window(0x96f,0x57,0x14,0x81);
  x003_msg_window(0x977,0x57,0x14,0x81);
  do {
    iVar2 = f_06062358(4,iVar2,0);
    if (iVar2 == -1) {
      f_06062DE4(1);
      x003_windows_close_all();
      a0 = 0x970;
LAB_06061f3e:
      x003_msg_window(a0,0x57,0x14,0x81);
      return 0xffffffff;
    }
    a0_00 = (int)*(short *)(iVar2 * 2 + 0x6067790);
    iVar1 = f_06061828(param_3,a0_00,&(*(int *)((u8 *)pipe_frame + 0x0)));
    if (iVar1 != 0) {
      f_06062F08();
      f_06062DE4(1);
      f_060632DC(0,1);
      x003_windows_close_all();
      x003_msg_arg_set(a0_00,1);
      x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0x0)),5);
      iVar2 = f_06063978(0x971,0x50);
      if (iVar2 == 0) {
        if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < (*(int *)((u8 *)pipe_frame + 0x0))) {
          x003_msg_window(0x973,0x57,0x14,0x81);
          f_06062F08();
          return 0xffffffff;
        }
        x003_msg_window(0x974,0x57,0x14,0x81);
        if (param_2 < 2) {
          *(undefined2 *)(param_2 * 2 + (*(int *)((u8 *)pipe_frame + 0x4)) + 0x2c) = 0;
          x002_unit_recalc(param_1);
        }
        else {
          x002_remove_item(param_1,param_2 + -2);
        }
        f_060610D0(-(*(int *)((u8 *)pipe_frame + 0x0)));
        f_060632DC(0,1);
        x003_msg_window(0x975,0x57,0x14,0x81);
        *(char *)((*(volatile u32 *)0x0602A054) + 0x11c) = (char)iVar1;
        return 1;
      }
      a0 = 0x972;
      goto LAB_06061f3e;
    }
    x003_windows_close_all();
    x003_msg_arg_set(a0_00,1);
    x003_msg_arg_set(param_3,2);
    x003_msg_window(0x976,0x57,0x14,0x81);
  } while( true );
}

ORIG(0x06061F64) undefined4 f_06061F64(int param_1,int param_2,undefined4 param_3)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  dword a0;
  int a0_00;
  int a0_01;
  int iVar3;
  
  iVar3 = 0;
  (*(int *)((u8 *)pipe_frame + 0x4)) = param_1;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = param_3;
  (*(volatile u32 *)0x06066090) = param_3;
  f_060633FC(1);
  f_06062F08();
  x003_windows_close_all();
  x003_msg_window(0x983,0x57,0x14,0x81);
  x003_msg_window(0x984,0x57,0x14,0x81);
LAB_06061fb2:
  do {
    do {
      iVar3 = f_06062358(5,iVar3,0);
      if (iVar3 == -1) {
        f_06062DE4(1);
        x003_windows_close_all();
        a0 = 0x986;
LAB_060621e8:
        x003_msg_window(a0,0x57,0x14,0x81);
        return 0xffffffff;
      }
      a0_00 = (int)*(short *)(iVar3 * 2 + 0x6067790);
      iVar1 = f_06062290(a0_00);
    } while (iVar1 == 0);
    iVar1 = x002_get_unit_record(a0_00);
    f_06062DE4(0);
    iVar2 = f_060634A4(iVar3,5);
    if (iVar2 == -1) {
      f_060633FC(1);
      f_06062F08();
      goto LAB_06061fb2;
    }
    x003_windows_close_all();
    f_060633FC(1);
    f_06062F08();
    a0_01 = (int)(short)(*(ushort *)(iVar2 * 2 + iVar1 + 0x2c) & 0x1ff);
    (*(int *)((u8 *)pipe_frame + 0xC)) = f_06061D2C((*(undefined4 *)((u8 *)pipe_frame + 0x8)),a0_01,a0_00,&(*(int *)((u8 *)pipe_frame + 0x0)));
    if ((*(int *)((u8 *)pipe_frame + 0xC)) != 0) {
      f_060633FC(1);
      f_06062F08();
      f_060632DC(0,1);
      x003_windows_close_all();
      x003_msg_arg_set(a0_01,2);
      x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0x0)),5);
      iVar3 = f_06063978(0x987,0x50);
      if (iVar3 == 0) {
        if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < (*(int *)((u8 *)pipe_frame + 0x0))) {
          x003_msg_window(0x973,0x57,0x14,0x81);
          f_06062F08();
          return 0xffffffff;
        }
        f_060633FC(1);
        f_06062F08();
        x003_msg_window(0x988,0x57,0x14,0x81);
        if (iVar2 < 2) {
          *(undefined2 *)(iVar2 * 2 + iVar1 + 0x2c) = 0;
          x002_unit_recalc(a0_00);
        }
        else {
          x002_remove_item(a0_00,iVar2 + -2);
        }
        if ((((a0_00 == (*(int *)((u8 *)pipe_frame + 0x4))) && (1 < iVar2)) && (1 < param_2)) && (iVar2 < param_2)) {
          param_2 = param_2 + -1;
        }
        iVar3 = x002_get_unit_record((*(int *)((u8 *)pipe_frame + 0x4)));
        if (param_2 < 2) {
          *(undefined2 *)(param_2 * 2 + iVar3 + 0x2c) = 0;
          x002_unit_recalc((*(int *)((u8 *)pipe_frame + 0x4)));
        }
        else {
          x002_remove_item((*(int *)((u8 *)pipe_frame + 0x4)),param_2 + -2);
        }
        f_060615A4();
        x002_give_item(a0_00,(*(int *)((u8 *)pipe_frame + 0xC)));
        x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0xC)),2);
        x003_msg_window(0x989,0x57,0x14,0x81);
        f_060610D0(-(*(int *)((u8 *)pipe_frame + 0x0)));
        x003_msg_window(0x982,0x57,0x14,0x81);
        return 0;
      }
      f_06062F08();
      f_060633FC(1);
      a0 = 0x972;
      goto LAB_060621e8;
    }
    x003_msg_window(0x985,0x57,0x14,0x81);
    x008_texts_free();
  } while( true );
}

