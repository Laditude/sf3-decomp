/* Shared definitions for the SF3 functional decomp (docs/STRUCTURE.md, decomp/README.md).
 *
 * A decompiled function carries the address of the original it replaces: ORIG(0x0609E8A4) puts it in section
 * ".orig.0x0609E8A4", and tools/decomp/hybrid.py links it there (or behind a jump stub when it doesn't fit),
 * leaving every other byte of the module original. Calls to code that isn't decompiled yet go to its address. */
#ifndef SF3_H
#define SF3_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

/* SH-2 status register access (the interrupt level: SR bits 4-7), and the other SH-only asm the PC build replaces
 * (25 Nov 2026; docs/BUILDING.md "PLATFORM_PC and OPT()"). On the Saturn each is exactly the asm the files had, so the
 * bytes are unchanged; under PLATFORM_PC they are calls the platform provides (SF3PC keeps a status word per CPU).
 *   SF3_SR_GET(v): v = SR.   SF3_SR_SET(v): SR = v, a memory barrier.
 *   Variants with the clobbers of the six sites that had their own asm (26 Nov): SF3_SR_GET_MEM (stc, "memory"),
 *   SF3_SR_SET_T (ldc, "memory" and "t"), SF3_SR_SET_PLAIN (ldc, no clobber). Same PC calls as the plain pair.
 *   SF3_CALLER_R13(v): v = the caller's r13 (an uninitialised local the original reads: effects 31 and 34 read 1ST's
 *   frame wait's counter, or what a test left there); on PC the platform's value for it.
 *   SF3_TRAPA(n): trapa #n (a literal n), the original's "this must not happen" stop; on PC the platform reports and stops. */
#ifdef PLATFORM_PC
u32 sf3_pc_sr_get(void);
void sf3_pc_sr_set(u32 v);
extern s32 sf3_pc_caller_r13;
/* SGL's two caps (wide ids phase 1, 47a): the points one mesh may have (Saturn: the word 0x06010150, 512) and the polygons one frame may
 * hold (word 0x06010152, S3 1500). PC only; the platform sets them before the first sgl_screen_init (points at most 65,535, polygons at most 32,767: they share
 * GBR+136's two halves, and the slave adds 1 to the polygon half (0x060FFC88) per culled polygon in a frame (1st_sgl7.c:611), so a polygon
 * cap near 65,535 wraps to 0 and drops the rest of the frame; measured by SF3PC 30 Nov 2026). */
extern u32 sgl_cap_points;
extern u32 sgl_cap_polys;
/* Combat model polygons (wide ids phase 2, 47b): the polygons one model may have, i.e. the gouraud colour records X014 and X044 give each
 * side of a combat (Saturn: 512 a side, 1,024 records at *0x0609A520 / *0x0607DE4C, 0x060B6000, followed by X014's part pool 0x060B8000). PC only:
 * the platform sets pc_model_polys before the first combat (0 = the Saturn's 512); the code clamps it to PC_MODEL_POLYS_MAX, the room the
 * VDP1 handles 0xFA00-0xFEFF leave below the shared tables at 0xFF00 (two sides x 640 x 8 bytes). The records and the shade table (a halfword
 * a point, 4,096 points: a mesh is at most 0x8000 bytes) live in PC_SZ_* tables (docs/PC_SIZES.md P30). */
extern u32 pc_model_polys;
#define PC_MODEL_POLYS_MAX  640
#define PC_SZ_GOU_RECS      0x2478E000   /* 2 x 640 records of 8 bytes (0x2800) */
#define PC_SZ_GOU_SHADE     0x24791000   /* 4,096 halfwords (0x2000) */
static inline u32 pc_model_polys_now(void)
{
    u32 n = pc_model_polys;
    return n == 0 ? 512 : (n > PC_MODEL_POLYS_MAX ? PC_MODEL_POLYS_MAX : n);
}
void sf3_pc_trap(u32 n);
#define SF3_SR_GET(v)       ((v) = sf3_pc_sr_get())
#define SF3_SR_GET_MEM(v)   ((v) = sf3_pc_sr_get())
#define SF3_SR_SET(v)       sf3_pc_sr_set(v)
#define SF3_SR_SET_T(v)     sf3_pc_sr_set(v)
#define SF3_SR_SET_PLAIN(v) sf3_pc_sr_set(v)
#define SF3_CALLER_R13(v)   ((v) = sf3_pc_caller_r13)
#define SF3_TRAPA(n)        sf3_pc_trap(n)
/* PC_ICON_TEX(src, w, h): a menu icon's image (w x h bytes, 8 bits a dot, at Saturn address src) is about to be uploaded as a texture
 * (the owner, 12 Dec 2026: the icon menus' icons smoothed as the text is). The PC notes the image's bytes, so its renderer knows the
 * texture as an icon wherever it is drawn (SF3PC runtime/app/iconpack.cpp); the Saturn does nothing (no code). */
