/* X039 (S3 V1.001, base 0x060C0100): Sega's PCM voice library ("PCM Version 1.27"; resident in normal play: battle
 * voices, the ending's sound), in four parts written 9-10 Nov 2026, joined by tools/decomp/join_parts.py (each part's
 * local names #undef'd after it). */
#include "x039_p1.c"
/* the part's own names end here */
#undef PCM1_ACTIVE
#undef PCM1_CFG
#undef PCM1_CLR1
#undef PCM1_CUR
#undef PCM1_FILE
#undef PCM1_INITED
#undef PCM1_INLOAD
#undef PCM1_METHODS
#undef PCM1_OBJ
#undef PCM1_STOPREQ
#undef pcm1_F
#undef pcm1_P
#undef pcm1_Q
#undef pcm1_VCALL
#undef pcm1_c02D8
#undef pcm1_c0420
#undef pcm1_c06C8
#undef pcm1_c0748
#undef pcm1_c0768
#undef pcm1_c07B0
#undef pcm1_c09D0
#undef pcm1_c0C34
#undef pcm1_c0FDC
#undef pcm1_c10B8
#undef pcm1_c113C
#undef pcm1_c19E84
#undef pcm1_c1A24
#undef pcm1_c1D34
#undef pcm1_c1D94
#undef pcm1_c1E18
#undef pcm1_c1F30
#undef pcm1_c1FB4
#undef pcm1_c20C0
#undef pcm1_c2520
#undef pcm1_c25F4
#undef pcm1_c260C
#undef pcm1_c2644
#undef pcm1_c26DC
#undef pcm1_c26F8
#undef pcm1_c2714
#undef pcm1_c2730
#undef pcm1_c27AC
#undef pcm1_c28A4
#undef pcm1_c2930
#undef pcm1_c29A4
#undef pcm1_c2B9C
#undef pcm1_c3028
#undef pcm1_c3084
#undef pcm1_c3174
#undef pcm1_c3238
#undef pcm1_c3260
#undef pcm1_c333C
#undef pcm1_c350C
#undef pcm1_c3530
#undef pcm1_c3554
#undef pcm1_c3580
#undef pcm1_c3A90
#undef pcm1_c3E54
#undef pcm1_c3E7C
#undef pcm1_c3EB4
#undef pcm1_c4094
#undef pcm1_c40BC
#undef pcm1_c40D8
#undef pcm1_c40F0
#undef pcm1_c4158
#undef pcm1_c41AC
#undef pcm1_c4338
#undef pcm1_c44B8
#undef pcm1_c48C4
#undef pcm1_c4AC0
#undef pcm1_c50D8
#undef pcm1_c5104
#undef pcm1_c5224
#undef pcm1_c5294
#undef pcm1_cb_clr
#undef pcm1_cb_set
#undef pcm1_create
#undef pcm1_div
#undef pcm1_err
#undef pcm1_f_close
#undef pcm1_f_flush
#undef pcm1_f_mode
#undef pcm1_f_mode2
#undef pcm1_f_open
#undef pcm1_f_poll
#undef pcm1_f_read
#undef pcm1_f_reset
#undef pcm1_f_seek
#undef pcm1_f_stat
#undef pcm1_lib_init
#undef pcm1_memcpy
#undef pcm1_print
#undef pcm1_sgl_D090
#undef pcm1_state
#undef pcm1_sys120D8
#undef pcm1_tab_reset
#undef pcm1_wait
#include "x039_p2.c"
/* the part's own names end here */
#undef pcm2_AREAA
#undef pcm2_AREAB
#undef pcm2_BITS
#undef pcm2_BUSY
#undef pcm2_CNT
#undef pcm2_COPY
#undef pcm2_ERR
#undef pcm2_ERRARG
#undef pcm2_ERRCB
#undef pcm2_F
#undef pcm2_FU
#undef pcm2_HOOKA
#undef pcm2_HOOKB
#undef pcm2_IDS
#undef pcm2_MAGIC
#undef pcm2_O
#undef pcm2_PEND
#undef pcm2_TABLE
#undef pcm2_W7EA0
#undef pcm2_W7EE4
#undef pcm_hw_a
#undef pcm_hw_mode
#undef pcm_hw_read
#undef pcm_init_a
#undef pcm_init_b
#undef pcm_lock
#undef pcm_memset
#undef pcm_open_a
#undef pcm_open_b
#undef pcm_place
#undef pcm_poll
#undef pcm_sdiv
#undef pcm_service_a
#undef pcm_service_b
#undef pcm_sync
#undef pcm_unlock
#undef pcm_vol_a
#undef pcm_vol_b
#include "x039_p3.c"
/* the part's own names end here */
#undef pcm3_c25B4
#undef pcm3_c33F0
#undef pcm3_c3470
#undef pcm3_c3554
#undef pcm3_c3580
#undef pcm3_c3B08
#undef pcm3_c3C54
#undef pcm3_c3EF4
#undef pcm3_c4094
#undef pcm3_c422C
#undef pcm3_c42C0
#undef pcm3_c4480
#undef pcm3_c44E4
#undef pcm3_c451C
#undef pcm3_c4568
#undef pcm3_c4578
#undef pcm3_c45E0
#undef pcm3_c4694
#undef pcm3_c46F0
#undef pcm3_c4758
#undef pcm3_c4974
#undef pcm3_c4A08
#undef pcm3_c4A40
#undef pcm3_c4A8C
#undef pcm3_c4A9C
#undef pcm3_c4AC0
#undef pcm3_c5538
#undef pcm3_c600C
#undef pcm3_c6200
#undef pcm3_c644C
#undef pcm3_cur
#undef pcm3_div
#undef pcm3_flagmask
#undef pcm3_init_pos
#undef pcm3_ops
#undef pcm3_region
#undef pcm3_shr
#undef pcm3_slotbit
#undef pcm3_slots
#undef pcm3_stop_req
#undef pcm3_tm_acc
#undef pcm3_tm_last
#undef pcm3_w
#include "x039_p4.c"
/* the part's own names end here */
#undef PCM4_BITBYTE
#undef PCM4_BUSY
#undef PCM4_CALLBACK
#undef PCM4_LOG2TAB
#undef PCM4_SNDREG
#undef PCM4_SNDTAB
#undef PCM4_SND_LAST
#undef PCM4_TAG_AIFC
#undef PCM4_TAG_AIFF
#undef PCM4_TAG_APCM
#undef PCM4_TAG_COMM
#undef PCM4_TAG_FORM
#undef PCM4_TAG_IMA4
#undef PCM4_TAG_NONE
#undef PCM4_TAG_SSND
#undef PCM4_TICK
#undef pcm4_adv
#undef pcm4_adv_wrap
#undef pcm4_advance
#undef pcm4_advance2
#undef pcm4_aifc_comm
#undef pcm4_be32
#undef pcm4_cd_cmd1
#undef pcm4_cd_cmd2
#undef pcm4_cd_cmd3
#undef pcm4_comm
#undef pcm4_commit
#undef pcm4_deint16
#undef pcm4_deint8
#undef pcm4_div
#undef pcm4_error
#undef pcm4_f
#undef pcm4_flush
#undef pcm4_free
#undef pcm4_get3
#undef pcm4_hdr_setup
#undef pcm4_latch
#undef pcm4_limit
#undef pcm4_move32
#undef pcm4_move8
#undef pcm4_notify
#undef pcm4_notify_mask
#undef pcm4_pos
#undef pcm4_rot32
#undef pcm4_rot8
#undef pcm4_shr
#undef pcm4_slot
#undef pcm4_spin
#undef pcm4_sr_get
#undef pcm4_sr_level
#undef pcm4_sr_set
#undef pcm4_sr_set_lvl
#undef pcm4_ssnd
#undef pcm4_toggle
#undef pcm4_u
#undef pcm4_wrap16
#undef pcm4_wrap8

