/* X1SEWIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_11560 ((s32 (*)())FN1ST(0x06011560))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_tex_free ((s32 (*)())FN1ST(0x060139F8))
#define f_0605E3A0 ((s32 (*)())FN(0x0605E3A0))
#define f_0605E47C ((s32 (*)())FN(0x0605E47C))
#define f_0605F03C ((s32 (*)())FN(0x0605F03C))
#define f_0606050C ((s32 (*)())FN(0x0606050C))
#define f_060605FC ((s32 (*)())FN(0x060605FC))
void f_0605E164(void);
void f_0605E534(int param_1);
void f_0605E620(int param_1);
void f_0605E6F0(undefined4 param_1,int *param_2,int param_3);
void f_0605E778(void);
void f_0605E9E4(int param_1);
int f_0605EB3C(int *param_1);
undefined4 f_0605EBB4(void);
int f_0605ECAC(int param_1);
void f_0605EDDC(uint param_1);
int f_0605EF4C(int param_1);

ORIG(0x0605E164) void f_0605E164(void)
{
  u32 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  dword dVar1;
  int iVar2;
  int iVar3;
  
  (*(volatile u32 *)0x06061B28) = x003_window_open(0xa0,0x78,0xf0,200,1);
  if ((*(volatile u32 *)0x06061B28) == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = 0;
    dVar1 = 0x6061b30;
    iVar2 = 0;
    do {
      s1st_decompress(*(int *)(*(int *)(iVar2 + 0x6061528) * 4 + 0x60614dc) + 0x2d0000,0x60be000);
      *(undefined4 *)(dVar1 + 0xc) = *(undefined4 *)(iVar2 + 0x6061618);
      *(undefined4 *)(dVar1 + 0x10) = *(undefined4 *)((int)&(*(volatile u32 *)0x0606161C) + iVar2);
      *(undefined4 *)(dVar1 + 0x14) = *(undefined4 *)(iVar2 + 0x6061578);
      *(undefined4 *)(dVar1 + 0x18) = *(undefined4 *)((int)&(*(volatile u32 *)0x0606157C) + iVar2);
      f_0606050C((*(volatile u32 *)0x06061B28),dVar1,0x60be000,0x300,0x10000);
      dVar1 = dVar1 + 0x1c;
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 8;
    } while (iVar3 < 10);
    iVar2 = 1;
    bank_pd_file_load(0x1a4,bank_pd_x039_base);
    s1st_load_wait();
    (*(volatile u32 *)0x06060668) = 0;
    (*(volatile u32 *)0x0606066C) = 0;
    (*(volatile u32 *)0x06060670) = 0;
    (*(volatile u32 *)0x06060674) = 0;
    ((undefined4 *)((u8 *)pipe_frame + 0x0))[0] = 4;
    (*(volatile u8 *)0x0606065C) = 0;
    (*(volatile s16 *)0x0606065E) = -1;
    (*(volatile u16 *)0x06060660) = 0;
    (*(volatile u16 *)0x06060662) = 0;
    (*(volatile s16 *)0x06060664) = 0;
    (*(volatile u8 *)0x06060666) = 0;
    f_0605E47C(0x6061b30);
    s1st_11560();
    s1st_wait_frames(1);
    do {
      if ((iVar2 != 0) && ((*(volatile s16 *)0x06060664) == 1)) {
        x003_window_clear((*(volatile u32 *)0x06061B28));
        x003_text_style_reset();
        f_0605E9E4((*(volatile u32 *)0x06061B28));
        f_0605E778();
        f_0605E534(0x6061b30);
        f_0605E620(0x6061b30);
        if ((*(volatile s16 *)0x0606065E) == -1) {
          ((undefined4 *)((u8 *)pipe_frame + 0x0))[0] = 0;
        }
      }
      (*(volatile s16 *)0x06060664) = 0;
      s1st_wait_frames(1);
      (*(volatile s16 *)0x0606065E) = -1;
      f_0605E6F0((*(volatile u32 *)0x06061B28),0x6061b30,((undefined4 *)((u8 *)pipe_frame + 0x0))[0]);
      s1st_11560();
      iVar2 = f_0605EB3C(((undefined4 *)((u8 *)pipe_frame + 0x0)));
    } while (iVar2 != 99);
    iVar2 = 0;
    (*(code *)0x60c0118)();
    x003_window_clear((*(volatile u32 *)0x06061B28));
    x002_prefetch_exit(1);
    dVar1 = 0x6061b30;
    f_0605E3A0(0x6061b30,1);
    x003_window_close((*(volatile u32 *)0x06061B28));
    s1st_wait_frames(1);
    do {
      iVar3 = s1st_tex_free(*(int *)(dVar1 + 4));
      iVar2 = iVar2 + 1;
      dVar1 = dVar1 + 0x1c;
    } while (iVar2 < 10);
  }
  return;
}

ORIG(0x0605E534) void f_0605E534(int param_1)
{
  if ((*(volatile s16 *)0x0606065E) != -1) {
    s1st_decompress(*(int *)(*(int *)(((u8 *)0x0606152C) + (*(volatile s16 *)0x0606065E) * 8) * 4 + 0x60614dc) + 0x2d0000,
                    0x60be000);
    f_060605FC(param_1 + (*(volatile s16 *)0x0606065E) * 0x1c,0x60be000,0x10000);
    *(dword *)(*(int *)(param_1 + (*(volatile s16 *)0x0606065E) * 0x1c) + 0xc) = 0xefff;
    s1st_wait_frames(4);
    s1st_decompress(*(int *)(*(int *)((*(volatile s16 *)0x0606065E) * 8 + 0x6061528) * 4 + 0x60614dc) + 0x2d0000,
                    0x60be000);
    f_060605FC(param_1 + (*(volatile s16 *)0x0606065E) * 0x1c,0x60be000,0x10000);
    *(dword *)(*(int *)(param_1 + (*(volatile s16 *)0x0606065E) * 0x1c) + 0xc) = 0x10000;
    if ((*(volatile u8 *)0x06060666) == '\0') {
      (*(volatile u8 *)0x0606065C) = 0;
    }
  }
  return;
}

ORIG(0x0605E620) void f_0605E620(int param_1)
{
  if ((*(volatile s16 *)0x0606065E) == -1) {
    s1st_wait_frames(1);
    s1st_decompress(*(int *)(*(int *)(((*(volatile s16 *)0x06060662) + 4) * 8 + 0x6061528) * 4 + 0x60614dc) +
                    0x2d0000,0x60be000);
    f_060605FC(param_1 + (*(volatile s16 *)0x06060662) * 0x1c + 0x70,0x60be000,0x10000);
    s1st_decompress(*(int *)(*(int *)(((u8 *)0x0606152C) + ((*(volatile s16 *)0x06060660) + 4) * 8) * 4 + 0x60614dc) +
                    0x2d0000,0x60be000);
    f_060605FC(param_1 + (*(volatile s16 *)0x06060660) * 0x1c + 0x70,0x60be000,0x10000);
    (*(volatile s16 *)0x06060662) = (*(volatile s16 *)0x06060660);
  }
  return;
}

ORIG(0x0605E6F0) void f_0605E6F0(undefined4 param_1,int *param_2,int param_3)
{
  char cVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = 0;
  piVar3 = param_2 + param_3 * 7;
  do {
    if (piVar3 != param_2) {
      *(dword *)(*param_2 + 0xc) = 0x10000;
    }
    iVar2 = iVar2 + 1;
    param_2 = param_2 + 7;
  } while (iVar2 < 9);
  if ((*(volatile u8 *)0x06061714) == '\0') {
    *(int *)(*piVar3 + 0xc) = *(int *)(*piVar3 + 0xc) + 0xa00;
  }
  cVar1 = (*(volatile u8 *)0x06061714);
  if ((*(volatile u8 *)0x06061714) == '\x01') {
    *(int *)(*piVar3 + 0xc) = *(int *)(*piVar3 + 0xc) + -0xa00;
  }
  if ((int)0x12fff < *(int *)(*piVar3 + 0xc)) {
    (*(volatile u8 *)0x06061714) = '\x01';
  }
  if (*(int *)(*piVar3 + 0xc) < (int)0xffff) {
    (*(volatile u8 *)0x06061714) = 0;
    return;
  }
  return;
}

ORIG(0x0605E778) void f_0605E778(void)
{
  word wVar1;
  
  if ((*(volatile u8 *)0x06060666) == '\0') {
    return;
  }
  switch((*(volatile u8 *)0x0606065C)) {
  case 0:
    if ((*(volatile s16 *)0x06060662) == 0) {
      s1st_load_wait();
      s1st_sound_cmd(0);
    }
    if ((*(volatile s16 *)0x06060662) == 1) {
      s1st_sound_cmd(0xfb);
      s1st_sound_cmd(0xfc);
      s1st_sound_cmd(0xfd);
    }
    if ((*(volatile s16 *)0x06060662) == 2) {
      s1st_sound_cmd(0xfe);
    }
    if ((*(volatile s16 *)0x06060662) == 3) {
      (*(code *)0x60c0118)();
    }
    break;
  case 1:
    if ((*(volatile s16 *)0x0606065E) == 0) {
      s1st_wait_frames(3);
      if ((*(volatile s16 *)0x06060660) == 0) {
        s1st_load_wait();
        s1st_sound_cmd((int)*(short *)((*(volatile u32 *)0x06060668) * 2 + 0x6060688));
      }
      if ((*(volatile s16 *)0x06060660) == 1) {
        s1st_sound_cmd(*(short *)((*(volatile u32 *)0x0606066C) * 2 + 0x6060710) + 0x200);
        s1st_debug_print(0x605e76c,10,0x14);
        s1st_debug_print_dec((int)*(short *)((*(volatile u32 *)0x0606066C) * 2 + 0x6060710),10,0x15);
      }
      if ((*(volatile s16 *)0x06060660) == 2) {
        s1st_sound_cmd((*(volatile u32 *)0x06060670) + 0x100);
      }
      if ((*(volatile s16 *)0x06060660) == 3) {
        (*(code *)0x60c0118)();
        bank_pd_voice_play(0x182,(int)*(short *)((*(volatile u32 *)0x06060674) * 2 + 0x6060810));
      }
    }
    break;
  case 2:
    if ((*(volatile s16 *)0x0606065E) != 0) {
      return;
    }
    if ((*(volatile s16 *)0x06060660) != 0) {
      return;
    }
    wVar1 = 0xf6;
    goto LAB_0605e8d8;
  case 3:
    if ((*(volatile s16 *)0x0606065E) != 0) {
      return;
    }
    if ((*(volatile s16 *)0x06060660) != 0) {
      return;
    }
    wVar1 = 0xf7;
LAB_0605e8d8:
    s1st_sound_cmd((int)(short)wVar1);
    break;
  case 4:
  case 5:
    if ((*(volatile s16 *)0x06060660) == 0) {
      s1st_load_wait();
      s1st_sound_cmd(0);
    }
    if ((*(volatile s16 *)0x06060660) == 1) {
      s1st_sound_cmd(0xfb);
      s1st_sound_cmd(0xfc);
      s1st_sound_cmd(0xfd);
      s1st_wait_frames(1);
    }
    if ((*(volatile s16 *)0x06060660) == 2) {
      s1st_sound_cmd(0xfe);
      s1st_wait_frames(1);
    }
    if ((*(volatile s16 *)0x06060660) == 3) {
      (*(code *)0x60c0118)();
    }
    (*(volatile u8 *)0x0606065C) = 0;
  }
  return;
}

/* the two ASCII labels f_0605E9E4 shows (at 0x0605E9D0 and 0x0605E9D8) sit after f_0605E778's literal pool: data,
 * kept where they are (the slot ends here; 9 Nov 2026, the packed build had them overwritten). The fan translation
 * puts longer labels at 0x0605E9AE with the pool after them (docs/TRANSLATION_CHANGES.md); this is PDJP's layout */
