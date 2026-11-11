/* X1STAMP3.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define f_0605E59C ((s32 (*)())FN(0x0605E59C))
#define f_0605F848 ((s32 (*)())FN(0x0605F848))
void f_0605E06C(void);
void f_0605E188(void);
void f_0605E28C(void);
void f_0605E3B4(char param_1);
void f_0605E5C4(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2500000,0x7400000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0x4000);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x2c) = 0xfffb0000;
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x14,3);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_run_script(0x14,0x6060c24);
  x022_actor_set_anim(0x14,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E188) void f_0605E188(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605E544));
  f_0605E59C(3);
  x022_actor_set_pos(0x14,0x2200000,0x7300000);
  x022_actor_turn_to(0x14,0);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_wait(10);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E28C) void f_0605E28C(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605E544));
  f_0605E59C(1);
  x022_actor_set_pos(0x14,0x7600000,0x1b00000);
  x022_actor_turn_to(0x14,-0x8000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_wait(10);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3B4) void f_0605E3B4(char param_1)
{
  short sVar1;
  int iVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  
  iVar2 = (int)param_1;
  iVar5 = 0;
  puVar3 = (undefined1 *)0x6061e24;
  do {
    *puVar3 = 0;
    iVar5 = iVar5 + 1;
    puVar3 = puVar3 + 1;
  } while (0xf >= iVar5);
  if ((int)(uint)(0xf < iVar5) <= iVar2) {
    if (iVar2 < 3) {
      (*(volatile u8 *)0x06061E33) = 1;
      s1st_task_remove(FN(0x0605E69C));
      s1st_task_remove(FN(0x0605E7BC));
      s1st_DEC0(0x100000);
      *(*(u8 *volatile *)0x06062058) = 1;
    }
    else if (iVar2 == 3) {
      (*(volatile u8 *)0x06061E24) = 1;
      (*(volatile u8 *)0x06061E25) = 1;
      (*(volatile u8 *)0x06061E26) = 1;
      (*(volatile u8 *)0x06061E28) = 1;
      (*(volatile u8 *)0x06061E29) = 1;
      (*(volatile u8 *)0x06061E2A) = 1;
      s1st_task_add(FN(0x0605E69C),0x100);
      s1st_task_add(FN(0x0605E7BC),0x100);
      s1st_DEC0(0x10);
      *(*(u8 *volatile *)0x06062058) = 5;
    }
  }
  (*(volatile s16 *)0x06061E20) = 4;
  (*(volatile s16 *)0x06061E1C) = 4;
  (*(volatile s16 *)0x06061E22) = -1;
  (*(volatile s16 *)0x06061E1E) = -1;
  iVar2 = 0;
  do {
    iVar5 = 0;
    do {
      iVar6 = iVar2 * 4 + iVar5;
      pcVar7 = (char *)(iVar6 + 0x6061e24);
      if (*pcVar7 == '\0') {
        cVar4 = -0x34;
      }
      else {
        if (iVar5 < (*(volatile s16 *)0x06061E1C)) {
          (*(volatile s16 *)0x06061E1C) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x06061E1E) < iVar5) {
          (*(volatile s16 *)0x06061E1E) = (short)iVar5;
        }
        if (iVar2 < (*(volatile s16 *)0x06061E20)) {
          (*(volatile s16 *)0x06061E20) = (short)iVar2;
        }
        if ((short)(*(volatile s16 *)0x06061E22) < iVar2) {
          (*(volatile s16 *)0x06061E22) = (short)iVar2;
        }
        cVar4 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar5 = iVar5 + 1;
      *pcVar7 = cVar4;
    } while (iVar5 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile s16 *)0x06061E1C) == 4) {
    (*(volatile s16 *)0x06061E20) = 0;
    (*(volatile s16 *)0x06061E1C) = 0;
    (*(volatile s16 *)0x06061E22) = 0x800;
    (*(volatile s16 *)0x06061E1E) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06061E1C) = (*(volatile s16 *)0x06061E1C) * 0x200;
    (*(volatile s16 *)0x06061E1E) = ((*(volatile s16 *)0x06061E1E) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06061E22);
    (*(volatile s16 *)0x06061E22) = (4 - (*(volatile s16 *)0x06061E20)) * 0x200;
    (*(volatile s16 *)0x06061E20) = sVar1 * 0x200;
    s1st_0CE84(0x6061e24);
  }
  return;
}

ORIG(0x0605E5C4) void f_0605E5C4(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int a0;
  int iVar3;
  undefined2 *puVar4;
  int iVar5;
  short *psVar6;
  short sVar7;
  
  psVar6 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x130;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x131;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x132;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x133;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x134;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x135;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x136;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0xffff;
  iVar5 = 0;
  sVar7 = 0;
  do {
    iVar3 = 4;
    if (iVar5 < 4) {
      iVar3 = iVar5;
    }
    sVar1 = *psVar6;
    psVar6 = psVar6 + 1;
    iVar2 = f_0605F848((int)sVar1);
    a0 = s1st_cos((s16)((int)(short)((*(volatile s16 *)0x06060D3C) + sVar7)));
    puVar4 = (undefined2 *)(iVar2 + 10);
    iVar3 = s1st___sdivsi3(a0,iVar3 * 0x20 + 0x80);
    *puVar4 = (short)iVar3;
    iVar5 = iVar5 + 1;
    sVar7 = sVar7 + 0x2000;
  } while (iVar5 < 7);
  (*(volatile s16 *)0x06060D3C) = (*(volatile s16 *)0x06060D3C) + 0x2d8;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_shl ((s32 (*)())0x06020C6C)
#define s1st_shr ((s32 (*)())0x06020D3C)
#define x008_unit_obj ((s32 (*)())0x0605450C)
undefined4 f_0605E7BC(void);

ORIG(0x0605E7BC) undefined4 f_0605E7BC(void)
{
  u32 pipe_frame[25];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 pipe_r0;
  undefined4 uVar8;
  int iVar9;
  int a2;
  int a1;
  
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x4000;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x4001;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x4002;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x4003;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x4004;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x4005;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x4006;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0x4007;
  ((short *)((u8 *)pipe_frame + 0x0))[8] = 0x4008;
  ((short *)((u8 *)pipe_frame + 0x0))[9] = 0x4009;
  ((short *)((u8 *)pipe_frame + 0x0))[10] = 0x400a;
  ((short *)((u8 *)pipe_frame + 0x0))[0xb] = 0x400b;
  ((short *)((u8 *)pipe_frame + 0x0))[0xc] = 0xffff;
  iVar2 = x008_unit_obj(0x14);
  if (iVar2 == 0) {
    uVar8 = 0;
  }
  else {
    a1 = 0;
    s1st_15620();
    s1st_1568A(0);
    s1st_slTranslate(*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x10),*(int *)(iVar2 + 0x14));
    s1st_0A274((int)((undefined1 *)((u8 *)pipe_frame + 0x28)));
    (*(int * *)((u8 *)pipe_frame + 0x58)) = ((int *)((u8 *)pipe_frame + 0x1C));
    (*(undefined4 *)((u8 *)pipe_frame + 0x5C)) = 0;
    (*(short * *)((u8 *)pipe_frame + 0x60)) = ((short *)((u8 *)pipe_frame + 0x0));
    do {
      iVar2 = f_0605F848((int)*(*(short * *)((u8 *)pipe_frame + 0x60)));
      uVar3 = s1st_rand16();
      *(uint *)(iVar2 + 0x4c) =
           (int)uVar3 / 0x14 + ((int)uVar3 >> 0x1f) + (uint)((uVar3 & 0x80000000) != 0);
      *(short *)(iVar2 + 6) = *(short *)(iVar2 + 6) + (((ushort)a1 & 1) + 1) * 0x2d8;
      *(short *)(iVar2 + 10) = *(short *)(iVar2 + 10) + (((ushort)a1 & 4) + 1) * 0xb6;
      if (((int)0x2000000 < *(int *)(iVar2 + 0x10)) && (*(short *)(iVar2 + 0x66) == 0)) {
        *(dword *)(iVar2 + 0x10) = 0xfe800000;
        *(dword *)(iVar2 + 0x40) = 0xfe800000;
        *(undefined4 *)(iVar2 + 0x2c) = 0;
        s1st_CC60((int)((undefined1 *)((u8 *)pipe_frame + 0x28)));
        sVar1 = (short)(*(undefined4 *)((u8 *)pipe_frame + 0x5C));
        if (5 < a1) {
          sVar1 = (short)(*(undefined4 *)((u8 *)pipe_frame + 0x5C)) + 0x1555;
        }
        s1st_09ADC((int)sVar1);
        uVar3 = s1st_shr((u16)((int)(*(volatile u16 *)0x0606205C)),a1);
        if ((uVar3 & 1) == 0) {
          iVar4 = s1st_rand16();
          iVar5 = s1st_rand16();
          s1st_slCalcPoint((iVar4 + iVar5) * 0x180 + 0x800000,0xfff00000,0,(int)(*(int * *)((u8 *)pipe_frame + 0x58)));
          *(dword *)(iVar2 + 0xc) = ((int *)((u8 *)pipe_frame + 0x1C))[0] + 0xfe000000;
          iVar4 = (*(int *)((u8 *)pipe_frame + 0x24)) + 0x2000000;
        }
        else {
          iVar4 = s1st_rand16();
          iVar5 = s1st_rand16();
          s1st_slCalcPoint((iVar4 + iVar5) * 0x40 + 0x800000,0xfff00000,0,(int)(*(int * *)((u8 *)pipe_frame + 0x58)));
          iVar4 = s1st_shl(1,a1);
          (*(volatile u16 *)0x0606205C) = (*(volatile u16 *)0x0606205C) & ~(ushort)iVar4;
          *(dword *)(iVar2 + 0x10) = 0xff000000;
          *(dword *)(iVar2 + 0x40) = 0xff000000;
          *(int *)(iVar2 + 0xc) = ((int *)((u8 *)pipe_frame + 0x1C))[0];
          iVar4 = (*(int *)((u8 *)pipe_frame + 0x24));
        }
        *(int *)(iVar2 + 0x14) = iVar4;
        iVar4 = s1st_rand16();
        iVar5 = s1st_rand16();
        uVar3 = (iVar4 + iVar5) * 3;
        iVar4 = ((int)(uVar3 + ((uVar3 & 0x80000000) != 0)) >> 1) + 0x18000;
        *(int *)(iVar2 + 0x34) = iVar4;
        *(int *)(iVar2 + 0x38) = iVar4;
        iVar4 = s1st_rand16();
        iVar5 = s1st_rand16();
        iVar9 = *(int *)(iVar2 + 0x14) - ((iVar4 + iVar5) * 0x100 + 0x4000000U);
        a2 = *(int *)(iVar2 + 0x10);
        iVar6 = s1st_rand16();
        iVar7 = s1st_rand16();
        x005_obj_move_to(iVar2,*(int *)(iVar2 + 0xc) + (iVar6 + iVar7) * 0x100 + 0x4000000U,a2,
                         iVar9);
      }
      a1 = a1 + 1;
      (*(undefined4 *)((u8 *)pipe_frame + 0x5C)) = (*(undefined4 *)((u8 *)pipe_frame + 0x5C)) + 0x2aaa;
      (*(short * *)((u8 *)pipe_frame + 0x60)) = (*(short * *)((u8 *)pipe_frame + 0x60)) + 1;
    } while (a1 < 0xc);
    pipe_r0 = ((s32 (*)())s1st_15650)();
    uVar8 = pipe_r0;
  }
  return uVar8;
}

