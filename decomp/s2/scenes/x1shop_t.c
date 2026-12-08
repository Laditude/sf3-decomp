/* X1SHOP_T.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB_ADDR */
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_debug_mark ((s32 (*)())FN1ST(0x060146C4))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_06060010 ((s32 (*)())FN(0x06060010))
#define f_06060214 ((s32 (*)())FN(0x06060214))
#define f_060602DC ((s32 (*)())FN(0x060602DC))
#define f_06060958 ((s32 (*)())FN(0x06060958))
#define f_06060D68 ((s32 (*)())FN(0x06060D68))
#define f_06060E8C ((s32 (*)())FN(0x06060E8C))
#define f_06061260 ((s32 (*)())FN(0x06061260))
#define f_06061380 ((s32 (*)())FN(0x06061380))
#define f_06061428 ((s32 (*)())FN(0x06061428))
#define f_060618FC ((s32 (*)())FN(0x060618FC))
#define f_06062514 ((s32 (*)())FN(0x06062514))
#define f_060625FC ((s32 (*)())FN(0x060625FC))
#define f_060629DC ((s32 (*)())FN(0x060629DC))
#define f_06062F40 ((s32 (*)())FN(0x06062F40))
#define f_06063414 ((s32 (*)())FN(0x06063414))
#define f_06063698 ((s32 (*)())FN(0x06063698))
#define f_06063B9C ((s32 (*)())FN(0x06063B9C))
#define f_060640A8 ((s32 (*)())FN(0x060640A8))
#define f_06064124 ((s32 (*)())FN(0x06064124))
void f_0605E078(void);
int f_0605E0D4(void);
int f_0605E120(void);
void f_0605E210(void);
undefined4 f_0605E2C8(void);
int f_060623F4(int param_1,int param_2);
undefined4 f_0606265C(undefined4 param_1,uint *param_2,int param_3,int param_4,int param_5);
void f_06063024(int param_1,undefined4 param_2,int param_3,int param_4);
void f_06063160(void);
void f_060633F4(void);
undefined4 f_060634A0(void);
undefined4 f_06063BF0(int param_1,int param_2,int param_3);
undefined4 f_06063DD4(int param_1,int param_2,undefined4 param_3);

ORIG(0x0605E078) void f_0605E078(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(0xc);
  *(undefined2 *)(iVar1 + 0x82) = 0;
  iVar1 = x002_get_unit_record(0xd);
  *(undefined2 *)(iVar1 + 0x82) = 0;
  iVar1 = x002_get_unit_record(0xb);
  *(undefined2 *)(iVar1 + 0x82) = 0;
  x002_cutscene_begin();
  f_06060010(1,0xa28);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0D4) int f_0605E0D4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  bank_s2_file_load_wait(0x174,0x6078000);
  x033_set_class(8,0xc, 0x9a0, 0x997);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E120) int f_0605E120(void)
{
  int iVar1;
  
  f_06064124(0xef);
  x002_cutscene_begin();
  bank_s2_file_load_wait(0x174,0x6078000);
  x033_level_to(2,0x65, 0x9cd, 0x997);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E210) void f_0605E210(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = f_060623F4(2,0xa55);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0xa59;
    x022_say(0,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2C8) undefined4 f_0605E2C8(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(0x14);
  *(ushort *)(iVar1 + 0x2c) = *(ushort *)(iVar1 + 0x2c) | 0x4000;
  return 0;
}

ORIG(0x060623F4) int f_060623F4(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s2_file_load_wait(0x177,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0xa4c);
      break;
    case 2:
      x033_level_to(param_2 + 6,0xa4c);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s2_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}

ORIG(0x0606265C) undefined4 f_0606265C(undefined4 param_1,uint *param_2,int param_3,int param_4,int param_5)
{
  dword dVar1;
  uint *puVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  dVar1 = 0x6065ed0;
  (*(volatile u32 *)0x06065EE0) = param_4 + -0xc;
  (*(volatile u32 *)0x06065EF8) = param_3 + -0x18;
  (*(volatile u32 *)0x06065F14) = param_3 + 0x18;
  (*(volatile u32 *)0x06065F34) = param_4 + 0xc;
  iVar5 = 0;
  (*(volatile u32 *)0x06065EDC) = param_3;
  (*(volatile u32 *)0x06065EFC) = param_4;
  (*(volatile u32 *)0x06065F18) = param_4;
  (*(volatile u32 *)0x06065F30) = param_3;
  s1st_decompress((*(volatile u32 *)0x06068000),0x60be180);
  puVar2 = (uint *)0x6065f40;
  iVar4 = 0;
  puVar3 = param_2;
  do {
    *puVar2 = *puVar3 & 0x1ff;
    *(undefined4 *)(dVar1 + 0x14) = 0x18;
    *(undefined4 *)(dVar1 + 0x18) = 0x18;
    if ((param_5 == 1) || (param_5 == 3)) {
      iVar5 = *(int *)((*(volatile u32 *)0x0606803C) + *puVar2 * 4);
    }
    if ((param_5 == 2) || (param_5 == 4)) {
      iVar5 = *(int *)(SPELL_ICON_TAB_ADDR(*(volatile u32 *)0x06068030) + *puVar2 * 4) + 0xfc86;
    }
    s1st_decompress(iVar5 + 0x2d0000,0x60be480);
    (*(code *)0x60680b4)(0x60be180,0x60be480,*puVar2 == 0);
    if ((param_5 == 1) || (param_5 == 3)) {
      f_060629DC((*(volatile u32 *)0x06068054),(s16)((int)(short)*(undefined4 *)(iVar4 + (int)param_2)));
    }
    switch(param_5) {
    case 1:
    case 2:
      f_06062514(param_1,dVar1,(*(volatile u32 *)0x06068054),0,0x10000);
      break;
    case 3:
    case 4:
      f_060625FC(dVar1,(*(volatile u32 *)0x06068054),0x10000);
    }
    dVar1 = dVar1 + 0x1c;
    puVar2 = puVar2 + 1;
    iVar4 = iVar4 + 4;
    iVar6 = iVar6 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar6 < 4);
  return 0;
}

ORIG(0x06063024) void f_06063024(int param_1,undefined4 param_2,int param_3,int param_4)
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
        iVar2 = f_060618FC(0x97d,0x70);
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
                    ((*(volatile u32 *)0x060643F4),0,0,(int)*(short *)((*(volatile u32 *)0x060643F4) + 8),
                     (int)*(short *)((*(volatile u32 *)0x060643F4) + 10));
          f_06060958((*(volatile u32 *)0x060643F4),param_2,param_3,0,0);
        }
      }
    }
  }
  return;
}