KEEP(0x0605E9D0)

ORIG(0x0605E9E4) void f_0605E9E4(int param_1)
{
  dword dVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar6 = 0;
  if ((*(volatile u8 *)0x06060666) == '\0') {
    return;
  }
  iVar3 = *(int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668);
  iVar4 = iVar3 + 1;
  if (iVar4 < 10) {
    iVar6 = 0x22;
  }
  if (iVar3 - 9U < 0x5a) {
    iVar6 = 0x26;
  }
  if (99 < iVar4) {
    iVar6 = 0x2a;
  }
  switch((int)(*(volatile s16 *)0x06060660)) {
  case 0:
    x003_print_number(*(int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668) + 1,2,param_1,iVar6,0x6e);
    uVar5 = 10;
    iVar6 = (int)*(short *)(*(int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668) * 2 + 0x6060688);
    dVar1 = 0x968;
    goto LAB_0605eaf6;
  case 1:
    x003_print_number(*(int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668) + 1,2,param_1,iVar6,0x6e);
    dVar1 = 0x605e9d0;
    pcVar2 = (code *)0x60368c0;
    uVar5 = 0x12;
    break;
  case 2:
    x003_print_number(*(int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668) + 1,2,param_1,iVar6,0x6e);
    dVar1 = 0x605e9d8;
    pcVar2 = (code *)0x60368c0;
    uVar5 = 0x12;
    break;
  case 3:
    x003_print_number(*(int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668) + 1,2,param_1,iVar6,0x6e);
    uVar5 = 0x12;
    iVar6 = *(int *)(*(int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668) * 4 + 0x6060c54);
    dVar1 = 0x9b0;
LAB_0605eaf6:
    dVar1 = iVar6 + dVar1;
    pcVar2 = (code *)0x60368d8;
    break;
  default:
    goto switchD_0605ea38_default;
  }
  (*pcVar2)(dVar1,param_1,uVar5,0x40);
switchD_0605ea38_default:
  return;
}

