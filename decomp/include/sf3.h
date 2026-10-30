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

#define ORIG(addr) __attribute__((section(".orig." #addr), noinline, used))

#include "options.h"     /* named build options, all off unless a build profile turns them on */

/* an entry point of original code that the disassembler doesn't find (reached only through a register, no
 * prologue) and that isn't decompiled yet: hybrid.py and funcdiff.py read ENTRY(0x...) from the C file as a function
 * start, so the slot before it ends there (else a decompiled neighbour's slot would run over it). Expands to nothing. */
#define ENTRY(addr)

/* an address the disassembler takes for a function start (a run of register pushes inside a function, X014
 * 0x06090B0C) that isn't one: hybrid.py and funcdiff.py read MIDDLE(0x...) and drop it from the starts, so the
 * function holding it gets its whole slot. Expands to nothing. */
#define MIDDLE(addr)

/* memory at a fixed address */
#define MEM8(a)  (*(volatile u8 *)(a))
#define MEM16(a) (*(volatile u16 *)(a))
#define MEM32(a) (*(volatile u32 *)(a))
#define MEMS8(a)  (*(volatile s8 *)(a))
#define MEMS16(a) (*(volatile s16 *)(a))
#define MEMS32(a) (*(volatile s32 *)(a))

/* a function at a fixed address: CALLF(0x0602A084, u8 *, (s32))(id) */
#define CALLF(addr, ret, args) ((ret (*) args)(addr))

/* ---- Scenario 3 engine (V1.001) entry points used by decompiled code ------------------------------ */
/* X002 (0x0602A000) */
#define s3_unit_record   CALLF(0x0602A084, u8 *, (s32))      /* unit id -> 0xB0-byte record (ENGINE_NOTES) */

#endif
