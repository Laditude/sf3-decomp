/* X1MARO_H.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F4C8 ((s32 (*)())FN(0x0605F4C8))
#define f_06060638 ((s32 (*)())FN(0x06060638))
#define f_060607C0 ((s32 (*)())FN(0x060607C0))
void f_0605E07C(void);
void f_0605E128(void);
void f_0605E1D4(void);
void f_0605E280(void);
void f_0605E32C(void);
void f_0605E3D8(void);
void f_0605E4A8(void);
void f_0605E6AC(void);
void f_0605E758(void);
void f_0605E804(void);
void f_0605E8B0(void);
void f_0605E95C(void);
void f_0605EA14(void);
void f_0605EAC0(void);
void f_0605EB6C(void);
void f_0605ECC4(void);
int f_0605ED70(void);
void f_0605EDD8(void);
undefined4 f_0605EECC(void);
void f_0605EF7C(void);
void f_0605F084(void);
int f_0605F610(int param_1,int param_2);

ORIG(0x0605E07C) void f_0605E07C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x984;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x561), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x996;
      }
      else {
        iVar1 = x002_flag_test(0x561);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9a8;
        }
      }
    }
  }
  x022_actor_turn_toward(0x3d,0);
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E128) void f_0605E128(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x985;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x997;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9a9;
        }
      }
    }
  }
  x022_actor_turn_toward(1,0);
  x022_say(1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1D4) void f_0605E1D4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x986;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x998;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9aa;
        }
      }
    }
  }
  x022_actor_turn_toward(2,0);
  x022_say(2,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E280) void f_0605E280(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x976;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x987;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x999;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9ab;
        }
      }
    }
  }
  x022_actor_turn_toward(3,0);
  x022_say(3,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E32C) void f_0605E32C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x988;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x99a;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9ac;
        }
      }
    }
  }
  x022_actor_turn_toward(4,0);
  x022_say(4,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3D8) void f_0605E3D8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x978;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x989;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x99b;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x561), iVar1 == 0)) {
          (*(volatile u32 *)0x06023B04) = 0x9bf;
        }
        else {
          iVar1 = x002_flag_test(0x561);
          if (iVar1 == 1) {
            (*(volatile u32 *)0x06023B04) = 0x9ad;
          }
        }
      }
    }
  }
  x022_actor_turn_toward(5,0);
  x022_say(5,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4A8) void f_0605E4A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x979;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x98a;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x99c;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9ae;
        }
      }
    }
  }
  x022_actor_turn_toward(6,0);
  x022_say(6,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6AC) void f_0605E6AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97c;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x98d;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x99f;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b1;
        }
      }
    }
  }
  x022_actor_turn_toward(10,0);
  x022_say(10,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E758) void f_0605E758(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x98e;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x9a0;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b2;
        }
      }
    }
  }
  x022_actor_turn_toward(0xb,0);
  x022_say(0xb,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E804) void f_0605E804(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97e;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x98f;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x9a1;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b3;
        }
      }
    }
  }
  x022_actor_turn_toward(0xc,0);
  x022_say(0xc,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8B0) void f_0605E8B0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97f;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x990;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x9a2;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b4;
        }
      }
    }
  }
  x022_actor_turn_toward(0xd,0);
  x022_say(0xd,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E95C) void f_0605E95C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060638(0xffffffff);
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x980;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x991;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x9a3;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b5;
        }
      }
    }
  }
  x022_actor_turn_toward(0xe,0);
  x022_say(0xe,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA14) void f_0605EA14(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x981;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x992;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x9a4;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b6;
        }
      }
    }
  }
  x022_actor_turn_toward(0xf,0);
  x022_say(0xf,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAC0) void f_0605EAC0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x982;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x993;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x9a5;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b7;
        }
      }
    }
  }
  x022_actor_turn_toward(0x10,0);
  x022_say(0x10,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB6C) void f_0605EB6C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x983;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x994;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x9a6;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b8;
        }
      }
    }
  }
  x022_actor_turn_toward(0x11,0);
  x022_say(0x11,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECC4) void f_0605ECC4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x985;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x996;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x9a8;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9ba;
        }
      }
    }
  }
  x022_actor_turn_toward(0x13,0);
  x022_say(0x13,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED70) int f_0605ED70(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x9bb;
  x022_actor_turn_toward(0x3e,0);
  s1st_sound_cmd(0x243);
  x022_say(0x3e,0x80);
  x022_wait(5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EDD8) void f_0605EDD8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  iVar1 = f_0605F610(0x3d,0x9c7);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x399);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x973;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x984;
      }
      else {
        iVar1 = x002_flag_test(0x39a);
        if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
          (*(volatile u32 *)0x06023B04) = 0x996;
        }
        else {
          iVar1 = x002_flag_test(0x39b);
          if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x561), iVar1 == 0)) {
            (*(volatile u32 *)0x06023B04) = 0x9be;
          }
          else {
            iVar1 = x002_flag_test(0x561);
            if (iVar1 == 1) {
              (*(volatile u32 *)0x06023B04) = 0x9a8;
            }
          }
        }
      }
    }
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605EECC) undefined4 f_0605EECC(void)
{
  int iVar1;
  uint uVar2;
  
  f_0605F4C8(0x6060b00);
  s1st_debug_print(0x605eebc,0,10);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x556);
  if (iVar1 == 0) {
    s1st_debug_print(0x605eec4,0,10);
    f_0605EF7C();
    f_0605F084();
    x002_flag_set(0x556);
  }
  uVar2 = x002_force_nibble_get(0x38);
  if ((uVar2 & 7) != 0) {
    x022_actor_set_anim(0xe,2);
    x022_actor_run_script(0xe,0x6060a20);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EF7C) void f_0605EF7C(void)
{
  uint uVar1;
  
  uVar1 = x002_force_nibble_get(0x10);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(4,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x14);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(5,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x18);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(6,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x20);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(8,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x28);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(10,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x2c);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(0xb,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x30);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(0xc,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x34);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(0xd,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x38);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(0xe,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x3c);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(0xf,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x40);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(0x10,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0x44);
  if ((uVar1 & 7) == 1) {
    x022_actor_set_pos(0x11,0x10000000,0x10000000);
  }
  return;
}

ORIG(0x0605F084) void f_0605F084(void)
{
  undefined2 *puVar1;
  word *pwVar2;
  
  s1st_sound_cmd(0x26);
  x022_actor_set_pos(0,0x4d00000,0x2b00000);
  x022_actor_set_pos(3,0x4f00000,0x2f00000);
  x022_actor_set_pos(0x3d,0x4b00000,0x3100000);
  x022_actor_set_pos(9,0x4f00000,0x3100000);
  x022_actor_turn_to(3,-0x4000);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(9,-0x8000);
  x022_actor_turn_to(0,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  /* (17 Dec 2026, sycl2) the Synchronology (SYC8 "A)": the games' own start cards after its chapter 4 left out, until its
   * order has chapters after 4): no S1 "Chapter 6" card here */
  if (!bank_sync_on()) f_060607C0(6,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(*(u16 *volatile *)0x0603CA20) = *(*(s16 *volatile *)0x0603CA80);
  pwVar2 = (*(s16 *volatile *)0x0603CA80) + 1;
  (*(u16 *volatile *)0x0603CA20)[1] = *pwVar2;
  *pwVar2 = 0x7000;
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_wait(10);
  x022_actor_turn_toward(2,3);
  x022_wait(10);
  x022_say(2,0x80);
  x022_wait(10);
  x022_actor_turn_toward(3,2);
  x022_wait(10);
  x022_actor_boing(3,1);
  x022_wait(10);
  x022_say(3,0x80);
  x022_wait(10);
  x022_actor_boing(9,1);
  x022_wait(10);
  x022_say(9,0x80);
  x022_wait(10);
  x022_actor_boing(2,2);
  x022_wait(10);
  x022_say(2,0x80);
  x022_wait(10);
  x022_actor_boing(2,1);
  x022_actor_boing(3,1);
  x022_actor_boing(9,1);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,1);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(2,3);
  x022_actor_turn_toward(3,2);
  x022_wait(10);
  x022_actor_boing(2,1);
  x022_actor_boing(3,1);
  x022_wait(10);
  x022_actor_turn_toward(2,0x3d);
  x022_actor_turn_toward(3,0x3d);
  x022_wait(10);
  x022_say(3,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,3);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_hop(2,1);
  x022_wait(10);
  x022_actor_hop(2,1);
  x022_wait(10);
  x022_actor_boing(2,2);
  x022_wait(10);
  x022_say(2,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,2);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_boing(9,2);
  x022_wait(10);
  x022_say(9,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,9);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_actor_boing(0,1);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,1);
  x022_wait(10);
  x022_actor_set_anim(10,3);
  x022_actor_wait_anim(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4700000,0x3100000);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4700000,0x2900000);
  x022_actor_walk_to(1,0x4d00000,0x2b00000);
  x022_actor_wait_move(1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4d00000,0x2b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  return;
}

