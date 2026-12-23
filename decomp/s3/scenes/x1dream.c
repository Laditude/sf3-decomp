/* X1DREAM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the PC's widescreen (W2): side bars (WIDE_BARS) */
#include "campsel.h"       /* OPT_CAMPAIGN_SELECT: the Campaign select opens in this room (decomp/s3/campsel.c) */
#include "save_global.h"   /* (P28) OPT_SCENARIO_COLOURS: the System window settings of SF3GLOBAL's resident copy (the room's menu) */
#define f_0605E0BC sc_dream_0605E0BC   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E138 sc_dream_0605E138   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E2B8 sc_dream_0605E2B8   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E3D8 sc_dream_0605E3D8   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E424 sc_dream_0605E424   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_load_at ((s32 (*)())FN1ST(0x06012510))
#define x022_face_prefetch ((s32 (*)())0x060704A4)
#define x022_portraits_close_all ((s32 (*)())0x060704E0)
#define x022_portraits_reset ((s32 (*)())0x0607048C)
#define FUN_06009906 ((s32 (*)())FN1ST(0x06009906))
#define f_06060584 ((s32 (*)())FN(0x06060584))
void f_0605E0BC(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
void f_0605E2B8(void);
void f_0605E3D8(void);
void f_0605E424(void);
undefined4 f_0605E480(void);
void f_0605E510(void);
void f_0605E5D0(void);
int f_06061AF4(byte *param_1,byte *param_2);





ORIG(0x0605E480) undefined4 f_0605E480(void)
{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x6068090)();
  x003_windows_close_all();
  return uVar1;
}

ORIG(0x0605E510) void f_0605E510(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xffd00000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  iVar1 = x022_actor_get(0x40);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xffd00000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  *(undefined1 *)(iVar1 + 0x5d) = 4;
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x40,1);
  iVar1 = x022_actor_get(0x41);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xe5000000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  iVar1 = x022_actor_get(0x42);
  *(dword *)(iVar1 + 0xc) = 0xffc00000;
  *(dword *)(iVar1 + 0x10) = 0xe5000000;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  return;
}

ORIG(0x0605E5D0) void f_0605E5D0(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x99e;
  x022_say(0x3d,0x80);
  iVar1 = f_0605E480();
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a0;
    x022_say(0x3d,0x80);
    x022_say(0x3d,0x80);
    (*(code *)0x6088000)(1);
    (*(code *)0x6088000)(2);
    (*(code *)0x6088000)(3);
    (*(code *)0x6088000)(4);
    (*(code *)0x6088000)(5);
    (*(code *)0x6088000)(6);
    (*(code *)0x6088000)(8);
    (*(code *)0x6088000)(9);
    (*(code *)0x6088000)(10);
    (*(code *)0x6088000)(0xb);
    (*(code *)0x6088000)(0xc);
    (*(code *)0x6088000)(0xd);
    (*(code *)0x6088000)(0xe);
    (*(code *)0x6088000)(0xf);
    (*(code *)0x6088000)(0x10);
    (*(code *)0x6088000)(0x11);
    (*(code *)0x6088000)(0x12);
    (*(code *)0x6088000)(0x13);
    x022_say(0x3d,0x80);
    (*(code *)0x6088000)(0x15);
    (*(code *)0x6088000)(0x16);
    (*(code *)0x6088000)(0x17);
    (*(code *)0x6088000)(0x18);
    (*(code *)0x6088000)(0x19);
    (*(code *)0x6088000)(0x1a);
    (*(code *)0x6088000)(0x1b);
    (*(code *)0x6088000)(0x1c);
    (*(code *)0x6088000)(0x1d);
    (*(code *)0x6088000)(0x1e);
    (*(code *)0x6088000)(0x21);
    (*(code *)0x6088000)(0x22);
    (*(code *)0x6088000)(0x23);
    (*(code *)0x6088000)(0x24);
    (*(code *)0x6088000)(0x25);
    (*(code *)0x6088000)(0x26);
    (*(code *)0x6088000)(0x27);
    x022_say(0x3d,0x80);
    (*(code *)0x6088000)(0x1f);
    (*(code *)0x6088000)(0x20);
    (*(code *)0x6088000)(0x28);
    (*(code *)0x6088000)(0x2a);
    (*(code *)0x6088000)(0x2b);
    (*(code *)0x6088000)(0x2c);
    (*(code *)0x6088000)(0x2d);
    (*(code *)0x6088000)(0x2e);
    (*(code *)0x6088000)(0x2f);
    (*(code *)0x6088000)(0x30);
    (*(code *)0x6088000)(0x31);
    (*(code *)0x6088000)(0x32);
    (*(code *)0x6088000)(0x33);
    (*(code *)0x6088000)(0x34);
    (*(code *)0x6088000)(0x36);
    (*(code *)0x6088000)(0x35);
    (*(code *)0x6088000)(0x38);
    (*(code *)0x6088000)(0x37);
    (*(code *)0x6088000)(0x39);
  }
  x022_say(0x3d,0x80);
  return;
}

/* 0x060603D4 (to 0x060604D8) is no function: two far blocks of 0x0605E714, which jumps to them with SHC's long jump
 * (push r13, its literal 0x060603D4 or 0x06060412, jmp @r13, pop r13) for scene rows 2 and 163, and whose code
 * ends in their shared epilogue at 0x06060464. They run in its frame (its locals at @(0,r15) and @(4,r15)), and
 * nothing else refers into them. 0x0605E714's C below does their work itself, so the original code is never run:
 * TAIL (sf3.h, marked 10 Nov 2026), dropped by a relink. (5 Nov 2026: Ghidra's draft of the block as a function of
 * its own read those locals uninitialized; in scene row 163 the hybrid stalled.) */
TAIL(0x060603D4)

ORIG(0x06061AF4) int f_06061AF4(byte *param_1,byte *param_2)
{
  byte bVar1;
  byte bVar2;
  
  do {
    bVar1 = *param_1;
    param_1 = param_1 + 1;
    bVar2 = *param_2;
    param_2 = param_2 + 1;
    if (bVar1 != bVar2) break;
  } while (bVar1 != 0);
  return (uint)bVar1 - (uint)bVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E138(void);

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
s32 f_0605E714(void);

#define DM_F_X032   0x1de                         /* the files (S3's ids; PD: 0x1a1, 0x1a2, 0x196, 0x9e, 0xba) */
#define DM_F_X033   0x1df
#define DM_F_X032B  0x1d3
#define DM_F_C2     0xc2
#define DM_F_EA     0xea
#define DM_ROW_B    0xa3                          /* the rows (PD: 4, 0x14) */
#define DM_ROW_NEXT 0xa4
#define DM_FILE_LOAD s1st_file_load               /* 1ST's loaders (PD: the port's thunks 0x02431290, 0x024312A0, */
#define DM_FILE_WAIT s1st_file_load_wait          /* 0x024312A8) */
#define DM_LOAD_AT   ((s32 (*)())FN1ST(0x06012510))   /* 1ST: a file loaded at (id, address, offset, size) */
#define DM_YESNO    f_0605E480                    /* the file's functions (PD: called at their addresses) */
#define DM_AT_BED   f_0605E510
#define DM_E5D0     f_0605E5D0
#define DM_E584     f_06060584
#define DM_NAMECMP  f_06061AF4
#define DM_FACE_PREFETCH ((s32 (*)())0x060704A4)  /* X022 export 99 */
#define DM_PORTRAITS_CLOSE_ALL ((s32 (*)())0x060704E0)  /* X022 export 104 */
#define DM_PORTRAITS_RESET ((s32 (*)())0x0607048C)  /* X022 export 97 */
#define DM_GS      (*(u8 *volatile *)0x0602A054)    /* X002's game state: +0x10 the row, +0x12 the dream's kind */
#define DM_GS2     (*(u8 *volatile *)0x0602A06C)    /* X002's other block: +4 set to 999 on leaving */
#define DM_FADE_A  (*(volatile u32 *)0x06023AF0)    /* the fade's two parameters */
#define DM_FADE_B  (*(volatile u32 *)0x06023AF4)
#define DM_MSG     (*(volatile u32 *)0x06023B04)    /* the message x022_say says next */
#define DM_PAD     (*(volatile u16 *)0x060214AC)    /* the pad, held */
#define DM_1CFC    (*(volatile u32 *)0x06061CFC)    /* the file's own flags its tasks read */
#define DM_1D00    (*(volatile u32 *)0x06061D00)
#define DM_TALK    (*(volatile u32 *)0x06061D04)    /* 1 while the wise man speaks (x022_say), 0 for a window */
#define DM_SAY()   x022_say(0x3d, 0x80)
#define DM_WIN(m)  x003_msg_window((m), 0x88, 0x28, 0x81)
#define DM_ACT(n)  ((u8 *)x022_actor_get(n))
#define DM_NAME_ENTRY    ((s32 (*)())0x06088000)  /* X032 export 0: a character's name entered (3: cancelled) */
#define DM_MENU_FILE     ((s32 (*)())0x06088024)  /* X032 export 3: the icon menu, from command pos (-1: again) */
#define DM_FILE_MENU     ((s32 (*)())0x06088048)  /* X032 export 6: the file menu (mode, command; -1: back) */
#define DM_SAVE_MENU     ((s32 (*)())0x0608806C)  /* X032 export 9: the save menu */
#define DM_FILES_COUNT   ((s32 (*)())0x06088078)  /* X032 export 10: files counted (which, scenario) */
#define DM_BUP_INIT      ((s32 (*)())0x06088084)  /* X032 export 11: the backup library set up */
#define DM_FILE_LIST     ((s32 (*)())0x060880CC)  /* X032 export 17: the files SFORCE3<n> listed */
#define DM_SCENARIO      ((s32 (*)())0x06088120)  /* X032 export 24: the scenario digit kept */
#define DM_COMPLETE_ANY  ((s32 (*)())0x06088138)  /* X032 export 26: complete saves of scenarios 1-3 */
#define DM_CARRY         ((s32 (*)())0x0602A180)  /* X002 export 32: an earlier scenario's save carried over */
#define DM_SAVE_BUF      0x06097C54                /* X032's word: the save buffer (x032.c SAVE_BUF) */
#define DM_FILE_READ     ((s32 (*)())0x060880F0)  /* X032 export 20: a file read into the save buffer, its device and name kept in
                                                   * the system bytes (x032.c x032_load) */
#define DM_SYS           (*(u8 *volatile *)0x0602A060)  /* X002 data slot 8: the system bytes (+0 a file's name, +12 its device or
                                                   * the save slot, 99 none: x032.c SYS_BYTES) */
