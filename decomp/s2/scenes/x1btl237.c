/* X1BTL237.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_170DC ((s32 (*)())FN1ST(0x060170DC))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define f_0605E9D0 ((s32 (*)())FN(0x0605E9D0))
#define f_0605EC3C ((s32 (*)())FN(0x0605EC3C))
#define f_0605FC6C ((s32 (*)())FN(0x0605FC6C))
#define f_0605FD04 ((s32 (*)())FN(0x0605FD04))
#define f_0606262C ((s32 (*)())FN(0x0606262C))
undefined4 f_0605E22C(void);
void f_0605E35C(undefined4 param_1,int param_2,int param_3,int param_4);
undefined4 f_0605E778(void);
void f_0605E7B0(void);
void f_0605EA2C(void);
undefined4 f_06060EF4(void);
bool f_06060F44(void);
undefined4 f_06060FB4(void);

ORIG(0x0605E22C) undefined4 f_0605E22C(void)
{
  char cVar1;
  int iVar2;
  uint uVar3;
  int a0;
  int iVar4;
  
  iVar4 = 0;
  f_0606262C();
  a0 = 0x80;
  do {
    iVar2 = x002_get_unit_record(a0);
    if (((*(byte *)(iVar2 + 0x98) != 0) && (*(byte *)(iVar2 + 0x98) < 0x80)) &&
       (0 < *(short *)(iVar2 + 0x82))) {
      cVar1 = *(char *)(iVar2 + 0x97);
      if ((((cVar1 != '\0') && (cVar1 != '\x03')) &&
          ((cVar1 != '\a' && ((cVar1 != '\b' && (cVar1 != '\t')))))) &&
         (uVar3 = x012_unit_slot_flags(a0), (uVar3 & 0x40) == 0)) {
        iVar4 = iVar4 + 1;
      }
    }
    a0 = a0 + 1;
  } while (a0 < 0xbc);
  if (iVar4 == 0) {
    x002_prefetch_exit(1);
  }
  return 0;
}

ORIG(0x0605E35C) void f_0605E35C(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  dword dVar3;
  int a2;
  dword a2_00;
  undefined2 *a3;
  int a3_00;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x012_unit_path_to(0x14,param_2,param_3,param_4);
  iVar2 = 1;
  x002_prefetch_exit(1);
  iVar2 = x012_occ_build(iVar2,param_2);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x012_ai_return_home_ex(0x1100000,0,0x2d00000,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar3 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e,iVar2,dVar3,(int)a3);
  x012_ai_follow_order(0x30000,0x18000,dVar3,(int)a3);
  a3_00 = 1;
  a2 = (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10;
  x012_ai_return_home_ex
            ((int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,0,a2,1,in_pr,unaff_r14
            );
  iVar2 = 200;
  x012_cell_taken(0,200,a2,a3_00);
  x012_cost_fill(0x32,iVar2,a2,a3_00);
  s1st_sound_cmd(0x25a);
  (*(volatile u32 *)0x06023AF4) = 10;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),10);
  s1st_fade_wait();
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x32,iVar2,a2,a3_00);
  s1st_sound_cmd(0x25a);
  s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x32,iVar2,a2,a3_00);
  s1st_sound_cmd(0x25a);
  s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x32,iVar2,a2,a3_00);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),0x1e);
  s1st_fade_wait();
  x012_ai_strategy_magic(0x14,0,a2,a3_00);
  f_0605E7B0();
  s1st_sound_cmd(0x25c);
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x28,iVar2,a2,a3_00);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14,iVar2);
  x012_cost_fill(0x14,iVar2,a2,a3_00);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_cost_fill(10,iVar2,a2,a3_00);
  x012_unit_path_to_partial(0x14,0x20000,0x10000,a3_00);
  x012_e36(0x14,2);
  dVar3 = 0x1f00000;
  x012_AI(0x14,0x1100000,0x1f00000,a3_00);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  s1st_sound_cmd(0x24b);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),0x1e);
  s1st_fade_wait();
  s1st_sound_cmd(0xfb);
  s1st_task_remove(FN(0x0605E918));
  s1st_task_remove(FN(0x0605EA2C));
  iVar2 = f_0605FC6C(0xca);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  iVar2 = f_0605FC6C(0xc9);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  s1st_sound_cmd(0x25a);
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x14,iVar2,dVar3,a3_00);
  iVar2 = 0x3c;
  x012_cell_taken(0xa0000,0x3c,dVar3,a3_00);
  x012_cost_fill(0x3c,iVar2,dVar3,a3_00);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14,iVar2);
  x012_cost_fill(10,iVar2,dVar3,a3_00);
  x012_e36(0x14,2);
  a2_00 = 0x2100000;
  x012_AI(0x14,0x1100000,0x2100000,a3_00);
  x012_unit_slot_flags(0x14);
  iVar2 = 1;
  x012_e36(0x14,1);
  x012_cost_fill(10,iVar2,a2_00,a3_00);
  dVar3 = 0x6062ab8;
  f_0605FD04(0xca, 0x6062ab8);
  x012_ai_return_home(0xca,dVar3,a2_00,a3_00);
  iVar1 = 0;
  iVar2 = x012_mark_weapon_range(0xf5,0,a2_00,a3_00);
  if (iVar2 == -1) {
    (*(volatile u32 *)0x06023B04) = 0x993;
    iVar1 = 0x80;
    x012_e19(-1,0x80,a2_00,a3_00);
    s1st_sound_cmd(0x108);
    x012_e19(-1,0x80,a2_00,a3_00);
    x002_depot_add(0xf5);
  }
  x012_cost_fill(0x1e,iVar1,a2_00,a3_00);
  iVar2 = -0x8000;
  x012_unit_slot_param(0x14,-0x8000);
  x012_cost_fill(0x14,iVar2,a2_00,a3_00);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x14, 0x2);
  x012_cost_fill(10,iVar2,a2_00,a3_00);
  iVar2 = 2;
  x012_ai_approach_attack(0x14,2,a2_00,a3_00);
  s1st_sound_cmd(0x22e);
  x012_cost_fill(0x1e,iVar2,a2_00,a3_00);
  x012_e36(0x14,2);
  x012_AI(0x14,0x1100000,0x1300000,a3_00);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E778) undefined4 f_0605E778(void)
{
  int iVar1;
  
  iVar1 = f_0605FC6C(0xca);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_0605FC6C(0xc9);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  return 0;
}

ORIG(0x0605E7B0) void f_0605E7B0(void)
{
  s1st_decompress(0x60650b8,0x2a5100);
  (*(volatile u32 *)0x06065C68) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06065C60) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06065C68),0x30,0x30,1,0x2a5100,0);
  s1st_decompress(0x60653b4,0x2a1100);
  (*(volatile u32 *)0x06065C20) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06065C64) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06065C20),0x20,0x20,1,0x2a1100,0);
  (*(volatile u32 *)0x06065C24) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06065C64) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06065C24),0x20,0x20,1,0x2a1900,0);
  (*(volatile u32 *)0x06065C28) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06065C64) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06065C28),0x20,0x20,1,0x2a2100,0);
  (*(volatile u32 *)0x06065C2C) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06065C64) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06065C2C),0x20,0x20,1,0x2a2900,0);
  (*(volatile u16 *)0x06062B76) = (undefined2)(*(volatile u32 *)0x06065C68);
  (*(volatile u16 *)0x06062C52) = (undefined2)(*(volatile u32 *)0x06065C20);
  (*(volatile u16 *)0x06062C5E) = (undefined2)(*(volatile u32 *)0x06065C24);
  (*(volatile u16 *)0x06062C6A) = (undefined2)(*(volatile u32 *)0x06065C28);
  (*(volatile u16 *)0x06062C76) = (undefined2)(*(volatile u32 *)0x06065C2C);
  (*(volatile u8 *)0x06065C1A) = 0;
  (*(volatile u8 *)0x06065C1B) = 0;
  f_0605EC3C();
  s1st_task_add(FN(0x0605E918),0x100);
  f_0605E9D0();
  return;
}

/* the victory cutscene's frame task (priority 0x100, added by 0x0605E9D0 and removed by 0x0605E35C, both with X022 in): the
 * six lights drawn around Medion at his height. 17 Nov 2026: the port read its slot-26 call as X012's (retarget.py had
 * no state for a task); it is S2's X022 slot 26, the actor getter, S3's slot 28. S3's X022 slot 26 is say_at, which
 * loads the portrait and waits frames from inside the frame's task pass: the task ran again in every wait, the
 * draw-job queue overflowed and Definitive S2 crashed after winning battle 77 (docs/ENGINE_NOTES.md) */
