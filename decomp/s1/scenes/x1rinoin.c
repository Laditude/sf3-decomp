/* X1RINOIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "map_header.h"   /* MAPHDR_S12: the header offsets the original code names, on the converted maps (wtr1) */
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_0605F620 ((s32 (*)())FN(0x0605F620))
#define f_0605F64C ((s32 (*)())FN(0x0605F64C))
#define f_0605FF60 ((s32 (*)())FN(0x0605FF60))
#define f_0606029C ((s32 (*)())FN(0x0606029C))
#define f_060602E4 ((s32 (*)())FN(0x060602E4))
#define f_0606033C ((s32 (*)())FN(0x0606033C))
#define f_06060404 ((s32 (*)())FN(0x06060404))
#define f_06060A68 ((s32 (*)())FN(0x06060A68))
#define f_06060EAC ((s32 (*)())FN(0x06060EAC))
#define f_06060FD0 ((s32 (*)())FN(0x06060FD0))
#define f_06061020 ((s32 (*)())FN(0x06061020))
#define f_060612E8 ((s32 (*)())FN(0x060612E8))
#define f_0606144C ((s32 (*)())FN(0x0606144C))
#define f_0606153C ((s32 (*)())FN(0x0606153C))
#define f_06061A18 ((s32 (*)())FN(0x06061A18))
#define f_0606327C ((s32 (*)())FN(0x0606327C))
void f_0605E0B4(void);
int f_0605E118(void);
int f_0605E144(void);
int f_0605E170(void);
int f_0605E19C(void);
undefined4 f_0605E1C8(void);
int f_0605E224(void);
void f_0605E250(void);
int f_0605E284(void);
void f_0605E2D8(void);
int f_0605E32C(void);
void f_0605E380(void);
void f_0605E4C0(void);
void f_0605E794(short param_1);
void f_0605F6FC(int param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F840(void);
void f_0605FAEC(void);
undefined4 f_0605FB9C(void);
void f_06062F24(uint param_1,short param_2,short param_3);
int f_06063210(int param_1);

ORIG(0x0605E0B4) void f_0605E0B4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x510);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x966;
    x002_flag_set(0x510);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x967;
  }
  x022_say(-1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E118) int f_0605E118(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0606327C(0x99f);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E144) int f_0605E144(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0606327C(0x99f);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E170) int f_0605E170(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0606327C(0x86a);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E19C) int f_0605E19C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0606327C(0x99f);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1C8) undefined4 f_0605E1C8(void)
{
  int iVar1;
  code *pcVar2;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x394);
  if (iVar1 == 0) {
    pcVar2 = (code *)FN(0x0605E224);
  }
  else {
    pcVar2 = (code *)FN(0x0605E250);
  }
  (*pcVar2)();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    s1st_sound_cmd(0x1d);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E224) int f_0605E224(void)
{
  int iVar1;
  int pipe_r0;
  
  iVar1 = (int)*(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (iVar1 != 2) {
    pipe_r0 = ((s32 (*)())x022_actor_set_pos)(0x3d,0x10000000,0x10000000);
    iVar1 = pipe_r0;
  }
  return iVar1;
}

ORIG(0x0605E250) void f_0605E250(void)
{
  undefined4 uVar1;
  
  x022_cutscene_start(0x60633e8);
  x022_set_talk(0x6063634);
  uVar1 = ((s32 (*)())f_0605E380)();
  return;
}

ORIG(0x0605E284) int f_0605E284(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  bank_s1_file_load(0x15d,0x6078000);
  s1st_load_wait();
  x033_set_class(0x43,9, 0x9a9, 0x9a0);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2D8) void f_0605E2D8(void)
{
  x002_cutscene_begin();
  x022_face_load(0xdc);
  x022_portrait_open_face(0xdc,0x2a,0x34,1,0x80);
  f_0605F64C(0x993);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E32C) int f_0605E32C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  bank_s1_file_load(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x44,0x72, 0xa04, 0x9a0);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E380) void f_0605E380(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 8) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 10) {
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
    }
    if ((1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 0xbU)) &&
       (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xd)) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xf) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
  }
  return;
}