ORIG(0x06063160) void f_06063160(void)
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
  if (0 < (*(volatile s16 *)0x06065D2C)) {
    do {
      iVar2 = x002_get_unit_record((int)*(short *)(iVar5 * 2 + 0x6065c80));
      if (*(short *)(iVar2 + 0x36) == 0) {
        bVar1 = true;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < (*(volatile s16 *)0x06065D2C));
  }
  if (bVar1) {
    iVar5 = x002_flag_test(0x310);
    if (iVar5 == 0) {
      x003_msg_arg_set((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)),2);
      dVar4 = 0x976;
    }
    else {
      x003_msg_arg_set((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)),2);
      dVar4 = 0x975;
    }
    x003_msg_window(dVar4,0x57,0x14,0x81);
    while (iVar6 = f_060602DC(0,iVar6,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c))), iVar6 != -1) {
      iVar2 = (int)*(short *)(iVar6 * 2 + 0x6065c80);
      x003_windows_close_all();
      iVar5 = x002_get_unit_record(iVar2);
      if (*(short *)(iVar5 + 0x36) == 0) {
        iVar5 = x002_can_equip(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
        if (iVar5 == 0) {
LAB_06063328:
          f_06060E8C();
          iVar5 = x002_give_item(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
          x003_window_remove_rect
                    ((*(volatile u32 *)0x060643F4),0,0,(int)*(short *)((*(volatile u32 *)0x060643F4) + 8),
                     (int)*(short *)((*(volatile u32 *)0x060643F4) + 10));
          f_06060958((*(volatile u32 *)0x060643F4),iVar6,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c)),0,0);
          x003_msg_window(0x97c,0x57,0x14,0x81);
          f_06063024(iVar2,iVar6,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c)),iVar5);
          f_06060D68(1);
          *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c) = 0;
          x003_msg_window(0x97e,0x57,0x14,0x81);
          return;
        }
        iVar5 = x002_get_unit_record(iVar2);
        CLS_TRY((u8 *)iVar5);
        iVar5 = x002_can_equip(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
        iVar3 = x002_get_unit_record(iVar2);
        CLS_UNDO((u8 *)iVar3);
        if (iVar5 == 0) goto LAB_06063328;
        x003_msg_arg_set(iVar2,1);
        iVar5 = f_060618FC(0x979,0x5c);
        if (iVar5 == 0) goto LAB_06063328;
        dVar4 = 0x97b;
      }
      else {
        x003_msg_arg_set(iVar2,1);
        dVar4 = 0x978;
      }
      x003_msg_window(dVar4,0x57,0x14,0x81);
      x008_texts_free();
    }
    f_06060E8C();
    f_06060D68(1);
    x003_windows_close_all();
    dVar4 = 0x97a;
  }
  else {
    dVar4 = 0x977;
  }
  x003_msg_window(dVar4,0x57,0x14,0x81);
  return;
}