#if OPT_SAVE_UNIFIED
/* The unified Definitive save's helpers (decomp/include/save_unified.h; OPT_SAVE_UNIFIED, SAVE_FORMAT.md 11): X032 calls
 * su_save and su_load by address (X039 is resident wherever X032 runs). HELPERs in the dead tails of pcm_feed_a's slot
 * (0x060C113C, 1,444 bytes, its C about 736) and pcm_channel_open's (0x060C2B9C, 1,164, its C about 532) */
#define SU_HELPERS
#include "banks.h"         /* BANK_ACTIVE, BANK_PLACE_MSG (su_place) */
#include "save_unified.h"

HELPER(0x060C141C)
__attribute__((noinline, noclone))
ORIG(0x060C141C) s32 su_save(u8 *buf)
{
    return su_save_body(buf);
}

HELPER(0x060C1530)
__attribute__((noinline, noclone))
ORIG(0x060C1530) void su_runs(u8 *rec, u8 *cmp, s32 pack)
{
    su_runs_body(rec, cmp, pack);
}

/* (moved 24 Nov 2026 for stage i's pins: its C never fitted the 168 bytes at 0x060C15A8; the packer places it) */
HELPER(0x060C1644)
__attribute__((noinline, noclone))
ORIG(0x060C1644) void su_fix(s32 c, u8 *buf, u8 *names)
{
    su_fix_body(c, buf, names);
}

HELPER(0x060C1650)
__attribute__((noinline, noclone))
ORIG(0x060C1650) void su_prefix(u8 *name, s32 n, s32 orig)
{
    su_prefix_body(name, n, orig);
}

HELPER(0x060C16A0)
__attribute__((noinline, noclone))
ORIG(0x060C16A0) u32 su_sum_add(const u8 *s)
{
    return SU_SUM_ADD_BODY(s);
}

HELPER(0x060C2DB0)
__attribute__((noinline, noclone))
ORIG(0x060C2DB0) s32 su_load(u8 *buf)
{
    return su_load_body(buf);
}

/* (stage d, 23 Nov 2026) in su_load's slot, which su_prepare and su_rebuild leave small */
HELPER(0x060C2E10)
__attribute__((noinline, noclone))
ORIG(0x060C2E10) void su_rebuild(u8 *buf, u8 *names)
{
    su_rebuild_body(buf, names);
}


/* (moved 24 Nov 2026 for stage i's pins: its C never fitted the 176 bytes at 0x060C2EB0; the packer places it; its
 * mark now in pcm_feed_a's dead tail, after su_sum_add) */
HELPER(0x060C16C8)
__attribute__((noinline, noclone))
ORIG(0x060C16C8) void su_fix_row(s32 c, u8 *r, u8 *buf, u32 keep)
{
    su_fix_row_body(c, r, buf, keep);
}

/* (stage h, the Storage Extension) in pcm_skip_a's dead tail (0x060C179C: its C 344 of 576 bytes) */
HELPER(0x060C18F8)
__attribute__((noinline, noclone))
ORIG(0x060C18F8) void su_store(u8 *buf)
{
    su_store_body(buf);
}

/* (stage e, 24 Nov 2026) in pcm_skip_a's dead tail after su_store (its C 56 bytes) */
HELPER(0x060C1930)
__attribute__((noinline, noclone))
ORIG(0x060C1930) void su_slot(u8 *sys, s32 n)
{
    su_slot_body(sys, n);
}

/* (the place names, 24 Nov 2026) X032's x032_fm_detail calls su_place_out by address: after su_slot's C in pcm_skip_a's
 * dead tail; su_place's mark after su_save's C in pcm_feed_a's (it never fits there; the packer places it) */
HELPER(0x060C1998)
__attribute__((noinline, noclone))
ORIG(0x060C1998) void su_place_out(u32 w, const u8 *t)
{
    su_place_out_body(w, t);
}

HELPER(0x060C1524)
__attribute__((noinline, noclone))
ORIG(0x060C1524) void su_place(u8 *buf)
{
    su_place_body(buf);
}

#if OPT_SPLIT_BATTLE
/* (stage g, 24 Nov 2026) the continuation record's block: only in the relinked Synchronology (the record's home is
 * X039's reserved tail there), so laid out by the relink; its mark after su_load's C in pcm_channel_open's tail */
HELPER(0x060C2DF4)
__attribute__((noinline, noclone))
ORIG(0x060C2DF4) void su_cont(u8 *buf, s32 op)
{
    su_cont_body(buf, op);
}

/* The split battles' code (27 Nov 2026, sync4b; decomp/include/split.h, decomp/s3/splitbtl.c, docs/SYNC_BATTLES.md "Phase
 * 3"): X007's x007_battle calls these three by address (split.h SP_AT_*). In x007.c they took 1,744 bytes of x007_battle
 * and left the all-in-one's X007 1,366 bytes over its room; here X007 keeps the calls. Pins in the relinked layout's free
 * tail (x039_map.json); the packed layout can't hold them (its largest free part is 300 bytes), so with the switch X039
 * is relinked only, as su_cont's record is */
#define SPLIT_X039
#define SPLIT_IN_X039
#include "splitbtl.c"
#define sp_flag_set         CALLF(0x0602A09C, s32, (u32))   /* X002 export 13 */
#define sp_flag_clear       CALLF(0x0602A0A8, s32, (u32))   /* X002 export 14 */
/* a battle file's variables a continuation keeps (split.h SplitVar), by battle id: S2 battle 10 (id 0x32, X1BTL210) its
 * round of part B (0x060610EC: part C waits for a later round). A local table (a module's C has no .rodata) */
#define SP_VARS_SET(v)      ((v).addr = 0x060610EC, (v).len = 1)
#define SP_NVARS            (SPLIT_GS[0x19] == 0x32 ? 1 : 0)