#define DM_SU_CARRY      ((s32 (*)())0x060C37C8)  /* X039's su_carry (save_unified.h SU_AT_CARRY): X032's carry of a file, mode 9
                                                   * (x032.c x002_carry) */
#if OPT_CAMPAIGN_SELECT
/* (28 Nov 2026, DECISIONS round 52: the one Gabriel's room of the all-in-one Definitive.) The room is this one, S3's, for every
 * campaign: S1's wake-up lines before the menu, then Begin opens the Campaign select (campsel.c) and the chosen campaign's own
 * opening plays here, in the same room. The lines of S1 and S2 are in this bank's text (X5DREAM) from RL_S1 on: the build
 * appends them from the player's own discs (tools/text/room_lines.py, data/text/room_lines.csv names which). Offsets from the
 * block's first id: S1 disc 0x833-0x848 = wake-up 0-4, told 5-11, names 12-17 (a prompt and a "named" line each), farewell
 * 18-19, Load's closing pair 20-21; S2 disc 0x450-0x468 = told 0-6, the earlier-game prompt 7, names 8-13, farewell 14-15,
 * the lines after an imported game 16-24. RL_SYNC (13 Dec 2026): the Synchronology's own told block, 7 messages 0x9FF-0xA05, the
 * owner's text (data/text/room_lines.csv, source NEW; messages 4 and 5 are S2's disc 0x454 and 0x455, 5 with the owner's comma);
 * the Synchronology's names and farewell are S2's (RL_S2 + 8 and on) */
#define RL_S1            0x9CE
#define RL_S1_SAME       0x9E4          /* S1's "same name as hero n" (disc 0x858) */
#define RL_S2            0x9E5
#define RL_S2_SAME       0x9FE          /* S2's (disc 0x47B) */
#define RL_SYNC          0x9FF          /* the Synchronology's told block, 0x9FF-0xA05 */
#define CAMP_S3          (CAMPSEL_ACT_BANK + 0)
#define CAMP_S1          (CAMPSEL_ACT_BANK + 1)
#define CAMP_S2          (CAMPSEL_ACT_BANK + 2)
#define CAMP_SYNC        CAMPSEL_ACT_SYNC
#define WAKE_SAY1        (RL_S1 + 0)    /* the wake-up before the menu: S1's five lines (IN1) */
#define WAKE_WIN1        (RL_S1 + 1)
#define WAKE_WIN2        (RL_S1 + 2)
#define WAKE_SAY2        (RL_S1 + 3)
#define LOAD_LINE        (RL_S1 + 20)   /* Load's closing pair: S1's for every save (IN4) */
#define TOLD(n)          (told_id + (n))
#define NM(n)            (nm_id + (n))
#define SAME_NAME        same_id
#else
#define WAKE_SAY1        0x968
#define WAKE_WIN1        0x969
#define WAKE_WIN2        0x96a
#define WAKE_SAY2        0x96b
#define LOAD_LINE        0x9b3
#define TOLD(n)          (0x991 + (n))
#define NM(n)            (0x998 + (n))
#define SAME_NAME        0x9cb
#endif
#if OPT_CAMPAIGN_SELECT
#if OPT_SAVE_UNIFIED
/* (dfx2, 22 Dec 2026: D5) dream_import's Scenario 1 route: a unified file read again into X032's save buffer (X032 export 20,
 * x032_load: by the device it keeps in the system bytes +12; an original file's is 99, and X002's carry only reads such a
 * file, so the buffer still holds it) for lines 2's carry: the first carry, X032's mode 9 (su_carry), ended with su_rebuild,
 * which loads X033's bytes over the buffer's first 17,638 bytes. A HELPER in the dead tail of sc_dream_0605E2B8's slot (its
 * C 248 bytes of 288; no option code in it): dream_import's own slot (532 bytes) had no room for it */
HELPER(0x0605E3B0)
ORIG(0x0605E3B0) void dream_reread(void)
{
    u8 *s = DM_SYS;
    if ((s8)s[12] != 99) DM_FILE_READ((s8)s[12], s);
}
#endif

/* (18 Dec 2026, IN5r A; the owner, 28 Nov: "'Begin' should check for a COMPLETE save from S1/2/3 and ask if the player wants to
 * continue") the one previous-adventure check is the room's, at Begin before the Campaign select opens (f_0605E714 below:
 * with a complete Scenario 1 or Scenario 2 record in the memory, S3's own question 0x96D "Would you like to continue your
 * previous adventure?", yes / no; yes: S3's new game and X032's file menu mode 9, every complete record listed, the one
 * picked carried in). It replaces the per-campaign checks after the campaign was chosen (28 Nov 2026, round 52: Scenario 2
 * offered a complete Scenario 1 record, Scenario 3 a complete Scenario 1 or 2 record). This helper does the rest:
 *  lines 0: the record picked, by the scenario digit of its version word 0xF3n0 + k in X032's save buffer (the word at
 *    0x06097C54; with the unified save the carried game's scenario, +0x102, dfx2 below): a Scenario 2 record goes on as
 *    Scenario 3's import in S3's own room (the new game and the carry
 *    with S3's word as done; S3's carry walk f_06060584 and game state +0x102 3 here; the room then says S3's lines): 2. A
 *    Scenario 1 record goes on as Scenario 2's import in S2's own room: the choice byte Scenario 2's (the room then runs the new
 *    game again, its scene the bank portal's, x002.c; S2's version word 0xF321; then lines 2): 1. Any other (a complete
 *    Scenario 3 record: its restart in Scenario 1 is not built): 0, the room asks again
 *  lines 1: S2's nine lines after a carried record
 *  lines 2: the record carried again from the save buffer with S2's word, as X032's mode 9 carries it (su_carry with the
 *    unified save: a unified file's layout and unity; x002_carry_over's S3-only flags then stay out), then S2's walk (S2's
 *    X1DREAM f_0605F84C) and CAMPSEL_IMPORT set for bank_new_game: item k's count
 *    (depot + deals bytes from the record) goes by the carry table {item, flag, limit} into flags (0x0602A108 for a limit
 *    under 16, else 0x0602A0CC), what is not carried is sold at 4/3 of its price into the gold, which goes to the flag bytes
 *    0x6C0-0x6D8 for S2's start; then 500 gold and S1's flags 0x600-0x67E cleared. The table is S3's kind 1 table (0x06061D94 +
 *    0x26: its 60 rows equal S2's at 0x06060F34 on both discs, checked 28 Nov 2026). Debug printing left out.
 * (dfx2, 22 Dec 2026: D4 and D5) The carry of a unified file (su_carry) ends with su_rebuild, which loads X033's bytes over
 * the save buffer's first 17,638 bytes for the class rows: the word read there was X033's 0x00090009 (digit 0), so Begin
 * asked again for every unified COMPLETE file, and a unified Scenario 1 file's second carry would have read X033's bytes.
 * With the unified save lines 0 takes the scenario from the game state's +0x102, which X002's carry copies from the record
 * (S3's own room passes it to its carry walk, f_06060584) and su_rebuild leaves alone, and on the Scenario 1 route reads a
 * unified file again for lines 2's carry (dream_reread above) */
