/* X1OPPREM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the PC's widescreen (W2): side bars (WIDE_BARS) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
void f_0605E164(void);
void f_0605E5A4(void);
void f_0605E5FC(int param_1,uint param_2);

ORIG(0x0605E164) void f_0605E164(void)
{
  if ((*(volatile s32 *)0x06064FE8) != 9999) {
    (*(volatile s32 *)0x06064FE8) = (*(volatile s32 *)0x06064FE8) + -1;
  }
  if ((*(volatile s32 *)0x06064FE8) < 10) {
    s1st_05544(0x6064ff0,(*(volatile u32 *)0x06023A18) + 0x50000);
  }
  if ((*(volatile s32 *)0x06064FE8) == 0) {
    (*(volatile s32 *)0x06064FE8) = 0xf;
  }
  return;
}

ORIG(0x0605E5A4) void f_0605E5A4(void)
{
  s1st_05544(0x60605f0,(*(volatile u32 *)0x06023A18));
  s1st_05544(0x6060610,(*(volatile u32 *)0x06023A18));
  s1st_05544(0x6060630,(*(volatile u32 *)0x06023A18));
  s1st_05544(0x6060650,(*(volatile u32 *)0x06023A18));
  s1st_05544(0x6060670,(*(volatile u32 *)0x06023A18));
  s1st_05544(0x6060690,(*(volatile u32 *)0x06023A18));
  return;
}

ORIG(0x0605E5FC) void f_0605E5FC(int param_1,uint param_2)
{
  char cVar1;
  char cVar2;
  int iVar3;
  short sVar4;
  int *piVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  
  iVar3 = param_1 * 2;
  cVar1 = *(char *)(iVar3 + 0x60606c8);
  sVar6 = (short)cVar1;
  sVar7 = 0x20;
  cVar2 = (&(*(volatile s8 *)0x060606C9))[iVar3];
  sVar8 = (short)cVar2;
  sVar4 = 0x20;
  if (param_2 < 7) {
    switch(param_2) {
    case 0:
      sVar4 = 0x30;
      sVar6 = cVar1 + -8;
      sVar7 = 0x30;
      sVar8 = cVar2 + -8;
      break;
    case 1:
      sVar6 = cVar1 + -0x10;
      sVar8 = cVar2 + -0x10;
      sVar4 = 0x40;
      sVar7 = 0x40;
      break;
    case 2:
      sVar6 = cVar1 + -0xf;
      sVar8 = cVar2 + -0xf;
      sVar4 = 0x3e;
      sVar7 = 0x3e;
      break;
    case 3:
      sVar6 = cVar1 + -0xe;
      sVar8 = cVar2 + -0xe;
      sVar4 = 0x3c;
      sVar7 = 0x3c;
      break;
    case 4:
      sVar6 = cVar1 + -0xd;
      sVar8 = cVar2 + -0xd;
      sVar4 = 0x3a;
      sVar7 = 0x3a;
      break;
    case 5:
      sVar6 = cVar1 + -0xc;
      sVar8 = cVar2 + -0xc;
      sVar4 = 0x38;
      sVar7 = 0x38;
      break;
    case 6:
      sVar6 = cVar1 + -0xb;
      sVar8 = cVar2 + -0xb;
      sVar4 = 0x36;
      sVar7 = 0x36;
    }
  }
  piVar5 = (int *)(param_1 * 4 + 0x60606b0);
  *(short *)(*piVar5 + 0xc) = sVar6;
  *(short *)(*piVar5 + 0xe) = sVar8;
  sVar4 = sVar6 + sVar4 + -1;
  *(short *)(*piVar5 + 0x10) = sVar4;
  *(short *)(*piVar5 + 0x12) = sVar8;
  *(short *)(*piVar5 + 0x14) = sVar4;
  sVar4 = sVar8 + sVar7 + -1;
  *(short *)(*piVar5 + 0x16) = sVar4;
  *(short *)(*piVar5 + 0x18) = sVar6;
  *(short *)(*piVar5 + 0x1a) = sVar4;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_11560 ((s32 (*)())FN1ST(0x06011560))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_vdp_queue ((s32 (*)())FN1ST(0x0601700C))
undefined4 f_0605E7E8(uint param_1);

ORIG(0x0605E7E8) undefined4 f_0605E7E8(uint param_1)
{
  bool bVar1;
  int a0;
  undefined4 uVar2;
  int iVar3;
  dword a0_00;
  int iVar4;
  uint uVar5;
  int iVar6;
  /* r14 is never set here; the caller (0605E36C) keeps the sound_cmd address in it, nonzero: a count of d-pad moves, tested for 0 at the loop top */
  int pad_moves = FN1ST(0x060128E8);
  undefined4 local_24;
  
  iVar4 = 0;
  local_24 = 0;
  uVar5 = (int)param_1 / 3 + ((int)param_1 >> 0x1f) + (uint)((param_1 & 0x80000000) != 0);
  iVar6 = param_1 + uVar5 * -3;
  s1st_sound_cmd(0xc);
  iVar3 = 0;
  s1st_vdp_queue(0x6060708,0x25f00400,0x200);
  s1st_wait_frames(1);
  a0_00 = 0x25c60000;
  do {
    s1st_decompress(*(int *)(iVar3 * 4 + 0x6064fd0),0x60b0000);
    s1st_dma_copy(a0_00,0x60b0000,0x1000);
    a0 = s1st_vdp1_slot_find_free();
    s1st_vdp1_slot_alloc(a0,0x40,0x40,2,a0_00,0x40);
    f_0605E5FC(iVar3,0);
    a0_00 = a0_00 + 0x1000;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 6);
  s1st_11560();
  s1st_wait_frames(1);
  s1st_task_add(FN(0x0605E1B4),0x100);
  s1st_task_add(FN(0x0605E5A4),0x100);
  s1st_fade_in(0x73,0x1e);
  bank_pd_file_load(0x19a,0x6070000);
  bVar1 = pad_moves == 0;
  do {
    if (bVar1) {
      if (iVar4 != 0x1f) {
        if (iVar4 == 0x10) {
          uVar2 = 6;
        }
        else if ((iVar4 == 0xd) || (iVar4 == 0x13)) {
          uVar2 = 5;
        }
        else if ((iVar4 == 10) || (iVar4 == 0x16)) {
          uVar2 = 4;
        }
        else if ((iVar4 == 7) || (iVar4 == 0x19)) {
          uVar2 = 3;
        }
        else {
          if ((iVar4 != 4) && (iVar4 != 0x1c)) goto LAB_0605e986;
          uVar2 = 2;
        }
        goto LAB_0605e982;
      }
      f_0605E5FC(param_1,1);
      iVar4 = 0;
    }
    else {
      pad_moves = 0;
      iVar4 = 0;
      f_0605E5FC(param_1,0);
      param_1 = uVar5 * 3 + iVar6;
      uVar2 = 1;
LAB_0605e982:
      ((s32 (*)())f_0605E5FC)(param_1,uVar2);
    }
LAB_0605e986:
    iVar4 = iVar4 + 1;
    s1st_wait_frames(1);
    s1st_11560();
    if (((*(volatile s16 *)0x060214AE) & 0x600) != 0) {
      *(uint *)((*(volatile u32 *)0x0602A06C) + 4) = param_1 + 1;
      goto LAB_0605ea42;
    }
    if (((*(volatile s16 *)0x060214AE) & 0x100) != 0) {
      local_24 = 1;
LAB_0605ea42:
      s1st_sound_cmd(0x201);
      s1st_fade_to_black(0x73,0x1e);
      s1st_sound_cmd(0xf0);
      return local_24;
    }
    if (((*(volatile s16 *)0x060214AE) & 0x1000) != 0) {
      uVar5 = uVar5 - 1;
      if (1 < (int)uVar5) {
        uVar5 = 0;
      }
      if ((int)uVar5 < 0) {
        uVar5 = 1;
      }
      pad_moves = pad_moves + 1;
      s1st_sound_cmd(0x200);
    }
    if (((*(volatile s16 *)0x060214AE) & 0x2000) != 0) {
      uVar5 = uVar5 + 1;
      if (1 < (int)uVar5) {
        uVar5 = 0;
      }
      if ((int)uVar5 < 0) {
        uVar5 = 1;
      }
      pad_moves = pad_moves + 1;
      s1st_sound_cmd(0x200);
    }
    if (((*(volatile s16 *)0x060214AE) & 0x4000) != 0) {
      iVar6 = iVar6 + -1;
      if (iVar6 < 0) {
        iVar6 = 2;
        uVar5 = (uint)(uVar5 == 0);
      }
      pad_moves = pad_moves + 1;
      s1st_sound_cmd(0x200);
    }
    bVar1 = pad_moves == 0;
    if (((int)(short)(*(volatile s16 *)0x060214AE) & 0x8000U) != 0) {
      iVar6 = iVar6 + 1;
      if (2 < iVar6) {
        iVar6 = 0;
        uVar5 = (uint)(uVar5 == 0);
      }
      pad_moves = pad_moves + 1;
      s1st_sound_cmd(0x200);
      bVar1 = pad_moves == 0;
    }
  } while( true );
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_debug_mark ((s32 (*)())FN1ST(0x060146C4))
#define s1st_sound_pump ((s32 (*)())FN1ST(0x0601293C))
#define f_0605E078 ((s32 (*)())FN(0x0605E078))
#define f_0605E098 ((s32 (*)())FN(0x0605E098))
undefined4 f_0605E1F0(void);