/* the waiting record of the battle starting (the home's, then the second place's: a record names its battle, +4 the game
 * state's id), 0 none; with one, flag 0x109 cleared: its memory was another battle's (the other scenario's), so it is set
 * up fresh (deployment, monsters) without its start hooks (slots 18 and 4: the intro), whatever the flag says (a scene's
 * own return to it sets it) */
HELPER(0x060C59FC)
__attribute__((noinline, noclone))
ORIG(0x060C59FC) u8 *x039_split_begin(void)
{
    u8 id = SPLIT_GS[0x19], *r = 0;
    if (SPLIT_REC[0] == SPLIT_VERSION && SPLIT_REC[4] == id) r = SPLIT_REC;
    /* (the second place holds a record only while the home holds another: a stale one, a soft reset in that window
     * and a save loaded after, is not taken) */
    else if (SPLIT_TMP[0] == SPLIT_VERSION && SPLIT_TMP[4] == id && SPLIT_REC[0] == SPLIT_VERSION) r = SPLIT_TMP;
    if (r) sp_flag_clear(0x109);
    return r;
}

/* the fresh set-up is done: the record laid over it and the battle resumed as the engine's own resume does (flag 0x109:
 * no slots 5 and 6 first); the home's record applied, a second waiting one (cut while the home's waited) takes the home,
 * where a save keeps it */
HELPER(0x060C5DF0)
__attribute__((noinline, noclone))
ORIG(0x060C5DF0) void x039_split_resume(u8 *rec)
{
    SplitVar sv;
    s32 i, n;
    SP_VARS_SET(sv);
    if (split_apply(rec, &sv, SP_NVARS) < 0) return;
    sp_flag_set(0x109);
    if (rec != SPLIT_REC || SPLIT_TMP[0] != SPLIT_VERSION) return;
    n = (SPLIT_TMP[2] << 8) | SPLIT_TMP[3];
    for (i = n - 1; i >= 0; i--) SPLIT_REC[i] = SPLIT_TMP[i];
    SPLIT_TMP[0] = 0;
}

/* a battle ended with result 61: the flag X007 sets. A cut a scene armed (slot 17's cutscene at the reinforcements' arrival,
 * or a hook that returned 61 itself): the record (in the home, or the second place while another battle waits there) and
 * 0x10B: no healing (the force waits as it stands), no 0x109 (the next scene and the other battle start as their own).
 * Else 0x109, the original's */
HELPER(0x060C64A8)
__attribute__((noinline, noclone))
ORIG(0x060C64A8) s32 x039_split_cut(void)
{
    SplitVar sv;
    if (SPLIT_ARM != SPLIT_ARMED) return 0x109;
    SPLIT_ARM = 0;
    SP_VARS_SET(sv);
    split_capture(SPLIT_REC[0] == SPLIT_VERSION ? SPLIT_TMP : SPLIT_REC, &sv, SP_NVARS);
    return 0x10B;
}

/* (22 Dec 2026, wfp2: the waterfall's alternation, phase 2 of the owner's new order, "from this point, alternate between S1
 * and S2 at the end of every round" (Work/incoming/waterfall_order_2026-12-22); the spec's step 9; docs/SYNC_BATTLES.md)
 * X007's x007_battle at `loop:` with the turn list done (TURN_CUR -1: a round's end, or a battle's first pass), in the
 * Synchronology once switch W4 has fired (SYNC_FALL_BOTH: both battles on), in S1's battle B15 or S2's battle B10 (the
 * active bank and the battle id, sync_cuts.h SYNC_ALT_Sn_BATTLE):
 * - nothing in round 0 (a battle's first pass: the fresh B10 after its intro; also the engine's own resume after a slot-5
 *   scene, which X007 has only there);
 * - flag 0x109 set (the first pass after a resume: a record taken at a round's end laid over the fresh set-up,
 *   x039_split_resume): flag 0x147, so slot 6 runs for the new round's first unit (the engine's own resume skips slots 5
 *   and 6 once; B10's part B and C checks are its slot 6), and no move: the round the other battle played comes first;
 * - else, while neither battle is won
 *   (SYNC_FALL_END1: E1 or E1' fired; the other then plays alone to its end), the cut: the record armed (x039_split_cut
 *   writes it at X007's end with result 61: the home, or the second place while the other battle's waits in the home),
 *   both alternation bits cleared (each switch fires every round: the layer's switch SYNC_ALT_S1 or SYNC_ALT_S2 into the
 *   other bank at its resume point, this bank held at its battle) and the move to 255 (banks.h bank_cut_move); 1.
 * The fade out is X002's at the battle's end, as any battle's; no music command (the other battle's set-up starts its own
 * song); the next round's turn order is made at the resume. Flags 0x109 and 0x147: bytes 0x21 and 0x28 of the flags */
HELPER(0x060C6800)
__attribute__((noinline, noclone))
ORIG(0x060C6800) s32 x039_split_alt(void)
{
    u8 *g = SPLIT_GS;
    u32 b = BANK_ACTIVE, id = g[0x19];
    if (!bank_sync_on() || !BANK_DONE_BIT(SYNC_FALL_BOTH)) return 0;
    if (b == BANK_S1 ? id != SYNC_ALT_S1_BATTLE : b != BANK_S2 || id != SYNC_ALT_S2_BATTLE) return 0;
    if (!g[0x11F]) return 0;
    if (SPLIT_FLAGS[0x109 >> 3] & (1 << (0x109 & 7))) {
        SPLIT_FLAGS[0x147 >> 3] |= 1 << (0x147 & 7);
        return 0;
    }
    if (BANK_DONE_BIT(SYNC_FALL_END1)) return 0;
    split_arm();
    BANK_DONE_BYTE(SYNC_ALT_S1) &= ~SYNC_ALT_MASK;
    bank_cut_move(255, 1);
    return 1;
}
_Static_assert(SYNC_ALT_S1 >> 3 == SYNC_ALT_S2 >> 3, "the alternation's done bits are not in one byte");
#undef sp_flag_set
#undef sp_flag_clear
#endif

#if OPT_SPLIT_BATTLE && !defined(PLATFORM_PC)   /* (OPT_SPLIT_BATTLE: the Synchronology only, banks_build.py; sync_fast.h SYNC_T4A_ON) */
/* (22 Dec 2026, wfp5: T4a, the waterfall's faster switches without the cartridge; sync_fast.h, docs/SYNC_BATTLES.md "Phase 5")
 * X002's battle set load calls this for each of its six files (sync_fast.h MOD_LOAD): the file queued as before (1ST
 * s1st_queue_load), except while both battles of the alternation are on (W4 done, neither won: x039_split_alt's window;
 * both done bits are the Synchronology's own) for X011, X012 and X015 when the bytes at TO, as many as GFS's table gives the
 * file, have the file's Fletcher pair (x039_mod_sums): they are the file's, so it is not read again. Summed through the
 * cache-through mirror (1st.c rr_sum's reason: a cached pass could read lines older than the last DMA) */
