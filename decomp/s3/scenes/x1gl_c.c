/* X1GL_C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_0605E278 ((s32 (*)())FN(0x0605E278))
#define f_0605E350 ((s32 (*)())FN(0x0605E350))
#define f_0605F234 ((s32 (*)())FN(0x0605F234))
int f_0605E074(void);
void f_0605E1A4(void);
void f_0605E2A4(int param_1,int param_2);
undefined4 f_0605E778(int param_1);

ORIG(0x0605E074) int f_0605E074(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F234(0x3d,0x99c);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1A4) void f_0605E1A4(void)
{
  x002_cutscene_begin();
  s1st_load_wait();
  x022_actors_add(0x6062168);
  x002_cutscene_begin();
  x022_actor_set_pos(7,0x5b00000,0x50c0000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x96b;
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_run_script_tgt(0x42,7,0x6062588);
  x022_actor_set_speed(0x42,0x80000,0x40000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2A4) void f_0605E2A4(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x0606228C) != 0) {
    x003_window_close_se((*(volatile u32 *)0x0606228C));
    (*(volatile u32 *)0x0606228C) = 0;
  }
  (*(volatile u32 *)0x0606228C) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x996,(*(volatile u32 *)0x0606228C),0,-1);
  x003_print_msg(0x997,(*(volatile u32 *)0x0606228C),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x0606228C),8,0xf);
  return;
}

ORIG(0x0605E778) undefined4 f_0605E778(int param_1)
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
  (*(code *)0x28c048)(0x993,0x993);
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
  f_0605E350(1);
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
          x003_msg_window((*(volatile u32 *)0x06063248) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x06063248) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0605E278(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06063248) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x06063248) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06063248) + 6,0x57,0x14,0x81);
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
      f_0605E278(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605E2A4(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06063248) + 3,0x57,0x14,0x81);
  return 0;
}

