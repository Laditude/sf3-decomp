/* X1OPMOV.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E078(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5,int param_6, ushort param_7);

ORIG(0x0605E078) undefined4 f_0605E078(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5,int param_6, ushort param_7)
{
  short sVar1;
  uint uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  
  *param_1 = 2;
  param_1[1] = 0;
  param_1[2] = param_7 | 0xa8;
  param_1[3] = 0;
  if (param_6 < 0) {
    param_6 = param_6 + 7;
  }
  param_1[4] = (short)(param_6 >> 3);
  uVar2 = param_4;
  if ((int)param_4 < 0) {
    uVar2 = param_4 + 7;
  }
  param_1[5] = (ushort)(((int)uVar2 >> 3) << 8) | (ushort)param_5;
  sVar3 = (short)((int)(param_4 + ((param_4 & 0x80000000) != 0)) >> 1);
  sVar4 = param_2 - sVar3;
  param_1[6] = sVar4;
  sVar1 = (short)((int)(param_5 + ((param_5 & 0x80000000) != 0)) >> 1);
  sVar5 = param_3 - sVar1;
  param_1[7] = sVar5;
  sVar3 = sVar3 + param_2 + -1;
  param_1[8] = sVar3;
  param_1[9] = sVar5;
  param_1[10] = sVar3;
  sVar3 = param_3 + sVar1 + -1;
  param_1[0xb] = sVar3;
  param_1[0xc] = sVar4;
  param_1[0xd] = sVar3;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())0x06005544)
void f_0605E144(void);

ORIG(0x0605E144) void f_0605E144(void)
{
  if ((*(volatile u32 *)0x0605FEA8) != 9999) {
    (*(volatile u32 *)0x0605FEA8) = (*(volatile u32 *)0x0605FEA8) + -1;
  }
  if ((*(volatile s32 *)0x0605FEA8) < 10) {
    s1st_05544(0x605feb0,(*(volatile u32 *)0x06023A18) + 0xa0000);
  }
  if ((*(volatile u32 *)0x0605FEA8) == 0) {
    (*(volatile u32 *)0x0605FEA8) = 0xf;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_decompress ((s32 (*)())0x06012FF8)
#define s1st_sound_pump ((s32 (*)())0x0601293C)
undefined4 f_0605E194(void);

ORIG(0x0605E194) undefined4 f_0605E194(void)
{
  bool bVar1;
  int iVar2;
  s32 stage;
  
  stage = *(s16 *)((*(volatile u32 *)0x0602A054) + 0x12);
  (*(volatile u32 *)0x060214C8) = 0;
  do {
    x002_opening(stage);
    stage = 0;
    s1st_file_load(0xb2,0x25e40000);
    s1st_file_load(0x1c6,0x6036800);
    s1st_file_load(0x1c8,0x603c900);
    s1st_file_load(0x1c9,0x6043d00);
    s1st_file_load(0x1cb,0x6054500);
    s1st_file_load(0x1cf,0x6080000);
    s1st_file_load(0x1d3,0x6088000);
    s1st_file_load(0x1d6,0x6068000);
    s1st_file_load(0x1d7,0x6070000);
    s1st_decompress(0x605f6c4,0x60a0000);
    s1st_dma_copy(0x25c20000,0x60a0000,0x3000);
    f_0605E078(0x605feb0,0,0x38,0xc0,0x20,0x25c20000,0);
    iVar2 = x002_chapter_file_id();
    s1st_file_load_wait(iVar2,0x2e0000);
    iVar2 = 0;
    x003_text_graphics_load();
    s1st_task_add(0x605e144,0x100);
    (*(volatile u32 *)0x0605FEA8) = 10;
    do {
      bVar1 = ((*(volatile u16 *)0x060214AC) & 0x800) == 0;
      if (!bVar1) {
        *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
        (*(volatile u32 *)0x0605FEA8) = 9999;
        return 0;
      }
      s1st_wait_frames(1);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 900);
    s1st_fade_to_black(0x73,0x1e);
    s1st_sound_cmd(0xf0);
    s1st_sound_pump();
    s1st_fade_wait();
  } while( true );
}