ORIG(0x0605E4C0) void f_0605E4C0(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6064980;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    (*(volatile u8 *)0x0606498C) = 1;
    (*(volatile u8 *)0x0606498D) = 1;
    goto LAB_0605e5a6;
  case 2:
    puVar2 = (undefined1 *)0x606498e;
    break;
  case 3:
    puVar2 = (undefined1 *)0x606498f;
    break;
  case 4:
    puVar2 = (undefined1 *)0x6064988;
    break;
  case 5:
    puVar2 = (undefined1 *)0x6064989;
    break;
  case 6:
    puVar2 = (undefined1 *)0x606498a;
    break;
  case 7:
    puVar2 = (undefined1 *)0x606498b;
    break;
  case 8:
    puVar2 = (undefined1 *)0x6064984;
    break;
  case 9:
    puVar2 = (undefined1 *)0x6064985;
    break;
  case 10:
    (*(volatile u8 *)0x06064986) = 1;
    (*(volatile u8 *)0x06064987) = 1;
    goto LAB_0605e5a6;
  case 0xb:
  case 0xc:
  case 0xd:
    x006_light_set_vector
              ((int)*(short *)((*(volatile u32 *)0x06064A98) + MAPHDR_S12(0x44)) << 0x10,0xffc00000,
               (int)*(short *)((*(volatile u32 *)0x06064A98) + MAPHDR_S12(0x48)) << 0x10);
    (*(volatile u8 *)0x06064980) = 1;
    (*(volatile u8 *)0x06064981) = 1;
    goto LAB_0605e5a6;
  case 0xe:
    puVar2 = (undefined1 *)0x6064982;
    break;
  case 0xf:
    puVar2 = (undefined1 *)0x6064983;
    break;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6064980;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e5a6;
  }
  *puVar2 = 1;
LAB_0605e5a6:
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    f_0605E794(8);
    (*(volatile u32 *)0x06064990) = 0xe0;
  }
  else {
    f_0605E794(6);
    (*(volatile u32 *)0x06064990) = 0xd8;
  }
  (*(volatile s16 *)0x0606497C) = 4;
  (*(volatile s16 *)0x06064978) = 4;
  (*(volatile s16 *)0x0606497E) = -1;
  (*(volatile s16 *)0x0606497A) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6064980);
      if (*pcVar4 == '\0') {
        cVar3 = (char)(*(volatile u32 *)0x06064990);
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06064978)) {
          (*(volatile s16 *)0x06064978) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x0606497A) < iVar7) {
          (*(volatile s16 *)0x0606497A) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x0606497C)) {
          (*(volatile s16 *)0x0606497C) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x0606497E) < iVar5) {
          (*(volatile s16 *)0x0606497E) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x06064978) == 4) {
    (*(volatile s16 *)0x0606497C) = 0;
    (*(volatile s16 *)0x06064978) = 0;
    (*(volatile s16 *)0x0606497E) = 0x800;
    (*(volatile s16 *)0x0606497A) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06064978) = (*(volatile s16 *)0x06064978) * 0x200;
    (*(volatile s16 *)0x0606497A) = ((*(volatile s16 *)0x0606497A) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x0606497E);
    (*(volatile s16 *)0x0606497E) = (4 - (*(volatile s16 *)0x0606497C)) * 0x200;
    (*(volatile s16 *)0x0606497C) = sVar1 * 0x200;
    s1st_0CE84(0x6064980);
  }
  return;
}

ORIG(0x0605E794) void f_0605E794(short param_1)
{
  undefined2 uVar1;
  undefined2 *puVar2;
  int iVar3;
  
  uVar1 = (*(volatile u16 *)0x25E60000);
  iVar3 = 0;
  puVar2 = (undefined2 *)(param_1 * 0x2000 + 0x25e60000);
  do {
    *puVar2 = uVar1;
    iVar3 = iVar3 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar3 < 0x1000);
  return;
}