/* the pairs {a, b} of X011, X012 and X015 (a starts at the byte count; for each big-endian longword a += it, b += a; a last
 * partial longword is not summed), as six words at SP_AT_MODSUMS: the builder's placeholders 'MSU0'-'MSU5' here, and
 * tools/decomp/banks_build.py bake_mod_sums writes the image's files' pairs in their place after the layout (each copy of
 * X039 on the disc). A function of data only: the relink takes code and data in ORIG() sections only, and a function's
 * section can hold no variable (a section type conflict); never called. S1's and S2's banks read the same three files
 * (their directories hold the root's S3 files under the engine's ids; no swap names them) */
HELPER(0x060C693C)
ORIG(0x060C693C) void x039_mod_sums(void)
{
    __asm__ volatile (".long 0x4D535530, 0x4D535531, 0x4D535532, 0x4D535533, 0x4D535534, 0x4D535535");
}
#define s1st_queue_load_ml  CALLF(FN1ST(0x060124BC), void, (s32, u32))
HELPER(0x060C68A8)
__attribute__((noinline, noclone, optimize("Os")))
ORIG(0x060C68A8) void x039_mod_load(s32 id, u32 to)
{
    const u32 *e;
    u32 a, b, n, p;
    n = id - BANK_MODSUM_ID0;                       /* X011 0, X012 1, X015 4 -> 2 */
    if (BANK_DONE_BIT(SYNC_FALL_BOTH) && !BANK_DONE_BIT(SYNC_FALL_END1) && (n < 2 || n == 4)) {
        e = (const u32 *)SP_AT_MODSUMS + (n & 3) * 2;
        /* GFS's table (work + 0x98: {kind, room, table, entries}): the file's entry {fad, bytes, ...} */
        for (a = n = ((const u32 *)MEM32(MEM32(0x06029D90) + 0xA0))[id * 3 + 1], b = 0, p = to | 0x20000000; n > 3; n -= 4, p += 4) {
            a += MEM32(p);
            b += a;
        }
        if (a == e[0] && b == e[1]) return;
    }
    s1st_queue_load_ml(id, to);
}
#undef s1st_queue_load_ml
#endif

#ifdef SU_SYNC
/* (the Synchronology's save, 25 Nov 2026, playtest P14 / P15) the campaign block: only in the relinked all-in-one built
 * with the Synchronology (BANK_SYNC), so laid out by the relink; its mark in pcm_feed_a's dead tail where sg_apply was
 * (0x060C15A8, 156 bytes: its C 176 outgrew them) */
HELPER(0x060C15A8)
__attribute__((noinline, noclone))
ORIG(0x060C15A8) void su_camp(u8 *buf, s32 op)
{
    su_camp_body(buf, op);
}
#endif

#if OPT_SKILL_TREE && OPT_SAVE_UNIFIED
/* (Skill Tree phase 2, 6 Dec 2026) the skill state's block: the cartridge's state into the file's block (a save), the block
 * into the state or the state cleared (a Continue, a carry-over), the force's points set after a load (save_unified.h su_skill).
 * Relinked layouts only (the Skill Tree is a 4 MB mod of the all-in-one and the single-scenario Definitives); its mark in the
 * free tail of the relinked layout (x039_map.json "helpers") */
HELPER(0x060C5A68)
__attribute__((noinline, noclone))
ORIG(0x060C5A68) void su_skill(u8 *buf, s32 op)
{
    su_skill_body(buf, op);
}
#endif

#if OPT_BESTIARY_TRACKERS && OPT_SAVE_UNIFIED && !defined(PLATFORM_PC)
/* (fu3, 8 Dec 2026) the Bestiary Trackers' block: the cartridge's counters into the file's block (a save), the block into the state or the
 * state cleared (a Continue, a carry-over; save_unified.h su_bt). Relinked layouts only, as su_skill: its mark after su_skill's room in
 * the free tail (x039_map.json "helpers"). Not on the PC (16 Dec 2026, BT1): its save has no block (save_unified.h SU_BLK_BT) */
HELPER(0x060C5B30)
__attribute__((noinline, noclone))
ORIG(0x060C5B30) void su_bt(u8 *buf, s32 op)
{
    su_bt_body(buf, op);
}
#endif

/* (stage h) in pcm_cd_send_pos's dead tail (0x060C600C: its C 244 of 500 bytes) */
HELPER(0x060C6104)
__attribute__((noinline, noclone))
ORIG(0x060C6104) void su_keep(u8 *blk, u32 groups, u8 *recs)
{
    su_keep_body(blk, groups, recs);
}

/* (stage d; moved 24 Nov 2026 for stage i's pins: its C never fitted the 200 bytes at 0x060C2F60; the packer places
 * it; its mark now in pcm_feed_a's dead tail) */
HELPER(0x060C16D4)
__attribute__((noinline, noclone))
ORIG(0x060C16D4) s32 su_prepare(u8 *buf, u8 *names, s32 mode)
{
    return su_prepare_body(buf, names, mode);
}

/* (stage d) in pcm_make's dead tail (0x060C1A9C: its C 332 of 664 bytes) */
HELPER(0x060C1BF0)
__attribute__((noinline, noclone))
ORIG(0x060C1BF0) s32 su_import(u8 *buf)
{
    return su_import_body(buf);
}

HELPER(0x060C1CB0)
__attribute__((noinline, noclone))
ORIG(0x060C1CB0) s32 su_refused(const u8 *s)
{
    return su_refused_body(s);
}

/* (stage d) in pcm_service's dead tail (0x060C35CC: its C 492 of 960 bytes; FIX_PCM_RETURN's a few more) */
HELPER(0x060C37C8)
__attribute__((noinline, noclone))
ORIG(0x060C37C8) s32 su_carry(u8 *buf)
{
    return su_carry_body(buf);
}

/* (stage c, 23 Nov 2026) in pcm_chunks_parse's dead tail (0x060C5538: its C 456 of 1,052 bytes, up to its kept table
 * at 0x060C5954): 596 bytes, su_widen's 532 with the scenario banks */
HELPER(0x060C5700)
__attribute__((noinline, noclone))
ORIG(0x060C5700) void su_widen(u8 *buf, s32 counts)
{
    su_widen_body(buf, counts);
}

/* (stage d) in pcm_flush_blocks's dead tail (0x060C6D24: its C 180 of 504 bytes) */
HELPER(0x060C6DD8)
__attribute__((noinline, noclone))
ORIG(0x060C6DD8) void su_bytes(u8 *buf)
{
    su_bytes_body(buf);
}