ORIG(0x0605E1F0) undefined4 f_0605E1F0(void)
{
  /* funcdiff: --load "06088000=WORK/PD/X032.BIN" --load-captured */
  /* the call to 06088084 enters X032 (file 0x1A1), which the scene loads there; the test stubs the load, so the state held junk code reading callee-saved registers */
  short sVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  WIDE_BARS(1);   /* the PC's widescreen (W2): the mode select's 320 x 224 VDP1 pictures (0x15A, 0x161; entered at entry 5 or
                   * more it shows them without x002_opening first): black side bars (off: x002_main) */
  bVar3 = false;
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  s1st_set_sys_byte(-5,0);
  (*(volatile u32 *)0x0601621C) = 0;
  (*(volatile u32 *)0x060214C8) = 0;
  iVar4 = x022_actor_get(0);
  *(undefined1 *)(iVar4 + 0x5c) = 0;
  bVar2 = 4 < sVar1;
  if (!bVar2) {
    s1st_debug_print(0x605e1dc,0xf,0xe);
    bank_pd_file_load_wait(0x1a1,0x6088000);
    (*(code *)0x6088084)();
    iVar4 = (*(code *)0x6088138)();
    if (iVar4 == 0) goto LAB_0605e282;
    (*(volatile u8 *)0x060214D1) = 1;
    s1st_debug_print(0x605e1e8,0xf,0xf);
    goto LAB_0605e282;
  }
  iVar4 = sVar1 + -5;
  do {
    (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
    iVar6 = 0;
    do {
      s1st_11560();
      if ((((*(volatile s16 *)0x060214AC) & 0x800) != 0) || (bVar2)) {
        s1st_debug_mark();
        s1st_wait_frames(1);
        s1st_fade_to_black(0x73,0x1e);
        s1st_sound_cmd(0xf0);
        s1st_load_wait();
        (*(volatile u32 *)0x06064FE8) = 9999;
        s1st_fade_wait();
        bank_pd_file_load_wait(0x161,0x25c30000);
        iVar4 = f_0605E7E8(iVar4);
        if (iVar4 == 0) {
          (*(volatile u32 *)0x06064FE8) = 9999;
          bank_pd_file_load_wait(0x99,0x25e40000);
          uVar5 = f_0605E078();
          bank_pd_file_load_wait(uVar5,0x2e0000);
          x003_text_graphics_load();
          x003_text_init(0);
          s1st_wait_frames(1);
          s1st_task_remove(FN(0x0605E164));
          s1st_task_remove(FN(0x0605E5A4));
          return 0;
        }
        s1st_wait_frames(10);
        bank_pd_file_load_wait(0x15a,0x25c30000);
        iVar4 = 0;
        s1st_task_remove(FN(0x0605E5A4));
        if (bVar2) {
          (*(volatile u32 *)0x06064FE8) = 10;
          s1st_fade_in(0x73,0x1e);
          s1st_sound_cmd(0x27);
          s1st_sound_pump();
          bVar2 = false;
          goto LAB_0605e300;
        }
        (*(volatile u32 *)0x06064FE8) = 10;
        s1st_fade_in(0x73,0x1e);
        s1st_sound_cmd(0x27);
        iVar6 = 0;
        s1st_sound_pump();
      }
      s1st_wait_frames(1);
      iVar6 = iVar6 + 1;
    } while (iVar6 < 900);
    s1st_fade_to_black(0x73,0x1e);
    s1st_sound_cmd(0xf0);
    s1st_sound_pump();
    s1st_fade_wait();
    bVar3 = bVar2;
LAB_0605e282:
    x002_opening();
    bank_pd_file_load_wait(0x15a,0x25c30000);
    s1st_sound_cmd(0x27);
    s1st_sound_pump();
    s1st_task_add(FN(0x0605E1B4),0x100);
    s1st_fade_in(0x73,0x1e);
    bank_pd_file_load(0x99,0x25e40000);
    bank_pd_file_load(0x189,0x6036800);
    bank_pd_file_load(0x18b,0x603c900);
    bank_pd_file_load(0x18c,0x6043d00);
    bank_pd_file_load(0x18e,0x6054500);
    bank_pd_file_load(0x192,0x6080000);
    bank_pd_file_load(0x196,0x6088000);
    bank_pd_file_load(0x199,0x6068000);
    bank_pd_file_load(0x19a,0x6070000);
    s1st_wait_frames(10);
    bVar2 = bVar3;
LAB_0605e300:
    iVar4 = 0;
    (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
    s1st_decompress(0x605fe10,0x60a0000);
    s1st_dma_copy(0x25c20000,0x60a0000,0x3000);
    f_0605E098(0x6064ff0,0,0x38,0xc0,0x20,0x25c20000,0);
    s1st_load_wait();
    iVar6 = x002_chapter_file_id();
    bank_pd_s3_file_load_wait(iVar6,0x2e0000);
    /* FIX_TITLE_COLUMN (16 Dec 2026, tdot; as S3's X1OPMOV, decomp/s3/scenes/x1opmov.c; docs/ENGINE_NOTES.md "The title's
     * second line"): x002_opening's clear left NBG1's line window table (W0, 0x25E57C00, 240 longwords) all 0, so NBG1's
     * column 0 shows over the PD's Mode Select once x003_text_graphics_load fills it; X003's "no window" span on every line
     * first (also on the way back from a mode, where it is X003's own idle table) */
    if (OPT(FIX_TITLE_COLUMN)) {
        u32 *p = (u32 *)0x25E57C00;
        do *p++ = 0x02F00000; while (p != (u32 *)0x25E57FC0);
    }
    x003_text_graphics_load();
    s1st_task_add(FN(0x0605E164),0x100);
    (*(volatile u32 *)0x06064FE8) = 10;
  } while( true );
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605E1B4) void sc_list_draw_0605E1B4(void)
{
    s1st_05544(0x060605D0, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605FA48) void sc_card_stile_draw(void)
{
    s1st_05544(0x06065084, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605FA70) void sc_card_end_draw(void)
{
    s1st_05544(0x060650A4, MEM32(0x06023A18) + 0xA0000);
}