ORIG(0x0605F6FC) void f_0605F6FC(int param_1,undefined4 param_2,int param_3,int param_4)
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
        iVar2 = f_06061A18(0x988,0x70);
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
                    ((*(volatile u32 *)0x06064570),0,0,(int)*(short *)((*(volatile u32 *)0x06064570) + 8),
                     (int)*(short *)((*(volatile u32 *)0x06064570) + 10));
          f_06060A68((*(volatile u32 *)0x06064570),param_2,param_3,0,0);
        }
      }
    }
  }
  return;
}

ORIG(0x0605F840) void f_0605F840(void)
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
  if (0 < (*(volatile s16 *)0x06064E9C)) {
    do {
      iVar2 = x002_get_unit_record((int)*(short *)(iVar5 * 2 + 0x6064df0));
      if (*(short *)(iVar2 + 0x36) == 0) {
        bVar1 = true;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < (*(volatile s16 *)0x06064E9C));
  }
  if (bVar1) {
    iVar5 = x002_flag_test(0x310);
    if (iVar5 == 0) {
      x003_msg_arg_set((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)),2);
      dVar4 = 0x981;
    }
    else {
      x003_msg_arg_set((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)),2);
      dVar4 = 0x980;
    }
    x003_msg_window(dVar4,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
    while (local_28 = f_06060404(5,local_28,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c))), local_28 != -1)
    {
      iVar2 = (int)*(short *)(local_28 * 2 + 0x6064df0);
      x003_windows_close_all();
      iVar5 = x002_get_unit_record(iVar2);
      if (*(short *)(iVar5 + 0x36) == 0) {
        iVar5 = x002_can_equip(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
        if (iVar5 == 0) {
LAB_0605fa1c:
          f_06060FD0();
          iVar5 = x002_give_item(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
          x003_window_remove_rect
                    ((*(volatile u32 *)0x06064570),0,0,(int)*(short *)((*(volatile u32 *)0x06064570) + 8),
                     (int)*(short *)((*(volatile u32 *)0x06064570) + 10));
          f_06060A68((*(volatile u32 *)0x06064570),local_28,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c)),0,0);
          x003_msg_window(0x987,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
          f_0605F6FC(iVar2,local_28,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c)),iVar5);
          f_06060EAC(1);
          *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c) = 0;
          x003_msg_window(0x989,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
          return;
        }
        iVar5 = x002_get_unit_record(iVar2);
        CLS_TRY((u8 *)iVar5);
        iVar5 = x002_can_equip(iVar2,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11c)));
        iVar3 = x002_get_unit_record(iVar2);
        CLS_UNDO((u8 *)iVar3);
        if (iVar5 == 0) goto LAB_0605fa1c;
        x003_msg_arg_set(iVar2,1);
        iVar5 = f_06061A18(0x984,0x5c);
        if (iVar5 == 0) goto LAB_0605fa1c;
        dVar4 = 0x986;
      }
      else {
        x003_msg_arg_set(iVar2,1);
        dVar4 = 0x983;
      }
      x003_msg_window(dVar4,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
      bank_s1_x008_tex_free();
    }
    f_06060FD0();
    f_06060EAC(1);
    x003_windows_close_all();
    dVar4 = 0x985;
  }
  else {
    dVar4 = 0x982;
  }
  x003_msg_window(dVar4,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
  return;
}