/* SF3GLOBAL, the global file (stage i, decomp/include/save_global.h, SAVE_FORMAT.md 11.1.3): X032's export 2 calls
 * sg_prep and sg_done, X033's new game sg_apply, by address: in pcm_channel_open's dead tail after su_rebuild (su_fix_row's
 * and su_prepare's marks were there; neither fitted) and in su_fix's place in pcm_feed_a's (it didn't fit either) */
#define SG_HELPERS
#include "save_global.h"

/* (24 Nov 2026, the second config page: its C, 176 bytes with the page's five bytes, outgrew the 156 at 0x060C15A8) in
 * pcm_free_run's dead tail (0x060C4D3C: its C 120 of 340 bytes): 220 bytes */
HELPER(0x060C4DB4)
__attribute__((noinline, noclone))
ORIG(0x060C4DB4) void sg_apply(void)
{
    sg_apply_body();
}

HELPER(0x060C2E5C)
__attribute__((noinline, noclone))
ORIG(0x060C2E5C) s32 sg_done(s32 op, u8 *buf, s32 r, s32 dev)
{
    return sg_done_body(op, buf, r, dev);
}

HELPER(0x060C2F2C)
__attribute__((noinline, noclone))
ORIG(0x060C2F2C) s32 sg_prep(s32 op, u8 *buf, u8 *name)
{
    return sg_prep_body(op, buf, name);
}
#endif

#if OPT_TURN_ORDER_STRIP
/* The Turn order strip's entries for X007's free-look cursor (x007_map_look; decomp/include/turn_strip.h, the strip
 * described in decomp/s3/x012.c, which keeps x012_ts_open, x012_ts_head and x012_ts_table): HELPERs in dead tails of
 * X039's slots (X039 is in memory whenever the battle map runs: coresident.py; its relinked layout pins them, X007 naming
 * them by address). In X012's AI functions' tails until 23 Nov 2026: moved for x012_ai_magic's and x012_ai_wander's
 * frames (the original's, so that their unset stack slots read what the original's do). x012_ts_show is two here
 * (x039_ts_show, x039_ts_marks): with SAVE_UNIFIED's helpers no X039 part holds its 476 bytes. Hosts keep 8 bytes or
 * more over their C (0x060C4AC0 336 of 636, 0x060C6200 280 of 588, 0x060C29A4 84 of 344, 0x060C20C0 332 of 636), the
 * parts clear of SAVE_UNIFIED's helpers (as of main 89f3322) */
#define TURN_STRIP_X039
#include "turn_strip.h"

#define TS_GS               ((u8 *)MEM32(0x0602A054))   /* X002's game state */
#define x003_window_close   CALLF(0x0603683C, void, (u32))         /* export 5: a window closed (no sound) */
#define x005_obj_move_to    CALLF(0x0603C930, s32, (u8 *, s32, s32, s32))   /* export 4: non-blocking */
#define x005_obj_wait_move  CALLF(0x0603C9F0, s32, (u8 *))         /* export 20: until it is there */
#define s1st_text_free      CALLF(FN1ST(0x060139F8), s32, (u32))          /* a texture slot freed */
#define TS_UNIT_OBJ         ((u8 **)0x0605DCD0)    /* X007's units' objects by id */
#define TS_MAP_OBJ          (*(u8 **)0x0605DC8C)   /* X007's map object (the camera's rig) */

/* the marks of the strip shown from place f: the corner arrows on the turn unit's cell, the box on the selected one's
 * (not the turn unit's), else below the screen. In the dead tail of 0x060C6200's slot (x012_ts_show's second half) */
HELPER(0x060C6320)
ORIG(0x060C6320) void x039_ts_marks(TS *t, s32 f)
{
    s32 k, x, y, d = 0, on = 1;
    {
        /* (part of the strip since 10 Dec 2026, notes row 24) the two phases step by the frames since the last call (1ST's frame count, no division: the SH-2 has none).
         * The box pulses as X003's cursor does (x003_cursors, the transfer select icon of the party screen: 11 steps of 2 frames, a 22-frame
         * cycle as measured, its size d = the table 0x0603B5D8's entry - 9 over the steps: -1, 0, 1, 2, 2, 1, 1, 0, 0, 0, 0 pixels); the corner arrows are
         * drawn 16 frames and left out 4 (the arrows round a unit's tile on the map: a 20-frame cycle, measured) */
        u32 now = MEM32(0x060214CC), n = now - t->at;
        t->at = now;
        if (n > 40)
            n = 0;
        while (n--) {
            t->pa = t->pa >= 21 ? 0 : t->pa + 1;
            t->pb = t->pb >= 19 ? 0 : t->pb + 1;
        }
        k = t->pa >> 1;
        d = k < 4 ? k - 1 : k < 7 ? (k == 4 ? 2 : 1) : 0;
        on = t->pb < 16;
    }
    x = (307 - 23 * t->n) / 2 + 9 - 23 * f;        /* the screen column of place 0's cell */
    y = on && (u32)(t->cur - f) < (u32)t->n ? TS_TOP : TS_HIDE;
    ts_quad(t->el[TS_ARROWS], x + 23 * t->cur - 4, y - 4, x + 23 * t->cur + 21, y + 20);
    y = t->sel != t->cur && (u32)(t->sel - f) < (u32)t->n ? TS_TOP : TS_HIDE;
    x += 23 * t->sel;
    for (k = 0; k < 3; k++)                        /* x003_box (x - 1, y - 1, x + 18, y + 17): the shade, then the lines */
        ts_quad(t->el[k ? TS_LINES - 1 + k : TS_SHADE], x - 1 - d - (k == 1), y - 1 - d - (k == 2), x + 18 + d + (k == 1),
                y + 17 + d + (k == 2));
}

/* the strip shown (opened when it isn't) and scrolled to keep the selected place, else the turn unit's, in the fourth
 * cell (never past the round's end): the cells' heads made again when that moved, the acted ones at half luminance;
 * then its marks (x039_ts_marks). In the dead tail of 0x060C4AC0's slot (in x012_ai_magic's until 23 Nov 2026) */
HELPER(0x060C4C20)
ORIG(0x060C4C20) void x039_ts_show(TS *t)
{
    s32 k, f;
    if (!t->win)
        x012_ts_open(t);
    if (!t->win)
        return;
    f = (t->sel >= 0 ? t->sel : t->cur) - 3;
    if (f > t->len - t->n)
        f = t->len - t->n;
    if (f < 0)
        f = 0;
    if (f != t->first && t->vram)
        for (k = 0; k < t->n; k++) {
            x012_ts_head((u16 *)(t->vram + TS_BYTES * k), t->id[f + k]);
            if (t->el[TS_HEAD + k])
                *(s16 *)(t->el[TS_HEAD + k] + 20) = f + k < t->cur ? 0x2A : 0x28;
        }
    t->first = f;
    x039_ts_marks(t, f);
}

