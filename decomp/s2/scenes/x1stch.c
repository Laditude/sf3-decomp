/* X1STCH.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E1F8 ((s32 (*)())FN(0x0605E1F8))
#define f_0605F218 ((s32 (*)())FN(0x0605F218))
int f_0605E074(void);
undefined4 f_0605E160(void);
void f_0605E490(int param_1,int param_2);

ORIG(0x0605E074) int f_0605E074(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F218(0x3d,0xa02);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E160) undefined4 f_0605E160(void)
{
  int iVar1;
  
  x002_flag_clear(0x10f);
  x002_flag_clear(0x113);
  iVar1 = x002_flag_test(0x901);
  if ((iVar1 != 0) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2)) {
    f_0605E1F8();
  }
  return 0;
}

ORIG(0x0605E490) void f_0605E490(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06060A60) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06060A60));
    (*(volatile u32 *)0x06060A60) = 0;
  }
  (*(volatile u32 *)0x06060A60) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x974,(*(volatile u32 *)0x06060A60),0,-1);
  x003_print_msg(0x975,(*(volatile u32 *)0x06060A60),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06060A60),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0606089C ((s32 (*)())FN(0x0606089C))
#undef f_0605E1F8
void f_0605E1F8(void);

ORIG(0x0605E1F8) void f_0605E1F8(void)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  
  f_0606089C(((undefined1 *)((u8 *)pipe_frame + 0x0)),0x605e1b0,0xe);
  x022_actor_set_pos(0x14,0x5a00000,0x5400000);
  x022_actors_add((int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  x002_flag_clear(0x901);
  (*(volatile u32 *)0x06023B04) = 0x96c;
  iVar3 = x022_actor_get(0x40);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0xa000;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,3);
  s1st_sound_cmd(0x100);
  s1st_wait_frames(0x40);
  x022_actor_run_script(0x40,0x6061468);
  iVar3 = x022_actor_get(0x40);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  s1st_jingle_wait();
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x40,3);
  x022_say(0x40,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40,0x14);
  x022_actor_turn_toward(0x41,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x40);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x6600000,0x5200000);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x5900000,0x51c0000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  x022_actor_turn_toward(0x14,0x40);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x6600000,0x5000000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5900000,0x51c0000);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_actor_wait_move(0x14);
  x022_actor_turn_toward(0x14,0x3d);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_0605E464 ((s32 (*)())FN(0x0605E464))
#define f_0605E53C ((s32 (*)())FN(0x0605E53C))
int f_0605E964(int param_1);

ORIG(0x0605E964) int f_0605E964(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=-1,0028C024=0,060368A8=0,060369D4=0,06036914=0,0601276C=0 --nargs 0028C00C=1,0028C048=2,0028C018=3,0028C024=1,060368A8=4,060369D4=0,06036914=2,0601276C=0 */  /* X024 church menu is not loaded in the test state; answers -1 (cancel) */
  u32 pipe_frame[34];   /* the stack locals at Ghidra's offsets */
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
  (*(code *)0x28c048)(0x971,0x971);
  iVar5 = (*(code *)0x2431230)(0,((short *)((u8 *)pipe_frame + 0x0)));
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
  f_0605E53C(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = a1 & 0x1ff;
    puVar7 = (ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar4) {
          x003_msg_window((*(volatile u32 *)0x06061750) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x06061750) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0605E464(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06061750) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x06061750) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,a1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06061750) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return -1;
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
      f_0605E464(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605E490(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06061750) + 3,0x57,0x14,0x81);
  return 0;
}