void sf3_pc_icon_tex(u32 src, s32 w, s32 h);
#define PC_ICON_TEX(src, w, h) sf3_pc_icon_tex((u32)(src), (s32)(w), (s32)(h))
/* PC_SPRITE_TEX(id, src, w, h): a frame of character sprite set id (w x h 16-bit dots at Saturn address src), just decompressed, is about
 * to be uploaded (X005 x005_instance_draw: the figures on maps and in battles). The PC notes it, so its renderer can smooth the sprite's
 * outline (the owner, 12 Dec 2026: "smooth only the outline of sprites", character sprites only; SF3PC runtime/app/spriteedge.cpp) */
void sf3_pc_sprite_tex(s32 id, u32 src, s32 w, s32 h);
#define PC_SPRITE_TEX(id, src, w, h) sf3_pc_sprite_tex((s32)(id), (u32)(src), (s32)(w), (s32)(h))
/* (12 Dec 2026, Item descriptions, OPT_WEAPON_TEXT) message MSG's codes for the row's choice MODE (0 as translated, 1 the curse icon, 2 the
 * purple name) when MSG is an item's name or description (0x51C / 0x3A6 + id) and the bank holds it in another form: their Saturn address
 * (0-ended, as an appended item's text: x003_code reads them as they are), else 0: the bank's own. DEC: the decoder that asks (0 x003_open,
 * 1 x003_open2), each with a buffer of its own. The forms: the install's table (SF3PC p0/src/itemtext.cpp; tools/text/item_text.py ALT) */
u32 sf3_pc_item_text(s32 msg, s32 mode, s32 dec);
#else
#define PC_ICON_TEX(src, w, h) ((void)0)
#define PC_SPRITE_TEX(id, src, w, h) ((void)0)
#define SF3_SR_GET(v)       __asm__ volatile("stc sr,%0" : "=r"(v))
#define SF3_SR_SET(v)       __asm__ volatile("ldc %0,sr" : : "r"(v) : "memory")
#define SF3_SR_GET_MEM(v)   __asm__ volatile("stc sr,%0" : "=r"(v) : : "memory")
#define SF3_SR_SET_T(v)     __asm__ volatile("ldc %0,sr" : : "r"(v) : "memory", "t")
#define SF3_SR_SET_PLAIN(v) __asm__ volatile("ldc %0,sr" : : "r"(v))
#define SF3_CALLER_R13(v)   __asm__ volatile ("mov r13,%0" : "=r"(v) : : "r13")
#define SF3_TRAPA(n)        __asm__ volatile("trapa #" #n)
#endif
#include "pc_sizes.h"   /* the PC's table places and the limits the platform sets (X005's pool, X006's view window); the Saturn's constants */

/* PC-only frame caps on graphical-only waits (SF3PC request 39, 28 Nov 2026). A wait that only ends when a kept model is shown
 * again, or a task flag is set, can spin forever on the PC if the thing it waits for never comes (the Saturn's timing made it
 * come). Under PLATFORM_PC each such loop gives up after PC_WAIT_CAP_FRAMES passes, calls sf3_pc_wait_capped(site) once and
 * carries on as if the wait had ended. Nothing in these loops writes flags or game state. On the Saturn every macro below is
 * empty or just its condition, so the objects are byte-identical.
 *   sf3_pc_wait_capped(site): SF3PC implements it (log "wait capped at <site>", once per capped wait); site is a short name
 *   such as "e19_end". PC_WAIT_DECL(c): the counter, before the loop.   PC_WAIT_WHILE(c, site, cond): the loop condition.
 *   PC_WAIT_BREAK(c, site): the last statement of a for (;;) body. */
#define PC_WAIT_CAP_FRAMES 600
#ifdef PLATFORM_PC
void sf3_pc_wait_capped(const char *site);
static inline int sf3_pc_wait_tick(s32 *c, const char *site)
{
    if (++*c < PC_WAIT_CAP_FRAMES)
        return 1;
    if (*c == PC_WAIT_CAP_FRAMES)
        sf3_pc_wait_capped(site);
    return 0;
}
#define PC_WAIT_DECL(c)            s32 c = 0;
#define PC_WAIT_WHILE(c, site, cond) ((cond) && sf3_pc_wait_tick(&(c), (site)))
#define PC_WAIT_BREAK(c, site)     if (!sf3_pc_wait_tick(&(c), (site))) break;
#else
#define PC_WAIT_DECL(c)
#define PC_WAIT_WHILE(c, site, cond) (cond)
#define PC_WAIT_BREAK(c, site)
#endif