/* a step (Z dir 1, X -1) from the stepping place round the round's ends, the cursor's marker glided to its unit
 * (x007_map_look's own glide for Z); the unit (-1: an empty round). In the dead tail of 0x060C29A4's slot (in
 * x012_ai_wander's until 23 Nov 2026) */
HELPER(0x060C2A08)
ORIG(0x060C2A08) s32 x039_ts_step(TS *t, s32 dir)
{
    s32 k, id;
    u8 *g = t->g, *m, *so;
    if (!t->len)
        return -1;
    k = t->ref + dir;
    if (k >= t->len)
        k = 0;
    if (k < 0)
        k = t->len - 1;
    t->ref = k;
    id = t->id[k];
    m = TS_MAP_OBJ;
    *(s32 *)(m + 52) = 0x1E0000;
    *(s32 *)(m + 56) = 0xC0000;
    *(s32 *)(g + 52) = 0x200000;
    *(s32 *)(g + 56) = 0x80000;
    so = TS_UNIT_OBJ[id];
    g[96] = 1;
    g[93] = 0;
    x005_obj_move_to(g, *(s32 *)(so + 12), *(s32 *)(g + 16), *(s32 *)(so + 20));
    x005_obj_wait_move(g);
    g[93] = 17;
    *(s32 *)(g + 80) = *(s32 *)(so + 80);
    m = TS_MAP_OBJ;
    *(s32 *)(m + 52) = 0x100000;
    *(s32 *)(m + 56) = 0x80000;
    *(s32 *)(g + 52) = 0x80000;
    *(s32 *)(g + 56) = 0x40000;
    g[96] = 0;
    return id;
}

/* the strip's selection: op 0 none (the strip back on the turn unit), 1 the unit id (the place of its next turn, else
 * its last: C), 2 the place Z / X stepped to, 3 the strip closed (for a menu, or with the cursor: the window, its
 * elements and the texture slot freed); while a place is selected the camera-mode button's mask (GS +0x10A) is 0. In
 * the dead tail of 0x060C20C0's slot (in x012_ai_attack_from's until 23 Nov 2026) */
HELPER(0x060C2230)
ORIG(0x060C2230) void x039_ts_select(TS *t, s32 op, s32 id)
{
    s32 k;
    if (t->sel >= 0)
        *(u16 *)(TS_GS + 0x10A) = t->xmask;
    t->sel = -1;
    t->xmask = 0;
    if (op == 3) {
        if (t->win) {
            x003_window_close(t->win);
            if (t->vram)
                s1st_text_free(t->tex);
        }
        t->win = 0;
        return;
    }
    if (op == 1) {
        for (k = 0; k < t->len; k++)
            if (t->id[k] == id) {
                t->sel = k;
                if (k >= t->cur)
                    break;
            }
    } else if (op == 2)
        t->sel = t->ref;
    if (t->sel >= 0) {
        t->ref = t->sel;
        t->xmask = *(u16 *)(TS_GS + 0x10A);
        *(u16 *)(TS_GS + 0x10A) = 0;
    }
    if (t->win)
        x039_ts_show(t);
}
#endif

#if OPT_BOOKCASE_ORDERED
/* Bookcase ordered (options.h OPT_BOOKCASE_ORDERED; decomp/include/bookcase_sort.h): X025's shown entries sorted by their
 * list names within each section, called by X025's x025_bookcase by address once it has copied them (with each one's
 * section in its condition word, +2, which nothing reads after the copy). For each entry in turn: its sort key into
 * keys (16 bytes): the section, then its list name as the list draws it (a character's: message 0x137 with its id as
 * the argument, kind 1; a label's: 0x4E6 + the entry's +4), expanded by X003 export 30 into its code buffer
 * (0x0603C660, from 0 to the end code; the argument it keeps cleared after, export 22), up to 15 characters, control
 * codes left out, A-Z folded to a-z, then zeros; then the entry moved back past those before it with a greater key
 * (an insertion sort: the keys compared as four big-endian words, i.e. byte order, so each entry stays in its section
 * and equal names keep the table's order). In the dead tail of 0x060C6814's slot (636 bytes, its C 316) */
#define bc_msg_arg_set      CALLF(0x06036914, s32, (s32, s32))     /* X003 export 23: a message argument (value, kind) */
#define bc_args_clear       CALLF(0x06036908, void, (void))        /* X003 export 22: the message arguments cleared */
#define bc_msg_size         CALLF(0x06036968, void, (s32, s32 *, s32 *))   /* X003 export 30: a message's size (it
                                                                      expands it into the code buffer from 0) */
#define BC_TEXT_BUF         ((u16 *)0x0603C660)    /* X003's code buffer */

HELPER(0x060C6958)
ORIG(0x060C6958) void x039_bc_sort(s16 *ent, s32 count, u8 *keys)
{
    s16 *e;
    u8 *kp;
    u16 *t;
    u32 *p, *q, w;
    s32 k, n, ch, j, sz[2];

    for (k = 0; k < count; k++) {
        e = ent + 8 * k;
        kp = keys + 16 * k;
        q = (u32 *)kp;
        q[0] = q[1] = q[2] = q[3] = 0;
        kp[0] = e[1];
        ch = (e[2] + 0x4E6) & 0xFFF;
        if (e[2] == 0x1000) {
            bc_msg_arg_set(e[0] & 0xFFF, 1);
            ch = 0x137;
        }
        bc_msg_size(ch, &sz[0], &sz[1]);
        bc_args_clear();
        for (n = 1, t = BC_TEXT_BUF; n < 16 && (ch = *t++) != 0;)
            if (ch >= 32) {
                if ((u32)(ch - 'A') <= 25) ch += 32;
                kp[n++] = ch;
            }
        for (j = k; j > 0; j--) {
            q = (u32 *)(keys + 16 * (j - 1));
            for (n = 0; n < 3 && q[n] == q[n + 4]; n++)
                ;
            if (q[n] <= q[n + 4]) break;
            p = (u32 *)(ent + 8 * (j - 1));
            for (n = 0; n <= 3; n++) {
                w = p[n]; p[n] = p[n + 4]; p[n + 4] = w;
                w = q[n]; q[n] = q[n + 4]; q[n + 4] = w;
            }
        }
    }
}
#endif

#if OPT_FIX_BOOKCASE_POOL
/* Bookcase pool fix (options.h OPT_FIX_BOOKCASE_POOL; decomp/include/bookcase_sort.h; X025's x025.c "Bookcase pool fix"): X025
 * calls these by address (X025's own room, 260 bytes free in the relinked builds, can't hold them; the lending alone is X025's
 * since 15 Dec 2026, hqs9: x025.c bcp_lend); X039 is resident wherever
 * X025 runs. X025 passes its window words (WIN_MAIN, WIN_FACE, WIN_LIST, WIN_INFO, WIN_TITLE: 0x0607AA74) and the area over its
 * source table (0x06078C24, dead once x025_bookcase has copied it): 40 records of 13 words (a frame part's element, 12 words,
 * then the element's address), then a map of 768 bytes, 1 at (element - pool) / 16 of each frame part's element. X003's pool
 * (256 elements of 48 bytes at *0x0603AF7C) and its free list (the head's link word 0x0603C1C0, the last element 0x0603C1C4) */