ORIG(0x0605EB3C) int f_0605EB3C(int *param_1)
{
  int iVar1;
  code *pcVar2;
  
  if (((*(volatile s16 *)0x060214AE) & 0x800) == 0) {
    if (*param_1 < 4) {
      pcVar2 = (code *)FN(0x0605ECAC);
    }
    else {
      pcVar2 = (code *)FN(0x0605EF4C);
    }
    iVar1 = (*pcVar2)();
    if (iVar1 != -1) {
      *param_1 = iVar1;
    }
    if (iVar1 == 0) {
      iVar1 = 1;
    }
    if (iVar1 == -1) {
      iVar1 = 0;
    }
    if ((iVar1 == 8) && ((*(volatile s16 *)0x06060664) == 1)) {
      iVar1 = 99;
    }
  }
  else {
    f_0605F03C(*param_1);
    iVar1 = 0;
  }
  return iVar1;
}

ORIG(0x0605EBB4) undefined4 f_0605EBB4(void)
{
  undefined4 uVar1;
  
  if (((*(volatile s16 *)0x060214AE) & 0x2000) == 0) {
    if (((*(volatile s16 *)0x060214AE) & 0x1000) == 0) {
      if (((*(volatile s16 *)0x060214AE) & 8) != 0) {
        s1st_sound_cmd(0x201);
        uVar1 = 2;
        goto LAB_0605ebfa;
      }
      if (((*(volatile s16 *)0x060214AE) & 0x80) == 0) {
        if (((*(volatile s16 *)0x060214AE) & 0x20) != 0) {
          s1st_sound_cmd(0x201);
          f_0605EDDC(1);
          (*(volatile u16 *)0x0606065E) = 1;
          (*(volatile u16 *)0x06060664) = 1;
          return 1;
        }
        if (((*(volatile s16 *)0x060214AE) & 0x10) == 0) {
          return 0xffffffff;
        }
        if ((*(volatile s16 *)0x06060660) != 1) {
          s1st_sound_cmd(0x201);
        }
        f_0605EDDC(0);
        (*(volatile u16 *)0x0606065E) = 0;
        (*(volatile u16 *)0x06060664) = 1;
        return 0;
      }
      s1st_sound_cmd(0x201);
      uVar1 = 3;
    }
    else {
      s1st_sound_cmd(0x201);
      uVar1 = 5;
    }
    f_0605EDDC(uVar1);
    (*(volatile u16 *)0x0606065E) = 3;
    uVar1 = 3;
  }
  else {
    s1st_sound_cmd(0x201);
    uVar1 = 4;
LAB_0605ebfa:
    ((s32 (*)())f_0605EDDC)(uVar1);
    (*(volatile u16 *)0x0606065E) = 2;
    uVar1 = 2;
  }
  (*(volatile u16 *)0x06060664) = 1;
  return uVar1;
}