ORIG(0x060633F4) void f_060633F4(void)
{
  x003_msg_window(0x974,0x57,0x14,0x81);
  return;
}

ORIG(0x060634A0) undefined4 f_060634A0(void)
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
  a0_00 = 0x966;
  while( true ) {
    x003_msg_window(a0_00,0x57,0x14,0x81);
    do {
      do {
        s1st_debug_mark();
        s1st_wait_frames(2);
        (*(volatile u32 *)0x0606497C) = 0;
        s1st_wait_frames(1);
        f_06061380(0);
        f_06060E8C();
        iVar3 = f_060602DC(4,iVar3,0);
        if (iVar3 == -1) {
          f_06060D68(1);
          x003_windows_close_all();
          x003_msg_window(0x967,0x57,0x14,0x81);
          x003_msg_window(0x968,0x57,0x14,0x81);
          goto LAB_060635c6;
        }
        a0_02 = (int)*(short *)(iVar3 * 2 + 0x6065c80);
        iVar1 = f_06060214(a0_02);
      } while (iVar1 == 0);
      iVar1 = x002_get_unit_record(a0_02);
      s1st_debug_print_dec(a0_02,0x19,5);
      f_06060D68(0);
      a0 = f_06061428(iVar3,4);
    } while (a0 == -1);
    x003_windows_close_all();
    a0_01 = (int)(short)(*(ushort *)(a0 * 2 + iVar1 + 0x2c) & 0x1ff);
    s1st_debug_print_dec(a0,0x19,6);
    s1st_debug_print_dec(a0_01,0x19,7);
    iVar1 = f_060640A8(a0_01);
    s1st_debug_print_dec((*(volatile u32 *)0x0606441C),0x19,9);
    if (iVar1 == 2) break;
    if (iVar1 == 3) {
      pcVar2 = (code *)FN(0x06063DD4);
LAB_060635be:
      uVar4 = (*pcVar2)(a0_02,a0,a0_01);
LAB_060635c6:
      f_06060E8C();
      f_06061380(1);
      x003_windows_close_all();
      return uVar4;
    }
    f_06060E8C();
    f_06061380(1);
    a0_00 = 0x969;
  }
  pcVar2 = (code *)FN(0x06063BF0);
  goto LAB_060635be;
}

ORIG(0x06063BF0) undefined4 f_06063BF0(int param_1,int param_2,int param_3)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  dword a0;
  int a0_00;
  int iVar2;
  
  iVar2 = 0;
  (*(int *)((u8 *)pipe_frame + 0x4)) = x002_get_unit_record(param_1);
  x003_windows_close_all();
  f_06061380(1);
  f_06060E8C();
  x003_msg_window(0x96b,0x57,0x14,0x81);
  x003_msg_window(0x973,0x57,0x14,0x81);
  do {
    iVar2 = f_060602DC(4,iVar2,0);
    if (iVar2 == -1) {
      f_06060D68(1);
      x003_windows_close_all();
      a0 = 0x96c;
LAB_06063dae:
      x003_msg_window(a0,0x57,0x14,0x81);
      return 0xffffffff;
    }
    a0_00 = (int)*(short *)(iVar2 * 2 + 0x6065c80);
    iVar1 = f_06063698(param_3,a0_00,&(*(int *)((u8 *)pipe_frame + 0x0)));
    if (iVar1 != 0) {
      f_06060E8C();
      f_06060D68(1);
      f_06061260(0,1);
      x003_windows_close_all();
      x003_msg_arg_set(a0_00,1);
      x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0x0)),5);
      iVar2 = f_060618FC(0x96d,0x50);
      if (iVar2 == 0) {
        if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < (*(int *)((u8 *)pipe_frame + 0x0))) {
          x003_msg_window(0x96f,0x57,0x14,0x81);
          f_06060E8C();
          return 0xffffffff;
        }
        x003_msg_window(0x970,0x57,0x14,0x81);
        if (param_2 < 2) {
          *(undefined2 *)(param_2 * 2 + (*(int *)((u8 *)pipe_frame + 0x4)) + 0x2c) = 0;
          x002_unit_recalc(param_1);
        }
        else {
          x002_remove_item(param_1,param_2 + -2);
        }
        f_06062F40(-(*(int *)((u8 *)pipe_frame + 0x0)));
        f_06061260(0,1);
        x003_msg_window(0x971,0x57,0x14,0x81);
        *(char *)((*(volatile u32 *)0x0602A054) + 0x11c) = (char)iVar1;
        return 1;
      }
      a0 = 0x96e;
      goto LAB_06063dae;
    }
    x003_windows_close_all();
    x003_msg_arg_set(a0_00,1);
    x003_msg_arg_set(param_3,2);
    x003_msg_window(0x972,0x57,0x14,0x81);
  } while( true );
}

