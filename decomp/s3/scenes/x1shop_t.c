/* X1SHOP_T.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_11560 ((s32 (*)())0x06011560)
#define s1st_decompress ((s32 (*)())0x06012FF8)
#define s1st_tex_free ((s32 (*)())0x060139F8)
#define x003_elem_attach ((s32 (*)())0x06036884)
#define x008_texts_free ((s32 (*)())0x06054590)
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_0605F224 ((s32 (*)())0x0605F224)
#define f_0605F2FC ((s32 (*)())0x0605F2FC)
#define f_060601E0 ((s32 (*)())0x060601E0)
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
  x033_new_game();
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
      x033_apply_pending_exp(param_2 + 1);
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

ORIG(0x06061478) undefined4 f_06061478(int *param_1,int param_2,undefined4 param_3)
{
  int iVar1;
  
  s1st_tex_free(param_1[1]);
  iVar1 = s1st_vdp1_slot_find_free();
  param_1[1] = iVar1;
  iVar1 = s1st_vdp1_slot_alloc(iVar1,param_1[5],param_1[6],2,param_2,0x40);
  param_1[2] = iVar1;
  *(short *)(*param_1 + 0x18) = (short)(iVar1 >> 3);
  *(undefined4 *)(*param_1 + 0xc) = param_3;
  return 0;
}

ORIG(0x0606165C) int f_0606165C(int param_1)
{
  bool bVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  bVar1 = false;
  iVar3 = 0;
  if (*(int *)(param_1 * 4 + 0x6063500) != 0) {
    bVar4 = true;
    while( true ) {
      if (bVar4) {
        iVar2 = *(int *)(param_1 * 0x1c + 0x6063490);
        *(int *)(iVar2 + 0xc) = *(int *)(iVar2 + 0xc) + 0x1000;
      }
      if (bVar1) {
        iVar2 = *(int *)(param_1 * 0x1c + 0x6063490);
        *(int *)(iVar2 + 0xc) = *(int *)(iVar2 + 0xc) + -0x1000;
      }
      iVar2 = *(int *)(*(int *)(param_1 * 0x1c + 0x6063490) + 0xc);
      if ((int)0x14fff < iVar2) {
        bVar1 = true;
      }
      if (iVar2 < (int)0xffff) {
        bVar1 = false;
      }
      iVar2 = 0;
      if (iVar3 != 0) {
        bVar4 = param_1 == 0;
        do {
          if (!bVar4) {
            *(dword *)(*(int *)(param_1 * 0x1c + 0x6063490) + 0xc) = 0x10000;
          }
          iVar2 = iVar2 + 1;
          bVar4 = iVar2 == param_1;
        } while (iVar2 < 4);
      }
      iVar3 = f_06061768(param_1);
      if (iVar3 < 0) break;
      bVar4 = !bVar1;
      param_1 = iVar3;
    }
    if (iVar3 != -1) {
      if (iVar3 != -2) {
        return 0;
      }
      return param_1;
    }
  }
  return -1;
}

ORIG(0x0606172C) undefined4 f_0606172C(void)
{
  dword dVar1;
  int iVar2;
  
  iVar2 = 0;
  s1st_wait_frames(1);
  dVar1 = 0x6063490;
  do {
    s1st_tex_free(*(int *)(dVar1 + 4));
    iVar2 = iVar2 + 1;
    dVar1 = dVar1 + 0x1c;
  } while (iVar2 < 4);
  return 0;
}

ORIG(0x06061768) undefined4 f_06061768(undefined4 param_1)
{
  s1st_11560();
  if ((*(ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x060214B4)) == 0) {
    if ((*(ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214B4)) == 0) {
      if ((((*(volatile u16 *)0x060214B4) & 0x1000) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)0x06063500) != 0)) {
        param_1 = 0;
      }
      if ((((*(volatile u16 *)0x060214B4) & 0x4000) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)0x06063504) != 0)) {
        param_1 = 1;
      }
      if ((((int)(short)(*(volatile u16 *)0x060214B4) & 0x8000U) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)0x06063508) != 0)
         ) {
        param_1 = 2;
      }
      if ((((*(volatile u16 *)0x060214B4) & 0x2000) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)0x0606350C) != 0)) {
        param_1 = 3;
      }
    }
    else {
      s1st_sound_cmd(0x201);
      param_1 = 0xfffffffe;
    }
  }
  else {
    s1st_sound_cmd(0x201);
    param_1 = 0xffffffff;
  }
  return param_1;
}

ORIG(0x06061858) void f_06061858(int param_1,uint param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  
  iVar6 = 0;
  if ((param_2 >> 0xe & 1) != 0) {
    s1st_decompress((*(volatile u32 *)0x06068024),0x60631d0);
    puVar4 = (undefined1 *)(param_1 + 400);
    iVar3 = 0;
    do {
      iVar2 = 0;
      do {
        puVar5 = puVar4;
        iVar1 = iVar3 + iVar2;
        iVar2 = iVar2 + 1;
        *puVar5 = *(undefined1 *)(iVar1 + 0x6063210);
        puVar4 = puVar5 + 1;
      } while (iVar2 < 8);
      puVar4 = puVar5 + 0x11;
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + 8;
    } while (iVar6 < 8);
  }
  return;
}

ORIG(0x06061C20) undefined4 f_06061C20(void)
{
  s1st_11560();
  if (((*(volatile u16 *)0x060214B4) & 0x4000) != 0) {
    s1st_sound_cmd(0x201);
    if ((*(volatile u8 *)0x06062D90) == '\x01') {
      x003_window_clear((*(volatile u32 *)0x06063520));
      x003_text_style_reset();
      x003_print_msg(0x77,(*(volatile u32 *)0x06063520),8,0);
    }
    if ((*(volatile u8 *)0x06062D90) < '\x01') {
      return 0;
    }
    (*(volatile u8 *)0x06062D90) = (*(volatile u8 *)0x06062D90) + -1;
    return 0;
  }
  if (((int)(short)(*(volatile u16 *)0x060214B4) & 0x8000U) == 0) {
    if ((*(ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214B0)) != 0) {
      s1st_sound_cmd(0x201);
      return 0xffffffff;
    }
    if ((*(ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x060214B0)) != 0) {
      s1st_sound_cmd(0x201);
      return 0xfffffffe;
    }
  }
  else {
    s1st_sound_cmd(0x201);
    if ((*(volatile u8 *)0x06062D90) == '\0') {
      x003_window_clear((*(volatile u32 *)0x06063520));
      x003_text_style_reset();
      x003_print_msg(0x78,(*(volatile u32 *)0x06063520),6,0);
    }
    if ((*(volatile u8 *)0x06062D90) < '\x01') {
      (*(volatile u8 *)0x06062D90) = (*(volatile u8 *)0x06062D90) + '\x01';
    }
  }
  return 0;
}

ORIG(0x06061D34) undefined4 f_06061D34(int param_1,int param_2,undefined4 param_3,int param_4,int param_5,ushort param_6, undefined4 param_7,ushort param_8,int param_9)
{
  if (param_9 == 0) {
    *(dword *)(param_2 + 0xc) = 0xffff;
  }
  else if (param_9 != -1) {
    *(int *)(param_2 + 0xc) = param_9;
  }
  *(undefined2 *)(param_2 + 0x10) = 2;
  *(word *)(param_2 + 0x14) = 0xa0;
  *(ushort *)(param_2 + 0x16) = param_8 | 0x2000;
  if (param_5 < 0) {
    param_5 = param_5 + 7;
  }
  *(ushort *)(param_2 + 0x1a) = (ushort)((param_5 >> 3) << 8) | param_6;
  *(short *)(param_2 + 0x18) = (short)(param_4 >> 3);
  *(undefined2 *)(param_2 + 0x2c) = 0;
  *(ushort *)(param_2 + 0x2e) = *(ushort *)(param_2 + 0x2e) | 0x4000;
  x003_elem_attach(param_1,param_2,2);
  return 0;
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

ORIG(0x06061F84) int f_06061F84(int param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = x002_get_unit_record(param_1);
  iVar2 = iVar1;
  iVar4 = 0;
  do {
    iVar3 = iVar4;
    if (*(short *)(iVar2 + 0x30) == param_2) break;
    iVar4 = iVar3 + 1;
    iVar2 = iVar2 + 2;
    iVar3 = -1;
  } while (iVar4 < 4);
  iVar2 = 0;
  if (iVar3 == -1) {
    do {
      if (*(short *)(iVar1 + 0x2c) == param_2) {
        return iVar2 + 4;
      }
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (iVar2 < 2);
  }
  return iVar3;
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

ORIG(0x06061390) undefined4 f_06061390(int param_1,int *param_2,int param_3,ushort param_4,int param_5)
{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = s1st_vdp1_slot_find_free();
  param_2[1] = iVar1;
  iVar1 = s1st_vdp1_slot_alloc(iVar1,param_2[5],param_2[6],2,param_3,0x40);
  param_2[2] = iVar1;
  iVar1 = x003_element_alloc();
  *param_2 = iVar1;
  if (iVar1 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    *(short *)(iVar1 + 8) = (short)param_2[3];
    *(short *)(*param_2 + 10) = (short)param_2[4];
    if (param_5 == 0) {
      *(dword *)(*param_2 + 0xc) = 0x10000;
    }
    else {
      *(int *)(*param_2 + 0xc) = param_5;
    }
    iVar3 = *param_2;
    *(undefined2 *)(iVar3 + 0x10) = 2;
    *(word *)(iVar3 + 0x14) = 0xa0;
    *(ushort *)(iVar3 + 0x16) = param_4 | 0x2000;
    iVar1 = param_2[5];
    if (iVar1 < 0) {
      iVar1 = iVar1 + 7;
    }
    *(ushort *)(iVar3 + 0x1a) = (ushort)((iVar1 >> 3) << 8) | (ushort)param_2[6];
    *(short *)(iVar3 + 0x18) = (short)(param_2[2] >> 3);
    *(undefined2 *)(iVar3 + 0x2c) = 0;
    *(undefined2 *)(iVar3 + 0x2e) = 0;
    x003_elem_attach(param_1,*param_2,2);
    uVar2 = 0;
  }
  return uVar2;
}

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
      iVar5 = *(int *)((*(volatile u32 *)0x06068030) + *puVar2 * 4) + 0x12a48;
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
#define f_06060D98 ((s32 (*)())0x06060D98)
#define f_06060DC4 ((s32 (*)())0x06060DC4)
#define f_06060E00 ((s32 (*)())0x06060E00)
#define f_06060E80 ((s32 (*)())0x06060E80)
#define f_06060F98 ((s32 (*)())0x06060F98)
#define f_06060FC8 ((s32 (*)())0x06060FC8)
#define f_06060FF8 ((s32 (*)())0x06060FF8)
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
          iVar2 = x022_actor_get(param_1);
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