ORIG(0x0605ECAC) int f_0605ECAC(int param_1)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = f_0605EBB4();
  if (iVar2 == -1) {
    iVar2 = param_1;
    if ((((*(volatile s16 *)0x060214AE) & 0x4000) == 0) || (iVar2 = param_1 + -1, -1 < iVar2)) {
      if ((((int)(short)(*(volatile s16 *)0x060214AE) & 0x8000U) == 0) || (iVar2 = iVar2 + 1, iVar2 < 4)) {
        if (iVar2 != param_1) {
          s1st_sound_cmd(0x200);
        }
        bVar1 = param_1 == iVar2;
        if (((*(volatile s16 *)0x060214AE) & 0x600) != 0) {
          f_0605EDDC(param_1);
          (*(volatile u16 *)0x0606065E) = (undefined2)param_1;
          if (((*(volatile s16 *)0x06060660) != 1) || (param_1 != 0)) {
            s1st_sound_cmd(0x201);
          }
          (*(volatile s16 *)0x06060664) = 1;
          bVar1 = param_1 == -1;
          iVar2 = param_1;
        }
        if ((bVar1) && ((*(volatile s16 *)0x06060664) == 0)) {
          iVar2 = -1;
        }
        if (((*(volatile s16 *)0x060214AE) & 0x100) != 0) {
          s1st_sound_cmd(0x200);
          s1st_wait_frames(1);
          (*(volatile u8 *)0x0606065C) = 0;
          f_0605E778();
          x003_window_clear((*(volatile u32 *)0x06061B28));
          x003_text_style_reset();
          iVar2 = (*(volatile s16 *)0x06060660) + 4;
        }
      }
      else {
        s1st_sound_cmd(0x200);
        iVar2 = 0;
      }
    }
    else {
      s1st_sound_cmd(0x200);
      iVar2 = 3;
    }
  }
  return iVar2;
}