#define ORIG(addr) __attribute__((section(".orig." #addr), noinline, used))
/* written for ORIG() by tools/decomp/hybrid.py (--pack-keep) where a function stays the original's code: noipa, so
 * that the C calling it assumes nothing about it from its C (which registers it leaves alone: IPA-RA) */
#define ORIG_KEPT(addr) __attribute__((section(".orig." #addr), noipa, used))
/* the address of the function the original has at addr, as a number (a script pointer, a task, a callback). Written
 * for numbers that name a function of the same file (9 Nov 2026, tools/decomp/symbolize.py), so that its code can
 * move. In a slotted build (tools/decomp/hybrid.py) it is addr itself (the slot, or its jump, is there), so the code
 * is the same as with the number; in a normally linked one (tools/decomp/relink.py, FN_LINKED) it is a symbol the
 * linker gives where the function now is (relink.py declares each one: _fn_0x...). */
#ifdef FN_LINKED
#define FN(addr) ((s32)_fn_##addr)
#else
#define FN(addr) ((s32)(addr))
#endif
/* a function of 1ST by its original address, named from another file (a module's or a scene's C; 11 Nov 2026,
 * tools/decomp/symbolize_1st.py): the number itself in a slotted or packed build, so those stay byte-identical; in
 * the whole-game link (tools/decomp/link_game.py, GAME_LINKED) the function's address in the linked 1ST, from the
 * 1st_map.h that link writes into the build's source folder (FN1ST_0x... for each of 1ST's C functions) */
#ifdef GAME_LINKED
#include "1st_map.h"
#define FN1ST(addr) ((s32)FN1ST_##addr)
#else
#define FN1ST(addr) ((s32)(addr))
#endif

#include "options.h"     /* named build switches, all off unless a preset turns them on */
/* the weapon areas Cleave and Pierce are built (options.h ATTACK_AREA, with NEW_ATTACK_TARGETING) */
#define ATTACK_AREA_ON (OPT_NEW_ATTACK_TARGETING && OPT_ATTACK_AREA)
#define ATTACK_AREA_A  (ATTACK_AREA_ON && OPT_ATTACK_AREA == 1)     /* mode A: one scene, the other units as lines */
#define ATTACK_AREA_B  (ATTACK_AREA_ON && OPT_ATTACK_AREA == 2)     /* mode B: one scene per unit hit */
#include "registry_monsters.h"   /* the monster id's accessors (MON_ID ...): r[0x78] with OPT_WIDE_MONSTER_IDS off */
#include "registry_specials.h"   /* the special id's accessors (SPEC_OF ...): r[0x38 + k] with OPT_EXTENDED_SPECIALS off */

/* an entry point of original code that the disassembler doesn't find (reached only through a register, no
 * prologue) and that isn't decompiled yet: hybrid.py and funcdiff.py read ENTRY(0x...) from the C file as a function
 * start, so the slot before it ends there (else a decompiled neighbour's slot would run over it). Expands to nothing. */
#define ENTRY(addr)

/* beside an ENTRY: original code entered only from inside functions that are C in this file, whose C does its work
 * itself (scene files: SHC's block move's 16-word copy, which sc_movmem and sc_movmem_tail enter at a computed point
 * to copy a block's last 0-16 words). tools/decomp/scenes.py writes it where the library declares the function
 * (LIBTAIL below), every copy of the functions entering it is linked, and nothing else in the file refers into it.
 * A slotted build leaves its bytes as they are (never run); tools/decomp/relink.py drops them. Expands to nothing. */
#define TAIL(addr)

/* beside the ORIG() of a function the original doesn't have (a build option's code moved out of a function that must
 * stay at its address, which the option made too big): its address, 4-aligned, inside the dead tail of another
 * function's slot that the C there leaves free. hybrid.py ends that slot at it and gives the helper the rest. Written
 * only where the helper is defined (under its option; with the option off the mark is ignored). Expands to nothing. */
#define HELPER(addr)

/* NOT_CODE(addr), beside the ENTRY the build adds for an address the finder took for a function start but that is data (S2 X1BTL205
 * 0x060608CA, inside the scene's warp table): a packed build leaves its bytes (no slot), tools/decomp/relink.py keeps them
 * as data instead of refusing the file for "functions not in C". Expands to nothing. */