#define BCP_N               40
#define BCP_POOL            MEM32(0x0603AF7C)
#define BCP_FREE            ((u32 *)0x0603C1C0)
#define BCP_MAP(area)       ((u8 *)(area) + BCP_N * 52)
#define bcp_export8         CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* X003 export 8: a window's area cleared */

/* from the link word at p on: the elements marked in the map unlinked (not freed); the last element left (p itself when
 * none). A word outside the pool (a frame part's record) is never one */
HELPER(0x060C3BCC)
ORIG(0x060C3BCC) u32 *x039_bcp_unlink(u32 *p, u8 *map)
{
    u32 *e, k;
    while ((e = (u32 *)*p) != 0) {
        k = (u32)e - BCP_POOL;
        if (k < 0x3000 && map[k >> 4])
            *p = *e;
        else
            p = e;
    }
    return p;
}

/* X025's clears (x025_page_draw's two, x025_bookcase's list): the window's area cleared as the original's calls (export 8,
 * 0 to its width + 64, 0 to its height), then the lent elements the clear freed taken off the free list again; only once
 * the windows are open (wins[0], WIN_MAIN: the frames are lent then) */
HELPER(0x060C3C04)
ORIG(0x060C3C04) void x039_bcp_clear(u32 win, u32 *wins, u32 *area)
{
    bcp_export8(win, 0, 0, *(s16 *)(win + 8) + 64, *(s16 *)(win + 10));
    if (wins[0])
        BCP_FREE[1] = (u32)x039_bcp_unlink(BCP_FREE, BCP_MAP(area));
}

/* (the lending, x039_bcp_lend at 0x060C4810 until 15 Dec 2026, hqs9: X025's own code now, bcp_lend inline in x025_page_draw,
 * its only caller; the all-in-one's relinked X039 was 78 bytes over with HQ_SELL as well. decomp/s3/x025.c) */

/* (x039_bcp_restore) a window's records (its first elements, inside the area) copied back into their elements (each
 * record's 13th word), which are linked in their place (the window's last element too, +4) */
HELPER(0x060C282C)
ORIG(0x060C282C) void x039_bcp_back(u32 *w, u32 *area)
{
    u32 *p = w, *e, *d;
    s32 i;
    while ((u32)(e = (u32 *)*p) - (u32)area < BCP_N * 52) {
        d = (u32 *)e[12];
        for (i = 0; i < 12; i++)
            d[i] = e[i];
        if (w[1] == (u32)e)
            w[1] = (u32)d;
        *p = (u32)d;
        p = d;
    }
}

/* before the windows close (x025_close): the lent elements unlinked (not freed) from the free list and from every window,
 * then each window's frame parts put back in their own elements (x039_bcp_back): the windows then close and free their
 * elements as the original's do, and the free list after the bookcase is the original's */
HELPER(0x060C1E5C)
ORIG(0x060C1E5C) void x039_bcp_restore(u32 *wins, u32 *area)
{
    u8 *map = BCP_MAP(area);
    s32 k;
    BCP_FREE[1] = (u32)x039_bcp_unlink(BCP_FREE, map);
    for (k = 0; k < 5; k++)
        if (wins[k]) ((u32 *)wins[k])[1] = (u32)x039_bcp_unlink((u32 *)wins[k], map);
    for (k = 0; k < 5; k++)
        if (wins[k]) x039_bcp_back((u32 *)wins[k], area);
}
#endif

#include "config_page.h"
#if CFG_HAS_CURSOR
/* (OPT_CONFIG_PAGE, 24 Nov 2026; moved from X007 27 Nov 2026, sync4b: X007's room in the all-in-one with the
 * Synchronology) x007_target_pick's marker G (none: 0) at the normal speed (0x100000, acceleration half), or twice it for
 * the AI's own target cursor (MODE bit 0) while the game state's cursor is fast (config_page.h CFG_CURSOR); returns the
 * pause at each of the AI's candidates: 5 frames fast, 10 normal. X007 calls it by address (config_page.h CFG_AT_FAC_PICK,
 * a pin in tools/decomp/x039_map.json); its mark in 0x060C6A90's dead tail (its C 134 of 168 bytes: the packed layout
 * moves it, a jump at the mark) */
HELPER(0x060C6B18)
__attribute__((noinline, noclone))
ORIG(0x060C6B18) s32 x039_fac_pick(u8 *g, s32 mode)
{
    s32 fast = CFG_FAST_CURSOR(), sp = 0x100000;
    if (g) {
        if (fast && (mode & 1)) sp = 0x200000;
        *(s32 *)(g + 52) = sp;
        *(s32 *)(g + 56) = sp >> 1;
    }
    return fast ? 5 : 10;
}
#endif

#define BPREP_DEFINE_WANTED 1
#include "battle_prep.h"
#if OPT_BATTLE_PREP && !defined(PLATFORM_PC)
/* Battle preparation (battle_prep.h bprep_wanted; 12 Dec 2026): X007's x007_battle calls this by address (BPREP_AT_WANTED, a pin in
 * tools/decomp/x039_map.json) after the battle's opening (13 Dec 2026; X002's x002_main before a battle until then: X002 had no room
 * for it beside Rogan Joins, X007 none either). Relinked layout only (as x039_town_song's); its mark 0x060C3EF8 is inside the slot of
 * 0x060C3EF4 (416 bytes). With BPREP_FILL in bank (14 Dec 2026) it fills the joiners in when no screen opens instead (X007 had
 * no room): 396 bytes of the slot (x039_map.json's room) */
HELPER(0x060C3EF8)
__attribute__((noinline, noclone))
ORIG(0x060C3EF8) s32 x039_bprep_wanted(u32 bank)
{
    return bprep_wanted(bank);
}
#endif

#if OPT_SINGLE_WEAPON
#include "single_weapon.h"
/* OPT_SINGLE_WEAPON: whether item type t is a weapon the character's one weapon type (single_weapon.h) excludes, called by X002's x002_can_equip (SW_REFUSES) by address:
 * X002 has no room for the draw's code. In the dead tail of pcm_obj_create's slot (0x060C0440, 404 bytes, its C 204: free from
 * 0x060C050C to 0x060C05D4) */
HELPER(0x060C0510)
__attribute__((noinline, noclone))
ORIG(0x060C0510) u32 x039_single_refuses(const u8 *r, u32 id, u32 t)
{
    return sw_refuses(r, id, t);
}
#endif