HELPER(0x06060FA4)
ORIG(0x06060FA4) s32 dream_import(int lines)
{
    u8 *pa, *pb;
    s16 *p;
    int gold;
    int id, n, found, total, use;
    u16 *item;
    s32 (*fn)();
    if (lines == 0) {                               /* the record X032's file menu carried in, by its version word (the
                                                     * unified save: by the game state's +0x102) */
#if OPT_SAVE_UNIFIED
        pa = &DM_GS[0x102];                         /* (dfx2) the carried game's scenario: X002's carry copies the record's */
        id = *pa;                                   /* +0x102 (a unified file's word is gone: su_rebuild wrote over it) */
        if (id == 2) {                              /* a Scenario 2 record: Scenario 3's import, S3's carry walk */
            DM_E584(id);
            *pa = 3;
            return 2;
        }
#else
        id = ((u8 *)MEM32(DM_SAVE_BUF))[11] >> 4;   /* the scenario digit of the version word 0xF3n0 + k (buffer +8) */
        if (id == 2) {                              /* a Scenario 2 record: Scenario 3's import, S3's carry walk */
            DM_E584(DM_GS[0x102]);
            DM_GS[0x102] = 3;
            return 2;
        }
#endif
        if (id != 1) return 0;                      /* (a Scenario 3 record: no route yet) */
#if OPT_SAVE_UNIFIED
        dream_reread();                             /* (dfx2) a unified file read again for lines 2's carry */
#endif
        MEM8(CAMPSEL_CHOICE) = CAMP_S2;             /* a Scenario 1 record: Scenario 2's import (the room: the new game again,
                                                     * S2's word, then lines 2): 1 */
        return 1;
    }
    if (lines == 1) {                               /* S2's nine lines after the carried record: three runs of says (+16 one, +18 three, +22
                                                     * two), each followed by a window (+17, +21, +24) */
        id = 16;
        for (n = 0; n < 3; n++) {
            use = n == 1 ? 3 : (n >> 1) + 1;
            DM_TALK = 1;
            DM_MSG = RL_S2 + id;
            for (found = 0; found < use; found++) DM_SAY();
            DM_TALK = 0;
            DM_WIN(RL_S2 + id + use);
            id = id + use + 1;
        }
        return 0;
    }
#if OPT_SAVE_UNIFIED
    DM_SU_CARRY((u8 *)MEM32(DM_SAVE_BUF));          /* lines 2: the record carried again (X032's save buffer, the file as read), with
                                                     * S2's word, as X032's mode 9 carries it (dfx2: a unified file through su_carry) */
#else
    DM_CARRY((u8 *)MEM32(DM_SAVE_BUF));             /* lines 2: the record carried again (X032's save buffer), with S2's word */
#endif
    pa = (u8 *)MEM32(0x0602A390);                   /* read after the record was carried in */
    pb = (u8 *)MEM32(0x0602A39C);
    gold = *(int *)(MEM32(0x0602A054) + 0xc);
#if OPT_FIX_CARRY_ITEM_SHIFT
    *pa = 0;                                        /* item k's count is byte k (the original reads byte k - 1) */
    *pb = 0;
    pa = pa + 1;
    pb = pb + 1;
#endif
    id = 1;
    do {
        found = 0;
        n = 0;
        p = (s16 *)(0x06061D94 + 0x26);
        do {
            if (*p == -1) break;
            n = n + 1;
            if (*p == id) { found = 1; break; }
            p = p + 3;
        } while (n < 0x100);
        total = *pa + *pb;
        item = (u16 *)x002_item_data(id);
        if (found) {
            use = total;
            if (total > p[2]) use = p[2];
            fn = p[2] < 0x10 ? (s32 (*)())0x0602A108 : (s32 (*)())0x0602A0CC;
            fn(p[1], use);
            total = total - use;
        }
        if (!found || total > 0) gold = gold + (int)((u32)(*item * total * 4)) / 3;
        *pa = 0;
        pa = pa + 1;
        *pb = 0;
        pb = pb + 1;
        id = id + 1;
    } while (id <= 0xfe);
    for (n = 0x6c0; n < 0x6e0; n += 8) {            /* the gold's four bytes, low first, to flag bytes 0x6C0, 0x6C8, 0x6D0, 0x6D8 */
        x002_flagbyte_set(n, gold & 0xff);
        gold = (int)((u32)gold >> 8);               /* (dfx2: unsigned, shlr8: the same four low bytes, no library call) */
    }
    *(int *)(MEM32(0x0602A054) + 0xc) = 500;
    for (id = 0x600; id < 0x67f; id++) x002_flag_clear(id);
    MEM8(CAMPSEL_IMPORT) = 1;                       /* bank_new_game keeps the carried records */
    return 1;
}
#endif