ORIG(0x0605F610) int f_0605F610(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s1_file_load_wait(0x15f,0x6078000);
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  iVar1 = 10;
  s1st_debug_print(0x605f608,10,0xf);
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x9c0);
      break;
    case 2:
      bank_s1_zero(param_2 + 6,0x9c0);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s1_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E554(void);
void f_0605E600(void);
void f_0605EC18(void);

ORIG(0x0605E554) void f_0605E554(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,060701F8=0,060700E4=0 --nargs 060701F8=2,060700E4=2 */
  /* cutscene begin/end and the two actor calls stubbed: the sequence waits on the scene; flag reads and the text-id store are compared */
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97a;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x98b;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x99d;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9af;
        }
      }
    }
  }
  x022_actor_turn_toward(8,0);
  x022_say(8,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E600) void f_0605E600(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,060701F8=0,060700E4=0 --nargs 060701F8=2,060700E4=2 */
  /* cutscene begin/end and the two actor calls stubbed: the sequence waits on the scene; flag reads and the text-id store are compared */
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97b;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x98c;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x99e;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b0;
        }
      }
    }
  }
  x022_actor_turn_toward(9,0);
  x022_say(9,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC18) void f_0605EC18(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,060701F8=0,060700E4=0 --nargs 060701F8=2,060700E4=2 */
  /* cutscene begin/end and the two actor calls stubbed: the sequence waits on the scene; flag reads and the text-id store are compared */
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x984;
  }
  else {
    iVar1 = x002_flag_test(0x39a);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x995;
    }
    else {
      iVar1 = x002_flag_test(0x39a);
      if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x39b), iVar1 == 0)) {
        (*(volatile u32 *)0x06023B04) = 0x9a7;
      }
      else {
        iVar1 = x002_flag_test(0x39b);
        if (iVar1 == 1) {
          (*(volatile u32 *)0x06023B04) = 0x9b9;
        }
      }
    }
  }
  x022_actor_turn_toward(0x12,0);
  x022_say(0x12,0x80);
  x002_cutscene_end();
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0606073C) void sc_card_stile_draw(void)
{
    s1st_05544(0x060616C4, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060764) void sc_card_end_draw(void)
{
    s1st_05544(0x060616E4, MEM32(0x06023A18) + 0xA0000);
}
