/* X1BTL125.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605E5B4 ((s32 (*)())FN(0x0605E5B4))
#define f_06060644 ((s32 (*)())FN(0x06060644))
#define f_060606A0 ((s32 (*)())FN(0x060606A0))
undefined1 f_0605E258(int param_1);
undefined4 f_0605E2C0(void);
undefined4 f_0605E3CC(void);
undefined4 f_0605E498(void);
undefined4 f_0605E4AC(void);
undefined4 f_0605EE18(void);
undefined1 f_0605EEBC(void);
undefined4 f_0605EF38(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
int f_0605F0A8(void);
undefined4 f_0605F0C0(void);
undefined4 f_0605F150(int param_1,int param_2,int param_3);

ORIG(0x0605E258) undefined1 f_0605E258(int param_1)
{
  word wVar2;
  int iVar1;
  int iVar3;
  
  if ((int)*(short *)(param_1 + 0x6a) << 0x10 < *(int *)(param_1 + 0x14)) {
    *(dword *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) - 0x40000;
    wVar2 = 0x8000;
  }
  else {
    iVar3 = *(int *)(param_1 + 0xc);
    iVar1 = (int)*(short *)(param_1 + 0x68) << 0x10;
    if (iVar1 <= iVar3) {
      if (iVar1 < iVar3) {
        *(dword *)(param_1 + 0xc) = iVar3 - 0x40000;
        *(word *)(param_1 + 8) = 0xc000;
        return 1;
      }
      return 0;
    }
    *(dword *)(param_1 + 0xc) = iVar3 + 0x40000;
    wVar2 = 0x4000;
  }
  *(word *)(param_1 + 8) = wVar2;
  return 1;
}

ORIG(0x0605E2C0) undefined4 f_0605E2C0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x559);
  if (iVar1 == 0) {
    x007_map_reset();
    x012_range_from_cost(0x6060894,0x2d0000);
    x022_cutscene_start(0x060607EC);
    f_0605E5B4();
    x002_flag_set(0x559);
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

ORIG(0x0605E3CC) undefined4 f_0605E3CC(void)
{
  s1st_debug_print(0x605e3bc,0,10);
  s1st_debug_print_dec
            ((int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c),0,0xb);
  f_06060644();
  f_060606A0();
  return 0;
}

ORIG(0x0605E498) undefined4 f_0605E498(void)
{
  x002_force_set(0x12,0);
  return 0;
}

ORIG(0x0605E4AC) undefined4 f_0605E4AC(void)
{
  x002_force_set(0x12,0);
  x002_force_nibble_set(0x48,0);
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x0605EE18) undefined4 f_0605EE18(void)
{
  u32 pipe_frame[45];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int a0;
  
  ((short *)((u8 *)pipe_frame + 0x94))[0] = 0;
  a0 = 3;
  do {
    iVar1 = x012_AI(a0,(int)((ushort *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x94)),0,0);
    if ((((short)iVar1 == 1) || (iVar1 = x002_flag_test(a0 + 0x200), iVar1 != 0)) &&
       (iVar1 = 0, 0 < ((short *)((u8 *)pipe_frame + 0x94))[0])) {
      do {
        if (((ushort *)((u8 *)pipe_frame + 0x0))[iVar1] < 2) {
          return 1;
        }
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x94))[0]);
    }
    a0 = (int)(short)((short)a0 + 1);
  } while (a0 < 6);
  return 0;
}

ORIG(0x0605EEBC) undefined1 f_0605EEBC(void)
{
  u32 pipe_frame[42];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  ((short *)((u8 *)pipe_frame + 0x94))[0] = 0;
  iVar1 = x012_AI(2,(int)((ushort *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x94)),0,0);
  if (((short)iVar1 != 1) && (iVar1 = x002_flag_test(0x202), iVar1 == 0)) {
    return 0;
  }
  iVar1 = 0;
  if (0 < ((short *)((u8 *)pipe_frame + 0x94))[0]) {
    do {
      if (1 < ((ushort *)((u8 *)pipe_frame + 0x0))[iVar1]) {
        return 1;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x94))[0]);
  }
  return 0;
}

ORIG(0x0605EF38) undefined4 f_0605EF38(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  int iVar1;
  short sVar2;
  int iVar3;
  bool bVar4;
  
  iVar3 = (int)param_1;
  switch(iVar3) {
  case 0x8a:
  case 0x8b:
    iVar1 = x012_e41(iVar3);
    if ((short)iVar1 != 0) {
      return 0;
    }
    sVar2 = f_0605EEBC();
    bVar4 = sVar2 == 1;
    if (!bVar4) {
LAB_0605efcc:
      *param_4 = 99;
      param_4[1] = 0;
      param_4[2] = 0;
      param_4[3] = 0;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      return 1;
    }
    break;
  case 0x8c:
  case 0x8d:
    iVar1 = x012_e41(iVar3);
    if ((short)iVar1 != 0) {
      return 0;
    }
    sVar2 = f_0605EE18();
    bVar4 = sVar2 == 1;
    if (!bVar4) {
      iVar3 = x002_get_unit_record(0x12);
      if (*(char *)(iVar3 + 0x98) == '\x01') {
        return 0;
      }
      if (4 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
        return 0;
      }
      goto LAB_0605efcc;
    }
    break;
  default:
    return 0;
  }
  x012_unit_set_trigger_mask(iVar3,((s32)(bVar4)));
  return 0;
}

ORIG(0x0605F0A8) int f_0605F0A8(void)
{
  int iVar1;
  
  iVar1 = x002_force_party_resize(0xb);
  return iVar1;
}

ORIG(0x0605F0C0) undefined4 f_0605F0C0(void)
{
  u32 pipe_frame[43];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  short sVar3;
  int iVar2;
  undefined1 uVar4;
  int iVar5;
  
  sVar3 = (*(code *)0x2431270)(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar5 = 0;
  if (0 < sVar3) {
    do {
      iVar2 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar5]);
      sVar1 = ((short *)((u8 *)pipe_frame + 0x0))[iVar5];
      if (sVar1 == 0) {
        uVar4 = 0x1f;
LAB_0605f108:
        *(undefined1 *)(iVar2 + 0x7c) = uVar4;
        *(undefined1 *)(iVar2 + 0x7e) = 0x29;
      }
      else {
        if (sVar1 == 1) {
          uVar4 = 0x20;
          goto LAB_0605f108;
        }
        *(undefined1 *)(iVar2 + 0x98) = 0;
      }
      iVar5 = (int)(short)((short)iVar5 + 1);
    } while (iVar5 < sVar3);
  }
  return 1;
}

ORIG(0x0605F150) undefined4 f_0605F150(int param_1,int param_2,int param_3)
{
  u32 pipe_frame[48];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  short sVar4;
  undefined2 *puVar3;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar7 = 0;
  (*(int *)((u8 *)pipe_frame + 0x94)) = param_3;
  iVar2 = x002_flag_test(0x114);
  if (iVar2 == 0) {
    x002_flag_clear(0x295);
  }
  iVar2 = x002_flag_test(0x290);
  if (iVar2 == 0) {
    iVar2 = x012_AI(8,0,0,0,0);
    if ((short)iVar2 == 1) {
      x002_flag_set(0x290);
    }
  }
  else {
    iVar6 = 0x291;
    iVar2 = x002_flag_test(0x291);
    if (((iVar2 != 0) || (iVar2 = x002_flag_test(0x114), iVar2 == 0)) ||
       (iVar2 = x002_flag_test(0x295), iVar2 != 0)) {
      iVar6 = 0x292;
      iVar2 = x002_flag_test(0x292);
      if (((iVar2 != 0) || (iVar2 = x002_flag_test(0x114), iVar2 == 0)) ||
         (iVar2 = x002_flag_test(0x295), iVar2 != 0)) {
        iVar6 = 0x293;
        iVar2 = x002_flag_test(0x293);
        if (((iVar2 != 0) || (iVar2 = x002_flag_test(0x114), iVar2 == 0)) ||
           (iVar2 = x002_flag_test(0x295), iVar2 != 0)) {
          iVar6 = 0x294;
          iVar2 = x002_flag_test(0x294);
          if (((iVar2 != 0) || (iVar2 = x002_flag_test(0x114), iVar2 == 0)) ||
             (iVar2 = x002_flag_test(0x295), iVar2 != 0)) {
            iVar2 = x002_flag_test(0x280);
            if (iVar2 != 0) {
              return 0;
            }
            iVar2 = x002_flag_test(0x114);
            if (iVar2 == 0) {
              return 0;
            }
            iVar2 = x002_flag_test(0x294);
            if (iVar2 == 0) {
              return 0;
            }
            iVar2 = x002_flag_test(0x295);
            if (iVar2 != 0) {
              return 0;
            }
            sVar4 = (*(code *)0x2431270)(1,((short *)((u8 *)pipe_frame + 0x0)));
            iVar2 = 0;
            iVar6 = 3;
            if (0 < sVar4) {
              do {
                iVar5 = (int)((short *)((u8 *)pipe_frame + 0x0))[iVar2];
                if ((iVar5 != 0) && (iVar5 != 1)) {
                  iVar5 = x002_get_unit_record(iVar5);
                  *(undefined1 *)(iVar5 + 0x98) = 1;
                  sVar1 = ((short *)((u8 *)pipe_frame + 0x0))[iVar2];
                  if (sVar1 == 2) {
                    *(char *)(iVar5 + 0x7c) = (char)(*(volatile s16 *)0x06061EB4);
                    puVar3 = (undefined2 *)0x6061eb6;
LAB_0605f322:
                    *(char *)(iVar5 + 0x7d) = (char)*puVar3;
                  }
                  else {
                    if (sVar1 == 3) {
                      puVar3 = (undefined2 *)0x6061eb2;
                      *(char *)(iVar5 + 0x7c) = (char)(*(volatile s16 *)0x06061EB0);
                      goto LAB_0605f322;
                    }
                    *(char *)(iVar5 + 0x7c) = (char)*(undefined2 *)(iVar6 * 4 + 0x6061eac);
                    *(char *)(iVar5 + 0x7d) = (char)(&(*(volatile s16 *)0x06061EAE))[iVar6 * 2];
                    iVar6 = (int)(short)((short)iVar6 + 1);
                  }
                  *(short *)(param_1 + iVar7 * 2) = ((short *)((u8 *)pipe_frame + 0x0))[iVar2];
                  iVar7 = (int)(short)((short)iVar7 + 1);
                }
                iVar2 = (int)(short)((short)iVar2 + 1);
              } while (iVar2 < sVar4);
            }
            x012_unit_place(0x12,param_2,(*(int *)((u8 *)pipe_frame + 0x94)),0);
            iVar2 = x002_get_unit_record(0x12);
            *(char *)(iVar2 + 0x7c) = (char)(*(volatile s16 *)0x06061EAC);
            *(char *)(iVar2 + 0x7d) = (char)(*(volatile s16 *)0x06061EAE);
            *(undefined2 *)(param_1 + iVar7 * 2) = 0x12;
            x002_flag_set(0x280);
            *(undefined2 *)(param_1 + (short)((short)iVar7 + 1) * 2) = 0xffff;
            return 1;
          }
        }
      }
    }
    x002_flag_set(iVar6);
    x002_flag_set(0x295);
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E4E0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E4E0) undefined4 f_0605E4E0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x281);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a2;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a3;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060154 ((s32 (*)())FN(0x06060154))
#define f_060601CC ((s32 (*)())FN(0x060601CC))
#define f_06060284 ((s32 (*)())FN(0x06060284))
#undef f_0605E5B4
undefined4 f_0605E540(void);
int f_0605E568(int param_1);
void f_0605E5B4(void);
void f_0605E750(void);
void f_0605E9F8(void);
void f_0605F028(int param_1);

ORIG(0x0605E540) undefined4 f_0605E540(void)
{
  x002_force_party_resize(0xb);
  f_0605F028(1);
  f_0605F028(2);
  f_0605F028(3);
  return 0;
}

ORIG(0x0605E568) int f_0605E568(int param_1)
{
  /* funcdiff: --stub 0605E750=0 */  /* the cutscene child is tested on its own; here only the call is compared */
  int one;

  if (param_1 != 1) {
    return 0;
  }
  x002_cutscene_begin();
  f_0605E750();
  x002_flag_set(0x280);
  x002_flag_set(0x281);
  x002_cutscene_end();
  asm volatile("mov #1,%0" : "=r"(one));   /* GCC would return the argument it knows is 1, kept in a saved register */
  return one;
}