ORIG(0x0605E714) s32 f_0605E714(void)
{
  /* funcdiff: --stub 060111C0=0,060120D8=0,060124F4=0,06014090=0,0602A330=0,0602A33C=0,06070000=0,060700E4=0,060700F0=0,060700FC=0,06070108=0,06070150=0x60e0000,0607015C=0,06070198=0,060701B0=0,060701EC=0,0607027C=0,0607048C=0,060704A4=0,060704E0=0,06078000=0,06088000=0,06088024=0,06088048=0,0608806C=0,06088078=0,06088084=0,060880CC=0,06088120=0,06088138=0 --nargs 060111C0=1,060120D8=0,060124F4=0,06014090=0,0602A330=0,0602A33C=0,06070000=1,060700E4=2,060700F0=4,060700FC=1,06070108=2,06070150=1,0607015C=3,06070198=1,060701B0=2,060701EC=2,0607027C=4,0607048C=0,060704A4=1,060704E0=0,06078000=0,06088000=1,06088024=1,06088048=2,0608806C=0,06088078=2,06088084=0,060880CC=1,06088120=0,06088138=0 --stub-captured */
  /* scene_test's automatic stubs, plus X032's exports (0x06088000) and X033's (0x06078000, through x002_new_game):
   * the function loads both itself, the loads are stubbed, so the tests ran whatever the state held there and parted
   * on leftover registers (11 Nov 2026: once x022_say, called through DM_SAY, was stubbed, the runs got that far) */
  s32 told = 0;                                /* @(0,r15): the introduction to a new game told */
  s32 started = 0;                              /* @(4,r15): a new game begun */
  s32 pal = 0;                                  /* (P28, OPT_SCENARIO_COLOURS) the windows' palette: 0 not made here yet, 1 made; at
                                                 * pal_make: where to go on (2 wake:, 3 left:, 4 loaded:, 5 carried:) */
  s32 i, r, sel;
  u32 *task;
  u32 t;
  u8 *gs, *a;
  s16 kind;
  s32 (*fn)();
  s32 m;
#if OPT_CAMPAIGN_SELECT
  s32 camp = 0, told_for = 0, told_id = 0x991, nm_id = 0x998, same_id = 0x9cb, gs102 = 0;
#endif

  (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
  DM_FILE_LOAD(DM_F_X032, 0x06088000);
  DM_FILE_LOAD(DM_F_X033, 0x06078000);
  s1st_wait_frames(1);
  task = (u32 *)0x06024340;
  for (i = 0; i <= 19; i++, task += 2) {
    t = *task & 0xffff0000;
    if ((s32)t >= 0x06043d00 && (s32)t < 0x06048d00) s1st_task_remove(*task);
  }
  s1st_wait_frames(1);
  ((s32 (*)())FN1ST(0x0600DEC0))(1);
  ((s32 (*)())FN1ST(0x0600DEC0))(0x10);
  ((s32 (*)())FN1ST(0x06009D0C))(1, 2);
  ((s32 (*)())FN1ST(0x06009D0C))(5, 1);
#if OPT_FIX_DREAM_ROOM_DOTS
  ((s32 (*)())FN1ST(0x0600CD5C))(0x10);           /* (options.h) BGON's high byte: RBG0's code 0 drawn (the picture's 64 dark-brown dots) */
#else
  ((s32 (*)())FN1ST(0x0600CD5C))(0);
#endif
  ((s32 (*)())FN1ST(0x06009D0C))(-7, 2);
  ((s32 (*)())FN1ST(0x06009D0C))(-5, 1);
  ((s32 (*)())FN1ST(0x06009D0C))(-6, 2);
  ((s32 (*)())0x0600A234)(0, 0);
  WIDE_BARS(1);   /* the PC's widescreen (W2): Gabriel's room, RBG0's 512 x 256 picture (320 wide shown): black side bars */
  s1st_task_add(FN(0x0605E4A8), 0x100);
  for (i = 0; i <= 2; i++) {
    r = s1st_vdp1_slot_find_free();
    ((volatile s32 *)0x06063A5C)[i] = r;
    s1st_vdp1_slot_alloc(r, 0x10, 0x10, 2, ((volatile s32 *)0x06063250)[i], 0x40);
    ((volatile s16 *)0x06063A68)[i] = 0x0e00;
    ((volatile s16 *)0x06063A70)[i] = 0;
    ((volatile s16 *)0x06063A78)[i] = (s16)0xf800;
    ((volatile s32 *)0x06063A84)[i] = 0x280000 + i * 0x40000;
  }
  s1st_task_add(FN(0x0605E2B8), 0x100);
  /* the pad 2 code B + X + Z (lib_xdisc.c sc_dream_0605E3D8, debug mode on): its task only with the debug code (OPT_STRIP_DEBUG) */
  if (OPT_DEBUG_PAD1 || DEBUG_ONLY((*(volatile s8 *)0x06023A10) != 0)) s1st_task_add(FN(0x0605E3D8), 0x100);
  s1st_load_wait();
  x002_cutscene_begin();
  s1st_task_add(FN(0x0605E138), 0x178);
  x002_flag_clear(0x10f);
  a = DM_ACT(DM_GS[0x100]);
  a[0x5c] = 0;
  x022_camera_move(0, -1, 0, 0);
  (*(s16 *volatile *)0x0603CA80)[0] = 0;
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  (*(s16 *volatile *)0x0603CA20)[0] = (*(s16 *volatile *)0x0603CA80)[0];
  (*(s16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  gs = DM_GS;
  kind = *(volatile s16 *)(gs + 0x10);
  if (kind == 2) {                              /* 0x060603D4 (row 2) */
    DM_AT_BED();
    s1st_wait_frames(1);
    DM_1D00 = 0;
    DM_TALK = 1;
    s1st_fade_in(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    DM_MSG = 0x9ca;
    DM_SAY();
    goto menu;
  }
  if (kind == DM_ROW_B) {                       /* 0x06060412 (row 163) */
    DM_AT_BED();
    s1st_wait_frames(1);
    DM_1D00 = 0;
    DM_TALK = 1;
    s1st_fade_in(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    DM_MSG = 0x9cc;
    DM_SAY();
    goto menu;
  }
  kind = *(volatile s16 *)(gs + 0x12);
  if (kind == 2) {                              /* 0x0605FB48 */
    DM_AT_BED();
    s1st_wait_frames(1);
    DM_1D00 = 1;
    DM_TALK = 0;
    s1st_fade_in(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    x022_actor_set_anim(0x3f, 3);
    x022_actor_set_anim(0x40, 3);
    x022_wait(0x14);
    DM_WIN(0x9b5);
    DM_WIN(0x9b6);
    DM_WIN(0x9b7);
    ((s32 (*)())FN1ST(0x0601700C))(0x060620D4, 0x25F00400, 0x200);
    ((s32 (*)())FN1ST(0x06012FF8))(0x060622D4, 0x060B0000);
    s1st_dma_copy(0x25C60000, 0x060B0000, 0x1c20);
    r = s1st_vdp1_slot_find_free();
    s1st_vdp1_slot_alloc(r, 0x78, 0x3c, 2, 0x060B0000, 0x40);
    s1st_task_add(FN(0x0605E06C), 0x100);
    s1st_set_sys_byte(-5, 0x1f);
    s1st_wait_frames(1);
    for (i = 0; i <= 0x1f; i++) {
      s1st_set_sys_byte(-5, (u16)(0x1f - i));
      s1st_wait_frames(1);
    }
    x022_wait(0x1e);
    for (i = 0; i <= 0x707; i++) {
      if (DM_PAD != 0) break;
      s1st_wait_frames(1);
    }
    gs = DM_GS;
    *(volatile s16 *)(gs + 0x10) = 0;
    *(volatile s16 *)(gs + 0x12) = 1;
    *(volatile s32 *)(DM_GS2 + 4) = 999;
    s1st_sound_cmd(0xf0);
    s1st_fade_to_black(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
#if OPT_FIX_DREAM_ROOM_DOTS
    ((s32 (*)())FN1ST(0x0600CD5C))(0);            /* (options.h) every layer's code 0 transparent again, the screen black */
#endif
    x002_cutscene_end();
    WIDE_BARS(0);
    return 0;
  }
  if (kind > 2) {                               /* 0x0605FD24 */
    DM_AT_BED();
    s1st_wait_frames(1);
    DM_1D00 = 1;
    DM_TALK = 0;
    s1st_fade_in(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    s1st_load_wait();
    x022_wait(0x14);
    DM_WIN(0x9b8);
    DM_GS[0xff] = 1;
    gs = DM_GS;
    *(volatile s16 *)(gs + 0x10) = 2;
    *(volatile s16 *)(gs + 0x12) = 10;
    DM_SAVE_MENU();
    DM_GS[0xff] = 0;
    DM_WIN(0x9b9);
    x022_actor_set_anim(0x3f, 4);
    x022_actor_set_anim(0x40, 4);
    x022_actor_set_speed(0x3f, 0x80000, 0x20000);
    x022_actor_set_speed(0x40, 0x80000, 0x20000);
    DM_ACT(0x3f)[0x5d] = 0;
    DM_ACT(0x40)[0x5d] = 0;
    DM_ACT(0x3f)[0x60] = 0;
    DM_ACT(0x40)[0x60] = 0;
    x005_obj_move_to(DM_ACT(0x3f), 0x2c0000, 0x100000, 0);
    x005_obj_move_to(DM_ACT(0x40), 0x2c0000, 0x100000, 0x20000);
    x022_actor_wait_move(0x40);
    *(volatile s32 *)(DM_ACT(0x40) + 0x14) = 0x20000;
    x022_wait(0x1e);
    DM_1D00 = 0;
    x022_wait(0xf);
    DM_1D00 = 1;
    x022_wait(5);
    DM_1D00 = 0;
    x022_wait(10);
    DM_1D00 = 1;
    x022_wait(5);
    DM_1D00 = 0;
    DM_TALK = 1;
    DM_ACT(0x3f)[0x60] = 1;
    DM_ACT(0x40)[0x60] = 1;
    x005_obj_move_to(DM_ACT(0x3f), 0xffc00000, 0xffd00000, 0);
    x005_obj_move_to(DM_ACT(0x40), 0xffc00000, 0xffd00000, 0);
    x022_actor_wait_move(0x40);
    x022_wait(2);
    DM_ACT(0x3f)[0x5d] = 4;
    DM_ACT(0x40)[0x5d] = 4;
    *(volatile s32 *)(DM_ACT(0x3f) + 0x2c) = 0;
    *(volatile s32 *)(DM_ACT(0x40) + 0x2c) = 0;
    DM_MSG = 0x9ba;
    DM_SAY();
    x022_actor_set_anim(0x3f, 3);
    x022_actor_set_anim(0x40, 3);
    DM_SAY();
    DM_SAY();
    DM_SAY();
    DM_SAY();
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(0x9c0);
    DM_WIN(0x9c1);
    DM_1D00 = 1;
    DM_WIN(0x9c2);
    DM_WIN(0x9c3);
    DM_WIN(0x9c4);
    DM_WIN(0x9c5);
    x022_actor_set_anim(0x3f, 6);
    x022_actor_set_anim(0x40, 6);
    DM_ACT(0x3f)[0x5d] = 0;
    DM_ACT(0x40)[0x5d] = 0;
    DM_ACT(0x3f)[0x60] = 0;
    DM_ACT(0x40)[0x60] = 0;
    x005_obj_move_to(DM_ACT(0x3f), 0x2c0000, 0x120000, 0);
    x005_obj_move_to(DM_ACT(0x40), 0x2c0000, 0x120000, 0x20000);
    x022_actor_wait_move(0x40);
    *(volatile s32 *)(DM_ACT(0x40) + 0x14) = 0x20000;
    DM_ACT(0x3f)[0x60] = 1;
    DM_ACT(0x40)[0x60] = 1;
    DM_ACT(0x3f)[0x5d] = 4;
    DM_ACT(0x40)[0x5d] = 4;
    *(volatile s32 *)(DM_ACT(0x3f) + 0x2c) = 0;
    *(volatile s32 *)(DM_ACT(0x40) + 0x2c) = 0;
    DM_WIN(0x9c6);
    x022_actor_set_anim(0x3f, 8);
    x022_actor_set_anim(0x40, 8);
    x022_wait(4);
    *(volatile s32 *)(DM_ACT(0x40) + 0x14) = 0;
    DM_WIN(0x9c7);
    DM_WIN(0x9c8);
    x022_actor_set_anim(0x3f, 5);
    x022_actor_set_anim(0x40, 5);
    DM_WIN(0x9c9);
    x022_actor_set_anim(0x3f, 7);
    x022_actor_set_anim(0x40, 7);
    x022_actor_sprite_mode(0x3f, 1);
    x022_actor_sprite_mode(0x40, 1);
    x022_wait(4);
    x022_actor_set_speed(0x3f, 0x18000, 0xc000);
    x022_actor_set_speed(0x40, 0x18000, 0xc000);
    DM_ACT(0x3f)[0x5d] = 0;
    DM_ACT(0x40)[0x5d] = 0;
    DM_ACT(0x3f)[0x60] = 0;
    DM_ACT(0x40)[0x60] = 0;
    *(volatile s32 *)(DM_ACT(0x3f) + 0x2c) = 0;
    *(volatile s32 *)(DM_ACT(0x40) + 0x2c) = 0;
    x005_obj_move_to(DM_ACT(0x3f), 0x1e0000, 0x400000, 0);
    x005_obj_move_to(DM_ACT(0x40), 0x1e0000, 0x400000, 0x20000);
    x022_wait(4);
    *(volatile s32 *)(DM_ACT(0x40) + 0x14) = 0x20000;
    DM_FILE_WAIT(DM_F_C2, 0);
    x022_wait(10);
    DM_FADE_B = 0x5a;
    s1st_sound_cmd(0xf0);
    ((s32 (*)())FN1ST(0x06014284))(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    ((s32 (*)())FN1ST(0x06009D0C))(5, 0);
    ((s32 (*)())FN1ST(0x06009D0C))(1, 0);
    x002_flag_set(0x10f);
    x002_flag_set(0x113);
    ((s32 (*)())FN1ST(0x06010BA8))();
    DM_FILE_WAIT(DM_F_C2, 0x25C30000);
    s1st_task_add(FN(0x0605E094), 0x100);
    s1st_sound_cmd(0x46);
    x022_wait(1);
    s1st_fade_in(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    DM_FILE_LOAD(DM_F_EA, 0);
    x022_wait(0x3c);
    DM_FILE_WAIT(DM_F_EA, 0x06090000);
    s1st_dma_copy(0x25F00800, 0x06090000, 0x200);
    s1st_dma_copy(0x25E00000, 0x06090200, 0x1e000);
    s1st_wait_frames(1);
    ((s32 (*)())FN1ST(0x06009D0C))(5, 1);
    ((s32 (*)())FN1ST(0x0600CD5C))(0);
    for (i = 0; i <= 0x1e; i++) {
      s1st_set_sys_byte(-7, (u16)i);
      s1st_wait_frames(2);
    }
    s1st_task_remove(FN(0x0605E094));
    r = 0;
    for (i = 0; i <= 0x707; i++) {
      if (DM_PAD != 0) { r = 1; break; }
      s1st_wait_frames(1);
    }
    *(volatile s16 *)(DM_GS + 0x10) = r ? 0 : DM_ROW_NEXT;
    *(volatile s16 *)(DM_GS + 0x12) = 1;
    *(volatile s32 *)(DM_GS2 + 4) = 999;
    s1st_sound_cmd(0xf0);
    DM_FADE_B = 0x3c;
    s1st_fade_to_black(DM_FADE_A, DM_FADE_B);
    s1st_fade_wait();
    x002_flag_clear(0x10f);
    x002_flag_clear(0x113);
    x002_cutscene_end();
    WIDE_BARS(0);
    return 0;
  }

  /* (P28) the System window settings before the room fades in (the block at menu:, then back here) */
  if (OPT(SCENARIO_COLOURS)) {
    pal = 2;
    goto menu;
  }
wake:
  /* the introduction: the two at the bed (actors 0x3f, 0x40) and the wise man's two lights (0x41, 0x42); a
     button (0xf00) skips to its end */
  a = DM_ACT(0x3f);
  *(volatile s32 *)(a + 0xc) = 0xffc00000;
  *(volatile s32 *)(a + 0x10) = 0xa00000;
  *(volatile s32 *)(a + 0x14) = 0;
  *(volatile s32 *)(a + 0x3c) = 0x80000000;
  *(volatile s32 *)(a + 0x40) = 0x80000000;
  *(volatile s32 *)(a + 0x44) = 0x80000000;
  a = DM_ACT(0x40);
  *(volatile s32 *)(a + 0xc) = 0xffc00000;
  *(volatile s32 *)(a + 0x10) = 0xa00000;
  *(volatile s32 *)(a + 0x14) = 0;
  *(volatile s32 *)(a + 0x3c) = 0x80000000;
  *(volatile s32 *)(a + 0x40) = 0x80000000;
  *(volatile s32 *)(a + 0x44) = 0x80000000;
  x022_actor_set_anim(0x3f, 1);
  x022_actor_set_anim(0x40, 1);
  a = DM_ACT(0x41);
  *(volatile s32 *)(a + 0xc) = 0x100000;
  *(volatile s32 *)(a + 0x10) = 0x200000;
  *(volatile s32 *)(a + 0x14) = 0;
  *(volatile s32 *)(a + 0x3c) = 0x80000000;
  *(volatile s32 *)(a + 0x40) = 0x80000000;
  *(volatile s32 *)(a + 0x44) = 0x80000000;
  a = DM_ACT(0x42);
  *(volatile s32 *)(a + 0xc) = 0x100000;
  *(volatile s32 *)(a + 0x10) = 0x200000;
  *(volatile s32 *)(a + 0x14) = 0;
  *(volatile s32 *)(a + 0x3c) = 0x80000000;
  *(volatile s32 *)(a + 0x40) = 0x80000000;
  *(volatile s32 *)(a + 0x44) = 0x80000000;
  x022_actor_set_anim(0x41, 2);
  x022_actor_set_anim(0x42, 2);
  s1st_wait_frames(1);
  DM_1D00 = 1;
  DM_1CFC = 1;
  s1st_fade_in(DM_FADE_A, DM_FADE_B);
  s1st_fade_wait();
  s1st_load_wait();
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0xf);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  x022_actor_set_anim(0x41, 3);
  x022_actor_set_anim(0x42, 3);
  s1st_wait_frames(3);
  x022_actor_set_speed(0x41, 0x100000, 0x20000);
  x022_actor_set_speed(0x42, 0x100000, 0x20000);
  DM_ACT(0x41)[0x5d] = 0;
  DM_ACT(0x42)[0x5d] = 0;
  x005_obj_move_to(DM_ACT(0x41), 0xffc00000, 0x1400000, 0x800000);
  x005_obj_move_to(DM_ACT(0x42), 0xffc00000, 0x1400000, 0x800000);
  x022_wait(0xf);
  x022_actor_set_speed(0x3f, 0x100000, 0x10000);
  x022_actor_set_speed(0x40, 0x100000, 0x10000);
  DM_ACT(0x3f)[0x5d] = 0;
  DM_ACT(0x40)[0x5d] = 0;
  DM_ACT(0x3f)[0x60] = 1;
  DM_ACT(0x40)[0x60] = 1;
  x022_actor_set_anim(0x3f, 2);
  x022_actor_set_anim(0x40, 2);
  *(volatile s32 *)(DM_ACT(0x40) + 0x14) = 0x20000;
  x005_obj_move_to(DM_ACT(0x3f), 0xffc00000, 0xffd00000, 0);
  x005_obj_move_to(DM_ACT(0x40), 0xffc00000, 0xffd00000, 0);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(10);
  x022_actor_set_speed(0x3f, 0x80000, 0x40000);
  x022_actor_set_speed(0x40, 0x80000, 0x40000);
  x022_wait(9);
  x022_actor_set_speed(0x3f, 0x60000, 0x30000);
  x022_actor_set_speed(0x40, 0x60000, 0x30000);
  x022_wait(8);
  x022_actor_set_speed(0x3f, 0x40000, 0x20000);
  x022_actor_set_speed(0x40, 0x40000, 0x20000);
  x022_wait(7);
  x022_actor_set_speed(0x3f, 0x20000, 0x10000);
  x022_actor_set_speed(0x40, 0x20000, 0x10000);
  x022_wait(6);
  x022_actor_set_speed(0x3f, 0x10000, 0);
  x022_actor_set_speed(0x40, 0x10000, 0);
  x022_actor_wait_move(0x41);
  if (DM_PAD & 0xf00) goto skip;
  DM_ACT(0x3f)[0x5d] = 4;
  DM_ACT(0x40)[0x5d] = 4;
  x022_wait(0x1e);
  x022_actor_set_anim(0x3f, 3);
  x022_actor_set_anim(0x40, 3);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  x022_actor_set_anim(0x3f, 4);
  x022_actor_set_anim(0x40, 4);
  x022_actor_set_speed(0x3f, 0x80000, 0x20000);
  x022_actor_set_speed(0x40, 0x80000, 0x20000);
  DM_ACT(0x3f)[0x5d] = 0;
  DM_ACT(0x40)[0x5d] = 0;
  DM_ACT(0x3f)[0x60] = 0;
  DM_ACT(0x40)[0x60] = 0;
  x005_obj_move_to(DM_ACT(0x3f), 0x2c0000, 0x100000, 0);
  x005_obj_move_to(DM_ACT(0x40), 0x2c0000, 0x100000, 0x20000);
  x022_actor_wait_move(0x40);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  DM_1D00 = 0;
  DM_ACT(0x3f)[0x60] = 1;
  DM_ACT(0x40)[0x60] = 1;
  x005_obj_move_to(DM_ACT(0x3f), 0xffc00000, 0xffd00000, 0);
  x005_obj_move_to(DM_ACT(0x40), 0xffc00000, 0xffd00000, 0);
  x022_actor_wait_move(0x40);
  x022_wait(2);
  DM_ACT(0x3f)[0x5d] = 4;
  DM_ACT(0x40)[0x5d] = 4;
  *(volatile s32 *)(DM_ACT(0x3f) + 0x2c) = 0;
  *(volatile s32 *)(DM_ACT(0x40) + 0x2c) = 0;
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
  x022_actor_set_anim(0x3f, 3);
  x022_actor_set_anim(0x40, 3);
  if (DM_PAD & 0xf00) goto skip;
  x022_wait(0x1e);
skip:                                           /* 0x0605EE56 */
  DM_1D00 = 0;
  DM_AT_BED();
  DM_TALK = 1;
  DM_MSG = WAKE_SAY1;
  DM_SAY();
  if (DM_PAD & 0x800) goto menu;
  DM_TALK = 0;
  DM_WIN(WAKE_WIN1);
  if (DM_PAD & 0x800) goto menu;
  x022_actor_set_anim(0x3f, 3);
  x022_actor_set_anim(0x40, 3);
  DM_WIN(WAKE_WIN2);
  if (DM_PAD & 0x800) goto menu;
  DM_1CFC = 0;
  DM_TALK = 1;
  DM_MSG = WAKE_SAY2;
  DM_SAY();
  if (DM_PAD & 0x800) goto menu;
  DM_SAY();

menu:                                           /* 0x0605EEF0 */
  /* (P28, 14 Dec 2026, the owner: "the Gabriel text should always be System colour, until a save is chosen that belongs to a
   * particular Hero. 'Begin' should always remain system colour text.") With OPT_SCENARIO_COLOURS the room's windows are in the
   * System settings whenever its menu is up and from the introduction on: the game state's Window Colour, Brightness and
   * Transparency (+0xF5, +0xF6, +0xF9) are the main menu Options' (SF3GLOBAL's resident copy, once a file was read or written)
   * or else the build's System rows (CFG_START_WIN_*), and the windows' palette is made from them once (the chapter file's first
   * 0x800 bytes, X003 export 41, as Load does). Before, the room showed the title's palette (X1OPMOV, X003 export 1): the
   * power-on new game's settings (X001 through X033: Scenario 3's start colour) when no SF3GLOBAL file was read, or after a
   * completed record's Continue (row 2 / 163) that record's. A save loaded with Load makes the palette from its own settings
   * (below: the closing lines in that scenario's colour); a new game keeps the System palette through the room's lines (Begin,
   * the Campaign select, the names) and takes its own scenario's at leave: (or at the bank switch, bank_new_game). Rewritten at
   * every return here, so the Campaign select's Options show the System values after a name entry was cancelled (X033 wrote the
   * new game's) */
  if (OPT(SCENARIO_COLOURS)) {
    gs = DM_GS;
    a = (u8 *)SG_RAM_OPT;
    if (OPT(SAVE_UNIFIED) && MEM32(SG_RAM) == SG_MAGIC) {
      gs[0xF5] = a[SG_O_COLOUR];
      gs[0xF6] = a[SG_O_BRIGHT];
      gs[0xF9] = a[SG_O_TRANS];
    } else {
      gs[0xF5] = OPT(CFG_START_WIN_COLOUR);
      gs[0xF6] = OPT(CFG_START_WIN_BRIGHT);
      gs[0xF9] = OPT(CFG_START_WIN_TRANS);
    }
    if (pal != 1) {
pal_make:                                       /* (P28) the windows' palette from the game state: with OPT_SCENARIO_COLOURS
                                                 * Load's, a carried game's and leave:'s come here too (one site, for its slot) */
      DM_LOAD_AT(x002_chapter_file_id(), 0x0606325C, 0, 0x800);
      x003_window_palette(0x0606325C);
      r = pal;
      pal = 1;
      if (r == 2) goto wake;
      if (r == 3) goto left;
      if (r == 4) goto loaded;
      if (r == 5) goto carried;
    }
  }
  DM_BUP_INIT();
  do {
    DM_SCENARIO();
#if OPT_SAVE_UNIFIED && BANK_ALL
    /* (13 Dec 2026, the owner: "It should default to 'Continue' if save data exists") the all-in-one's Continue lists every
     * scenario's games and the Synchronology's (x032_fm_setup: FM_SCEN 4), so the cursor starts on it when any is there; the
     * original count is this scenario's files only (SF3DEF3 / SFORCE33 in S3's room): an S1, S2 or SF3SYNC save left it on
     * Begin (docs/OPEN_ISSUES.md O28) */
    r = DM_FILES_COUNT(4, 0);
#else
    r = DM_FILES_COUNT(1, (*(volatile u32 *)DM_GS & 0xf0) >> 4);
#endif
    s1st_task_add(FN(0x0605E424), 0x100);
    sel = DM_MENU_FILE(r > 0);
    s1st_task_remove(FN(0x0605E424));
    s1st_wait_frames(3);
  } while (sel == -1);
  if (sel == 1) {                               /* 0x0605F9E0: a save continued */
    DM_1CFC = DM_FILE_MENU(0, sel);
    s1st_debug_print_dec(DM_1CFC, 10, 10);
    if (DM_1CFC == (u32)-1) goto menu;
    if (OPT(SCENARIO_COLOURS)) {                /* (P28) the save's palette at pal_make: */
      pal = 4;
      goto pal_make;
    }
    DM_LOAD_AT(x002_chapter_file_id(), 0x0606325C, 0, 0x800);
    x003_window_palette(0x0606325C);
loaded:
    if (DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) != 0 && (*(volatile u16 *)0x060214BA) != 0) {
      DM_NAME_ENTRY(0);
      DM_NAME_ENTRY(0x14);
      DM_NAME_ENTRY(7);
    }
    DM_1CFC = 1;
    DM_TALK = 1;
    m = LOAD_LINE;
    DM_MSG = m;
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(m + 1);
    goto leave;
  }
  if (sel == 2 || sel == 3) {                   /* 0x0605FA6C */
    DM_FILE_MENU(0, sel);
    goto menu;
  }
  if (sel != 0) goto leave;                     /* the jump table's default */

  /* 0x0605EFB8: a new game */
#if OPT_CAMPAIGN_SELECT
  /* (18 Dec 2026, IN5r A) Begin first asks the one previous-adventure question (dream_import): a complete Scenario 1 record
   * carried in goes on to Scenario 2's lines, a Scenario 2 record to Scenario 3's, without the list (the choice byte set there).
   * Otherwise (28 Nov 2026, round 52) Begin opens the Campaign select over this room (X032's windows are closed), X033 loaded
   * again into the overlay's place; cancel (CAMPSEL_BACK) returns to the menu (IN7). Its choice byte then says which
   * campaign's opening plays here: X002's new game (below) reads it for the scene the room leaves to; no campaign asks for an
   * earlier game after it */
  MEM8(CAMPSEL_IMPORT) = 0;
  for (;;) {                                      /* complete Scenario 1 and Scenario 2 records: S3's own question */
    if (DM_FILES_COUNT(2, 2) + DM_FILES_COUNT(2, 3) == 0) break;
    DM_TALK = 0;
    DM_WIN(0x96d);
    if (DM_YESNO() != 0) break;
    MEM8(CAMPSEL_CHOICE) = CAMP_S3;
    x002_new_game();
    if (DM_FILE_MENU(0, 9) == -1) continue;
    started = dream_import(0);                    /* by the record's scenario (a Scenario 3 record: 0, the question again) */
    if (started) break;
  }
  if (!started && CAMPSEL_FILE) {
    r = CAMPSEL_OPEN(0);
    DM_FILE_LOAD(DM_F_X033, 0x06078000);
    s1st_load_wait();
    MEM32(0x0603C64C) = 0;                        /* X003's message ring: its index back at 0 (x003_msg_window leaves it where the
                                                   * last text ended, textbug hand-over 28 Nov 2026), the list's windows gone */
    if (r == CAMPSEL_BACK) goto menu;
  }
  camp = MEM8(CAMPSEL_CHOICE);
  told_id = camp == CAMP_S1 ? RL_S1 + 5 : camp == CAMP_S2 ? RL_S2 : camp == CAMP_SYNC ? RL_SYNC : 0x991;
  nm_id = camp == CAMP_S1 ? RL_S1 + 12 : camp == CAMP_S2 || camp == CAMP_SYNC ? RL_S2 + 8 : 0x998;
  same_id = camp == CAMP_S1 ? RL_S1_SAME : camp == CAMP_S2 || camp == CAMP_SYNC ? RL_S2_SAME : 0x9cb;
  if (camp != told_for) told = 0;                 /* each campaign's own told lines, once a campaign */
  if (started != 2) {                             /* (a Scenario 1 record: the new game again, as Scenario 2's room has it) */
    x002_new_game();
    if (camp == CAMP_S1 || camp == CAMP_S2) {     /* the scenario's own version word (the new game's X033 wrote S3's): its */
      MEM32(DM_GS) = camp == CAMP_S1 ? 0xF310 : 0xF321;     /* file menu and carry read the digit (campsel.c cs_word) */
      DM_SCENARIO();
    }
    if (started) dream_import(2);                 /* the record carried again with S2's word, then S2's walk */
  }
#else
  for (;;) {
    x002_new_game();
    if (DM_COMPLETE_ANY() == 0) break;
    DM_TALK = 0;
    DM_WIN(0x96d);
    if (DM_YESNO() != 0) break;
    if (DM_FILE_MENU(0, 9) != -1) {
      DM_E584(DM_GS[0x102]);
      DM_GS[0x102] = 3;
      started = 1;
      break;
    }
  }
#endif
  if (started) {
    if (OPT(SCENARIO_COLOURS)) {                /* (P28) the carried file's palette at pal_make: */
      pal = 5;
      goto pal_make;
    }
    DM_LOAD_AT(x002_chapter_file_id(), 0x0606325C, 0, 0x800);
    x003_window_palette(0x0606325C);
carried:
#if OPT_CAMPAIGN_SELECT
    if (camp == CAMP_S2) {                        /* S2's lines after a carried Scenario 1 record */
      dream_import(1);
      goto leave;
    }
#endif
    x033_earlier_force();
    DM_TALK = 1;
    DM_MSG = 0x9aa;
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(0x9ab);
    DM_TALK = 1;
    DM_MSG = 0x9ac;
    DM_SAY();
    DM_SAY();
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(0x9af);
    DM_TALK = 1;
    DM_MSG = 0x9b0;
    DM_SAY();
    DM_MSG = 0x9b1;
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(0x9b2);
    goto leave;
  }
  if (told == 0) {                              /* 0x0605F112 */
    DM_1CFC = 1;
    DM_TALK = 1;
    DM_MSG = TOLD(0);
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(TOLD(1));
    DM_TALK = 1;
    DM_MSG = TOLD(2);
    DM_SAY();
    DM_1CFC = 0;
    DM_SAY();
    DM_1CFC = 1;
    DM_SAY();
    DM_TALK = 0;
    DM_WIN(TOLD(5));
    DM_TALK = 1;
    DM_MSG = TOLD(6);
    DM_SAY();
    told = 1;
  }
#if OPT_CAMPAIGN_SELECT
  told_for = camp;
#endif
  DM_1CFC = 0;                                  /* 0x0605F184: the three names */
  DM_FACE_PREFETCH(x002_portrait_id(0));
  DM_FACE_PREFETCH(x002_portrait_id(0x14));
  DM_FACE_PREFETCH(x002_portrait_id(7));
  s1st_wait_frames(10);
  DM_MSG = NM(0);
  DM_SAY();
  x022_portrait_open(0, 0xa0, 100, 0x80);
  x022_portrait_set(0, 0x1000);
  DM_SAY();
  r = DM_YESNO();
  x022_portrait_close(0);
  if (r == 0) goto ask20;
name0:                                          /* 0x0605F1E8 */
  if (DM_NAME_ENTRY(0) == 3) {
    DM_PORTRAITS_CLOSE_ALL();
    DM_PORTRAITS_RESET();
    goto menu;
  }
ask20:                                          /* 0x0605F204 */
  DM_MSG = NM(2);
  DM_SAY();
  x022_portrait_open(0x14, 0xa0, 100, 0x80);
  x022_portrait_set(0x14, 0x1000);
  DM_SAY();
  r = DM_YESNO();
  x022_portrait_close(0x14);
  if (r == 0) goto ask7;
name20:                                         /* 0x0605F240 */
  if (DM_NAME_ENTRY(0x14) == 3) goto name0;
  r = x002_get_unit_record(0x14);
  if (DM_NAMECMP((u8 *)x002_get_unit_record(0), (u8 *)r) != 0) goto ask7;
  x003_msg_arg_set(1, 5);
  DM_MSG = SAME_NAME;
  DM_SAY();
  goto name20;
ask7:                                           /* 0x0605F2E4 */
  DM_MSG = NM(4);
  DM_SAY();
  x022_portrait_open(7, 0xa0, 100, 0x80);
  x022_portrait_set(7, 0x1000);
  DM_SAY();
  r = DM_YESNO();
  x022_portrait_close(7);
  if (r == 0) goto named;
name7:                                          /* 0x0605F320 */
  if (DM_NAME_ENTRY(7) == 3) goto name20;
  r = x002_get_unit_record(7);
  if (DM_NAMECMP((u8 *)x002_get_unit_record(0), (u8 *)r) == 0) {
    m = 1;
  } else {
    r = x002_get_unit_record(7);
    if (DM_NAMECMP((u8 *)x002_get_unit_record(0x14), (u8 *)r) != 0) goto named;
    m = 2;
  }
  x003_msg_arg_set(m, 5);
  DM_MSG = SAME_NAME;
  DM_SAY();
  goto name7;
named:                                          /* 0x0605F37C */
  r = -1;
#if OPT_CAMPAIGN_SELECT
  if (camp != CAMP_S1)                          /* S1's own room has none (S2's calls it here, as this does) */
#endif
  x033_earlier_force();
#if OPT_CAMPAIGN_SELECT
  /* (30 Nov 2026, round 57 IN10) the questionnaire is asked here for S2 and S3 whatever the retail debug byte is (an imported
   * complete earlier game left this room above): the yes / no first (S3's 0x96E), then S3's own questions, S2 the S1 part
   * only; the Synchronology and S1 ask nothing */
  gs102 = DM_GS[0x102];
  if (camp != CAMP_S1 && camp != CAMP_SYNC) {
#else
  if (DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) != 0) {
#endif
    DM_TALK = 0;
    DM_WIN(0x96e);
    r = DM_YESNO();
  }
  if (r == 0) {                                 /* the questions: the earlier scenarios' choices */
    DM_TALK = 1;
    DM_MSG = 0x96f;
    DM_SAY();
    DM_GS[0x102] = 1;
    DM_SAY();
    if (DM_YESNO() == 0) { x002_force_join(4); x002_flag_clear(0x413); }
    else x002_flag_set(0x413);
    DM_GS[0x102] = 2;
    DM_SAY();
    if (DM_YESNO() == 0) {
      x002_force_nibble_set(0x94, 0);
      x002_force_join(0x24);
      x002_flag_clear(0x412);
    } else {
      x002_force_nibble_set(0x90, 0);
      x002_force_join(0x25);
      x002_flag_set(0x412);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x405);
    else x002_flag_clear(0x405);
    DM_GS[0x102] = 1;
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(6);
    DM_SAY();
    fn = DM_YESNO() == 0 ? x002_flag_clear : x002_flag_set;
    fn(0x423);
    fn(0x424);
    fn(0x425);
    fn(0x426);
    fn(0x427);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x45e);
    else x002_flag_clear(0x45e);
    DM_SAY();
    if (DM_YESNO() == 0) { x002_force_join(0xb); fn = x002_flag_set; }
    else fn = x002_flag_clear;
    fn(0x42e);
    fn(0x859);
    DM_SAY();
    if (DM_YESNO() == 0) {
      x002_force_join(0xb);
      x002_flag_set(0x461);
      x002_flag_set(0x462);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0xd);
    if (x002_flag_test(0x45e) == 0) {
      x002_flag_clear(0x463);
      x002_flag_clear(0x46f);
      x002_flag_clear(0x46d);
      DM_MSG = DM_MSG + 2;
    } else {
      DM_SAY();
      if (DM_YESNO() == 0) {
        x002_flag_set(0x463);
        x002_flag_set(0x46f);
        DM_SAY();
        if (DM_YESNO() == 0) {
          x002_force_join(0xe);
          x002_flag_set(0x46d);
        }
      } else {
        x002_flag_clear(0x463);
        x002_flag_clear(0x46f);
        x002_flag_clear(0x46d);
        DM_MSG = DM_MSG + 1;
      }
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0xf);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x489);
    else x002_flag_clear(0x489);
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x10);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x518);
    else x002_flag_clear(0x518);
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x11);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x52d);
    else x002_flag_clear(0x52d);
#if OPT_CAMPAIGN_SELECT
    if (camp == CAMP_S2) {                      /* S2 asks S1's questions only: the force state as it was */
      DM_GS[0x102] = gs102;
      goto farewell;
    }
#endif
    DM_GS[0x102] = 2;
    DM_SAY();
    if (DM_YESNO() == 0) {
      x002_force_join(0x18);
      DM_SAY();
      if (DM_YESNO() == 0) x002_force_join(0x19);
    } else {
      DM_MSG = DM_MSG + 1;
    }
    if (x002_flag_test(0x405) == 0) {
      DM_MSG = DM_MSG + 1;
    } else {
      DM_SAY();
      if (DM_YESNO() == 0) x002_force_join(0x1a);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x81b);
    else x002_flag_clear(0x81b);
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x1c);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x831);
    else x002_flag_clear(0x831);
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x1e);
    DM_SAY();
    fn = DM_YESNO() == 0 ? x002_flag_clear : x002_flag_set;
    fn(0x88a);
    fn(0x88c);
    fn(0x88d);
    DM_SAY();
    if (DM_YESNO() == 0) {
      x002_flag_clear(0x88e);
      x002_force_join(0x21);
    } else {
      x002_flag_set(0x88e);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_clear(0x88b);
    else x002_flag_set(0x88b);
    if (x002_flag_test(0x88a) != 0) {
      DM_MSG = DM_MSG + 1;
    } else {
      DM_SAY();
      if (DM_YESNO() == 0) x002_force_join(0x22);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x23);
    if (x002_flag_test(0x831) == 0) {
      DM_MSG = DM_MSG + 1;
    } else {
      DM_SAY();
      if (DM_YESNO() == 0) x002_force_join(0x26);
    }
    DM_SAY();
    if (DM_YESNO() == 0) x002_force_join(0x27);
    DM_SAY();
    if (DM_YESNO() == 0) x002_flag_set(0x944);
    else x002_flag_clear(0x944);
    DM_SAY();
    x002_flag_set(0x16f);
    DM_GS[0x102] = 3;
#if !OPT_CAMPAIGN_SELECT
    DM_E5D0();                                  /* S3's 'name everyone?' (0x99E): not asked in the one room (round 61 RM1), as if No */
#endif
  }
#if OPT_CAMPAIGN_SELECT
farewell:
  m = camp == CAMP_S1 ? RL_S1 + 18 : camp == CAMP_S2 || camp == CAMP_SYNC ? RL_S2 + 14 : 0x9a8;   /* the Synchronology's: S2's, naming Medion (round 58 IN9) */
  DM_MSG = m;
  DM_SAY();
  DM_TALK = 0;
  DM_WIN(m + 1);
#else
  m = 0x9a8;                                    /* 0x0605F9CA */
  DM_MSG = m;
  DM_SAY();
  DM_TALK = 0;
  DM_WIN(m + 1);
#endif

leave:                                          /* 0x0605FA78 */
  s1st_sound_cmd(DM_GS[0xfd] != 0 ? 0xf4 : 0xf5);
  (*(volatile u32 *)0x060214CC) = *(volatile u32 *)(DM_GS + 4);
  *(volatile s32 *)(DM_GS2 + 4) = 999;
  s1st_fade_to_black(DM_FADE_A, DM_FADE_B);
  s1st_sound_cmd(0xf0);
  DM_FILE_LIST(DM_GS[0x102]);
  DM_FILE_WAIT(DM_F_X032B, 0x06088000);
  s1st_fade_wait();
#if OPT_FIX_DREAM_ROOM_DOTS
  ((s32 (*)())FN1ST(0x0600CD5C))(0);              /* (options.h) every layer's code 0 transparent again, the screen black */
#endif
  /* (P28) a new game that stays in this bank (Scenario 3; no earlier game carried in: `started` made the palette from that
   * file's settings): its own start settings' palette, which X033's new game wrote, now that the screen is black. Scenario
   * 1 / 2, the Premium Disc and the Synchronology get theirs at the bank switch (banks.c bank_new_game) */
  if (OPT(SCENARIO_COLOURS) && !sel && !started) {
#if OPT_CAMPAIGN_SELECT
    if (camp == CAMP_S3 || !camp)
#endif
    {
      pal = 3;
      goto pal_make;
    }
  }
left:
  WIDE_BARS(0);
  return 0;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605E06C) void sc_list_draw_0605E06C(void)
{
    s1st_05544(0x06061B50, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605E094) void sc_list_draw_0605E094(void)
{
    s1st_05544(0x06061B70, MEM32(0x06023A18) + 0xA0000);
}

#if OPT_FIX_CARRY_ITEM_SHIFT
/* FIX_CARRY_ITEM_SHIFT: the import of a finished game's carried items (the library's sc_dream_06060584 with the
 * tables starting at byte 1, so item k reads byte k; this file only, the library copy is the original's) */
ORIG(0x06060584) int f_06060584_carry(int kind)
{
    u8 *pa = (u8 *)MEM32(0x0602A390);               /* the depot, a byte per item id (S1 and S2 saves) */
    u8 *pb = (u8 *)MEM32(0x0602A39C);               /* the deals */
    s16 *list = 0, *p;
    int gold = *(int *)(MEM32(0x0602A054) + 0xc);
    int id, n, found, total, use;
    u16 *item;
    s32 (*fn)();

    if (kind == 1) {
        s1st_debug_print(0x0606055C, 0x14, 10);
        list = (s16 *)(0x06061D94 + 0x26);          /* the carry table: {item, flag, limit} until -1 */
    }
    if (kind == 2) {
        s1st_debug_print(0x06060564, 0x14, 10);
        list = (s16 *)0x06061F28;
    }
    if (list == 0) return 0;
    *pa = 0;                                        /* item 0's byte, cleared as the original did */
    *pb = 0;
    pa = pa + 1;
    pb = pb + 1;
    id = 1;
    do {
        found = 0;
        n = 0;
        p = list;
        do {
            if (*p == -1) break;
            n = n + 1;
            if (*p == id) { found = 1; break; }
            p = p + 3;
        } while (n < 0x100);
        total = *pa + *pb;
        s1st_debug_print_dec(*pa, 10, 8);
        s1st_debug_print_dec(*pb, 10, 9);
        item = (u16 *)x002_item_data(id);
        s1st_debug_print_dec(id, 10, 10);
        s1st_debug_print(0x0606056C, 10, 10);
        if (found) {
            use = total;
            if (p[2] < total) use = p[2];
            if (p[2] < 0x10) {
                s1st_debug_print_dec(use, 10, 0xb);
                s1st_debug_print(0x06060574, 10, 0xb);
                fn = (s32 (*)())0x0602A108;
            } else {
                s1st_debug_print_dec(use, 10, 0xb);
                s1st_debug_print(0x0606057C, 10, 0xb);
                fn = (s32 (*)())0x0602A0CC;
            }
            total = total - use;
            fn(p[1], use);
        } else {
            s1st_debug_print_dec(total, 10, 0xb);
        }
        if (!found || total > 0) gold = gold + (int)((u32)(total * *item * 4)) / 3;
        id = id + 1;
        *pa = 0;
        pa = pa + 1;
        *pb = 0;
        pb = pb + 1;
    } while (id < 0xff);
    if (kind == 1) {
        x002_flagbyte_set(0x6c0, gold & 0xff);
        x002_flagbyte_set(0x6c8, (gold >> 8) & 0xff);
        x002_flagbyte_set(0x6d0, (gold >> 16) & 0xff);
        x002_flagbyte_set(0x6d8, (gold >> 24) & 0xff);
    }
    if (kind == 2) {
        x002_flagbyte_set(0x9e0, gold & 0xff);
        x002_flagbyte_set(0x9e8, (gold >> 8) & 0xff);
        x002_flagbyte_set(0x9f0, (gold >> 16) & 0xff);
        x002_flagbyte_set(0x9f8, (gold >> 24) & 0xff);
    }
    *(int *)(MEM32(0x0602A054) + 0xc) = 500;
    for (id = 0x600; id < 0x67f; id++) x002_flag_clear(id);
    x002_flagbyte_set(0x180, 0);
    x002_flagbyte_set(0x188, 0);
    x002_flagbyte_set(400, 0);
    x002_flagbyte_set(0x198, 0);
    x002_flagbyte_set(0x1a0, 0);
    x002_flagbyte_set(0x1a8, 0);
    x002_flagbyte_set(0x1b0, 0);
    x002_flagbyte_set(0x1b8, 0);
    return 0;
}
#endif

/* The pad code B + X + Z (lib_xdisc.c sc_dream_0605E3D8's copy at 0x0605E3D8) read on pad 1 as well as pad 2 (OPT_DEBUG_PAD1, the
 * Tweak Retail debug mode; the user, 23 Nov 2026: "Have the controller combination work for controller 1 since it's an enabled
 * option so the controller 2 barrier is unneccessary"): pad 1's held word 0x060214AC has the buttons as pad 2's 0x060214BA does.
 * The rest is the original's: debug mode off, then the byte, 0x06023AC2, SGL 0x06009D0C(3, 6) and sound 0x246 */
#if OPT_DEBUG_PAD1
ORIG(0x0605E3D8) void dream_debug_code(void)
{
  if (((*(volatile u8 *)0x06023A1E) == ' ') && ((*(volatile u16 *)0x060214BA) == 0x150 || (*(volatile u16 *)0x060214AC) == 0x150)) {
    (*(volatile u8 *)0x06023A1E) = 1;
    (*(volatile u8 *)0x06023AC2) = 1;
    ((s32 (*)())FN1ST(0x06009D0C))(3, 6);
    s1st_sound_cmd(0x246);
  }
}
#endif