ORIG(0x0605FAEC) void f_0605FAEC(void)
{
  x003_msg_window(0x97f,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
  return;
}

ORIG(0x0605FB9C) undefined4 f_0605FB9C(void)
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
  (*(volatile s16 *)0x06064CB4) = 0x5a;
LAB_0605fbbc:
  a0 = 0x971;
  do {
    x003_msg_window(a0,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
    do {
      do {
        s1st_wait_frames(1);
        f_0606144C(0);
        f_06060FD0();
        iVar6 = f_06060404(4,iVar6,0);
        if (iVar6 == -1) {
          f_06060EAC(1);
          x003_windows_close_all();
          x003_msg_window(0x972,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
          x003_msg_window(0x973,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
          goto LAB_0605ff08;
        }
        a0_00 = (int)*(short *)(iVar6 * 2 + 0x6064df0);
        iVar2 = f_0606033C(a0_00);
      } while (iVar2 == 0);
      (*(int *)((u8 *)pipe_frame + 0xC)) = x002_get_unit_record(a0_00);
      s1st_debug_print_dec(a0_00,0x19,5);
      f_06060EAC(0);
      iVar2 = f_0606153C(iVar6,4);
    } while (iVar2 == -1);
    x003_windows_close_all();
    uVar1 = *(undefined2 *)(iVar2 * 2 + (*(int *)((u8 *)pipe_frame + 0xC)) + 0x2c);
    uVar5 = (undefined1)uVar1;
    s1st_debug_print_dec(iVar2,0x19,6);
    iVar4 = (int)uVar1;
    s1st_debug_print_dec((u8)(iVar4),0x14,7);
    iVar3 = f_060602E4((u8)(uVar5));
    if (iVar3 == 1) {
      x003_msg_window(0x976,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
      x003_msg_window(0x97e,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
      f_0606144C(0);
      f_06060FD0();
      iVar3 = f_06060404(4,iVar6,0);
      if (iVar3 == -1) {
        f_06060EAC(1);
        x003_windows_close_all();
        iVar6 = 0x977;
      }
      else {
        a0_01 = (int)*(short *)(iVar3 * 2 + 0x6064df0);
        (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = f_0605FF60((u8)(uVar5),a0_01,&(*(int *)((u8 *)pipe_frame + 0x0)));
        if ((*(undefined4 *)((u8 *)pipe_frame + 0x4)) != 0) {
          f_060612E8(0,1);
          f_06061020(0);
          x003_windows_close_all();
          x003_msg_arg_set(a0_01,1);
          x003_msg_arg_set((*(int *)((u8 *)pipe_frame + 0x0)),5);
          iVar4 = f_06061A18(0x978,0x50);
          if (iVar4 == 0) {
            if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < (*(int *)((u8 *)pipe_frame + 0x0))) {
              iVar6 = 0x97a;
              goto LAB_0605fe7e;
            }
            x003_msg_window(0x97b,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
            if (iVar2 < 2) {
              *(undefined2 *)(iVar2 * 2 + (*(int *)((u8 *)pipe_frame + 0xC)) + 0x2c) = 0;
              x002_unit_recalc(a0_00);
            }
            else {
              x002_remove_item(a0_00,iVar2 + -2);
            }
            x003_window_remove_rect
                      ((*(volatile u32 *)0x06064570),0,0,(int)*(short *)((*(volatile u32 *)0x06064570) + 8),
                       (int)*(short *)((*(volatile u32 *)0x06064570) + 10));
            f_0605F620(-(*(int *)((u8 *)pipe_frame + 0x0)));
            f_060612E8(0,1);
            if (iVar3 == iVar6) {
              f_06060A68((*(volatile u32 *)0x06064570),iVar6,(u8)(uVar5),0,0);
            }
            x003_msg_window(0x97c,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
            f_06060EAC(1);
            (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 1;
            *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11c) = (undefined1)(*(undefined4 *)((u8 *)pipe_frame + 0x4));
          }
          else {
            f_06060FD0();
            f_06060EAC(1);
            iVar6 = 0x979;
LAB_0605fe7e:
            x003_msg_window(iVar6,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
          }
          f_06060FD0();
          goto LAB_0605ff08;
        }
        x003_windows_close_all();
        x003_msg_arg_set(a0_01,1);
        x003_msg_arg_set(iVar4,2);
        iVar6 = 0x97d;
      }
      x003_msg_window(iVar6,(int)(*(volatile s16 *)0x06064CB4),0x14,0x81);
LAB_0605ff08:
      f_06060FD0();
      f_06060EAC(1);
      x003_windows_close_all();
      return (*(undefined4 *)((u8 *)pipe_frame + 0x8));
    }
    if (iVar3 == 2) break;
    a0 = 0x974;
  } while( true );
  f_0606029C((u8)(uVar5),0,0,&(*(int *)((u8 *)pipe_frame + 0x0)));
  goto LAB_0605fbbc;
}

ORIG(0x06062F24) void f_06062F24(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa55,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa54,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06063210) int f_06063210(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x606496c) + 0xa54;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

