/* X1SHOP_T.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "registry_spells.h" /* OPT_EXTENDED_SPELLS (phase 5): SPELL_ICON_TAB_ADDR */
#define f_06061390 sc_shop_t_06061390   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_06061478 sc_shop_t_06061478   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0606165C sc_shop_t_0606165C   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0606172C sc_shop_t_0606172C   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_06061768 sc_shop_t_06061768   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_06061858 sc_shop_t_06061858   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_06061C20 sc_shop_t_06061C20   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_06061D34 sc_shop_t_06061D34   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_06061F84 sc_shop_t_06061F84   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_11560 ((s32 (*)())FN1ST(0x06011560))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_tex_free ((s32 (*)())FN1ST(0x060139F8))
#define x003_elem_attach ((s32 (*)())0x06036884)
#define x008_texts_free ((s32 (*)())0x06054590)
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_0605F224 ((s32 (*)())FN(0x0605F224))
#define f_0605F2FC ((s32 (*)())FN(0x0605F2FC))
#define f_060601E0 ((s32 (*)())FN(0x060601E0))
void f_0605E078(void);
void f_0605E164(void);
void f_0605E1D8(void);
void f_0605E228(void);
undefined4 f_0605E290(void);
void f_0605F250(int param_1,int param_2);
undefined4 f_0605F724(int param_1);
int f_06060670(int param_1,int param_2);
void f_06061040(int param_1,int param_2);
undefined4 f_06061478(int *param_1,int param_2,undefined4 param_3);
int f_0606165C(int param_1);
undefined4 f_0606172C(void);
undefined4 f_06061768(undefined4 param_1);
void f_06061858(int param_1,uint param_2);
undefined4 f_06061C20(void);
undefined4 f_06061D34(int param_1,int param_2,undefined4 param_3,int param_4,int param_5,ushort param_6, undefined4 param_7,ushort param_8,int param_9);
void f_06061DE0(int param_1);
void f_06061E80(int param_1,int param_2);
bool f_06061F2C(undefined4 param_1,int param_2);
int f_06061F84(int param_1,int param_2);
void f_06061FE4(int param_1,int param_2);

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
  f_060601E0(1,0xa5d);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E164) void f_0605E164(void)
{
  x002_cutscene_begin();
  x022_face_load(0x118);
  x022_portrait_open_face(0x118,0x2a,0x34,1,0x880);
  s1st_file_load_wait(0x1dc,0x6078000);
  s1st_load_wait();
  x027_blacksmith(0xA23);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1D8) void f_0605E1D8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = f_06060670(2,0x9d4);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d8;
    x022_say(0,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E228) void f_0605E228(void)
{
  x002_cutscene_begin();
  s1st_file_load(0x300,0x200000);
  s1st_file_load(0x1da,0x6078000);
  s1st_load_wait();
  x033_new_game();
  x002_scene_load_files(0x5d);
  s1st_load_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E290) undefined4 f_0605E290(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(7);
  *(ushort *)(iVar1 + 0x2c) = *(ushort *)(iVar1 + 0x2c) | 0x4000;
  return 0;
}

ORIG(0x0605F250) void f_0605F250(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x060622E4) != 0) {
    x003_window_close_se((*(volatile u32 *)0x060622E4));
    (*(volatile u32 *)0x060622E4) = 0;
  }
  (*(volatile u32 *)0x060622E4) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0xa57,(*(volatile u32 *)0x060622E4),0,-1);
  x003_print_msg(0xa58,(*(volatile u32 *)0x060622E4),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x060622E4),8,0xf);
  return;
}

ORIG(0x0605F724) undefined4 f_0605F724(int param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  short *psVar8;
  int iVar9;
  int a1;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar4 = false;
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0xa54,0xa54);
  iVar5 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar4 = true;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  f_0605F2FC(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = (int)(short)(uVar1 & 0x1ff);
    puVar7 = (ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar4) {
          x003_msg_window((*(volatile u32 *)0x0606348C) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x0606348C) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0605F224(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x0606348C) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x0606348C) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x0606348C) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return 0xffffffff;
          }
          sVar3 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar3);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          x008_texts_free();
          s1st_sound_cmd(0x202);
        }
        (*(code *)0x28c024)(1);
        x002_give_item((int)sVar3,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      f_0605F224(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605F250(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x0606348C) + 3,0x57,0x14,0x81);
  return 0;
}