ORIG(0x0605EA2C) void f_0605EA2C(void)
{
  int iVar1;
  short sVar2;
  int *piVar3;
  int iVar4;

  (*(volatile u32 *)0x06065AD4) = 0x1100000;
  iVar1 = x022_actor_get(0x14);
  (*(volatile u32 *)0x06065AD8) = *(int *)(iVar1 + 0x10);
  sVar2 = 0;
  (*(volatile u32 *)0x06065ADC) = 0x2100000;
  (*(volatile s16 *)0x06065AD0) = 0;
  (*(volatile s16 *)0x06065ACC) = 0;
  (*(volatile u32 *)0x06065AEC) = 0x10000;
  (*(volatile u32 *)0x06065AE8) = 0x10000;
  (*(volatile u32 *)0x06065AE4) = 0x10000;
  iVar1 = 0;
  do {
    piVar3 = (int *)(iVar1 + 0x6065af4);
    iVar1 = *piVar3;
    if (iVar1 < 1) {
      *piVar3 = iVar1 + 0x40000;
    }
    else {
      *piVar3 = iVar1 - 0x40000;
    }
    iVar4 = sVar2 * 0xc;
    iVar1 = *(int *)(iVar4 + 0x6065afc);
    if (iVar1 < 1) {
      *(dword *)(iVar4 + 0x6065afc) = iVar1 + 0x40000;
      iVar4 = sVar2 * 0xc;
    }
    else {
      *(dword *)(iVar4 + 0x6065afc) = iVar1 - 0x40000;
    }
    if (*(int *)(iVar4 + 0x6065af8) < 0) {
      *(dword *)(iVar4 + 0x6065af8) = *(int *)(iVar4 + 0x6065af8) + 0x40000;
    }
    else {
      *(int *)(iVar4 + 0x6065af4) = *(int *)(iVar4 + 0x6062c94) << 0x10;
      *(int *)(iVar4 + 0x6065af8) = *(int *)((int)&(*(volatile u32 *)0x06062C98) + iVar4) << 0x10;
      *(int *)(iVar4 + 0x6065afc) = *(int *)((int)&(*(volatile u32 *)0x06062C9C) + iVar4) << 0x10;
    }
    sVar2 = sVar2 + 1;
    iVar1 = sVar2 * 0xc;
  } while (sVar2 < 6);
  s1st_15620();
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_slTranslate((*(volatile u32 *)0x06065AD4),(*(volatile u32 *)0x06065AD8),(*(volatile u32 *)0x06065ADC));
  s1st_09B54((int)(*(volatile s16 *)0x06065AD0));
  s1st_09ADC((s16)((int)(short)((*(volatile s16 *)0x06065ACE) + (short)iVar1)));
  s1st_09A64((int)(*(volatile s16 *)0x06065ACC));
  s1st_slScale((*(volatile u32 *)0x06065AE4),(*(volatile u32 *)0x06065AE8),(*(volatile u32 *)0x06065AEC));
  s1st_15620();
  s1st_slScale(0x18000,0x18000,0x18000);
  sVar2 = 0;
  s1st_170DC(0x6062c80);
  s1st_170DC(0x6062b80);
  s1st_15650();
  do {
    s1st_15620();
    iVar1 = sVar2 * 0xc;
    s1st_slTranslate(*(int *)(iVar1 + 0x6065af4),*(int *)(iVar1 + 0x6065af8),
                     *(int *)(iVar1 + 0x6065afc));
    s1st_slScale((*(volatile u32 *)0x06065AE4),(*(volatile u32 *)0x06065AE8),(*(volatile u32 *)0x06065AEC));
    s1st_170DC(0x6062c80);
    s1st_170DC(0x6062b80);
    s1st_15650();
    sVar2 = sVar2 + 1;
  } while (sVar2 < 6);
  s1st_15650();
  return;
}

