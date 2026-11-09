/* X1BTL119.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605E794 ((s32 (*)())FN(0x0605E794))
undefined4 f_0605E4B0(void);

ORIG(0x0605E4B0) undefined4 f_0605E4B0(void)
{
  u32 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0xA)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = 3;
  (*(undefined2 *)((u8 *)pipe_frame + 0xE)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = 0xffff;
  iVar1 = x002_flag_test(0x496);
  if (iVar1 == 0) {
    x007_map_reset();
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x022_cutscene_start(0x06060E74);
    ((s32 (*)())f_0605E794)();
    x002_flag_set(0x496);
    (*(code *)0x2431250)(0x153,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar1 = x002_flag_test(0x131);
    if (iVar1 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_0605EDAC ((s32 (*)())FN(0x0605EDAC))
undefined4 f_0605E618(void);
undefined4 f_0605E72C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E618) undefined4 f_0605E618(void)
{
  u32 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0xA)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = 3;
  (*(undefined2 *)((u8 *)pipe_frame + 0xE)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = 0xffff;
  iVar1 = x002_flag_test(0x497);
  if (iVar1 == 0) {
    (*(code *)0x2431250)(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    FUN_06070468();
    (*(code *)0x2431260)(0x45c,0x210000);
    x005_sprite_register_sheet(0x210000);
    x002_flag_set(0x131);
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x012_battle_deploy(0x606103c);
    ((s32 (*)())f_0605EDAC)();
    x002_flag_set(0x497);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E72C) undefined4 f_0605E72C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x200);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b4;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F988 ((s32 (*)())FN(0x0605F988))
#undef f_0605E794
#undef f_0605EDAC
undefined4 f_0605E5E8(void);
void f_0605E794(void);
void f_0605EDAC(void);

ORIG(0x0605E5E8) undefined4 f_0605E5E8(void)
{
  u16 v;
  int iVar1;
  int off = 0x99;
  
  v = (u16)f_0605F988();
  if (v != 0) {
    iVar1 = x002_get_unit_record(0x80);
    asm volatile("" : "+r"(off));
    ((u8 *)iVar1)[off] = 0;
  }
  return 0;
}

ORIG(0x0605E794) void f_0605E794(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,060701B0=0,06070210=0,060701F8=0,060701BC=0,06070198=0,0607018C=0,0607024C=0,0607027C=0,06070294=0x060E0000,06070264=0,06070288=0,060700E4=0,06070000=0 --nargs 060701E0=2,06070150=1,060701B0=2,06070210=2,060701F8=2,060701BC=1,06070198=1,0607018C=3,0607024C=2,0607027C=4,06070294=0,06070264=2,06070288=0,060700E4=2,06070000=1 */
  /* the cutscene's calls are X022 exports (stubbed, argument counts real) so the grid runs the whole sequence; the camera object and actors answer a scratch address */
  s32 a;
  u16 *cam;

  ((volatile u32 *)0x06023AF0)[5] = 0x985;
  a = x022_camera_obj();
  *(u8 *)(a + 0x5d) = 0;
  x022_camera_set_speed(0xa0000, 0x50000);
  x022_camera_move(0x3d00000, -0xc50000, 0x3100000, 0);
  cam = (*(u16 *volatile *)0x0603CA80);
  cam[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *cam;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_turn_to(0, 0x4000);
  x022_actor_turn_to(1, -0x4000);
  x022_actor_turn_to(2, 0x4000);
  x022_actor_turn_to(3, -0x4000);
  x022_wait(6);
  x022_actor_turn_to(0, -0x4000);
  x022_actor_turn_to(1, 0x4000);
  x022_actor_turn_to(2, -0x4000);
  x022_actor_turn_to(3, 0x4000);
  x022_wait(6);
  x022_actor_turn_to(0, 0);
  x022_actor_turn_to(1, 0);
  x022_actor_turn_to(2, 0);
  x022_actor_turn_to(3, 0);
  x022_wait(0xa);
  x022_camera_move(0x3300000, -0xc70000, 0x4100000, 1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xd000;
  x022_camera_wait();
  x022_wait(0x20);
  x022_camera_move(0x3d00000, -0xc50000, 0x3100000, 1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x3000;
  x022_camera_wait();
  x022_wait(0xa);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  x022_wait(0xa);
  x022_say(2, 0x80);
  x022_wait(0xa);
  x022_camera_move(0x4900000, -0xc50000, 0x3d00000, 1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x3000;
  x022_camera_wait();
  x022_wait(0x20);
  x022_actor_boing(0x44, 2);
  x022_wait(0xa);
  x022_actor_turn_to(0x44, -0x5000);
  x022_wait(0xa);
  x022_say(0x44, 0x80);
  x022_wait(0xa);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xb000;
  x022_camera_wait();
  x022_wait(0x20);
  x022_actor_turn_toward(0, 1);
  x022_actor_turn_toward(1, 0);
  x022_wait(0xa);
  x022_actor_set_anim(0, 3);
  x022_actor_set_anim(1, 3);
  x022_actor_wait_anim(1);
  x022_actor_turn_to(0, -0x3000);
  x022_actor_turn_to(1, 0x3000);
  x022_wait(0xa);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x3000;
  x022_camera_wait();
  x022_wait(0x20);
  a = x022_actor_get(0x44);
  *(u8 *)(a + 0x62) = *(u8 *)(a + 0x62) & 0xfe;
  x022_actor_set_anim(0x44, 2);
  x022_actor_walk_to(0x44, 0x5100000, 0x4300000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44, 1);
  x022_wait(1);
  a = x022_actor_get(0x44);
  *(u8 *)(a + 0x62) = *(u8 *)(a + 0x62) | 1;
  x022_actor_turn_toward(0x44, 0x49);
  x022_wait(0xa);
  x022_say(0x44, 0x80);
  x022_wait(0xa);
  x022_camera_move(0x5900000, -0xc30000, 0x4300000, 1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x3000;
  x022_camera_wait();
  x022_wait(0xf);
  x022_actor_turn_to(0, 0x3000);
  x022_actor_boing(0x49, 2);
  x022_wait(0xa);
  x022_actor_turn_to(0x49, -0x4000);
  x022_wait(0xa);
  x022_actor_turn_to(0x46, -0x4000);
  x022_actor_turn_to(0x47, -0x4000);
  x022_actor_turn_to(0x48, -0x4000);
  x022_actor_turn_to(0x4a, -0x4000);
  x022_say(0x49, 0x80);
  x022_wait(0xa);
  x022_actor_walk_to(0x44, 0x4f00000, 0x4300000);
  x022_actor_turn_to(0x46, 0);
  x022_actor_turn_to(0x47, 0);
  x022_actor_turn_to(0x48, 0);
  x022_actor_turn_to(0x4a, 0);
  x022_actor_turn_to(0x49, 0);
  x022_wait(6);
  x022_actor_turn_to(0x46, -0x8000);
  x022_actor_turn_to(0x47, -0x8000);
  x022_actor_turn_to(0x48, -0x8000);
  x022_actor_turn_to(0x4a, -0x8000);
  x022_actor_turn_to(0x49, -0x8000);
  x022_wait(6);
  x022_actor_turn_to(0x46, -0x5000);
  x022_actor_turn_to(0x47, -0x5000);
  x022_actor_turn_to(0x48, -0x5000);
  x022_actor_turn_to(0x4a, -0x5000);
  x022_actor_turn_to(0x49, -0x5000);
  x022_wait(6);
  x022_wait(0xa);
  x022_actor_boing(0x46, 2);
  x022_actor_boing(0x47, 2);
  x022_actor_boing(0x48, 2);
  x022_actor_boing(0x4a, 2);
  x022_actor_boing(0x49, 2);
  x022_wait(0xa);
  x022_say(0x49, 0x80);
  x022_wait(0xa);
  x022_actor_turn_to(0x49, 0);
  x022_wait(6);
  x022_actor_boing(0x49, 2);
  x022_wait(0xa);
  x022_actor_turn_to(0x49, -0x8000);
  x022_wait(6);
  x022_actor_boing(0x49, 1);
  x022_wait(0xa);
  x022_actor_turn_to(0x49, -0x4000);
  x022_wait(0xa);
  x022_actor_boing(0x49, 1);
  x022_say(0x49, 0x80);
  x022_wait(0xa);
  x022_actor_turn_to(0x46, -4096);
  x022_actor_turn_to(0x47, -0x7000);
  x022_actor_turn_to(0x48, 0);
  x022_actor_turn_to(0x4a, -0x8000);
  x022_wait(0xa);
  x022_actor_set_anim(0x46, 2);
  x022_actor_walk_to(0x46, 0x5500000, 0x4900000);
  x022_actor_set_anim(0x47, 2);
  x022_actor_walk_to(0x47, 0x5500000, 0x3d00000);
  x022_actor_set_anim(0x48, 2);
  x022_actor_walk_to(0x48, 0x5700000, 0x4700000);
  x022_actor_set_anim(0x4a, 2);
  x022_actor_walk_to(0x4a, 0x5700000, 0x3f00000);
  x022_wait(0x14);
  x022_actor_turn_to(0x46, -0x4000);
  x022_actor_turn_to(0x47, -0x4000);
  x022_actor_turn_to(0x48, -0x4000);
  x022_actor_turn_to(0x4a, -0x4000);
  x022_wait(0xa);
  x022_actor_boing(0x48, 1);
  x022_actor_boing(0x4a, 1);
  x022_wait(0xa);
  x022_actor_boing(0x49, 1);
  x022_wait(0xa);
  x022_say(0x49, 0x80);
  x022_wait(0xa);
  x022_camera_move(0x4900000, -0xc50000, 0x3d00000, 1);
  x022_camera_wait();
  (*(u16 *volatile *)0x0603CA80)[1] = 0xb000;
  x022_wait(0x20);
  x022_actor_turn_to(0, 0x3000);
  x022_actor_turn_to(1, 0x3000);
  x022_actor_turn_to(2, 0x3000);
  x022_actor_turn_to(3, 0x3000);
  x022_camera_follow(0, 1);
  x022_camera_wait();
  x022_wait(0xa);
  x022_actor_boing(0, 2);
  x022_wait(0xa);
  x022_actor_boing(1, 1);
  x022_wait(0xa);
  x022_actor_turn_toward(1, 0);
  x022_wait(0xa);
  x022_say(1, 0x80);
  x022_wait(0xa);
  x022_actor_boing(2, 1);
  x022_wait(0xa);
  x022_actor_turn_to(2, 0x3000);
  x022_wait(0xa);
  x022_say(2, 0x80);
  x022_wait(0xa);
  x022_actor_boing(3, 1);
  x022_actor_turn_toward(3, 0);
  x022_wait(0xa);
  x022_say(3, 0x80);
  x022_wait(0xa);
  x022_actor_set_anim(0, 3);
  x022_actor_wait_anim(0);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_set_anim(1, 3);
  x022_actor_wait_anim(1);
  x022_say(1, 0x80);
  x022_wait(0xa);
}

ORIG(0x0605EDAC) void f_0605EDAC(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,06070168=0,060701B0=0,060701A4=0,0607015C=0,06070210=0,060701F8=0,060701BC=0,06070198=0,06070180=0,0607018C=0,0607024C=0,0607027C=0,06070294=0x060E0000,06070264=0,06070288=0,0607036C=0,06070378=0,060700E4=0,06070000=0 --nargs 02718428=2,060701E0=2,06070150=1,06070168=2,060701B0=2,060701A4=3,0607015C=3,06070210=2,060701F8=2,060701BC=1,06070198=1,06070180=1,0607018C=3,0607024C=2,0607027C=4,06070294=0,06070264=2,06070288=0,0607036C=1,06070378=0,060700E4=2,06070000=1 */
  /* the cutscene's calls are X022 exports (stubbed, argument counts real) so the grid runs the whole sequence; the camera object and actors answer a scratch address; the 02718428 call (a port function) reads two arguments, r6/r7 are leftovers of the preceding calls */
  volatile int i = 0;   /* the original's 4-byte frame: a halfword-wrapped counter kept in memory */
  s32 a;
  u16 *cam;

  x022_actor_set_pos(0x3d, 0x10000000, 0x10000000);
  x022_actor_set_pos(0x40, 0x10000000, 0x10000000);
  ((volatile u32 *)0x06023AF0)[5] = 0x991;
  a = x022_camera_obj();
  *(u8 *)(a + 0x5d) = 0;
  x022_camera_set_speed(0xe0000, 0x70000);
  x022_camera_move(0x5700000, -0xc60000, 0x4500000, 0);
  cam = (*(u16 *volatile *)0x0603CA80);
  cam[1] = 0xd000;
  *(*(u16 *volatile *)0x0603CA20) = *cam;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_actor_run_script(0x3e, 0x6060d04);
  x022_actor_turn_toward(0, 0x3f);
  s1st_sound_cmd(0xf0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0x15);
  x022_say(0x3f, 0x80);
  x022_wait(0xa);
  x022_actor_boing(1, 2);
  x022_actor_boing(2, 2);
  x022_actor_boing(3, 2);
  x022_wait(0xa);
  x022_actor_turn_toward(1, 0);
  x022_actor_turn_toward(2, 0);
  x022_actor_turn_toward(3, 0);
  x022_wait(0xa);
  x022_actor_boing(0, 1);
  x022_wait(0x14);
  x022_actor_set_anim(0, 4);
  x022_actor_wait_anim(0);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(1, 0x3f);
  x022_actor_turn_toward(2, 0x3f);
  x022_actor_turn_toward(3, 0x3f);
  x022_wait(0xa);
  x022_actor_turn_toward(3, 0x3f);
  x022_actor_turn_toward(2, 0x3f);
  x022_actor_boing(0x3f, 1);
  x022_wait(0xa);
  x022_actor_set_anim(1, 3);
  x022_actor_wait_anim(1);
  x022_say(1, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3f, 2);
  x022_wait(0xa);
  x022_say(0x3f, 0x80);
  x022_wait(0xa);
  x022_actor_set_anim(0, 3);
  x022_actor_wait_anim(0);
  x022_actor_boing(2, 1);
  x022_wait(0xa);
  x022_say(2, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(3, 0x3f);
  x022_wait(0xa);
  x022_actor_boing(3, 1);
  x022_wait(0xa);
  x022_say(3, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3f, 1);
  x022_wait(0xa);
  x022_say(0x3f, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(0, 1);
  x022_actor_turn_toward(1, 0);
  x022_wait(0xa);
  x022_actor_set_anim(0, 3);
  x022_actor_set_anim(1, 3);
  x022_actor_wait_anim(1);
  x022_actor_turn_toward(0, 0x3f);
  x022_actor_turn_toward(1, 0x3f);
  x022_wait(0xa);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3f, 1);
  x022_say(0x3f, 0x80);
  x022_wait(0xa);
  x022_actor_boing(1, 2);
  x022_wait(0xa);
  x022_actor_set_anim(1, 4);
  x022_actor_wait_anim(1);
  x022_wait(0xa);
  x022_say(1, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(0x3f, 1);
  x022_wait(0xa);
  x022_actor_set_pos(0x3f, 0x10000000, 0x10000000);
  x022_actor_set_pos(0x3d, 0x5700000, 0x4300000);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_actor_turn_to(0x3d, 0x4000);
  x022_wait(0xa);
  x022_actor_turn_toward(0, 1);
  x022_actor_turn_toward(1, 0);
  x022_actor_turn_toward(2, 3);
  x022_actor_turn_toward(3, 2);
  x022_wait(0xa);
  x022_actor_boing(0, 1);
  x022_actor_boing(1, 1);
  x022_actor_boing(2, 1);
  x022_actor_boing(3, 1);
  x022_wait(0xa);
  x022_actor_turn_toward(0, 0x3d);
  x022_actor_turn_toward(1, 0x3d);
  x022_actor_turn_toward(2, 0x3d);
  x022_actor_turn_toward(3, 0x3d);
  x022_wait(0xa);
  x022_actor_boing(0, 1);
  x022_actor_boing(1, 1);
  x022_actor_boing(2, 1);
  x022_actor_boing(3, 1);
  x022_actor_boing(0x3d, 1);
  x022_wait(0xa);
  x022_actor_turn_to(0x3d, 0x4000);
  x022_actor_boing(0x3d, 1);
  x022_wait(0xa);
  x022_actor_set_speed(0x3d, 0x20000, 0x10000);
  x022_actor_set_anim(0x3d, 2);
  x022_actor_walk_to(0x3d, 0x5900000, 0x4300000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d, 1);
  x022_wait(0xa);
  x022_actor_set_anim(0x3d, 2);
  x022_actor_walk_to(0x3d, 0x5b00000, 0x4300000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d, 1);
  s1st_sound_cmd(0xf0);
  x022_say(-1, 0x80);
  x022_wait(0xa);
  x022_actor_turn_to(0x3d, 0);
  x022_wait(6);
  x022_actor_turn_to(0x3d, -0x8000);
  x022_wait(6);
  x022_actor_turn_to(0x3d, -0x4000);
  x022_wait(0xa);
  s1st_sound_cmd(0x11);
  ((s32 (*)())0x060142A8)((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  x022_wait(0xa);
  x022_actor_boing(0x3d, 2);
  x022_wait(0xa);
  x022_say(-1, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3d, 2);
  x022_wait(0xa);
  x022_actor_turn_to(0x3d, 0);
  x022_wait(0xa);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  s1st_sound_cmd(0x213);
  x022_actor_set_pos(0x3e, 0x5b00000, 0x4500000);
  x022_actor_run_script(0x3e, 0x6060d44);
  x022_wait(0x3e);
  x022_camera_move(0x5500000, -0xc20000, 0x4300000, 1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  x022_camera_wait();
  x022_wait(0xa);
  x022_say(0x3e, 0x80);
  s1st_sound_cmd(0x21c);
  x022_flash(6);
  ((s32 (*)())0x603cab0)(0x30000, 3);
  s1st_sound_cmd(0x218);
  x022_flash_wait();
  ((s32 (*)())0x060142A8)((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  ((s32 (*)())0x2718428)(0x3d, 1);
  ((s32 (*)())0x603cab0)(0, 0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_boing(0x3d, 3);
  x022_wait(6);
  x022_actor_boing(0x3d, 1);
  ((s32 (*)())0x2718428)(0x3d, 0);
  x022_actor_set_anim(0, 2);
  x022_actor_walk_to(0, 0x5500000, 0x4500000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0, 1);
  x022_actor_turn_toward(0, 0x3d);
  x022_camera_follow(0x3e, 1);
  x022_camera_wait();
  x022_actor_boing(0x3e, 1);
  x022_wait(0xa);
  x022_actor_set_pos(0x3d, 0x10000000, 0x10000000);
  x022_actor_set_pos(0x40, 0x5b00000, 0x4300000);
  x022_say(0x3e, 0x80);
  x022_wait(0xa);
  x022_say(1, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3e, 1);
  x022_wait(0xa);
  x022_actor_turn_to(0x3e, -0x4000);
  x022_say(0x3e, 0x80);
  x022_wait(0xa);
  x022_actor_boing(2, 2);
  x022_wait(0xa);
  x022_say(2, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3e, 1);
  x022_wait(0xa);
  x022_say(0x3e, 0x80);
  x022_wait(0xa);
  x022_actor_turn_to(0x3e, 0x4000);
  x022_wait(0xa);
  x022_actor_walk_to(0x3e, 0x5d00000, 0x4500000);
  x022_wait(6);
  x022_actor_boing(0, 2);
  x022_wait(0xa);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x3e, 1);
  x022_wait(0xa);
  x022_say(0x3e, 0x80);
  x022_wait(0xa);
  x022_actor_turn_to(0x3e, -0x4000);
  x022_wait(0xa);
  x022_actor_boing(0x3e, 1);
  x022_wait(0xa);
  x022_say(0x3e, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0, 2);
  x022_actor_boing(1, 2);
  x022_actor_boing(2, 2);
  x022_actor_boing(3, 2);
  x022_wait(0xa);
  a = x022_actor_get(0x3e);
  *(u8 *)(a + 0x62) = *(u8 *)(a + 0x62) & 0xfe;
  (*(u16 *volatile *)0x0603CA80)[1] = 0x4000;
  x022_wait(0xa);
  x022_actor_walk_to(0x3e, 0x6300000, 0x4500000);
  x022_wait(0x14);
  x022_actor_run_script(0x3e, 0x6060d68);
  x022_actor_wait_script(0x3e);
  x022_camera_follow(0, 1);
  x022_actor_set_pos(0x3e, 0x10000000, 0x10000000);
  x022_camera_wait();
  s1st_sound_cmd(0xf0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0, 2);
  x022_actor_walk_to(0, 0x5900000, 0x4500000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0, 1);
  x022_actor_set_anim(1, 2);
  x022_actor_walk_to(1, 0x5700000, 0x4700000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1, 1);
  x022_actor_walk_to(2, 0x5300000, 0x4300000);
  x022_actor_wait_move(2);
  x022_actor_walk_to(3, 0x5300000, 0x4100000);
  x022_actor_wait_move(3);
  x022_actor_set_anim(0, 2);
  x022_actor_walk_to(0, 0x5900000, 0x4500000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0, 1);
  s1st_sound_cmd(0xf);
  x022_say(0x3d, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(0, 0x40);
  x022_actor_turn_toward(1, 0x40);
  x022_actor_turn_toward(2, 0x40);
  x022_actor_turn_toward(3, 0x3d);
  x022_wait(0xa);
  x022_camera_move(0x5700000, -0xc20000, 0x4500000, 1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xd000;
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_boing(0x40, 2);
  x022_wait(0xa);
  x022_say(0x40, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0, 2);
  x022_actor_boing(1, 2);
  x022_actor_boing(2, 2);
  x022_actor_boing(3, 2);
  x022_wait(0xa);
  x022_actor_boing(2, 2);
  x022_wait(0xa);
  x022_say(2, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x40, 1);
  x022_wait(0xa);
  x022_say(0x40, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0, 1);
  x022_wait(0x1e);
  x022_actor_set_anim(0, 3);
  x022_actor_wait_anim(0);
  x022_wait(0xa);
  x022_say(0, 0x80);
  x022_wait(0xa);
  x022_actor_boing(0x40, 1);
  x022_say(0x40, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(0, 1);
  x022_actor_turn_toward(1, 0);
  x022_wait(0xa);
  x022_actor_turn_toward(0, 0x40);
  x022_actor_turn_toward(1, 0x40);
  x022_wait(0xa);
  x022_actor_boing(0x40, 1);
  x022_wait(0xa);
  x022_say(0x40, 0x80);
  x022_wait(0xa);
  do {
    x022_actor_boing(0x40, 2);
    x022_actor_set_pos(0x40, 0x10000000, 0x10000000);
    x022_wait(2);
    x022_actor_set_pos(0x40, 0x5b00000, 0x4300000);
    x022_wait(2);
    i = (s16)(i + 1);
  } while (i < 10);
  x022_actor_set_pos(0x40, 0x10000000, 0x10000000);
  x022_wait(0x14);
  x022_actor_turn_toward(1, 0);
  x022_actor_turn_toward(2, 0);
  x022_actor_turn_toward(3, 0);
  x022_wait(0xa);
  x022_actor_boing(0, 2);
  x022_wait(0xa);
  x022_actor_boing(0, 2);
  x022_wait(0xa);
  x022_actor_turn_toward(2, 3);
  x022_actor_turn_toward(3, 2);
  x022_wait(0x14);
  x022_actor_turn_toward(2, 0);
  x022_actor_turn_toward(3, 0);
  x022_wait(0xa);
  x022_actor_boing(0, 2);
  x022_wait(0xa);
  x022_actor_boing(0, 2);
  x022_wait(0xa);
  x022_actor_boing(3, 1);
  x022_wait(0xa);
  x022_say(3, 0x80);
  x022_wait(0xa);
  x022_actor_set_anim(0, 4);
  x022_actor_wait_anim(0);
  x022_actor_boing(2, 1);
  x022_wait(0xa);
  x022_say(2, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(0, 2);
  x022_wait(0xa);
  x022_actor_turn_toward(2, 0);
  x022_wait(0xa);
  x022_actor_set_anim(0, 4);
  x022_actor_wait_anim(0);
  x022_actor_boing(1, 2);
  x022_wait(0xa);
  x022_actor_set_anim(1, 3);
  x022_actor_wait_anim(1);
  x022_say(1, 0x80);
  x022_wait(0xa);
  x022_actor_turn_toward(0, 1);
  x022_wait(0xa);
  x022_actor_set_anim(0, 3);
  x022_actor_wait_anim(0);
  x022_actor_set_anim(1, 3);
  x022_actor_wait_anim(1);
  x022_actor_turn_to(1, 0x4000);
  x022_wait(0xa);
  x022_actor_turn_to(0, 0x4000);
  x022_actor_turn_to(2, 0x4000);
  x022_actor_turn_to(3, 0x4000);
  x022_wait(0xa);
  x022_say(1, 0x80);
  x022_wait(0xa);
  x022_actor_walk_to(1, 0x5900000, 0x4500000);
  x022_actor_walk_to(2, 0x5900000, 0x4500000);
  x022_actor_walk_to(3, 0x5900000, 0x4500000);
  x022_wait(0x14);
  x022_actor_set_pos(1, 0x10000000, 0x10000000);
  x022_actor_set_pos(2, 0x10000000, 0x10000000);
  x022_actor_set_pos(3, 0x10000000, 0x10000000);
  x022_actor_set_anim(0, 2);
  x022_actor_walk_to(0, 0x5f00000, 0x4500000);
  x022_wait(0xf);
}

