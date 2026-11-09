/* X1SARCH5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E248 ((s32 (*)())FN(0x0605E248))
#define f_06060244 ((s32 (*)())FN(0x06060244))
#define f_060602BC ((s32 (*)())FN(0x060602BC))
void f_0605E0A8(void);
undefined4 f_0605E174(void);
void f_0605E4E0(int param_1,int param_2);

ORIG(0x0605E0A8) void f_0605E0A8(void)
{
  x002_prefetch_exit(1);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060244(0x2d,0x6061670);
  f_06060244(0x2c,0x60616d0);
  f_060602BC(0x2c);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x6a80000,0x51c0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E174) undefined4 f_0605E174(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_debug_print(0x605e158,0,0x14);
  iVar1 = x002_flag_test(0x901);
  if ((iVar1 != 0) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2)) {
    f_0605E248();
  }
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E4E0) void f_0605E4E0(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06060AD8) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06060AD8));
    (*(volatile u32 *)0x06060AD8) = 0;
  }
  (*(volatile u32 *)0x06060AD8) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x9a8,(*(volatile u32 *)0x06060AD8),0,-1);
  x003_print_msg(0x9a9,(*(volatile u32 *)0x06060AD8),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06060AD8),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_0605E4B4 ((s32 (*)())FN(0x0605E4B4))
#define f_0605E58C ((s32 (*)())FN(0x0605E58C))
#define f_0605F268 ((s32 (*)())FN(0x0605F268))
#define f_060608EC ((s32 (*)())FN(0x060608EC))
#undef f_0605E248
int f_0605E06C(void);
void f_0605E248(void);
void f_0605E9B4(int param_1);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,0028C000=0xFFFFFFFF,060700F0=0,060700FC=0,060368A8=0,060369D4=0 --nargs 0602A330=0,0602A33C=0,0028C000=0,060700F0=4,060700FC=1,060368A8=4,060369D4=0 */
  /* the church menu (X024 overlay, not loaded in the test state) is answered with -1, close; begin and end stubbed too */
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_0605F268(0x3d,0xa36);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E248) void f_0605E248(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,06070168=0,060701B0=0,060701A4=0,060701F8=0,060701BC=0,06070198=0,06070180=0,0607018C=0,0607006C=0,060700E4=0,06070000=0,06014260=0,06014090=0,0601276C=0 --nargs 060701E0=2,06070150=1,06070168=2,060701B0=2,060701A4=3,060701F8=2,060701BC=1,06070198=1,06070180=1,0607018C=3,0607006C=1,060700E4=2,06070000=1,06014260=2,06014090=0,0601276C=0 */
  /* cutscene: the X022 calls and the engine fade and jingle waits never finish in the grid; stubbed, the grid compares every call's arguments in order */
  u32 pipe_frame[18];
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  
  f_060608EC(((undefined1 *)((u8 *)pipe_frame + 0x0)),0x605e200,0xe);
  x022_actor_set_pos(0x14,0x5a00000,0x5400000);
  x022_actors_add((int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  x002_flag_clear(0x901);
  (*(volatile u32 *)0x06023B04) = 0x99f;
  iVar3 = x022_actor_get(0x42);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  puVar2 = (*(u16 *volatile *)0x0603CA80);
  puVar2[1] = 0xa000;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  puVar1[1] = 0xa000;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x43,3);
  x022_actor_wait_anim(0x43);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,3);
  s1st_sound_cmd(0x100);
  s1st_wait_frames(0x40);
  x022_actor_run_script(0x42,0x60614e0);
  iVar3 = x022_actor_get(0x42);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  s1st_jingle_wait();
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x42,3);
  x022_say(0x42,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x42,0x14);
  x022_actor_turn_toward(0x43,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x42);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_say(0x42,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x6600000,0x5200000);
  x022_wait(0x14);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x5900000,0x51c0000);
  x022_actor_wait_move(0x43);
  x022_actor_set_anim(0x43,1);
  x022_actor_turn_toward(0x14,0x42);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x6600000,0x5000000);
  x022_actor_wait_move(0x43);
  x022_actor_set_anim(0x43,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5900000,0x51c0000);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  x022_actor_wait_move(0x14);
  x022_actor_turn_toward(0x14,0x3d);
  return;
}

ORIG(0x0605E9B4) void f_0605E9B4(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=0xFFFFFFFF,0028C024=0,060368A8=0,060369D4=0,06036914=0,0601276C=0 --nargs 0028C00C=1,0028C048=2,0028C018=3,0028C024=1,060368A8=4,060369D4=0,06036914=2,0601276C=0 */
  /* the church overlay (X024) is not loaded in the test state, and the message windows and the jingle wait never finish in the grid; stubbed, the calls are compared */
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
  (*(code *)0x28c048)(0x9a5,0x9a5);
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
  f_0605E58C(1);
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
          x003_msg_window((*(volatile u32 *)0x060617C8) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x060617C8) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0605E4B4(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x060617C8) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x060617C8) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x060617C8) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return;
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
      f_0605E4B4(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605E4E0(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x060617C8) + 3,0x57,0x14,0x81);
  return;
}

