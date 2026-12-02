/* X1STIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define s1st_debug_mark ((s32 (*)())FN1ST(0x060146C4))
#define x008_texts_free ((s32 (*)())0x06054590)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_0605E1FC ((s32 (*)())FN(0x0605E1FC))
#define f_0605FB00 ((s32 (*)())FN(0x0605FB00))
#define f_0605FB98 ((s32 (*)())FN(0x0605FB98))
#define f_0605FC10 ((s32 (*)())FN(0x0605FC10))
#define f_0605FF24 ((s32 (*)())FN(0x0605FF24))
#define f_06060D88 ((s32 (*)())FN(0x06060D88))
#define f_06060DB4 ((s32 (*)())FN(0x06060DB4))
#define f_0606125C ((s32 (*)())FN(0x0606125C))
#define f_060614E0 ((s32 (*)())FN(0x060614E0))
#define f_060619E4 ((s32 (*)())FN(0x060619E4))
#define f_06061EF0 ((s32 (*)())FN(0x06061EF0))
#define f_06061F48 ((s32 (*)())FN(0x06061F48))
#define f_06062010 ((s32 (*)())FN(0x06062010))
#define f_0606268C ((s32 (*)())FN(0x0606268C))
#define f_06062A9C ((s32 (*)())FN(0x06062A9C))
#define f_06062BC0 ((s32 (*)())FN(0x06062BC0))
#define f_06062F94 ((s32 (*)())FN(0x06062F94))
#define f_060630B4 ((s32 (*)())FN(0x060630B4))
#define f_0606315C ((s32 (*)())FN(0x0606315C))
#define f_06063630 ((s32 (*)())FN(0x06063630))
void f_0605E06C(void);
int f_0605E308(void);
int f_0605E378(void);
void f_0605E3E8(void);
int f_0605E470(void);
int f_0605E4E0(void);
void f_0605E550(void);
void f_0605E5C0(void);
void f_0605E644(void);
void f_0605E6C8(void);
void f_0605E74C(void);
undefined4 f_0605E7D0(void);
undefined4 f_0605E7E8(void);
undefined4 f_0605E800(void);
undefined4 f_0605E95C(void);
void f_0605E9A4(void);
void f_0605EBF8(void);
void f_06060E6C(int param_1,undefined4 param_2,int param_3,int param_4);
void f_06060FA8(void);
void f_0606123C(void);
undefined4 f_060612E8(void);
undefined4 f_06061A38(int param_1,int param_2,int param_3);
undefined4 f_06061C1C(int param_1,int param_2,undefined4 param_3);
void f_06063FCC(int param_1,dword param_2);
void f_06064084(uint param_1,short param_2,short param_3);
void f_06064270(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_06064370(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x2d0000,0x3c);
  x022_wait(0x46);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2900000,0x2b00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x14,0x27);
  x022_wait(10);
  x022_actor_turn_toward(0x27,0x14);
  (*(volatile u32 *)0x06023B04) = 0x975;
  x022_say(0x27,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x27,2);
  x022_wait(0x14);
  x022_say(0x27,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_join_force(0x27,1);
  x022_wait(10);
  iVar1 = f_0605E1FC();
  x003_msg_arg_set(iVar1,5);
  x022_say(0x27,0x80);
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x14);
  iVar2 = x022_actor_get(0x27);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x27,2);
  x022_actor_walk_to(0x27,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x27);
  x022_actor_set_anim(0x27,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x27);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x27,0x10000000,0x10000000);
  x002_flag_set(0x942);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E308) int f_0605E308(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4c,0x14);
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x978;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  x022_say(0x4c,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E378) int f_0605E378(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4d,0x14);
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x979;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x991;
  }
  x022_say(0x4d,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3E8) void f_0605E3E8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x49,0x14);
  (*(volatile u32 *)0x06023B04) = 0x98a;
  x022_say(0x49,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  x022_say(0x49,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E470) int f_0605E470(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4e,0x14);
  bank_s2_file_load(0x174,0x6078000);
  s1st_load_wait();
  x033_set_class(0x4e,0xd, 0x9d0, 0x9c7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E4E0) int f_0605E4E0(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4f,0x14);
  bank_s2_file_load(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x4f,0x71, 0x9fd, 0x9c7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E550) void f_0605E550(void)
{
  x002_cutscene_begin();
  x022_actor_turn_toward(0x54,0x14);
  x022_face_load(0xdc);
  x022_portrait_open_face(0xdc,0x2a,0x34,1,0x80);
  f_06060DB4(0x9b3);
  x022_actor_turn_to(0x54,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5C0) void f_0605E5C0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FB98(0xe2,0x6064464);
    f_0605FC10(0xe2);
    iVar1 = f_0605FB00(0xe2);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x201);
  }
  return;
}

ORIG(0x0605E644) void f_0605E644(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FB98(0xe3,0x6064464);
    f_0605FC10(0xe3);
    iVar1 = f_0605FB00(0xe3);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605E6C8) void f_0605E6C8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FB98(0xe4,0x6064464);
    f_0605FC10(0xe4);
    iVar1 = f_0605FB00(0xe4);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605E74C) void f_0605E74C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FB98(0x213,0x6064464);
    f_0605FC10(0x213);
    iVar1 = f_0605FB00(0x213);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605E7D0) undefined4 f_0605E7D0(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06064370(0x9c4);
  return uVar1;
}

ORIG(0x0605E7E8) undefined4 f_0605E7E8(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06064370(0x9c5);
  return uVar1;
}

ORIG(0x0605E800) undefined4 f_0605E800(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06064370(0x9c6);
  return uVar1;
}

ORIG(0x0605E95C) undefined4 f_0605E95C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 1) {
    x022_cutscene_start(0x606484c);
  }
  f_0605E9A4();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E9A4) void f_0605E9A4(void)
{
  int iVar1;
  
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
  if ((ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 4U) < 2) {
    iVar1 = x002_flag_test(0x942);
    if (iVar1 == 1) {
      x022_actor_set_pos(0x27,0x10000000,0x10000000);
    }
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 1) {
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    }
    iVar1 = x022_actor_get(0x49);
    *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  }
  else {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
    x022_actor_set_pos(0x49,0x10000000,0x10000000);
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    x022_actor_set_pos(0x27,0x10000000,0x10000000);
    x022_actor_set_pos(0x55,0x10000000,0x10000000);
    x022_actor_set_pos(0x56,0x10000000,0x10000000);
  }
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 6U)) {
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    x022_actor_set_pos(0x4d,0x10000000,0x10000000);
    x022_actor_set_pos(0x4e,0x10000000,0x10000000);
    x022_actor_set_pos(0x4f,0x10000000,0x10000000);
  }
  if (((*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 8) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 10)) ||
     (iVar1 = x002_flag_test(0x3c3), iVar1 == 1)) {
    x022_actor_set_pos(0x50,0x10000000,0x10000000);
    x022_actor_set_pos(0x51,0x10000000,0x10000000);
    x022_actor_set_pos(0x52,0x10000000,0x10000000);
    x022_actor_set_pos(0x53,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xb) {
    x022_actor_set_pos(0x54,0x10000000,0x10000000);
  }
  return;
}

ORIG(0x0605EBF8) void f_0605EBF8(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6065ca0;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    puVar2 = (undefined1 *)0x6065ca4;
    break;
  case 2:
    puVar2 = (undefined1 *)0x6065ca8;
    break;
  case 3:
    puVar2 = (undefined1 *)0x6065cac;
    break;
  case 4:
  case 5:
    (*(volatile u8 *)0x06065CA9) = 1;
    (*(volatile u8 *)0x06065CAA) = 1;
    goto LAB_0605ecb6;
  case 6:
  case 7:
    (*(volatile u8 *)0x06065CAD) = 1;
    (*(volatile u8 *)0x06065CAE) = 1;
    goto LAB_0605ecb6;
  case 8:
  case 9:
  case 10:
    (*(volatile u8 *)0x06065CA1) = 1;
    (*(volatile u8 *)0x06065CA2) = 1;
    (*(volatile u8 *)0x06065CA3) = 1;
    (*(volatile u8 *)0x06065CA5) = 1;
    (*(volatile u8 *)0x06065CA6) = 1;
    (*(volatile u8 *)0x06065CA7) = 1;
    goto LAB_0605ecb6;
  case 0xb:
    puVar2 = (undefined1 *)0x6065caf;
    break;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6065ca0;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605ecb6;
  }
  *puVar2 = 1;
LAB_0605ecb6:
  (*(volatile s16 *)0x06065C9C) = 4;
  (*(volatile s16 *)0x06065C98) = 4;
  (*(volatile s16 *)0x06065C9E) = -1;
  (*(volatile s16 *)0x06065C9A) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6065ca0);
      if (*pcVar4 == '\0') {
        cVar3 = -0x14;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06065C98)) {
          (*(volatile s16 *)0x06065C98) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06065C9A) < iVar7) {
          (*(volatile s16 *)0x06065C9A) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x06065C9C)) {
          (*(volatile s16 *)0x06065C9C) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x06065C9E) < iVar5) {
          (*(volatile s16 *)0x06065C9E) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x06065C98) == 4) {
    (*(volatile s16 *)0x06065C9C) = 0;
    (*(volatile s16 *)0x06065C98) = 0;
    (*(volatile s16 *)0x06065C9E) = 0x800;
    (*(volatile s16 *)0x06065C9A) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06065C98) = (*(volatile s16 *)0x06065C98) * 0x200;
    (*(volatile s16 *)0x06065C9A) = ((*(volatile s16 *)0x06065C9A) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06065C9E);
    (*(volatile s16 *)0x06065C9E) = (4 - (*(volatile s16 *)0x06065C9C)) * 0x200;
    (*(volatile s16 *)0x06065C9C) = sVar1 * 0x200;
    s1st_0CE84(0x6065ca0);
  }
  return;
}

ORIG(0x06060E6C) void f_06060E6C(int param_1,undefined4 param_2,int param_3,int param_4)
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
        iVar2 = f_06063630(0x9a9,0x70);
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
                    ((*(volatile u32 *)0x060656D4),0,0,(int)*(short *)((*(volatile u32 *)0x060656D4) + 8),
                     (int)*(short *)((*(volatile u32 *)0x060656D4) + 10));
          f_0606268C((*(volatile u32 *)0x060656D4),param_2,param_3,0,0);
        }
      }
    }
  }
  return;
}

ORIG(0x06060FA8) void f_06060FA8(void)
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
  if (0 < (*(volatile s16 *)0x060673EC)) {
    do {
      iVar2 = x002_get_unit_record((int)*(short *)(iVar5 * 2 + 0x6067340));
      if (*(short *)(iVar2 + 0x36) == 0) {
        bVar1 = true;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < (*(volatile s16 *)0x060673EC));
  }
  if (bVar1) {
    iVar5 = x002_flag_test(0x310);
    if (iVar5 == 0) {
      x003_msg_arg_set((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)),2);
      dVar4 = 0x9a2;
    }
    else {
      x003_msg_arg_set((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)),2);
      dVar4 = 0x9a1;
    }
    x003_msg_window(dVar4,0x57,0x14,0x81);
    while (iVar6 = f_06062010(0,iVar6,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c))), iVar6 != -1) {
      iVar2 = (int)*(short *)(iVar6 * 2 + 0x6067340);
      x003_windows_close_all();
      iVar5 = x002_get_unit_record(iVar2);
      if (*(short *)(iVar5 + 0x36) == 0) {
        iVar5 = x002_can_equip(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
        if (iVar5 == 0) {
LAB_06061170:
          f_06062BC0();
          iVar5 = x002_give_item(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
          x003_window_remove_rect
                    ((*(volatile u32 *)0x060656D4),0,0,(int)*(short *)((*(volatile u32 *)0x060656D4) + 8),
                     (int)*(short *)((*(volatile u32 *)0x060656D4) + 10));
          f_0606268C((*(volatile u32 *)0x060656D4),iVar6,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c)),0,0);
          x003_msg_window(0x9a8,0x57,0x14,0x81);
          f_06060E6C(iVar2,iVar6,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c)),iVar5);
          f_06062A9C(1);
          *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c) = 0;
          x003_msg_window(0x9aa,0x57,0x14,0x81);
          return;
        }
        iVar5 = x002_get_unit_record(iVar2);
        CLS_TRY((u8 *)iVar5);
        iVar5 = x002_can_equip(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
        iVar3 = x002_get_unit_record(iVar2);
        CLS_UNDO((u8 *)iVar3);
        if (iVar5 == 0) goto LAB_06061170;
        x003_msg_arg_set(iVar2,1);
        iVar5 = f_06063630(0x9a5,0x5c);
        if (iVar5 == 0) goto LAB_06061170;
        dVar4 = 0x9a7;
      }
      else {
        x003_msg_arg_set(iVar2,1);
        dVar4 = 0x9a4;
      }
      x003_msg_window(dVar4,0x57,0x14,0x81);
      x008_texts_free();
    }
    f_06062BC0();
    f_06062A9C(1);
    x003_windows_close_all();
    dVar4 = 0x9a6;
  }
  else {
    dVar4 = 0x9a3;
  }
  x003_msg_window(dVar4,0x57,0x14,0x81);
  return;
}

ORIG(0x0606123C) void f_0606123C(void)
{
  x003_msg_window(0x9a0,0x57,0x14,0x81);
  return;
}

ORIG(0x060612E8) undefined4 f_060612E8(void)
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
  a0_00 = 0x992;
  while( true ) {
    x003_msg_window(a0_00,0x57,0x14,0x81);
    do {
      do {
        s1st_debug_mark();
        s1st_wait_frames(2);
        (*(volatile u32 *)0x06065C5C) = 0;
        s1st_wait_frames(1);
        f_060630B4(0);
        f_06062BC0();
        iVar3 = f_06062010(4,iVar3,0);
        if (iVar3 == -1) {
          f_06062A9C(1);
          x003_windows_close_all();
          x003_msg_window(0x993,0x57,0x14,0x81);
          x003_msg_window(0x994,0x57,0x14,0x81);
          goto LAB_0606140e;
        }
        a0_02 = (int)*(short *)(iVar3 * 2 + 0x6067340);
        iVar1 = f_06061F48(a0_02);
      } while (iVar1 == 0);
      iVar1 = x002_get_unit_record(a0_02);
      s1st_debug_print_dec(a0_02,0x19,5);
      f_06062A9C(0);
      a0 = f_0606315C(iVar3,4);
    } while (a0 == -1);
    x003_windows_close_all();
    a0_01 = (int)(short)(*(ushort *)(a0 * 2 + iVar1 + 0x2c) & 0x1ff);
    s1st_debug_print_dec(a0,0x19,6);
    s1st_debug_print_dec(a0_01,0x19,7);
    iVar1 = f_06061EF0(a0_01);
    s1st_debug_print_dec((*(volatile u32 *)0x060656FC),0x19,9);
    if (iVar1 == 2) break;
    if (iVar1 == 3) {
      pcVar2 = (code *)FN(0x06061C1C);
LAB_06061406:
      uVar4 = (*pcVar2)(a0_02,a0,a0_01);
LAB_0606140e:
      f_06062BC0();
      f_060630B4(1);
      x003_windows_close_all();
      return uVar4;
    }
    f_06062BC0();
    f_060630B4(1);
    a0_00 = 0x995;
  }
  pcVar2 = (code *)FN(0x06061A38);
  goto LAB_06061406;
}

ORIG(0x06061A38) undefined4 f_06061A38(int param_1,int param_2,int param_3)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  dword a0;
  int a0_00;
  int iVar2;
  
  iVar2 = 0;
  (*(int *)((u8 *)pipe_frame + 0x4)) = x002_get_unit_record(param_1);
  x003_windows_close_all();
  f_060630B4(1);
  f_06062BC0();
  x003_msg_window(0x997,0x57,0x14,0x81);
  x003_msg_window(0x99f,0x57,0x14,0x81);
  do {
    iVar2 = f_06062010(4,iVar2,0);
    if (iVar2 == -1) {
      f_06062A9C(1);
      x003_windows_close_all();
      a0 = 0x998;
LAB_06061bf6:
      x003_msg_window(a0,0x57,0x14,0x81);
      return 0xffffffff;
    }
    a0_00 = (int)*(short *)(iVar2 * 2 + 0x6067340);
    iVar1 = f_060614E0(param_3,a0_00,&(*(int *)((u8 *)pipe_frame + 0x0)));
    if (iVar1 != 0) {
      f_06062BC0();
      f_06062A9C(1);
      f_06062F94(0,1);
      x003_windows_close_all();
      x003_msg_arg_set(a0_00,1);
      x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0x0)),5);
      iVar2 = f_06063630(0x999,0x50);
      if (iVar2 == 0) {
        if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < (*(int *)((u8 *)pipe_frame + 0x0))) {
          x003_msg_window(0x99b,0x57,0x14,0x81);
          f_06062BC0();
          return 0xffffffff;
        }
        x003_msg_window(0x99c,0x57,0x14,0x81);
        if (param_2 < 2) {
          *(undefined2 *)(param_2 * 2 + (*(int *)((u8 *)pipe_frame + 0x4)) + 0x2c) = 0;
          x002_unit_recalc(param_1);
        }
        else {
          x002_remove_item(param_1,param_2 + -2);
        }
        f_06060D88(-(*(int *)((u8 *)pipe_frame + 0x0)));
        f_06062F94(0,1);
        x003_msg_window(0x99d,0x57,0x14,0x81);
        *(char *)((*(volatile u32 *)0x0602A054) + 0x11c) = (char)iVar1;
        return 1;
      }
      a0 = 0x99a;
      goto LAB_06061bf6;
    }
    x003_windows_close_all();
    x003_msg_arg_set(a0_00,1);
    x003_msg_arg_set(param_3,2);
    x003_msg_window(0x99e,0x57,0x14,0x81);
  } while( true );
}

ORIG(0x06061C1C) undefined4 f_06061C1C(int param_1,int param_2,undefined4 param_3)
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
  (*(volatile u32 *)0x06065C5C) = param_3;
  f_060630B4(1);
  f_06062BC0();
  x003_windows_close_all();
  x003_msg_window(0x9ab,0x57,0x14,0x81);
  x003_msg_window(0x9ac,0x57,0x14,0x81);
LAB_06061c6a:
  do {
    do {
      iVar3 = f_06062010(5,iVar3,0);
      if (iVar3 == -1) {
        f_06062A9C(1);
        x003_windows_close_all();
        a0 = 0x9ae;
LAB_06061ea0:
        x003_msg_window(a0,0x57,0x14,0x81);
        return 0xffffffff;
      }
      a0_00 = (int)*(short *)(iVar3 * 2 + 0x6067340);
      iVar1 = f_06061F48(a0_00);
    } while (iVar1 == 0);
    iVar1 = x002_get_unit_record(a0_00);
    f_06062A9C(0);
    iVar2 = f_0606315C(iVar3,5);
    if (iVar2 == -1) {
      f_060630B4(1);
      f_06062BC0();
      goto LAB_06061c6a;
    }
    x003_windows_close_all();
    f_060630B4(1);
    f_06062BC0();
    a0_01 = (int)(short)(*(ushort *)(iVar2 * 2 + iVar1 + 0x2c) & 0x1ff);
    (*(int *)((u8 *)pipe_frame + 0xC)) = f_060619E4((*(undefined4 *)((u8 *)pipe_frame + 0x8)),a0_01,a0_00,&(*(int *)((u8 *)pipe_frame + 0x0)));
    if ((*(int *)((u8 *)pipe_frame + 0xC)) != 0) {
      f_060630B4(1);
      f_06062BC0();
      f_06062F94(0,1);
      x003_windows_close_all();
      x003_msg_arg_set(a0_01,2);
      x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0x0)),5);
      iVar3 = f_06063630(0x9af,0x50);
      if (iVar3 == 0) {
        if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < (*(int *)((u8 *)pipe_frame + 0x0))) {
          x003_msg_window(0x99b,0x57,0x14,0x81);
          f_06062BC0();
          return 0xffffffff;
        }
        f_060630B4(1);
        f_06062BC0();
        x003_msg_window(0x9b0,0x57,0x14,0x81);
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
        f_0606125C();
        x002_give_item(a0_00,(*(int *)((u8 *)pipe_frame + 0xC)));
        x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0xC)),2);
        x003_msg_window(0x9b1,0x57,0x14,0x81);
        f_06060D88(-(*(int *)((u8 *)pipe_frame + 0x0)));
        x003_msg_window(0x9aa,0x57,0x14,0x81);
        return 0;
      }
      f_06062BC0();
      f_060630B4(1);
      a0 = 0x99a;
      goto LAB_06061ea0;
    }
    x003_msg_window(0x9ad,0x57,0x14,0x81);
    x008_texts_free();
  } while( true );
}

ORIG(0x06063FCC) void f_06063FCC(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa2d;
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

ORIG(0x06064084) void f_06064084(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa2c,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa2b,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06064270) void f_06064270(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa2d;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06064F30) = 0;
  s1st_task_add(FN(0x0605FFA0),0x100);
  (*(volatile u32 *)0x06065C78) = param_2;
  (*(volatile u32 *)0x06065C7C) = param_3;
  (*(volatile u32 *)0x06065C80) = param_4;
  f_0605FF24(0x6065c78);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06065C7C) = param_4;
  (*(volatile u32 *)0x06065C80) = param_3;
  f_0605FF24(0x6065c78);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x0605FFA0));
  return;
}

ORIG(0x06064370) int f_06064370(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6065c8c) + 0xa2b;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E254(void);

ORIG(0x0605E254) void f_0605E254(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x55,0x14);
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9bf;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9c0;
    x022_say_keep(0x55,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x9c1;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9c2;
    }
  }
  x022_say(0x55,0x80);
  x002_flag_set(0x944);
  x002_cutscene_end();
  return;
}