#define NOT_CODE(addr)

/* an address the disassembler takes for a function start (a run of register pushes inside a function, X014
 * 0x06090B0C) that isn't one: hybrid.py and funcdiff.py read MIDDLE(0x...) and drop it from the starts, so the
 * function holding it gets its whole slot. Expands to nothing. */
#define MIDDLE(addr)

/* a word of the original inside a function's slot that stays where it is: a literal that scenes and patches rewrite
 * (X023's shop lists pointer 0x0607AF70, SDK X023_SHOP_LISTS), read by the C at that address. hybrid.py ends the slot
 * of the function holding it there (its C must fit before it, else it goes to the overflow area) and leaves the
 * original bytes from it on. Expands to nothing. */
#define KEEP(addr)

/* a function that must see every register as its caller left it (1ST's DSP interrupt 0x060103EC, called through a
 * dispatcher that saves nothing): when hybrid.py moves it to the overflow area, its slot's jump keeps r0 (pushed,
 * then popped in the jump's delay slot). Expands to nothing. */
#define KEEPR0(addr)

/* a number that looks like an address inside a function the C replaces but is only a value (a returned constant, the
 * base of an array that is never read at that address): hybrid.py's CKEEP skips it, so the original code there isn't
 * kept as an island. NUMBER(0x0603A9A2) is the number itself. */
#define NUMBER(x) (x)

/* a function whose caller expects MACH and MACL as they were (SGL's vertical-blank handlers 0x0600407E and
 * 0x060041D4, called through a dispatcher that saves r0-r7, PR and GBR only): hybrid.py starts its section with a
 * wrapper that pushes MACH, MACL and PR, calls the C and pops them (no stack arguments then). Expands to nothing. */
#define SAVEMAC(addr)

/* data a build option writes over the original's at addr (12 Nov 2026; the first: X019's monster records under
 * OPT_FIX_KRAKEN_SLOW): a const array of plain bytes (no address) in section ".data_at.<addr>"; hybrid.py and
 * relink_modules.py write it at addr, which must be the module's data (no function's slot, outside a relinked code
 * region). Written only inside #if OPT_...: with the option off nothing is compiled and the build is the original's.
 * The address is a literal (the section's name), the bytes the C's. */
#define DATA_AT(addr) __attribute__((section(".data_at." #addr), used))

/* scene files (decomp/s3/scenes, tools/decomp/scenes.py): a library function written from one file's copy and linked
 * at every copy's address, and a variable or scene function it uses (its address in that file; the build finds it
 * in the others). The build replaces both before compiling. */
#define LIB(file, addr)
#define LIBSYM(file, addr)
/* a TAIL function (above) in the library: its model copy and the library functions that enter it; one line, which
 * the build leaves out of the generated sources */
#define LIBTAIL(file, addr, ...)

/* memory at a fixed address */
#define MEM8(a)  (*(volatile u8 *)(a))
#define MEM16(a) (*(volatile u16 *)(a))
#define MEM32(a) (*(volatile u32 *)(a))
#define MEMS8(a)  (*(volatile s8 *)(a))
#define MEMS16(a) (*(volatile s16 *)(a))
#define MEMS32(a) (*(volatile s32 *)(a))

/* the retail debug code (OPT_STRIP_DEBUG; docs/DEBUG_FUNCTIONS.md): written around every read of the debug byte
 * 0x06023A1E as the C has it, DEBUG_ONLY(MEM8(0x06023A1E)) (1ST clears the byte at boot; the retail pad 2 code B + X + Z
 * in Gabriel's room and the developers' boot path set it), and around the test that registers that code's task. With
 * OPT_STRIP_DEBUG each is 0, so the compiler drops what the tests guard (the debug prints, beeps, button functions and
 * the debug menu's entries) and keeps what runs with the byte at 0; with it off it is the C's own, token for token.
 * Writes of the byte are never wrapped */
#if OPT_STRIP_DEBUG
#define DEBUG_ONLY(x) 0
#else
#define DEBUG_ONLY(x) x
#endif

/* a function at a fixed address: CALLF(0x0602A084, u8 *, (s32))(id) */
#define CALLF(addr, ret, args) ((ret (*) args)(addr))

/* ---- Scenario 3 engine (V1.001) entry points used by decompiled code ------------------------------ */
/* X002 (0x0602A000) */
#define s3_unit_record   CALLF(0x0602A084, u8 *, (s32))      /* unit id -> 0xB0-byte record (ENGINE_NOTES) */

#endif