ORIG(0x06060670) int f_06060670(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  s1st_file_load_wait(0x1db,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1,0x9cb);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x9cb);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = x002_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x12,0x5a,0x14,0x81);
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

ORIG(0x06061040) void f_06061040(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0xa0b;
  x022_say(param_1,0x80);
  return;
}








ORIG(0x06061DE0) void f_06061DE0(int param_1)
{
  u32 pipe_frame[41];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short *psVar2;
  int a1;
  int iVar3;
  int a0;
  
  psVar2 = ((short *)((u8 *)pipe_frame + 0x0));
  a1 = -1;
  a0 = 0;
  iVar1 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
  iVar3 = 0;
  if (0 < iVar1) {
    do {
      a0 = (int)*psVar2;
      a1 = f_06061F84(a0,param_1);
      if (a1 != -1) break;
      iVar3 = iVar3 + 1;
      psVar2 = psVar2 + 1;
    } while (iVar3 < iVar1);
  }
  if (a1 == -1) {
    x002_depot_remove(param_1);
  }
  else {
    iVar1 = x002_get_unit_record(a0);
    if (a1 < 4) {
      x002_remove_item(a0,a1);
    }
    else {
      *(undefined2 *)(a1 * 2 + iVar1 + 0x24) = 0;
    }
  }
  return;
}

ORIG(0x06061E80) void f_06061E80(int param_1,int param_2)
{
  u32 pipe_frame[39];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  x002_get_unit_record(param_1);
  iVar1 = f_06061F84(param_1,param_2);
  if (iVar1 == -1) {
    x002_remove_item(0,-1);
    iVar1 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
    iVar3 = 0;
    iVar2 = -1;
    if (0 < iVar1) {
      do {
        if ((*psVar4 != param_1) && (iVar2 = x002_give_item((int)*psVar4,param_2), iVar2 != -1))
        break;
        iVar3 = iVar3 + 1;
        psVar4 = psVar4 + 1;
      } while (iVar3 < iVar1);
    }
    if (iVar2 == -1) {
      x002_depot_add(param_2);
    }
  }
  return;
}

ORIG(0x06061F2C) bool f_06061F2C(undefined4 param_1,int param_2)
{
  u32 pipe_frame[38];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  iVar1 = x002_force_list(param_2,(int)((short *)((u8 *)pipe_frame + 0x0)));
  iVar3 = 0;
  if (0 < iVar1) {
    do {
      iVar2 = f_06061F84((int)*psVar4,param_1);
      if (iVar2 != -1) break;
      iVar3 = iVar3 + 1;
      psVar4 = psVar4 + 1;
    } while (iVar3 < iVar1);
  }
  return iVar3 != iVar1;
}