ORIG(0x0605EDDC) void f_0605EDDC(uint param_1)
{
  bool bVar1;
  uint slot_off;  /* byte offset of the current slot (every use is set first) */
  uint mode;
  uint uVar2;
  int *piVar3;
  
  if (param_1 < 6) {
    switch(param_1) {
    case 0:
      if ((*(volatile u8 *)0x0606065C) == '\0') {
        (*(volatile u8 *)0x0606065C) = 1;
        return;
      }
      break;
    case 1:
      (*(volatile u8 *)0x0606065C) = 0;
      return;
    case 2:
      bVar1 = (*(volatile u8 *)0x0606065C) == '\x01';
      (*(volatile u8 *)0x0606065C) = 0;
      if (bVar1) {
        (*(volatile u8 *)0x0606065C) = 4;
      }
      if ((*(volatile u8 *)0x06060666) == 1) {
        piVar3 = (int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668);
        *piVar3 = *piVar3 + -1;
      }
      uVar2 = (*(volatile s16 *)0x06060660) * 4;
      if (-1 < *(int *)(uVar2 + 0x6060668)) {
        return;
      }
      *(int *)(uVar2 + 0x6060668) = *(int *)(uVar2 + 0x6060678);
      return;
    case 3:
      bVar1 = (*(volatile u8 *)0x0606065C) == '\x01';
      (*(volatile u8 *)0x0606065C) = '\0';
      if (bVar1) {
        (*(volatile u8 *)0x0606065C) = '\x05';
      }
      if ((*(volatile u8 *)0x06060666) == 1) {
        piVar3 = (int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668);
        *piVar3 = *piVar3 + 1;
      }
      slot_off = (*(volatile s16 *)0x06060660) * 4;
      if (*(int *)(slot_off + 0x6060678) < *(int *)(slot_off + 0x6060668)) {
        *(int *)(slot_off + 0x6060668) = 0;
        return;
      }
      break;
    case 4:
      bVar1 = (*(volatile u8 *)0x0606065C) == '\x01';
      (*(volatile u8 *)0x0606065C) = '\0';
      if (bVar1) {
        (*(volatile u8 *)0x0606065C) = '\x04';
      }
      mode = (uint)(*(volatile u8 *)0x06060666);
      if (mode == 1) {
        piVar3 = (int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668);
        *piVar3 = *piVar3 + -10;
      }
      piVar3 = (int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668);
      if (*piVar3 < 0) {
        *piVar3 = 0;
        return;
      }
      break;
    case 5:
      bVar1 = (*(volatile u8 *)0x0606065C) == '\x01';
      (*(volatile u8 *)0x0606065C) = '\0';
      if (bVar1) {
        (*(volatile u8 *)0x0606065C) = '\x05';
      }
      if ((*(volatile u8 *)0x06060666) == 1) {
        piVar3 = (int *)((*(volatile s16 *)0x06060660) * 4 + 0x6060668);
        *piVar3 = *piVar3 + 10;
      }
      slot_off = (*(volatile s16 *)0x06060660) * 4;
      if (*(int *)(slot_off + 0x6060678) < *(int *)(slot_off + 0x6060668)) {
        *(int *)(slot_off + 0x6060668) = *(int *)(slot_off + 0x6060678);
      }
    }
  }
  return;
}

