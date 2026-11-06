/* X1MY_BAR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
void f_0605E080(int param_1);
void f_0605E098(void);
void f_0605E120(void);
void f_0605E2F8(void);
void f_0605E4D0(void);
void f_0605E6A8(void);
undefined4 f_0605E884(void);
int f_0605E8F0(void);
int f_06061E70(int param_1);

ORIG(0x0605E080) void f_0605E080(int param_1)
{
  undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())x003_msg_window)(param_1,0xa0,0x3c,1);
  return;
}

ORIG(0x0605E098) void f_0605E098(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x561);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x979;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x978;
  }
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x46,-0x6000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E120) void f_0605E120(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x561);
  if (iVar1 == 0) {
    f_0605E080(0x983);
  }
  else {
    iVar1 = x002_flag_test(0x681);
    if (iVar1 == 0) {
      f_0605E080(0x97a);
      x022_wait(10);
      f_06061E70(0xffffffff);
      iVar1 = x022_ask_yes_no(0,0);
      if (iVar1 == 0) {
        iVar1 = f_0605E8F0();
        if (iVar1 == 0) {
          f_06061E70(0xfffffff7);
          f_0605E080(0x983);
        }
        else {
          iVar1 = f_06061E70(0x5dc);
          if (iVar1 != 0) {
            f_0605E080(0x97b);
            x022_wait(10);
            iVar1 = x022_actor_get(0);
            if (iVar1 != 0) {
              x022_actor_walk_to(0x47,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
            }
            x022_actor_wait_move(0x47);
            x022_actor_set_pos(0x47,0x10000000,0x10000000);
            x002_flag_set(0x681);
            goto LAB_0605e2c0;
          }
          f_06061E70(0xfffffff7);
          f_0605E080(0x97c);
        }
      }
      else {
        f_06061E70(0xfffffff7);
        f_0605E080(0x97c);
      }
    }
    else {
      f_0605E080(0x97d);
      x022_wait(10);
      iVar1 = x022_ask_yes_no(0,-1);
      if (iVar1 == 0) {
        f_0605E080(0x97e);
        x022_wait(10);
        iVar1 = x022_ask_yes_no(0,-1);
        if (iVar1 == 0) {
          f_0605E080(0x97f);
          x022_wait(10);
          x002_flag_clear(0x681);
          f_06061E70(0xfffffd12);
          (*(volatile u32 *)0x06023B04) = 0x980;
          x022_say(-1,0x80);
          f_0605E080(0x981);
        }
        else {
          f_0605E080(0x982);
        }
      }
      else {
        f_0605E080(0x982);
      }
    }
  }
  x022_wait(10);
LAB_0605e2c0:
  x022_actor_turn_to(0x47,0x6000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2F8) void f_0605E2F8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x48,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x561);
  if (iVar1 == 0) {
    f_0605E080(0x98d);
  }
  else {
    iVar1 = x002_flag_test(0x682);
    if (iVar1 == 0) {
      f_0605E080(0x984);
      x022_wait(10);
      f_06061E70(0xffffffff);
      iVar1 = x022_ask_yes_no(0,-1);
      if (iVar1 == 0) {
        iVar1 = f_0605E8F0();
        if (iVar1 == 0) {
          f_06061E70(0xfffffff7);
          f_0605E080(0x98d);
        }
        else {
          iVar1 = f_06061E70(0x4b0);
          if (iVar1 != 0) {
            f_0605E080(0x985);
            x022_wait(10);
            iVar1 = x022_actor_get(0);
            if (iVar1 != 0) {
              x022_actor_walk_to(0x48,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
            }
            x022_actor_wait_move(0x48);
            x022_actor_set_pos(0x48,0x10000000,0x10000000);
            x002_flag_set(0x682);
            goto LAB_0605e498;
          }
          f_06061E70(0xfffffff7);
          f_0605E080(0x986);
        }
      }
      else {
        f_06061E70(0xfffffff7);
        f_0605E080(0x986);
      }
    }
    else {
      f_0605E080(0x987);
      x022_wait(10);
      iVar1 = x022_ask_yes_no(0,-1);
      if (iVar1 == 0) {
        f_0605E080(0x988);
        x022_wait(10);
        iVar1 = x022_ask_yes_no(0,-1);
        if (iVar1 == 0) {
          f_0605E080(0x989);
          x022_wait(10);
          x002_flag_clear(0x682);
          f_06061E70(0xfffffda8);
          (*(volatile u32 *)0x06023B04) = 0x98a;
          x022_say(-1,0x80);
          f_0605E080(0x98b);
        }
        else {
          f_0605E080(0x98c);
        }
      }
      else {
        f_0605E080(0x98c);
      }
    }
  }
  x022_wait(10);
LAB_0605e498:
  x022_actor_turn_to(0x48,0x6000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4D0) void f_0605E4D0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x49,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x561);
  if (iVar1 == 0) {
    f_0605E080(0x997);
  }
  else {
    iVar1 = x002_flag_test(0x680);
    if (iVar1 == 0) {
      f_0605E080(0x98e);
      x022_wait(10);
      f_06061E70(0xffffffff);
      iVar1 = x022_ask_yes_no(0,-1);
      if (iVar1 == 0) {
        iVar1 = f_0605E8F0();
        if (iVar1 == 0) {
          f_06061E70(0xfffffff7);
          f_0605E080(0x997);
        }
        else {
          iVar1 = f_06061E70(1000);
          if (iVar1 != 0) {
            f_0605E080(0x98f);
            x022_wait(10);
            iVar1 = x022_actor_get(0);
            if (iVar1 != 0) {
              x022_actor_walk_to(0x49,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
            }
            x022_actor_wait_move(0x49);
            x022_actor_set_pos(0x49,0x10000000,0x10000000);
            x002_flag_set(0x680);
            goto LAB_0605e670;
          }
          f_06061E70(0xfffffff7);
          f_0605E080(0x990);
        }
      }
      else {
        f_06061E70(0xfffffff7);
        f_0605E080(0x990);
      }
    }
    else {
      f_0605E080(0x991);
      x022_wait(10);
      iVar1 = x022_ask_yes_no(0,-1);
      if (iVar1 == 0) {
        f_0605E080(0x992);
        x022_wait(10);
        iVar1 = x022_ask_yes_no(0,-1);
        if (iVar1 == 0) {
          f_0605E080(0x993);
          x022_wait(10);
          x002_flag_clear(0x680);
          f_06061E70(0xfffffe0c);
          (*(volatile u32 *)0x06023B04) = 0x994;
          x022_say(-1,0x80);
          f_0605E080(0x995);
        }
        else {
          f_0605E080(0x996);
        }
      }
      else {
        f_0605E080(0x996);
      }
    }
  }
  x022_wait(10);
LAB_0605e670:
  x022_actor_turn_to(0x49,0x6000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6A8) void f_0605E6A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4a,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x561);
  if (iVar1 == 0) {
    f_0605E080(0x9a1);
  }
  else {
    iVar1 = x002_flag_test(0x683);
    if (iVar1 == 0) {
      f_0605E080(0x998);
      x022_wait(10);
      f_06061E70(0xffffffff);
      iVar1 = x022_ask_yes_no(0,-1);
      if (iVar1 == 0) {
        iVar1 = f_0605E8F0();
        if (iVar1 == 0) {
          f_06061E70(0xfffffff7);
          f_0605E080(0x9a1);
        }
        else {
          iVar1 = f_06061E70(1000);
          if (iVar1 != 0) {
            f_0605E080(0x999);
            x022_wait(10);
            iVar1 = x022_actor_get(0);
            if (iVar1 != 0) {
              x022_actor_walk_to(0x4a,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
            }
            x022_actor_wait_move(0x4a);
            x022_actor_set_pos(0x4a,0x10000000,0x10000000);
            x002_flag_set(0x683);
            goto LAB_0605e84c;
          }
          f_06061E70(0xfffffff7);
          f_0605E080(0x99a);
        }
      }
      else {
        f_06061E70(0xfffffff7);
        f_0605E080(0x99a);
      }
    }
    else {
      f_0605E080(0x99b);
      x022_wait(10);
      iVar1 = x022_ask_yes_no(0,-1);
      if (iVar1 == 0) {
        f_0605E080(0x99c);
        x022_wait(10);
        iVar1 = x022_ask_yes_no(0,-1);
        if (iVar1 == 0) {
          f_0605E080(0x99d);
          x022_wait(10);
          x002_flag_clear(0x683);
          f_06061E70(0xfffffe0c);
          (*(volatile u32 *)0x06023B04) = 0x99e;
          x022_say(-1,0x80);
          x022_wait(10);
          f_0605E080(0x99f);
        }
        else {
          f_0605E080(0x9a0);
        }
      }
      else {
        f_0605E080(0x9a0);
      }
    }
  }
  x022_wait(10);
LAB_0605e84c:
  x022_actor_turn_to(0x4a,0x6000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E884) undefined4 f_0605E884(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x561);
  if (iVar1 != 0) {
    x022_cutscene_start(0x6062208);
    x022_set_talk(0x606243c);
    x002_cutscene_end();
  }
  iVar1 = x022_actor_get(0x3d);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  iVar1 = x022_actor_get(0x46);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  return 0;
}

ORIG(0x0605E8F0) int f_0605E8F0(void)
{
  u32 pipe_frame[35];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int a0;
  
  iVar1 = (*(code *)0x2431270)(0,((undefined1 *)((u8 *)pipe_frame + 0x0)));
  a0 = -iVar1 + 0x14;
  iVar2 = x002_flag_test(0x680);
  if (iVar2 != 0) {
    a0 = -iVar1 + 0x13;
  }
  iVar1 = x002_flag_test(0x681);
  if (iVar1 != 0) {
    a0 = a0 + -1;
  }
  iVar1 = x002_flag_test(0x682);
  if (iVar1 != 0) {
    a0 = a0 + -1;
  }
  iVar1 = x002_flag_test(0x683);
  if (iVar1 != 0) {
    a0 = a0 + -1;
  }
  if (a0 < 0) {
    a0 = 0;
  }
  s1st_debug_print_dec(a0,0x13,0x13);
  return a0;
}

ORIG(0x06061E70) int f_06061E70(int param_1)
{
  s32 extraout_r0;
  int a0;
  int pipe_r0;
  int extraout_r0_00;
  
  if (param_1 < 1) {
    if (param_1 == -1) {
      a0 = x003_window_open_se(0x104,0x84,0x44,0x1f,0);
      (*(volatile u32 *)0x0606334C) = a0;
      *(undefined2 *)(a0 + 0x16) = 3;
      extraout_r0 = x003_window_clear(a0);
      x003_text_style_reset();
      x003_print_msg(0x35,(*(volatile u32 *)0x0606334C),0,0);
      x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x0606334C),-10,0xf);
      x003_print_msg(0x36,(*(volatile u32 *)0x0606334C),0x36,0xf);
      pipe_r0 = ((s32 (*)())s1st_wait_frames)(1);
      param_1 = pipe_r0;
    }
    else if (param_1 == -9) {
      x003_window_close_se((*(volatile u32 *)0x0606334C));
      param_1 = extraout_r0_00;
    }
    else if (param_1 < -9) {
      s1st_sound_cmd(0x108);
      *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) - param_1;
    }
  }
  else if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < param_1) {
    x003_window_close_se((*(volatile u32 *)0x0606334C));
    param_1 = 0;
  }
  else {
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) - param_1;
    s1st_sound_cmd(0x216);
    x003_window_clear((*(volatile u32 *)0x0606334C));
    x003_text_style_reset();
    x003_print_msg(0x35,(*(volatile u32 *)0x0606334C),0,0);
    x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x0606334C),-10,0xf);
    x003_print_msg(0x36,(*(volatile u32 *)0x0606334C),0x36,0xf);
    s1st_wait_frames(0x14);
    x003_window_close_se((*(volatile u32 *)0x0606334C));
    param_1 = 1;
  }
  return param_1;
}