ORIG(0x06061FE4) void f_06061FE4(int param_1,int param_2)
{
  int iVar1;
  
  iVar1 = x002_give_item(param_1,param_2);
  if (iVar1 == -1) {
    iVar1 = x002_get_unit_record(param_1);
    x002_depot_add((int)(short)(*(ushort *)(iVar1 + 0x36) & 0x1ff));
    x002_remove_item(param_1,3);
    x002_give_item(param_1,param_2);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_06061390(int param_1,int *param_2,int param_3,ushort param_4,int param_5);
undefined4 f_060614D8(undefined4 param_1,uint *param_2,int param_3,int param_4,int param_5);


ORIG(0x060614D8) undefined4 f_060614D8(undefined4 param_1,uint *param_2,int param_3,int param_4,int param_5)
{
  dword dVar1;
  uint *puVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  dVar1 = 0x6063490;
  (*(volatile u32 *)0x060634A0) = param_4 + -0xc;
  (*(volatile u32 *)0x060634B8) = param_3 + -0x18;
  (*(volatile u32 *)0x060634D4) = param_3 + 0x18;
  (*(volatile u32 *)0x060634F4) = param_4 + 0xc;
  iVar5 = 0;
  (*(volatile u32 *)0x0606349C) = param_3;
  (*(volatile u32 *)0x060634BC) = param_4;
  (*(volatile u32 *)0x060634D8) = param_4;
  (*(volatile u32 *)0x060634F0) = param_3;
  s1st_decompress((*(volatile u32 *)0x06068000),0x60be180);
  puVar2 = (uint *)0x6063500;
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
      iVar5 = *(int *)(SPELL_ICON_TAB_ADDR(*(volatile u32 *)0x06068030) + *puVar2 * 4) + 0x12a48;
    }
    s1st_decompress(iVar5 + 0x2d0000,0x60be480);
    (*(code *)0x60680b4)(0x60be180,0x60be480,*puVar2 == 0);
    if ((param_5 == 1) || (param_5 == 3)) {
      f_06061858((*(volatile u32 *)0x06068054),(int)(short)*(undefined4 *)(iVar4 + (int)param_2));
    }
    switch(param_5) {
    case 1:
    case 2:
      f_06061390(param_1,dVar1,(*(volatile u32 *)0x06068054),0,0x10000);
      break;
    case 3:
    case 4:
      f_06061478(dVar1,(*(volatile u32 *)0x06068054),0x10000);
    }
    dVar1 = dVar1 + 0x1c;
    puVar2 = puVar2 + 1;
    iVar4 = iVar4 + 4;
    iVar6 = iVar6 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar6 < 4);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E0D4(void);

ORIG(0x0605E0D4) int f_0605E0D4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_file_load_wait(0x1d8,0x6078000);
  x033_set_class(8,0xc,0x970,0x967);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E120(void);

ORIG(0x0605E120) int f_0605E120(void)
{
  int iVar1;
  
  f_06061DE0(0xef);
  x002_cutscene_begin();
  x033_level_to(2,0x65,0x99d,0x967);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_item_count ((s32 (*)())0x060545D8)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_06060D98 ((s32 (*)())FN(0x06060D98))
#define f_06060DC4 ((s32 (*)())FN(0x06060DC4))
#define f_06060E00 ((s32 (*)())FN(0x06060E00))
#define f_06060E80 ((s32 (*)())FN(0x06060E80))
#define f_06060F98 ((s32 (*)())FN(0x06060F98))
#define f_06060FC8 ((s32 (*)())FN(0x06060FC8))
#define f_06060FF8 ((s32 (*)())FN(0x06060FF8))
int f_0606108C(int param_1);

ORIG(0x0606108C) int f_0606108C(int param_1)
{
  word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar6 = 0x80;
  do {
    iVar2 = x002_get_unit_record(iVar6);
    if (((*(short *)(iVar2 + 0x82) == 0) && (*(char *)(iVar2 + 0x99) != '\0')) &&
       (((int)*(char *)(iVar2 + 0xf) & 0x80U) != 0)) {
      f_06060FC8(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = f_06060D98();
  if (((param_1 == iVar6) && (*(*(short **)0x060545E4) == 0)) && (0 < (*(short **)0x060545E4)[3])) {
    iVar6 = (int)(*(short **)0x060545E4)[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_06060DC4(*(undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_06060E80();
      iVar4 = f_06060FF8(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_06060F98(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = f_06060E00(iVar2);
        f_06061040(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0xa0a;
        x022_say(-1,0x80);
        while ((*(volatile u16 *)0x060214AC) != 0) {
          s1st_wait_frames(1);
        }
        iVar2 = (*(code *)0x606809c)(0);
        x003_windows_close_all();
        if (iVar2 == 0) {
          iVar2 = x022_actor_get(param_1, 0x1);
          x022_actor_walk_to(iVar6,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
          x022_actor_wait_move(iVar6);
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(param_1,1);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0xa0a;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0xa0b;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          f_06060FC8(iVar6);
          wVar1 = 0x103;
        }
        s1st_sound_cmd((int)(short)wVar1);
        s1st_jingle_wait();
        s1st_wait_frames(2);
        x003_windows_close_all();
        x008_item_count(iVar6,iVar2);
        iVar2 = x002_get_unit_record(iVar6);
        *(undefined1 *)(iVar2 + 0x99) = 0;
        iVar2 = x002_get_unit_record(iVar6);
        *(undefined1 *)(iVar2 + 0x98) = 0;
        x002_cutscene_end();
        return iVar6;
      }
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_060618C0(undefined4 param_1,int param_2);

ORIG(0x060618C0) int f_060618C0(undefined4 param_1,int param_2)
{
  u8 *p90 = (u8 *)0x06062D90;
  u8 *p91 = (u8 *)0x06062D91;
  int *g = (int *)0x06063510;
  bool bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  char cVar5;
  char cVar7;
  dword dVar6;
  int *piVar8;
  int iVar9;
  uint a4;
  bool bVar10;
  
  cVar7 = '\0';
  *p90 = '\0';
  *p91 = '\0';
  bVar1 = false;
  bVar2 = false;
  g[0] = x003_element_alloc();
  if ((g[0] == 0) || (g[1] = x003_element_alloc(), g[1] == 0)) {
    iVar3 = -1;
  }
  else {
    *(undefined2 *)(g[0] + 8) = 0x10;
    *(undefined2 *)(g[0] + 10) = 0xc;
    *(undefined2 *)(g[1] + 8) = 0x10;
    *(undefined2 *)(g[1] + 10) = 0xc;
    iVar3 = 0;
    s1st_decompress(0x6062d94,0x60be000);
    do {
      iVar9 = 0;
      do {
        iVar4 = s1st_vdp1_slot_find_free();
        *(int *)(iVar3 * 8 + 0x6063540U + iVar9 * 4) = iVar4;
        iVar4 = s1st_vdp1_slot_alloc
                          (iVar4,0x20,0x18,2,iVar3 * 0x600 + iVar9 * 0x300 + 0x60be000,0x40);
        *(int *)(iVar3 * 8 + 0x6063530U + iVar9 * 4) = iVar4;
        iVar9 = (int)(char)((char)iVar9 + '\x01');
      } while (1 >= iVar9);
      iVar3 = (int)(char)((char)iVar3 + '\x01');
      a4 = (uint)(1 < iVar9);
    } while ((int)a4 >= iVar3);
    g[2] = x003_window_open_se(0x6b,param_2,0x20,0x18,(uint)((int)a4 < iVar3));
    g[3] = x003_window_open_se(0xd6,param_2,0x20,0x18,a4);
    iVar9 = x003_window_open_se(0xa0,param_2,0x30,0x10,0);
    iVar3 = g[2];
    g[4] = iVar9;
    *(undefined2 *)(g[2] + 0x16) = 3;
    *(undefined2 *)(g[3] + 0x16) = 4;
    *(undefined2 *)(iVar9 + 0x16) = 5;
    f_06061D34(iVar3,g[0],g[12],g[8],0x20,0x18,0x60be000,0,0x10000);
    f_06061D34(g[3],g[1],g[14],g[10],0x20,0x18,0x60be600,0,0x10000
              );
    x003_window_clear(g[4]);
    x003_text_style_reset();
    x003_print_msg(0x77,g[4],8,0);
    do {
      cVar7 = cVar7 + '\x01';
      if ('\x06' < cVar7) {
        if (*p90 == '\0') {
          bVar10 = !bVar1;
          dVar6 = 0x6063530;
          iVar3 = g[0];
          bVar1 = bVar10;
LAB_06061afa:
          *(short *)(iVar3 + 0x18) = (short)(*(int *)(dVar6 + (uint)bVar10 * 4) >> 3);
        }
        else if (*p90 == '\x01') {
          bVar10 = !bVar2;
          dVar6 = 0x6063538;
          iVar3 = g[1];
          bVar2 = bVar10;
          goto LAB_06061afa;
        }
        cVar7 = '\0';
      }
      if (*p91 == '\0') {
        iVar3 = g[*p90];
        *(int *)(iVar3 + 0xc) = *(int *)(iVar3 + 0xc) + 0x1000;
      }
      if (*p91 == '\x01') {
        iVar3 = g[*p90];
        *(int *)(iVar3 + 0xc) = *(int *)(iVar3 + 0xc) + -0x1000;
      }
      iVar3 = (int)*p90;
      piVar8 = &g[iVar3];
      if ((int)0x14fff < *(int *)(*piVar8 + 0xc)) {
        *p91 = '\x01';
      }
      if (*(int *)(*piVar8 + 0xc) < (int)0xffff) {
        *p91 = '\0';
      }
      iVar9 = g[1];
      if ((iVar3 == 0) || (iVar9 = g[0], iVar3 == 1)) {
        *(dword *)(iVar9 + 0xc) = 0x10000;
      }
      s1st_wait_frames(1);
      cVar5 = f_06061C20();
    } while (-1 < cVar5);
    x003_window_close_se(g[2]);
    x003_window_close_se(g[3]);
    x003_window_close_se(g[4]);
    s1st_wait_frames(1);
    s1st_tex_free(g[12]);
    s1st_tex_free(g[13]);
    s1st_tex_free(g[14]);
    s1st_tex_free(g[15]);
    if (cVar5 == -1) {
      iVar3 = (int)*p90;
    }
    else {
      iVar3 = 0;
      if (cVar5 == -2) {
        iVar3 = 1;
      }
    }
  }
  return iVar3;
}