ORIG(0x0605EF4C) int f_0605EF4C(int param_1)
{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  if (((*(volatile s16 *)0x060214AE) & 0x100) == 0) {
    iVar2 = param_1;
    if ((((*(volatile s16 *)0x060214AE) & 0x1000) != 0) && (iVar2 = param_1 + -1, iVar2 < 4)) {
      iVar2 = 8;
    }
    if ((((*(volatile s16 *)0x060214AE) & 0x2000) != 0) && (iVar2 = iVar2 + 1, 8 < iVar2)) {
      iVar2 = 4;
    }
    if (iVar2 != param_1) {
      s1st_sound_cmd(0x200);
    }
    bVar1 = iVar2 == param_1;
    if (((*(volatile s16 *)0x060214AE) & 0x600) != 0) {
      iVar3 = param_1;
      if ((*(volatile s16 *)0x06060660) != param_1) {
        (*(volatile u8 *)0x0606065C) = 0;
        (*(volatile s16 *)0x06060660) = (short)param_1 + -4;
        iVar3 = -1;
        s1st_sound_cmd(0x201);
        (*(volatile s16 *)0x06060664) = 1;
        (*(volatile u8 *)0x06060666) = 1;
        iVar2 = param_1;
      }
      bVar1 = iVar2 == iVar3;
    }
    if ((bVar1) && ((*(volatile s16 *)0x06060664) == 0)) {
      iVar2 = -1;
    }
  }
  else {
    s1st_sound_cmd(0x201);
    if (param_1 == 8) {
      (*(volatile u8 *)0x0606065C) = 0;
      (*(volatile s16 *)0x06060660) = 4;
      (*(volatile s16 *)0x06060664) = 1;
      (*(volatile u8 *)0x06060666) = 1;
    }
    iVar2 = 8;
  }
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E3A0
#undef f_0605E47C
void f_0605E3A0(int *param_1,char param_2);
void f_0605E47C(int *param_1);

ORIG(0x0605E3A0) void f_0605E3A0(int *param_1,char param_2)
{
  /* funcdiff: --args 0x060B6000,0,0,0 --load 060B6000="WORK/decomp_build/PD/scenes/testdata/X1SEWIN_0605E3A0_valid.bin" */
  /* the grid passes 0/1 as the object array and the loop never ends; a valid 10-object array (entry 4 reaches its target) lets both versions return and compare their writes */
  u32 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  short *psVar1;
  char cVar2;
  short *psVar3;
  short sVar4;
  char *pcVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  
  if (param_2 == '\x01') {
    (*(volatile u16 *)0x0606065E) = 0xffff;
    (*(volatile u16 *)0x06060660) = 4;
    ((s32 (*)())f_0605E620)(param_1);
  }
  iVar7 = 0;
  do {
    ((char *)((u8 *)pipe_frame + 0x0))[iVar7] = '\0';
    iVar7 = iVar7 + 1;
  } while (iVar7 < 10);
  do {
    iVar8 = 0;
    iVar7 = 0;
    pcVar5 = ((char *)((u8 *)pipe_frame + 0x0));
    piVar6 = param_1;
    do {
      if (*pcVar5 == '\0') {
        psVar3 = (short *)(*piVar6 + 8);
        psVar1 = (short *)(*piVar6 + 10);
        *psVar3 = *psVar3 - (short)*(undefined4 *)(iVar7 + 0x6061668);
        sVar4 = *psVar1 - (short)*(undefined4 *)((int)&(*(volatile u32 *)0x0606166C) + iVar7);
        *psVar1 = sVar4;
        cVar2 = (int)*psVar3 == *(int *)(iVar7 + 0x6061618);
        if ((int)sVar4 == *(int *)((int)&(*(volatile u32 *)0x0606161C) + iVar7)) {
          cVar2 = cVar2 + '\x01';
        }
        if (cVar2 == '\x02') {
          *pcVar5 = '\x01';
        }
      }
      pcVar5 = pcVar5 + 1;
      iVar7 = iVar7 + 8;
      iVar8 = iVar8 + 1;
      piVar6 = piVar6 + 7;
    } while (9 >= iVar8);
    s1st_wait_frames(((s32)(9 < iVar8)));
  } while (((char *)((u8 *)pipe_frame + 0x0))[4] != '\x01');
  return;
}

ORIG(0x0605E47C) void f_0605E47C(int *param_1)
{
  /* funcdiff: --args 0x060B6000,0,0,0 --load 060B6000="WORK/decomp_build/PD/scenes/testdata/X1SEWIN_0605E47C_valid.bin" */
  /* the grid passes 0/1 as the object array and the loop never ends; a valid 10-object array (entry 4 reaches its target) lets both versions return and compare their writes */
  u32 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  short *psVar1;
  char cVar2;
  short *psVar3;
  short sVar4;
  char *pcVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = 0;
  do {
    ((char *)((u8 *)pipe_frame + 0x0))[iVar7] = '\0';
    iVar7 = iVar7 + 1;
  } while (iVar7 < 10);
  do {
    iVar8 = 0;
    iVar7 = 0;
    pcVar5 = ((char *)((u8 *)pipe_frame + 0x0));
    piVar6 = param_1;
    do {
      if (*pcVar5 == '\0') {
        psVar3 = (short *)(*piVar6 + 8);
        psVar1 = (short *)(*piVar6 + 10);
        *psVar3 = *psVar3 + (short)*(undefined4 *)(iVar7 + 0x6061668);
        sVar4 = *psVar1 + (short)*(undefined4 *)((int)&(*(volatile u32 *)0x0606166C) + iVar7);
        *psVar1 = sVar4;
        cVar2 = (int)*psVar3 == *(int *)(iVar7 + 0x60615c8);
        if ((int)sVar4 == *(int *)((int)&(*(volatile u32 *)0x060615CC) + iVar7)) {
          cVar2 = cVar2 + '\x01';
        }
        if (cVar2 == '\x02') {
          *pcVar5 = '\x01';
        }
      }
      pcVar5 = pcVar5 + 1;
      iVar7 = iVar7 + 8;
      iVar8 = iVar8 + 1;
      piVar6 = piVar6 + 7;
    } while (9 >= iVar8);
    s1st_wait_frames(((s32)(9 < iVar8)));
  } while (((char *)((u8 *)pipe_frame + 0x0))[4] != '\x01');
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605F03C
void f_0605F03C(int param_1);

ORIG(0x0605F03C) void f_0605F03C(int param_1)
{
  /* funcdiff: --steps 5000000 --args 1,0,0,0 --load 060B6200="WORK/decomp_build/PD/scenes/testdata/X1SEWIN_0605F03C_objs.bin" --set 060214AE=0100,6061B30=060b6200000000000000000000000000000000000000000000000000060b6220000000000000000000000000000000000000000000000000060b6240000000000000000000000000000000000000000000000000060b6260000000000000000000000000000000000000000000000000060b6280000000000000000000000000000000000000000000000000060b62a0000000000000000000000000000000000000000000000000060b62c0000000000000000000000000000000000000000000000000060b62e0000000000000000000000000000000000000000000000000060b6300000000000000000000000000000000000000000000000000060b6320000000000000000000000000000000000000000000000000 */
  /* the object table at 0x06061B30 (--set: it lies in the module, which is written after --load) points at valid objects so the two loops it calls (0605E3A0, 0605E47C) end, and a pad button is held so the wait loop ends; otherwise the step limit stops both */
  int a1;
  
  x003_window_clear((*(volatile u32 *)0x06061B28));
  x003_text_style_reset();
  f_0605E3A0(0x6061b30,0);
  a1 = x003_window_open_se(0xa0,0x78,0xf0,0x78,0);
  if (a1 != 0) {
    x003_print_msg(0xa7e,a1,0x37,0);
    x003_print_msg(0xa7f,a1,0x1e,0x10);
    x003_print_msg(0xa80,a1,0x1e,0x1e);
    x003_print_msg(0xa81,a1,0x1e,0x2c);
    x003_print_msg(0xa82,a1,0x1e,0x3a);
    x003_print_msg(0xa83,a1,0x1e,0x48);
    x003_print_msg(0xa84,a1,0x1e,0x56);
    x003_print_msg(0xa85,a1,0x14,0x68);
    x003_print_msg(0xa86,a1,0x46,0x10);
    x003_print_msg(0xa87,a1,0x46,0x1e);
    x003_print_msg(0xa88,a1,0x46,0x2c);
    x003_print_msg(0xa89,a1,0x46,0x3a);
    x003_print_msg(0xa8a,a1,0x46,0x48);
    x003_print_msg(0xa8b,a1,0x46,0x56);
    do {
      s1st_wait_frames(1);
      s1st_11560();
    } while (((*(volatile s16 *)0x060214AE) & 0xf00) == 0);
    x003_window_close_se(a1);
    f_0605E47C(0x6061b30);
    if (param_1 < 4) {
      f_0605E9E4((*(volatile u32 *)0x06061B28));
    }
    s1st_11560();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_vdp_queue ((s32 (*)())FN1ST(0x0601700C))
undefined4 f_0605E06C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  /* funcdiff: --stub 060120D8=0,06014090=0,0602A330=0,0602A33C=0,06070150=0x60e0000,0605E164=0 --nargs 060120D8=0,06014090=0,0602A330=0,0602A33C=0,06070150=1,0605E164=0 --stub-captured */
  /* the child menu loop (the library's own function, tested on its own) never returns in a capture and the two builds stop at different phases of its bobbing animation; stubbed, this function's own calls and arguments are compared */
  int iVar1;
  
  s1st_DEC0(1);
  s1st_09D0C(1,2);
  s1st_task_add(FN(0x0605F288),0x100);
  x002_cutscene_begin();
  bank_pd_file_load(8,0x2d0000);
  s1st_vdp_queue(0x6061778,0x25f00600,0x200);
  s1st_load_wait();
  iVar1 = x022_actor_get(0);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  f_0605E164();
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  bank_pd_file_load(0xb7,0x2d0000);
  s1st_load_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return 0;
}