ORIG(0x06060EF4) undefined4 f_06060EF4(void)
{
  return 0;
}

ORIG(0x06060F44) bool f_06060F44(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x81;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    *(undefined1 *)(iVar1 + 6) = 0xff;
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0x85);
  iVar2 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    *(char *)(iVar1 + 0x13) = *(char *)(iVar1 + 0x13) + '\n';
    x002_unit_recalc(iVar2);
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (0x84 >= iVar2);
  return 0x84 < iVar2;
}

ORIG(0x06060FB4) undefined4 f_06060FB4(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x81;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    *(undefined1 *)(iVar1 + 0x47) = 0;
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0x84);
  iVar2 = 0x81;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if ((*(char *)(iVar1 + 6) == -1) && (*(short *)(iVar1 + 0x82) < 1)) {
      *(char *)(iVar1 + 6) = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f);
    }
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0x85);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E2E0 ((s32 (*)())FN(0x0605E2E0))
bool f_0605E2B8(void);

ORIG(0x0605E2B8) bool f_0605E2B8(void)
{
  /* funcdiff: --stub 0605E2E0=0 --nargs 0605E2E0=0 */  /* the cutscene it starts (a shared library function, tested with its own file) is stubbed: only the call and the return value are compared */
  bool ret = 0;

  if (x002_flag_test(0x3cd) == 0) {
    ret = 1;
    f_0605E2E0();
  }
  return ret;
}