ORIG(0x06063DD4) undefined4 f_06063DD4(int param_1,int param_2,undefined4 param_3)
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
  (*(volatile u32 *)0x0606497C) = param_3;
  f_06061380(1);
  f_06060E8C();
  x003_windows_close_all();
  x003_msg_window(0x97f,0x57,0x14,0x81);
  x003_msg_window(0x980,0x57,0x14,0x81);
LAB_06063e22:
  do {
    do {
      iVar3 = f_060602DC(5,iVar3,0);
      if (iVar3 == -1) {
        f_06060D68(1);
        x003_windows_close_all();
        a0 = 0x982;
LAB_06064058:
        x003_msg_window(a0,0x57,0x14,0x81);
        return 0xffffffff;
      }
      a0_00 = (int)*(short *)(iVar3 * 2 + 0x6065c80);
      iVar1 = f_06060214(a0_00);
    } while (iVar1 == 0);
    iVar1 = x002_get_unit_record(a0_00);
    f_06060D68(0);
    iVar2 = f_06061428(iVar3,5);
    if (iVar2 == -1) {
      f_06061380(1);
      f_06060E8C();
      goto LAB_06063e22;
    }
    x003_windows_close_all();
    f_06061380(1);
    f_06060E8C();
    a0_01 = (int)(short)(*(ushort *)(iVar2 * 2 + iVar1 + 0x2c) & 0x1ff);
    (*(int *)((u8 *)pipe_frame + 0xC)) = f_06063B9C((*(undefined4 *)((u8 *)pipe_frame + 0x8)),a0_01,a0_00,&(*(int *)((u8 *)pipe_frame + 0x0)));
    if ((*(int *)((u8 *)pipe_frame + 0xC)) != 0) {
      f_06061380(1);
      f_06060E8C();
      f_06061260(0,1);
      x003_windows_close_all();
      x003_msg_arg_set(a0_01,2);
      x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0x0)),5);
      iVar3 = f_060618FC(0x983,0x50);
      if (iVar3 == 0) {
        if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < (*(int *)((u8 *)pipe_frame + 0x0))) {
          x003_msg_window(0x96f,0x57,0x14,0x81);
          f_06060E8C();
          return 0xffffffff;
        }
        f_06061380(1);
        f_06060E8C();
        x003_msg_window(0x984,0x57,0x14,0x81);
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
        f_06063414();
        x002_give_item(a0_00,(*(int *)((u8 *)pipe_frame + 0xC)));
        x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0xC)),2);
        x003_msg_window(0x985,0x57,0x14,0x81);
        f_06062F40(-(*(int *)((u8 *)pipe_frame + 0x0)));
        x003_msg_window(0x97e,0x57,0x14,0x81);
        return 0;
      }
      f_06060E8C();
      f_06061380(1);
      a0 = 0x96e;
      goto LAB_06064058;
    }
    x003_msg_window(0x981,0x57,0x14,0x81);
    x008_texts_free();
  } while( true );
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_06062F6C ((s32 (*)())FN(0x06062F6C))
void f_0605E178(void);
void f_0605E260(void);

ORIG(0x0605E178) void f_0605E178(void)
{
  /* funcdiff: --steps 2000000 */
  /* the original never returns in the grid (engine waits, junk pointers): both stop at a step limit mid-loop, so a 500000 cut shows the C's different speed as RAM bytes (a text/counter byte); at 2,000,000 both agree and every call matches */
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_get_unit_record(0x14);
  if (*(short *)(iVar1 + 0x2e) != 0) {
    iVar1 = x002_get_unit_record(0x14);
    *(ushort *)(iVar1 + 0x2e) = *(ushort *)(iVar1 + 0x2e) | 0x4000;
  }
  iVar1 = x002_get_unit_record(0x16);
  if (*(short *)(iVar1 + 0x2e) != 0) {
    iVar1 = x002_get_unit_record(0x16);
    *(ushort *)(iVar1 + 0x2e) = *(ushort *)(iVar1 + 0x2e) | 0x4000;
  }
  x022_face_load(0xdc);
  x022_portrait_open_face(0xdc,0x2a,0x34,1,0x880);
  f_06062F6C(0x98a);
  x002_cutscene_end();
  asm volatile("");
  return;
}

ORIG(0x0605E260) void f_0605E260(void)
{
  /* funcdiff: --stub 06078000=0 */
  /* the scene loads X033 (file 0x176) to 0x06078000 and calls its export 0; the test does not load it, so both versions ran junk there and ended wherever their registers led; stubbed, the call and its arguments are compared */
  x002_cutscene_begin();
  bank_s2_file_load(0x2ea,0x200000);
  bank_s2_file_load(0x176,0x6078000);
  s1st_load_wait();
  ((void (*)())0x06078000)();
  x002_scene_load_files(0x5d);
  s1st_load_wait();
  x002_cutscene_end();
  asm volatile("");
  return;
}