#include "hq_sell.h"
#if OPT_HQ_SELL
/* Sell from HQ storage (hq_sell.h; 7 Dec 2026, round 94 HQS1): the pending sales and the leave window, pins in the dead tails of
 * X039's slots (X039 is resident from x002_main's first load, so wherever X026 sells and X002 leaves): x039_hq_add (X026's hq_sell:
 * the price onto the total, 68 bytes; until 15 Dec 2026, below) and x039_hq_leave (X002's x002_main, at the top of its scene loop: the total, the list of
 * lines, the black screen and the window, the lines read, scrolled and closed by a button, the window closed and the gold paid).
 * 15 Dec 2026, hqs7: the window's four parts (until then the pins x039_hq_open, x039_hq_loop, x039_hq_draw and x039_hq_close)
 * inline in x039_hq_leave, 328 bytes for the 648 of the five (the all-in-one's relinked X039 was 6 bytes over, hqs7_fit2).
 * 15 Dec 2026, hqs8: the owner's HQI1 A (sheet round 107): a scene change to the scene that ran (the HQ's inner door) shows nothing
 * and the total keeps waiting (hq_sell.h HQS_SAME_PLACE); X002 passes the scene table row it ran (RAN). Its first form compared the
 * scene file X002 has loaded (360 bytes), which the HQ's back room clears (hqs8_play2).
 * 15 Dec 2026, hqs9: main's bookcase pool fix (FIX_BOOKCASE_POOL, above) took the two tails these had (0x060C282C, 0x060C3BCC).
 * x039_hq_leave moved (hq_sell.h HQS_AT_LEAVE follows; tools/decomp/x039_map.json) to the dead tail of 0x060C3C54's slot (316
 * bytes, its C 220: 96 bytes from 0x060C3D30), which holds only the packed layout's jump to it (moved, as x039_bprep_wanted is);
 * the relinked layout keeps it at its mark, the bytes up to x039_bprep_wanted (060C3EF8) being free. x039_hq_add (68 bytes) is
 * gone: with both features the all-in-one's relinked X039 was 78 bytes over (hqs9_fit), so the add is inline in X026's hq_sell
 * (hq_sell.h hqs_add, as on the PC; X026 has 898 bytes free in the relinked builds) */
HELPER(0x060C3D30)
__attribute__((noinline, noclone))
ORIG(0x060C3D30) void x039_hq_leave(const u8 *ran)
{
    hqs_leave_body(ran);
}
#endif

#include "town_song.h"
#if CFG_HAS_TOWNS
/* Unbroken Music, Continues in towns (town_song.h; 4 Dec 2026, x2s): the song an arrival at a scene requests, called by
 * X002's x002_main by address (CFG_AT_TOWN_SONG, a pin in tools/decomp/x039_map.json): X002 has no room for its 324 bytes in the
 * all-in-one with the Synchronology. Relinked layout only (as the split battles': the pin's room is its code); its mark
 * 0x060C4E94 is inside the slot of 0x060C4E90 (268 bytes, its C 110) */
HELPER(0x060C4E94)
__attribute__((noinline, noclone, optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests")))
ORIG(0x060C4E94) s32 x039_town_song(const u8 *row)
{
    return cfg_town_song(row);
}
#endif

#include "first_person.h"  /* fp_kind: the project's indoor battles (wx_set) */
#define WX_DEFINE_SET 1
#include "weather.h"
#if OPT_CHANGING_WEATHER && OPT_CART_CODE && !defined(PLATFORM_PC)
#include "cart_map.h"      /* (snow7) CART_CALL: x039_weather's body in the cartridge code block */
#endif
#if OPT_CHANGING_WEATHER && !defined(PLATFORM_PC)
/* Changing Weather, Select Weather (weather.h wx_set; 12 Dec 2026): X002's x002_main calls this by address (WX_AT_SET, a pin in
 * tools/decomp/x039_map.json): X002 has no room for it in the all-in-one. Relinked layout only (as x039_town_song's); its mark 0x060C6204 is
 * inside the slot of 0x060C6200 (288 bytes) */
HELPER(0x060C6204)
__attribute__((noinline, noclone))
ORIG(0x060C6204) void x039_weather(s32 at)
{
#if OPT_CART_CODE
    /* (snow7, 17 Dec 2026) the body is the cartridge code block's wx_cart_set (weather.h WX_CART: the all-in-one's X039 had no room for
     * it with the owner's plan): X039 keeps the hook at X002's address. x002_main has loaded the block before either call */
    CART_CALL(wx_cart_set, void, (s32))(at);
#else
    wx_set(at);
#endif
}
#endif

#define RL_DEFINE_NEXT 1
#include "reserve_next.h"
#if OPT_RESERVES_ALWAYS && !defined(PLATFORM_PC)
/* Reserves always accessible (reserve_next.h; 12 Dec 2026): X002's x002_force_fit_export calls this by address (RL_AT_NEXT, a pin in
 * tools/decomp/x039_map.json): X002 has no room for it. Relinked layout only (as x039_town_song's); its mark 0x060C5108 is inside the
 * slot of 0x060C5104 (288 bytes) */
HELPER(0x060C5108)
__attribute__((noinline, noclone, RL_ATTR))
ORIG(0x060C5108) s32 x039_reserve_next(u32 bank)
{
    return reserve_next(bank);
}
#endif

/* OPT_WEAPON_COLOURS (4 Dec 2026, wcr): the weapon colours' data (weapon_colours.h; 4,217 bytes from the build's own weapon_colours_gen.h) lives here, not in
 * X014 (whose room it took: a real build stopped at S2's stage lists). X039 is resident from x002_main's first load to the ending, so every
 * combat has it. Three HELPER sections the relinked layout places in X039's free parts (the marks follow the pin below inside the dead tail of
 * pcm_obj_create's slot, which x039_single_refuses starts: 0x060C0584-0x060C05D4, 80 bytes), and x039_wc_head, a pin X014's wc_apply calls
 * (WC_AT_HEAD) for the head that holds the tables' addresses. No file: the header does not exist and nothing is compiled */
/* (4 Dec 2026, SF3PC) the define and the include stay outside the switch's arm, as in x014.c: a header included inside an arm may not
 * name .orig. sections as literals (the PC's switch rewrite refuses it); with the switch off the header defines nothing */
#define WC_DEFINE_DATA 1
#include "weapon_colours.h"
#if OPT_WEAPON_COLOURS
#ifdef WC_ON
HELPER(0x060C0584)
HELPER(0x060C0590)
HELPER(0x060C0594)
HELPER(0x060C0598)
__attribute__((noinline, noclone))
ORIG(0x060C0584) const struct wc_head *x039_wc_head(void)
{
    return &wc_head;
}
#endif
#endif