ORIG(0x0605E5B4) void f_0605E5B4(void)
{
  /* funcdiff: --stub 060701E0=0,060701B0=0,06070210=0,060701F8=0,060701BC=0,0607027C=0,06070288=0,060700E4=0,06070000=0 --nargs 060701E0=2,060701B0=2,06070210=2,060701F8=2,060701BC=1,0607027C=4,06070288=0,060700E4=2,06070000=1 */  /* x022 exports stubbed; the cutscene runs whole, its calls are compared */
  (*(volatile u32 *)0x06023B04) = 0x985;
  {
    u32 cx = 0x3f00000, cz = 0x5700000;   /* a fresh literal load per call, as the original has */
    asm volatile("" : "+r"(cx), "+r"(cz));
    x022_camera_move(cx, -1, cz, 1);
  }
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  x022_actor_boing(1, 2);
  x022_wait(10);
  x022_say(1, 0x80);
  x022_wait(10);
  x022_actor_set_anim(0, 3);
  x022_actor_wait_anim(0);
  x022_actor_turn_toward(0, 62);
  x022_wait(10);
  x022_say(62, 0x80);
  x022_wait(10);
  x022_actor_boing(0, 2);
  x022_actor_boing(1, 2);
  x022_actor_boing(61, 2);
  x022_wait(10);
  x022_actor_turn_to(0, -0x8000);
  x022_wait(10);
  x022_camera_move(0x4100000, -1, 0x2300000, 1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x9000;
  x022_camera_wait();
  x022_actor_boing(62, 1);
  x022_wait(10);
  x022_say(62, 0x80);
  x022_wait(10);
  x022_actor_boing(62, 1);
  x022_wait(10);
  x022_say(62, 0x80);
  x022_wait(10);
  {
    u32 cx = 0x3f00000, cz = 0x5700000;   /* a fresh literal load per call, as the original has */
    asm volatile("" : "+r"(cx), "+r"(cz));
    x022_camera_move(cx, -1, cz, 1);
  }
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_camera_wait();
  x022_wait(10);
  x022_actor_boing(1, 1);
  x022_wait(10);
  x022_say(1, 0x80);
  x022_wait(10);
  x022_actor_set_anim(61, 3);
  x022_actor_wait_anim(61);
  x022_say(61, 0x80);
  x022_wait(10);
  x022_actor_turn_toward(61, 0);
  x022_wait(10);
  x022_say(61, 0x80);
  x022_wait(10);
}

ORIG(0x0605E750) void f_0605E750(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,06070168=0,060701B0=0,060701A4=0,06070210=0,0607024C=0,0607027C=0,06070288=0,060700E4=0,06070000=0 --nargs 060701E0=2,06070150=1,06070168=2,060701B0=2,060701A4=3,06070210=2,0607024C=2,0607027C=4,06070288=0,060700E4=2,06070000=1 */  /* x022 exports stubbed; the cutscene runs whole, its calls are compared */
  s32 n;
  s32 i;
  u32 a;
  u8 *o;
  u8 *r;

  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023B04) = 0x98c;
  x022_camera_move(0x3f00000, -1, 0x5700000, 1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_camera_wait();
  f_06060154(0xcd, 0x60627c8);
  f_06060154(0xce, 0x6062798);
  f_060601CC(0xce);
  f_06060284(0xcd, 0x10000000, 0x10000000);
  f_06060284(0xce, 0x10000000, 0x10000000);
  x022_wait(0x1e);
  s1st_sound_cmd(2);
  n = (*(code *)0x2431270)(1, 0x6062800);
  i = 0;
  if (0 < n) {
    do {
      a = (u32)((s16 *)0x6062800)[i];
      if (1 < a) {
        x022_actor_set_pos(a, 0x4000000, 0x5900000);
        o = (u8 *)x022_actor_get(a);
        r = (u8 *)x002_get_unit_record(a);
        *(u16 *)(o + 0x68) = r[0x7c] * 0x20 + 0x10;
        o = (u8 *)x022_actor_get(a);
        r = (u8 *)x002_get_unit_record(a);
        *(u16 *)(o + 0x6a) = r[0x7e] * 0x20 + 0x10;
        x022_actor_set_anim(a, 2);
        x022_actor_run_script(a, 0x606078c);
        x022_wait(0x14);
      }
      i = i + 1;
    } while (i < n);
  }
  x022_wait(0x1e);
  x022_actor_set_pos(0x12, 0x4000000, 0x5900000);
  o = (u8 *)x022_actor_get(0x12);
  r = (u8 *)x002_get_unit_record(0x12);
  *(u16 *)(o + 0x68) = r[0x7c] * 0x20 + 0x10;
  o = (u8 *)x022_actor_get(0x12);
  r = (u8 *)x002_get_unit_record(0x12);
  *(u16 *)(o + 0x6a) = r[0x7e] * 0x20 + 0x10;
  x022_actor_run_script(0x12, 0x606078c);
  x022_wait(0x14);
  x022_say(0x12, 0x80);
  x022_wait(10);
  x022_say(0x8ba, 0x80);
  x022_wait(10);
  x022_actor_boing(3, 2);
  x022_wait(10);
  x022_say(3, 0x80);
  x022_wait(10);
  x022_actor_boing(2, 2);
  x022_wait(10);
  x022_say(2, 0x80);
  x022_wait(10);
  x022_actor_boing(0x12, 1);
  x022_wait(10);
  x022_say(0x12, 0x80);
  x022_wait(10);
  (*(code *)0x27180e0)(0x12, 1);
  x002_play_scene_music();
  x022_wait(10);
  x022_actor_turn_to(0x80, 0);
  x022_camera_follow(0x80, 1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x9000;
  x022_camera_wait();
  x022_actor_boing(0x80, 2);
  x022_wait(10);
  x022_say(0x80, 0x80);
  x022_wait(10);
  x022_say(0x80, 0x80);
  x022_wait(10);
}

ORIG(0x0605E9F8) void f_0605E9F8(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,060701B0=0,060701A4=0,06070210=0,060701F8=0,060701BC=0,06070198=0,0607018C=0,0607027C=0,06070288=0,060700E4=0,06070000=0 --nargs 060701E0=2,06070150=1,060701B0=2,060701A4=3,06070210=2,060701F8=2,060701BC=1,06070198=1,0607018C=3,0607027C=4,06070288=0,060700E4=2,06070000=1 */  /* x022 exports stubbed; the cutscene runs whole, its calls are compared */
  s16 i;

  *((u8 *)x022_actor_get(0x3f) + 0x5c) = 0;
  *((u8 *)x022_actor_get(0x40) + 0x5c) = 0;
  (*(volatile u32 *)0x06023B04) = 0x993;
  x022_camera_move(0x3f00000, -1, 0x2900000, 1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x9000;
  x022_camera_wait();
  s1st_sound_cmd(0xf0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0xf);
  x022_actor_boing(0x3e, 2);
  x022_wait(10);
  x022_say(0x3e, 0x80);
  x022_wait(10);
  x022_actor_boing(0x12, 1);
  x022_wait(10);
  x022_actor_boing(1, 2);
  x022_wait(10);
  x022_say(1, 0x80);
  x022_wait(10);
  x022_actor_boing(0x3e, 1);
  x022_wait(10);
  x022_say(0x3e, 0x80);
  x022_wait(10);
  x022_actor_boing(0x3e, 2);
  x022_wait(10);
  x022_say(0x3e, 0x80);
  x022_wait(10);
  x022_actor_turn_toward(0, 0x3d);
  x022_actor_turn_toward(0x3d, 0);
  x022_wait(10);
  x022_actor_turn_toward(0, 0x3e);
  x022_actor_turn_toward(0x3d, 0x3e);
  x022_wait(10);
  x022_say(0x3d, 0x80);
  x022_wait(10);
  x022_actor_boing(0x3e, 1);
  x022_wait(10);
  x022_say(0x3e, 0x80);
  x022_wait(10);
  x022_actor_boing(0x3e, 2);
  x022_wait(10);
  x022_say(0x3e, 0x80);
  x022_wait(10);
  x022_actor_boing(0x3e, 3);
  x022_wait(10);
  x022_say(0x3e, 0x80);
  x022_wait(10);
  (*(code *)0x2718428)(0x3e, 1);
  for (i = 0; i <= 9; i++) {
    x022_actor_boing(0x3e, 2);
    x022_actor_set_pos(0x3e, 0x10000000, 0x10000000);
    x022_wait(2);
    x022_actor_set_pos(0x3e, 0x4000000, 0x2900000);
    x022_wait(2);
  }
  x022_actor_set_pos(0x3e, 0x10000000, 0x10000000);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  x022_wait(0x14);
  x022_actor_turn_toward(1, 0x12);
  x022_actor_turn_toward(0x12, 1);
  x022_actor_turn_toward(0, 0x3d);
  x022_actor_turn_toward(0x3d, 0);
  x022_wait(10);
  x022_actor_turn_to(0, -0x8000);
  x022_actor_turn_to(0x3d, 0x7000);
  x022_actor_turn_to(1, -0x7000);
  x022_actor_turn_to(0x12, -0x4000);
  x022_wait(10);
  x022_say(1, 0x80);
  x022_wait(10);
  x022_actor_boing(0x12, 1);
  x022_wait(10);
  x022_say(0x12, 0x80);
  x022_wait(10);
  x022_actor_boing(0x3d, 1);
  x022_actor_boing(1, 1);
  x022_actor_boing(0, 1);
  x022_wait(10);
  x022_actor_boing(0, 1);
  x022_wait(10);
  x022_say(0, 0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d, 0);
  x022_wait(10);
  x022_actor_set_anim(0x3d, 3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d, 0x80);
  x022_wait(10);
  x022_actor_boing(0, 2);
  x022_wait(10);
  x022_actor_set_anim(0x3d, 4);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d, 0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d, 0x12);
  x022_wait(10);
  x022_actor_turn_toward(0x12, 0x3d);
  x022_wait(10);
  x022_actor_boing(0x12, 1);
  x022_wait(10);
  x022_say(0x12, 0x80);
  x022_wait(10);
  x022_actor_set_pos(0x12, 0x10000000, 0x10000000);
  *((u8 *)x022_actor_get(0x3f) + 0x5c) = 1;
  x022_wait(0x20);
  s1st_sound_cmd(0x222);
  *((u8 *)x022_actor_get(0x40) + 0x5c) = 1;
  x022_actor_set_anim(0x40, 0);
  x022_wait(1);
  x022_actor_set_anim(0x40, 1);
  *((u8 *)x022_actor_get(0x3f) + 0x5c) = 0;
  x022_wait(5);
  x022_actor_wait_anim(0x40);
  *((u8 *)x022_actor_get(0x40) + 0x5c) = 0;
  x022_actor_set_anim(0x3d, 3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_to(0x3d, -0x8000);
  x022_say(0x3d, 0x80);
  x022_wait(10);
  x022_actor_boing(0, 1);
  x022_actor_boing(1, 1);
  x022_wait(10);
  x022_actor_set_anim(1, 2);
  x022_actor_walk_to(1, 0x4000000, 0x2d00000);
  x022_actor_set_anim(0x3d, 2);
  x022_actor_walk_to(0x3d, 0x4000000, 0x2d00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d, 1);
  x022_actor_set_anim(1, 2);
  x022_actor_walk_to(1, 0x4000000, 0x2d00000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1, 1);
  x022_actor_set_pos(1, 0x10000000, 0x10000000);
  x022_actor_set_pos(0x3d, 0x10000000, 0x10000000);
}

ORIG(0x0605F028) void f_0605F028(int param_1)
{
  s16 buf[72];
  int a0;
  int n;
  int i;
  int found;
  int iVar3;

  a0 = (s16)param_1;
  n = (s16)(*(code *)0x2431270)(1, buf);
  found = 0;
  i = 0;
  if (0 < n) {
    do {
      if (buf[i] == a0) {
        found = 1;
      }
      i = (s16)(i + 1);
    } while (i < n);
  }
  if (!found) {
    x002_force_bench(buf[n - 1]);
    x002_force_unbench((s16)a0);
  }
  iVar3 = x002_get_unit_record((s16)a0);
  *(u16 *)(iVar3 + 0x82) = *(u16 *)(iVar3 + 0x10);
}

