/* X014 (S3 V1.001, base 0x06088000, file 0x1D0, 85,744 bytes): the combat scenes. Loaded at 0x06088000 (X017,
 * X018, X032 and X035 share the address) for a battle's actions: X007 calls export 33 (0x06089A4C) with the two
 * sides, and the scene runs X013's command script (ENGINE_NOTES "Combat scenes, X014"). Slots 0-91 are exports
 * (0x06088000 + 12 k), slots 92-132 data words ({pointer, 0, 0}), slot 133 an export again. The code is
 * 0x06088648-0x06099E18, data after it, variables past the file's end from 0x0609CEF0. All 406 functions are here
 * (the 329 the disassembler finds less its false start 0x06090B0C, and 78 it doesn't); 88 don't fit their slots and are
 * linked in the overflow area (`hybrid.py --ovl 02702000`, cartridge RAM), a jump left in the slot. Its slots in
 * SCENE_API 4.6, what it does in ENGINE_NOTES. */
#include "sf3.h"
#include "banks.h"         /* OPT_SCENARIO_BANKS: a bank's battle block (BANK_BATTLE) */
#include "config_page.h"   /* OPT_CONFIG_PAGE: the tint list's added rows on or off (CFG_TINTS) */
#include "widescreen.h"    /* OPT_WIDESCREEN_3D: the light of light table 2 (x014_model_render) */
#include "wide_spells.h"   /* OPT_WIDE_SPELLS: 16-bit spell ids on the PC (the level-up message, the effect slots) */
#include "spell_slots.h"   /* OPT_SPELL_SLOTS: a unit's spell slot k (the level-up message) */
#include "combat_fade.h"   /* OPT_COMBAT_FADE_PCT: the entry fade-in's length (COMBAT_FADE) */
/* (COMBAT_FAST_LOAD, the exit's read-ahead below; not the PC, which has no CD buffer) */
#if OPT_COMBAT_FAST_LOAD && !defined(PLATFORM_PC)
#define X014_MAP_AHEAD 1
#else
#define X014_MAP_AHEAD 0
#endif
#include "weather.h"        /* OPT_CHANGING_WEATHER: the weather in force (WX_NOW) and its tints */
#include "polygon_defeat.h" /* OPT_POLYGON_DEFEAT: the break's records (PD_AT) */
#include "combat_polys.h"  /* OPT_COMBAT_POLYS_552: 552 polygons a side (CP552_*) */

/* 1ST */
#define s1st_0D198          CALLF(FN1ST(0x0600D198), void, (u32))
#define s1st_D108           CALLF(FN1ST(0x0600D108), void, (s32, s32))
#define s1st_D114           CALLF(0x0600D114, void, (u32))
#define s1st_DFEC           CALLF(FN1ST(0x0600DFEC), void, (u32))
#define s1st_E06C           CALLF(FN1ST(0x0600E06C), void, (s32))
#define s1st_E078           CALLF(FN1ST(0x0600E078), void, (u32, s32))
#define s1st_0D04C          CALLF(FN1ST(0x0600D04C), s32, (s32 *, s32, s32 *, s32))
#define s1st_print_str      CALLF(FN1ST(0x0600D298), void, (u32, u16 *))  /* an ASCII string into text cells */
#define s1st_print_hex      CALLF(FN1ST(0x0600D2B4), void, (u32, u16 *))  /* eight hex digits into text cells */
#define s1st_print_number   CALLF(FN1ST(0x0600CB34), void, (u32, u16 *))  /* an SGL fixed-point number into text cells */
#define s1st_to_bcd         CALLF(FN1ST(0x0600E8B0), u32, (s32))          /* a number as 8 BCD digits */
#define s1st_057E0          CALLF(FN1ST(0x060057E0), s32, (s32))          /* SGL's cosine (16.16 of an angle) */
#define s1st_sin            CALLF(FN1ST(0x06005804), s32, (s32))          /* SGL's slSin */
#define s1st_05544          CALLF(FN1ST(0x06005544), void, (u16 *, s32))  /* a sprite command drawn at a depth */
#define s1st_055BC          CALLF(FN1ST(0x060055BC), void, (s32, s32, s32))
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))
#define s1st_09BCC          CALLF(FN1ST(0x06009BCC), void, (s32, s32, s32, s32 *))
#define s1st_09A64          CALLF(0x06009A64, void, (s32))
#define s1st_09B54          CALLF(FN1ST(0x06009B54), void, (s32))
#define s1st_09D18          CALLF(FN1ST(0x06009D18), void, (s32))
#define s1st_09D28          CALLF(FN1ST(0x06009D28), void, (void))
#define s1st_09D50          CALLF(FN1ST(0x06009D50), void, (void))
#define s1st_09CF8          CALLF(FN1ST(0x06009CF8), void, (s32, s32))
#define s1st_09CC8          CALLF(FN1ST(0x06009CC8), void, (s32 *))
#define s1st_isqrt          CALLF(FN1ST(0x0600A6B8), s32, (s32))          /* integer square root */
#define s1st_sqrtfx         CALLF(FN1ST(0x0600A6E4), s32, (s32))          /* square root << 8 */
#define s1st_shr            CALLF(0x06020D3C, u32, (u32, s32))     /* r4 >> r5, unsigned */
#define s1st_CA84           CALLF(FN1ST(0x0600CA84), s32, (s32 *, s32 *)) /* a point on screen: its depth, 0 out of view */
#define s1st_05708          CALLF(0x06005708, void, (s32 *, s32, u32)) /* a sprite quad drawn (screen points, depth,
                                                                          attributes) */
#define s1st_handle_alloc   CALLF(FN1ST(0x06013C38), s32, (void))         /* a sprite handle */
#define s1st_gouraud        CALLF(FN1ST(0x06013DA8), s32, (u32, u32, u32, u32))   /* a gouraud table of four colours:
                                                                              its handle */
#define s1st_15174          CALLF(FN1ST(0x06015174), s32, (s32, u32, u32, s32))   /* (17, record, function, 1): an animated
                                                                              texture registered */
#define s1st_152A0          CALLF(FN1ST(0x060152A0), s32, (s32, u32, s32))        /* (34, record, 0) */
#define s1st_152E8          CALLF(FN1ST(0x060152E8), void, (u32))         /* an animated texture removed */
#define s1st_139F8          CALLF(FN1ST(0x060139F8), void, (u32))         /* a sprite handle freed */
#define s1st_C7F0           CALLF(FN1ST(0x0600C7F0), void, (s32 *))       /* the matrix multiplied by a 3 x 4 */
#define s1st_133CC          CALLF(0x060133CC, void, (void))
#define s1st_13274          CALLF(0x06013274, void, (u32, s32, s32, u32))
#define s1st_11AA8          CALLF(FN1ST(0x06011AA8), s32, (s32))          /* a file opened: its handle */
#define s1st_19E84          CALLF(FN1ST(0x06019E84), void, (s32, s32 *, s32 *, s32 *))   /* its sector size, sectors, last
                                                                                     sector's bytes */
#define s1st_19C98          CALLF(FN1ST(0x06019C98), void, (s32))         /* a file closed */
#define s1st_12144          CALLF(FN1ST(0x06012144), s32, (s32))          /* a queued load waited for */
#define s1st_queue_load_r   CALLF(FN1ST(0x060124BC), s32, (s32, u32))     /* s1st_queue_load, its result kept */
#define s1st_D0C8           CALLF(FN1ST(0x0600D0C8), void, (u32, u32, s32))   /* a copy (destination, source, bytes) */
#define s1st_13424          CALLF(0x06013424, void, (u16 *))       /* the light's colour table for what follows */
#define s1st_13374          CALLF(0x06013374, void, (u32, u32))    /* a polygon list drawn lit (list, light) */
#define s1st_divfx          CALLF(FN1ST(0x06005530), s32, (s32, s32))     /* SGL's slDivFX: (b << 16) / a, the divider */
#define s1st_13224          CALLF(0x06013224, void, (u32, s32 *))  /* a point through the matrix */
#define s1st_0A274          CALLF(FN1ST(0x0600A274), void, (s32 *))       /* the matrix stored (out) */
#define s1st_shl            CALLF(0x06020C6C, u32, (u32, s32))     /* r4 << r5 */
#define s1st_0CD64          CALLF(FN1ST(0x0600CD64), void, (u32, u32, u32, u32))  /* a polygon's normal from three points */
#define s1st_tan            CALLF(FN1ST(0x060170A4), s32, (s32))
#define s1st_mulfx          CALLF(FN1ST(0x0600A6AC), s32, (s32, s32))     /* 16.16 multiply */
#define s1st_atan           CALLF(FN1ST(0x0600A6F0), s32, (s32, s32))     /* an angle (SGL's slAtan) */
#define s1st_CCF0           CALLF(FN1ST(0x0600CCF0), void, (s32))         /* the view angle (sets the zoom *0x060FFC68) */
#define s1st_DEC0           CALLF(FN1ST(0x0600DEC0), void, (u32))
#define s1st_C7D4           CALLF(FN1ST(0x0600C7D4), void, (s32))
#define s1st_CB28           CALLF(FN1ST(0x0600CB28), void, (s32, s32))
#define s1st_C90C           CALLF(FN1ST(0x0600C90C), void, (void))
#define s1st_C9F4           CALLF(FN1ST(0x0600C9F4), void, (s32 *, s32 *))   /* a point's screen position */
#define s1st_CD5C           CALLF(FN1ST(0x0600CD5C), void, (s32))
#define s1st_CF84           CALLF(FN1ST(0x0600CF84), void, (s32, s32, u32))
#define s1st_CFA8           CALLF(FN1ST(0x0600CFA8), void, (s32, s32, u32))
#define s1st_C91C           CALLF(FN1ST(0x0600C91C), s32, (u32, u32))     /* a part's bounding sphere on screen (>= 0) */
#define s1st_CCD4           CALLF(FN1ST(0x0600CCD4), void, (s32, s32, u32, u32))   /* the 3D window (x0, y0, x1, y1) */
#define s1st_E914           CALLF(FN1ST(0x0600E914), void, (u32, s32 *))
#define s1st_E2AC           CALLF(FN1ST(0x0600E2AC), void, (s32))
#define s1st_E590           CALLF(FN1ST(0x0600E590), void, (s32))
#define s1st_E59C           CALLF(FN1ST(0x0600E59C), void, (s32, s32))
#define s1st_E5A8           CALLF(FN1ST(0x0600E5A8), void, (s32))
#define s1st_E5BC           CALLF(FN1ST(0x0600E5BC), void, (s32))
#define s1st_E5EC           CALLF(FN1ST(0x0600E5EC), void, (s32, s32, s32, s32, s32, u32, u32))   /* the projection window */
#define s1st_E6BC           CALLF(FN1ST(0x0600E6BC), void, (s32))
#define s1st_9BF8           CALLF(FN1ST(0x06009BF8), void, (u32, u32, s32))   /* the camera (position, target, roll) */
#define s1st_A234           CALLF(0x0600A234, void, (s32, s32))
#define s1st_A274           CALLF(FN1ST(0x0600A274), void, (u32))
#define s1st_CC60           CALLF(FN1ST(0x0600CC60), void, (u32))
#define s1st_FAE8           CALLF(FN1ST(0x0600FAE8), void, (void))
#define s1st_9D0C           CALLF(FN1ST(0x06009D0C), void, (s32, s32))
#define s1st_rand16         CALLF(FN1ST(0x0600E820), s32, (void))
#define s1st_CC7C           CALLF(FN1ST(0x0600CC7C), void, (u32))
#define s1st_load_part      CALLF(FN1ST(0x060124DC), s32, (s32, u32, u32, u32))   /* part of a file queued (id, address,
                                                                      offset, bytes) */
#define s1st_handle_layout  CALLF(FN1ST(0x06013A80), s32, (s32, s32, s32, s32, u32, s32))   /* a VDP1 texture slot laid out */
#define s1st_callbacks_reset CALLF(FN1ST(0x06010BA8), void, (void))        /* GFS's file handles reset */
#define s1st_load_flush     CALLF(FN1ST(0x06011F7C), void, (void))        /* every queued read dropped */
#define s1st_load_drop      CALLF(FN1ST(0x06012020), void, (s32))         /* one file's reads dropped */
#define s1st_121B8          CALLF(FN1ST(0x060121B8), s32, (s32))          /* a queued read still pending (its entry) */
#define s1st_121D8          CALLF(FN1ST(0x060121D8), s32, (void))         /* reads still in progress */
#define s1st_load_wait      CALLF(FN1ST(0x060120D8), void, (void))        /* until the load queue is empty */
#define s1st_file_busy      CALLF(FN1ST(0x060121F8), s32, (s32))          /* a file still queued or reading */
#define s1st_load_at        CALLF(FN1ST(0x06012510), s32, (s32, u32, s32, s32))   /* part of a file loaded now (id, address,
                                                                      offset, bytes) */
#define s1st_queue_load     CALLF(FN1ST(0x060124BC), void, (s32, u32))    /* a whole file queued (id, address) */
#define s1st_13814          CALLF(FN1ST(0x06013814), s32, (s32))
#define s1st_13C94          CALLF(FN1ST(0x06013C94), void, (void))
#define s1st_fade_wait      CALLF(FN1ST(0x06014090), void, (void))
#define s1st_fade_in        CALLF(FN1ST(0x06014260), void, (s32, s32))
#define s1st_145B4          CALLF(FN1ST(0x060145B4), void, (u32, s32, s32))
#define s1st_1568A          CALLF(0x0601568A, void, (s32))
#define s1st_15676          CALLF(0x06015676, s32, (void))
#define s1st_156F0          CALLF(FN1ST(0x060156F0), void, (s32, s32, s32))
#define s1st_145F0          CALLF(FN1ST(0x060145F0), void, (s32 *, s32, s32, s32 *))
#define s1st_15018          CALLF(FN1ST(0x06015018), void, (void))
#define s1st_task_remove    CALLF(FN1ST(0x06010D14), s32, (u32))
#define s1st_sound          CALLF(FN1ST(0x060128E8), s32, (s32))          /* a sound command queued */
#define s1st_1342A          CALLF(0x0601342A, void, (u32))
#define s1st_13BEC          CALLF(FN1ST(0x06013BEC), u32, (s32))          /* a sprite slot's VDP1 address */
#define s1st_1417C          CALLF(FN1ST(0x0601417C), void, (s32, s32, s16 *))   /* a colour offset set (id, frames, rgb) */
#define s1st_142CC          CALLF(FN1ST(0x060142CC), void, (s32, s32, s32))
#define s1st_1464C          CALLF(FN1ST(0x0601464C), void, (u32, s32 *, s32 *))
#define s1st_15620          CALLF(0x06015620, s32, (void))
#define s1st_15650          CALLF(0x06015650, s32, (void))
#define s1st_15740          CALLF(FN1ST(0x06015740), s32, (u32))
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))
#define s1st_decompress     CALLF(FN1ST(0x06012FF8), s32, (u32, u32))     /* (source, destination) */
#define s1st_16CE6          CALLF(0x06016CE6, void, (u32))
#define s1st_dma_copy       CALLF(FN1ST(0x06016E04), s32, (u32, u32, s32))   /* (destination, source, bytes) */
#define s1st_16ED4          CALLF(FN1ST(0x06016ED4), void, (u8 *, u32, s32))
#define s1st_task_add       CALLF(FN1ST(0x06010C64), s32, (u32, s32))
#define s1st_frame_wait     CALLF(FN1ST(0x060111C0), s32, (s32))          /* n frames */
#define s1st_11560          CALLF(FN1ST(0x06011560), void, (void))        /* an empty function */
#define s1st_rand_below     CALLF(FN1ST(0x060137BC), s32, (s32))          /* 0..n-1 */
#define s1st_vram_used      CALLF(FN1ST(0x06013C0C), u32, (void))
#define s1st_text_cell      CALLF(FN1ST(0x06013C7C), u16 *, (s32, s32))   /* the text cell at (x, y) */
#define s1st_debug_print    CALLF(FN1ST(0x060142E8), void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_debug_value    CALLF(FN1ST(0x0601431C), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_debug_number   CALLF(FN1ST(0x06014354), void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_debug_mark     CALLF(FN1ST(0x060146C4), void, (void))
#define s1st_1514C          CALLF(FN1ST(0x0601514C), void, (void))
#define s1st_memcpy         CALLF(0x06020F08, void, (void *, const void *, u32))
#define s1st_memset         CALLF(0x06020EB4, void *, (void *, s32, u32))

/* X002 (0x0602A000) */
#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +0x1A the battle's map,
                                                                      +0xFA Voice */
#define x002_item           CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))         /* export 36: a unit's current stats recomputed */
#define x002_maxhp_add      CALLF(0x0602A2AC, void, (s32, s32))
#define x002_maxmp_add      CALLF(0x0602A2B8, void, (s32, s32))
#define x002_nibble         CALLF(0x0602A0FC, u32, (u32))          /* export 21: a 4-bit field (the force at 4 x id) */
#define x002_hp_add         CALLF(0x0602A294, void, (s32, s32))    /* a unit's HP + n, kept within 0..max */
#define x002_mp_add         CALLF(0x0602A2A0, void, (s32, s32))    /* its MP + n */
#define x002_prefetch_map   CALLF(0x0602A030, void, (void))        /* the battle map's files queued */
#define x002_tier           CALLF(0x0602A1BC, s32, (s32))          /* export 37: a unit's class tier (0-2) */
#define x002_export64       CALLF(0x0602A300, s32, (s32))
#define x002_flag           CALLF(0x0602A090, s32, (s32))          /* export 12: event flag n set */
#define x002_flag_set       CALLF(0x0602A09C, s32, (u32))          /* export 13 */
#define x002_flag_clear     CALLF(0x0602A0A8, s32, (u32))          /* export 14 */

/* X031 (level-ups, loaded at 0x0604C800 for the scene's end: X033's code linked again) */
#define x031_level_up       CALLF(0x0604C800, s16 *, (s32))        /* a unit's level-up: its gains, 0 none */
#define x031_skill          CALLF(0x0604C80C, u8 *, (s32))         /* the weapon skill check: +4 a special learnt */

/* X003 (text and windows, 0x06036800) */
#define x003_export0        CALLF(0x06036800, s32, (s32))          /* the text system reset */
#define x003_export3        CALLF(0x06036824, u32, (s32, s32, s32, s32, s32))   /* opens a window (x, y, w, h, kind):
                                                                      its handle */
#define x003_export8        CALLF(0x06036860, s32, (u32, s32, s32, s32, s32))   /* a window's area cleared (window, x,
                                                                      y, w, h) */
#define x003_export9        CALLF(0x0603686C, s32, (u32, s32, s32, s32, s32, s32, s32))   /* an area scrolled */
#define x003_msg_arg_set    CALLF(0x06036914, s32, (s32, s32))     /* export 23: a message argument (value, kind) */
#define x003_style_reset    CALLF(0x06036920, void, (void))        /* export 24: the text style back to the default */
#define x003_export5        CALLF(0x0603683C, void, (u32))         /* a window closed */
#define x003_text_at        CALLF(0x060368D8, s32, (s32, u32, s32, s32))   /* export 18: a message at (x, y) */
#define x003_export30       CALLF(0x06036968, void, (s32, s32 *, s32 *))   /* a message's size */
#define x003_export22       CALLF(0x06036908, void, (void))
#define x003_export37       CALLF(0x060369BC, void, (void))

/* X015 (0x0609D800, the scene's HUD: the units' HP and MP bars) */
#define x015_export0        CALLF(0x0609D800, void, (s32, s32))    /* the bars' units (left, right; -1 none) */
#define x015_export1        CALLF(0x0609D80C, void, (s32))         /* a bar shown (1 right, 0 left) */
#define x015_export3        CALLF(0x0609D824, void, (s32))         /* a bar hidden */
#define x015_export4        CALLF(0x0609D830, void, (void))
#define x015_export5        CALLF(0x0609D83C, s32, (void))         /* the bars' change done */
#define x015_export10       CALLF(0x0609D878, void, (void))
#define x015_export6        CALLF(0x0609D848, void, (void))

/* the voice module (file 0x1E3 at 0x060A0000, loaded with Voice on) */
#define voice_action        CALLF(0x060A0000, void, (s32, s32, s32, s32 *, s32 *))   /* (unit, action, animation, out,
                                                                      out) */
#define voice_special       CALLF(0x060A000C, void, (s32, s32, s32, s32 *, s32 *))
#define snd_C0100           CALLF(0x060C0100, void, (s32, s32))    /* a voice clip started (0x1BF, id) */
#define snd_C0124           CALLF(0x060C0124, s32, (void))         /* its state: 4 playing */
#define x014_C0118          CALLF(0x060C0118, void, (void))        /* at 0x060C0000: loaded by the scene */

#if OPT_FX_SHARED_HOOK && !defined(PLATFORM_PC)
/* the shared colour hook's state (effect/fx_hook.h): the running effect's block and look, in the cartridge code block's header */
#include "cart_map.h"
#define FXH_SET(code)   do { if (CART_CODE_READY()) { u32 c_ = (u32)(code) & 0xFFFF; \
                             CART_LOG(11) = ((c_ & 0x8000) || !((c_ >> 12) & 7)) ? 0 : 0x80000000u | (u32)x014_effect_slot(c_) << 8 | ((c_ >> 12) & 7); } } while (0)
#define FXH_CLEAR()     do { if (CART_CODE_READY()) CART_LOG(11) = 0; } while (0)
#else
#define FXH_SET(code)   ((void)0)
#define FXH_CLEAR()     ((void)0)
#endif

/* the effect section loaded at 0x06048D00 (x014_effect_load) */
#define effect_entry        CALLF(0x06048D00, s32, (void))
#define effect_cleanup      CALLF(0x06048D18, void, (void))

/* the debug module at 0x06040000 (not on the retail disc's paths) */
#define dbg_0C              CALLF(0x0604000C, void, (void))
#define dbg_18              CALLF(0x06040018, void, (void))
#define dbg_24              CALLF(0x06040024, void, (void))
#define dbg_30              CALLF(0x06040030, void, (void))
#define dbg_3C              CALLF(0x0604003C, void, (void))
#define dbg_48              CALLF(0x06040048, void, (void))

/* pads */
#define PAD_HELD            MEM16(0x060214AC)
#define PAD_EDGE            MEM16(0x060214B0)
#define PAD2_HELD           MEM16(0x060214BA)
#define PAD2_EDGE           MEM16(0x060214BE)

/* the two sides' model structs: side 0 the acting unit (left), side 1 the target (right) */
#define SIDE0               ((u8 *)MEM32(0x06099E3C))
#define SIDE1               ((u8 *)MEM32(0x06099E40))
#define DEBUG_ON            MEM8(0x0609D134)           /* the debug display */
#define CAM_TARGET          0x06023AD0                 /* the camera's target (16.16 x, y, z) */
#define CAM_POS             0x06023AE0                 /* the camera (16.16 x, y, z) */

/* X014 functions still original */

ORIG(0x06088648) void x014_disp_mode(u32 v);
ORIG(0x0608865A) void x014_disp_mode_hi(u32 v);
ORIG(0x060886AC) void x014_debug_load(s32 k, s32 v);
ORIG(0x0608873C) void x014_debug_values(void);
ORIG(0x060887C8) void x014_debug_flags(u8 *m);
ORIG(0x06088D70) void x014_debug_task(void);
ORIG(0x06089250) void x014_anim_ends(u8 *m, s32 anim, s32 *start, s32 *end);
ORIG(0x060892C8) void x014_place(s32 a, s32 b);
ORIG(0x06089624) void x014_face(void);
ORIG(0x06089908) s32 x014_anim_pick(u8 *m, s32 anim, s32 arg);
ORIG(0x0608A8D4) void x014_zoom_to(s32 to, s32 rate);
ORIG(0x0608B128) void x014_effect_end(void);
ORIG(0x0608B984) void x014_cast(void);
ORIG(0x0608BCA0) void x014_hit(s32 dmg);
ORIG(0x0608BFB4) void x014_wait_skip(s32 n);
ORIG(0x0608BFF4) void x014_message(s32 msg, s32 routine);
ORIG(0x0608C2F0) void x014_hud_show(s32 side);
ORIG(0x0608C394) void x014_hud_hide(s32 side);
ORIG(0x0608C444) void x014_hud_up(void);
ORIG(0x0608C4F4) void x014_hp_show(u8 *m);
ORIG(0x0608CDCC) void x014_fx_9E(u8 *m, s32 on);
ORIG(0x0608CEC4) void x014_fx_A4(u8 *m, s32 on);
ORIG(0x0608CF84) void x014_fx_9F(u8 *m, s32 on);
ORIG(0x0608CFB4) void x014_fx_none9B(u8 *m, s32 on);
ORIG(0x0608CFB8) void x014_fx_none9C(u8 *m, s32 on);
ORIG(0x0608CFBC) void x014_fx_speed(u8 *m, s32 v);
ORIG(0x0608CFF4) void x014_fx_noneA0(u8 *m, s32 on);
ORIG(0x0608CFF8) void x014_fx_noneA1(u8 *m, s32 on);
ORIG(0x0608D034) void x014_fx_A2(u8 *m, s32 on);
ORIG(0x0608D064) void x014_fx_A3(u8 *m, s32 on);
ORIG(0x0608D090) void x014_fx_A8(u8 *m, s32 on);
ORIG(0x0608D0E4) void x014_fx_start(u8 *m);
ORIG(0x0608D4F4) s32 x014_levelup(s32 unit);
ORIG(0x0608D8F0) void x014_msg_wait(void);
ORIG(0x0608D940) s32 x014_pitch(s32 *a, s32 *b);
ORIG(0x0608DA0C) s32 x014_heading(s32 *a, s32 *b);
ORIG(0x0608DB30) s32 x014_cam_point(u8 *m, s32 *out, s32 mode);
ORIG(0x0608DC18) s32 x014_zoom_for_view(void);
ORIG(0x0608DC84) s32 x014_close_view(void);
ORIG(0x0608DD08) void x014_cam_choose(s32 mode);
ORIG(0x0608DEFC) void x014_cam_path(u32 c, u32 fn);
ORIG(0x0608E280) void x014_cam_update(void);
ORIG(0x0608E690) void x014_cam_state_reset(void);
ORIG(0x0608E6B8) void x014_cam_init(void);
ORIG(0x0608F4C0) void x014_stages_load(s32 a, s32 b);
ORIG(0x0608F560) void x014_stages_step(void);
ORIG(0x0608F6AC) void x014_stage_load(u8 *st, s32 side, s32 file, u32 vdp1, s32 backdrop);
ORIG(0x0608F754) void x014_stage_step(void);
ORIG(0x0608F8F4) void x014_ground_plane(void);
ORIG(0x0608FBE4) void x014_stages_draw(void);
ORIG(0x0608FE10) void x014_vdp2_init(void);
ORIG(0x0608FFD4) void x014_particles_draw(void);
ORIG(0x060900D8) u8 x014_stage_kind(s32 file);
ORIG(0x060901BC) void x014_scenery_init(s32 map);
ORIG(0x06090468) u8 *x014_stage_of(s32 map);
void x014_weather(s32 mode);               /* a helper under OPT_CHANGING_WEATHER (below); a call with the option off is never compiled */
ORIG(0x06090630) void x014_horizon(void);
ORIG(0x06090824) s32 x014_range_class(u8 *m);
ORIG(0x06090990) void x014_hit_sparks(u8 *m);
ORIG(0x06090F5C) s32 x014_hit_step(void);
ORIG(0x0609142C) void x014_runner(void);
ORIG(0x060914A8) s32 x014_z_bias(void);
ORIG(0x06091704) void x014_spreff_delay(u8 *r, s32 n);
ORIG(0x06091714) s32 x014_spreff_count(void);
ORIG(0x060917F8) void x014_spreff_step(void);
ORIG(0x06091870) void x014_spreff_clear(void);
ORIG(0x06091890) void x014_spreff_init(void);
ORIG(0x06091C90) u8 *x014_burst_new(s32 *pos, s32 speed, s32 heading);
ORIG(0x06091E64) u8 *x014_spark_new(s32 *pos);
ORIG(0x06091FAC) u8 *x014_ember_new(s32 *pos);
ORIG(0x06092164) u8 *x014_rise_new(s32 *pos);
ORIG(0x060921F8) u8 *x014_dot_new(s32 *pos);
ORIG(0x060922E8) u8 *x014_drop_new(s32 *pos);
ORIG(0x06092854) u8 *x014_ribbon_new(s32 *pos, s32 a0, s32 a1, s32 n1, s32 s1, s32 b0, s32 b1, s32 n2, s32 s2, s32 k);
ORIG(0x060928F4) void x014_ribbon_turn(u8 *r, s32 ax, s32 ay, s32 az, s32 ay2);
ORIG(0x06092A44) u8 *x014_streak_new(s32 *a, s32 *b, s32 c, s32 delay);
ORIG(0x06092BF4) u8 *x014_shard_new(s32 *pos, s32 k, s32 kind);
ORIG(0x06092E44) void x014_pulse_set(s32 k, u32 from, u32 to, s32 n, s32 once);
ORIG(0x06092EC4) u32 x014_pulse_colour(s32 k);
ORIG(0x06092FF8) void x014_pulse_init(void);
ORIG(0x060932F0) void x014_floor_init(void);
ORIG(0x060936A8) void x014_floor_draw(void);
ORIG(0x060938AC) void x014_floor_reset(void);
ORIG(0x060938B8) void x014_floor_free(void);
ORIG(0x060938F0) void x014_model_matrix(u8 *m);
ORIG(0x06093A60) void x014_model_pt(u8 *m, s32 k, u8 *outp);
ORIG(0x06093BB4) void x014_model_mid(u8 *m, u8 *out);
ORIG(0x06093C88) s32 x014_bound_sphere(s32 *list, u32 out);
ORIG(0x06093FB8) void x014_model_bounds(u8 *m, s32 *lo, s32 *hi, s32 *p9);
ORIG(0x060940C8) void x014_model_pos(u8 *m, s32 x, s32 y, s32 z);
ORIG(0x060940D8) void x014_model_scale(u8 *m, s32 x, s32 y, s32 z);
ORIG(0x060940E8) void x014_model_turn(u8 *m, s32 x, s32 y, s32 z);
ORIG(0x0609412C) s32 x014_part_count(u8 *m, s32 k);
/* SGL's 16.16 product written in line (dmuls.l, xtrct), as the original's matrix code has it */
static inline __attribute__((always_inline)) s32 fxm(s32 a, s32 b)
{
    return (s32)(((long long)a * b) >> 16);
}

ORIG(0x06094854) s32 x014_preload(s32 id);
ORIG(0x06094A10) void x014_model_step(void);
ORIG(0x06095950) void x014_part_draw(u8 *node);
ORIG(0x06099628) void x014_aura_init(u8 *m);
ORIG(0x06099698) void x014_aura_step(u8 *m);
ORIG(0x06099708) s32 x014_quat_len2(s32 *q, s32 *mtx);
ORIG(0x06099734) void x014_fit_clear(void);
ORIG(0x06099740) void x014_fit_add(s32 *v, s32 r);
ORIG(0x06099784) void x014_fit_angles(s32 x, s32 y);
ORIG(0x0609979C) void x014_cam_fit(s32 back);
ORIG(0x06099D24) void x014_anim_unpack(u32 src, u32 dst);
ORIG(0x06099DE0) s32 x014_monster_model(s32 kind);
ORIG(0x06099E04) u8 *x014_strcpy(u8 *dst, const u8 *src);
ORIG(0x06098AC8) s32 x014_model_of_unit(s32 unit);
ORIG(0x06098BB4) s32 x014_weapon_pose(s32 id, s32 k);
ORIG(0x06098C24) u32 *x014_pack(s32 n);
ORIG(0x06098C58) s32 x014_pack_entry(s32 id);
ORIG(0x06098CC4) s32 x014_model_file(s32 id);
ORIG(0x06098D50) s32 x014_attack_anim(u8 *m, s32 k);
ORIG(0x06098DBC) s32 x014_model_param(u8 *m, s32 a, s32 b);
ORIG(0x06098E3C) s32 x014_miss_kind(s32 unit);
ORIG(0x06098EE0) s32 x014_model_scale_of(u8 *m);
ORIG(0x06098F28) s32 x014_effect_slot(s32 k);
ORIG(0x06098D3C) s32 x014_monster_models(void);
ORIG(0x06098A58) void x014_items_free(u8 *p);
ORIG(0x06098AA8) u16 *x014_ramp_of(s32 k);
ORIG(0x06098768) void x014_parts_init(void);
ORIG(0x06098A88) void x014_items_init(void);
ORIG(0x0609870C) u8 *x014_part_child(u8 *p);
ORIG(0x0609872C) u8 *x014_part_sibling(u8 *p);
ORIG(0x06098A24) u8 *x014_item_add(u8 *p, u32 list, u32 k);
ORIG(0x060986B0) void x014_part_init(u8 *p);
ORIG(0x060987E4) void x014_hand_near(u8 *it, s32 on, s32 n);
ORIG(0x06098890) void x014_hand_far(u8 *it, s32 on, s32 n);
ORIG(0x0609874C) void x014_part_free(u8 *p);
ORIG(0x0609893C) s32 x014_items_used(void);
ORIG(0x06098288) void x014_model_free(u8 *m);
ORIG(0x0609860C) void x014_fx_clear(void);
ORIG(0x06098060) u32 x014_orbit_start(u8 *m, s32 which);
ORIG(0x06098088) void x014_orbit_end(u32 fx);
ORIG(0x060981B4) u32 x014_streaks_start(u8 *m, s32 k, u32 colour, s32 light);
ORIG(0x0609855C) void x014_fx_end(u32 r);
ORIG(0x060985A0) void x014_fx_step(void);
ORIG(0x06098218) void x014_model_reset(u8 *m);
ORIG(0x0609851C) u8 *x014_fx_attach(u8 *m, u32 fn);
ORIG(0x060982E8) void x014_model_parts(u8 *m, u32 fn);
ORIG(0x06098568) void x014_fx_end_all(u8 *m, u32 fn);
ORIG(0x0609834C) void x014_model_items(u8 *m, u32 fn);
ORIG(0x06098410) void x014_model_items_placed(u8 *m, u32 fn);
ORIG(0x06098448) void x014_model_items_local(u8 *m, u32 fn);
ORIG(0x0609862C) s32 x014_parts_used(void);
ORIG(0x06097DBC) u8 *x014_fall_start(u8 *m);
ORIG(0x06097E6C) u8 *x014_flash_light(u8 *m);
ORIG(0x06097F34) u8 *x014_knockback(u8 *m, s32 d);
ORIG(0x060977FC) void x014_events_clear(u8 *m);
ORIG(0x060978A8) void x014_anim_events(u8 *m);
ORIG(0x06097490) void x014_anim_seek(u8 *m, s32 id, s32 frame);
ORIG(0x06097758) s32 x014_event_first(u8 *m, s32 id, s32 kind);
ORIG(0x060975C8) void x014_anim_speed(u8 *m, s32 v);
ORIG(0x0609776C) s32 x014_event_count(u8 *m, s32 id, s32 kind);
ORIG(0x060977E8) s32 x014_hit_count(u8 *m, s32 id);
ORIG(0x060975DC) void x014_anim_dir(u8 *m, s32 d);
ORIG(0x06096BF4) s32 x014_anim_busy(u8 *m);
ORIG(0x06096C3C) void x014_anim_wait(u8 *m);
ORIG(0x06096E6C) void x014_anim_start(u8 *m, s32 id);
ORIG(0x06096FB8) void x014_anim_play(u8 *m, s32 id);
ORIG(0x060968EC) void x014_model_anim(u8 *m);
ORIG(0x06096134) void x014_model_light(u8 *m, s32 k);
ORIG(0x060962B8) void x014_model_gouraud(u8 *m);
ORIG(0x06096310) void x014_model_textures(u8 *m);
ORIG(0x060963A0) s32 x014_anim_first(s32 p);
ORIG(0x060963B8) u8 *x014_anim_find(u8 *m, s32 id);
ORIG(0x06095C40) void x014_model_render(u8 *m, s32 *light);
ORIG(0x060953AC) void x014_anim_preload(u8 *m, s32 id);
ORIG(0x06095424) void x014_anim_load(u8 *m, s32 id);
ORIG(0x06095528) void x014_anim_step(void);
ORIG(0x06095760) void x014_quat_matrix(u8 *qp, s32 *mtx);
ORIG(0x06094184) void x014_models_init(void);
ORIG(0x06094660) s32 x014_file_size(s32 file);
ORIG(0x060948CC) s32 x014_model_load(u8 *m, s32 side, s32 a, s32 b, s32 c, s32 d, s32 e);

/* ---- SGL-style register helpers on the system area (GBR 0x060FFC00) -------------------------------------------- */
/* 0x0608864C, 0x06088650 and 0x06088662 are more entries into these (bits 2-3, 6-7, 4-5) that nothing calls. */

ORIG(0x06088648) void x014_disp_mode(u32 v)
{
    MEM16(0x060FFDAE) = (MEM16(0x060FFDAE) & 0xFFFC) | v;
}

ORIG(0x0608865A) void x014_disp_mode_hi(u32 v)
{
    MEM16(0x060FFDAE) = (MEM16(0x060FFDAE) & 0xFF) | (v << 8);
}

ORIG(0x06088674) void x014_88674(u32 v)
{
    MEM8(0x060FFDAC) = (MEM8(0x060FFDAC) & 0xF0) | (u8)(v >> 8);
}

ORIG(0x06088688) void x014_88688(u32 v)
{
    MEM16(0x060FFDA8) = v | ((v & 0x40) >> 1);
}

ORIG(0x06088694) void x014_88694(u32 v)
{
    MEM32(0x060FFD68) = (v >> 1) | 0x80000000;
}

/* ---- the debug display (1ST's text cells; only with *0x06023A1E and DEBUG_ON) ---------------------------------- */

/* a load's start, expected and end value at rows 10-12 */
ORIG(0x060886AC) void x014_debug_load(s32 k, s32 v)
{
    u32 label;
    s32 y;
    if (k == 0) { y = 10; label = 0x060886A0; }        /* "sta" */
    else if (k == 1) { y = 11; label = 0x060886A4; }   /* "exp" */
    else { y = 12; label = 0x060886A8; }               /* "end" */
    {
        u16 *cell = s1st_text_cell(-2, y);
        s1st_print_hex(s1st_to_bcd(v), cell);
    }
    s1st_print_str(label, s1st_text_cell(1, y));
}

ORIG(0x0608873C) void x014_debug_values(void)
{
    s1st_print_hex(MEMS16(0x0609A524), s1st_text_cell(31, 6));
    s1st_print_hex(MEMS16(0x0609D4C0), s1st_text_cell(31, 7));
    s1st_print_hex(MEMS16(0x0609D262), s1st_text_cell(31, 8));
    s1st_print_str(0x06088724, s1st_text_cell(30, 6));     /* "Poly" */
    s1st_print_str(0x0608872C, s1st_text_cell(30, 7));     /* "Anim" */
    s1st_print_str(0x06088734, s1st_text_cell(30, 8));     /* "Stag" */
}

/* a model's flags as letters (+0xE8.. L l E e K k H S D); shows last frame's string, keeps this one */
ORIG(0x060887C8) void x014_debug_flags(u8 *m)
{
    u8 buf[16];
    u8 *s;
    s32 i;
    buf[0] = MEM8(0x060887C4);
    buf[1] = MEM8(0x060887C5);
    s1st_memset(buf + 2, 0, 14);
    if (m == 0)
        return;
    x014_strcpy(buf, (u8 *)0x06099E28);
    s = (u8 *)0x06099E18;
    x014_strcpy((u8 *)0x06099E28, s);
    for (i = 0; i < 15; i++)
        s[i] = ' ';
    s[i] = 0;
    if (m[0xE8]) s[0] = 'L';
    if (m[0xE9]) s[1] = 'l';
    if (m[0xEA]) s[3] = 'E';
    if (m[0xEB]) s[4] = 'e';
    if (m[0xEC]) s[6] = 'K';
    if (m[0xED]) s[7] = 'k';
    if (m[0xEE]) s[8] = 'H';
    if (m[0xEF]) s[9] = 'S';
    if (m[0xF7]) s[11] = 'D';
    s1st_print_str((u32)buf, s1st_text_cell(10, 1));
}

static inline __attribute__((always_inline)) void debug_history(u8 *m, u32 h, s32 y, u32 label)
{
    s32 v = x014_anim_first((s32)x014_anim_find(m, MEMS16(m + 0x66)));
    MEM32(h + 8) = MEM32(h + 4);
    MEM32(h + 4) = MEM32(h);
    MEM32(h) = (v << 16) + MEM32(m + 0x5C);
    s1st_print_number(MEM32(h + 8), s1st_text_cell(31, y));
    s1st_print_str(label, s1st_text_cell(30, y));
}

ORIG(0x0608895C) void x014_debug_display(void)
{
    u8 *m;
    if (!DEBUG_ONLY(MEM8(0x06023A1E)) || !DEBUG_ON)
        return;
    x014_debug_flags(SIDE0);
    x014_debug_values();
    {
        u16 *cell = s1st_text_cell(31, 10);
        s1st_print_hex(0x25C7D000 - s1st_vram_used(), cell);
    }
    s1st_print_str(0x060888F4, s1st_text_cell(30, 10));    /* "Text" */
    {
        u16 *cell = s1st_text_cell(31, 11);
        s1st_print_hex(s1st_to_bcd(MEMS16(0x060243E0)), cell);
    }
    {
        u16 *cell = s1st_text_cell(31, 12);
        s1st_print_hex(s1st_to_bcd(MEMS16(0x060243E4)), cell);
    }
    {
        u16 *cell = s1st_text_cell(31, 13);
        s1st_print_hex(s1st_to_bcd(MEMS16(0x060243E2)), cell);
    }
    s1st_print_str(0x060888FC, s1st_text_cell(30, 11));    /* "TVer" */
    s1st_print_str(0x06088904, s1st_text_cell(30, 12));    /* "TPol" */
    s1st_print_str(0x0608890C, s1st_text_cell(30, 13));    /* "DPol" */
    {
        u16 *cell = s1st_text_cell(31, 15);
        s1st_print_hex(s1st_to_bcd(x014_parts_used()), cell);
    }
    {
        u16 *cell = s1st_text_cell(31, 16);
        s1st_print_hex(s1st_to_bcd(x014_items_used()), cell);
    }
    {
        u16 *cell = s1st_text_cell(31, 17);
        s1st_print_hex(s1st_to_bcd(x014_spreff_count()), cell);
    }
    s1st_print_str(0x06088914, s1st_text_cell(30, 15));    /* "OBJ " */
    s1st_print_str(0x0608891C, s1st_text_cell(30, 16));    /* "PART" */
    s1st_print_str(0x06088924, s1st_text_cell(30, 17));    /* "SEFF" */
    {
        u16 *cell = s1st_text_cell(31, 19);
        s1st_print_hex(s1st_to_bcd(SIDE0 ? MEMS16(SIDE0 + 0x70) : 0), cell);
    }
    {
        u16 *cell = s1st_text_cell(31, 20);
        s1st_print_hex(s1st_to_bcd(SIDE1 ? MEMS16(SIDE1 + 0x70) : 0), cell);
    }
    {
        u16 *cell = s1st_text_cell(31, 21);
        s1st_print_hex(s1st_to_bcd(MEMS16(0x0609D27C)), cell);
    }
    {
        u16 *cell = s1st_text_cell(31, 22);
        s1st_print_hex(s1st_to_bcd(MEMS16(0x0609D2BC)), cell);
    }
    s1st_print_str(0x0608892C, s1st_text_cell(30, 19));    /* "ChrA" */
    s1st_print_str(0x06088934, s1st_text_cell(30, 20));    /* "ChrB" */
    s1st_print_str(0x0608893C, s1st_text_cell(30, 21));    /* "StgA" */
    s1st_print_str(0x06088944, s1st_text_cell(30, 22));    /* "StgB" */
    if ((m = SIDE0) != 0)
        debug_history(m, 0x0609CEF0, 24, 0x0608894C);       /* "frmA" */
    if ((m = SIDE1) != 0)
        debug_history(m, 0x0609CEFC, 25, 0x06088954);       /* "frmB" */
}

/* the debug level: 0 all off ... 5 everything on */
ORIG(0x06088C88) void x014_debug_level(s32 n)
{
    s1st_DEC0(0x110000);
    x002_flag_set(0x10A);
    s1st_9D0C(3, 0);
    DEBUG_ON = 0;
    if (SIDE0) SIDE0[0x104] = 0;
    if (SIDE1) SIDE1[0x104] = 0;
    if (n > 0) s1st_DEC0(17);
    if (n > 1) x002_flag_clear(0x10A);
    if (n > 2) s1st_9D0C(3, 5);
    if (n > 3) DEBUG_ON = 1;
    if (n > 4) {
        if (SIDE0) SIDE0[0x104] = 1;
        if (SIDE1) SIDE1[0x104] = 1;
    }
    if (n <= 3)
        s1st_debug_mark();
}

static inline __attribute__((always_inline)) void debug_cam(void)
{
    u8 *c = (u8 *)MEM32(0x0609D250);
    MEM16(c + 12) = 0;
    MEM16(c + 14) = 0x4000;
    MEM32(c + 20) = 0x800000;
}

/* the debug viewer's task: the camera on pad 2 */
ORIG(0x06088D70) void x014_debug_task(void)
{
    if (DEBUG_ON)
        dbg_48();
    if (MEM16(0x0609D15E) == 0 || (PAD2_HELD & 0x800))
        return;
    if (MEM8(0x06099E38)) {
        dbg_3C();
        x014_cam_update();
    } else
        dbg_30();
    if (PAD2_HELD == 0x210) {
        x014_cam_point(SIDE0, (s32 *)CAM_TARGET, 0);
        debug_cam();
    }
    if (PAD2_HELD == 0x120) {
        MEM32(CAM_TARGET) = 0;
        MEM32(CAM_TARGET + 4) = 0xFFF80000;
        MEM32(CAM_TARGET + 8) = 0;
        debug_cam();
    }
    if (PAD2_HELD == 0x440) {
        x014_cam_point(SIDE1, (s32 *)CAM_TARGET, 0);
        debug_cam();
    }
}

/* the debug viewer: plays the scene's parts on pad commands, until A+B+C... (0x808) */
ORIG(0x06088E88) void x014_debug_viewer(void)
{
    u8 fx[12];
    s32 i;
    DEBUG_ON = 1;
    s1st_task_add(0x06088D70, 0x100);
    for (;;) {
        s1st_11560();
        if (PAD_HELD == 0x808) {
            s1st_1514C();
            return;
        }
        if (PAD_HELD == 0x400) {
            dbg_24();
            if (x002_flag(0x123))
                x014_runner();
            else
                x014_zoom_to(x014_zoom_for_view(), 0x2666);
        }
        if (PAD_HELD == 0x100) {
            x014_hud_hide(0);
            x014_hud_hide(1);
            dbg_0C();
            x014_hud_show(0);
            x014_hud_show(1);
        }
        if (PAD_HELD == 0x200) {
            s16 v;
            x014_hud_hide(0);
            x014_hud_hide(1);
            dbg_18();
            x014_hud_show(0);
            x014_hud_show(1);
            v = x014_anim_pick(SIDE0, MEMS16(0x0609D148), MEMS16(0x0609D142));
            MEM16(0x0609D148) = v;
            x014_anim_load(SIDE0, v);
            while (MEM16(0x0609D4C0))
                s1st_frame_wait(1);
            v = x014_anim_pick(SIDE1, MEMS16(0x0609D0B8), MEMS16(0x0609D0BA));
            MEM16(0x0609D0B8) = v;
            x014_anim_load(SIDE1, v);
            while (MEM16(0x0609D4C0))
                s1st_frame_wait(1);
            x014_place(1, 1);
            if (MEMS16(0x0609D148) == 0x60 && MEM8(0x0609D0DC))
                x014_face();
            s1st_CC7C(x014_zoom_for_view());
            s1st_frame_wait(1);
            x014_runner();
        }
        if (PAD_HELD & 0x80) {
            x014_cam_choose(0);
            MEM16(0x0609D15E) = 0;
        }
        if (PAD_EDGE & 8) {
            x014_cam_choose(0);
            MEM16(0x0609D15E) = 0;
        }
        if (!(PAD2_HELD & 0x800) && PAD2_HELD)
            MEM16(0x0609D15E) = 1;
        if (PAD2_HELD & 0x800) {
            if (PAD2_EDGE & 0x10) {
                x014_model_mid(SIDE0, fx);
                x014_dot_new((s32 *)fx);
                x014_drop_new((s32 *)fx);
                x014_model_pt(SIDE0, 17, fx);
                x014_ember_new((s32 *)fx);
                x014_model_mid(SIDE1, fx);
                x014_burst_new((s32 *)fx, 0xA0000, (s16)s1st_rand16());
                x014_spark_new((s32 *)fx);
                x014_rise_new((s32 *)fx);
                for (i = 0; i < 64; i++)
                    x014_shard_new((s32 *)fx, 1, 0);
            }
            if (PAD2_HELD & 0x20) {
                u8 *m = SIDE0;
                x014_model_pt(SIDE1, 17, fx);
                x014_model_mid(m, fx);
                x014_shard_new((s32 *)fx, s1st_rand_below(6) + 1, 0);
                MEM32(fx + 4) = 0;
                MEM16(0x06099E3A) = MEM16(0x06099E3A) + 1;
            }
            if (PAD2_EDGE & 0x400) {
                if (x002_flag(0x10A))
                    x002_flag_clear(0x10A);
                else
                    x002_flag_set(0x10A);
            }
            if (PAD2_EDGE & 0x100)
                MEM8(0x06099E38) ^= 1;
        }
        s1st_frame_wait(1);
    }
}

ORIG(0x06089210) void x014_debug_frame(void)
{
    s32 n = MEMS32(0x0609D0C4);
    MEM32(0x0609D0C4) = n + 1;
    s1st_debug_number(n, 21, 26);
    s1st_debug_print(0x06089208, 20, 26);                  /* "Time" */
    x014_debug_values();
}

/* ---- the two models' places ---------------------------------------------------------------------------------- */

/* an animation's first and last frame's depth (posed at each, then back to the current frame) */
ORIG(0x06089250) void x014_anim_ends(u8 *m, s32 anim, s32 *start, s32 *end)
{
    s32 v[9];
    s32 cur = MEMS16(m + 0x66), frame = MEMS16(m + 0x5C);
    x014_anim_seek(m, anim, x014_event_first(m, anim, 6));
    x014_model_bounds(m, v, v + 3, v + 6);
    *start = v[2];
    *end = v[8];
    x014_anim_seek(m, cur, frame);
}

/* the two sides' distance from the middle for the scene's animation (*0x0609D148); placed when a / b */
ORIG(0x060892C8) void x014_place(s32 a, s32 b)
{
    s32 A, B, C = 0, l0, l1;
    s32 k = MEMS16(0x0609D148);
    u8 *m, *p;
    s32 f;
    if (k == 0)
        A = B = 0x300000;
    else if (k == 0x40) {
        s32 d = MEMS16(0x0609D160);
        A = B = (d == 40 || d == 55) ? 0x600000 : 0x300000;
        if (SIDE0 && SIDE0[0x1A7]) { A = 0x800000; B = 0x400000; }
        if (SIDE1 && SIDE1[0x1A7]) { A = 0x800000; B = 0x400000; }
        if (SIDE0[0x10B]) { A = 0x1300000; B = 0x300000; }
    } else if (k == 0x50)
        A = B = 0x300000;
    else if (k == 0x60) {
        A = 0x800000;
        B = 0x400000;
        if ((m = SIDE0) && m[0x10D]) {
            x014_anim_ends(m, 16, &l0, &l1);
            MEM32(SIDE0 + 0xE4) = l0 + l1;
        }
        if ((m = SIDE1) && m[0x10D]) {
            x014_anim_ends(m, 16, &l0, &l1);
            MEM32(SIDE1 + 0xE4) = l0 + l1;
        }
    } else {
        A = B = 0x300000;
        if ((m = SIDE0) != 0) {
            if (MEMS16(0x0609D0BA) == 0) {
                p = x014_anim_find(m, k);
                if (p && (f = MEMS16(p + 6)) != 0)
                    A = (f << 16) + (MEMS32(SIDE0 + 0x88) >> 3);
                else {
                    x014_anim_ends(SIDE0, MEMS16(0x0609D148), &l0, &l1);
                    A = -l0;
                }
            } else {
                x014_anim_ends(m, k, &l0, &l1);
                A = -l1;
                x014_anim_ends(SIDE0, 16, &l0, &l1);
                A -= l1;
                if (SIDE0[0x10D]) {
                    A = -l0;
                    MEM32(SIDE0 + 0xE4) = l0 + l1;
                }
            }
        }
        if ((m = SIDE1) != 0) {
            if (MEMS16(0x0609D0BA) == 0) {
                x014_anim_ends(m, 16, &l0, &l1);
                B = -l1;
                C = -l0;
                if (SIDE1[0x10D]) {
                    B = C;
                    MEM32(SIDE1 + 0xE4) = l0 + l1;
                }
            } else {
                p = x014_anim_find(m, MEMS16(0x0609D0B8));
                if (p && (f = MEMS16(p + 6)) != 0)
                    B = (f << 16) + (MEMS32(SIDE1 + 0x88) >> 3);
                else {
                    x014_anim_ends(SIDE1, MEMS16(0x0609D0B8), &l0, &l1);
                    B = -l0;
                }
            }
        }
        if (A > 0x5FFFFF) {
            s32 t = A + B;
            A = s1st_mulfx(t, 0xC000);
            if (A > 0x7FFFFF)
                A = 0x800000;
            B = t - A;
        }
        if (SIDE1 && SIDE1[0x1A7]) {
            C = 0;
            A = A + (B - 0x800000);
            B = 0x800000;
        }
    }
    if (a) {
        x014_model_pos(SIDE0, 0, 0, C - A);
        x014_model_turn(SIDE0, 0, -0x8000, 0);
        x014_model_scale(SIDE0, 0x10000, 0xE666, 0x10000);
    }
    if (b) {
        x014_model_pos(SIDE1, 0, 0, B + C);
        x014_model_turn(SIDE1, 0, 0, 0);
        x014_model_scale(SIDE1, 0x10000, 0xE666, 0x10000);
    }
    if ((m = SIDE0) != 0 && m[0x10B])
        x014_model_turn(m, 0, -0x7000, 0);
}

/* side 0 raised 10 and turned to face side 1 */
ORIG(0x06089624) void x014_face(void)
{
    s32 p0[3], p1[3];
    s32 d = 0xA0000;
    u8 *m = SIDE0;
    x014_model_pos(m, MEMS32(m + 0x20), MEMS32(m + 0x24), MEMS32(m + 0x28) + 0xA0000);
    x014_cam_point(SIDE0, p0, 0);
    x014_cam_point(SIDE1, p1, 0);
    if ((m = SIDE1) != 0)
        d = MEM8(0x0609D13C) ? MEMS32(m + 0x80) : -MEMS32(m + 0x80);
    x014_model_turn(SIDE0, 0, (s16)s1st_atan(p0[2] - p1[2], d), 0);
}

/* a spell's effect section loaded (32 KB of file 0xBF to 0x06048D00); -1 stays -1 */
ORIG(0x060896BC) s32 x014_effect_load(s32 id)
{
    if (id == -1)
        return id;
    return s1st_load_part(0xBF, 0x06048D00, x014_effect_slot(id) * 0x8000, 0x8000);
}

/* a side's model set up (its struct at *0x0609A54C, side 1's 0x1C0 on); the side's pointer 0 when it fails */
ORIG(0x060896F4) void x014_side_new(s32 side, s32 a, s32 b, s32 c, s32 d)
{
    u32 var, slot;
    u8 *m;
    if (side == 0) {
        m = (u8 *)MEM32(0x0609A54C);
        var = 0x06099E3C;
        slot = 0x0609D130;
    } else {
        m = (u8 *)MEM32(0x0609A54C) + 0x1C0;
        var = 0x06099E40;
        slot = 0x0609D0B0;
    }
    MEM32(var) = (u32)m;
    if (x014_model_load(m, side, a, b, c, d, MEM32(slot)) == -1)
        MEM32(var) = 0;
}

ORIG(0x06089758) void x014_side_free(s32 side)
{
    u32 var = side == 0 ? 0x06099E3C : 0x06099E40;
    x014_model_free((u8 *)MEM32(var));
    MEM32(var) = 0;
}

static inline __attribute__((always_inline)) void tex_clear(s32 first, s32 n)
{
    s32 i;
    for (i = 0; i < n; i++) {
        s32 k = first + i;
        u16 *e = (u16 *)(MEM32(0x06021924) + k * 8);
        e[0] = 0;
        e[1] = 0;
        ((u16 *)MEM32(0x06021920))[k] = 0x1000;
    }
}

/* the scene's VDP1 texture slots cleared (50-99, 100-299, 300-499, 500-549, 550-599) and four areas laid out */
ORIG(0x06089784) void x014_tex_init(void)
{
    tex_clear(50, 50);
    tex_clear(100, 200);
    tex_clear(300, 200);
    tex_clear(500, 50);
    tex_clear(550, 50);
    MEM32(0x0609D130) = s1st_handle_layout(100, 0xE00, 64, 3, 0, 32);
    MEM32(0x0609D0B0) = s1st_handle_layout(300, 0xE00, 64, 3, 0, 32);
    MEM32(0x0609D0C8) = s1st_handle_layout(500, 0x800, 64, 3, 0, 32);
    MEM32(0x0609D0C0) = s1st_handle_layout(550, 0x800, 64, 3, 0, 32);
}

/* the animation a model plays for the scene's kind, falling back to ones it has (0x40 attack, 0x50, 0x60, 0x80,
 * 0x90, 0xA0, 0xF0-0xF9; 0x30 last, else 0) */
ORIG(0x06089908) s32 x014_anim_pick(u8 *m, s32 anim, s32 arg)
{
    s32 k = anim;
    if (m == 0)
        return anim;
    if (anim == 0xF0 && arg != 0)
        k = x014_attack_anim(m, arg);
    if (anim == 0x40 && MEMS16(0x0609D160) != 0)
        k = x014_model_param(m, MEMS16(0x0609D160), MEMS16(0x0609D0B6));
    if (MEMS16(m + 0x46) == 0x2086 && arg == 0xDF)
        k = 0x40;
    if (k == -1 || x014_anim_find(m, k))
        return k;
    if (k == 0x40) k = 0x50;
    if (k == 0x90) k = 0x80;
    if (k == 0xA0) k = 0x90;
    if ((u32)(k - 0xF1) <= 8) k = 0xF0;
    if (x014_anim_find(m, k))
        return k;
    if (k == 0x90) k = 0x80;
    if (k == 0x50) k = 0x40;
    if (x014_anim_find(m, k))
        return k;
    if (k == 0x60) k = 0x30;
    if (k == 0x40) k = 0x30;
    if (k == 0x80) k = 0x30;
    if (k == 0xF0) k = 0x30;
    if (k == 0x70) k = 0x30;
    if (x014_anim_find(m, k))
        return k;
    if (k == 0x30) k = 0x60;
    if (!x014_anim_find(m, k))
        k = 0;
    return k;
}

#if X014_MAP_AHEAD
/* (COMBAT_FAST_LOAD, 3 Dec 2026, branch combat-exit-read-2; docs/ENGINE_NOTES.md "Combat exit: the map's read-ahead, from the message wait") the exit's
 * read-ahead (X002 export 4: the load queue flushed, the battle map and ITEM_CG read into the CD buffer) started where the combat's last read
 * is behind it, not after the script. cmd 9 (EXP, gold) queues X031 and then shows the gold and EXP messages; X031's read ends inside their
 * waits, and from there the drive is idle until the tail of x014_scene (measured: 44-61 frames before the window's start, the tail's request
 * 10-18 after it). x014_cmd_exp passes a pointer to its "started" word in the messages' routine argument (bit 0 stays the routine flag); the
 * message's wait (x014_wait_ahead) calls x014_map_try every frame until it fires. A level-up that will be shown reads its animation from the
 * disc (x014_anim_play), so then the hook runs inside x014_levelup instead, just before its last fade. x014_map_try runs only with nothing
 * loading (no record queued or reading, no model, stage or animation step under way: the things the tail waits for) and outside the debug
 * viewer (0x0609D164). The tail of x014_scene skips its flush and prefetch while the map's load slot still has sectors left (x014_map_held) */
static inline __attribute__((always_inline)) s32 x014_map_held(void)
{
    u32 f = *(s16 *)(*(u32 *)0x06030260 + MEMS16(GS + 16) * 16 + 10);      /* the scene row's map (X002's SCENE_ROW + 10) */
    u32 *s;
    for (s = (u32 *)0x060237E4; s < (u32 *)0x06023844; s += 3)               /* 1ST's eight load slots {file, sectors left, handle} */
        if (s[0] == f && s[1])
            return 1;
    return 0;
}

static inline __attribute__((always_inline)) s32 x014_map_try(void)
{
    if (MEM8(0x0609D164) || MEM16(0x0609A524) || MEM16(0x0609D264) || MEM16(0x0609D4C0) || s1st_121D8())
        return 0;
    s1st_load_flush();
    x002_prefetch_map();
    return 1;
}

/* n frames, cut short by a button (x014_wait_skip), the hook tried each frame until it has fired */
static inline __attribute__((always_inline)) void x014_wait_ahead(s32 n, s32 *ahead)
{
    s32 i;
    for (i = 0; i < n; ) {
        s1st_frame_wait(1);
        i++;
        if (ahead && !*ahead)
            *ahead = x014_map_try();            /* 0 waiting, 1 started (2: left to x014_levelup) */
        if (PAD_HELD & 0xF788)
            return;
    }
}
#endif

/* ---- export 33: the combat scene --------------------------------------------------------------------------- */

static inline __attribute__((always_inline)) void side_anim(u32 side, u32 anim, u32 arg)
{
    u8 *m = (u8 *)MEM32(side);
    if (m) {
        s32 v = x014_anim_pick(m, MEMS16(anim), MEMS16(arg));
        MEM16(anim) = v;
        x014_anim_preload((u8 *)MEM32(side), (s16)v);
        x014_anim_load((u8 *)MEM32(side), MEMS16(anim));
        while (MEM16(0x0609D4C0))
            x014_anim_step();
    }
}

/* X007's call (0x0605A9AC): the scene of unit0's action on unit1 (-1: none); a and b X013's two words */
ORIG(0x06089A4C) void x014_scene(s32 unit0, s32 unit1, s32 a, s32 b)
{
    s32 model0, model1, file0, file1, pose0 = 0, pose1, anim0, i;
    s32 out[2];
    u8 *m;
    s1st_callbacks_reset();
    MEM32(0x0609D0C4) = 0;
    s1st_task_add(0x06089210, 0);
    s1st_DEC0(0x110000);
    s1st_frame_wait(2);
    s1st_15018();
    s1st_13814(-1);
    x014_tex_init();
    DEBUG_ON = DEBUG_ONLY(MEM8(0x06023A1E));
    MEM8(0x0609D0B5) = 0;
    MEM8(0x0609D0B4) = 0;
    MEM8(0x0609D167) = 0;
    MEM8(0x0609D164) = x002_flag(0x120) != 0;              /* the debug viewer after the script */
    MEM8(0x0609D0BC) = 0;
    MEM8(0x0609D165) = 0;
    MEM8(0x0609D15C) = 0;
    MEM16(0x0609D15E) = 0;
    MEM16(0x0609D140) = 4;
    MEM32(0x0609D144) = (u32)x014_stage_of(MEMS16(GS + 0x1A));
    anim0 = MEMS16(0x0609D148);
    /* the window from the TV mode's size: (0, 44) to (W - 1, H - 45), the centre (W / 2, H / 2); the PC's widened by its pad
     * on both sides (widescreen.h WIDE_WIN_X0, WIDE_PAD) */
    s1st_E5EC(WIDE_WIN_X0, 44, (s16)(MEMS16(0x060FFC80) - 1 + WIDE_PAD), (s16)(MEMS16(0x060FFC82) - 45), 0x7FFF,
              MEM16(0x060FFC80) >> 1, MEM16(0x060FFC82) >> 1);
    s1st_CCD4(0, 44, (u16)(MEM16(0x060FFC80) - 1), (u16)(MEM16(0x060FFC82) - 45));
    s1st_CB28(1, 0x8C);
    s1st_C7D4(10);
    s1st_E6BC(5);
    MEM32(0x0601621C) = 1;
    s1st_E59C(1, 0);
    s1st_E59C(5, 0);
    s1st_E59C(-7, 0);
    s1st_E59C(-5, 8);
    s1st_E59C(-6, 16);
    s1st_E59C(-3, 6);
    s1st_E59C(-4, 12);
    s1st_E59C(-1, 18);
    s1st_E59C(-2, 24);
    s1st_9D0C(5, 2);
    s1st_9D0C(1, 1);
    s1st_9D0C(-7, 2);
    s1st_9D0C(-5, 3);
    s1st_E2AC(4);
    s1st_E5A8(1);
    s1st_E5BC(3);
    x014_disp_mode_hi(0);
    x014_disp_mode(0);
    x014_88674(0x100);
    s1st_E590(64);
    x014_88688(0);
    x003_export0(1);
    x003_export37();
    for (i = 0; i < 19; i++)
        ((u32 *)0x0609D0E0)[i] = 0;
    MEM8(0x0609D103) = 1;
    s1st_13C94();
    x014_models_init();
    x014_fx_clear();
    x014_spreff_clear();
    x014_vdp2_init();
    x014_floor_reset();
    x014_scenery_init(MEMS16(GS + 0x1A));
    x014_spreff_init();
    if (unit0 != -1)
        MEM8(0x0609D13C) = s3_unit_record(unit0)[0x97] != 0;
    else
        MEM8(0x0609D13C) = unit1 != -1 && s3_unit_record(unit1)[0x97] == 0;
    x014_debug_load(0, 1);
    MEM16(0x0609D162) = unit0;
    model0 = x014_model_of_unit(unit0);
    model1 = x014_model_of_unit(unit1);
    file0 = x014_model_file(model0);
    file1 = x014_model_file(model1);
    if (model0 != -1)
        pose0 = x014_weapon_pose(model0, MEMS16(s3_unit_record(unit0) + 0x2C));
    pose1 = model1 == -1 ? 0 : x014_weapon_pose(model1, MEMS16(s3_unit_record(unit1) + 0x2C));
    MEM16(0x0609A524) = 0;
    MEM16(0x0609D4C0) = 0;
    MEM16(0x0609D264) = 0;
    MEM16(0x0609D262) = 0;
    x014_debug_load(0, 2);
    x014_side_new(0, unit0, model0, pose0, 0);
    while (MEM16(0x0609A524))
        x014_model_step();
    side_anim(0x06099E3C, 0x0609D148, 0x0609D142);
    if (file0 != -1)
        s1st_load_drop(file0);
    if (file1 != -1 && file0 == file1)
        s1st_queue_load(file1, 0);
    x014_debug_load(0, 3);
    MEM32(0x0609D138) = a;
    MEM32(0x0609D12C) = b;
    x014_stages_load(a, b);
    while (MEM16(0x0609D264))
        x014_stages_step();
    x014_debug_load(0, 4);
    x014_side_new(1, unit1, model1, pose1, 0);
    while (MEM16(0x0609A524))
        x014_model_step();
    side_anim(0x06099E40, 0x0609D0B8, 0x0609D0BA);
    if (file1 != -1)
        s1st_load_drop(file1);
    x014_debug_load(0, 5);
    if (GS[0xFA])                                          /* Voice on: the voice module */
        s1st_queue_load(0x1E3, 0x060A0000);
    FXH_CLEAR();
    x014_effect_load(MEMS16(0x0609D36C));
    x014_place(1, 1);
    if (MEMS16(0x0609D148) == 0x60 && MEM8(0x0609D0DC))
        x014_face();
    x014_cam_init();
    s1st_CC7C(x014_zoom_for_view());
    s1st_DEC0(17);
    s1st_task_remove(0x06089210);
    s1st_task_add(0x0608AC48, 0x102);
    s1st_frame_wait(1);
    x014_cam_choose(0);
    s1st_frame_wait(2);
    if (x002_flag(0x14C)) {
        s1st_9D0C(3, 0);
        MEM8(0x0609D15C) = 1;
    }
    s1st_fade_in(115, COMBAT_FADE(20, 1));
    x003_export22();
    x014_debug_load(0, 7);
    MEM8(0x0609D171) = 0;
    MEM8(0x0609D170) = 0;
    x015_export6();
    x014_hud_show(0);
    x014_hud_show(1);
    x014_debug_load(0, 8);
    x014_pulse_init();
    x014_pulse_set(0, 0xCA16, 0xE6BF, 60, 0);
    x014_pulse_set(1, 0xD210, 0xFF35, 45, 0);
    s1st_task_add(0x060905F0, 0);
    x014_debug_load(0, 10);
    x014_fx_start(SIDE0);
    x014_fx_start(SIDE1);
    x014_debug_load(0, 11);
    s1st_fade_wait();
    x014_debug_load(0, 12);
    for (i = 0; MEM8(MEM32(0x0609D250) + 0x2E); ) {
        s1st_frame_wait(1);
        if (++i > 59)
            break;
    }
    if (MEMS16(SIDE0 + 0x46) == 0x20B5)
        s1st_frame_wait(30);
    if (SIDE0 && GS[0xFA]) {
        while (s1st_file_busy(0x1E3))
            s1st_frame_wait(1);
        if (MEMS16(0x0609D160))
            voice_special(MEMS16(SIDE0 + 0x44), MEMS16(0x0609D160), MEMS16(0x0609D0B6), &out[0], &out[1]);
        else
            voice_action(MEMS16(SIDE0 + 0x44), MEMS16(0x0609D142), anim0, &out[0], &out[1]);
        ((u32 *)0x0609D0E0)[15] = out[0];
        ((u32 *)0x0609D0E0)[16] = out[1];
    }
    if (MEMS16(0x0609D36C) != -1) {
        s1st_debug_print(0x06089A44, 5, 26);              /* "No Wait" */
        for (i = 0; s1st_file_busy(0xBF); i++) {
            s1st_debug_number(i, 0, 26);
            s1st_frame_wait(1);
        }
    }
    x014_runner();
    if (MEM8(0x0609D164))
        x014_debug_viewer();
    else {
        s1st_frame_wait(2);
        x014_debug_load(99, 0);
        x014_C0118();
        x014_debug_load(99, 1);
        while (MEM16(0x0609A524))
            s1st_frame_wait(1);
        x014_debug_load(99, 2);
        while (MEM16(0x0609D264))
            s1st_frame_wait(1);
        x014_debug_load(99, 3);
#if X014_MAP_AHEAD
        if (!x014_map_held()) {                             /* (the exit's read-ahead started in cmd 9: its slot is still reading) */
#endif
        s1st_load_flush();
        x002_prefetch_map();
#if X014_MAP_AHEAD
        }
#endif
        x014_debug_load(99, 4);
        m = SIDE0;
        if (MEMS16(m + 0x66) == MEMS16(0x0609D148) || MEMS16(m + 0x66) == 0x50) {
            if (m[0x10B])
                s1st_frame_wait(20);
            else
                x014_anim_wait(m);
        } else
            s1st_frame_wait(10);
        x014_debug_load(99, 5);
    }
    x014_debug_load(99, 6);
    x014_debug_load(99, 8);
}

/* ---- drawing, flashes, the banner, zoom and colour fades ------------------------------------------------------ */

/* a model drawn (its light from *0x0609D350; the two sides' shadow points at 0x0609D0E0 and +12) */
ORIG(0x0608A370) void x014_model_draw(u8 *m)
{
    s32 light[3], pt[3];
    if (m == 0 || MEM32(m + 16) == 0 || m[0x105] == 0)
        return;
    s1st_1342A((u16)x014_pulse_colour(MEMS16(m + 0x116)));
    light[0] = MEM32(0x0609D350);
    light[1] = MEM32(0x0609D354);
    light[2] = MEM32(0x0609D358);
    if (m == SIDE0 && MEM8(0x0609D0E0 + 24)) {
        x014_model_pt(m, 9, (u8 *)pt);
        s1st_1464C(0x0609D0E0, pt, light);
    }
    if (m == SIDE1 && MEM8(0x0609D0E0 + 25)) {
        x014_model_pt(m, 9, (u8 *)pt);
        s1st_1464C(0x0609D0E0 + 12, pt, light);
    }
    x014_model_render(m, light);
    x014_model_anim(m);
}

/* a model's bounding box (+0x80 x, +0x84 y, +0x88 z half sizes) drawn as eight corners into *list */
ORIG(0x0608A450) void x014_model_box(u8 *m, u32 *list)
{
    s32 at[3];
    s32 *b = (s32 *)*list;
    s32 x, y, z;
    if (m == 0 || m[0x105] == 0 || m[0x104] == 0)
        return;
    x = MEMS32(m + 0x80);
    y = MEMS32(m + 0x84);
    z = MEMS32(m + 0x88);
    b[0] = -x; b[1] = -y; b[2] = -z;
    b[3] = x;  b[4] = -y; b[5] = -z;
    b[6] = x;  b[7] = y;  b[8] = -z;
    b[9] = -x; b[10] = y; b[11] = -z;
    b[12] = -x; b[13] = -y; b[14] = z;
    b[15] = x;  b[16] = -y; b[17] = z;
    b[18] = x;  b[19] = y;  b[20] = z;
    b[21] = -x; b[22] = y;  b[23] = z;
    if (PAD2_HELD & 0x800)
        x014_model_pt(m, 9, (u8 *)at);
    else
        x014_model_mid(m, (u8 *)at);
    s1st_15620();
    s1st_142CC(at[0], at[1], at[2]);
    s1st_15740((u32)list);
    s1st_15650();
}

/* a hit's flash: the colour offset to (-96, -128, -64) and a side's hit effect (kept for 0x0608A5FC) */
ORIG(0x0608A540) void x014_hit_flash(s32 side, s32 a, s32 b, s32 c)
{
    s16 rgb[3];
    rgb[0] = -96;
    rgb[1] = -128;
    rgb[2] = -64;
    s1st_1417C(49, 1, rgb);
    s1st_sound(0x211);
    if (side == 0) {
        MEM32(0x06099E4C) = x014_streaks_start(SIDE0, a, (u16)b, c);
        MEM32(0x06099E50) = x014_orbit_start(SIDE0, 0);
    } else {
        MEM32(0x06099E54) = x014_streaks_start(SIDE1, a, (u16)b, c);
        MEM32(0x06099E58) = x014_orbit_start(SIDE1, 1);
    }
    MEM8(0x0609D106) = 1;
}

/* the flash's countdown (*0x06099E5C frames; -1 off): at 0 the colours back and the hit effects freed */
ORIG(0x0608A5FC) void x014_flash_step(void)
{
    s32 t = MEMS32(0x06099E5C);
    if (t == -1)
        return;
    if (t != 0)
        t--;
    else {
        s1st_fade_in(49, 20);
        x014_anim_speed(SIDE0, 0x10000);
        x014_anim_speed(SIDE1, 0x10000);
        x014_model_light(SIDE0, -1);
        x014_model_light(SIDE1, -1);
        x014_fx_end(MEM32(0x06099E4C));
        x014_fx_end(MEM32(0x06099E54));
        x014_orbit_end(MEM32(0x06099E50));
        x014_orbit_end(MEM32(0x06099E58));
        MEM8(0x0609D106) = 0;
        MEM32(0x06099E4C) = 0;
        MEM32(0x06099E54) = 0;
        MEM32(0x06099E50) = 0;
        MEM32(0x06099E58) = 0;
        t = -1;
    }
    MEM32(0x06099E5C) = t;
}

/* the flash ends in n frames (the models frozen when stop) */
ORIG(0x0608A6C0) void x014_flash_end(s32 n, s32 stop)
{
    if (MEM8(0x0609D106) == 0)
        return;
    if (stop) {
        x014_anim_speed(SIDE0, 0);
        x014_anim_speed(SIDE1, 0);
    }
    MEM32(0x06099E5C) = n;
    MEM8(0x0609D106) = 2;
}

ORIG(0x0608A710) s32 x014_flash_on(void)
{
    return MEMS32(0x06099E5C) != -1;
}

/* the banner's steps: slides in (6 frames), stays n frames, slides on (4), closes */
ORIG(0x0608A728) void x014_banner_step(void)
{
    s32 st = MEMS16(0x06099E60);
    if (st == 1) {
        u8 *w = (u8 *)MEM32(0x0609CF08);
        MEM16(w + 12) = MEM16(w + 12) + 60;
        if (MEMS16(0x0609CF0E) == 6) {
            MEM16(0x0609CF0E) = 0;
            MEM16(0x06099E60) = st + 1;
        }
    } else if (st == 2) {
        if (MEMS16(0x0609CF0E) == MEMS16(0x0609CF0C)) {
            MEM16(0x0609CF0E) = 0;
            MEM16(0x06099E60) = st + 1;
        }
    } else if (st == 3) {
        u8 *w = (u8 *)MEM32(0x0609CF08);
        MEM16(w + 12) = MEM16(w + 12) + 60;
        if (MEMS16(0x0609CF0E) == 4) {
            MEM16(0x0609CF0E) = 0;
            MEM16(0x06099E60) = st + 1;
        }
    } else if (st == 4) {
        x003_export5(MEM32(0x0609CF08));
        MEM16(0x06099E60) = 0;
    }
    MEM16(0x0609CF0E) = MEM16(0x0609CF0E) + 1;
}

/* a banner message (ENGINE_NOTES cmd 39) shown for n frames, unless one is showing */
ORIG(0x0608A7C4) void x014_banner(s32 msg, s16 n)
{
    s32 size[2];
    u32 w;
    if (MEM16(0x06099E60))
        return;
    x003_export30(msg, &size[0], &size[1]);
    w = x003_export3(-260, 160, size[0] + 10, 16, 0);
    MEM32(0x0609CF08) = w;
    x003_text_at(msg, w, 5, 0);
    MEM16(0x06099E60) = 1;
    MEM16(0x0609CF0E) = 0;
    MEM16(0x0609CF0C) = n;
}

/* the zoom's step: *0x0609CF10 eased towards *0x0609CF14 by *0x06099E64, set when within 3 */
ORIG(0x0608A844) void x014_zoom_step(void)
{
    s32 v, d;
    if (MEM32(0x06099E64) == 0)
        return;
    v = s1st_mulfx(MEMS32(0x0609CF10), 0x10000 - MEMS32(0x06099E64));
    v = s1st_mulfx(MEMS32(0x0609CF14), MEMS32(0x06099E64)) + v;
    MEM32(0x0609CF10) = v;
    d = v - MEMS32(0x0609CF14);
    if (d < 0)
        d = MEMS32(0x0609CF14) - v;
    if (d <= 0x2FFFF)
        MEM32(0x0609CF10) = MEM32(0x0609CF14);
    s1st_CC7C(MEM32(0x0609CF10));
    if (MEM32(0x0609CF10) == MEM32(0x0609CF14))
        MEM32(0x06099E64) = 0;
}

ORIG(0x0608A8D4) void x014_zoom_to(s32 to, s32 rate)
{
    MEM32(0x0609CF10) = MEM32(0x060FFC68);
    MEM32(0x0609CF14) = to;
    MEM32(0x06099E64) = rate;
}

/* the three colour-offset values stepped from CF18/CF1C/CF20 to CF1A/CF1E/CF22 over *0x0609CF24 frames */
static inline __attribute__((always_inline)) void fade_steps(void)
{
    s32 c, v;
    c = (s16)(MEM16(0x0609CF26) + 1);
    MEM16(0x0609CF26) = c;
    v = s1st_div((MEMS16(0x0609CF1A) - MEMS16(0x0609CF18)) * c, MEMS16(0x0609CF24));
    s1st_E59C(1, (u16)(MEMS16(0x0609CF18) + v));
    v = s1st_div((MEMS16(0x0609CF1E) - MEMS16(0x0609CF1C)) * MEMS16(0x0609CF26), MEMS16(0x0609CF24));
    s1st_E59C(5, (u16)(MEMS16(0x0609CF1C) + v));
    v = s1st_div((MEMS16(0x0609CF22) - MEMS16(0x0609CF20)) * MEMS16(0x0609CF26), MEMS16(0x0609CF24));
    s1st_E59C(-7, (u16)(MEMS16(0x0609CF20) + v));
    if (MEM16(0x0609CF26) == MEM16(0x0609CF24))
        MEM16(0x0609CF24) = 0;
}

/* the fade back to the normal colours; at its end the colour calculation off again */
ORIG(0x0608A8F8) void x014_fade_back_step(void)
{
    if (MEMS16(0x06099E68) != 1)
        return;
    if (MEM16(0x0609CF24))
        fade_steps();
    if (MEM16(0x0609CF24) == 0) {
        x014_88674(0x100);
        s1st_E590(64);
        x014_88688(0);
        s1st_9D0C(-7, 2);
        s1st_9D0C(-5, 3);
        MEM16(0x06099E68) = 0;
    }
}

static inline __attribute__((always_inline)) void fade_from_now(void)
{
    MEM16(0x0609CF18) = MEM8(0x060FFDC9);
    MEM16(0x0609CF1C) = MEM8(0x060FFDCD);
    MEM16(0x0609CF20) = MEM8(0x060FFDC1);
}

ORIG(0x0608A9FC) void x014_fade_back(s16 n)
{
    MEM16(0x06099E68) = 1;
    fade_from_now();
    MEM16(0x0609CF1A) = 0;
    MEM16(0x0609CF1E) = 0;
    MEM16(0x0609CF22) = 0;
    MEM16(0x0609CF24) = n;
    MEM16(0x0609CF26) = 0;
}

/* the fade to the colours at 0x0609D35C; its first step turns the colour calculation on */
ORIG(0x0608AA68) void x014_fade_step(void)
{
    if (MEMS16(0x06099E6A) != 1)
        return;
    if (MEM16(0x0609CF26) == 0) {
        x014_88674(0);
        s1st_E590(83);
        x014_88688(81);
        s1st_9D0C(-7, 3);
        s1st_9D0C(-5, 3);
    }
    if (MEM16(0x0609CF24))
        fade_steps();
    if (MEM16(0x0609CF24) == 0)
        MEM16(0x06099E6A) = 0;
}

ORIG(0x0608AB70) void x014_fade(s16 n)
{
    MEM16(0x06099E6A) = 1;
    fade_from_now();
    MEM16(0x0609CF1A) = MEM16(0x0609D35E);
    MEM16(0x0609CF1E) = MEM16(0x0609D35C);
    MEM16(0x0609CF22) = MEM16(0x0609D360);
    MEM16(0x0609CF24) = n;
    MEM16(0x0609CF26) = 0;
}

/* how many of the 640 sprite slots are at VDP1's base (free) */
ORIG(0x0608ABF4) s32 x014_free_slots(void)
{
    s32 i, n = 0;
    for (i = 0; i < 640; i++)
        if (s1st_13BEC(i) == 0x25C00000)
            n++;
    return n;
}

/* ---- the scene's frame task and the target changes ------------------------------------------------------------ */

/* the scene's task (s1st_task_add priority 0x102): camera, stage, effects, the two models, fades, the loads' steps */
ORIG(0x0608AC48) void x014_scene_task(void)
{
    s1st_debug_number(x014_free_slots(), 10, 9);
    x014_horizon();
    if (!MEM8(0x0609D0FB))
        x014_ground_plane();
    x014_fade_step();
    x014_fade_back_step();
    x014_particles_draw();
    if (DEBUG_ONLY(MEM8(0x06023A1E)) && (PAD2_EDGE & 0x800) && DK_ON(CFG_F_DK_CONTROL)) {
        u16 *cell;
        u32 txt;
        if (!x002_flag(0x12E)) {
            x002_flag_set(0x12E);
            cell = s1st_text_cell(10, 2);
            txt = 0x0608AC30;                              /* "Sousa On" */
        } else {
            x002_flag_clear(0x12E);
            cell = s1st_text_cell(10, 2);
            txt = 0x0608AC3C;                              /* "Sousa Off" */
        }
        s1st_print_str(txt, cell);
    }
    if (!MEM8(0x0609D0FC) && !MEM16(0x0609D15E))
        x014_cam_update();
    MEM16(0x0609D1CC) = x014_pitch((s32 *)CAM_POS, (s32 *)CAM_TARGET);
    MEM16(0x0609D210) = x014_heading((s32 *)CAM_POS, (s32 *)CAM_TARGET);
    s1st_1568A(0);
    s1st_9BF8(CAM_POS, CAM_TARGET, MEMS16(0x06023A1C));
    s1st_A274(0x06023A60);
    s1st_FAE8();
    s1st_A274(0x06023A30);
    if (MEM8(0x0609D0BC) || MEM8(0x0609D165)) {
        if (!MEM8(0x0609D0FB)) {
            s1st_CC60(0x06023A60);
            x014_floor_draw();
        }
    } else if (!MEM8(0x0609D102))
        x014_stages_draw();
    x014_flash_step();
    s1st_CC60(0x06023A60);
    x014_fx_step();
    if (SIDE0)
        SIDE0[0x109] = MEM8(0x0609D0BC);
    if (SIDE1)
        SIDE1[0x109] = MEM8(0x0609D165);
    s1st_CC60(0x06023A60);
    x014_model_draw(SIDE0);
    x014_model_draw(SIDE1);
    x014_model_box(SIDE0, (u32 *)0x0609CEA8);
    x014_model_box(SIDE1, (u32 *)(0x0609CEA8 + 20));
    x014_spreff_step();
    x014_zoom_step();
    x014_banner_step();
    if (!MEM8(0x0609D164)) {
        if (MEM8(0x0609D15C) || (PAD_HELD & 0x800))
            x002_flag_set(0x10A);
        else
            x002_flag_clear(0x10A);
    } else if (PAD_EDGE & 0x800) {
        s32 v = MEMS16(0x06099E6C);
        if (v == -1) {
            MEM16(0x06099E6C) = MEM16(0x0609D140);
            MEM16(0x0609D140) = 2;
        } else {
            MEM16(0x0609D140) = v;
            MEM16(0x06099E6C) = -1;
        }
        x014_debug_level(MEMS16(0x0609D140));
    }
    x014_model_step();
    x014_anim_step();
    x014_stages_step();
    x014_debug_display();
    MEM32(0x0609D124) = MEM32(0x0609D124) + 1;
}

/* cmd 10: an area spell's next target (its model loaded unless it's the acting unit) */
ORIG(0x0608AF74) void x014_cmd_next_target(void)
{
    s16 *p = (s16 *)MEM32(0x0609D370);
    s32 unit;
    MEM32(0x0609D370) = (u32)(p + 1);
    unit = *p;
    if (MEMS16(SIDE0 + 0x44) != unit)
        x014_preload(x014_model_of_unit(unit));
    MEM16(0x0609D16C) = unit;
}

/* cmd 11: the target side becomes the unit cmd 10 named, unless it's the acting unit */
ORIG(0x0608AFBC) void x014_cmd_target(void)
{
    s32 i, cls, pose;
    s1st_debug_number(MEMS16(0x0609D16C), 15, 12);
    s1st_debug_number(x014_model_of_unit(MEMS16(0x0609D16C)), 15, 13);
    if (MEM8(0x0609D0E0 + 33))
        for (i = 0; !MEM8(0x0609D0E0 + 46) && i <= 449; i++)
            s1st_frame_wait(1);
    MEM8(0x0609D0E0 + 46) = 0;
    MEM8(0x0609D0E0 + 47) = 1;
    if (MEMS16(0x0609D16C) != -1) {
        x014_hud_hide(1);
        x014_side_free(1);
        s1st_frame_wait(1);
        if (MEMS16(SIDE0 + 0x44) != MEMS16(0x0609D16C)) {
            cls = MEMS16(s3_unit_record(MEMS16(0x0609D16C)) + 0x2C);
            pose = x014_weapon_pose(x014_model_of_unit(MEMS16(0x0609D16C)), cls);
            x014_side_new(1, MEMS16(0x0609D16C), x014_model_of_unit(MEMS16(0x0609D16C)), pose, 1);
            while (MEM16(0x0609A524))
                s1st_frame_wait(1);
            x014_place(0, 1);
            x014_hud_show(1);
        }
        MEM16(0x0609D16C) = -1;
    }
    MEM8(0x0609D0E0 + 47) = 0;
    MEM16(0x0609D0E0 + 48) = MEM16(0x0609D0E0 + 48) - 1;
}

ORIG(0x0608B0F4) void x014_cmd_effect_end(void)
{
    x014_effect_end();
}

/* the loaded effect section's code run (its entry at 0x06048D00), when one is loaded */
ORIG(0x0608B108) s32 x014_effect_run(void)
{
    s32 id = MEMS16(0x0609D36C);
    if (id != -1) {
        FXH_SET(id);
        id = effect_entry();
    }
    return id;
}

/* cmd 12: the effect cleaned up (its own clean-up at 0x06048D18, the palettes back, the zoom back) */
ORIG(0x0608B128) void x014_effect_end(void)
{
    if (SIDE0)
        SIDE0[0x100] = 0;
    if (SIDE1)
        SIDE1[0x100] = 0;
    if (SIDE0)
        SIDE0[0x102] = 0;
    if (SIDE1)
        SIDE1[0x102] = 0;
    if (MEMS16(0x0609D36C) == -1)
        return;
    MEM16(0x0609D36C) = -1;
    FXH_CLEAR();
    effect_cleanup();
    MEM32(0x0609D1B0) = -1;
    MEM32(0x0609D1B4) = -1;
    s1st_145B4(MEM32(0x0609A24C), 0x500, 0x100);
    s1st_145B4(MEM32(0x0609A250), 0x400, 0x100);
    x014_zoom_to(x014_zoom_for_view(), 0x51E);
}

/* the sides' animations moved on by d frames: the side ahead (d's sign) waits */
ORIG(0x0608B1E4) void x014_anim_offset(s32 d, s32 n)
{
    s32 r;
    u8 *m;
    u32 other;
    if (d >= 0) {
        r = d - n;
        m = SIDE0;
        x014_anim_seek(m, MEMS16(m + 0x194), n);
        other = 0x06099E40;
    } else {
        r = -d - n;
        m = SIDE1;
        x014_anim_seek(m, MEMS16(m + 0x194), n);
        other = 0x06099E3C;
    }
    m = (u8 *)MEM32(other);
    if (r > 0) {
        x014_anim_start(m, 0);
        m = (u8 *)MEM32(other);
        MEM16(m + 0x6E) = r;
        MEM16(m + 0x6C) = MEM16(m + 0x194);
    } else
        x014_anim_seek(m, MEMS16(m + 0x194), -r);
}

/* a voice clip played (Voice on) and the scene held for its length less the frames already gone (0-150) */
ORIG(0x0608B274) void x014_voice(s32 id, s32 len, s32 gone)
{
    s32 i, w;
    s1st_debug_number(id, 2, 6);
    if (id == -1 || !GS[0xFA])
        return;
    snd_C0100(0x1BF, id);
    for (i = 0; i < 60; i++) {
        if (snd_C0124() == 4)
            break;
        s1st_frame_wait(1);
    }
    w = (len * 16 - 4000) / 733 - gone;
    if (w < 0)
        w = 0;
    if (w > 150)
        w = 150;
    s1st_frame_wait(w);
}

/* ---- the script commands' game changes: attacks, spells' hits, drains, deaths, messages --------------------- */

static inline __attribute__((always_inline)) void hit_setup(u32 side, s32 dmg, s32 anim, s32 arg, s32 t)
{
    u8 *m = (u8 *)MEM32(side);
    s32 hp = MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82);
    MEM16(m + 0x19C) = hp;
    m = (u8 *)MEM32(side);
    hp = MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82);
    m = (u8 *)MEM32(side);
    MEM16(m + 0x19E) = hp - dmg;
    MEM16(m + 0x194) = anim;
    MEM16(m + 0x196) = arg;
    MEM16(m + 0x1A0) = dmg;
    MEM16(m + 0x198) = t;
    m[0x1A4] = 0;
}

/* a side's hit frames (animation markers 4 and 5) moved to the end of its swing less f */
static inline __attribute__((always_inline)) void hit_frames(u32 side, s32 anim, s32 f)
{
    if (f < 0)
        f = 0;
    if (!x014_event_count((u8 *)MEM32(side), anim, 4))
        MEM16((u8 *)MEM32(side) + 0x40) = x014_anim_first((s32)x014_anim_find((u8 *)MEM32(side), anim)) + f;
    if (!x014_event_count((u8 *)MEM32(side), anim, 5))
        MEM16((u8 *)MEM32(side) + 0x42) = x014_anim_first((s32)x014_anim_find((u8 *)MEM32(side), anim)) + f;
}

/* while a side's unit is down, up to 120 frames for its death (until a button or *0x0609D107 clears) */
static inline __attribute__((always_inline)) void death_wait(u32 side)
{
    s32 i;
    if (MEMS16(s3_unit_record(MEMS16((u8 *)MEM32(side) + 0x44)) + 0x82) > 0)
        return;
    for (i = 0; !(PAD_HELD & 0xF788) && MEM8(0x0609D107); ) {
        s1st_frame_wait(1);
        if (++i > 119)
            break;
    }
}

/* cmd 27: an attack: damage to the right side, damage to the left side (a counter's), a word not read; HP set at
 * the hit. 0xD7 and 0xE0 (*0x0609D142) only show the banner (message 0x89D) and the first damage. */
ORIG(0x0608B32C) void x014_cmd_attack(void)
{
    s16 *p = (s16 *)MEM32(0x0609D370);
    s32 d0, d1, kind, anim0, anim1, a, b, w, i;
    u8 *e;
    MEM32(0x0609D370) = (u32)(p + 1);
    d0 = p[0];
    MEM32(0x0609D370) = (u32)(p + 2);
    d1 = p[1];
    MEM32(0x0609D370) = (u32)(p + 3);
    kind = s3_unit_record(MEMS16(SIDE1 + 0x44))[0x9A] & 15;
    if (MEMS16(0x0609D142) == 0xD7 || MEMS16(0x0609D142) == 0xE0) {
        x003_msg_arg_set(MEMS16(0x0609D142), 7);
        x014_banner(0x89D, 25);
        x014_cast();
        x014_hit(d0);
        SIDE1[0x102] = 0;
        if (d0)
            x014_hp_show(SIDE1);
        if (MEMS16(s3_unit_record(MEMS16(SIDE1 + 0x44)) + 0x82) <= 0) {
            e = x014_fall_start(SIDE1);
            if (e)
                for (i = 0; ; ) {
                    s1st_frame_wait(1);
                    i++;
                    if (MEM32(e + 4) == 0 || i > 299)
                        break;
                }
        }
        x014_effect_end();
        return;
    }
    if (!SIDE0 || !SIDE1)
        return;
    anim0 = MEMS16(0x0609D148);
    if (d1 == 0)
        anim1 = (kind == 7 || kind == 15) ? 0 : d0 ? 16 : 32;
    else
        anim1 = MEMS16(0x0609D0B8);
    hit_setup(0x06099E3C, d1, anim0, MEMS16(0x0609D142), 25);
    hit_setup(0x06099E40, d0, anim1, MEMS16(0x0609D0BA), 35);
    if (MEM16(SIDE1 + 0x1A0) == 0 && MEM16(SIDE0 + 0x1A0) == 0)
        MEM16(0x0609D116) = x014_hit_count(SIDE0, anim0);
    else if (MEM16(SIDE1 + 0x1A0) != 0 && MEM16(SIDE0 + 0x1A0) == 0) {
        MEM16(0x0609D116) = x014_hit_count(SIDE0, anim0);
        if (MEM16(SIDE0 + 0x196))
            SIDE1[0x1A4] = 1;
    } else {
        MEM16(0x0609D116) = x014_hit_count(SIDE1, anim1);
        SIDE0[0x1A4] = 1;
        MEM8(0x0609D166) = 1;
    }
    MEM16(0x0609D0E0 + 52) = 0;
    x014_effect_run();
    if (MEM16(SIDE0 + 0x196)) {
        x003_msg_arg_set(MEMS16(SIDE0 + 0x196), 7);
        x014_banner(0x89D, 25);
    }
    a = x014_event_first(SIDE0, anim0, 6);
    b = x014_event_first(SIDE1, anim1, 6);
    if (MEMS16(0x0609D36C) != -1)
        b = 0;
    x014_voice(MEM32(0x0609D0E0 + 60), MEM32(0x0609D0E0 + 64), a - b >= 0 ? a : b);
    MEM8(0x0609D1C0) = 1;
    MEM16(SIDE0 + 0x40) = 0;
    MEM16(SIDE0 + 0x42) = 0;
    MEM16(SIDE1 + 0x40) = 0;
    MEM16(SIDE1 + 0x42) = 0;
    if (MEMS16(0x0609D142) == 1)
        hit_frames(0x06099E3C, anim0, a - (MEMS16(0x0609D148) == 0x60 ? 15 : 3));
    if (MEMS16(0x0609D0BA) == 2)
        hit_frames(0x06099E40, anim1, b - (MEMS16(0x0609D148) == 0x60 ? 15 : 5));
    x014_anim_offset(a - b, 0);
    if (MEMS16(0x0609D36C) != -1) {
        x014_anim_start(SIDE1, 0);
        MEM16(SIDE1 + 0x6E) = 0;
        MEM16(SIDE1 + 0x6C) = -1;
    }
    w = a - (x014_close_view() ? 12 : 20);
    if (w < 0)
        w = 0;
    MEM16(0x0609D368) = 0;
    while (x014_hit_step()) {
        if (MEMS16(0x0609D368) - 1 == w)
            MEM8(0x0609D1C2) = 1;
        s1st_frame_wait(1);
    }
    MEM16(s3_unit_record(MEMS16(SIDE1 + 0x44)) + 0x82) = MEM16(SIDE1 + 0x19E);
    MEM16(s3_unit_record(MEMS16(SIDE0 + 0x44)) + 0x82) = MEM16(SIDE0 + 0x19E);
    x002_hp_add(MEMS16(SIDE1 + 0x44), 0);
    x002_hp_add(MEMS16(SIDE0 + 0x44), 0);
    x014_hud_up();
    if (d1 || d0) {
        x014_hp_show(SIDE0);
        if (d1) {
            if (SIDE1)
                x015_export10();
            x014_hud_up();
            x014_hp_show(SIDE1);
        }
    } else
        s1st_frame_wait(10);
    x014_effect_end();
    death_wait(0x06099E3C);
    death_wait(0x06099E40);
    MEM8(0x0609D1C1) = 1;
}

/* cmd 22: the cast: voice, the casting animation, the effect's code, its sound's end */
ORIG(0x0608B984) void x014_cast(void)
{
    u8 *m = SIDE0;
    s32 w, lim, s, i;
    u32 fx;
    if (!m)
        return;
    x014_voice(MEM32(0x0609D0E0 + 60), MEM32(0x0609D0E0 + 64), (u16)(MEM16(0x0609D160) - 33) <= 1 ? 0 : 9999);
    s1st_print_str(0x0608B94C, s1st_text_cell(10, 5));     /* the debug display's step names */
    x014_anim_play(m, MEMS16(0x0609D148));
    if (m)
        m[0x100] = 1;
    s1st_print_str(0x0608B954, s1st_text_cell(10, 5));
    if (MEM16(MEM32(0x0609D144) + 12))
        x014_fade_back(20);
    if (!x014_event_count(m, MEMS16(0x0609D148), 6))
        w = 30;
    else {
        w = x014_event_first(m, MEMS16(0x0609D148), 6);
        lim = MEMS16(0x0609D160) == 30 ? 90 : 45;
#if BANK_PD_COMBAT
        if (MEMS16(m + 70) == 0x207F)   /* difference 37: Darksol's casts wait up to 90 frames (PD 0x0608BAD6) */
            lim = 90;
#endif
        if (w > lim)
            w = lim;
    }
    if (MEM16(MEM32(0x0609D144) + 12) && w <= 19)
        w = 20;
    s = MEMS16(0x0609D160);
#if BANK_PD_COMBAT
    if (s == 74 || s == 75) w = 0;      /* the PD's spells 0x4A and 0x4B wait none (PD 0x0608BB6A) */
#endif
    if (s == 50) w = 0;
    if (s == 66) w = 0;
    if (s == 33) w = 0;
    if (s == 34) w = 0;
    if (s == 61) w = 0;
    if (s == 72) w = 0;
    s1st_frame_wait(w);
    s1st_print_str(0x0608B95C, s1st_text_cell(10, 5));
    fx = x014_orbit_start(m, 0);
    s1st_print_str(0x0608B964, s1st_text_cell(10, 5));
    x014_effect_run();
    s1st_print_str(0x0608B96C, s1st_text_cell(10, 5));
    x014_orbit_end(fx);
    if (!MEM8(0x0609D0FA)) {
        for (i = 0; i < 30; i++) {
            s1st_frame_wait(1);
            if (s1st_file_busy(0x19C))
                i--;
        }
        x014_wait_skip(30);
    }
    s1st_print_str(0x0608B974, s1st_text_cell(10, 5));
    if (MEM16(0x0609D110) == 0 && MEMS16(0x0609D160) == 72) {
        s1st_frame_wait(150);
        x014_wait_skip(50);
    }
    s1st_print_str(0x0608B97C, s1st_text_cell(10, 5));
}

/* cmd 24: the attack animation */
ORIG(0x0608BBB8) void x014_swing(void)
{
    u8 *m = SIDE0;
    s32 w;
    if (!m)
        return;
    s1st_frame_wait(20);
    x014_anim_play(m, MEMS16(0x0609D148));
    if (m)
        m[0x100] = 1;
    if (MEMS16(0x0609D36C) != -1 && MEM16(MEM32(0x0609D144) + 12))
        x014_fade_back(20);
    if (!x014_event_count(m, MEMS16(0x0609D148), 6))
        w = 30;
    else {
        w = x014_event_first(m, MEMS16(0x0609D148), 6);
        if (w > 45)
            w = 45;
    }
    if (MEMS16(0x0609D36C) != -1 && MEM16(MEM32(0x0609D144) + 12) && w <= 19)
        w = 20;
    s1st_frame_wait(w);
    x014_effect_run();
    if (MEMS16(0x0609D36C) != -1) {
        s1st_frame_wait(30);
        x014_wait_skip(30);
    }
}

ORIG(0x0608BC94) void x014_effect_done(void)
{
    MEM32(0x0609CF28) = 1;
}

#if OPT_POLYGON_DEFEAT
/* whether a defeated model breaks (POLYGON_DEFEAT's value: polygon_defeat.h; hp its HP after the blow, not held at 0) */
static inline __attribute__((always_inline)) s32 pd_wants(u8 *m, s32 hp)
{
    s32 u = MEMS16(m + 0x44);
    if (OPT_POLYGON_DEFEAT == 3)
        return -2 * hp >= MEMS16(s3_unit_record(u) + 0x10);
    return OPT_POLYGON_DEFEAT == 2 || u >= 0x80;
}
#endif

/* the right side hit for dmg (HP - dmg); waits for the effect (*0x0609CF28) or 15 frames */
ORIG(0x0608BCA0) void x014_hit(s32 dmg)
{
    u8 *m = SIDE1;
    s32 i;
#if OPT_POLYGON_DEFEAT
    s32 hp;
#endif
    if (!m)
        return;
#if OPT_POLYGON_DEFEAT
    hp = MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82) - dmg;
#endif
    x002_hp_add(MEMS16(m + 0x44), -dmg);
    if (!MEM8(0x0609D0FA)) {
        s1st_frame_wait(15);
        x014_wait_skip(15);
    } else {
        MEM32(0x0609CF28) = 0;
        for (i = 0; !MEM32(0x0609CF28); ) {
            if (s1st_121D8())
                i = 0;
            s1st_frame_wait(1);
            if (++i > 449)
                break;
        }
    }
    if (dmg) {
        x014_hud_up();
        s1st_sound(MEMS16(0x0609D36A));
        x014_anim_play(m, 16);
        x014_hit_sparks(m);
        x014_flash_light(m);
        m[MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82) <= 0 ? 0x101 : 0x102] = 1;
#if OPT_POLYGON_DEFEAT
        /* a killing blow that breaks its target: now, not after the messages (x014_fall_start reads the HP: the real one for it) */
        if (hp <= 0 && m[0x106] && pd_wants(m, hp)) {
            MEM16(s3_unit_record(MEMS16(m + 0x44)) + 0x82) = hp;
            x014_fall_start(m);
            MEM16(s3_unit_record(MEMS16(m + 0x44)) + 0x82) = 0;
        }
#endif
    }
}

/* cmd 23: a spell's hit: message, damage (the message unless the target's model is 0x20BB) */
ORIG(0x0608BD98) void x014_cmd_spell_hit(void)
{
    s16 *p = (s16 *)MEM32(0x0609D370);
    s32 msg, dmg;
    u8 *m;
    MEM32(0x0609D370) = (u32)(p + 1);
    msg = p[0];
    MEM32(0x0609D370) = (u32)(p + 2);
    dmg = p[1];
    m = SIDE1;
    if (!m)
        return;
    x014_hit(dmg);
    if (dmg)
        x014_hp_show(m);
    if (MEMS16(SIDE1 + 0x46) != 0x20BB) {
        x003_msg_arg_set(MEMS16(m + 0x44), 1);
        x003_msg_arg_set(dmg, 5);
        x014_message(msg, 1);
    }
}

/* cmd 28: MP drained from the right side: message, amount */
ORIG(0x0608BE20) void x014_cmd_drain(void)
{
    s16 *p = (s16 *)MEM32(0x0609D370);
    s32 msg, n;
    u8 *m;
    MEM32(0x0609D370) = (u32)(p + 1);
    msg = p[0];
    MEM32(0x0609D370) = (u32)(p + 2);
    n = p[1];
    m = SIDE1;
    if (!m)
        return;
    x002_mp_add(MEMS16(m + 0x44), -n);
    x014_hit(0);
    if (n) {
        s1st_sound(MEMS16(0x0609D36A));
        x014_anim_play(m, 16);
        x014_hit_sparks(m);
        x014_flash_light(m);
        m[0x102] = 1;
    }
    x003_msg_arg_set(MEMS16(m + 0x44), 1);
    x003_msg_arg_set(n, 5);
    x014_message(msg, 1);
}

static inline __attribute__((always_inline)) u8 *cmd_side(void)
{
    s16 *p = (s16 *)MEM32(0x0609D370);
    MEM32(0x0609D370) = (u32)(p + 1);
    return *p == 0 ? SIDE0 : SIDE1;
}

/* cmd 25: a side's hit reaction; a unit down falls (+0x101) */
ORIG(0x0608BED8) void x014_cmd_react(void)
{
    u8 *m = cmd_side();
    if (!m)
        return;
    x014_anim_play(m, 16);
    x014_flash_light(m);
    if (MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82) <= 0)
        m[0x101] = 1;
    s1st_frame_wait(20);
}

/* cmd 26: a side's effect awaited (up to 300 frames) */
ORIG(0x0608BF4C) void x014_cmd_effect_wait(void)
{
    u8 *e = x014_fall_start(cmd_side());
    s32 i;
    if (!e)
        return;
    for (i = 0; ; ) {
        s1st_frame_wait(1);
        i++;
        if (MEM32(e + 4) == 0 || i > 299)
            return;
    }
}

/* n frames, cut short by a button */
ORIG(0x0608BFB4) void x014_wait_skip(s32 n)
{
    s32 i;
    for (i = 0; i < n; ) {
        s1st_frame_wait(1);
        i++;
        if (PAD_HELD & 0xF788)
            return;
    }
}

/* a scene message (cmds 30, 31): routine ones are left out with Battle Message off; two lines, scrolling */
ORIG(0x0608BFF4) void x014_message(s32 msg, s32 routine)
{
#if X014_MAP_AHEAD
    s32 *ahead = (s32 *)(routine & ~1);                 /* (cmd 9's "read-ahead started" word, see x014_cmd_exp) */
    routine &= 1;
#endif
    if (routine == 1 && GS[0xFB] == 0) {
        x003_export22();
        return;
    }
    x014_hud_hide(MEMS8(0x0609D13C) ^ 1);
    if (MEM32(0x0609D364) == 0) {
        MEM32(0x0609D364) = x003_export3(160, 204, 304, 32, 0);
        MEM8(0x06099E70) = 0;
    }
    x003_style_reset();
    if (MEM8(0x06099E70) == 2) {
        x003_export8(MEM32(0x0609D364), 0, 0, 336, 16);
        s1st_frame_wait(1);
        x003_export9(MEM32(0x0609D364), 0, 16, 336, 32, 0, -16);
        x003_text_at(msg, MEM32(0x0609D364), 0, 16);
    } else if (MEM8(0x06099E70) == 1) {
        x003_text_at(msg, MEM32(0x0609D364), 0, 16);
        MEM8(0x06099E70) = 2;
    } else {
        x003_text_at(msg, MEM32(0x0609D364), 0, 0);
        MEM8(0x06099E70) = 1;
    }
    x003_export22();
    /* Message Speed (options2a: Instant, 4, Fastest's wait, not Slow's as 4 & 3) */
#if X014_MAP_AHEAD
    x014_wait_ahead(MEMS8(0x06099E74 + ((CFG_ON(INSTANT_TEXT) && GS[0xFC] == 4 ? 3 : GS[0xFC]) & 3)), ahead);
#else
    x014_wait_skip(MEMS8(0x06099E74 + ((CFG_ON(INSTANT_TEXT) && GS[0xFC] == 4 ? 3 : GS[0xFC]) & 3)));
#endif
}

/* ---- the message window, the HUD (X015) and the short commands ------------------------------------------------ */

static inline __attribute__((always_inline)) s32 cmd_word(void)
{
    s16 *p = (s16 *)MEM32(0x0609D370);
    MEM32(0x0609D370) = (u32)(p + 1);
    return *p;
}

/* the scene's message window closed */
ORIG(0x0608C128) void x014_message_close(void)
{
    u32 w = MEM32(0x0609D364);
    if (w) {
        x003_export5(w);
        MEM32(0x0609D364) = 0;
    }
}

ORIG(0x0608C14C) void x014_cmd_message(void)        /* cmd 30 */
{
    x014_message(cmd_word(), 1);
}

ORIG(0x0608C170) void x014_cmd_message_always(void) /* cmd 31 */
{
    x014_message(cmd_word(), 0);
}

ORIG(0x0608C194) void x014_cmd_message_close(void)  /* cmd 32 */
{
    x014_message_close();
    x014_hud_show(MEMS8(0x0609D13C) ^ 1);
}

ORIG(0x0608C1BC) void x014_cmd_message_args(void)   /* cmd 33 */
{
    x003_export22();
}

ORIG(0x0608C1D0) void x014_cmd_banner(void)         /* cmd 39 */
{
    x014_banner(cmd_word(), 30);
}

/* cmds 34-38, 48, 49: a message parameter of kind 5, 3, 1, 4, 2, 7, 8 */
ORIG(0x0608C1F4) void x014_cmd_arg5(void) { x003_msg_arg_set(cmd_word(), 5); }
ORIG(0x0608C218) void x014_cmd_arg3(void) { x003_msg_arg_set(cmd_word(), 3); }
ORIG(0x0608C23C) void x014_cmd_arg1(void) { x003_msg_arg_set(cmd_word(), 1); }
ORIG(0x0608C260) void x014_cmd_arg4(void) { x003_msg_arg_set(cmd_word(), 4); }
ORIG(0x0608C284) void x014_cmd_arg2(void) { x003_msg_arg_set(cmd_word(), 2); }
ORIG(0x0608C2A8) void x014_cmd_arg7(void) { x003_msg_arg_set(cmd_word(), 7); }
ORIG(0x0608C2CC) void x014_cmd_arg8(void) { x003_msg_arg_set(cmd_word(), 8); }

/* a side's HP bar shown (X015): the enemy's on the right (*0x0609D170) when the acting unit is an enemy
 * (*0x0609D13C), the force member's on the left (*0x0609D171) */
ORIG(0x0608C2F0) void x014_hud_show(s32 side)
{
    u8 *m;
    if (side == 0) {
        if ((m = SIDE0) == 0)
            return;
        if (MEM8(0x0609D13C)) {
            if (MEM8(0x0609D170))
                return;
            MEM8(0x0609D170) = 1;
            x015_export0(-1, MEMS16(m + 0x44));
            x015_export1(1);
            return;
        }
    } else {
        if ((m = SIDE1) == 0)
            return;
        if (!MEM8(0x0609D13C)) {
            if (MEM8(0x0609D170))
                return;
            MEM8(0x0609D170) = 1;
            x015_export0(-1, MEMS16(m + 0x44));
            x015_export1(1);
            return;
        }
    }
    if (MEM8(0x0609D171))
        return;
    MEM8(0x0609D171) = 1;
    x015_export0(MEMS16(m + 0x44), -1);
    x015_export1(0);
}

ORIG(0x0608C394) void x014_hud_hide(s32 side)
{
    if (side == 0) {
        if (SIDE0 == 0)
            return;
        if (MEM8(0x0609D13C)) {
            if (MEM8(0x0609D170) != 1)
                return;
            MEM8(0x0609D170) = 0;
            x015_export3(1);
            return;
        }
    } else {
        if (SIDE1 == 0)
            return;
        if (!MEM8(0x0609D13C)) {
            if (MEM8(0x0609D170) != 1)
                return;
            MEM8(0x0609D170) = 0;
            x015_export3(1);
            return;
        }
    }
    if (MEM8(0x0609D171) != 1)
        return;
    MEM8(0x0609D171) = 0;
    x015_export3(0);
}

/* the side showing unit (0 neither) */
ORIG(0x0608C410) u8 *x014_side_of(s32 unit)
{
    u8 *m = SIDE0;
    if (m && MEMS16(m + 0x44) == unit)
        return m;
    m = SIDE1;
    if (m && MEMS16(m + 0x44) == unit)
        return m;
    return 0;
}

/* the message window closed and the HUD brought up for a value change */
ORIG(0x0608C444) void x014_hud_up(void)
{
    x014_message_close();
    x014_hud_show(MEMS8(0x0609D13C) ^ 1);
    x015_export4();
}

/* the HUD's bars swapped round; the unit's stats recomputed */
ORIG(0x0608C474) void x014_hud_swap(u8 *m)
{
    x014_hud_hide((MEMS8(0x0609D13C) ^ 1) == 0);
    x014_hud_show((MEMS8(0x0609D13C) ^ 1) == 0);
    if (MEM32(0x0609D364)) {
        x014_hud_show(MEMS8(0x0609D13C) ^ 1);
        x014_hud_hide(MEMS8(0x0609D13C) ^ 1);
    } else {
        x014_hud_hide(MEMS8(0x0609D13C) ^ 1);
        x014_hud_show(MEMS8(0x0609D13C) ^ 1);
    }
    if (m)
        x002_recompute(MEMS16(m + 0x44));
}

/* a model's HP change shown: up to 90 frames for the bar, 20 at least while the unit stands */
ORIG(0x0608C4F4) void x014_hp_show(u8 *m)
{
    s32 i = 0;
    if (MEM16(m + 0x19C) == MEM16(m + 0x19E)) {
        s1st_frame_wait(10);
        return;
    }
    for (;;) {
        s1st_frame_wait(1);
        if ((PAD_HELD & 0xF788) || x015_export5())
            break;
        if (++i > 89)
            break;
    }
    if (MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82) > 0)
        for (; i <= 19; i++)
            s1st_frame_wait(1);
}

ORIG(0x0608C588) void x014_pause(void)
{
    s32 i = 0;
    for (;;) {
        s1st_frame_wait(1);
        if (PAD_HELD & 0xF788)
            break;
        if (++i > 44)
            break;
    }
    for (; i <= 4; i++)
        s1st_frame_wait(1);
}

ORIG(0x0608C5D4) void x014_sound_up(s32 n)
{
    if (n)
        s1st_sound(0x211);
}

ORIG(0x0608C5F0) void x014_sound_updown(s32 down)
{
    s1st_sound(down ? 0x221 : 0x20F);
}

ORIG(0x0608C614) void x014_sound_sign(s32 n)
{
    if (n > 0)
        s1st_sound(0x211);
    else if (n < 0)
        s1st_sound(0x221);
}

/* cmd 40: unit, amount: HP + amount, shown */
ORIG(0x0608C63C) void x014_cmd_hp(void)
{
    s32 unit = cmd_word(), n = cmd_word();
    s1st_sound(n > 0 ? 0x20F : 0x218);
    if (SIDE1)
        x015_export10();
    x014_side_of(unit);
    x002_hp_add(unit, n);
    x014_hud_up();
    x014_hp_show(x014_side_of(unit));
}

ORIG(0x0608C6C4) void x014_cmd_maxhp(void)          /* cmd 42 */
{
    s32 unit = cmd_word();
    x002_maxhp_add(unit, cmd_word());
}

ORIG(0x0608C6EC) void x014_cmd_mp(void)             /* cmd 41 */
{
    s32 unit = cmd_word();
    x002_mp_add(unit, cmd_word());
}

ORIG(0x0608C714) void x014_cmd_maxmp(void)          /* cmd 43 */
{
    s32 unit = cmd_word();
    x002_maxmp_add(unit, cmd_word());
}

/* ---- cmds 50-64: the statuses (record +0x9B..+0xA4, +0xA7..+0xA9) and their effects on the models ------------- */

ORIG(0x0608C73C) void x014_cmd_none50(void)
{
}

/* cmds 51-60: unit, value: a status byte of the record set, its sound, the model's effect, the HUD, a pause */
static inline __attribute__((always_inline)) void status_cmd(s32 off, void (*snd)(s32), void (*fx)(u8 *, s32))
{
    s32 unit = cmd_word(), v = cmd_word();
    u8 *m = x014_side_of(unit);
    s3_unit_record(unit)[off] = v;
    snd(v);
    fx(m, v);
    x014_hud_swap(m);
    x014_pause();
}

ORIG(0x0608C740) void x014_cmd_status9B(void) { status_cmd(0x9B, x014_sound_up, x014_fx_none9B); }
ORIG(0x0608C7B0) void x014_cmd_status9C(void) { status_cmd(0x9C, x014_sound_up, x014_fx_none9C); }
ORIG(0x0608C820) void x014_cmd_status9D(void) { status_cmd(0x9D, x014_sound_sign, x014_fx_speed); }
ORIG(0x0608C890) void x014_cmd_status9E(void) { status_cmd(0x9E, x014_sound_updown, x014_fx_9E); }
ORIG(0x0608C900) void x014_cmd_status9F(void) { status_cmd(0x9F, x014_sound_updown, x014_fx_9F); }
ORIG(0x0608C970) void x014_cmd_statusA0(void) { status_cmd(0xA0, x014_sound_updown, x014_fx_noneA0); }
ORIG(0x0608C9E0) void x014_cmd_statusA1(void) { status_cmd(0xA1, x014_sound_updown, x014_fx_noneA1); }
ORIG(0x0608CA50) void x014_cmd_statusA2(void) { status_cmd(0xA2, x014_sound_updown, x014_fx_A2); }
ORIG(0x0608CAC0) void x014_cmd_statusA3(void) { status_cmd(0xA3, x014_sound_updown, x014_fx_A3); }
ORIG(0x0608CB30) void x014_cmd_statusA4(void) { status_cmd(0xA4, x014_sound_updown, x014_fx_A4); }

ORIG(0x0608CBA0) void x014_cmd_none61(void)
{
}

ORIG(0x0608CBA4) void x014_cmd_statusA7(void)      /* cmd 62 */
{
    s32 unit = cmd_word(), v = cmd_word();
    s3_unit_record(unit)[0xA7] = v;
}

/* cmd 63's model effect: the model kept in its pose (animation fx+0x10) */
ORIG(0x0608CBD4) void x014_fx_pose_step(u8 *fx, u8 *m)
{
    if (MEMS16(fx + 8) == 1 && MEM32(fx + 16) && !x014_anim_busy(m)) {
        x014_anim_speed(m, 0x20000);
        x014_anim_start(m, MEM32(fx + 16));
    }
}

/* cmd 63: unit, value: record +0xA8; the model poses (0x70, 0x50 or 0x40) */
ORIG(0x0608CC20) void x014_cmd_statusA8(void)
{
    s32 unit = cmd_word(), v = cmd_word(), anim = 0;
    u8 *m = x014_side_of(unit), *fx;
    s3_unit_record(unit)[0xA8] = v;
    if (v && m) {
        if (x014_anim_find(m, 0x70))
            anim = 0x70;
        else if (x014_anim_find(m, 0x50))
            anim = 0x50;
        else if (x014_anim_find(m, 0x40))
            anim = 0x40;
        x014_anim_play(m, anim);
        fx = x014_fx_attach(m, 0x0608CBD4);
        if (fx)
            MEM32(fx + 16) = anim;
    }
    x014_fx_A8(m, v);
    x014_hud_swap(m);
    x014_pause();
}

ORIG(0x0608CCE8) void x014_cmd_statusA9(void)      /* cmd 64 */
{
    s32 unit = cmd_word(), v = cmd_word();
    s3_unit_record(unit)[0xA9] = v;
}

/* a status's particles at the model's middle, every 10-22 frames (fx+0xE the frame count) */
static inline __attribute__((always_inline)) s32 fx_tick(u8 *fx)
{
    if (MEMS16(fx + 14) == 10 && !s1st_rand_below(4))
        MEM16(fx + 14) = 0;
    if (MEMS16(fx + 14) == 14 && !s1st_rand_below(3))
        MEM16(fx + 14) = 0;
    if (MEMS16(fx + 14) == 18 && !s1st_rand_below(2))
        MEM16(fx + 14) = 0;
    if (MEMS16(fx + 14) == 22)
        MEM16(fx + 14) = 0;
    return MEM16(fx + 14) == 0;
}

ORIG(0x0608CD18) void x014_fx_9E_step(u8 *fx, u8 *m)
{
    s32 v[3];
    if (MEMS16(fx + 8) != 1 || !fx_tick(fx))
        return;
    x014_model_pt(m, 9, (u8 *)v);
    v[1] -= MEMS32(m + 0x84) / 2;
    x014_rise_new(v);
}

ORIG(0x0608CDCC) void x014_fx_9E(u8 *m, s32 on)
{
    if (!m)
        return;
    if (on) {
        x014_fx_attach(m, 0x0608CD18);
        MEM32(m + 0x60) = 0;
    } else {
        x014_fx_end_all(m, 0x0608CD18);
        MEM32(m + 0x60) = 0x10000;
    }
}

ORIG(0x0608CE10) void x014_fx_A4_step(u8 *fx, u8 *m)
{
    s32 v[3];
    if (MEMS16(fx + 8) != 1 || !fx_tick(fx))
        return;
    x014_model_pt(m, 9, (u8 *)v);
    v[1] -= MEMS32(m + 0x84) / 2;
    x014_drop_new(v);
}

ORIG(0x0608CEC4) void x014_fx_A4(u8 *m, s32 on)
{
    if (!m)
        return;
    if (on) {
        MEM16(m + 0x118) = 0;
        MEM16(m + 0x116) = 0;
        x014_model_light(m, 0);
        x014_fx_attach(m, 0x0608CE10);
    } else {
        MEM16(m + 0x118) = -1;
        x014_model_light(m, -1);
        x014_fx_end_all(m, 0x0608CE10);
    }
}

ORIG(0x0608CF28) void x014_fx_9F_step(u8 *fx, u8 *m)
{
    s32 v[3];
    if (MEMS16(fx + 8) != 1)
        return;
    if (MEMS16(fx + 14) == 15)
        MEM16(fx + 14) = 0;
    if (MEM16(fx + 14))
        return;
    x014_model_pt(m, 9, (u8 *)v);
    v[1] -= MEMS32(m + 0x84) / 2;
    x014_dot_new(v);
}

ORIG(0x0608CF84) void x014_fx_9F(u8 *m, s32 on)
{
    if (!m)
        return;
    if (on)
        x014_fx_attach(m, 0x0608CF28);
    else
        x014_fx_end_all(m, 0x0608CF28);
}

/* 0x0608CFB4, 0x0608CFB8, 0x0608CFF4 and 0x0608CFF8: the statuses with no model effect */
ORIG(0x0608CFB4) void x014_fx_none9B(u8 *m, s32 on)
{
}

ORIG(0x0608CFB8) void x014_fx_none9C(u8 *m, s32 on)
{
}

/* +0x9D: the model's speed (+0x60, 16.16): 2 up, 0.5 down */
ORIG(0x0608CFBC) void x014_fx_speed(u8 *m, s32 v)
{
    if (!m)
        return;
    if (v > 0)
        MEM32(m + 0x60) = 0x20000;
    else if (v < 0)
        MEM32(m + 0x60) = 0x8000;
    else
        MEM32(m + 0x60) = 0x10000;
}

ORIG(0x0608CFF4) void x014_fx_noneA0(u8 *m, s32 on)
{
}

ORIG(0x0608CFF8) void x014_fx_noneA1(u8 *m, s32 on)
{
}

ORIG(0x0608CFFC) void x014_fx_A2_step(u8 *fx, u8 *m)
{
    if (MEMS16(fx + 8) == 1 && MEMS16(fx + 14) == 2) {
        MEM16(fx + 14) = 0;
        x014_anim_start(m, 32);
        m[0x100] = 1;
    }
}

ORIG(0x0608D034) void x014_fx_A2(u8 *m, s32 on)
{
    if (!m)
        return;
    if (on)
        x014_fx_attach(m, 0x0608CFFC);
    else
        x014_fx_end_all(m, 0x0608CFFC);
}

ORIG(0x0608D064) void x014_fx_A3(u8 *m, s32 on)
{
    s32 v = on ? 9 : -1;
    MEM16(m + 0x118) = v;
    x014_model_light(m, v);
}

ORIG(0x0608D090) void x014_fx_A8(u8 *m, s32 on)
{
    if (!m)
        return;
    if (on) {
        MEM16(m + 0x118) = 0;
        MEM16(m + 0x116) = 1;
        x014_model_light(m, 0);
        MEM32(m + 0x60) = 0x20000;
    } else {
        MEM16(m + 0x118) = -1;
        x014_model_light(m, -1);
        MEM32(m + 0x60) = 0x10000;
    }
}

/* ---- the statuses at the scene's start, EXP and gold, level-ups, the camera's geometry -------------------------- */

/* a model's status effects at the scene's start, from its record */
ORIG(0x0608D0E4) void x014_fx_start(u8 *m)
{
    u8 *r;
    s32 v;
    if (!m)
        return;
    r = s3_unit_record(MEMS16(m + 0x44));
    if ((v = (s8)r[0xA3]) != 0)
        x014_fx_A3(m, v);
    else if ((v = (s8)r[0xA8]) != 0)
        x014_fx_A8(m, v);
    if ((v = (s8)r[0x9D]) != 0 && !r[0xA8])
        x014_fx_speed(m, v);
    if ((v = (s8)r[0x9E]) != 0)
        x014_fx_9E(m, v);
    else if ((v = (s8)r[0xA4]) != 0)
        x014_fx_A4(m, v);
    else if ((v = (s8)r[0x9F]) != 0)
        x014_fx_9F(m, v);
    if (MEM16(0x0609D148) == 0)
        x014_fx_A2(m, (s8)r[0xA2]);
}

/* a level-up sparkle at a random height of the model. ENEMY_LEVELLING: an enemy's (a monster on side 1) are orange to red (the owner,
 * 12 Dec 2026, EL1), the game's own light blue for everyone else */
ORIG(0x0608D1A4) void x014_sparkle(u8 *m)
{
    s32 q[3], p[3];
    s32 h;
    if (!m)
        return;
    x014_model_mid(m, (u8 *)p);
    h = (MEMS32(m + 0x80) + MEMS32(m + 0x88)) / 2;
    h += s1st_rand16() * 4;
    s1st_15676();
    s1st_055BC(p[0], p[1] * 2, p[2]);
    s1st_09ADC((s16)s1st_rand16());
    s1st_09BCC(h, 0, 0, p);
    s1st_15650();
    q[0] = p[0];
    q[1] = 0;
    q[2] = p[2];
    {
#if OPT_ENEMY_LEVELLING
        u8 *e = x014_streak_new(q, p, MEMS16(m + 0x44) > 59 && s3_unit_record(MEMS16(m + 0x44))[0x97] ? 0x80FC : 0xF208, 0);
#else
        u8 *e = x014_streak_new(q, p, 0xF208, 0);
#endif
        if (e) {
            MEM16(e + 0x44) = 7;
            MEM16(e + 0x48) = 2;
        }
    }
}

/* the level-up's task: three sparkles a frame on the levelling model (*0x06099E78) */
ORIG(0x0608D270) void x014_sparkle_task(void)
{
    x014_sparkle((u8 *)MEM32(0x06099E78));
    x014_sparkle((u8 *)MEM32(0x06099E78));
    x014_sparkle((u8 *)MEM32(0x06099E78));
}

static inline __attribute__((always_inline)) u8 *exp_side(void)
{
    if (SIDE1 && MEMS16(SIDE0 + 0x44) > 60 && MEM8(0x0609D166))
        return SIDE1;
    return SIDE0;
}

/* cmd 9: EXP, gold (ENGINE_NOTES "EXP and gold"): X031 loaded for the level-up, gold to the game state (at most
 * 999,999), EXP to the left side's unit or, when a monster's counter hit, the right side's; the level-up; the
 * weapon skill (X031 export 1) */
ORIG(0x0608D2A0) void x014_cmd_exp(void)
{
    s32 exp = cmd_word(), gold = cmd_word();
    u8 *sk;
#if X014_MAP_AHEAD
    s32 ahead = 2, ahead_flag = 1;
#endif
    if (!SIDE0)
        return;
    x014_debug_load(1, 1);
    x014_C0118();
    x014_debug_load(1, 2);
    {
        s32 unit = MEMS16(SIDE0 + 0x44);
        if (unit <= 59 && MEM8(0x0609D166) && MEMS16(s3_unit_record(unit) + 0x82) <= 0)
            return;
    }
    s1st_frame_wait(1);
    s1st_queue_load(0x1DD, 0x0604C800);
#if X014_MAP_AHEAD
    /* (the read-ahead: started in the messages' waits unless a level-up is likely, which reads its animation and starts it itself;
     * likely = the EXP word's byte sum past 99, as x031_exp_check will see it) */
    ahead = (u8)(s3_unit_record(MEMS16(exp_side() + 0x44))[0x95] + (exp > 0 ? exp : 0)) > 99 ? 2 : 0;
    ahead_flag = (s32)&ahead | 1;
#endif
    x014_debug_load(1, 3);
    if (gold > 0) {
        u8 *gs;
        s32 g;
        x003_msg_arg_set(gold, 5);
#if X014_MAP_AHEAD
        x014_message(0x91D, ahead_flag);
#else
        x014_message(0x91D, 1);
#endif
        gs = GS;
        g = MEMS32(gs + 12) + gold;
        MEM32(gs + 12) = g;
        if (g > 999999)
            MEM32(gs + 12) = 999999;
    }
    x014_debug_load(1, 4);
    if (exp > 0) {
        u8 *r;
        x003_msg_arg_set(exp, 5);
#if X014_MAP_AHEAD
        x014_message(0x91C, ahead_flag);
#else
        x014_message(0x91C, 1);
#endif
        r = s3_unit_record(MEMS16(exp_side() + 0x44));
        r[0x95] = r[0x95] + exp;
    }
    x014_debug_load(1, 5);
    s1st_load_wait();
    x014_debug_load(1, 6);
    s1st_frame_wait(4);
    x014_debug_load(1, 7);
#if X014_MAP_AHEAD
    x014_levelup(MEMS16(exp_side() + 0x44) | ((ahead != 1) << 16));      /* (not yet started: a likely level-up, or no wait fired it) */
#else
    x014_levelup(MEMS16(exp_side() + 0x44));
#endif
    x014_debug_load(1, 8);
    sk = x031_skill(MEMS16(SIDE0 + 0x44));
    if (x002_flag(0x81) && sk) {
        s1st_debug_value(MEMS16(sk + 4), 18, 16);
        s1st_debug_print(0x0608D298, 10, 16);              /* "Skill" */
    }
    x014_debug_load(1, 9);
    if (sk && MEMS16(sk + 4)) {
        x003_msg_arg_set(MEMS16(sk + 4), 7);
        s1st_sound(0x257);
        x014_message(0x922, 0);
        x014_msg_wait();
    }
    x014_debug_load(1, 10);
}

/* a unit's level-up (X031 export 0 gives the gains {level, spell slot or -1, HP, MP, AT, DF, AGI}, or 0): only a
 * force member's is shown, with the model's level-up animation, a flash and sparkles */
ORIG(0x0608D4F4) s32 x014_levelup(s32 unit)
{
#if X014_MAP_AHEAD
    s32 early = (unit >> 16) & 1;                       /* cmd 9's call with a likely level-up: the read-ahead is started here */
#endif
#if OPT_ENEMY_LEVELLING || X014_MAP_AHEAD
    s16 *g, *p;
#else
    s16 *g = x031_level_up(unit), *p;
#endif
#if OPT_ENEMY_LEVELLING
    s32 snd = 0x106;
#endif
    u8 *r, *m;
    s32 anim, w, msg;
    u32 fx;
    s16 rgb[3];
#if X014_MAP_AHEAD
    unit &= 0xFFFF;
#endif
#if OPT_ENEMY_LEVELLING
    if (unit >= 0x100) {                                   /* ENEMY_LEVELLING (command 65): a monster, its gains the script's next words, X031's layout */
        unit -= 0x100;
        g = (s16 *)MEM32(0x0609D370);
        if (!x014_side_of(unit))
            return 0;
        r = s3_unit_record(unit);
        snd = r[0x97] ? 0x104 : 0x101;                     /* an enemy: Jingle 05; a story guest (side 0): Jingle 02 */
    } else {
        g = x031_level_up(unit);
#if X014_MAP_AHEAD
        if (!g || !x002_nibble(unit << 2)) {
            if (early)
                x014_map_try();
            return 0;
        }
        r = s3_unit_record(unit);
#else
        if (!g)
            return 0;
        r = s3_unit_record(unit);
        if (!x002_nibble(unit << 2))
            return 0;
#endif
    }
#elif X014_MAP_AHEAD
    g = x031_level_up(unit);
    if (!g || !x002_nibble(unit << 2)) {
        if (early)
            x014_map_try();
        return 0;
    }
    r = s3_unit_record(unit);
#else
    if (!g)
        return 0;
    r = s3_unit_record(unit);
    if (!x002_nibble(unit << 2))
        return 0;
#endif
    m = x014_side_of(unit);
    MEM32(0x06099E78) = (u32)m;
    while (MEM16(0x0609D264))
        s1st_frame_wait(1);
#if OPT_ENEMY_LEVELLING
    w = 0;
    if (snd != 0x106)
        x014_anim_wait(m);                                 /* a monster stands still (the owner, 12 Dec 2026): it has no level-up animation, the pick gave another of its own */
    else {
#endif
    anim = x014_anim_pick(m, 0x50, 0);
    x014_anim_wait(m);
    x014_anim_play(m, anim);
    x014_anim_speed(m, 0x10000);
    w = x014_event_first(m, anim, 0) - 10;
    if (w < 0)
        w = 0;
#if OPT_ENEMY_LEVELLING
    }
#endif
    if (m)
        m[0x100] = 1;
    if (m == SIDE0)
        x014_cam_path(MEM32(0x0609D250), 0x0608E744);
    else
        x014_cam_path(MEM32(0x0609D250), 0x0608E7D8);
    MEM8(0x0609D105) = 1;
    rgb[0] = -96;
    rgb[1] = -128;
    rgb[2] = -64;
    s1st_1417C(49, 30, rgb);
    s1st_frame_wait(w);
    fx = x014_orbit_start(m, 0);
    s1st_task_add(0x0608D270, 0x100);
    s1st_frame_wait(10);
    s1st_sound(0);
    s1st_frame_wait(1);
#if OPT_ENEMY_LEVELLING
    s1st_sound(snd);
#else
    s1st_sound(0x106);
#endif
    x014_hud_swap(x014_side_of(unit));
    x003_msg_arg_set(unit, 1);
    p = g;
    x003_msg_arg_set(*p++, 5);
    msg = 0x91F;
    x014_message(msg, 0);
    x014_msg_wait();
    s1st_frame_wait(20);
    if (*p != -1) {
#if OPT_SPELL_SLOTS
        /* the gains word's slot (X031 / X033: a personal one), through the accessor */
        if (SS_LV(unit, r, *p) > 1) {
            s1st_sound(0x257);
            x003_msg_arg_set(SS_ID(unit, r, *p), 4);
            x003_msg_arg_set(SS_LV(unit, r, *p), 5);
            x014_message(msg + 2, 0);                      /* 0x921: a spell's level */
        } else if (SS_ID(unit, r, *p)) {
            s1st_sound(0x257);
            x003_msg_arg_set(SS_ID(unit, r, *p), 4);
            x014_message(msg + 1, 0);                      /* 0x920: a new spell */
        }
#else
        u8 *s = r + *p * 2;
        if (s[0x25] > 1) {
            s1st_sound(0x257);
            x003_msg_arg_set(SPELL_UGETI(r, *p * 2 + 0x24), 4);
            x003_msg_arg_set(r[*p * 2 + 0x25], 5);
            x014_message(msg + 2, 0);                      /* 0x921: a spell's level */
        } else if (SPELL_UGETI(s, 0x24)) {
            s1st_sound(0x257);
            x003_msg_arg_set(SPELL_UGETI(r, *p * 2 + 0x24), 4);
            x014_message(msg + 1, 0);                      /* 0x920: a new spell */
        }
#endif
        x014_msg_wait();
    }
    if (g[2]) {
        s1st_sound(0x257);
        x003_msg_arg_set(g[2], 5);
        x014_message(0x924, 0);
        x014_msg_wait();
    }
    if (g[3]) {
        s1st_sound(0x257);
        x003_msg_arg_set(g[3], 5);
        x014_message(0x925, 0);
        x014_msg_wait();
    }
    if (g[4]) {
        s1st_sound(0x257);
        x003_msg_arg_set(g[4], 5);
        x014_message(0x926, 0);
        x014_msg_wait();
    }
    if (g[5]) {
        s1st_sound(0x257);
        x003_msg_arg_set(g[5], 5);
        x014_message(0x927, 0);
        x014_msg_wait();
    }
    if (g[6]) {
        s1st_sound(0x257);
        x003_msg_arg_set(g[6], 5);
        x014_message(0x928, 0);
        x014_msg_wait();
    }
    if (m)
        m[0x100] = 0;
    s1st_task_remove(0x0608D270);
    x014_orbit_end(fx);
#if X014_MAP_AHEAD
    if (early)
        x014_map_try();                                 /* (the level-up's own reads are done; its last fade and wait remain) */
#endif
    s1st_fade_in(49, 20);
    return s1st_frame_wait(20);
}

/* cmd 3: a unit's level-up (EXP set to 100) */
ORIG(0x0608D868) void x014_cmd_levelup(void)
{
    s32 unit = cmd_word();
    s1st_queue_load(0x1DD, 0x0604C800);
    s3_unit_record(unit)[0x95] = 100;
    s1st_load_wait();
    s1st_frame_wait(4);
    {
        u16 *cell = s1st_text_cell(10, 9);
        s1st_print_hex(s1st_to_bcd(unit), cell);
    }
    x014_levelup(unit);
}

/* a message's wait: 10 frames, then up to 30 until a button */
ORIG(0x0608D8F0) void x014_msg_wait(void)
{
    s16 i;
    for (i = 0; i < 10; i++)
        s1st_frame_wait(1);
    for (i = 0; i < 30; i++) {
        s1st_frame_wait(1);
        if (PAD_HELD & 0xF788)
            return;
    }
}

/* the pitch from a to b (16.16 vectors, in units of 32) */
ORIG(0x0608D940) s32 x014_pitch(s32 *a, s32 *b)
{
    s32 v[6], x, z;
    v[0] = a[0] / 32;
    v[1] = a[1] / 32;
    v[2] = a[2] / 32;
    v[3] = b[0] / 32;
    v[4] = b[1] / 32;
    v[5] = b[2] / 32;
    x = s1st_mulfx(v[0] - v[3], v[0] - v[3]);
    z = s1st_mulfx(v[2] - v[5], v[2] - v[5]);
    return (s16)s1st_atan(s1st_sqrtfx(x + z), v[1] - v[4]);
}

/* the heading from a to b */
ORIG(0x0608DA0C) s32 x014_heading(s32 *a, s32 *b)
{
    return (s16)s1st_atan(a[2] - b[2], a[0] - b[0]);
}

/* 0x0608DA2C, 0x0608DA9C and 0x0608DADC: three distance functions nothing calls */
ORIG(0x0608DA2C) s32 x014_dist3_4(s32 *a, s32 *b)
{
    s32 x = (a[0] - b[0]) >> 4, y = (a[1] - b[1]) >> 4, z = (a[2] - b[2]) >> 4;
    s32 xx = s1st_mulfx(x, x);
    s32 yy = s1st_mulfx(y, y);
    return s1st_sqrtfx((s1st_mulfx(z, z) + (yy + xx)) << 8);
}

ORIG(0x0608DA9C) s32 x014_dist3_int(s32 *a, s32 *b)
{
    s32 x = (s16)((a[0] - b[0]) >> 16), y = (s16)((a[1] - b[1]) >> 16), z = (s16)((a[2] - b[2]) >> 16);
    return s1st_isqrt(x * x + y * y + z * z) << 16;
}

ORIG(0x0608DADC) s32 x014_dist2_8(s32 *a, s32 *b)
{
    s32 x = (a[0] - b[0]) >> 8, z = (a[2] - b[2]) >> 8;
    s32 xx = s1st_mulfx(x, x);
    return s1st_sqrtfx(xx + s1st_mulfx(z, z)) << 8;
}

/* a model's camera point (mode 0 its base raised by its height, 1 its point 9 at that height, else point 9) into
 * out; returns its larger half size (0x0A0000 for none) */
ORIG(0x0608DB30) s32 x014_cam_point(u8 *m, s32 *out, s32 mode)
{
    s32 r = 0xA0000;
    out[0] = 0;
    out[1] = 0xFFF40000;
    out[2] = 0;
    if (m && m[0x105]) {
        if (mode == 0) {
            out[0] = MEMS32(m + 0x20);
            out[1] = MEMS32(m + 0x24) + MEMS32(m + 0x78) - MEMS32(m + 0x84) / 4;
            out[2] = MEMS32(m + 0x28);
        } else if (mode == 1) {
            x014_model_pt(m, 9, (u8 *)out);
            out[1] = MEMS32(m + 0x24) + MEMS32(m + 0x78);
        } else
            x014_model_pt(m, 9, (u8 *)out);
        r = MEMS32(m + 0x80) > MEMS32(m + 0x84) ? MEMS32(m + 0x80) : MEMS32(m + 0x84);
    }
    return r;
}

/* the force's side and the enemy's (*0x0609D13C: the acting unit is an enemy) */
ORIG(0x0608DBD8) u8 *x014_force_side(void)
{
    return MEM8(0x0609D13C) ? SIDE1 : SIDE0;
}

ORIG(0x0608DBF8) u8 *x014_enemy_side(void)
{
    return MEM8(0x0609D13C) ? SIDE0 : SIDE1;
}

/* the zoom for the scene's view angle (0x2AAA close, 0x2000 normal, 0x471C for a +0x10B model), the current one kept */
ORIG(0x0608DC18) s32 x014_zoom_for_view(void)
{
    s32 cur = MEMS32(0x060FFC68), z;
    s1st_CCF0(x014_close_view() ? 0x2AAA : 0x2000);
    z = MEMS32(0x060FFC68);
    if (SIDE0 && SIDE0[0x10B]) {
        s1st_CCF0(0x471C);
        z = MEMS32(0x060FFC68);
    }
    s1st_CC7C(cur);
    return z;
}

/* a close view: the acting model's range class 2, or 1 with a special, an action above 19 or animation 0x60 */
ORIG(0x0608DC84) s32 x014_close_view(void)
{
    s32 k = x014_range_class(SIDE0);
    if (k == 2)
        return 1;
    if (k != 1)
        return 0;
    return MEMS16(0x0609D142) > 19 || MEMS16(0x0609D160) != 0 || MEMS16(0x0609D148) == 0x60;
}

/* a camera angle for a mode: turned round (+0x8000) in mode 0, and in 2-4 when the acting unit is an enemy */
ORIG(0x0608DCD8) s32 x014_cam_angle(s32 mode, s32 a)
{
    s32 v = (s16)a;
    if (mode == 0 || ((mode == 2 || mode == 3 || mode == 4) && MEM8(0x0609D13C)))
        v = (s16)(v - 0x8000);
    return v;
}

/* ---- the camera: three camera records (0x0609D180, 0x0609D1E0, 0x0609D220), the current one *0x0609D250 ------- */

/* the scene's camera chosen: mode 1-3 picks one, else at random; event flags 0x148-0x14A, the pad's L/R/Z (debug)
 * and some models override; each record gets its path (close or far view, 0x0608EF78 for a +0x10B model) */
ORIG(0x0608DD08) void x014_cam_choose(s32 mode)
{
    s32 k;
    u16 pad;
    if (mode == 1)
        k = 0;
    else if (mode == 2)
        k = 1;
    else if (mode == 3)
        k = 2;
    else
        k = s1st_rand_below(3);
    if (x002_flag(0x148))
        k = 0;
    if (x002_flag(0x149))
        k = 1;
    if (x002_flag(0x14A))
        k = 2;
    pad = PAD_HELD;
    if (pad & 0x40)
        k = 0;
    if (pad & 0x20)
        k = 1;
    if (pad & 0x10)
        k = 2;
    if (MEMS16(SIDE0 + 0x46) == 0x20B5) {
        k = 0;
        MEM8(0x0609D105) = 1;
    }
    if (SIDE0[0x10F] || (SIDE1 && SIDE1[0x10F])) {
        k = 0;
        MEM8(0x0609D105) = 1;
    }
    if (MEMS16(SIDE0 + 0x44) == 57)
        k = 1;
    if (MEMS16(SIDE0 + 0x46) == 0x2077)
        k = 1;
    if (!x014_close_view()) {
        x014_cam_path(0x0609D180, 0x0608E950);
        x014_cam_path(0x0609D220, 0x0608EAC8);
        x014_cam_path(0x0609D1E0, 0x0608ECD0);
    } else {
        x014_cam_path(0x0609D180, 0x0608E86C);
        x014_cam_path(0x0609D220, 0x0608EAC8);
        x014_cam_path(0x0609D1E0, 0x0608EE78);
    }
    if (SIDE0 && SIDE0[0x10B]) {
        x014_cam_path(0x0609D180, 0x0608EF78);
        x014_cam_path(0x0609D220, 0x0608EF78);
        x014_cam_path(0x0609D1E0, 0x0608EF78);
    }
    if (k == 0)
        MEM32(0x0609D250) = 0x0609D180;
    else if (k == 1)
        MEM32(0x0609D250) = 0x0609D220;
    else
        MEM32(0x0609D250) = 0x0609D1E0;
    x014_cam_state_reset();
    MEM8(0x0609D1B0 + 20) = k;
    MEM8(0x0609D1B0 + 21) = k;
    MEM8(0x0609D1AE) = 1;
    MEM8(0x0609D24E) = 1;
    MEM8(0x0609D20E) = 1;
}

/* a camera record's path function set (+0x20), its counters reset */
ORIG(0x0608DEFC) void x014_cam_path(u32 c, u32 fn)
{
    MEM32(c + 0x20) = fn;
    MEM16(c + 0x28) = 0;
    MEM16(c + 0x2A) = 0;
    MEM16(c + 0x26) = 1;
    MEM16(c + 0x24) = -1;
}

/* a camera record's frame: a wait (+0x28) counted down, else its path function run and its step (+0x2A) counted */
ORIG(0x0608DF1C) void x014_cam_step(u8 *c)
{
    if (MEMS16(c + 0x28)) {
        MEM16(c + 0x28) = MEM16(c + 0x28) - 1;
        return;
    }
    if (MEM32(c + 0x20) && MEM16(c + 0x26)) {
        ((void (*)(u8 *))MEM32(c + 0x20))(c);
        MEM16(c + 0x2A) = MEM16(c + 0x2A) + 1;
    }
}

ORIG(0x0608DF5C) void x014_cam_reset(u32 *c)
{
    u32 i;
    for (i = 0; i < 12; i++)
        c[i] = 0;
    MEM16((u8 *)c + 36) = -1;
    MEM16((u8 *)c + 12) = 0;
    MEM16((u8 *)c + 14) = 0xEAAB;
    c[6] = 0x10000;
    c[5] = 0x800000;
    c[7] = 0x9999;
}

/* the camera moved towards its record's angles round a point by t (16.16): the pitch searched so the view stays
 * above the ground (*0x0609D4E4), then position and target eased by t to the computed ones (0x0609D4E0, 0x0609D4D0) */
ORIG(0x0608DFA4) void x014_cam_move(u32 at, s32 t)
{
    u8 *c = (u8 *)MEM32(0x0609D250);
    s32 yaw = MEMS16(c + 14), pitch = MEMS16(c + 12), step, i;
    s32 *p;
    if (MEM8(0x0609D1CB)) {
        yaw = (s16)(yaw - 0x8000);
        pitch = (s16)-pitch;
    }
    x014_fit_angles(pitch, yaw);
    x014_cam_fit(at);
    if (MEMS32(0x0609D4E4) >= (s32)0xFFFE0000) {
        step = pitch;
        for (i = 0; i < 10; i++) {
            step = (s16)(step / 2);
            if (MEMS32(0x0609D4E4) >= (s32)0xFFFE0000)
                pitch = (s16)(pitch - step);
            else
                pitch = (s16)(pitch + step);
            x014_fit_angles(pitch, yaw);
            x014_cam_fit(at);
        }
    }
    p = (s32 *)CAM_POS;
    for (i = 0; i < 3; i++) {
        s32 a = s1st_mulfx(t, ((s32 *)0x0609D4E0)[i]);
        p[i] = a + s1st_mulfx(p[i], 0x10000 - t);
    }
    p = (s32 *)CAM_TARGET;
    for (i = 0; i < 3; i++) {
        s32 a = s1st_mulfx(t, ((s32 *)0x0609D4D0)[i]);
        p[i] = a + s1st_mulfx(p[i], 0x10000 - t);
    }
    MEM16(0x06023A1C) = MEM16(MEM32(0x0609D250) + 16);
}

/* the camera aimed at a model's point (x014_cam_point's mode), eased with its last one unless *0x0609D1BE, at its
 * size times the record's distance (+0x1C; *0x0609D1B4 when set) */
ORIG(0x0608E114) void x014_cam_aim(u8 *m, s32 mode)
{
    s32 v[3];
    s32 r = x014_cam_point(m, v, mode);
    if (m) {
        if (!MEM8(0x0609D1BE) && (MEM32(m + 0xD8) || MEM32(m + 0xDC) || MEM32(m + 0xE0))) {
            s32 a = s1st_mulfx(v[0], 0x8000);
            v[0] = a + s1st_mulfx(MEMS32(m + 0xD8), 0x8000);
            a = s1st_mulfx(v[1], 0x3333);
            v[1] = a + s1st_mulfx(MEMS32(m + 0xDC), 0xCCCC);
            a = s1st_mulfx(v[2], 0x10000);
            v[2] = a + s1st_mulfx(MEMS32(m + 0xE0), 0);
        }
        MEM32(m + 0xD8) = v[0];
        MEM32(m + 0xDC) = v[1];
        MEM32(m + 0xE0) = v[2];
    }
    {
        s32 k = MEMS32(0x0609D1B4);
        if (k == -1)
            k = MEMS32(MEM32(0x0609D250) + 0x1C);
        x014_fit_add(v, s1st_mulfx(r, k));
    }
}

ORIG(0x0608E214) void x014_cam_aim1(u8 *m)
{
    x014_fit_clear();
    x014_cam_aim(m, 2);
}

/* the camera aimed between two models (the second at its base height when its animation is 0) */
ORIG(0x0608E234) void x014_cam_aim2(u8 *a, u8 *b)
{
    x014_fit_clear();
    x014_cam_aim(a, 2);
    if (b == 0 || MEM16(b + 0x66))
        x014_cam_aim(b, 2);
    else
        x014_cam_aim(b, 1);
}

/* the camera's frame: a debug switch (pad 1's L/R/Z, when nothing holds the camera), the three records' paths
 * run, the current record aimed (+0x12: 0 side 0, 1 side 1, 2 the force's, 3 the enemy's, 4 both, -1 fixed at its
 * own position and angles), and the shake (*0x0609D1BC: 1 small, 2 jolts, 3 fading by *0x0609D1B8) */
ORIG(0x0608E280) void x014_cam_update(void)
{
    s8 *req = (s8 *)0x0609D1C6;
    u8 *c, *m;
    s32 k, t;
    if (!MEM8(0x0609D105) && !(MEM8(0x0609D1AE) | MEM8(0x0609D24E) | MEM8(0x0609D20E))) {
        if (PAD_EDGE & 0x40)
            *req = 0;
        if (PAD_EDGE & 0x20)
            *req = 1;
        if (PAD_EDGE & 0x10)
            *req = 2;
        if ((PAD_EDGE & 0x70) && *req != -1 && req[-1] != *req) {
            req[-3] = 1;
            req[4] = 0;
            req[5] = 0;
        }
    }
    if (*req != -1 && req[-1] != *req) {
        if (*req == 0)
            MEM32(0x0609D250) = 0x0609D180;
        if (*req == 1)
            MEM32(0x0609D250) = 0x0609D220;
        if (*req == 2)
            MEM32(0x0609D250) = 0x0609D1E0;
        req[-1] = *req;
        *req = -1;
        if ((m = SIDE0) != 0) {
            MEM32(m + 0xE0) = 0;
            MEM32(m + 0xDC) = 0;
            MEM32(m + 0xD8) = 0;
        }
        if ((m = SIDE1) != 0) {
            MEM32(m + 0xE0) = 0;
            MEM32(m + 0xDC) = 0;
            MEM32(m + 0xD8) = 0;
        }
        req[-7] = 1;
    }
    x014_cam_step((u8 *)0x0609D180);
    x014_cam_step((u8 *)0x0609D220);
    x014_cam_step((u8 *)0x0609D1E0);
    MEM8(0x0609D1B0 + 16) = 0;
    MEM8(0x0609D1B0 + 17) = 0;
    MEM8(0x0609D1B0 + 18) = 0;
    c = (u8 *)MEM32(0x0609D250);
    k = MEMS16(c + 18);
    if (k == 0)
        x014_cam_aim1(SIDE0);
    else if (k == 1)
        x014_cam_aim1(SIDE1);
    else if (k == 2)
        x014_cam_aim1(x014_force_side());
    else if (k == 3)
        x014_cam_aim1(x014_enemy_side());
    else if (k == 4)
        x014_cam_aim2(SIDE0, SIDE1);
    if (MEMS16(c + 18) == -1) {
        s1st_15676();
        s1st_055BC(MEMS32(c), MEMS32(c + 4), MEMS32(c + 8));
        s1st_0D198(CAM_TARGET);
        s1st_09ADC(MEMS16(c + 14));
        s1st_09A64(MEMS16(c + 12));
        s1st_09BCC(0, 0, -MEMS32(c + 20), (s32 *)CAM_POS);
        s1st_15650();
        MEM16(0x06023A1C) = MEM16(c + 16);
    } else if (MEM8(0x0609D1BF)) {
        MEM8(0x0609D1BF) = 0;
        x014_cam_move(0, 0x10000);
    } else {
        t = MEMS32(0x0609D1B0);
        if (t == -1)
            t = MEMS32(MEM32(0x0609D250) + 24);
        x014_cam_move(0, t);
    }
    k = MEMS16(0x0609D1BC);
    if (k == 1) {
        s32 *p = (s32 *)CAM_POS;
        p[0] += (s1st_rand16() - 0x8000) * 3;
        p[1] -= s1st_rand16() * 3;
        p[2] += (s1st_rand16() - 0x8000) * 3;
    } else if (k == 2) {
        s32 a, b, x, y, z;
        s32 *p;
        a = s1st_rand_below(2);
        b = s1st_rand_below(2);
        x = ((a - b) * 0x10000) >> 3;
        a = s1st_rand_below(2);
        b = s1st_rand_below(2);
        y = ((a - b) * 0x10000) >> 2;
        a = s1st_rand_below(2);
        b = s1st_rand_below(2);
        z = ((a - b) * 0x10000) >> 3;
        p = (s32 *)CAM_POS;
        p[0] += x >> 1;
        p[1] += y >> 1;
        p[2] += z >> 1;
        p = (s32 *)CAM_TARGET;
        p[0] += x;
        p[1] += y;
        p[2] += z;
    } else if (k == 3) {
        s32 *p = (s32 *)CAM_POS;
        s32 amp = MEMS32(0x0609D1B8);
        p[0] += s1st_mulfx(s1st_rand16() - 0x8000, amp);
        amp = MEMS32(0x0609D1B8);
        p[1] += s1st_mulfx(s1st_rand16() - 0x8000, amp);
        amp = MEMS32(0x0609D1B8);
        p[2] += s1st_mulfx(s1st_rand16() - 0x8000, amp);
        if (p[1] > (s32)0xFFFF0000)
            p[1] = 0xFFFF0000;
        MEM32(0x0609D1B8) = s1st_mulfx(MEMS32(0x0609D1B8), 0xE666);
    }
}

/* ---- the camera paths: run by x014_cam_step with the record; +0x26 the path's state, +0x2A its frame count, +0x12
 * what is aimed at, +0x0C pitch, +0x0E heading, +0x14 distance, +0x18 the easing rate, +0x1C the distance factor -- */

ORIG(0x0608E690) void x014_cam_state_reset(void)
{
    u32 i;
    for (i = 0; i < 7; i++)
        ((u32 *)0x0609D1B0)[i] = 0;
    MEM32(0x0609D1B0) = -1;
    MEM32(0x0609D1B4) = -1;
    MEM8(0x0609D1B0 + 22) = -1;
}

/* the scene's camera set up: the three records reset, the first current, aimed at side 0 */
ORIG(0x0608E6B8) void x014_cam_init(void)
{
    x014_cam_state_reset();
    x014_cam_reset((u32 *)0x0609D180);
    x014_cam_reset((u32 *)0x0609D220);
    x014_cam_reset((u32 *)0x0609D1E0);
    MEM32(0x0609D250) = 0x0609D180;
    MEM16(0x06023A1C) = 0;
    MEM32(CAM_TARGET) = 0;
    MEM32(CAM_TARGET + 4) = 0;
    MEM32(CAM_TARGET + 8) = 0;
    MEM32(CAM_POS) = 0;
    MEM32(CAM_POS + 4) = 0;
    MEM32(CAM_POS + 8) = 0xA0000;
    x014_fit_clear();
    x014_cam_aim1(SIDE0);
}

/* a level-up's camera on side 0 / 1: circling, bobbing in and out */
static inline __attribute__((always_inline)) void cam_levelup(u8 *c, s32 side)
{
    if (MEMS16(c + 38) != 1)
        return;
    MEM16(c + 18) = side;
    MEM16(c + 12) = 0x400 + s1st_mulfx(s1st_sin((s16)(MEMS16(c + 42) * 0x140)), 0x800);
    MEM16(c + 14) = MEM16(c + 14) + 0x1C0;
    MEM32(c + 28) = 0xB333 + s1st_mulfx(s1st_sin((s16)(MEMS16(c + 42) * 0xC0)), 0x1999);
    MEM32(c + 24) = 0x1999;
}

ORIG(0x0608E744) void x014_campath_levelup0(u8 *c)
{
    cam_levelup(c, 0);
}

ORIG(0x0608E7D8) void x014_campath_levelup1(u8 *c)
{
    cam_levelup(c, 1);
}

static inline __attribute__((always_inline)) s32 cam_dir(void)
{
    return MEM8(0x0609D13C) ? -1 : 1;
}

/* the close view's first camera: swings round the acting unit for 24 frames, then shows both */
ORIG(0x0608E86C) void x014_campath_close1(u8 *c)
{
    s32 dir = cam_dir();
    s32 st = MEMS16(c + 38);
    if (st == 1) {
        MEM16(c + 18) = 0;
        MEM16(c + 12) = 0xA00;
        MEM16(c + 14) = (s16)x014_cam_angle(MEMS16(c + 18), 0x1555) * dir;
        MEM32(c + 28) = 0x9999;
        MEM32(c + 24) = 0x10000;
        MEM16(c + 42) = 0;
    } else if (st == 2) {
        MEM16(c + 14) = MEM16(c + 14) - dir * 0x580;
        MEM32(c + 24) = 0x1999;
        if (MEMS16(c + 42) != 24)
            return;
    } else if (st == 3) {
        MEM16(c + 18) = 4;
        MEM16(c + 12) = 0xA00;
        MEM16(c + 14) = dir * 0x1400;
        MEM16(c + 38) = 99;
        c[46] = 0;
        return;
    } else {
        MEM16(c + 18) = 4;
        MEM32(c + 28) = 0x9999;
        MEM32(c + 24) = 0x1999;
        return;
    }
    MEM16(c + 38) = MEM16(c + 38) + 1;
}

/* the far view's first camera: behind the acting unit, swinging for 24 frames, then both sides from the side */
ORIG(0x0608E950) void x014_campath_far1(u8 *c)
{
    s32 v0[3], v1[3];
    s32 dir = cam_dir(), head, st;
    x014_cam_point(SIDE0, v0, 2);
    x014_cam_point(SIDE1, v1, 2);
    head = (s16)s1st_atan(v1[2] - v0[2], 0x140000);
    st = MEMS16(c + 38);
    if (st == 1) {
        MEM16(c + 18) = 0;
        MEM16(c + 12) = 0;
        MEM16(c + 14) = x014_cam_angle(MEMS16(c + 18), MEM8(0x0609D13C) ? -0x4000 : 0x1555);
        MEM32(c + 28) = 0xB333;
        MEM32(c + 24) = 0x10000;
        MEM16(c + 42) = 0;
    } else if (st == 2) {
        MEM16(c + 14) = MEM16(c + 14) - dir * 0x580;
        MEM32(c + 24) = 0x1999;
        if (MEMS16(c + 42) != 24)
            return;
    } else if (st == 3) {
        MEM16(c + 18) = 4;
        MEM16(c + 12) = (s16)x014_pitch(v0, v1) / 2 * dir;
        MEM16(c + 14) = x014_cam_angle(MEMS16(c + 18), head);
        MEM16(c + 42) = 0;
        MEM16(c + 38) = MEM16(c + 38) + 1;
        c[46] = 0;
        return;
    } else if (st == 4) {
        MEM16(c + 18) = 4;
        MEM32(c + 28) = 0xB333;
        MEM32(c + 24) = 0x1999;
        if (MEMS16(c + 42) == 30)
            MEM16(c + 38) = 99;
        return;
    } else {
        MEM16(c + 18) = 4;
        MEM32(c + 28) = 0xB333;
        MEM32(c + 24) = 0x4CCC;
        return;
    }
    MEM16(c + 38) = MEM16(c + 38) + 1;
}

/* the second camera (both views): low behind the acting unit, rising; the hit (*0x0609D1C2) and its end (*0x0609D1C1)
 * jump to states 98 and 50 */
ORIG(0x0608EAC8) void x014_campath_2(u8 *c)
{
    s32 v0[3], v1[3];
    s32 dir = cam_dir(), a, st;
    x014_cam_point(SIDE0, v0, 2);
    x014_cam_point(SIDE1, v1, 2);
    a = (s16)(dir * -6371);
    if (MEM8(0x0609D1C2))
        MEM16(c + 38) = 98;
    if (MEM8(0x0609D1C1)) {
        MEM16(c + 42) = 0;
        MEM16(c + 38) = 50;
    }
    st = MEMS16(c + 38);
    if (st == 1) {
        MEM16(c + 18) = 0;
        MEM16(c + 12) = 0xC200;
        MEM16(c + 14) = (s16)x014_cam_angle(MEMS16(c + 18), -0x8000) * dir;
        MEM32(c + 28) = 0x9999;
        MEM32(c + 24) = 0x10000;
        MEM16(c + 42) = 0;
        MEM16(c + 38) = MEM16(c + 38) + 1;
    } else if (st == 2) {
        MEM16(c + 12) = MEM16(c + 12) + 0x240;
        MEM16(c + 14) = MEM16(c + 14) - dir * 0x480;
        MEM32(c + 24) = 0x1999;
        if (MEMS16(c + 42) == 30)
            MEM16(c + 38) = MEM16(c + 38) + 1;
    } else if (st == 3) {
        MEM16(c + 12) = (s16)x014_pitch(v0, v1) / 2;
        MEM16(c + 42) = 0;
        MEM16(c + 38) = MEM16(c + 38) + 1;
        c[46] = 0;
    } else if (st == 4) {
        MEM16(c + 18) = 0;
        MEM16(c + 14) = x014_cam_angle(0, a);
        MEM32(c + 28) = 0x9999;
        MEM32(c + 24) = 0x1999;
        if (MEMS16(c + 42) == 30)
            MEM16(c + 38) = 99;
    } else if (st == 50) {
        MEM16(c + 18) = 4;
        MEM16(c + 14) = x014_cam_angle(0, a);
        MEM32(c + 28) = 0xCCCC;
        MEM32(c + 24) = 0x3333;
        if (MEMS16(c + 42) == 30) {
            MEM16(c + 42) = 0;
            MEM16(c + 38) = 99;
        }
    } else if (st == 98) {
        MEM16(c + 18) = 4;
        MEM16(c + 14) = x014_cam_angle(0, a);
        MEM32(c + 28) = 0xCCCC;
        MEM32(c + 24) = 0x3333;
    } else if (st == 99) {
        MEM16(c + 18) = 0;
        MEM16(c + 14) = x014_cam_angle(0, a);
        MEM32(c + 28) = 0x9999;
        MEM32(c + 24) = 0x3333;
    }
}

/* the far view's third camera: from above between the two, closing in over 30 frames */
ORIG(0x0608ECD0) void x014_campath_far3(u8 *c)
{
    s32 v0[3], v1[3];
    s32 dir = cam_dir(), dz, st;
    x014_cam_point(SIDE0, v0, 0);
    x014_cam_point(SIDE1, v1, 0);
    dz = v0[2] - v1[2];
    if (dz < 0)
        dz = v1[2] - v0[2];
    x014_cam_point(SIDE0, v0, 2);
    x014_cam_point(SIDE1, v1, 2);
    st = MEMS16(c + 38);
    if (st == 1) {
        MEM16(c + 18) = -1;
        MEM16(c + 12) = 0xC200;
        MEM16(c + 14) = (s16)x014_cam_angle(MEMS16(c + 18), 0x4000) * dir;
        MEM32(c + 20) = 0x1F40000;
        MEM16(c + 42) = 0;
        MEM16(c + 38) = MEM16(c + 38) + 1;
        MEM32(c) = (v0[0] + v1[0]) / 2;
        MEM32(c + 4) = (v0[1] + v1[1]) / 2;
        MEM32(c + 8) = (v0[2] + v1[2]) / 2;
    } else if (st == 2) {
        MEM16(c + 12) = MEM16(c + 12) + 0x100;
        MEM32(c + 20) = MEMS32(c + 20) - (0x1C20000 - dz) / 30;
        if (MEMS16(c + 42) == 30)
            MEM16(c + 38) = MEM16(c + 38) + 1;
    } else if (st == 3) {
        MEM16(c + 18) = 4;
        MEM16(c + 12) = 0xF000;
        MEM16(c + 14) = x014_cam_angle(MEMS16(c + 18), MEM8(0x0609D13C) ? 0x6AAA : 0x1555);
        MEM32(c + 24) = 0x1999;
        MEM16(c + 38) = 99;
        c[46] = 0;
    } else {
        MEM16(c + 18) = 4;
        MEM32(c + 28) = 0xB333;
        MEM32(c + 24) = 0x2666;
    }
}

/* the close view's third camera: from the force's side, pulling back */
ORIG(0x0608EE78) void x014_campath_close3(u8 *c)
{
    s32 st = MEMS16(c + 38);
    if (st == 1) {
        MEM16(c + 18) = -1;
        MEM16(c + 12) = 0x400;
        MEM16(c + 14) = MEM8(0x0609D13C) ? 0x8000 : 0;
        MEM32(c + 20) = 0xFCE00000;
        MEM16(c + 42) = 0;
        MEM16(c + 38) = MEM16(c + 38) + 1;
        x014_cam_point(MEM8(0x0609D13C) ? SIDE1 : SIDE0, (s32 *)c, 2);
    } else if (st == 2) {
        MEM16(c + 14) = MEM16(c + 14) - 0x400;
        MEM32(c + 20) = MEMS32(c + 20) + 0x1E0000;
        if (MEMS16(c + 42) == 24)
            MEM16(c + 38) = MEM16(c + 38) + 1;
    } else if (st == 3) {
        MEM16(c + 18) = 4;
        MEM16(c + 12) = 0xFC00;
        MEM16(c + 14) = x014_cam_angle(MEMS16(c + 18), 0x71C);
        MEM32(c + 28) = 0xB333;
        MEM32(c + 24) = 0x3333;
        MEM16(c + 38) = 99;
        c[46] = 0;
    } else {
        MEM16(c + 18) = 4;
        MEM32(c + 28) = 0xB333;
        MEM32(c + 24) = 0x3333;
    }
}

/* the camera for a +0x10B model (all three records): side 1's +0x103 cleared */
ORIG(0x0608EF78) void x014_campath_big(u8 *c)
{
    s32 v0[3], v1[3];
    s32 st;
    if (SIDE1)
        SIDE1[0x103] = 0;
    x014_cam_point(SIDE0, v0, 2);
    x014_cam_point(SIDE1, v1, 2);
    st = MEMS16(c + 38);
    if (st == 1) {
        MEM16(c + 18) = 0;
        MEM16(c + 12) = 0;
        MEM16(c + 14) = x014_cam_angle(MEMS16(c + 18), -0x4000);
        MEM32(c + 28) = 0xB333;
        MEM32(c + 24) = 0x10000;
        MEM16(c + 42) = 0;
        MEM16(c + 38) = MEM16(c + 38) + 1;
    } else if (st == 2) {
        MEM16(c + 18) = 4;
        MEM16(c + 12) = 0x1800;
        MEM16(c + 14) = x014_cam_angle(MEMS16(c + 18), 0x71C);
        MEM32(c + 24) = 0x1999;
        MEM32(c + 28) = 0xE666;
        if (MEMS16(c + 42) == 60)
            MEM16(c + 38) = MEM16(c + 38) + 1;
    } else if (st == 3) {
        MEM16(c + 38) = 99;
        c[46] = 0;
    } else {
        MEM16(c + 18) = 4;
        MEM32(c + 28) = 0xCCCC;
        MEM32(c + 24) = 0x3333;
    }
}

/* ---- the stage (the 3D ground) and the background picture -------------------------------------------------------- */

/* a part of a file queued, unless the file is -1 (the arguments passed on as they came) */
ORIG(0x0608F078) s32 x014_load_part(s32 file, u32 addr, u32 offset, u32 bytes)
{
    if (file == -1)
        return -1;
    return s1st_load_part(file, addr, offset, bytes);
}

/* a stage's polygons fixed up for its texture slots: textured ones (+1 bit 2) get the stage's first slot (+0) + 1
 * added to their texture (+2), gouraud ones ((+4 & 0x38) == 8) their colour table (+6) x 4 + the stage's base (+2) */
ORIG(0x0608F098) void x014_stage_fix(u8 *st)
{
    s32 i;
    u8 *e = (u8 *)MEM32(st + 16);
    for (i = 0; i < MEMS16(st + 4); i++, e += 20) {
        u32 j;
        u8 *p = (u8 *)MEM32(e + 16);
        for (j = 0; j < MEM32(e + 12); j++, p += 12) {
            if (p[1] & 4)
                MEM16(p + 2) = MEM16(p + 2) + (MEMS16(st) + 1);
            if ((MEM16(p + 4) & 0x38) == 8)
                MEM16(p + 6) = MEM16(st + 2) + MEM16(p + 6) * 4;
        }
    }
}

/* every polygon of a stage flagged (+1 bit 3) */
ORIG(0x0608F124) void x014_stage_flag(u8 *st)
{
    s32 i;
    u8 *e = (u8 *)MEM32(st + 16);
    for (i = 0; i < MEMS16(st + 4); i++, e += 20) {
        u32 j;
        u8 *p = (u8 *)MEM32(e + 16) + 1;
        for (j = 0; j < MEM32(e + 12); j++, p += 12)
            *p |= 8;
    }
}

/* the two stages' polygons flagged (unless *0x0609D0BC / *0x0609D165) */
ORIG(0x0608F160) void x014_stages_flag(void)
{
    if (!MEM8(0x0609D0BC))
        x014_stage_flag((u8 *)MEM32(0x06099E44));
    if (MEM32(0x06099E44) != MEM32(0x06099E48) && !MEM8(0x0609D165))
        x014_stage_flag((u8 *)MEM32(0x06099E48));
}

ORIG(0x0608F1A8) void x014_set_D2B8(s32 v)
{
    MEM16(0x0609D2B8) = v;
}

/* the background picture (256 colours at src, 0x200 bytes of palette, then 0x8000 pixels) doubled into buf and
 * copied to VDP2 RAM: 1 the first bank, 2 the second bottom-up (colours - 128, 0 kept), 3 both */
ORIG(0x0608F1B4) void x014_backdrop(u8 *src, u8 *buf, s32 mode)
{
    u32 a = 0x25E00000, b = 0x25E20000;
    u8 *s = src + 0x200;
    s32 i;
    if (mode == 1) {
        s1st_145B4((u32)src, 0x400, 0x80);
        for (i = 0; i < 0x8000; i++)
            buf[i * 2 + 1] = buf[i * 2] = s[i];
        for (i = 0; i < 128; i++, buf += 0x200, a += 0x200)
            s1st_16ED4(buf, a, 0x200);
    } else if (mode == 2) {
        s1st_145B4((u32)src, 0x480, 0x80);
        for (i = 0; i < 0x8000; i++) {
            u8 c = s[i];
            if (c)
                c -= 0x80;
            buf[i * 2 + 1] = buf[i * 2] = c;
        }
        for (i = 0; i < 128; i++, buf += 0x200) {
            b -= 0x200;
            s1st_16ED4(buf, b, 0x200);
        }
    } else if (mode == 3) {
        s1st_145B4((u32)src, 0x400, 0x100);
        for (i = 0; i < 0x8000; i++)
            buf[i * 2 + 1] = buf[i * 2] = s[i];
        for (i = 0; i < 128; i++, buf += 0x200, a += 0x200) {
            b -= 0x200;
            s1st_16ED4(buf, b, 0x200);
            s1st_16ED4(buf, a, 0x200);
        }
    }
}

/* a stage file's offsets made addresses, its parts' sizes worked out (at most 256), its polygons fixed up */
ORIG(0x0608F308) void x014_stage_setup(u8 *st, s32 *f)
{
    s32 n = 0;
    s32 *e;
    f[0] += (s32)f;
    MEM32(st + 12) = f[0];
    f[1] += (s32)f;
    MEM32(st + 16) = f[1];
    for (e = (s32 *)f[1]; e[0] != -1; e += 5, n++) {
        e[0] += (s32)f;
        e[2] += (s32)f;
        e[4] += (s32)f;
        if ((u32)(n << 2) > 0x3FF)
            s1st_debug_print(0x0608F2E4, 2, 2);            /* "!!! Worning !!! Stage Size Work Over" */
        else
            MEM32(MEM32(st + 24) + n * 16 + 12) = s1st_mulfx(x014_bound_sphere(e, MEM32(st + 24) + n * 16), 0x20000);
    }
    MEM16(st + 4) = n;
    x014_stage_fix(st);
}

/* a stage's textures: their slot records (from the stage's first slot + 1, the address in VDP1 RAM / 8 added),
 * the pictures decompressed to dst and copied to VDP1 RAM at the stage's address (+20) */
ORIG(0x0608F3CC) void x014_stage_textures(u8 *st, s32 *t, u32 dst)
{
    s32 first, i;
    u32 addr;
    u16 *p;
    if (t[1] == 0)
        return;
    first = MEMS16(st);
    addr = MEM32(st + 20);
    p = (u16 *)((u8 *)t + t[0]);
    for (i = 1; i < t[1] + 1; i++, p += 4) {
        s32 k = first + i;
        u16 *e = (u16 *)(MEM32(0x06021924) + k * 8);
        e[0] = p[0];
        e[1] = p[1];
        e[2] = p[2] + ((s32)addr >> 3);
        e[3] = p[3];
        ((u16 *)MEM32(0x06021920))[k] = e[2];
    }
    s1st_decompress((u32)p, dst);
    s1st_dma_copy(addr, dst, t[2]);
}

/* the two stage files queued (the second unless it's the first) */
ORIG(0x0608F48C) void x014_stage_queue(s32 a, s32 b)
{
    if (a != -1)
        s1st_queue_load(a, 0);
    if (b != -1 && a != b)
        s1st_queue_load(b, 0);
}

/* the two sides' stage files (a, b; one stage when equal) set loading: stage records 0x0609D280 and +28 */
ORIG(0x0608F4C0) void x014_stages_load(s32 a, s32 b)
{
    MEM32(0x06099E44) = 0x0609D280;
    MEM32(0x06099E48) = a == b ? 0x0609D280 : 0x0609D280 + 28;
    if (MEM8(0x0609D0BC) || MEM8(0x0609D165))
        x014_floor_free();
    MEM8(0x0609D0BC) = x014_stage_kind(a);
    MEM8(0x0609D165) = x014_stage_kind(b);
    MEM32(0x0609CF2C) = a;
    MEM32(0x0609CF30) = b;
    MEM16(0x0609D264) = 1;
    x014_stages_step();
}

/* the stages' loading, a step a frame (*0x0609D264): side 0's stage, side 1's, the palette, done */
ORIG(0x0608F560) void x014_stages_step(void)
{
    s32 st = MEMS16(0x0609D264);
    if (st == 0)
        return;
    if (st == 1) {
        MEM8(0x0609D0E0 + 34) = 1;
        MEM8(0x0609D0E0 + 27) = 1;
        s1st_DEC0(0x100000);
        x014_stage_load((u8 *)MEM32(0x06099E44), 0, MEM32(0x0609CF2C), MEM32(0x0609D0C8),
                        MEM32(0x0609CF2C) == MEM32(0x0609CF30) ? 3 : 1);
        MEM16(0x0609D264) = MEM16(0x0609D264) + 1;
    } else if (st == 2 && MEM16(0x0609D262) == 0) {
        if (MEM32(0x0609CF2C) != MEM32(0x0609CF30))
            x014_stage_load((u8 *)MEM32(0x06099E48), 1, MEM32(0x0609CF30), MEM32(0x0609D0C0), 2);
        MEM16(0x0609D264) = MEM16(0x0609D264) + 1;
    } else if (MEMS16(0x0609D264) == 3 && MEM16(0x0609D262) == 0) {
        if (MEM8(0x0609D0BC) || MEM8(0x0609D165))
            x014_floor_init();
        s1st_dma_copy(MEM32(0x0609A250), 0x25F00800, 0x200);
        s1st_C90C();
        MEM8(0x0609D0E0 + 34) = 0;
        MEM8(0x0609D0E0 + 27) = 0;
        MEM16(0x0609D264) = MEM16(0x0609D264) + 1;
    } else if (MEMS16(0x0609D264) == 4) {
        s1st_DEC0(0x10);
        MEM16(0x0609D264) = 0;
    }
    x014_stage_step();
}

/* a stage's load started (side 0 at texture slot 500 with work 0x06083F00 and file buffer 0x06080000, side 1 at
 * 550 / 0x06087F00 / 0x06084000), unless the file is -1 or one is loading */
ORIG(0x0608F6AC) void x014_stage_load(u8 *st, s32 side, s32 file, u32 vdp1, s32 backdrop)
{
    if (file == -1 || MEM16(0x0609D262))
        return;
    s1st_queue_load(file, 0);
    MEM32(st + 20) = vdp1;
    if (side == 0) {
        MEM16(st) = 500;
        MEM32(st + 24) = 0x06083F00;
        MEM32(0x0609CF38) = 0x06080000;
    } else {
        MEM16(st) = 550;
        MEM32(st + 24) = 0x06087F00;
        MEM32(0x0609CF38) = 0x06084000;
    }
    MEM32(0x0609CF34) = (u32)st;
    MEM32(0x0609CF3C) = file;
    MEM16(0x0609CF40) = backdrop;
    MEM16(0x0609D262) = 1;
    x014_stage_step();
}

/* a stage file's parts, a step a frame (*0x0609D262): its directory (0x800 bytes), the backdrop and the stage, the
 * backdrop drawn and the textures read, the stage set up, its textures */
ORIG(0x0608F754) void x014_stage_step(void)
{
    u8 *st = (u8 *)MEM32(0x0609CF34);
    s32 file = MEM32(0x0609CF3C);
    s32 s = MEMS16(0x0609D262), i;
    if (s == 0)
        return;
    if (s == 1) {
        u32 buf = MEM32(0x0609CF38);
        MEM32(0x06099E80) = buf;
        MEM32(0x06099E88) = 0x060A0000;
        MEM32(0x06099E8C) = buf;
        MEM32(0x06099E84) = 0x060A0000;
        MEM16(0x06099E90) = x014_load_part(file, buf, 0, 0x800);
        MEM16(0x0609D262) = MEM16(0x0609D262) + 1;
    } else if (s == 2 && !s1st_121B8(MEMS16(0x06099E90))) {
        u32 *d = (u32 *)MEM32(0x06099E80), *o = (u32 *)0x0609D2C0;
        for (i = 0; i < 3; i++, d += 4, o += 4) {
            o[0] = d[0];
            o[1] = d[1];
            o[2] = d[2];
        }
        MEM16(0x06099E94) = x014_load_part(file, MEM32(0x06099E88), MEM32(0x0609D2C0), MEM32(0x0609D2C8));
        MEM16(0x06099E96) = x014_load_part(file, MEM32(0x06099E8C), MEM32(0x0609D2D0), MEM32(0x0609D2D8));
        MEM16(0x0609D262) = MEM16(0x0609D262) + 1;
    } else if (MEMS16(0x0609D262) == 3 && !s1st_121B8(MEMS16(0x06099E94))) {
        x014_backdrop((u8 *)MEM32(0x06099E88), (u8 *)0x00290000, MEMS16(0x0609CF40));
        MEM16(0x06099E92) = x014_load_part(file, MEM32(0x06099E84), MEM32(0x0609D2E0), MEM32(0x0609D2E8));
        MEM16(0x0609D262) = MEM16(0x0609D262) + 1;
    } else if (MEMS16(0x0609D262) == 4 && !s1st_121B8(MEMS16(0x06099E96))) {
        x014_stage_setup(st, (s32 *)MEM32(0x06099E8C));
        MEM16(0x0609D262) = MEM16(0x0609D262) + 1;
    } else if (MEMS16(0x0609D262) == 5 && !s1st_121B8(MEMS16(0x06099E92))) {
        x014_stage_textures(st, (s32 *)MEM32(0x06099E84), 0x290000);
        MEM16(0x0609D262) = 0;
    }
}

/* the ground's far plane drawn */
ORIG(0x0608F8F4) void x014_ground_plane(void)
{
    s1st_CC60(0x06023A60);
    s1st_09B54(-0x8000);
    s1st_09A64(0x4000);
    s1st_055BC(0xFF000000, 0xFF000000, 0);
    s1st_156F0(0x10000, 0x20000, 0x10000);
    s1st_09D18(0);
    s1st_09D28();
    s1st_09D50();
}

/* a stage's parts drawn: each placed and clipped (unless the debug viewer's pad 1 Z), and culled against the near
 * side's height (unless pad 2 Z); the polygons and vertices drawn counted for the debug display */
ORIG(0x0608F970) void x014_stage_draw(u8 *st, s32 dist, s32 side)
{
    s32 v[3], w[3];
    u8 *ents;
    s32 sum_a = 0, sum_b = 0, cull = 1, clip = 1, h1 = 0, h2 = 0, h;
    s16 *p;
    if (!st)
        return;
    ents = (u8 *)MEM32(st + 16);
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    if (MEMS32(0x0609D348) > 0)
        h1 = MEMS32(0x0609D348) / 2;
    if (MEMS32(0x0609D278) > 0)
        h2 = MEMS32(0x0609D278) / 2;
    h = h1 > h2 ? h2 : h1;
    h = s1st_mulfx(h, 0xCCCC);
    w[2] = h;
    if (MEM8(0x0609D164) && (PAD2_HELD & 0x800))
        cull = 0;
    if (MEM8(0x0609D164) && (PAD_HELD & 0x4000))
        clip = 0;
    for (p = (s16 *)MEM32(st + 12); p[0] != -1; p += 16) {
        u8 *r = (u8 *)MEM32(st + 24) + p[0] * 16;
        s1st_15620();
        s1st_055BC(((s32 *)p)[2], ((s32 *)p)[3], ((s32 *)p)[4]);
        if (p[3])
            s1st_09B54(p[3]);
        s1st_09ADC(p[2]);
        if (p[1])
            s1st_09A64(p[1]);
        s1st_156F0(((s32 *)p)[5], ((s32 *)p)[6], ((s32 *)p)[7]);
        if (!clip || s1st_C91C((u32)r, MEM32(r + 12)) >= 0) {
            if (cull) {
                s32 a, s;
                s1st_0D198((u32)v);
                a = (s16)x014_pitch(v, w);
                if (v[2] < h * 2) {
                    if (s1st_mulfx(s1st_sin(a), h) >= 0)
                        s = s1st_mulfx(s1st_sin(a), h);
                    else
                        s = -s1st_mulfx(s1st_sin(a), h);
                    if (s1st_0D04C(v, MEMS32(r + 12) / 2, w, s) >= 0)
                        goto next;
                }
            }
            {
                u8 *e = ents + p[0] * 20;
                sum_a += MEM32(e + 12);
                sum_b += MEM32(e + 4);
                s1st_15740((u32)e);
            }
        }
    next:
        s1st_15650();
    }
    if (side == 0) {
        MEM16(0x0609D27C) = sum_a;
        MEM16(0x0609D266) = sum_b;
    } else {
        MEM16(0x0609D2BC) = sum_a;
        MEM16(0x0609D260) = sum_b;
    }
}

/* the stages drawn: the scenery's colours (32 grey-ramp words, four copies each) to the VDP1 colour table, the
 * light, the two sides' positions for the lighting, each stage */
ORIG(0x0608FBE4) void x014_stages_draw(void)
{
    u16 pal[128];
    s32 mtx[3], pos[3], *pz, dist;
    u16 *src;
    s32 i, x, y, z;
    s1st_1342A((u16)x014_pulse_colour(MEMS16(0x0609D34C)));
    src = x014_ramp_of(MEMS16(0x0609D2B8));
    for (i = 0; i < 32; i++) {
        pal[i * 4] = *src;
        pal[i * 4 + 1] = *src;
        pal[i * 4 + 2] = *src;
        pal[i * 4 + 3] = *src++;
    }
    s1st_dma_copy(MEM16(0x0609D2BA) * 8 + 0x25C00000, (u32)pal, 0x100);
    s1st_16CE6(MEM16(0x0609D2BA));
    x = (s16)(MEMS32(CAM_POS) >> 16);
    y = MEMS16(CAM_POS + 4);
    z = (s16)(MEMS32(CAM_POS + 8) >> 16);
    dist = s1st_isqrt(x * x + y * y + z * z) << 16;
    MEM16(0x0609D27C) = 0;
    MEM16(0x0609D266) = 0;
    MEM16(0x0609D2BC) = 0;
    MEM16(0x0609D260) = 0;
    s1st_CC60(0x06023A60);
    s1st_E914(0x0609D350, mtx);
    s1st_09CC8(mtx);
    x014_model_mid(SIDE0, (u8 *)pos);
    pz = &pos[2];
    s1st_09BCC(pos[0], pos[1], *pz, (s32 *)0x0609D340);
    x014_model_mid(SIDE1, (u8 *)pos);
    s1st_09BCC(pos[0], pos[1], *pz, (s32 *)0x0609D270);
    if (!MEM8(0x0609D0BC)) {
        s1st_CC60(0x06023A60);
        s1st_156F0(0x10000, 0x10000, 0xFFFF0000);
        s1st_055BC(0, 0, 0x800000);
        x014_stage_draw((u8 *)MEM32(0x06099E44), dist, 0);
    }
    if (!MEM8(0x0609D165)) {
        s1st_CC60(0x06023A60);
        s1st_055BC(0, 0, 0x800000);
        x014_stage_draw((u8 *)MEM32(0x06099E48), dist, 1);
    }
}

/* the scene's VDP2 set up: the backdrop layers, the line colour */
ORIG(0x0608FE10) void x014_vdp2_init(void)
{
    s1st_DFEC(0x25E20000);
    s1st_E078(0x25E20000, 97);
    s1st_CFA8(16, 2, 0x25E00000);
    s1st_09CF8(3, 4);
    s1st_E06C(2);
    s1st_CD5C(1);
    s1st_D114(0x25E59000);
    s1st_D108(1, 14);
    MEM16(0x0609D2BA) = CP552_ON ? CP552_RAMP_STAGE : 0xFE40;   /* the stage's 32-entry colour ramp (x014_stage_draw) */
    MEM16(0x0609D34C) = 0;
    MEM16(0x0609D2B8) = 15;
}

/* a falling particle (rain, snow: 24 bytes {x, y, vx, vy, depth, ground}) started again at the top: x -210 to 130 about the
 * screen's centre (it drifts right), the PC's widened by its pad on both sides (widescreen.h WIDE_PAD; 64 particles all the same) */
ORIG(0x0608FEA4) void x014_particle_new(s32 *p)
{
    s32 r, d;
    if (!p)
        return;
    p[0] = 0xFF2E0000 - (WIDE_PAD << 16) + s1st_mulfx(s1st_rand16(), 0x1540000 + (WIDE_PAD << 17));
    p[1] = 0xFFB00000;
    r = s1st_rand16() >> 8;
    d = (0x3E80000 - MEMS32(0x06023A20)) / 256;
    p[4] = d * r + MEMS32(0x06023A20);
    p[5] = 0x500000 - r * 0x3C00;
    p[2] = 0x10000 + s1st_mulfx(s1st_rand16(), 0x20000);
    p[3] = s1st_mulfx(s1st_rand16(), 0x20000) - (r * 0x400 + 0xFFF80000);
}

/* the 64 particles started, at heights spread over the screen (with *0x0609D11A) */
ORIG(0x0608FF70) void x014_particles_init(void)
{
    s32 i;
    s32 *p;
    if (!MEM8(0x0609D11A))
        return;
    p = (s32 *)MEM32(0x06099E98);
    for (i = 0; i < 64; i++, p += 6) {
        x014_particle_new(p);
        p[1] = 0xFFB00000 + s1st_mulfx(s1st_rand16(), 0xA00000);
    }
}

/* the particles moved and drawn (4 x 4 sprites of slot *0x0609D420) */
ORIG(0x0608FFD4) void x014_particles_draw(void)
{
    u16 cmd[16];
    s32 i, tex;
    s32 *p;
    if (!MEM8(0x0609D11A))
        return;
    tex = s1st_13BEC(MEMS16(0x0609D420));
    cmd[0] = 2;
    cmd[1] = 0;
    cmd[2] = 0x14A0;
    cmd[3] = 0x300;
    cmd[4] = tex >> 3;
    cmd[5] = 0x108;
    cmd[14] = 0xFFFF;
    p = (s32 *)MEM32(0x06099E98);
    for (i = 0; i < 64; i++, p += 6) {
        s32 x, y;
        if (p[1] > p[5])
            x014_particle_new(p);
        else {
            p[0] += p[2];
            p[1] += p[3];
        }
        x = *(s16 *)p;
        y = *(s16 *)(p + 1);
        cmd[6] = x;
        cmd[7] = y;
        cmd[8] = x + 3;
        cmd[9] = y;
        cmd[10] = x + 3;
        cmd[11] = y + 3;
        cmd[12] = x;
        cmd[13] = y + 3;
        s1st_05544(cmd, p[4] + x014_z_bias());
    }
}

/* the extra stage effects of a stage file: 0x2C3 1, 0x2C5 2 */
ORIG(0x060900D8) u8 x014_stage_kind(s32 file)
{
    if (file == 0x2C3)
        return 1;
    if (file == 0x2C5)
        return 2;
    return 0;
}

/* a 32-colour ramp (RGB555 greys, or blue-tinted on map 0x1AC): a to b over the first n entries, b to c after */
ORIG(0x060900F8) void x014_ramp(u16 *dst, s32 a, s32 b, s32 c, s32 n)
{
    s32 i, v;
    b = (u16)b;
    c = (u16)c;
    for (i = 0; i < 32; i++) {
        if (i < n)
            v = a + s1st_div(i * (b - a), n);
        else
            v = b + s1st_div((i - n) * (c - b), 31 - n);
#if !OPT_BATTLE_TINTS
        if (MEMS16(GS + 0x1A) == 0x1AC) {
            s32 h = v / 2;
            dst[i] = (h << 10) | (v << 5) | 0x8000 | h;
        } else
#endif
            dst[i] = (v << 10) | (v << 5) | 0x8000 | v;
    }
}

/* OPT_WEAPON_COLOURS (options.h): the per-item weapon colours' hook (weapon_colours.h); x014_model_step's state 8 calls wc_apply. The data
 * is X039's (x039.c, x039_wc_head: X014's room went to it, 4 Dec 2026) but for the role table, X014's own again since 22 Dec 2026 (xr1:
 * about 2 KB out of X039, which had 246 bytes left in the all-in-one): a HELPER data section the relinked layout places freely in
 * X014's free part, in the dead tail of the slot before the debug string at 0x06096E54 (its mark before 4 Dec). It does not depend on
 * the tint rows or any other switch */
#define WC_DEFINE_ROLES 1
#include "weapon_colours.h"
#ifdef WC_ROLES_ON
HELPER(0x06096E14)
#endif

#if OPT_BATTLE_TINTS
/* (22 Nov 2026, PD difference 31, the user: "If we can retain all S3 visuals then build the tint list as described. Have tints
 * as an option for PD.") The per-battle colour tint list. A row is 8 bytes: a key (bits 14-15 the scenario's bank, bit 13 the
 * kind: 0 the battle's id (game state +0x18), 1 its map (+0x1A); bits 0-12 the id) and the red, green and blue factors of the
 * lighting's colour ramps in 1.15 (0x8000 = 1). The list ends at 0xFFFF; the first row that fits the active bank and the
 * battle applies. Row 1 is S3's SD_30 rule (the Ruins of the Wise's map 0x1AC: red and blue halved, which x014_ramp did on
 * the map itself: the same colours, h = v / 2 being v * 0x4000 >> 15), so every S3 look is unchanged; with OPT_PD_BATTLE_TINTS
 * the PD's ten (its X014 table {401-410, 16.16 factors}, which never matched on the PD: its lookup got the stage ids
 * 4401-4410, the battles' maps 0x1131-0x1139 and 0x113A) come after it, for the PD's own battles. Rows are added here
 * (a mod's or a Gaiden's: bank, kind, id, factors); 8 bytes each in X014's code region */
#define TINT_ROW(bank, kind, id, r, g, b)  (((bank) << 14) | ((kind) << 13) | (id)), (r), (g), (b)
#if CFG_HAS_SKY
#define TINT_ROWS_ORDER     __attribute__((no_reorder))   /* (options2a: x014_sky_rows after it in its section; a moved section's
                                                             start is named by its slot's address, where the jump is) */
#else
#define TINT_ROWS_ORDER
#endif
HELPER(0x06096DCC)
ORIG(0x06096DCC) TINT_ROWS_ORDER const u16 x014_tint_rows[] = {
    TINT_ROW(0, 1, 0x1AC, 0x4000, 0x8000, 0x4000),            /* S3's SD_30: red and blue halved */
#if OPT_PD_BATTLE_TINTS
    TINT_ROW(3, 1, 0x1131, 0x7333, 0x7333, 0x8000),           /* the PD's battles 401-410 (0x191-0x19A), by their maps */
    TINT_ROW(3, 1, 0x1132, 0x7333, 0x6666, 0x6666),
    TINT_ROW(3, 1, 0x1133, 0x7333, 0x7333, 0x7333),
    TINT_ROW(3, 1, 0x1134, 0x8000, 0x8000, 0x8000),
    TINT_ROW(3, 1, 0x1135, 0x8000, 0x8000, 0x8000),
    TINT_ROW(3, 1, 0x1136, 0x7333, 0x8000, 0x7333),
    TINT_ROW(3, 1, 0x1137, 0x8000, 0x4000, 0x4000),
    TINT_ROW(3, 1, 0x1138, 0x8000, 0x7333, 0x8000),
    TINT_ROW(3, 1, 0x1139, 0x8000, 0x7333, 0x8000),
    TINT_ROW(3, 1, 0x113A, 0x7333, 0x7333, 0x7333),
#endif
    0xFFFF
};

#if defined(PLATFORM_PC) || CFG_HAS_SKY
/* (options2a, 27 Nov 2026; options.h OPT_MENU_SKY_TINT) Sky Tint 1-10's factors (red, green, blue, 1.15): the PD's ten rows
 * above in their order (its battles 401-410), here also without OPT_PD_BATTLE_TINTS: after x014_tint_rows, in its section
 * (its address written in two parts: an address inside a slot that the C names as one number ends that slot in the packed
 * build without the switches, hybrid.py's CKEEP, and 0x06096DCC is one there) */
static const u16 x014_sky_rows[10][3] __attribute__((section(".orig.0x" "06096DCC"), used, no_reorder)) = {
    { 0x7333, 0x7333, 0x8000 }, { 0x7333, 0x6666, 0x6666 }, { 0x7333, 0x7333, 0x7333 }, { 0x8000, 0x8000, 0x8000 },
    { 0x8000, 0x8000, 0x8000 }, { 0x7333, 0x8000, 0x7333 }, { 0x8000, 0x4000, 0x4000 }, { 0x8000, 0x7333, 0x8000 },
    { 0x8000, 0x7333, 0x8000 }, { 0x7333, 0x7333, 0x7333 } };
#else
extern const u16 x014_sky_rows[10][3];                         /* (not built: its uses are dropped with the switch off) */
#endif


#if defined(PLATFORM_PC) || CFG_HAS_SKY || CFG_HAS_STRENGTH
/* (options2a; OPT_MENU_TINT_STRENGTH) a factor at Tint Strength t: f' = 0x8000 + (f - 0x8000) x t / 10 (t 10: f itself), at
 * least 0 (in x014_scenery_init's section, the one that calls x014_tint) */
static s32 x014_tint_scale(s32 f, s32 t) __attribute__((section(".orig.0x060901BC"), noinline, used, no_reorder));
#define TINT_ORDER          __attribute__((no_reorder))       /* (x014_scenery_init first in its section, the helper after) */
#else
s32 x014_tint_scale(s32 f, s32 t);                             /* (not built: its uses are dropped with the switches off) */
#define TINT_ORDER
#endif

/* (options2a) a channel (0-31) times a factor, held to 31 */
static inline __attribute__((always_inline)) u32 x014_tint_ch(u32 v, s32 f)
{
    v = v * f >> 15;
    return v > 31 ? 31 : v;
}

/* a ramp's 32 colours (RGB555: red bits 0-4, green 5-9, blue 10-14) times the row of the list that fits this battle, if any.
 * (options2a, 27 Nov 2026) With Sky Tint (OPT_MENU_SKY_TINT) 1-10, one of the PD's ten rows (x014_sky_rows) on every battle
 * instead (the Ruins of the Wise's too; round 40 K1: Sky Tint wins; 0 the battle's own row, none: no tint); with Tint Strength
 * (OPT_MENU_TINT_STRENGTH) the factors scaled by x014_tint_scale and each channel held to 31 (round 38) */
HELPER(0x06096004)
ORIG(0x06096004) void x014_tint(u16 *ramp)
{
    const u16 *e, *f = 0;
    s32 i, key, t, fr, fg, fb;
#if CFG_HAS_TINTS
    /* OPT_CONFIG_PAGE: the rows after S3's own (the PD's) only while the game state's CFG_TINTS is on (the default) */
    u32 on = CFG_GET(CFG_TINTS, CFG_DEF_TINTS, CFG_LAST_TINTS);
#endif
    for (e = x014_tint_rows; (key = e[0]) != 0xFFFF; e += 4) {
        if ((key >> 14) != BANK_ACTIVE) continue;
#if CFG_HAS_TINTS
        if (!on && e != x014_tint_rows) continue;
#endif
        if ((key & 0x1FFF) != ((key & 0x2000) ? MEMS16(GS + 0x1A) : MEMS16(GS + 0x18))) continue;
        if (CFG_ON(SKY_TINT) || CFG_ON(TINT_STRENGTH)) {
            f = e + 1;                                          /* (the options' rows: below) */
            break;
        }
        for (i = 0; i < 32; i++) {
            u32 c = ramp[i];
            ramp[i] = (c & 0x8000) | ((((c >> 10) & 31) * e[3] >> 15) << 10) | ((((c >> 5) & 31) * e[2] >> 15) << 5) |
                      (((c & 31) * e[1]) >> 15);
        }
        return;
    }
    if (!CFG_ON(SKY_TINT) && !CFG_ON(TINT_STRENGTH))
        return;
    if (CFG_ON(SKY_TINT) && OPT(BATTLE_TINTS)) {
        t = CFG_V_SKY_TINT;
        if (t)
            f = x014_sky_rows[t - 1];
    }
    if (!f)
        return;
    t = CFG_ON(TINT_STRENGTH) ? (s32)CFG_V_STRENGTH : 10;
    fr = x014_tint_scale(f[0], t);
    fg = x014_tint_scale(f[1], t);
    fb = x014_tint_scale(f[2], t);
    for (i = 0; i < 32; i++) {
        u32 c = ramp[i];
        ramp[i] = (c & 0x8000) | x014_tint_ch((c >> 10) & 31, fb) << 10 | x014_tint_ch((c >> 5) & 31, fg) << 5 |
                  x014_tint_ch(c & 31, fr);
    }
}
#endif

#if OPT_CHANGING_WEATHER
/* option CHANGING_WEATHER (weather.h), a helper (not an original function: HELPER, 0x06091398 in the dead tail of x014_hit_step (0x06090F5C)
 * slot, whose C ends at 0x06091398), called by x014_scenery_init. mode 0: the weather's colour factors (rain, storm, snow: factors in the body,
 * 1.15 on the red, green and blue of each colour, held to 31) on the lighting's ramps 1 and 15, after the tint list's and Sky
 * Tint's; nothing in clear weather or on a map the weather skips (WX_NOW 4-7). mode 1: in snow the combat snowfall's switch
 * byte 0x0609D11A set, for any map (the original sets it on four maps only), before x014_particles_init starts the 64 flakes */
HELPER(0x06091398)
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables")))   /* (the three factor sets as compares, not a table in .rodata) */
ORIG(0x06091398) void x014_weather(s32 mode)
{
    s32 w = WX_NOW, fr, fg, fb, k, i;
    if (mode) {
        if (w == WX_SNOW) MEM8(0x0609D11A) = 1;
        return;
    }
    if (w == WX_RAIN) {
        fr = 0x6000; fg = 0x6A00; fb = 0x7800;
    } else if (w == WX_STORM) {
        fr = 0x4000; fg = 0x4800; fb = 0x5800;
    } else if (w == WX_SNOW) {
        fr = 0x8800; fg = 0x8C00; fb = 0x9400;
    } else
        return;
    for (k = 1; k < 16; k += 14) {
        u16 *ramp = x014_ramp_of(k);
        for (i = 0; i < 32; i++) {
            u32 c = ramp[i], r = (c & 31) * fr >> 15, g = ((c >> 5) & 31) * fg >> 15, b = ((c >> 10) & 31) * fb >> 15;
            ramp[i] = (c & 0x8000) | (b > 31 ? 31 : b) << 10 | (g > 31 ? 31 : g) << 5 | (r > 31 ? 31 : r);
        }
    }
}
#endif

/* ---- the scenery: a battle map's record (16 bytes at 0x06099EDC: {map, stage or stage table, sky, +8 BTLENKEI
 * entry, +10 flags (1 night, 2 light from the side), +12 the sky's gradient kind}) ------------------------------ */

/* the scenery's colours, light and sky set up for a battle map; particles on maps 0x1A3, 0x20, 0x18B and 0x7CF */
#ifndef TINT_ORDER
#define TINT_ORDER                                              /* (without the tint list: options2a's helper not built) */
#endif
ORIG(0x060901BC) TINT_ORDER void x014_scenery_init(s32 map)
{
    u8 *sc = x014_stage_of(map);
    s32 i, kind;
    s16 a;
    u16 *d;
    s1st_memcpy(x014_ramp_of(2), (const void *)MEM32(0x0609A23C + (MEM16(sc + 10) & 1) * 4), 64);
    if (MEM16(sc + 10) & 1) {
        x014_ramp(x014_ramp_of(1), 13, 5, 27, 12);
        x014_ramp(x014_ramp_of(15), 5, 5, 20, 0);
    } else {
        x014_ramp(x014_ramp_of(1), 17, 9, 31, 12);
        x014_ramp(x014_ramp_of(15), 8, 8, 23, 0);
    }
#if OPT_BATTLE_TINTS
    x014_tint(x014_ramp_of(1));
    x014_tint(x014_ramp_of(15));
#endif
    if (OPT_CHANGING_WEATHER) x014_weather(0);
    if (MEM16(sc + 10) & 2) {
        MEM32(0x0609D350) = 0xB504;
        MEM32(0x0609D354) = 0xB504;
        MEM32(0x0609D358) = 0;
    } else {
        MEM32(0x0609D350) = 0;
        MEM32(0x0609D354) = 0xFFFF224E;
        MEM32(0x0609D358) = 0x8000;
    }
    s1st_dma_copy(MEM32(0x0609A24C), 0x25F00A00, 0x200);
    s1st_C90C();
    kind = MEMS16(sc + 12);
    if (kind == 1 || kind == 2) {
        MEM16(0x0609D35E) = 20;
        MEM16(0x0609D35C) = 18;
        MEM16(0x0609D360) = 16;
    } else if (kind == 3) {
        MEM16(0x0609D35E) = 14;
        MEM16(0x0609D35C) = 10;
        MEM16(0x0609D360) = 12;
    } else {
        MEM16(0x0609D35E) = 0;
        MEM16(0x0609D35C) = 0;
        MEM16(0x0609D360) = 0;
    }
    if (MEM16(sc + 12) == 0)
        x014_fade_back(1);
    else {
        x014_88694(0x25E59C00);
        d = (u16 *)0x25E59C00;
        for (i = 0; i < 256; i++)
            d[i] = 0x600 + i;
        d = (u16 *)0x060AFE00;
        for (i = 0, a = 0; i < 240; i++, a += 0x400) {
            s32 v;
            if (MEMS16(sc + 12) == 1) {
                v = (s16)((s1st_057E0(a) * 6) >> 16) + 18;
                d[i] = (((v * 3) / 4) << 5) | 0x8000 | (v << 10) | v;
            } else {
                if (MEMS16(sc + 12) == 2)
                    v = (s16)((s1st_057E0(a) * 2) >> 16);
                else
                    v = (s16)((s1st_057E0(a) * 4) >> 16);
                v += 16;
                d[i] = (v << 10) | ((v << 5) | 0x8000) | v;
            }
        }
        s1st_145B4(0x060AFE00, 0x600, 0xF0);
        x014_fade(1);
    }
    MEM8(0x0609D11A) = 0;
    if (map == 0x1A3)
        MEM8(0x0609D11A) = 1;
    if (map == 0x20)
        MEM8(0x0609D11A) = 1;
    if (map == 0x18B)
        MEM8(0x0609D11A) = 1;
    if (map == 0x7CF)
        MEM8(0x0609D11A) = 1;
    if (OPT_CHANGING_WEATHER) x014_weather(1);
    x014_particles_init();
}

#if defined(PLATFORM_PC) || CFG_HAS_SKY || CFG_HAS_STRENGTH
/* (options2a; OPT_MENU_TINT_STRENGTH; declared above x014_tint) a factor at Tint Strength t: f' = 0x8000 + (f - 0x8000) x t /
 * 10 (t 10: f itself), at least 0 */
static s32 x014_tint_scale(s32 f, s32 t)
{
    if (t != 10)
        f = 0x8000 + s1st_div((f - 0x8000) * t, 10);
    return f < 0 ? 0 : f;
}
#endif

ORIG(0x06090464) s32 x014_const_2D(void)
{
    return 0x2D;
}

/* a battle map's scenery record (map 0x20 is 0x7CF when game state +0x102 is 2); the first record if none */
ORIG(0x06090468) u8 *x014_stage_of(s32 map)
{
    s32 *p = (s32 *)0x06099EDC;
    if (map == 0x20 && GS[0x102] == 2)
        map = 0x7CF;
#if BANK_PD_COMBAT
    if (map == BANK_PD_STAGE_MAP) {     /* the Special Battles' map (the PD's 0x16A; the Standalone's port file, banks.h): by the battle number (game state +0x18) the PD's own */
        u16 *t = (u16 *)0x06099F9C;    /* map 0x1131-0x113A (the pairs behind the stage records, pd_base.pd_stage_table) */
        s32 i, bn = MEMS16(MEM32(0x0602A054) + 0x18);
        for (i = 0; i < 10; i++)
            if (t[2 * i] == bn) {
                map = t[2 * i + 1];
                break;
            }
    }
#endif
    for (; p[0] != -1; p += 4)
        if (p[0] == map)
            return (u8 *)p;
    return (u8 *)0x06099EDC;
}

/* a side's stage file: from the map's record (its own, or entry k of its table), or for map -1 entry k of the
 * default list; 0x2BB when the file is too small */
ORIG(0x060904AC) s32 x014_stage_file(s32 map, s32 k)
{
    s32 v;
    if (map == -1)
        v = ((s32 *)0x06099E9C)[k];
    else {
        v = ((s32 *)x014_stage_of(map))[1];
        if (v > 0x5FFFFFF)
            v = ((s32 *)v)[k];
    }
    if (x014_file_size(v) <= 10)
        v = 0x2BB;
    return v;
}

/* a map's BTLENKEI.DAT entry */
ORIG(0x0609050C) s32 x014_backdrop_entry(s32 map)
{
    return MEMS16(x014_stage_of(map) + 8);
}

/* BTLENKEI.DAT (file 0x22) entry n queued (64 KB at n << 16) */
ORIG(0x06090524) s32 x014_backdrop_queue(s32 n)
{
    MEM16(0x0609A248) = n;
    return s1st_load_part(0x22, 0, n << 16, 0x10000);
}

/* the backdrop entry loaded (to 0x060A0000 / 0x270000 with the debug flag 0x120, else 0x060B0000 / 0x2E0000), its
 * palette set, the picture decompressed and copied to VDP2 RAM 0x25E60000 */
ORIG(0x06090550) void x014_backdrop_load(void)
{
    u32 buf, dst;
    if (x002_flag(0x120)) {
        buf = 0x060A0000;
        dst = 0x270000;
    } else {
        buf = 0x060B0000;
        dst = 0x2E0000;
    }
    s1st_load_at(0x22, buf, MEMS16(0x0609A248) << 16, 0x10000);
    s1st_145B4(buf, 0x500, 0x100);
    s1st_decompress(buf + 0x200, dst);
    s1st_dma_copy(0x25E60000, dst, 0x20000);
    s1st_C90C();
}

/* the task copying the line colours (*0x0609A244) to VDP2 RAM when *0x0609D108 asks, outside VBlank's copy */
ORIG(0x060905F0) void x014_line_colours_task(void)
{
    if (!MEM8(0x060FFC13) && MEM8(0x0609D108)) {
        MEM8(0x0609D108) = 0;
        s1st_dma_copy(0x25E59000, MEM32(0x0609A244), 0xC00);
    }
}

/* the horizon: the backdrop layer turned with the camera's heading and its line-scroll table (240 lines of
 * {x, y, scale} at *0x0609A244) made to hold the line at the horizon below it (*0x0609D103: 1 the table reset).
 * A point ahead of the camera behind its near plane is left off screen by 0x0600C9F4, scr unwritten: the original
 * then reads its frame's leftovers, from the frame task the r12 and r11 its caller left, which 1ST 0x06014354 (called
 * just before) pushed there; the C's scr lies elsewhere in its frame and holds older ones (x014a_s3_15's first frame,
 * 1188: the line-scroll table differs, whatever funcdiff's --stack-fill) */
ORIG(0x06090630) void x014_horizon(void)
{
    s32 v[3], scr[2];
    s32 head, y, n, i, k;
    u32 *e;
    head = (s16)s1st_atan(MEMS32(CAM_TARGET + 8) - MEMS32(CAM_POS + 8), MEMS32(CAM_TARGET) - MEMS32(CAM_POS));
    s1st_1568A(0);
    s1st_09ADC(head);
    s1st_09BCC(0, 0, 0x1000000, v);
    s1st_CC60(0x06023A60);
#if OPT_FIX_HORIZON_SCROLL || defined(PLATFORM_PC)   /* PC: the original's leftovers are not reproducible; zero is the option's value */
    scr[0] = scr[1] = 0;
#endif
    s1st_C9F4(v, scr);
    y = (-134 - scr[1]) << 16;
    s1st_A234(head << 9, y);
    k = MEMS8(0x0609D103);
    if (k == 0)
        return;
    if (k == 1)
        for (i = 0; i < 240; i++) {
            e = (u32 *)(MEM32(0x0609A244) + i * 12);
            e[0] = 0;
            e[1] = i << 16;
            e[2] = 0x10000;
        }
    n = -(s16)(y >> 16);
    if (n > 239) {
        if (n > 255) {
            s32 m = n > 0x1EF ? 0xF0 : n - 256;
            for (i = 0; i < m; i++)
                ((u32 *)(MEM32(0x0609A244) + i * 12))[1] = n << 16;
        }
    } else {
        for (i = n >= 0 ? n : 0; i <= 239; i++)
            ((u32 *)(MEM32(0x0609A244) + i * 12))[1] = (n - 1) << 16;
    }
    MEM8(0x0609D108) = 1;
}

ORIG(0x06090788) void x014_backdrop_layer(void)
{
    s1st_CF84(16, 2, 0x25E60000);
    s1st_09CF8(1, 5);
}

/* a model's weapon kind: 2 for the item kinds 0, ' ', '2'-'4', '<'-'>', 'F', 'G', '!', 'Z', 'P', 3 for 'H', else 1;
 * 0 without a model (option FIX_STAFF_SPARKS: '<'-'?', 60-63 by one range test, the Elbesem Staff among them) */
ORIG(0x060907B0) __attribute__((optimize("no-bit-tests"))) s32 x014_weapon_kind(u8 *m)
{
    u8 c;
    if (!m)
        return 0;
    c = x002_item(MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x2C))[2];
    if (c == 0 || c == 32 || c == 50 || c == 51 || c == 52 ||
        (OPT_FIX_STAFF_SPARKS ? (u8)(c - 60) <= 3 : c == 60 || c == 61 || c == 62) || c == 70 || c == 71 ||
        c == 33 || c == 90 || c == 80)
        return 2;
    if (c == 72)
        return 3;
    return 1;
}

/* a model's range class: 2 when its weapon reaches 2 or more, 1 when its minimum is 2 or more, else 0 */
ORIG(0x06090824) s32 x014_range_class(u8 *m)
{
    u32 lo;
    if (!m)
        return 0;
    lo = x002_item(MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x2C))[5] >> 4;
    if ((x002_item(MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x2C))[5] & 15) > 1)
        return 2;
    return lo > 1;
}

/* cmds 5-8, 13-21, 29, 44-47: nothing */
ORIG(0x06090890) void x014_cmd_none(void)
{
}

ORIG(0x06090894) void x014_cmd_wait(void)          /* cmd 0: n frames */
{
    s1st_frame_wait(cmd_word());
}

/* cmd 1: the scene's start: message parameters cleared, the HUD and flags reset, the hit sound for the weapon */
ORIG(0x060908B4) void x014_cmd_start(void)
{
    s32 k;
    x003_export22();
    MEM32(0x0609D364) = 0;
    MEM16(0x0609D16C) = -1;
    MEM8(0x0609D166) = 0;
    MEM16(0x0609D0E0 + 48) = MEM16(0x0609D13E);
    x014_anim_speed(SIDE0, 0x10000);
    x014_anim_speed(SIDE1, 0x10000);
    k = x014_weapon_kind(SIDE0);
    MEM16(0x0609D0E0 + 56) = k;
    if ((s16)k == 1)
        MEM16(0x0609D36A) = 0x218;
    else if ((s16)k == 2)
        MEM16(0x0609D36A) = 0x218;
    else
        MEM16(0x0609D36A) = 0x223;
}

ORIG(0x06090960) void x014_cmd_sound(void)         /* cmd 2 */
{
    s1st_sound(cmd_word());
}

ORIG(0x06090980) void x014_cmd_skip(void)          /* cmd 4: a word skipped */
{
    MEM32(0x0609D370) = MEM32(0x0609D370) + 2;
}

/* a hit's sparks on a model (by the weapon kind *0x0609D118; 10 for animations 0x40/0x50; pad 2 picks in the debug
 * viewer): 64 sparks of a kind, the three flying pieces of a ranged hit, or the 50-spark burst */
MIDDLE(0x06090B0C)
ORIG(0x06090990) void x014_hit_sparks(u8 *m)
{
    s32 v[3], w[3];
    s32 k, i;
    if (!m || !MEM16(0x0609D118))
        return;
    if (MEMS16(0x0609D142) == 0xC2)
        x014_model_pt(SIDE0, 33, (u8 *)v);
    else {
        x014_model_pt(m, 9, (u8 *)v);
        if (m[0x10D] && MEM32(m + 0xE4)) {
            s1st_15676();
            x014_model_matrix(m);
            s1st_09BCC(0, 0, MEM32(m + 0xE4), w);
            s1st_15650();
            v[2] = w[2];
        }
    }
    k = MEMS16(0x0609D118);
    if (MEMS16(0x0609D148) == 0x40)
        k = 10;
    if (MEMS16(0x0609D148) == 0x50)
        k = 10;
    if (MEM8(0x0609D164)) {
        u16 pad = PAD2_HELD;
        if (pad & 0x10)
            k = 3;
        if (pad & 0x20)
            k = 10;
        if (pad & 0x40)
            k = 99;
    }
    if (k == 1) {
        if (MEM16(0x0609D142))
            for (i = 0; i < 64; i++)
                x014_shard_new(v, 4, 2);
        else
            for (i = 0; i < 64; i++)
                x014_shard_new(v, 6, 0);
    } else if (k == 2) {
        u8 *e;
        for (i = 0; i < 64; i++)
            x014_shard_new(v, 6, 0);
        if (!MEM16(0x0609D142))
            return;
        s1st_145F0(v, MEMS16(m + 0x3A), 0xFFFC0000, v);
        e = x014_ribbon_new(v, 0, 0x140000, 2, 0, 0, 0x110000, 4, 0, 6);
        x014_ribbon_turn(e, 0, MEMS16(m + 0x3A), 0, -0x1000);
        x014_spreff_delay(e, 4);
        e = x014_ribbon_new(v, 0, 0x140000, 2, 0, 0, 0x110000, 4, 0, 6);
        x014_ribbon_turn(e, 0, MEMS16(m + 0x3A), 0, -0x1000);
        x014_spreff_delay(e, 6);
        e = x014_ribbon_new(v, 0, 0x140000, 2, 0, 0, 0x110000, 4, 0, 6);
        x014_ribbon_turn(e, 0, MEMS16(m + 0x3A), 0, -0x1000);
        x014_spreff_delay(e, 8);
    } else if (k == 3) {
        for (i = 0; i < 50; i++)
            x014_spreff_delay(x014_spark_new(v), (s16)(i / 2));
    } else if (k == 10) {
        for (i = 0; i < 64; i++)
            x014_shard_new(v, 5, 0);
    } else {
        for (i = 0; i < 64; i++)
            x014_shard_new(v, 1, 0);
    }
}

/* a miss's dust on a model: two puffs at its point 9 (its body's middle for a raised one). no-tree-forwprop (23 Nov
 * 2026): 268 bytes, its slot's size (272 without it: every packed build kept the original's code) */
__attribute__((optimize("no-tree-forwprop")))
ORIG(0x06090C54) void x014_miss_puff(u8 *m)
{
    s32 v[3], w[3];
    u8 *e;
    if (!m)
        return;
    x014_model_pt(m, 9, (u8 *)v);
    if (m[0x10D] && MEM32(m + 0xE4)) {
        s1st_15676();
        x014_model_matrix(m);
        s1st_09BCC(0, 0, MEM32(m + 0xE4), w);
        s1st_15650();
        v[2] = w[2];
    }
    s1st_145F0(v, MEMS16(m + 0x3A), 0xFFFC0000, v);
    e = x014_ribbon_new(v, 0, 0xC0000, 1, 0, 0, 0xA0000, 6, 0, 0);
    x014_ribbon_turn(e, 0, MEMS16(m + 0x3A), 0, -0x1000);
    e = x014_ribbon_new(v, 0xC0000, 0x20000, 5, 0, 0xA0000, 0, 1, 0, 0);
    x014_ribbon_turn(e, 0, MEMS16(m + 0x3A), 0, -0x1000);
}

/* a miss's spray on a model, at a random angle round its point 33 */
ORIG(0x06090D60) void x014_miss_spray(u8 *m)
{
    s32 v[3];
    s32 a;
    if (!m)
        return;
    a = (s16)s1st_rand16();
    x014_model_pt(m, 33, (u8 *)v);
    v[0] += s1st_sin(a) * 2;
    v[1] += s1st_057E0(a) * 2;
    x014_ribbon_turn(x014_ribbon_new(v, 0x60000, 0xE0000, 3, 0, 0, 0xC0000, 6, 0, 1), 0, MEMS16(m + 0x3A), 0, 0x1A00);
}

/* the hit over for a model: its fall (HP 0) or its recoil, the knock-back (+0x1A4) unless a status bit is set */
ORIG(0x06090E08) void x014_hit_end(u8 *m, s32 n)
{
    s32 st = s3_unit_record(MEMS16(m + 0x44))[0x9A] & 0xF0;
    if (MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82) <= 0)
        x014_fall_start(m);
    else
        x014_flash_light(m);
    if (st)
        n = 0;
    if (m[0x1A4] && n)
        x014_knockback(m, n);
    m[0x100] = 0;
    m[0x102] = 0;
}

/* the hits a model's animation lands this frame: +0xEE for a plain attack, +0xF1 (a count) with an effect */
ORIG(0x06090E94) s32 x014_hits_now(u8 *m)
{
    s32 n = 0;
    if (MEMS16(0x0609D36C) == -1)
        n = m[0xEE] != 0;
    if (MEMS16(0x0609D36C) != -1 && (s8)m[0xF1])
        n = (s8)m[0xF1];
    return n;
}

/* a model's shown HP stepped from +0x19C towards +0x19E: done of total hits landed */
ORIG(0x06090EC8) void x014_hp_step(u8 *m, s32 total, s32 done)
{
    s32 old, from;
    u8 *r;
    if (!m || !total)
        return;
    old = MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82);
    if (done > total)
        done = total;
    r = s3_unit_record(MEMS16(m + 0x44));
    from = MEMS16(m + 0x19C);
    MEM16(r + 0x82) = from - s1st_div((from - MEMS16(m + 0x19E)) * done, total);
    if (MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82) != old)
        x014_hud_up();
}

/* the hit's frame (cmd 27's loop): the hits landing this frame (x014_hits_now) counted in *0x0609D114 against
 * *0x0609D116; a miss's dust or spray, the side hit's recoil, sparks, sound and HP, a counter's, the flashes; 0 when
 * done (all hits, 400 frames, or the debug button).
 * The two sides' models read once (s0, s1; 23 Nov 2026): the original reads *0x06099E3C / *0x06099E40 at each use, and
 * only x014_side_new / x014_side_free (script commands, never reached from here) write them. 1,232 bytes, its slot's
 * size: every packed build had kept the original's code (1,276 bytes of C), with the debug button (not stripped) */
ORIG(0x06090F5C) s32 x014_hit_step(void)
{
    u8 *s0 = SIDE0, *s1 = SIDE1;
    s32 n;
    if (!s0 || !s1)
        return 0;
    if (!MEM16(s1 + 0x1A0) && !MEM16(s0 + 0x1A0)) {
        if (MEMS16(s0 + 0x66) != MEMS16(s0 + 0x194) || (n = x014_hits_now(s0)) == 0)
            goto end;
        if (x014_miss_kind(MEMS16(s1 + 0x44)) == 2) {
            s1st_sound(0x219);
            x014_miss_spray(s1);
        } else if (MEMS16(s0 + 0x194) != 0x60) {
            if (x014_miss_kind(MEMS16(s1 + 0x44)) == 0) {
                s1st_sound(0x219);
                x014_miss_puff(s1);
            } else
                s1st_sound(0x203);
        }
        if (MEM16(0x0609D114) == 0) {
            if (!x014_event_count(s1, MEMS16(s1 + 0x194), 0))
                x014_anim_speed(s1, 0);
            else
                s1[0x100] = 1;
        }
        if (MEMS16(0x0609D114) >= MEMS16(0x0609D116) - n) {
            if (!x014_event_count(s1, MEMS16(s1 + 0x194), 0))
                x014_anim_speed(s1, 0x10000);
            else
                s1[0x100] = 0;
        }
        MEM16(0x0609D114) = MEM16(0x0609D114) + n;
        goto end;
    }
    if (MEM16(s1 + 0x1A0) && !MEM16(s0 + 0x1A0)) {
        if ((n = x014_hits_now(s0)) != 0) {
            if (MEM16(0x0609D114) == 0)
                s1[0x102] = 1;
            MEM16(0x0609D114) = MEM16(0x0609D114) + n;
            x014_anim_seek(s1, 16, x014_event_first(s1, 16, 6));
            s1st_sound(MEMS16(0x0609D36A));
            x014_hit_sparks(s1);
            x014_flash_light(s1);
            x014_hp_step(s1, MEMS16(0x0609D116), MEMS16(0x0609D114));
            if (s0[0xF1])
                MEM32(0x0609D1B0 + 8) = 0x40000;
            if (MEMS16(0x0609D114) >= MEMS16(0x0609D116))
                x014_hit_end(s1, 0xA0000);
        }
        if (!MEM16(s0 + 0x196))
            goto end;
        if (s0[0xEA] && s0[0xEB]) {
            x014_hit_flash(0, 48, 0xF28C, 10);
            x014_flash_end(MEMS16(s0 + 0x198), 1);
        } else if (s0[0xEA])
            x014_hit_flash(0, 48, 0xF28C, 10);
        else if (s0[0xEB])
            x014_flash_end(0, 0);
        goto end;
    }
    if (!MEM16(s0 + 0x1A0))
        goto end;
    if (MEMS16(s1 + 0x66) != MEMS16(s1 + 0x194))
        goto end;
    if ((n = x014_hits_now(s1)) != 0) {
        if (MEM16(0x0609D114) == 0) {
            s32 v[3];
            s0[0x102] = 1;
            x014_model_mid(s0, (u8 *)v);
            x014_model_pos(s0, v[0], MEMS32(s0 + 0x24), v[2]);
        }
        MEM16(0x0609D114) = MEM16(0x0609D114) + n;
        x014_anim_seek(s0, 16, x014_event_first(s0, 16, 6));
        s1st_sound(MEMS16(0x0609D36A));
        x014_hit_sparks(s0);
        x014_flash_light(s0);
        x014_hp_step(s0, MEMS16(0x0609D116), MEMS16(0x0609D114));
        if (s1[0xF1])
            MEM32(0x0609D1B0 + 8) = 0x40000;
        if (MEMS16(0x0609D114) >= MEMS16(0x0609D116)) {
            x014_hit_end(s0, 0xF0000);
            x014_hp_step(s1, 1, 1);
            if (MEMS16(s3_unit_record(MEMS16(s1 + 0x44)) + 0x82) <= 0)
                x014_fall_start(s1);
        }
    }
    if (s1[0xEA] && s1[0xEB]) {
        x003_msg_arg_set(MEMS16(s1 + 0x196), 7);
        x014_banner(0x89D, 28);
        x014_hit_flash(1, 48, 0xB39C, 11);
        x014_flash_end(MEMS16(s1 + 0x198), 1);
    } else if (s1[0xEA])
        x014_hit_flash(1, 48, 0xB39C, 11);
    else if (s1[0xEB])
        x014_flash_end(0, 0);
end:
    if (MEM8(0x0609D106) != 2)
        MEM16(0x0609D368) = MEM16(0x0609D368) + 1;
    if (DEBUG_ONLY(MEM8(0x06023A1E) && (PAD_HELD & 0x80) && DK_ON(CFG_F_DK_CUT)))
        return 0;
    if (MEMS16(0x0609D368) > 400)
        return 0;
    return MEMS16(0x0609D114) < MEMS16(0x0609D116);
}

/* the script runner: X013's command script at 0x060C8000 (read pointer *0x0609D370) run to its -1, each command
 * word (0-64) through the handler table at 0x0609A254; the two sides' stats recomputed after */
ORIG(0x0609142C) void x014_runner(void)
{
    u16 *p;
    u16 c;
    MEM32(0x0609D370) = 0x060C8000;
    while (*(s16 *)MEM32(0x0609D370) != -1) {
        p = (u16 *)MEM32(0x0609D370);
        MEM32(0x0609D370) = (u32)(p + 1);
        c = *p;
        if (c <= 64)
            ((void (*)(void))((u32 *)0x0609A254)[(s16)c])();
#if OPT_ENEMY_LEVELLING
        else if (c == 65) {                                /* ENEMY_LEVELLING: a monster's level-up scene, {unit, then X031's seven gain words} */
            s32 u = cmd_word();
            x014_levelup(u + 0x100);
            MEM32(0x0609D370) += 14;
        }
#endif
    }
    if (SIDE0)
        x002_recompute(MEMS16(SIDE0 + 0x44));
    if (SIDE1)
        x002_recompute(MEMS16(SIDE1 + 0x44));
}

/* the sort depth's bias: *0x060FFC68 >> *0x060FFCAC */
ORIG(0x060914A8) s32 x014_z_bias(void)
{
    return s1st_shr(MEM32(0x060FFC68), MEM8(0x060FFCAC));
}

/* out = a * t + b * (1 - t) per axis, t the axis's own (ta, tb, tc) */
ORIG(0x060914CC) void x014_lerp3(s32 *a, s32 *b, s32 ta, s32 tb, s32 tc, s32 *out)
{
    out[0] = s1st_mulfx(a[0], ta) + s1st_mulfx(b[0], 0x10000 - ta);
    out[1] = s1st_mulfx(a[1], tb) + s1st_mulfx(b[1], 0x10000 - tb);
    out[2] = s1st_mulfx(a[2], tc) + s1st_mulfx(b[2], 0x10000 - tc);
}

/* entry k of the word table at 0x0609A370 (a sprite effect's texture) */
ORIG(0x0609154C) u16 x014_spreff_tex(s32 k)
{
    return (u16)((u32 *)0x0609A370)[k];
}

/* a quad (four points, 12 bytes each) put on screen and drawn with the sprite record attr ({+0 texture handle, +4,
 * +6 colours}) when all four are in view, sorted at their mean depth (times 8 at *0x0601621C) plus x014_z_bias */
ORIG(0x0609155C) void x014_quad_draw(s32 *q, u32 attr)
{
    s32 scr[8];
    s32 z0, z1, z2, z3, d;
    scr[0] = scr[1] = scr[2] = scr[3] = scr[4] = scr[5] = scr[6] = scr[7] = 0;
    z0 = s1st_CA84(q, scr);
    z1 = s1st_CA84(q + 3, scr + 2);
    z2 = s1st_CA84(q + 6, scr + 4);
    z3 = s1st_CA84(q + 9, scr + 6);
    if (!z0 || !z1 || !z2 || !z3)
        return;
    d = (z0 + z1 + z2 + z3) >> 1 >> 1;
    if (MEM32(0x0601621C))
        d *= 8;
    d += x014_z_bias();
    s1st_05708(scr, d, attr);
}

/* a w by h quad at pos facing the camera (its heading *0x0609D210 turned round, its pitch *0x0609D1CC), turned by
 * angle, drawn with the sprite record attr */
ORIG(0x0609160C) void x014_billboard(s32 *pos, u32 attr, s32 angle, s32 w, s32 h)
{
    s32 q[12];
    s32 t;
    s1st_15676();
    s1st_055BC(pos[0], pos[1], pos[2]);
    s1st_09ADC((s16)(MEM16(0x0609D210) + 0x8000));
    t = MEMS16(0x0609D1CC);
    if (t)
        s1st_09A64(t);
    s1st_09B54((s16)angle);
    s1st_09BCC(-w / 2, -h / 2, 0, q);
    s1st_09BCC(w / 2, -h / 2, 0, q + 3);
    s1st_09BCC(w / 2, h / 2, 0, q + 6);
    s1st_09BCC(-w / 2, h / 2, 0, q + 9);
    s1st_15650();
    x014_quad_draw(q, attr);
}

/* ---- the sprite effects ("SPREFF"): 170 records of 0x54 bytes at *0x0609A36C, {+0x30 running, +0x34 frames to
 * wait, +0x36 frames run, +0x38 the per-frame function (0 free)} ------------------------------------------------- */

/* a sprite effect's start put off n frames */
ORIG(0x06091704) void x014_spreff_delay(u8 *r, s32 n)
{
    if (r)
        MEM16(r + 0x34) = (s16)n;
}

/* the sprite effects in use (the debug display's count) */
ORIG(0x06091714) s32 x014_spreff_count(void)
{
    u8 *r = (u8 *)MEM32(0x0609A36C);
    s32 n = 0, i;
    for (i = 0; i < 170; i++, r += 84)
        if (MEM32(r + 0x38))
            n++;
    return n;
}

/* a free record, or 0 with "Empty SPREFF Work" on the debug screen */
ORIG(0x0609174C) u8 *x014_spreff_free(void)
{
    u8 *r = (u8 *)MEM32(0x0609A36C), *f = 0;
    s32 i;
    for (i = 0; i < 170; i++, r += 84)
        if (!MEM32(r + 0x38)) {
            f = r;
            break;
        }
    if (!f)
        s1st_debug_print(0x06091738, 10, 27);
    return f;
}

/* a sprite effect started with its per-frame function (its record cleared), or 0 when all are in use */
ORIG(0x06091794) u8 *x014_spreff_new(u32 fn)
{
    u8 *r = x014_spreff_free();
    u32 *w = (u32 *)r;
    u32 i;
    if (r) {
        for (i = 0; i <= 20; i++)
            *w++ = 0;
        MEM32(r + 0x38) = fn;
        MEM16(r + 0x30) = 1;
    }
    return r;
}

/* the sprite effects running fn ended (nothing calls it) */
ORIG(0x060917CC) void x014_spreff_kill(u32 fn)
{
    u8 *r = (u8 *)MEM32(0x0609A36C);
    s32 i;
    for (i = 0; i < 170; i++, r += 84)
        if (MEM32(r + 0x38) && MEM32(r + 0x38) == fn)
            MEM32(r + 0x38) = 0;
}

/* the sprite effects' frame: each waiting one counts down, each running one's function called and its frames counted */
ORIG(0x060917F8) void x014_spreff_step(void)
{
    u8 *r;
    s32 i;
    void (*fn)(u8 *);
    s1st_CC60(0x06023A60);
    r = (u8 *)MEM32(0x0609A36C);
    for (i = 0; i < 170; i++, r += 84) {
        fn = (void (*)(u8 *))MEM32(r + 0x38);
        if (!fn)
            continue;
        if (MEMS16(r + 0x34))
            MEM16(r + 0x34) = MEM16(r + 0x34) - 1;
        else if (MEM16(r + 0x30)) {
            fn(r);
            MEM16(r + 0x36) = MEM16(r + 0x36) + 1;
        }
    }
}

/* all sprite effects ended */
ORIG(0x06091870) void x014_spreff_clear(void)
{
    u8 *r = (u8 *)MEM32(0x0609A36C);
    s32 i;
    for (i = 0; i < 170; i++, r += 84)
        MEM32(r + 0x38) = 0;
}

/* the sprite effects' textures: file data at 0x0609B1B0 on (its palette at 0x300, then compressed pictures) laid out
 * as handles: an 80 x 80 (*0x0609D3A8, also the light record's +2), the 24 x 24 frames of the bursts (0x0609D3E0, 9),
 * the smoke (the same with colours + 32, 0x0609D400, 9), glints (0x0609D380, 8), embers (0x0609D3B0, 8), rising
 * sparks (0x0609D3D0, 3), a dot (0x0609D422), drops (0x0609D3A0, 4), an 8 x 8 (0x0609D420), eight 32 x 1 colour ramps
 * (0x0609D3C0) and four gouraud tables (0x0609D418) */
ORIG(0x06091890) void x014_spreff_init(void)
{
    u8 *b;
    s32 i, j;
    s16 h;
    s1st_145B4(0x0609B1B0, 0x300, 0x100);
    s1st_decompress(0x0609B3B0, 0x060A8000);
    h = s1st_handle_alloc();
    MEM16(0x0609D3A8) = h;
    s1st_handle_layout(h, 80, 80, 2, 0x060A8000, 16);
    MEM16(MEM32(0x0609CD24) + 2) = MEM16(0x0609D3A8);
    s1st_decompress(0x0609B4BE, 0x060A8000);
    for (i = 0, b = (u8 *)0x060A8000; i <= 8; i++, b += 0x240) {
        h = s1st_handle_alloc();
        MEM16(0x0609D3E0 + i * 2) = h;
        s1st_handle_layout(h, 24, 24, 2, (u32)b, 16);
    }
    for (i = 0, b = (u8 *)0x060A8000; i < 0x1440; i++, b++)
        if (*b)
            *b += 32;
    for (i = 0, b = (u8 *)0x060A8000; i <= 8; i++, b += 0x240) {
        h = s1st_handle_alloc();
        MEM16(0x0609D400 + i * 2) = h;
        s1st_handle_layout(h, 24, 24, 2, (u32)b, 16);
    }
    s1st_decompress(0x0609C2D6, 0x060A8000);
    for (i = 0, b = (u8 *)0x060A8000; i <= 7; i++, b += 0x240) {
        h = s1st_handle_alloc();
        MEM16(0x0609D380 + i * 2) = h;
        s1st_handle_layout(h, 24, 24, 2, (u32)b, 16);
    }
    s1st_decompress(0x0609C884, 0x060A8000);
    for (i = 0, b = (u8 *)0x060A8000; i <= 7; i++, b += 0x240) {
        h = s1st_handle_alloc();
        MEM16(0x0609D3B0 + i * 2) = h;
        s1st_handle_layout(h, 24, 24, 2, (u32)b, 16);
    }
    s1st_decompress(0x0609BCA4, 0x060A8000);
    for (i = 0, b = (u8 *)0x060A8000; i <= 2; i++, b += 0x240) {
        h = s1st_handle_alloc();
        MEM16(0x0609D3D0 + i * 2) = h;
        s1st_handle_layout(h, 24, 24, 2, (u32)b, 16);
    }
    for (i = 0; i <= 0; i++, b += 0x240) {
        h = s1st_handle_alloc();
        MEM16(0x0609D422 + i * 2) = h;
        s1st_handle_layout(h, 24, 24, 2, (u32)b, 16);
    }
    for (i = 0; i <= 3; i++, b += 0x240) {
        h = s1st_handle_alloc();
        MEM16(0x0609D3A0 + i * 2) = h;
        s1st_handle_layout(h, 24, 24, 2, (u32)b, 16);
    }
    h = s1st_handle_alloc();
    MEM16(0x0609D420) = h;
    s1st_handle_layout(h, 8, 8, 2, 0x0609CC84, 16);
    for (j = 0; j <= 7; j++) {
        b = (u8 *)0x060A8000;
        for (i = 0; i <= 31; i++)
            b[i] = i <= 19 ? j * 32 + i : j * 32 + 20 - (i - 20) * 20 / 11;
        h = s1st_handle_alloc();
        MEM16(0x0609D3C0 + j * 2) = h;
        s1st_handle_layout(h, 32, 1, 2, 0x060A8000, 16);
    }
    MEM16(0x0609D418) = s1st_gouraud(0xFFFF, 0xE318, 0x9084, 0xE318);
    MEM16(0x0609D41A) = s1st_gouraud(0xFC00, 0xFC00, 0xFC00, 0xFC00);
    MEM16(0x0609D41C) = s1st_gouraud(0xD294, 0xA94A, 0x8000, 0xA94A);
    MEM16(0x0609D41E) = s1st_gouraud(0xFFFF, 0x9084, 0x9084, 0x9084);
}

/* a burst's frame: its picture (frame / 2), 24 x its size, moved along its heading, shrinking; 18 frames */
ORIG(0x06091C04) void x014_burst_step(u8 *r)
{
    MEM16(0x0609A38C) = MEM16(0x0609D3E0 + MEMS16(r + 0x36) / 2 * 2);
    x014_billboard((s32 *)r, 0x0609A38C, MEMS16(r + 0x44), MEMS32(r + 0x50) * 24, MEMS32(r + 0x50) * 24);
    s1st_145F0((s32 *)r, MEMS16(r + 0x4A), MEMS32(r + 0x4C), (s32 *)r);
    MEM32(r + 0x50) = s1st_mulfx(MEMS32(r + 0x50), 0xF333);
    if (MEMS16(r + 0x36) == 17)
        MEM32(r + 0x38) = 0;
}

/* a burst at pos: a random turn, its heading within a quarter turn of heading, 1-3 x 0.5 a frame, sized by speed,
 * started 0-3 frames late */
ORIG(0x06091C90) u8 *x014_burst_new(s32 *pos, s32 speed, s32 heading)
{
    u8 *r = x014_spreff_new(0x06091C04);
    s32 a, b;
    if (r) {
        ((s32 *)r)[0] = pos[0];
        ((s32 *)r)[1] = pos[1];
        ((s32 *)r)[2] = pos[2];
        MEM16(r + 0x44) = s1st_rand16();
        a = s1st_rand16();
        b = s1st_rand16();
        MEM16(r + 0x4A) = (s16)heading + (a >> 2) - (b >> 2);
        MEM32(r + 0x4C) = (s1st_rand_below(3) + 1) * 0x8000;
        MEM32(r + 0x50) = 0x3FFF;
        MEM32(r + 0x50) = s1st_mulfx(speed, 0x51E);
        MEM16(r + 0x34) = s1st_rand_below(4);
    }
    return r;
}

/* a smoke puff's frame: its picture (frame / 3), rising 1 a frame, growing; 27 frames */
ORIG(0x06091D40) void x014_smoke_step(u8 *r)
{
    MEM16(0x0609A396) = MEM16(0x0609D400 + (s16)(MEMS16(r + 0x36) / 3) * 2);
    x014_billboard((s32 *)r, 0x0609A396, MEMS16(r + 0x44), MEMS32(r + 0x50) * 24, MEMS32(r + 0x50) * 24);
    MEM32(r + 4) = MEM32(r + 4) + 0xFFFF0000;
    MEM32(r + 0x50) = s1st_mulfx(MEMS32(r + 0x50), 0x107AE);
    if (MEMS16(r + 0x36) == 26)
        MEM32(r + 0x38) = 0;
}

/* a smoke puff at pos, at a random turn */
ORIG(0x06091DC8) u8 *x014_smoke_new(s32 *pos)
{
    u8 *r = x014_spreff_new(0x06091D40);
    if (r) {
        ((s32 *)r)[0] = pos[0];
        ((s32 *)r)[1] = pos[1];
        ((s32 *)r)[2] = pos[2];
        MEM16(r + 0x44) = s1st_rand16();
        MEM32(r + 0x50) = 0x3FFF;
    }
    return r;
}

/* a glint's frame: picture by frame, 24 x its size; 8 frames */
ORIG(0x06091E14) void x014_glint_step(u8 *r)
{
    MEM16(0x0609A3A0) = MEM16(0x0609D380 + MEMS16(r + 0x36) * 2);
    x014_billboard((s32 *)r, 0x0609A3A0, 0, MEMS32(r + 0x50) * 24, MEMS32(r + 0x50) * 24);
    if (MEMS16(r + 0x36) == 7)
        MEM32(r + 0x38) = 0;
}

/* a small glint 2-10 from pos at a random angle in the x-y plane (a spell hit's sparks) */
ORIG(0x06091E64) u8 *x014_spark_new(s32 *pos)
{
    u8 *r = x014_spreff_new(0x06091E14);
    s32 d = s1st_rand16() * 8 + 0x20000;
    s32 a = (s16)s1st_rand16();
    if (r) {
        ((s32 *)r)[0] = pos[0] + s1st_mulfx(d, s1st_sin(a));
        ((s32 *)r)[1] = pos[1] + s1st_mulfx(d, s1st_057E0(a));
        ((s32 *)r)[2] = pos[2];
        MEM32(r + 0x50) = 0x5555;
    }
    return r;
}

/* a glint at pos */
ORIG(0x06091EF4) u8 *x014_glint_new(s32 *pos)
{
    u8 *r = x014_spreff_new(0x06091E14);
    if (r) {
        ((s32 *)r)[0] = pos[0];
        ((s32 *)r)[1] = pos[1];
        ((s32 *)r)[2] = pos[2];
        MEM32(r + 0x50) = 0x7FFF;
    }
    return r;
}

/* an ember's frame: its picture cycling from its phase (+0x46), its size shrinking, moved by its velocity (+0xC);
 * 48 frames */
ORIG(0x06091F2C) void x014_ember_step(u8 *r)
{
    s32 *p = (s32 *)r;
    MEM16(0x0609A3AA) = MEM16(0x0609D3B0 + ((MEMS16(r + 0x36) + MEMS16(r + 0x46)) & 7) * 2);
    x014_billboard(p, 0x0609A3AA, 0, MEMS32(r + 0x50), MEMS32(r + 0x50));
    MEM32(r + 0x50) = s1st_mulfx(MEMS32(r + 0x50), 0xF70A);
    p[0] += p[3];
    p[1] += p[4];
    p[2] += p[5];
    if (MEMS16(r + 0x36) == 47)
        MEM32(r + 0x38) = 0;
}

/* an ember at pos, thrown out (up 0.15-0.25, sideways within 0.1) at a random phase */
ORIG(0x06091FAC) u8 *x014_ember_new(s32 *pos)
{
    u8 *r = x014_spreff_new(0x06091F2C);
    if (r) {
        ((s32 *)r)[0] = pos[0];
        ((s32 *)r)[1] = pos[1];
        ((s32 *)r)[2] = pos[2];
        ((s32 *)r)[3] = s1st_mulfx(s1st_rand16() + -0x8000, 0x3333);
        ((s32 *)r)[4] = s1st_mulfx(s1st_rand16(), 0x1999) + 0x2666;
        ((s32 *)r)[5] = s1st_mulfx(s1st_rand16() + -0x8000, 0x3333);
        MEM16(r + 0x46) = s1st_rand_below(8);
        MEM32(r + 0x50) = 0x17FFF;
    }
    return r;
}

/* a rising spark's frame: growing for 8 frames, then rising in a wave; picture 0, 1 (frames 50-52), 2 (53-55);
 * 56 frames */
ORIG(0x0609204C) void x014_rise_step(u8 *r)
{
    s32 v[3];
    s32 f = MEMS16(r + 0x36), dx, dy, size, k;
    if (f <= 7) {
        dx = 0;
        dy = 0;
        size = (s16)f * 0x1FFF / 8;
    } else {
        k = f - 8;
        dx = s1st_mulfx(s1st_057E0((s16)(k * 0xA00)), k * 0x1400);
        dy = k * -0x3800;
        size = 0x1FFF;
    }
    MEM16(0x0609A3B4) = MEM16(0x0609D3D0);
    if (MEMS16(r + 0x36) == 50)
        MEM16(0x0609A3B4) = MEM16(0x0609D3D2);
    if (MEMS16(r + 0x36) == 51)
        MEM16(0x0609A3B4) = MEM16(0x0609D3D2);
    if (MEMS16(r + 0x36) == 52)
        MEM16(0x0609A3B4) = MEM16(0x0609D3D2);
    if (MEMS16(r + 0x36) == 53)
        MEM16(0x0609A3B4) = MEM16(0x0609D3D4);
    if (MEMS16(r + 0x36) == 54)
        MEM16(0x0609A3B4) = MEM16(0x0609D3D4);
    if (MEMS16(r + 0x36) == 55)
        MEM16(0x0609A3B4) = MEM16(0x0609D3D4);
    v[0] = ((s32 *)r)[0] + dx;
    v[1] = ((s32 *)r)[1] + dy;
    v[2] = ((s32 *)r)[2];
    x014_billboard(v, 0x0609A3B4, 0, size * 24, size * 24);
    if (MEMS16(r + 0x36) == 55)
        MEM32(r + 0x38) = 0;
}

/* a rising spark near pos (up to 3 x 0.5 away at a random heading) */
ORIG(0x06092164) u8 *x014_rise_new(s32 *pos)
{
    u8 *r = x014_spreff_new(0x0609204C);
    s32 d;
    if (r) {
        d = s1st_rand16();
        d = d * 2 + d;
        s1st_145F0(pos, (s16)s1st_rand16(), d, (s32 *)r);
    }
    return r;
}

/* a dot's frame; 16 frames */
ORIG(0x060921B8) void x014_dot_step(u8 *r)
{
    MEM16(0x0609A3BE) = MEM16(0x0609D422);
    x014_billboard((s32 *)r, 0x0609A3BE, 0, 0x2FFE8, 0x2FFE8);
    if (MEMS16(r + 0x36) == 15)
        MEM32(r + 0x38) = 0;
}

/* a dot near pos */
ORIG(0x060921F8) u8 *x014_dot_new(s32 *pos)
{
    u8 *r = x014_spreff_new(0x060921B8);
    s32 d;
    if (r) {
        d = s1st_rand16();
        d = d * 2 + d;
        s1st_145F0(pos, (s16)s1st_rand16(), d, (s32 *)r);
    }
    return r;
}

/* a drop's frame: rising 0.75 a frame in a wave, its picture cycling every 2 frames; 46 frames */
ORIG(0x0609224C) void x014_drop_step(u8 *r)
{
    s32 v[3];
    s32 f = MEMS16(r + 0x36);
    s32 dy = (s16)f * (s16)0xD000;
    s32 dx = s1st_mulfx(s1st_057E0((s16)((s16)f * 0xA00)), f << 12);
    MEM16(0x0609A3C8) = MEM16(0x0609D3A0 + (MEM16(r + 0x36) & 6));
    v[0] = ((s32 *)r)[0] + dx;
    v[1] = ((s32 *)r)[1] + dy;
    v[2] = ((s32 *)r)[2];
    x014_billboard(v, 0x0609A3C8, 0, 0x2FFE8, 0x2FFE8);
    if (MEMS16(r + 0x36) == 45)
        MEM32(r + 0x38) = 0;
}

/* a drop near pos */
ORIG(0x060922E8) u8 *x014_drop_new(s32 *pos)
{
    u8 *r = x014_spreff_new(0x0609224C);
    s32 d;
    if (r) {
        d = s1st_rand16();
        d = d * 2 + d;
        s1st_145F0(pos, (s16)s1st_rand16(), d, (s32 *)r);
    }
    return r;
}

/* a beam's frame: the quad {a, b, c, d} (+0, +0xC, +0x18, +0x24) drawn with b moving to c and a to d over 6 frames */
ORIG(0x0609233C) void x014_beam_step(u8 *r)
{
    s32 *p = (s32 *)r;
    s32 q[12];
    s32 f = MEMS16(r + 0x36);
    MEM16(0x0609A3D2) = MEM16(r + 0x44);
    q[9] = p[0] + (p[9] - p[0]) * (f + 1) / 6;
    q[10] = p[1] + (p[10] - p[1]) * (f + 1) / 6;
    q[11] = p[2] + (p[11] - p[2]) * (f + 1) / 6;
    q[0] = p[3] + (p[6] - p[3]) * f / 6;
    q[1] = p[4] + (p[7] - p[4]) * f / 6;
    q[2] = p[5] + (p[8] - p[5]) * f / 6;
    q[3] = p[6];
    q[4] = p[7];
    q[5] = p[8];
    q[6] = p[9];
    q[7] = p[10];
    q[8] = p[11];
    x014_quad_draw(q, 0x0609A3D2);
    if (MEMS16(r + 0x36) == 5)
        MEM32(r + 0x38) = 0;
}

/* a beam over the quad a, b, c, d in colour ramp k (the ramp's handle then set to ramp 0's) */
ORIG(0x0609242C) u8 *x014_beam_new(s32 k, s32 *a, s32 *b, s32 *c, s32 *d)
{
    u8 *r = x014_spreff_new(0x0609233C);
    s32 *p = (s32 *)r;
    if (r) {
        p[0] = a[0];
        p[1] = a[1];
        p[2] = a[2];
        p[3] = b[0];
        p[4] = b[1];
        p[5] = b[2];
        p[6] = c[0];
        p[7] = c[1];
        p[8] = c[2];
        p[9] = d[0];
        p[10] = d[1];
        p[11] = d[2];
        MEM16(r + 0x44) = MEM16(0x0609D3C0 + k * 2);
        MEM16(r + 0x44) = MEM16(0x0609D3C0);
    }
    return r;
}

/* ---- a ribbon: 33 segments turned 1/32 turn apart about +0x18 (angles +0x24, +0x28, +0x2C, +0x4A), its inner and
 * outer radii growing from +0 to +4 over +8 frames from frame +0x44 and from +0xC to +0x10 over +0x14 frames from
 * +0x46; +0x48 its picture, +0x4C 1 or 2 a wave on the radii; ended when both have grown ------------------------ */
ORIG(0x060924B0) void x014_ribbon_step(u8 *r)
{
    s32 *p = (s32 *)r;
    s32 p0[3], p1[3], scr[8];
    s32 i, t, n1, n2, f, e0, e1, z0, z1, pza, pzb, d;
    s32 ax, ay, az, ay2, wa, wb;
    s32 done0 = 0, done1 = 0;
    n1 = p[2];
    if (!n1)
        return;
    n2 = p[5];
    if (!n2)
        return;
    pzb = 0;
    pza = 0;
    f = MEMS16(r + 0x36);
    t = f - (MEMS16(r + 0x44) - 1);
    if (t > n1)
        t = n1;
    if (t < 0)
        t = 0;
    e0 = p[0] + s1st_div((p[1] - p[0]) * t, n1);
    if (t == n1)
        done0 = 1;
    t = f - (MEMS16(r + 0x46) - 1);
    if (t > n2)
        t = n2;
    if (t < 0)
        t = 0;
    e1 = p[3] + s1st_div((p[4] - p[3]) * t, n2);
    if (t == n2)
        done1 = 1;
    MEM16(0x0609A3DC) = MEM16(r + 0x48);
    ax = (s16)p[9];
    ay = (s16)p[10];
    az = (s16)p[11];
    ay2 = MEMS16(r + 0x4A);
    wa = 0;
    wb = 0;
    for (i = 0; i <= 32; i++) {
        s1st_15676();
        s1st_055BC(p[6], p[7], p[8]);
        s1st_09A64(ax);
        s1st_09ADC(ay);
        s1st_09B54((s16)(az + (i << 11)));
        s1st_09ADC(ay2);
        s1st_09BCC(e0, 0, 0, p0);
        s1st_09BCC(e1, 0, 0, p1);
        if (p[19] == 0) {
            s1st_09BCC(e0, 0, 0, p0);
            s1st_09BCC(e1, 0, 0, p1);
        } else if (p[19] == 1) {
            s1st_09BCC(s1st_mulfx(e0 / 16, s1st_057E0((s16)wb)) + e0, 0, 0, p0);
            s1st_09BCC(s1st_mulfx(e1 / 16, s1st_sin((s16)wb)) + e1, 0, 0, p1);
        } else {
            s1st_09BCC(s1st_mulfx(e0 / 4, s1st_057E0((s16)wa)) + e0, 0, 0, p0);
            s1st_09BCC(s1st_mulfx(e1 / 4, s1st_sin((s16)wa)) + e1, 0, 0, p1);
        }
        s1st_15650();
        z1 = s1st_CA84(p1, scr);
        z0 = s1st_CA84(p0, scr + 2);
        if (i && z1 && z0 && pza && pzb) {
            z1 = (z0 + z1 + pza + pzb) / 4;
            d = z1;
            if (MEM32(0x0601621C))
                d *= 8;
            s1st_05708(scr, d + x014_z_bias(), 0x0609A3DC);
        }
        pzb = z1;
        scr[6] = scr[0];
        scr[7] = scr[1];
        scr[4] = scr[2];
        scr[5] = scr[3];
        pza = z0;
        wa += 0x2800;
        wb += 0x3000;
    }
    if (done0 && done1)
        p[14] = 0;
}

/* a ribbon about pos: radii a0 to a1 over n1 frames from frame s1, b0 to b1 over n2 from s2, colour ramp k & 7 */
ORIG(0x06092854) u8 *x014_ribbon_new(s32 *pos, s32 a0, s32 a1, s32 n1, s32 s1, s32 b0, s32 b1, s32 n2, s32 s2, s32 k)
{
    u8 *r = x014_spreff_new(0x060924B0);
    s32 *p = (s32 *)r;
    if (r) {
        p[0] = a0;
        p[1] = a1;
        p[2] = n1;
        MEM16(r + 0x44) = s1;
        p[3] = b0;
        p[4] = b1;
        p[5] = n2;
        MEM16(r + 0x46) = s2;
        p[6] = pos[0];
        p[7] = pos[1];
        p[8] = pos[2];
        MEM16(r + 0x48) = MEM16(0x0609D3C0 + (k & 7) * 2);
        p[9] = 0;
        p[10] = 0;
        p[11] = 0;
        MEM16(r + 0x4A) = 0;
        p[19] = 0;
    }
    return r;
}

/* a ribbon's angles */
ORIG(0x060928F4) void x014_ribbon_turn(u8 *r, s32 ax, s32 ay, s32 az, s32 ay2)
{
    if (r) {
        ((s32 *)r)[9] = (s16)ax;
        ((s32 *)r)[10] = (s16)ay;
        ((s32 *)r)[11] = (s16)az;
        MEM16(r + 0x4A) = (s16)ay2;
    }
}

/* a streak's frame: a line from a towards b (+0, +0xC), its head reaching b over +0x44 frames, its tail +0x48 frames
 * behind; colours +0x4A, +0x4C */
ORIG(0x06092914) void x014_streak_step(u8 *r)
{
    s32 *p = (s32 *)r;
    s32 q[12];
    s32 n = MEMS16(r + 0x44), lag = MEMS16(r + 0x48), t, s;
    if (!n)
        return;
    t = MEMS16(r + 0x36) + 1;
    if (t > n)
        t = n;
    if (t < 0)
        t = 0;
    s = s1st_div(t << 16, n);
    q[0] = p[0] + s1st_mulfx(p[3] - p[0], s);
    q[1] = p[1] + s1st_mulfx(p[4] - p[1], s);
    q[2] = p[2] + s1st_mulfx(p[5] - p[2], s);
    t = MEMS16(r + 0x36) - lag;
    if (t > n)
        t = n;
    if (t < 0)
        t = 0;
    s = s1st_div(t << 16, n);
    q[3] = p[0] + s1st_mulfx(p[3] - p[0], s);
    q[4] = p[1] + s1st_mulfx(p[4] - p[1], s);
    q[5] = p[2] + s1st_mulfx(p[5] - p[2], s);
    q[8] = q[5];
    q[11] = q[5];
    q[6] = q[3];
    q[9] = q[3];
    q[7] = q[4];
    q[10] = q[4];
    MEM16(0x0609A3E6 + 4) = MEM16(r + 0x4A);
    MEM16(0x0609A3E6 + 6) = MEM32(r + 0x4C);
    x014_quad_draw(q, 0x0609A3E6);
    if (MEMS16(r + 0x36) == n + lag - 1)
        MEM32(r + 0x38) = 0;
}

/* a streak from a to b in colour c (the gouraud table *0x0609D418), started after delay frames */
ORIG(0x06092A44) u8 *x014_streak_new(s32 *a, s32 *b, s32 c, s32 delay)
{
    u8 *r = x014_spreff_new(0x06092914);
    s32 *p = (s32 *)r;
    if (r) {
        p[0] = a[0];
        p[1] = a[1];
        p[2] = a[2];
        p[3] = b[0];
        p[4] = b[1];
        p[5] = b[2];
        MEM16(r + 0x34) = delay;
        MEM16(r + 0x44) = 4;
        MEM16(r + 0x48) = 4;
        MEM16(r + 0x4A) = c;
        MEM32(r + 0x4C) = MEM16(0x0609D418);
    }
    return r;
}

/* a shard's frame: its tail (+0xC) drawn after its head by +0x18, its head moved by its velocity (+0x24, slowed by
 * +0x4C, +0x50 added to y), drawn as a diamond of width (tail - head) / +0x4A; ended at frame +0x48 */
ORIG(0x06092AB8) void x014_shard_step(u8 *r)
{
    s32 *p = (s32 *)r;
    s32 q[12], m[3];
    s32 k, dx, dy;
    x014_lerp3(p + 3, p, p[6], p[6], p[6], p + 3);
    p[0] += p[9];
    p[1] += p[10];
    p[2] += p[11];
    k = p[19];
    p[9] = s1st_mulfx(p[9], k);
    p[10] = p[20] + s1st_mulfx(p[10], k);
    p[11] = s1st_mulfx(p[11], k);
    x014_lerp3(p, p + 3, 0xCCCC, 0xCCCC, 0xCCCC, m);
    dx = s1st_div(p[3] - p[0], MEMS16(r + 0x4A));
    dy = s1st_div(p[4] - p[1], MEMS16(r + 0x4A));
    q[0] = p[0];
    q[1] = p[1];
    q[2] = p[2];
    q[6] = p[3];
    q[7] = p[4];
    q[8] = p[5];
    q[3] = m[0] + dy;
    q[4] = m[1] + dx;
    q[5] = m[2];
    q[9] = m[0] - dy;
    q[10] = m[1] - dx;
    q[11] = m[2];
    MEM16(0x0609A3F0 + 4) = MEM16(r + 0x44);
    MEM16(0x0609A3F0 + 6) = MEM16(0x0609D41C);
    x014_quad_draw(q, 0x0609A3F0);
    if (MEMS16(r + 0x36) == MEMS16(r + 0x48))
        MEM32(r + 0x38) = 0;
}

/* a shard from pos in colour k (x014_spreff_tex), thrown at a random angle at 6-12 a frame; kind 0 long-lived and
 * falling, 1 short, else medium */
ORIG(0x06092BF4) u8 *x014_shard_new(s32 *pos, s32 k, s32 kind)
{
    u8 *r = x014_spreff_new(0x06092AB8);
    s32 *p = (s32 *)r;
    s32 a, v;
    if (r) {
        a = (s16)s1st_rand16();
        v = s1st_rand16() + 0x10000;
        v = (v * 2 + v) * 2;
        p[0] = pos[0];
        p[1] = pos[1];
        p[2] = pos[2];
        p[3] = pos[0];
        p[4] = pos[1];
        p[5] = pos[2];
        MEM16(r + 0x44) = x014_spreff_tex(k);
        if (kind == 0) {
            MEM16(r + 0x48) = 8;
            MEM16(r + 0x4A) = 32;
            p[19] = 0x8000;
            p[20] = 0x4CCC;
            p[6] = 0x9999;
        } else if (kind == 1) {
            MEM16(r + 0x48) = 4;
            MEM16(r + 0x4A) = 32;
            p[19] = 0x6666;
            p[20] = 0;
            p[6] = 0x147A;
        } else {
            MEM16(r + 0x48) = 6;
            MEM16(r + 0x4A) = 14;
            p[19] = 0xC000;
            p[20] = 0;
            p[6] = 0xCCCC;
        }
        p[9] = s1st_mulfx(v, s1st_sin(a));
        p[10] = s1st_mulfx(v, s1st_057E0(a));
        p[11] = s1st_mulfx(v, s1st_sin((s16)s1st_rand16()));
    }
    return r;
}

/* n colours (15-bit) from src to dst with their red, green and blue scaled by rs, gs, bs (16.16, 31 at most; a
 * product of 128 or more wraps as a signed byte); nothing calls it */
ORIG(0x06092D48) void x014_pal_scale(u16 *src, u16 *dst, s32 n, s32 rs, s32 gs, s32 bs)
{
    s8 tr[32], tg[32], tb[32];
    s32 i;
    u32 c;
    for (i = 0; i <= 31; i++) {
        tr[i] = s1st_mulfx(i, rs);
        if (tr[i] > 31)
            tr[i] = 31;
        tg[i] = s1st_mulfx(i, gs);
        if (tg[i] > 31)
            tg[i] = 31;
        tb[i] = s1st_mulfx(i, bs);
        if (tb[i] > 31)
            tb[i] = 31;
    }
    for (i = 0; i < n; i++) {
        c = *src++;
        *dst++ = (tb[(c >> 10) & 31] << 10) | (tg[(c >> 5) & 31] << 5) | 0x8000 | tr[c & 31];
    }
}

/* ---- the pulses: four colours fading between two (records of 24 bytes at 0x0609D430: {+0 the colour now as r, g,
 * b words, +6 from, +0xC to, +0x12 frames (0 stopped), +0x14 the frame, +0x16 nonzero once, 0 there and back for
 * ever}), a task stepping them --------------------------------------------------------------------------------- */

ORIG(0x06092E44) void x014_pulse_set(s32 k, u32 from, u32 to, s32 n, s32 once)
{
    u8 *e = (u8 *)0x0609D430 + k * 24;
    MEM16(e + 6) = from & 31;
    MEM16(e + 8) = (from >> 5) & 31;
    MEM16(e + 10) = (from >> 10) & 31;
    MEM16(e + 12) = to & 31;
    MEM16(e + 14) = (to >> 5) & 31;
    MEM16(e + 16) = (to >> 10) & 31;
    MEM16(e + 18) = n;
    MEM16(e + 20) = 0;
    MEM16(e + 22) = (s16)once;
}

/* pulse k's colour now (15-bit) */
ORIG(0x06092EC4) u32 x014_pulse_colour(s32 k)
{
    u8 *e = (u8 *)0x0609D430 + k * 24;
    return ((MEM16(e + 4) & 31) << 10) | ((MEM16(e + 2) & 31) << 5) | (MEM16(e) & 31) | 0x8000;
}

ORIG(0x06092F04) void x014_pulse_task(void)
{
    s32 k, t, n, d, s;
    u8 *e;
    for (k = 0; k <= 3; k++) {
        e = (u8 *)0x0609D430 + k * 24;
        if (!MEM16(e + 18))
            continue;
        t = (s16)(MEM16(e + 20) + 1);
        MEM16(e + 20) = t;
        if (MEM16(e + 22)) {
            n = MEMS16(e + 18);
            s = s1st_div(t << 16, n);
            if (n == t)
                MEM16(e + 18) = 0;
        } else {
            n = MEMS16(e + 18);
            d = t * 2 - n;
            if (d < 0)
                d = n - t * 2;
            s = s1st_div(d << 16, n);
            if (MEMS16(e + 20) == MEMS16(e + 18))
                MEM16(e + 20) = 0;
        }
        MEM16(e) = MEMS16(e + 6) + (s16)(((MEMS16(e + 12) - MEMS16(e + 6)) * s) >> 16);
        MEM16(e + 2) = MEMS16(e + 8) + (s16)(((MEMS16(e + 14) - MEMS16(e + 8)) * s) >> 16);
        MEM16(e + 4) = MEMS16(e + 10) + (s16)(((MEMS16(e + 16) - MEMS16(e + 10)) * s) >> 16);
    }
}

ORIG(0x06092FF8) void x014_pulse_init(void)
{
    s32 k;
    for (k = 0; k <= 3; k++)
        MEM16(0x0609D430 + k * 24 + 18) = 0;
    s1st_task_add(0x06092F04, 0);
}

/* a value's step towards its target ({+0 now, +4 to, +8 from, +0xC frames (0 stopped), +0xE the frame}): 1 while it
 * runs; nothing calls it */
ORIG(0x0609302C) s32 x014_tween_step(s32 *v)
{
    u8 *b = (u8 *)v;
    s32 t;
    if (!MEM16(b + 12))
        return 0;
    t = (s16)(MEM16(b + 14) + 1);
    MEM16(b + 14) = t;
    v[0] = v[2] + s1st_div((v[1] - v[2]) * t, MEMS16(b + 12));
    if (MEMS16(b + 12) == MEMS16(b + 14))
        MEM16(b + 12) = 0;
    return 1;
}

/* a value's step started: from its value now to `to` over n frames; nothing calls it */
ORIG(0x06093088) void x014_tween_set(s32 *v, s32 to, s32 n)
{
    s32 now;
    if (v) {
        now = v[0];
        v[1] = to;
        v[2] = now;
        MEM16((u8 *)v + 12) = n;
        MEM16((u8 *)v + 14) = 0;
    }
}

/* ---- the floor: a stage-less battle's ground, a 15 x 14 grid of quads -------------------------------------- */

/* the floor's colour table (two rows of 128 at *0x0609CF58): row 0 a green-blue ramp with a red ripple every 32
 * entries, row 1 grey, darker on the even entries */
ORIG(0x060930A4) void x014_floor_colours(void)
{
    s32 j, i, r, g, b;
    for (j = 0; j <= 1; j++)
        for (i = 0; i <= 127; i++) {
            if (j == 0) {
                g = (i - 48) / 2;
                if (g < 0)
                    g = 0;
                if (g > 31)
                    g = 31;
                b = i / 4 + (i % 2 + 8);
                if (b > 31)
                    b = 31;
                if (b < 0)
                    b = 0;
                r = i % 32 - 16;
                if (r < 0)
                    r = 16 - i % 32;
                if (r * 4 >= b)
                    r = b / 4;
            } else {
                b = i / 4 + 7;
                if (b > 31)
                    b = 31;
                if (!(i & 1))
                    b -= 2;
                r = i / 4 + 3;
                if (r > 31)
                    r = 31;
                if (!(i & 1))
                    r -= 2;
                g = i / 4 + 6;
                if (g > 31)
                    g = 31;
                if (!(i & 1))
                    g -= 2;
            }
            MEM16(MEM32(0x0609CF58) + (j * 128 + i) * 2) = ((b & 31) << 10 | (g & 31) << 5 | (r & 31)) | 0x8000;
        }
}

/* the floor texture's animation (s1st_15174's function, its record 0x0609A460 holding two tables of 256 {x, colour}
 * words, +0 and +0x14): mode 0 both reset (+0x14's to {0xFD, 0x80}, its first to {0, 16}; +0's x random in
 * -1023..1024, colour 0); every tenth call one random entry of +0 a random colour 0xB40 + 64 n */
ORIG(0x06093200) void x014_floor_anim(u8 *o, s32 mode)
{
    s32 i, a, b;
    if (mode == 0) {
        for (i = 0; i <= 255; i++) {
            MEM16(MEM32(o + 20) + i * 4) = 0xFD;
            MEM16(MEM32(o + 20) + i * 4 + 2) = 0x80;
        }
        MEM16(MEM32(o + 20)) = 0;
        MEM16(MEM32(o + 20) + 2) = 16;
        for (i = 0; i <= 255; i++) {
            MEM16(MEM32(o) + i * 4) = (s1st_rand16() & 0x7FF) - 1023;
            MEM16(MEM32(o) + i * 4 + 2) = 0;
        }
    } else if (mode % 10 == 0) {
        a = s1st_rand16();
        b = s1st_rand16();
        MEM16(MEM32(o) + a % 256 * 4 + 2) = ((b & 31) << 6) + 0xB40;
    }
}

/* the floor set up: work memory from 0x06080000 (0x06084000 while *0x0609D0BC is 0) for its attributes, 240 points
 * (15 rows of 16, 32 apart), 210 quads and the colour table (the size used printed at (10, 12)), the model data
 * 0x0609D490; each quad's texture by its side's terrain (*0x0609D0BC the near half, *0x0609D165 the far: 0x225 /
 * 0x224, or 0x257 / 0x256, the other side's when 0); the animated texture registered once (*0x0609A518), with a
 * second for terrain 2 */
ORIG(0x060932F0) void x014_floor_init(void)
{
    u32 a;
    s32 i, j, k, v, x, tex, h;
    u8 *e;
    if (MEM8(0x0609D0BC)) {
        a = 0x06080000;
        MEM16(0x0609CF5C) = 0x225;
        MEM16(0x0609CF5E) = 0x224;
    } else {
        a = 0x06084000;
        MEM16(0x0609CF5C) = 0x257;
        MEM16(0x0609CF5E) = 0x256;
    }
    if (MEM8(0x0609D0BC) != MEM8(0x0609D165) && MEM8(0x0609D0BC) && MEM8(0x0609D165))
        MEM16(0x0609CF60) = 1;
    else
        MEM16(0x0609CF60) = 0;
    MEM32(0x0609CF44) = a;
    a += 0x9D8;
    MEM32(0x0609CF48) = a;
    a += 0xC00;
    MEM32(0x0609CF4C) = a;
    a += 0x1068;
    MEM32(0x0609CF50) = a;
    a += 0x400;
    MEM32(0x0609CF54) = a;
    a += 0x400;
    MEM32(0x0609CF58) = a;
    a += 0x200;
    s1st_print_hex(a - MEM32(0x0609CF44), s1st_text_cell(10, 12));
    for (i = 0; i <= 209; i++) {
        e = (u8 *)MEM32(0x0609CF4C) + i * 20;
        v = (s16)(i / 15 * 16 + i % 15);
        MEM16(e + 12) = v;
        MEM16(e + 14) = v + 1;
        MEM16(e + 16) = v + 17;
        MEM16(e + 18) = v + 16;
        MEM32(e) = 0;
        MEM32(e + 4) = 0xFFFF0000;
        MEM32(e + 8) = 0;
    }
    MEM32(0x0609D490) = MEM32(0x0609CF48);
    MEM32(0x0609D494) = 240;
    MEM32(0x0609D498) = MEM32(0x0609CF4C);
    MEM32(0x0609D49C) = 210;
    MEM32(0x0609D4A0) = MEM32(0x0609CF44);
    for (i = 0; i <= 209; i++) {
        MEM8(MEM32(0x0609CF44) + i * 12) = 0;
        MEM8(MEM32(0x0609CF44) + i * 12 + 1) = 70;
        if (i > 104) {
            if (MEM8(0x0609D165) == 0)
                tex = MEM8(0x0609D0BC) == 1 ? MEM16(0x0609CF5C) : MEM16(0x0609CF5E);
            else
                tex = MEM8(0x0609D165) == 2 ? MEM16(0x0609CF5E) : MEM16(0x0609CF5C);
        } else {
            if (MEM8(0x0609D0BC) == 0)
                tex = MEM8(0x0609D165) == 1 ? MEM16(0x0609CF5C) : MEM16(0x0609CF5E);
            else
                tex = MEM8(0x0609D0BC) == 2 ? MEM16(0x0609CF5E) : MEM16(0x0609CF5C);
        }
        e = (u8 *)MEM32(0x0609CF44) + i * 12;
        MEM16(e + 2) = tex;
        MEM16(e + 4) = 0x14A8;
        MEM16(e + 6) = 0;
        MEM16(e + 8) = 0;
        MEM16(e + 10) = 2;
    }
    for (j = 0; j <= 14; j++)
        for (k = 0, x = -0xF00000; k <= 15; k++, x += 0x200000) {
            s32 *pt = (s32 *)(MEM32(0x0609CF48) + (j * 16 + k) * 12);
            pt[0] = x;
            pt[1] = 0;
            pt[2] = (j - 7) * 0x100000;
        }
    x014_floor_colours();
    MEM32(0x0609A460) = MEM32(0x0609CF50);
    MEM32(0x0609A460 + 20) = MEM32(0x0609CF54);
    MEM32(0x0609A488) = MEM32(0x0609CF50);
    MEM32(0x0609A4C4) = MEM32(0x0609CF50);
    MEM32(0x0609A488 + 4) = MEM32(0x0609CF58);
    MEM32(0x0609A4C4 + 4) = MEM32(0x0609CF58) + 0x100;
    MEM32(0x0609A488 + 8) = MEM32(0x0609CF50);
    MEM32(0x0609A4C4 + 8) = MEM32(0x0609CF50);
    if (MEM32(0x0609A518) != 0xFFFFFFFF)
        return;
    MEM32(0x0609A488 + 48) = s1st_handle_layout(MEM16(0x0609CF5C), 32, 32, 1, 0, 16);
    MEM32(0x0609A518) = s1st_15174(17, 0x0609A460, 0x06093200, 1);
    s1st_152A0(34, 0x0609A488, 0);
    if (MEM8(0x0609D0BC) == 2 || MEM8(0x0609D165) == 2) {
        h = 0x1F5;
        s1st_152A0(34, 0x0609A4C4, 0);
        s1st_handle_layout(MEM16(0x0609CF5E), 32, 32, 1, 0, 16);
        if (MEM8(0x0609D0BC) != 2)
            h += 50;
        MEM32(0x0609A4C4 + 48) = s1st_handle_layout(h + 1, 32, 32, 1, 0, 16);
        s1st_152A0(51, 0x0609A500, 0);
        MEM32(0x0609A500) = s1st_13BEC(h);
        MEM32(0x0609A500 + 4) = MEM32(0x0609A4C4 + 48);
        MEM32(0x0609A500 + 8) = s1st_13BEC(MEM16(0x0609CF5E));
        MEM32(0x0609A500 + 12) = 0x400;
        MEM32(0x0609A500 + 16) = 0;
        MEM32(0x0609A500 + 20) = 0;
    }
}

/* the floor drawn: its points' heights from the animated table (*0x0609CF50; x 0x80 for terrain 1, else x 32), each
 * half by its side's terrain (the other side's when 0), the middle row flat when the terrains differ; with one side
 * stage-less, its edge rows flat, the near edge's 15 posts (0x0609A44C) and the floor 111 nearer or further */
ORIG(0x060936A8) void x014_floor_draw(void)
{
    s32 i, k, z = 0;
    s1st_C7D4(50);
    s1st_15620();
    if (MEMS8(0x0609D0BC) == 1 || (MEMS8(0x0609D0BC) == 0 && MEMS8(0x0609D165) == 1))
        k = 0x80;
    else
        k = 32;
    for (i = 0; i <= 127; i++)
        ((s32 *)(MEM32(0x0609CF48) + i * 12))[1] = MEMS16(MEM32(0x0609CF50) + i * 4) * k;
    if (MEM16(0x0609CF60))
        for (i = 0; i <= 15; i++)
            MEM32(MEM32(0x0609CF48) + i * 12 + 0x544) = 0;
    if (MEMS8(0x0609D165) == 1 || (MEMS8(0x0609D165) == 0 && MEMS8(0x0609D0BC) == 1))
        k = 0x80;
    else
        k = 32;
    for (i = 0; i <= 111; i++)
        MEM32(MEM32(0x0609CF48) + i * 12 + 0x604) = MEMS16(MEM32(0x0609CF50) + i * 4) * k;
    if (MEM8(0x0609D0BC) && MEM8(0x0609D165))
        s1st_156F0(0x10000, 0x10000, 0x20000);
    else {
        for (i = 0; i <= 15; i++) {
            MEM32(MEM32(0x0609CF48) + i * 12 + 4) = 0;
            MEM32(MEM32(0x0609CF48) + i * 12 + 0xA84) = 0;
        }
        z = MEM8(0x0609D0BC) ? 0xFF910000 : 0x6F0000;
        s1st_15620();
        if (MEM8(0x0609D165))
            s1st_156F0(0x10000, 0x10000, 0xFFFF0000);
        s1st_055BC(0xFF200000, 0x10000, 0);
        for (i = 0; i <= 14;) {
            s1st_15740(0x0609A44C);
            i++;
            s1st_055BC(0x200000, 0, 0);
        }
        s1st_15650();
    }
    s1st_055BC(0, 0, z);
    s1st_15740(0x0609D490);
    s1st_15650();
    s1st_C7D4(10);
}

/* the floor's animated texture not registered */
ORIG(0x060938AC) void x014_floor_reset(void)
{
    MEM32(0x0609A518) = 0xFFFFFFFF;
}

/* the floor's animated texture removed, its handle freed */
ORIG(0x060938B8) void x014_floor_free(void)
{
    u32 t = MEM32(0x0609A518);
    if (t != 0xFFFFFFFF) {
        s1st_152E8(t);
        s1st_139F8(MEM16(0x0609CF5C));
        MEM32(0x0609A518) = 0xFFFFFFFF;
    }
}

/* ---- a model's parts and points (a model: +0x10 its parts, +0x20 position, +0x2C scale, +0x38 rotation (3 words),
 * +0x90-0xD4 points 9, 1, 32, 16, 17 and 48 kept) -------------------------------------------------------------- */

/* the model's placement (position, rotation z, y, x, scale) applied to the matrix */
ORIG(0x060938F0) void x014_model_matrix(u8 *m)
{
    s32 t;
    if (!m)
        return;
    s1st_055BC(MEM32(m + 32), MEM32(m + 36), MEM32(m + 40));
    t = MEMS16(m + 60);
    if (t)
        s1st_09B54(t);
    t = MEMS16(m + 58);
    if (t)
        s1st_09ADC(t);
    t = MEMS16(m + 56);
    if (t)
        s1st_09A64(t);
    s1st_156F0(MEM32(m + 44), MEM32(m + 48), MEM32(m + 52));
}

/* a part's callback (x014_98410): the part numbered *0x0609CF68's point (+0xC; 0 and 0x80 its matrix's origin) into
 * *0x0609CF64 */
ORIG(0x0609395C) void x014_point_cb(u8 *part)
{
    u32 c = part[0];
    if (c != MEM32(0x0609CF68))
        return;
    if (c == 0 || c == 0x80)
        s1st_0D198(MEM32(0x0609CF64));
    else
        s1st_09BCC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20), (s32 *)MEM32(0x0609CF64));
}

/* export 28: a model's point k (searched in its parts; else point 9 kept, else its parts' origin) */
ORIG(0x060939AC) void x014_model_point(u8 *m, s32 k, s32 *out)
{
    u32 v;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    if (!m || !MEM32(m + 16))
        return;
    out[0] = 0xF0F0F0F0;
    MEM32(0x0609CF64) = (u32)out;
    MEM32(0x0609CF68) = k;
    s1st_15676();
    x014_model_items_placed(m, 0x0609395C);
    s1st_15650();
    if (out[0] != (s32)0xF0F0F0F0)
        return;
    v = MEM32(m + 0x90);
    if (v != 0xF0F0F0F0) {
        out[0] = v;
        out[1] = MEM32(m + 0x94);
        out[2] = MEM32(m + 0x98);
        return;
    }
    s1st_15676();
    x014_model_matrix(m);
    v = MEM32(m + 16);
    s1st_09BCC(MEM32(v + 16), MEM32(v + 20), MEM32(v + 24), out);
    s1st_15650();
}

/* a model's point k: points 9, 1, 32, 16, 17 and 48 (or 0x81) as kept, others as x014_model_point */
ORIG(0x06093A60) void x014_model_pt(u8 *m, s32 k, u8 *outp)
{
    s32 *out = (s32 *)outp;
    u32 o, v;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    if (!m || !MEM32(m + 16))
        return;
    if (k == 9)
        o = 0x90;
    else if (k == 1)
        o = 0x9C;
    else if (k == 32)
        o = 0xA8;
    else if (k == 16)
        o = 0xB4;
    else if (k == 17)
        o = 0xC0;
    else if (k == 48 || k == 0x81)
        o = 0xCC;
    else
        o = 0;
    if (o) {
        out[0] = MEM32(m + o);
        out[1] = MEM32(m + o + 4);
        out[2] = MEM32(m + o + 8);
    } else {
        out[0] = 0xF0F0F0F0;
        MEM32(0x0609CF64) = (u32)out;
        MEM32(0x0609CF68) = k;
        s1st_15676();
        x014_model_items_placed(m, 0x0609395C);
        s1st_15650();
    }
    if (out[0] != (s32)0xF0F0F0F0)
        return;
    v = MEM32(m + 0x90);
    if (v != 0xF0F0F0F0) {
        out[0] = v;
        out[1] = MEM32(m + 0x94);
        out[2] = MEM32(m + 0x98);
        return;
    }
    s1st_15676();
    x014_model_matrix(m);
    v = MEM32(m + 16);
    s1st_09BCC(MEM32(v + 16), MEM32(v + 20), MEM32(v + 24), out);
    s1st_15650();
}

/* a model's centre: point 1 when it has one, else point 9 */
ORIG(0x06093BB4) void x014_model_mid(u8 *m, u8 *out)
{
    x014_model_pt(m, x014_part_count(m, 1) ? 1 : 9, out);
}

/* ---- bounds: *0x0609CF6C the least corner, *0x0609CF70 the greatest ---------------------------------------- */

/* a point list's ({+0 points, +4 count}) points through the matrix, the bounds stretched to them */
ORIG(0x06093BE8) void x014_bounds_add(u32 list)
{
    s32 v[3];
    s32 *p = (s32 *)MEM32(list), *lo, *hi;
    u32 i;
    for (i = 0; i < MEM32(list + 4); i++, p += 3) {
        s1st_09BCC(p[0], p[1], p[2], v);
        lo = (s32 *)MEM32(0x0609CF6C);
        if (lo[0] > v[0])
            lo[0] = v[0];
        lo = (s32 *)MEM32(0x0609CF6C);
        if (lo[1] > v[1])
            lo[1] = v[1];
        lo = (s32 *)MEM32(0x0609CF6C);
        if (lo[2] > v[2])
            lo[2] = v[2];
        hi = (s32 *)MEM32(0x0609CF70);
        if (hi[0] < v[0])
            hi[0] = v[0];
        hi = (s32 *)MEM32(0x0609CF70);
        if (hi[1] < v[1])
            hi[1] = v[1];
        hi = (s32 *)MEM32(0x0609CF70);
        if (hi[2] < v[2])
            hi[2] = v[2];
    }
}

/* a point list's bounding sphere: its centre into out, its radius returned (from a sixteenth of the half-size) */
ORIG(0x06093C88) s32 x014_bound_sphere(s32 *list, u32 out)
{
    s32 lo[3], hi[3];
    s32 *c = (s32 *)out, *a, *b, dx, dy, dz;
    MEM32(0x0609CF6C) = (u32)lo;
    MEM32(0x0609CF70) = (u32)hi;
    lo[2] = 0x27100000;
    lo[1] = 0x27100000;
    lo[0] = 0x27100000;
    hi[2] = 0xD8F00000;
    hi[1] = 0xD8F00000;
    hi[0] = 0xD8F00000;
    s1st_15676();
    x014_bounds_add((u32)list);
    s1st_15650();
    a = (s32 *)MEM32(0x0609CF70);
    b = (s32 *)MEM32(0x0609CF6C);
    c[0] = (a[0] + b[0]) / 2;
    c[1] = (a[1] + b[1]) / 2;
    c[2] = (a[2] + b[2]) / 2;
    dx = (a[0] - c[0]) >> 4;
    dy = (a[1] - c[1]) >> 4;
    dz = (a[2] - c[2]) >> 4;
    dx = s1st_mulfx(dx, dx);
    dy = s1st_mulfx(dy, dy);
    return s1st_sqrtfx((s1st_mulfx(dz, dz) + (dy + dx)) << 8);
}

/* a point list's bounding box size; nothing calls it */
ORIG(0x06093D80) void x014_bound_size(s32 *list, s32 *out)
{
    s32 lo[3], hi[3];
    s32 *a, *b;
    MEM32(0x0609CF6C) = (u32)lo;
    MEM32(0x0609CF70) = (u32)hi;
    lo[2] = 0x27100000;
    lo[1] = 0x27100000;
    lo[0] = 0x27100000;
    hi[2] = 0xD8F00000;
    hi[1] = 0xD8F00000;
    hi[0] = 0xD8F00000;
    s1st_15676();
    x014_bounds_add((u32)list);
    s1st_15650();
    a = (s32 *)MEM32(0x0609CF70);
    b = (s32 *)MEM32(0x0609CF6C);
    out[0] = a[0] - b[0];
    a = (s32 *)MEM32(0x0609CF70);
    b = (s32 *)MEM32(0x0609CF6C);
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

/* a part's callback (x014_98448): its points into the bounds, through its own placement for parts 48 and 0x81 */
ORIG(0x06093E08) void x014_bounds_cb(u8 *part)
{
    s32 mtx[12];
    u32 c;
    if (!MEM32(part + 4))
        return;
    c = part[0];
    if (c == 48 || c == 0x81) {
        s1st_15620();
        s1st_142CC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20));
        x014_quat_matrix(part + 24, mtx);
        s1st_C7F0(mtx);
        s1st_156F0(MEM32(part + 40), MEM32(part + 44), MEM32(part + 48));
        x014_bounds_add(MEM32(part + 4));
        s1st_15650();
    } else
        x014_bounds_add(MEM32(part + 4));
}

/* a model's bounding box size (its parts as placed) */
ORIG(0x06093E8C) void x014_model_size(u8 *m, s32 *out)
{
    s32 lo[3], hi[3];
    s32 *a, *b;
    MEM32(0x0609CF6C) = (u32)lo;
    MEM32(0x0609CF70) = (u32)hi;
    lo[2] = 0x27100000;
    lo[1] = 0x27100000;
    lo[0] = 0x27100000;
    hi[2] = 0xD8F00000;
    hi[1] = 0xD8F00000;
    hi[0] = 0xD8F00000;
    s1st_15676();
    x014_model_items_local(m, 0x06093E08);
    s1st_15650();
    a = (s32 *)MEM32(0x0609CF70);
    b = (s32 *)MEM32(0x0609CF6C);
    out[0] = a[0] - b[0];
    a = (s32 *)MEM32(0x0609CF70);
    b = (s32 *)MEM32(0x0609CF6C);
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

/* a part's callback: point 9 into *0x0609CF74, the others' points into the bounds (as x014_bounds_cb) */
ORIG(0x06093F18) void x014_bounds9_cb(u8 *part)
{
    s32 mtx[12];
    u32 c = part[0];
    if (c == 9) {
        s1st_09BCC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20), (s32 *)MEM32(0x0609CF74));
        return;
    }
    if (!MEM32(part + 4))
        return;
    if (c == 48 || c == 0x81) {
        s1st_15620();
        s1st_142CC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20));
        x014_quat_matrix(part + 24, mtx);
        s1st_C7F0(mtx);
        s1st_156F0(MEM32(part + 40), MEM32(part + 44), MEM32(part + 48));
        x014_bounds_add(MEM32(part + 4));
        s1st_15650();
    } else
        x014_bounds_add(MEM32(part + 4));
}

/* a model's bounds (lo, hi) and point 9; zeros without a model */
ORIG(0x06093FB8) void x014_model_bounds(u8 *m, s32 *lo, s32 *hi, s32 *p9)
{
    s32 *h;
    lo[2] = 0;
    lo[1] = 0;
    lo[0] = 0;
    hi[2] = 0;
    hi[1] = 0;
    hi[0] = 0;
    p9[2] = 0;
    p9[1] = 0;
    p9[0] = 0;
    if (!m || !MEM32(m + 16))
        return;
    MEM32(0x0609CF6C) = (u32)lo;
    MEM32(0x0609CF70) = (u32)hi;
    MEM32(0x0609CF74) = (u32)p9;
    lo[2] = 0x27100000;
    lo[1] = 0x27100000;
    lo[0] = 0x27100000;
    h = (s32 *)MEM32(0x0609CF70);
    h[2] = 0xD8F00000;
    h[1] = 0xD8F00000;
    h[0] = 0xD8F00000;
    s1st_15676();
    x014_model_items_local(m, 0x06093F18);
    s1st_15650();
}

/* a part's callback: point 1 into *0x0609CF78, or point 9 while that is still zero */
ORIG(0x06094038) void x014_centre_cb(u8 *part)
{
    s32 *o;
    u32 c = part[0];
    if (c == 1)
        s1st_09BCC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20), (s32 *)MEM32(0x0609CF78));
    else if (c == 9) {
        o = (s32 *)MEM32(0x0609CF78);
        if (!o[0] && !o[1] && !o[2])
            s1st_09BCC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20), o);
    }
}

/* export 29: a model's centre (point 1, else 9) as placed */
ORIG(0x06094080) void x014_model_centre(u8 *m, s32 *out)
{
    out[2] = 0;
    out[1] = 0;
    out[0] = 0;
    if (!m || !MEM32(m + 16))
        return;
    MEM32(0x0609CF78) = (u32)out;
    s1st_15676();
    x014_model_items_local(m, 0x06094038);
    s1st_15650();
}

ORIG(0x060940C8) void x014_model_pos(u8 *m, s32 x, s32 y, s32 z)
{
    if (m) {
        MEM32(m + 32) = x;
        MEM32(m + 36) = y;
        MEM32(m + 40) = z;
    }
}

ORIG(0x060940D8) void x014_model_scale(u8 *m, s32 x, s32 y, s32 z)
{
    if (m) {
        MEM32(m + 44) = x;
        MEM32(m + 48) = y;
        MEM32(m + 52) = z;
    }
}

ORIG(0x060940E8) void x014_model_turn(u8 *m, s32 x, s32 y, s32 z)
{
    if (m) {
        MEM16(m + 56) = (s16)x;
        MEM16(m + 58) = (s16)y;
        MEM16(m + 60) = (s16)z;
    }
}

/* a part's callback: the parts numbered *0x0609CF68 counted in *0x0609CF7C */
ORIG(0x06094108) void x014_count_cb(u8 *part)
{
    if (part[0] == MEM32(0x0609CF68))
        MEM16(0x0609CF7C) = MEM16(0x0609CF7C) + 1;
}

/* a model's parts numbered k */
ORIG(0x0609412C) s32 x014_part_count(u8 *m, s32 k)
{
    MEM16(0x0609CF7C) = 0;
    if (m && MEM32(m + 16)) {
        MEM32(0x0609CF68) = k;
        x014_model_items(m, 0x06094108);
    }
    return MEMS16(0x0609CF7C);
}

/* outside VBlank's copy (*0x060FFC13 clear), 1ST's 0x060133CC */
ORIG(0x06094164) void x014_94164(void)
{
    if (!MEM8(0x060FFC13))
        s1st_133CC();
}

/* ---- the models: set-up, status effects on parts, the part streams and their loads ------------------------- */

#ifdef PLATFORM_PC
/* wide ids phase 4 (46b, docs/PC_SIZES.md P9): the PC's effect slot tables, PC_SZ_FX_SPELL (65,536 s16) and PC_SZ_FX_SPECIAL (1,024 s16), filled
 * at each combat's start with what the Saturn's code answers for every id (the original table through the same wrap: (u8) id % 74 (the PD: % 78, its four added slots), and
 * (u8) id % 37), so no id changes its block. pc_fx_slots_own = 1: the platform filled them (its data) and the game leaves them. */
static void x014_fx_fill(void)
{
    s16 *sp = (s16 *)PC_SZ_FX_SPELL, *sc = (s16 *)PC_SZ_FX_SPECIAL;
    u32 i, b;
    if (pc_fx_slots_own)
        return;
    for (i = 0; i < PC_SZ_FX_SPELL_N; i++) {
        b = (u8)i;
#if BANK_PD_COMBAT
        b %= 78;
        sp[i] = b < 74 ? ((s16 *)0x0609B0D0)[b] : (b == 74 ? 70 : b == 75 ? 65 : b == 76 ? 33 : 71);
#else
        sp[i] = ((s16 *)0x0609B0D0)[b % 74];
#endif
    }
    for (i = 0; i < PC_SZ_FX_SPECIAL_N; i++)
        sc[i] = ((s16 *)0x0609B164)[(u8)i % 37];
}
#endif

/* the models' set-up: 1ST's 0x06013274 on the model work area (*0x0609A520, *0x0609A51C), the task x014_94164, the
 * part tables (x014_98768, x014_98A88), and eight 32-step colour ramps (grey, red, green, blue, yellow, magenta,
 * cyan, red) into colour RAM from 0x200 */
ORIG(0x06094184) void x014_models_init(void)
{
    u16 *b = (u16 *)0x060AFC00;
    s32 i;
#ifdef PLATFORM_PC
    /* wide ids 47b: the colour records (2 x pc_model_polys, behind the module's word *0x0609A520 = 0x060B6000, which
     * ends where the part pool 0x060B8000 begins) and the shade table (*0x0609A51C = 0x060B5C00, 512 halfwords) in PC_SZ_* */
    x014_fx_fill();
    MEM32(0x0609A520) = PC_SZ_GOU_RECS;
    MEM32(0x0609A51C) = PC_SZ_GOU_SHADE;
    s1st_13274(MEM32(0x0609A520), 2 * pc_model_polys_now(), 0xFA00, MEM32(0x0609A51C));
#elif OPT_COMBAT_POLYS_552
    /* COMBAT_POLYS_552 (combat_polys.h): the shade table from 0x060B5B40, the records (2 x 552) from 0x060B5F40, the part pool
     * (x014_parts_init, below) from 0x060B81C0 and the sprite effects (x014_spreff_clear, after this) from 0x060BC838: the
     * module's words, which the disc's X014 holds as 0x060B5C00, 0x060B6000, 0x060B8000 and 0x060BC800 */
    MEM32(0x0609A51C) = CP552_SHADE;
    MEM32(0x0609A520) = CP552_RECS;
    MEM32(0x0609A554) = CP552_PARTS;
    MEM32(0x0609A36C) = CP552_SPREFF;
    s1st_13274(MEM32(0x0609A520), 2 * CP552_N, 0xFA00, MEM32(0x0609A51C));
#else
    s1st_13274(MEM32(0x0609A520), 0x400, 0xFA00, MEM32(0x0609A51C));
#endif
    s1st_task_add(0x06094164, 0);
    x014_parts_init();
    x014_items_init();
    for (i = 0; i <= 31; i++)
        b[i] = (i << 5) | 0x8000 | (i << 10) | i;
    for (i = 0; i <= 31; i++)
        b[32 + i] = i | 0x8000;
    for (i = 0; i <= 31; i++)
        b[64 + i] = (i << 5) | 0x8000;
    for (i = 0; i <= 31; i++)
        b[96 + i] = (i << 10) | 0x8000;
    for (i = 0; i <= 31; i++)
        b[128 + i] = (i << 5) | 0x8000 | i;
    for (i = 0; i <= 31; i++)
        b[160 + i] = (i << 10) | 0x8000 | i;
    for (i = 0; i <= 31; i++)
        b[192 + i] = (i << 10) | 0x8000 | (i << 5);
    for (i = 0; i <= 31; i++)
        b[224 + i] = i | 0x8000;
    s1st_145B4(0x060AFC00, 0x200, 0x100);
    s1st_C90C();
}

/* a status's smoke on a model (its record's +8 1): every 7 frames a puff at its points 34 and 35 */
ORIG(0x060942F8) void x014_fx_smoke_step(u8 *fx, u8 *m)
{
    s32 v[3];
    if (!MEM32(m + 84) || MEMS16(fx + 8) != 1 || MEMS16(fx + 14) <= 6)
        return;
    MEM16(fx + 14) = 0;
    if (x014_part_count(m, 34)) {
        x014_model_pt(m, 34, (u8 *)v);
        x014_smoke_new(v);
    }
    if (x014_part_count(m, 35)) {
        x014_model_pt(m, 35, (u8 *)v);
        x014_smoke_new(v);
    }
}

/* a status's embers on a model: near its points 34 and 35 (up to 2 away), every other frame, or every frame in the
 * animations 0x30, 0x80, 0x90 and 0xA0 */
ORIG(0x06094370) void x014_fx_embers_step(u8 *fx, u8 *m)
{
    s32 v[3];
    s32 n, i, k, d, a;
    if (!MEM32(m + 84) || MEMS16(fx + 8) != 1)
        return;
    n = MEMS16(fx + 14) & 1;
    k = MEMS16(m + 102);
    if (k == 48)
        n = 1;
    if (k == 0x80)
        n = 1;
    if (k == 0x90)
        n = 1;
    if (k == 0xA0)
        n = 1;
    for (i = 0; i < n; i++) {
        if (x014_part_count(m, 34)) {
            x014_model_pt(m, 34, (u8 *)v);
            d = s1st_mulfx(s1st_rand16(), 0x20000);
            a = (s16)s1st_rand16();
            v[0] += s1st_mulfx(s1st_sin(a), d);
            v[1] += s1st_mulfx(s1st_057E0(a), d);
            v[2] += s1st_mulfx(s1st_sin(a), d);
            x014_ember_new(v);
        }
        if (x014_part_count(m, 35)) {
            x014_model_pt(m, 35, (u8 *)v);
            d = s1st_mulfx(s1st_rand16(), 0x20000);
            a = (s16)s1st_rand16();
            v[0] += s1st_mulfx(s1st_sin(a), d);
            v[1] += s1st_mulfx(s1st_057E0(a), d);
            v[2] += s1st_mulfx(s1st_sin(a), d);
            x014_ember_new(v);
        }
    }
}

/* a part's callback: a gold or silver weapon (*0x0609CF80 1 or 2) coloured on its part 0x80's polygons, the debug
 * screen saying which ("kinkin", "gin"); without one the part's number cleared */
ORIG(0x060944EC) void x014_metal_cb(u8 *part)
{
    u32 t = MEM32(part + 4);
    u8 *a;
    u32 i;
    if (!t || part[0] != 0x80)
        return;
    if (!MEM8(0x0609CF80)) {
        part[0] = 0;
        return;
    }
    for (i = 0, a = (u8 *)MEM32(t + 16) + 6; i < MEM32(t + 12); i++, a += 12) {
        if (MEMS8(0x0609CF80) == 1) {
            MEM16(a) = 0xC318;
            s1st_debug_print(0x060944E0, 10, 15);
        } else {
            MEM16(a) = 0xE2B5;
            s1st_debug_print(0x060944E8, 10, 15);
        }
        t = MEM32(part + 4);
    }
}

/* a model's weapon metal: silver for item 0xFC, gold for 0xFD (the debug viewer's pad: 0x400 gold, 0x200 silver) */
ORIG(0x06094574) void x014_metal(u8 *m)
{
    if (!m)
        return;
#if OPT_BLACKSMITH
    if ((MEMS16(s3_unit_record(MEMS16(m + 68)) + 44) & ITEM_ID_MASK) == 0xFC)   /* the kind: a tempered Silver Beak (blacksmith.h) too */
#else
    if (MEMS16(s3_unit_record(MEMS16(m + 68)) + 44) == 0xFC)
#endif
        MEM8(0x0609CF80) = 2;
#if OPT_BLACKSMITH
    else if ((MEMS16(s3_unit_record(MEMS16(m + 68)) + 44) & ITEM_ID_MASK) == 0xFD)
#else
    else if (MEMS16(s3_unit_record(MEMS16(m + 68)) + 44) == 0xFD)
#endif
        MEM8(0x0609CF80) = 1;
    else
        MEM8(0x0609CF80) = 0;
    if (MEM8(0x0609D164)) {
        if (PAD_HELD & 0x400)
            MEM8(0x0609CF80) = 1;
        if (PAD_HELD & 0x200)
            MEM8(0x0609CF80) = 2;
    }
    s1st_debug_number(MEMS8(0x0609CF80), 10, 8);
    x014_model_items(m, 0x060944EC);
}

/* a polygon list's attributes whose sort byte has bit 2 given the mode bit 0x1000 */
ORIG(0x06094628) void x014_list_fix(u32 t)
{
    u8 *a;
    u32 i;
    if (!t)
        return;
    for (i = 0, a = (u8 *)MEM32(t + 16); i < MEM32(t + 12); i++, a += 12)
        if (a[1] & 4)
            MEM16(a + 4) = MEM16(a + 4) | 0x1000;
}

/* a file's size in bytes (0 for -1). The file system is called straight from the main program here (open, size,
 * close), while 1ST's load job, run by the frame interrupt, serves the queued reads through it too. 1ST's own load
 * calls hold the loader busy (0x06021548) meanwhile, so the job skips the frame; this didn't, and the job could enter
 * the file system in the middle of the open's or close's CD command queueing. OPT_FIX_CD_STALL: busy held here as
 * well (options.h; 13 Nov 2026, Complete S1's battle 0x20: the job came in between a slot's "queued" mark and its
 * values, drove the slot's old request until the file system's time-out, which frees every buffer partition while
 * files still hold them: two files then share one, and a read never ends, "CD READ ERROR!") */
ORIG(0x06094660) s32 x014_file_size(s32 file)
{
    s32 sz[3];
    s32 h;
#if OPT_FIX_CD_STALL
    u32 busy;
#endif
    if (file == -1)
        return 0;
#if OPT_FIX_CD_STALL
    busy = MEM32(0x06021548);
    MEM32(0x06021548) = 1;
#endif
    h = s1st_11AA8(file);
    s1st_19E84(h, sz, sz + 1, sz + 2);
    s1st_19C98(h);
#if OPT_FIX_CD_STALL
    MEM32(0x06021548) = busy;
#endif
    return sz[0] * (sz[1] - 1) + sz[2];
}

/* part of a file loaded and waited for; nothing calls it */
ORIG(0x060946B4) s32 x014_load_wait(s32 id, u32 addr, u32 off, u32 size)
{
    return s1st_12144(s1st_load_part(id, addr, off, size));
}

/* a model file's part stream (read pointer *0x0609CF88) parsed into parent's parts, a level at a time: 0xFE ends
 * the level, 0xFD starts a child (numbered from *0x0609CF84) whose level follows; any other byte is a part of that
 * number: 0 and 0x80 take the next polygon list (*0x0609CF8C, 24 bytes each, numbered from *0x0609CF82), 48 and
 * 0x81 the list at *0x0609CF90 and a placement (10 words; *0x0609D4BC the part), the others a position (3 words);
 * parts 16 and 17 are given +0x34 3 */
ORIG(0x060946D4) void x014_parts_parse(u8 *parent)
{
    u8 *p, *ch, *r;
    u32 c, list, *w;
    s16 n;
    for (;;) {
        p = (u8 *)MEM32(0x0609CF88);
        MEM32(0x0609CF88) = (u32)(p + 1);
        c = *p;
        if (c == 0xFE)
            return;
        if (c == 0xFD) {
#if OPT_FIX_PARTS_POOL
            if (!parent)
                ch = 0;        /* the parent failed (pool full): nothing read through it */
            else
#endif
            ch = MEM32(parent + 4) ? x014_part_sibling((u8 *)MEM32(parent + 4)) : x014_part_child(parent);
            if (ch) {
                n = MEM16(0x0609CF84);
                MEM16(0x0609CF84) = n + 1;
                MEM16(ch + 2) = n;
            }
            x014_parts_parse(ch);
            continue;
        }
        if (!parent)
            continue;
        if (c == 0 || c == 0x80)
            list = MEM32(0x0609CF8C) + MEMS16(0x0609CF82) * 24;
        else if (c == 48 || c == 0x81)
            list = MEM32(0x0609CF90);
        else
            list = 0;
        r = x014_item_add(parent, list, c);
        if (c == 48 || c == 0x81)
            MEM32(0x0609D4BC) = (u32)r;
        if (!r)
            continue;
        if (list)
            x014_list_fix(list);
        if (c == 0 || c == 0x80) {
            n = MEM16(0x0609CF82);
            MEM16(0x0609CF82) = n + 1;
            MEM16(r + 2) = n;
        } else {
            w = (u32 *)((MEM32(0x0609CF88) + 3) & ~3);
            MEM32(0x0609CF88) = (u32)w;
            MEM32(r + 12) = *w++;
            MEM32(r + 16) = *w++;
            MEM32(r + 20) = *w++;
            if (c == 48 || c == 0x81) {
                MEM32(r + 24) = *w++;
                MEM32(r + 28) = *w++;
                MEM32(r + 32) = *w++;
                MEM32(r + 36) = *w++;
                MEM32(r + 40) = *w++;
                MEM32(r + 44) = *w++;
                MEM32(r + 48) = *w++;
            }
            MEM32(0x0609CF88) = (u32)w;
        }
        if ((u8)(c - 16) <= 1)
            MEM32(r + 52) = 3;
    }
}

/* export 0: a model file queued: an id up to 0x1FFF as an entry of its pack (x014_pack(id / 16): {file, entry
 * size}, entry x014_pack_entry(id)), a bigger one as its own file (x014_98CC4); -1 for none */
ORIG(0x06094854) s32 x014_preload(s32 id)
{
    u32 *e;
    s32 f;
    if (id == -1)
        return -1;
    if (id <= 0x1FFF) {
        e = x014_pack(id / 16);
        return s1st_load_part(e[0], 0, x014_pack_entry(id) * e[1], e[1]);
    }
    f = x014_model_file(id);
    if (f == -1)
        return -1;
    return s1st_queue_load_r(f, 0);
}

/* a model loaded for a side (0 near, else far): unit a, model b (-1 when either is none, its file 10 bytes or less,
 * or a load already running), +0x4A c, *0x0609CFA0 d, +0x1C e; the side's file buffer, size and depth set */
ORIG(0x060948CC) s32 x014_model_load(u8 *m, s32 side, s32 a, s32 b, s32 c, s32 d, s32 e)
{
    s32 f;
    if (!m || b == -1)
        return -1;
    if (a == -1)
        return -1;
    f = x014_model_file(b);
    if (f == -1 || x014_file_size(f) <= 10 || MEM16(0x0609A524))
        return -1;
    x014_preload(b);
    x014_model_reset(m);
    MEM16(m + 68) = a;
    MEM16(m + 70) = b;
    MEM16(m + 74) = c;
    MEM32(m + 28) = e;
    if (side == 0) {
        MEM32(0x0609CF94) = 0x06070000;
        MEM32(0x0609CF98) = 0x2E8000;
        MEM32(m + 20) = 0x2D0000;
        MEM16(m + 80) = 100;
        MEM16(m + 78) = 0xFA00;
        MEM16(m + 76) = CP552_ON ? CP552_RAMP_NEAR : 0xFE00;  /* the model's 32-entry colour ramp (x014_model_render) */
    } else {
        MEM32(0x0609CF94) = 0x06078000;
        MEM32(0x0609CF98) = 0x2B8000;
        MEM32(m + 20) = 0x2A0000;
        MEM16(m + 80) = 0x12C;
#ifdef PLATFORM_PC
        MEM16(m + 78) = 0xFA00 + pc_model_polys_now();   /* the far side's records follow the near side's (512: 0xFC00) */
#else
        MEM16(m + 78) = CP552_ON ? 0xFA00 + CP552_N : 0xFC00;
#endif
        MEM16(m + 76) = CP552_ON ? CP552_RAMP_FAR : 0xFE20;
    }
    MEM32(0x0609CF9C) = (u32)m;
    MEM8(0x0609CFA0) = d;
    MEM16(0x0609A524) = 1;
    if (SIDE1)
        MEM16(SIDE1 + 104) = -1;
    return 0;
}

/* the model load's step (state *0x0609A524, the model *0x0609CF9C): 1 the file's 0x800-byte header read to
 * 0x060A0000; 2 its four parts' {offset, -, size} kept (0x0609D2C0, 16 bytes each) and its animation entries
 * ({id, -, n}, to -1) in the model from +0x120, the parts read: the texture table (0x060AE000), the packed textures
 * (0x060A0000), the model data (*0x0609CF94) and the animations (*0x0609CF98); 3 the textures' table entries (from
 * slot +0x50 + 1, past 199 from 0x12B) offset to the model's VRAM (+0x1C); 4 the textures unpacked and copied there
 * (past 0x1C000 bytes into *0x0609D0C8: the original copies the first 0x1C000 again, not the rest); 5 the model data's
 * offsets made addresses, its variants counted (+0x48) and +0x4A kept within them; 6 the animation header (+0x74 on,
 * +0xC, +4) relocated, the entries flagged 0x1000 listed from +0x11C; 7 the animations' records relocated, the file
 * dropped from the read cache for *0x0609CFA0; 8 the parts built from the variant's stream, the size and centre
 * measured, and the per-model and per-unit details: the ghostly 0x10A, 0x10B, 0x10F and 0x1A7 kinds, no shadow
 * (0x103), the raised ones (0x10D), smoke, embers and the gold or silver weapons; state 0 again. A step waits while
 * its read is pending */
ORIG(0x06094A10) void x014_model_step(void)
{
    u8 root[0xA4];
    s32 size[3];
    u8 *m = (u8 *)MEM32(0x0609CF9C);
    u32 *h, *q, *e, *p, *t;
    u8 *d, *rec;
    u32 base;
    s32 i, n, k, idx, sc, f;
    switch (MEMS16(0x0609A524)) {
    case 0:
        return;
    case 1:
        MEM32(0x0609A528) = 0x060A0000;
        MEM32(0x0609A52C) = 0x060AE000;
        MEM32(0x0609A530) = 0x060A0000;
        MEM32(0x0609A534) = MEM32(0x0609CF94);
        MEM32(0x0609A538) = MEM32(0x0609CF98);
        f = x014_model_file(MEMS16(m + 70));
        MEM32(0x0609A548) = f;
        MEM16(0x0609A53C) = s1st_load_part(f, MEM32(0x0609A528), 0, 0x800);
        break;
    case 2:
        if (s1st_121B8(MEMS16(0x0609A53C)))
            return;
        h = (u32 *)MEM32(0x0609A528);
        for (i = 0, t = (u32 *)0x0609D2C0; i <= 3; i++, t += 4, h += 4) {
            t[0] = h[0];
            t[1] = h[1];
            t[2] = h[2];
        }
        for (d = m; h[0] != 0xFFFFFFFF; h += 4, d += 12) {
            MEM32(d + 0x120) = h[0];
            MEM32(d + 0x124) = h[2];
        }
        t = (u32 *)0x0609D2C0;
        MEM16(0x0609A53E) = s1st_load_part(MEM32(0x0609A548), MEM32(0x0609A52C), t[0], t[2]);
        MEM16(0x0609A540) = s1st_load_part(MEM32(0x0609A548), MEM32(0x0609A530), t[4], t[6]);
        MEM16(0x0609A542) = s1st_load_part(MEM32(0x0609A548), MEM32(0x0609A534), t[8], t[10]);
        MEM16(0x0609A544) = s1st_load_part(MEM32(0x0609A548), MEM32(0x0609A538), t[12], t[14]);
        break;
    case 3:
        if (s1st_121B8(MEMS16(0x0609A53E)))
            return;
        h = (u32 *)MEM32(0x0609A52C);
        if (h[1]) {
            u16 *s = (u16 *)((u8 *)h + h[0]);
            s32 sh = MEMS32(m + 28) >> 3;
            for (i = 0; i < (s32)((u32 *)MEM32(0x0609A52C))[1]; i++, s += 4) {
                if (i <= 0xC6)
                    idx = MEMS16(m + 80) + (i + 1);
                else
                    idx = i + 0x12B;
                d = (u8 *)MEM32(0x06021924) + idx * 8;
                MEM16(d) = s[0];
                MEM16(d + 2) = s[1];
                MEM16(d + 4) = s[2] + sh;
                MEM16(d + 6) = s[3];
                MEM16(MEM32(0x06021920) + idx * 2) = MEM16(d + 4);
            }
        }
        break;
    case 4:
        if (s1st_121B8(MEMS16(0x0609A540)))
            return;
        h = (u32 *)MEM32(0x0609A52C);
        s1st_decompress(MEM32(0x0609A530), 0x290000);
        if ((s32)h[2] > 0x1C000) {
            s1st_dma_copy(MEM32(m + 28), 0x290000, 0x1C000);
#if OPT_FIX_MODEL_TEXTURE_COPY
            s1st_dma_copy(MEM32(0x0609D0C8), 0x290000 + 0x1C000, h[2] - 0x1C000);
#else
            s1st_dma_copy(MEM32(0x0609D0C8), 0x290000, h[2] - 0x1C000);
#endif
        } else
            s1st_dma_copy(MEM32(m + 28), 0x290000, h[2]);
        s1st_C90C();
        break;
    case 5:
        if (s1st_121B8(MEMS16(0x0609A542)))
            return;
        p = (u32 *)MEM32(0x0609CF94);
        base = (u32)p;
        MEM32(m) = base;
        if (p[0])
            p[0] += base;
        if (p[1])
            p[1] += base;
        n = 0;
        q = (u32 *)p[0];
        if (q[0] != 0xFFFFFFFF)
            do {
                *q += base;
                if (*(u32 *)*q != 0xFFFFFFFF) {
                    k = 0;
                    do {
                        e = (u32 *)(*q + k);
                        e[0] += base;
                        e[2] += base;
                        e[4] += base;
                        e[5] += base;
                        k += 24;
                    } while (*(u32 *)(*q + k) != 0xFFFFFFFF);
                }
                q++;
                n++;
            } while (*q != 0xFFFFFFFF);
        MEM16(m + 72) = n;
        if (MEMS16(m + 74) >= (s16)n)
            MEM16(m + 74) = n - 1;
        if (MEMS16(m + 74) < 0)
            MEM16(m + 74) = 0;
        break;
    case 6:
        if (s1st_121B8(MEMS16(0x0609A544)))
            return;
        p = (u32 *)MEM32(0x0609CF98);
        base = (u32)p;
        MEM32(m + 116) = p[0];
        MEM32(m + 120) = p[1];
        MEM32(m + 124) = p[2];
        MEM32(m + 0x80) = p[3];
        MEM32(m + 0x84) = p[4];
        MEM32(m + 0x88) = p[5];
        MEM32(m + 12) = p[6] + base;
        rec = (u8 *)(p + 7);
        MEM32(m + 4) = (u32)rec;
        n = 0;
        k = 0;
        for (d = m; MEMS16(rec) != -1; rec += 12, n++) {
            MEM32(rec + 8) += base;
            if ((s16)(MEM16(rec) & 0x1000)) {
                MEM32(d + 0x11C) = MEMS16(rec + 4);
                d += 12;
                k++;
            }
        }
        MEM32(m + k * 12 + 0x11C) = 0xFFFFFFFF;
        MEM16(m + 100) = n;
        break;
    case 7:
        e = (u32 *)MEM32(m + 12);
        base = MEM32(0x0609CF98);
        for (; e[0] != 0xFFFFFFFF; e += 16)
            for (k = 3; k <= 15; k++)
                e[k] += base;
        if (MEM8(0x0609CFA0))
            s1st_load_drop(MEM32(0x0609A548));
        break;
    case 8:
#ifdef WC_ON
        wc_apply(m);
#endif
        MEM32(0x0609D4BC) = 0;
        MEM16(0x0609CF82) = 0;
        MEM16(0x0609CF84) = 0;
        MEM32(0x0609CF8C) = *(u32 *)*(u32 *)MEM32(m);
        k = MEMS16(m + 74);
        MEM32(0x0609CF90) = k ? ((u32 *)*(u32 *)MEM32(m))[k] : 0;
        MEM32(0x0609CF88) = ((u32 *)MEM32(m))[1];
        x014_part_init(root);
        x014_parts_parse(root);
        MEM32(m + 16) = MEM32(root + 4);
        x014_model_gouraud(m);
        x014_model_textures(m);
        x014_model_scale(m, 0x10000, 0xE666, 0x10000);
        m[0x103] = 1;
        MEM16(m + 0x114) = 1;
        MEM16(m + 82) = 1;
        x014_anim_play(m, 0);
        sc = x014_model_scale_of(m);
        x014_model_size(m, size);
        MEM32(m + 0x1A8) = size[0] / 2;
        MEM32(m + 0x1AC) = size[1] / 2;
        MEM32(m + 0x1B0) = size[2] / 2;
        MEM32(m + 0x80) = s1st_mulfx(size[0] / 2, sc);
        MEM32(m + 0x84) = s1st_mulfx(size[1] / 2, sc);
        MEM32(m + 0x88) = s1st_mulfx(size[2] / 2, sc);
        MEM32(m + 0x8C) = MEM32(m + 0x80);
        if (MEMS32(m + 0x8C) < MEMS32(m + 0x84))
            MEM32(m + 0x8C) = MEM32(m + 0x84);
        if (MEMS32(m + 0x8C) < MEMS32(m + 0x88))
            MEM32(m + 0x8C) = MEM32(m + 0x88);
        x014_model_centre(m, (s32 *)(m + 116));
        if (MEMS16(m + 70) == 0x203F)
            m[0x10A] = 1;
        if (MEMS16(m + 70) == 0x208D)
            m[0x10A] = 2;
        if (MEMS16(m + 70) == 0x208E)
            m[0x10A] = 2;
        if (MEMS16(m + 70) == 0x208F)
            m[0x10A] = 2;
        if (MEMS16(m + 70) == 0x2057)
            m[0x10B] = 1;
        if (MEMS16(m + 70) == 0x2091)
            m[0x1A7] = 1;
        if (MEMS16(m + 70) == 0x2090 && !x002_flag(0x285))
            m[0x10F] = 1;
        if (MEMS16(m + 70) == 0x20A6)
            m[0x10F] = 1;
        if (MEMS16(m + 70) == 0x2056)
            m[0x103] = 0;
        if (MEMS16(m + 70) == 0x2057)
            m[0x103] = 0;
        if (MEMS16(m + 70) == 0x20A2)
            m[0x103] = 0;
#if OPT_PD_MODEL_CASES
        /* difference 34: the Fortress Gate's case (model 0x20B9) is S3's only (the PD's slot 0xB9 is Yasha, whose shadow
         * stays); Dark Kraken (0x20A4) and the Kraken Leg and Arm (0x2049, 0x204A) are raised (+0x10D) on the PD's own */
        if (MEMS16(m + 70) == 0x20B9 && (!OPT_SCENARIO_BANKS || BANK_ACTIVE == BANK_S3))
            m[0x103] = 0;
        if (OPT_SCENARIO_BANKS && BANK_ACTIVE == BANK_PD &&
            (MEMS16(m + 70) == 0x20A4 || MEMS16(m + 70) == 0x2049 || MEMS16(m + 70) == 0x204A))
            m[0x10D] = 1;
#else
        if (MEMS16(m + 70) == 0x20B9)
            m[0x103] = 0;
#endif
        if (MEMS16(m + 68) == 37)
            m[0x10D] = 1;
        if (MEMS16(m + 68) == 51)
            m[0x10D] = 1;
        if (MEMS16(m + 70) == 0x2034)
            m[0x10D] = 1;
        if (MEMS16(m + 70) == 0x2035)
            m[0x10D] = 1;
        if (MEMS16(m + 70) == 0x2066)
            m[0x10D] = 1;
        if (MEMS16(m + 70) == 0x2034)
            x014_fx_attach(m, 0x060942F8);
        if (MEMS16(m + 70) == 0x2086)
            x014_fx_attach(m, 0x060942F8);
        if (MEMS16(m + 68) == 15)
            x014_fx_attach(m, 0x060942F8);
        if (MEMS16(m + 68) == 37)
            x014_fx_attach(m, 0x060942F8);
        if (MEMS16(m + 68) == 34)
            x014_fx_attach(m, 0x060942F8);
        if (MEMS16(m + 68) == 55)
            x014_fx_attach(m, 0x06094370);
        if (MEMS16(m + 68) == 14)
            x014_metal(m);
        if (MEMS16(m + 68) == 38)
            x014_metal(m);
        if (MEMS16(m + 68) == 52)
            x014_metal(m);
        if (m[0x10A])
            x014_aura_init(m);
        x014_model_light(m, -1);
        m[0x105] = 1;
        MEM16(0x0609A524) = 0;
        return;
    default:
        return;
    }
    MEM16(0x0609A524) = MEM16(0x0609A524) + 1;
}

/* ---- animations: a model's entries from +0x11C ({id, offset, size}, to -1), one loaded at a time -------------- */

/* export 1: the animation entries before id read into the model's buffer (+0x14) one after another, now (none when
 * the model hasn't id) */
ORIG(0x060953AC) void x014_anim_preload(u8 *m, s32 id)
{
    s32 f;
    u8 *e;
    if (!m)
        return;
    f = x014_model_file(MEMS16(m + 70));
    for (e = m + 0x11C; MEM32(e) != 0xFFFFFFFF && MEM32(e) != (u32)id; e += 12)
        ;
    if (MEM32(e) == 0xFFFFFFFF)
        return;
    for (e = m + 0x11C; MEM32(e) != 0xFFFFFFFF && MEM32(e) != (u32)id; e += 12)
        s1st_load_at(f, MEM32(m + 20), MEM32(e + 4), MEM32(e + 8));
}

/* export 2: a model's animation id queued for loading (to 0x060A0000, *0x0609D4C0 1) unless it is the one loaded
 * (+0x68) or a load is running; the one playing (+0x66) stopped first when it is the loaded one */
ORIG(0x06095424) void x014_anim_load(u8 *m, s32 id)
{
    s32 f, off;
    u8 *e;
    u32 *pk;
    f = x014_model_file(MEMS16(m + 70));
    if (!m || f == -1 || !MEM32(m + 20) || MEMS16(m + 104) == id || MEM16(0x0609D4C0))
        return;
    if (MEMS16(m + 102) == MEMS16(m + 104))
        x014_anim_start(m, -1);
    for (e = m + 0x11C; MEM32(e) != 0xFFFFFFFF; e += 12)
        if (MEM32(e) == (u32)id) {
            MEM16(m + 104) = id;
            if (MEMS16(m + 70) <= 0x1FFF) {
                pk = x014_pack((s16)(MEMS16(m + 70) / 16));
                off = x014_pack_entry(MEMS16(m + 70)) * pk[1] + MEM32(e + 4);
            } else
                off = MEM32(e + 4);
            MEM32(0x0609CFA8) = s1st_load_part(f, 0x060A0000, off, MEM32(e + 8));
            MEM32(0x0609CFA4) = (u32)m;
            MEM16(0x0609D4C0) = 1;
            return;
        }
}

/* the animation load's step: 1 when read, unpacked into the model's buffer (x014_99D24); 2 its records (from the
 * buffer's first word, 64 bytes each) relocated, +0x18 their start; done */
ORIG(0x06095528) void x014_anim_step(void)
{
    u8 *m = (u8 *)MEM32(0x0609CFA4);
    u32 base, *e;
    s32 k;
    if (!MEM16(0x0609D4C0))
        return;
    if (MEM16(0x0609D4C0) == 1 && !s1st_121B8(MEM32(0x0609CFA8))) {
        x014_anim_unpack(0x060A0000, MEM32(m + 20));
        MEM16(0x0609D4C0) = MEM16(0x0609D4C0) + 1;
        return;
    }
    if (MEM16(0x0609D4C0) != 2)
        return;
    base = MEM32(m + 20);
    e = (u32 *)(MEM32(base) + base);
    MEM32(m + 24) = (u32)e;
    for (; e[0] != 0xFFFFFFFF; e += 16)
        for (k = 3; k <= 15; k++)
            e[k] += base;
    MEM16(0x0609D4C0) = 0;
}

/* export 22: model data moved from src to dst (0x800 bytes) and its addresses moved with it */
ORIG(0x0609566C) void x014_model_move(u32 src, u32 *dst)
{
    s32 delta;
    u32 *q;
    s32 k;
    s1st_D0C8((u32)dst, src, 0x800);
    s1st_C90C();
    delta = (u32)dst - src;
    if (dst[0])
        dst[0] += delta;
    if (dst[1])
        dst[1] += delta;
    q = (u32 *)dst[0];
    if (q[0] == 0xFFFFFFFF)
        return;
    do {
        *q += delta;
        if (*(u32 *)*q != 0xFFFFFFFF) {
            k = 0;
            do {                        /* *q read again for each word, as the original does (the same unless an
                                           entry overlaps the list: junk grid pointers, 29 Oct 2026) */
                ((u32 *)(*q + k))[0] += delta;
                ((u32 *)(*q + k))[2] += delta;
                ((u32 *)(*q + k))[4] += delta;
                ((u32 *)(*q + k))[5] += delta;
                k += 24;
            } while (*(u32 *)(*q + k) != 0xFFFFFFFF);
        }
        q++;
    } while (*q != 0xFFFFFFFF);
}

/* a part's callback: its polygon list moved by *0x0609CFAC lists (24 bytes each) */
ORIG(0x0609570C) void x014_part_move_cb(u8 *part)
{
    if (MEM32(part + 4))
        MEM32(part + 4) = MEM32(part + 4) + MEM32(0x0609CFAC) * 24;
}

/* export 23: a model's data said to be at base now, its parts' lists moved by the difference counted as lists */
ORIG(0x0609572C) void x014_model_rebase(u8 *m, u32 base)
{
    if (!m || !base)
        return;
    MEM32(0x0609CFAC) = base - MEM32(m);
    MEM32(m) = base;
    x014_model_items(m, 0x0609570C);
}

/* export 41: a part's turn (a quaternion {x, y, z, w}) as a 3 x 3 matrix, scaled by 2 / its length squared (the
 * divider's quotient after x014_99708) */
ORIG(0x06095760) void x014_quat_matrix(u8 *qp, s32 *mtx)
{
    s32 *q = (s32 *)qp;
    s32 n, s, xs, ys, zs, xx, xy, xz, yy, yz, zz, wx, wy, wz;
    n = x014_quat_len2(q, mtx);
    if (n == 0)
        s = 0;
    else if (n == 0x10000)
        s = 0x20000;
    else
        s = MEM32(0xFFFFFF14);
    xs = fxm(q[0], s);
    ys = fxm(q[1], s);
    zs = fxm(q[2], s);
    xx = fxm(q[0], xs);
    xy = fxm(q[0], ys);
    xz = fxm(q[0], zs);
    yy = fxm(q[1], ys);
    yz = fxm(q[1], zs);
    zz = fxm(q[2], zs);
    wx = fxm(q[3], xs);
    wy = fxm(q[3], ys);
    wz = fxm(q[3], zs);
    mtx[0] = 0x10000 - (zz + yy);
    mtx[1] = xy + wz;
    mtx[2] = xz - wy;
    mtx[3] = xy - wz;
    mtx[4] = 0x10000 - (zz + xx);
    mtx[5] = yz + wx;
    mtx[6] = xz + wy;
    mtx[7] = yz - wx;
    mtx[8] = 0x10000 - (xx + yy);
}

/* a model's shadow (0x0609CD14) under its centre, sized by its half-size (+0x80, +0x88) and its height (bigger
 * higher up, at least 0.3; 1.3 for the 0x1A7 kind) */
ORIG(0x06095860) void x014_shadow_draw(u8 *m)
{
    s32 v[3];
    s32 k, sx, sz;
    x014_model_mid(m, (u8 *)v);
    k = v[1] / 64 + 0x13333;
    if (k <= 0x4CCB)
        k = 0x4CCC;
    if (m[0x1A7])
        k = 0x14CCC;
    sx = s1st_mulfx(MEMS32(m + 0x80) / 32, k);
    sz = s1st_mulfx(MEMS32(m + 0x88) / 32, k);
    s1st_C7D4(50);
    s1st_15620();
    s1st_055BC(v[0], 0, v[2]);
    s1st_156F0(sx, 0x10000, sz);
    s1st_15740(0x0609CD14);
    s1st_15650();
    s1st_C7D4(10);
}

/* a part, its children and its later siblings drawn (the model *0x0609CFCC): its placement (+0x10 position, +0x60
 * turn as a quaternion, +0x38 scale; nothing of it or its children when a scale is 0), then its items (+0xC, a list
 * on +8): polygon lists (0 and 0x80; light table by +1, 2 the model's own light) counted in the model's +0x70 / +0x72
 * while it shows (+0x106), placed items (48 and 0x81, not with +0x108) and points (9, 1, 32, 16, 17, 48: their place
 * kept in the model; 16 and 17 the hands' swing by +0x107 and the frame +0x3E) */
ORIG(0x06095950) void x014_part_draw(u8 *node)
{
    u8 *m = (u8 *)MEM32(0x0609CFCC);
    s32 mtx[12];
    u8 *it;
    u32 c, list;
    if (!MEM32(node + 56) || !MEM32(node + 60) || !MEM32(node + 64))
        goto siblings;
    s1st_15620();
    s1st_142CC(MEM32(node + 16), MEM32(node + 20), MEM32(node + 24));
    if (MEM32(node + 96) || MEM32(node + 100) || MEM32(node + 104) || MEM32(node + 108) != 0x10000) {
        x014_quat_matrix(node + 96, mtx);
        s1st_C7F0(mtx);
    }
    s1st_156F0(MEM32(node + 56), MEM32(node + 60), MEM32(node + 64));
    for (it = (u8 *)MEM32(node + 12); it; it = (u8 *)MEM32(it + 8)) {
        c = it[0];
        if (c == 0 || c == 0x80) {
            list = MEM32(it + 4);
            if (!list || !m[0x106])
                continue;
            MEM16(m + 112) = MEM16(m + 112) + MEM32(list + 12);
            MEM16(m + 114) = MEM16(m + 114) + MEM32(MEM32(it + 4) + 4);
            s1st_13424(x014_ramp_of((s8)it[1]));
            s1st_13374(MEM32(it + 4), (s8)it[1] == 2 ? 0x0609CFC0 : 0x0609CFB0);
            continue;
        }
        s1st_15620();
        s1st_142CC(MEM32(it + 12), MEM32(it + 16), MEM32(it + 20));
        if (c == 48 || c == 0x81) {
            s1st_0D198((u32)(m + 0xCC));
            x014_quat_matrix(it + 24, mtx);
            s1st_C7F0(mtx);
            s1st_156F0(MEM32(it + 40), MEM32(it + 44), MEM32(it + 48));
            if (!MEM32(it + 4) || !m[0x106] || m[0x108])
                goto pop;
        } else {
            if (c == 9)
                s1st_0D198((u32)(m + 0x90));
            else if (c == 1)
                s1st_0D198((u32)(m + 0x9C));
            else if (c == 32)
                s1st_0D198((u32)(m + 0xA8));
            else if (c == 16 || c == 17) {
                if (c == 16) {
                    s1st_0D198((u32)(m + 0xB4));
                    x014_hand_near(it, (s8)m[0x107], MEMS16(m + 62));
                } else {
                    s1st_0D198((u32)(m + 0xC0));
                    x014_hand_far(it, (s8)m[0x107], MEMS16(m + 62));
                }
                if (!MEM8(0x0609D4C4) && m[0x107])
                    MEM16(m + 62) = MEM16(m + 62) + 1;
            }
            if (!MEM32(it + 4) || !m[0x106])
                goto pop;
        }
        MEM16(m + 112) = MEM16(m + 112) + MEM32(MEM32(it + 4) + 12);
        MEM16(m + 114) = MEM16(m + 114) + MEM32(MEM32(it + 4) + 4);
        s1st_13424(x014_ramp_of((s8)it[1]));
        s1st_13374(MEM32(it + 4), 0x0609CFB0);
    pop:
        s1st_15650();
    }
    if (MEM32(node + 4))
        x014_part_draw((u8 *)MEM32(node + 4));
    s1st_15650();
siblings:
    if (MEM32(node + 8))
        x014_part_draw((u8 *)MEM32(node + 8));
}

/* a model drawn under the light light (unit 38 lit from straight above, the caller's vector changed): its colour
 * table (+0x4C, from table +0x52) copied to VDP1, the light scaled by the model's scale (0x0609CFB0; 0x0609CFC0 the
 * light itself), the point places reset and the parts drawn, the kept points moved to world space; then its shadow,
 * a ring of 16 dust bursts while it lands (+0xEF), a ribbon at point 33 every 8 frames for the glowing kinds (+0x110,
 * +0x10F; 0x20A6 a bigger one) and a glint and ribbon at point 36 for +0xFE */
ORIG(0x06095C40) void x014_model_render(u8 *m, s32 *light)
{
    s32 v[3], lv[3], out[3];
    u16 pal[128];
    u16 *src;
    u8 *r;
    s32 i, a, k;
    if (!m || !MEM32(m + 16))
        return;
    if (m[0x10A])
        x014_aura_step(m);
    MEM8(0x0609D4C4) = 0;
    if (MEM16(m + 76)) {
        src = x014_ramp_of(MEMS16(m + 82));
        for (i = 0; i <= 31; i++) {
            pal[i * 4] = *src;
            pal[i * 4 + 1] = *src;
            pal[i * 4 + 2] = *src;
            pal[i * 4 + 3] = *src++;
        }
        s1st_dma_copy(0x25C00000 + MEM16(m + 76) * 8, (u32)pal, 0x100);
        s1st_16CE6(MEM16(m + 76));
    }
    s1st_E914((u32)light, lv);
    MEM32(0x0609CFB0) = s1st_divfx(MEM32(m + 44), lv[0]);
    MEM32(0x0609CFB0 + 4) = s1st_divfx(MEM32(m + 48), lv[1]);
    MEM32(0x0609CFB0 + 8) = s1st_divfx(MEM32(m + 52), lv[2]);
#if BANK_PD_COMBAT
    if (x002_flag(0x14D)) {             /* difference 39: the PD's viewer (X044 sets flag 0x14D while it runs) lights the model */
        MEM32(0x0609CFC0) = 0;         /* from a fixed direction (PD 0x06095F38) */
        MEM32(0x0609CFC0 + 4) = 0xFFFF6667;
        MEM32(0x0609CFC0 + 8) = 0xCCCC;
    } else {
        MEM32(0x0609CFC0) = light[0];
        MEM32(0x0609CFC0 + 4) = light[1];
        MEM32(0x0609CFC0 + 8) = light[2];
    }
#else
    MEM32(0x0609CFC0) = light[0];
    MEM32(0x0609CFC0 + 4) = light[1];
    MEM32(0x0609CFC0 + 8) = light[2];
#endif
    /* OPT_WIDESCREEN_3D (widescreen.h): the parts lit by the light itself (light table 2) take it as given; its x made 3/4, as
     * the lights made through the camera are, so 1ST's 16/9 in sgl_gour_draw leaves it at the 4/3 the 3/4 matrix needs */
    if (WIDE_3D_ON)
        MEM32(0x0609CFC0) = (s32)(((long long)MEMS32(0x0609CFC0) * WIDE_X) >> 16);
    if (MEMS16(m + 68) == 38) {
        light[0] = 0;
        light[1] = 0;
        light[2] = 0xFFFF0000;
        s1st_E914((u32)light, (s32 *)0x0609CFC0);
    }
    s1st_09CC8((s32 *)0x0609CFB0);
    MEM16(m + 112) = 0;
    MEM16(m + 114) = 0;
    MEM32(0x0609CFCC) = (u32)m;
    s1st_15620();
    x014_model_matrix(m);
    MEM32(m + 0x90) = 0xF0F0F0F0;
    MEM32(m + 0x9C) = 0xF0F0F0F0;
    MEM32(m + 0xA8) = 0xF0F0F0F0;
    MEM32(m + 0xB4) = 0xF0F0F0F0;
    MEM32(m + 0xC0) = 0xF0F0F0F0;
    MEM32(m + 0xCC) = 0xF0F0F0F0;
    x014_part_draw((u8 *)MEM32(m + 16));
    s1st_CC60(0x06023A30);
    for (i = 0x90; i <= 0xCC; i += 12)
        if (MEM32(m + i) != 0xF0F0F0F0)
            s1st_09BCC(MEM32(m + i), MEM32(m + i + 4), MEM32(m + i + 8), (s32 *)(m + i));
    s1st_15650();
    if (m[0x106] && m[0x103] && !m[0x109])
        x014_shadow_draw(m);
    if (m[0x106] && m[0xEF] && !m[0x109] && !m[0x102]) {
        x014_model_mid(m, (u8 *)v);
        v[1] = 0xFFFF0000;
        for (i = 0, a = 0; i <= 15; i++, a += 0x1000) {
            s1st_145F0(v, (s16)a, MEMS32(m + 0x88) / 2, out);
            x014_burst_new(out, s1st_mulfx(MEM32(m + 0x84), MEM32(m + 48)), (s16)a);
        }
    }
    if (m[0x110] || m[0x10F]) {
        x014_model_pt(m, 33, (u8 *)v);
        if (((MEM32(0x060214CC) >> 1) & 3) == 0) {
            k = 1;
            if (m[0x10A])
                k = 5;
            if (m[0x10F])
                k = 7;
            if (MEMS16(m + 70) == 0x20A6)
                r = x014_ribbon_new(v, 0x1C0000, 0x300000, 4, 0, 0xC0000, 0x2C0000, 8, 0, k);
            else
                r = x014_ribbon_new(v, 0x100000, 0x240000, 4, 0, 0, 0x200000, 8, 0, k);
            x014_ribbon_turn(r, 0, MEMS16(m + 58), (s16)((MEM32(0x060214CC) >> 1) * 0x2345), (s16)0xE600);
            if (r)
                MEM32(r + 76) = 1;
        }
    }
    if (m[0xFE]) {
        x014_model_pt(m, 36, (u8 *)v);
        x014_glint_new(v);
        x014_ribbon_turn(x014_ribbon_new(v, 0, 0xC0000, 1, 0, 0, 0xA0000, 6, 0, 0), 0, MEMS16(m + 58), 0,
                         (s16)0xF000);
    }
}

/* a part's callback: its light (+1's low nibble) *0x0609CFD0, or when that is -1, 2 for parts 0x80 and 0x81 (the
 * model's own light) and 1 for the others */
ORIG(0x060960F8) void x014_light_cb(u8 *part)
{
    u32 b = part[1] & 0xF0;
    part[1] = b;
    if (MEMS16(0x0609CFD0) != -1)
        part[1] = b | MEM16(0x0609CFD0);
    else if ((u8)(part[0] - 0x80) > 1)
        part[1] = b | 1;
    else
        part[1] = b | 2;
}

/* a model's parts' light: k, or -1 its own (+0x118) when it has one, else by part */
ORIG(0x06096134) void x014_model_light(u8 *m, s32 k)
{
    if (!m)
        return;
    if (k == -1 && MEMS16(m + 0x118) != -1)
        MEM16(0x0609CFD0) = MEM16(m + 0x118);
    else
        MEM16(0x0609CFD0) = k;
    x014_model_items(m, 0x060960F8);
}

/* a part's callback: every polygon's attributes from *0x0609CFD4 (its colour kept when that's 0x7FFF) */
ORIG(0x06096174) void x014_attr_cb(u8 *part)
{
    u8 *a, *src;
    u32 i;
    u16 w;
    if (!MEM32(part + 4))
        return;
    a = (u8 *)MEM32(MEM32(part + 4) + 16);
    for (i = 0; i < MEM32(MEM32(part + 4) + 12); i++, a += 12) {
        a[0] = ((u8 *)MEM32(0x0609CFD4))[0];
        a[1] = ((u8 *)MEM32(0x0609CFD4))[1];
        src = (u8 *)MEM32(0x0609CFD4);
        MEM16(a + 2) = MEM16(src + 2);
        MEM16(a + 4) = MEM16(src + 4);
        MEM16(a + 10) = MEM16(src + 10);
        w = MEM16(src + 6);
        if (w != 0x7FFF)
            MEM16(a + 6) = w;
    }
}

/* export 13: a model's polygons all given the attributes at src */
ORIG(0x06096200) void x014_model_attr(u8 *m, u32 src)
{
    if (m) {
        MEM32(0x0609CFD4) = src;
        x014_model_items(m, 0x06096174);
    }
}

/* a variant's polygon lists (24 bytes each, to -1) given gouraud tables base + n, n + 1, ... (at most 0x200; past
 * that the debug screen says "PolyChar_Gstb_Over!!"); the next n */
ORIG(0x0609623C) s32 x014_gouraud_number(u32 *list, s32 base, s32 n)
{
    u32 i;
    u8 *a;
    for (; list[0] != 0xFFFFFFFF; list += 6)
        for (i = 0, a = (u8 *)list[4] + 8; i < list[3]; i++, a += 12) {
#ifdef PLATFORM_PC
            /* wide ids 47b: the record of a polygon past the limit is the side's last one (the original's 0x200 is the
             * far side's first, or, for the far side, record 0x400 = the part pool 0x060B8000: the crash) */
            MEM16(a) = base + (n >= (s32)pc_model_polys_now() ? (s32)pc_model_polys_now() - 1 : n);
            if (n >= (s32)pc_model_polys_now())
                s1st_debug_print(0x06096224, 10, 2);
            else
                n++;
#else
            MEM16(a) = base + n;
            /* FIX_X014_POLY_LIMIT: stop at 0x1FE as X044 does, so record 0x200 (the far side's 0x400, the part pool) is never written;
             * COMBAT_POLYS_552: at 550, so records 0-551 a side and a polygon past them shares the side's last one */
            if (n > (CP552_ON ? CP552_N - 2 : OPT_FIX_X014_POLY_LIMIT ? 0x1FE : 0x1FF))
                s1st_debug_print(0x06096224, 10, 2);
            else
                n++;
#endif
        }
    return n;
}

/* a model's gouraud tables numbered from +0x4E: the first variant's from 0, the others' each after it */
ORIG(0x060962B8) void x014_model_gouraud(u8 *m)
{
    u32 *q;
    s32 n;
    if (!m || !MEM32(m) || !MEM32(MEM32(m)))
        return;
    q = (u32 *)MEM32(MEM32(m));
    n = x014_gouraud_number((u32 *)q[0], MEM16(m + 78), 0);
    for (q++; *q != 0xFFFFFFFF; q++)
        x014_gouraud_number((u32 *)*q, MEM16(m + 78), n);
}

/* export 14: the textured polygons (sort bit 2) of all a model's variants moved to its texture slots (+0x50 + 1 on,
 * past 0xC6 from 0x12B) */
ORIG(0x06096310) void x014_model_textures(u8 *m)
{
    u32 *q, *l;
    u8 *a;
    u32 i;
    if (!m || !MEM32(m) || !MEM32(MEM32(m)))
        return;
    for (q = (u32 *)MEM32(MEM32(m)); *q != 0xFFFFFFFF; q++)
        for (l = (u32 *)*q; l[0] != 0xFFFFFFFF; l += 6)
            for (i = 0, a = (u8 *)l[4]; i < l[3]; i++, a += 12)
                if (a[1] & 4)
                    MEM16(a + 2) = MEM16(a + 2) + (MEM16(a + 2) > 0xC6 ? 0x12B : MEM16(m + 80) + 1);
}

/* an animation's first frame in its parts' tracks (its entry's first word's low 12 bits; 0 for none) */
ORIG(0x060963A0) s32 x014_anim_first(s32 p)
{
    if (!p)
        return 0;
    return MEM16(p) & 0xFFF;
}

/* a model's animation id: its entry (12 bytes, from +4's list), 0 for none */
ORIG(0x060963B8) u8 *x014_anim_find(u8 *m, s32 id)
{
    u8 *e;
    if (!m || !MEM32(m + 4) || id == -1)
        return 0;
    for (e = (u8 *)MEM32(m + 4); MEMS16(e) != -1; e += 12)
        if (MEMS16(e + 4) == id)
            return e;
    return 0;
}

/* a part's tweens: its position (+0x10) from +0x1C to +0x28 over +0x34 frames (+0x36 the frame; the end exactly at
 * the last), its scale (+0x38) from +0x44 to +0x50 over +0x5C (+0x5E), its turn (+0x60) from the quaternion +0x80
 * to +0x70 over +0x90 (+0x92): spherical by its angle +0x9C (0xF0F0F0F0: straight) and 1 / its sine +0xA0, the
 * second end's weight negated for +1 bit 0 */
ORIG(0x060963F4) void x014_part_tween(u8 *p)
{
    s32 t, s, a, b;
    if (MEM16(p + 52)) {
        t = (s16)(MEM16(p + 54) + 1);
        MEM16(p + 54) = t;
        if (t == MEMS16(p + 52)) {
            MEM16(p + 52) = 0;
            MEM32(p + 16) = MEM32(p + 40);
            MEM32(p + 20) = MEM32(p + 44);
            MEM32(p + 24) = MEM32(p + 48);
        } else {
            s = s1st_div(t << 16, MEMS16(p + 52));
            if (MEM32(p + 16) != MEM32(p + 40))
                MEM32(p + 16) = MEM32(p + 28) + s1st_mulfx(MEM32(p + 40) - MEM32(p + 28), s);
            if (MEM32(p + 20) != MEM32(p + 44))
                MEM32(p + 20) = MEM32(p + 32) + s1st_mulfx(MEM32(p + 44) - MEM32(p + 32), s);
            if (MEM32(p + 24) != MEM32(p + 48))
                MEM32(p + 24) = MEM32(p + 36) + s1st_mulfx(MEM32(p + 48) - MEM32(p + 36), s);
        }
    }
    if (MEM16(p + 92)) {
        t = MEMS16(p + 94) + 1;
        MEM16(p + 94) = t;
        s = s1st_div(t << 16, MEMS16(p + 92));
        if (MEM32(p + 56) != MEM32(p + 80))
            MEM32(p + 56) = MEM32(p + 68) + s1st_mulfx(MEM32(p + 80) - MEM32(p + 68), s);
        if (MEM32(p + 60) != MEM32(p + 84))
            MEM32(p + 60) = MEM32(p + 72) + s1st_mulfx(MEM32(p + 84) - MEM32(p + 72), s);
        if (MEM32(p + 64) != MEM32(p + 88))
            MEM32(p + 64) = MEM32(p + 76) + s1st_mulfx(MEM32(p + 88) - MEM32(p + 76), s);
        if (MEMS16(p + 94) == MEMS16(p + 92))
            MEM16(p + 92) = 0;
    }
    if (MEM16(p + 0x90)) {
        t = MEMS16(p + 0x92) + 1;
        MEM16(p + 0x92) = t;
        s = s1st_div(t << 16, MEMS16(p + 0x90));
        if (MEM32(p + 0x9C) == 0xF0F0F0F0) {
            b = s;
            a = 0x10000 - s;
        } else {
            b = s1st_mulfx(MEM32(p + 0xA0), s1st_057E0((s16)s1st_mulfx(s, MEM32(p + 0x9C))));
            a = s1st_mulfx(MEM32(p + 0xA0), s1st_057E0((s16)(MEM32(p + 0x9C) - s1st_mulfx(s, MEM32(p + 0x9C)))));
            if (p[1] & 1)
                b = -b;
        }
        MEM32(p + 96) = s1st_mulfx(a, MEM32(p + 0x80)) + s1st_mulfx(b, MEM32(p + 112));
        MEM32(p + 100) = s1st_mulfx(a, MEM32(p + 0x84)) + s1st_mulfx(b, MEM32(p + 116));
        MEM32(p + 104) = s1st_mulfx(a, MEM32(p + 0x88)) + s1st_mulfx(b, MEM32(p + 120));
        MEM32(p + 108) = s1st_mulfx(a, MEM32(p + 0x8C)) + s1st_mulfx(b, MEM32(p + 124));
        if (MEMS16(p + 0x92) == MEMS16(p + 0x90))
            MEM16(p + 0x90) = 0;
    }
}

/* a part's keys (its track, 64 bytes at *0x0609CFDC + its number (+2) x 64: {the last position, turn and scale
 * keys; their frame tables (16-bit); position x, y, z tables; turn x, y, z, w tables (16-bit, x 4); scale x, y, z
 * tables}): each finished tween started towards the next key (*0x0609CFD8 keys on; its frames the gap), a turn's
 * straight (+0x9C 0xF0F0F0F0; +1 ends 0xFE whatever the ends' dot product), then the tweens stepped */
ORIG(0x0609664C) void x014_part_keys(u8 *p)
{
    u32 *tr = (u32 *)(MEM32(0x0609CFDC) + (MEMS16(p + 2) << 6));
    s32 st = MEMS8(0x0609CFD8);
    s32 k, d, x, y, z, w;
    s16 o;
    if (!MEM16(p + 52)) {
        o = MEM16(p + 0x94);
        k = o;
        if (k != (s32)tr[0] && k != -1) {
            MEM16(p + 0x94) = o + st;
            d = ((s16 *)tr[3])[k] - ((s16 *)tr[3])[k - st];
            MEM32(p + 28) = MEM32(p + 16);
            MEM32(p + 40) = ((u32 *)tr[6])[k];
            MEM32(p + 32) = MEM32(p + 20);
            MEM32(p + 44) = ((u32 *)tr[7])[k];
            MEM32(p + 36) = MEM32(p + 24);
            MEM32(p + 48) = ((u32 *)tr[8])[k];
            MEM16(p + 52) = d;
            if (d < 0)
                MEM16(p + 52) = -d;
            MEM16(p + 54) = 0;
        }
    }
    if (!MEM16(p + 92)) {
        o = MEM16(p + 0x96);
        k = o;
        if (k != (s32)tr[2] && k != -1) {
            MEM16(p + 0x96) = o + st;
            d = ((s16 *)tr[5])[k] - ((s16 *)tr[5])[k - st];
            MEM32(p + 68) = MEM32(p + 56);
            MEM32(p + 80) = ((u32 *)tr[13])[k];
            MEM32(p + 72) = MEM32(p + 60);
            MEM32(p + 84) = ((u32 *)tr[14])[k];
            MEM32(p + 76) = MEM32(p + 64);
            MEM32(p + 88) = ((u32 *)tr[15])[k];
            MEM16(p + 92) = d;
            if (d < 0)
                MEM16(p + 92) = -d;
            MEM16(p + 94) = 0;
        }
    }
    if (!MEM16(p + 0x90)) {
        o = MEM16(p + 0x98);
        k = o;
        if (k != (s32)tr[1] && k != -1) {
            MEM16(p + 0x98) = o + st;
            d = ((s16 *)tr[4])[k] - ((s16 *)tr[4])[k - st];
            MEM32(p + 0x80) = MEM32(p + 96);
            MEM32(p + 112) = ((s16 *)tr[9])[k] << 2;
            MEM32(p + 0x84) = MEM32(p + 100);
            MEM32(p + 116) = ((s16 *)tr[10])[k] << 2;
            MEM32(p + 0x88) = MEM32(p + 104);
            MEM32(p + 120) = ((s16 *)tr[11])[k] << 2;
            MEM32(p + 0x8C) = MEM32(p + 108);
            MEM32(p + 124) = ((s16 *)tr[12])[k] << 2;
            MEM16(p + 0x90) = d;
            if (d < 0)
                MEM16(p + 0x90) = -d;
            MEM16(p + 0x92) = 0;
            x = s1st_mulfx(MEM32(p + 0x80), MEM32(p + 112));
            y = s1st_mulfx(MEM32(p + 0x84), MEM32(p + 116));
            z = s1st_mulfx(MEM32(p + 0x88), MEM32(p + 120));
            w = s1st_mulfx(MEM32(p + 0x8C), MEM32(p + 124));
            if (x + y + z + w < 0)
                p[1] = p[1] | 1;
            else
                p[1] = 0xFE;
            p[1] = 0xFE;
            MEM32(p + 0x9C) = 0xF0F0F0F0;
        }
    }
    x014_part_tween(p);
}

/* a model's animation frame (the animation +0x66, its entry; none: nothing): the clock +0x5C on by the speed +0x54
 * x the direction +0x10C, +0xF7 from +0xEE; a hold (+0x6E) counting down to the next animation (+0x6C); the ends and
 * turns its flags ask for (+0xF0 with +0x101: stopped; +0xE9 / +0xF2 with +0x102 or +0x100: the next of the kind,
 * x014_97490; +0xF2 forwards or +0xE8 backwards: reversed); past its length (or before 0) stopped at its rest, else
 * its parts' keys stepped once a frame (*0x0609CFDC the parts' tracks, *0x0609CFD8 the direction); then the flags'
 * switches (+0x107, +0x110-0x113) and a sound (+0x11A; 0xFF the sound 0xFB) for +0xF3 */
ORIG(0x060968EC) void x014_model_anim(u8 *m)
{
    u8 *e = x014_anim_find(m, MEMS16(m + 102));
    s16 h;
    if (!m || !e || MEMS16(m + 102) == -1)
        return;
    MEM32(m + 92) = MEM32(m + 92) + MEM32(m + 84) * (s8)m[0x10C];
    m[0xF7] = m[0xEE];
    h = MEM16(m + 110);
    if (h) {
        if (MEM32(m + 84))
            MEM16(m + 110) = h - 1;
        if (!MEM16(m + 110)) {
            x014_anim_start(m, MEMS16(m + 108));
            MEM16(m + 108) = -1;
            return;
        }
    }
    if (m[0xF0] && m[0x101]) {
        x014_anim_start(m, -1);
        return;
    }
    if (m[0xE9] && m[0x102]) {
        x014_anim_seek(m, MEMS16(m + 102), x014_event_first(m, MEMS16(m + 102), 1));
        return;
    }
    if (m[0xF2] && m[0x102]) {
        x014_anim_seek(m, MEMS16(m + 102), x014_event_first(m, MEMS16(m + 102), 10));
        return;
    }
    if (m[0xE9] && m[0x100]) {
        x014_anim_seek(m, MEMS16(m + 102), x014_event_first(m, MEMS16(m + 102), 0));
        return;
    }
    if (m[0xF2] && (s8)m[0x10C] == 1 && m[0x100]) {
        x014_anim_dir(m, -1);
        return;
    }
    if (m[0xE8] && (s8)m[0x10C] == -1) {
        x014_anim_dir(m, 1);
        return;
    }
    if ((s16)(MEM32(m + 92) >> 16) >= MEMS16(e + 2) || MEMS32(m + 92) < 0) {
        x014_anim_start(m, 0);
        MEM32(m + 84) = MEM32(m + 96);
    } else {
        MEM32(0x0609CFDC) = (MEM16(e) & 0x1000) ? MEM32(m + 24) : MEM32(m + 12);
        MEM8(0x0609CFD8) = m[0x10C];
        MEM32(m + 88) = MEM32(m + 88) + MEM32(m + 84);
        x014_events_clear(m);
        while (MEMS32(m + 88) > 0xFFFF) {
            MEM32(m + 88) = MEM32(m + 88) + 0xFFFF0000;
            if (MEM32(0x0609CFDC))
                x014_model_parts(m, 0x0609664C);
            x014_anim_events(m);
        }
    }
    if (m[0xEC])
        m[0x107] = 1;
    if (m[0xED])
        m[0x107] = 0;
    if (m[0xF8])
        m[0x110] = 1;
    if (m[0xF9])
        m[0x110] = 0;
    if (m[0xFA])
        m[0x111] = 1;
    if (m[0xFB])
        m[0x111] = 0;
    if (m[0xFC])
        m[0x112] = 1;
    if (m[0xFD])
        m[0x112] = 0;
    if (m[0xFE])
        m[0x113] = 1;
    if (m[0xFF])
        m[0x113] = 0;
    if (m[0xF3]) {
        if (MEMS16(m + 0x11A) == 0xFF)
            s1st_sound(0xFB);
        else
            s1st_sound(MEMS16(m + 0x11A) + 0x200);
    }
}

/* a model playing an animation: its speed (+0x54) set, not at its end (+0x100, +0x102), an animation chosen */
ORIG(0x06096BF4) s32 x014_anim_busy(u8 *m)
{
    s32 r;
    if (!m)
        return 0;
    r = MEM32(m + 84) ? 1 : 0;
    if (m[0x100])
        r = 0;
    if (m[0x102])
        r = 0;
    if (!MEM16(m + 102))
        r = 0;
    if (MEMS16(m + 102) == -1)
        r = 0;
    return r;
}

/* export 16: frames waited while a model's animation plays, 120 at most */
ORIG(0x06096C3C) void x014_anim_wait(u8 *m)
{
    s32 i;
    if (!m)
        return;
    for (i = 0; x014_anim_busy(m);) {
        s1st_frame_wait(1);
        if (++i > 119)
            break;
    }
}

/* the index of v among n 16-bit values (0 when absent) */
ORIG(0x06096C7C) s32 x014_find16(s16 *a, s32 n, s32 v)
{
    s32 i;
    for (i = 0; i < n; i++, a++)
        if (*a == v)
            return i;
    return 0;
}

/* a part's callback: posed at the key at frame *0x0609CFE0 (each kind's key there, or 0), its tweens stopped, its key
 * counters past it */
ORIG(0x06096C9C) void x014_part_pose(u8 *p)
{
    u32 *tr = (u32 *)(MEM32(0x0609CFDC) + (MEMS16(p + 2) << 6));
    u32 v;
    s32 k;
    MEM16(p + 0x94) = x014_find16((s16 *)tr[3], tr[0], MEM32(0x0609CFE0));
    MEM16(p + 0x96) = x014_find16((s16 *)tr[5], tr[2], MEM32(0x0609CFE0));
    MEM16(p + 0x98) = x014_find16((s16 *)tr[4], tr[1], MEM32(0x0609CFE0));
    k = MEMS16(p + 0x94);
    v = ((u32 *)tr[6])[k];
    MEM32(p + 16) = v;
    MEM32(p + 40) = v;
    MEM32(p + 28) = v;
    v = ((u32 *)tr[7])[MEMS16(p + 0x94)];
    MEM32(p + 20) = v;
    MEM32(p + 44) = v;
    MEM32(p + 32) = v;
    v = ((u32 *)tr[8])[MEMS16(p + 0x94)];
    MEM32(p + 24) = v;
    MEM32(p + 48) = v;
    MEM32(p + 36) = v;
    v = ((u32 *)tr[13])[MEMS16(p + 0x96)];
    MEM32(p + 56) = v;
    MEM32(p + 80) = v;
    MEM32(p + 68) = v;
    v = ((u32 *)tr[14])[MEMS16(p + 0x96)];
    MEM32(p + 60) = v;
    MEM32(p + 84) = v;
    MEM32(p + 72) = v;
    v = ((u32 *)tr[15])[MEMS16(p + 0x96)];
    MEM32(p + 64) = v;
    MEM32(p + 88) = v;
    MEM32(p + 76) = v;
    v = ((s16 *)tr[9])[MEMS16(p + 0x98)] << 2;
    MEM32(p + 96) = v;
    MEM32(p + 112) = v;
    MEM32(p + 0x80) = v;
    v = ((s16 *)tr[10])[MEMS16(p + 0x98)] << 2;
    MEM32(p + 100) = v;
    MEM32(p + 116) = v;
    MEM32(p + 0x84) = v;
    v = ((s16 *)tr[11])[MEMS16(p + 0x98)] << 2;
    MEM32(p + 104) = v;
    MEM32(p + 120) = v;
    MEM32(p + 0x88) = v;
    v = ((s16 *)tr[12])[MEMS16(p + 0x98)] << 2;
    MEM32(p + 108) = v;
    MEM32(p + 124) = v;
    MEM32(p + 0x8C) = v;
    MEM16(p + 54) = 0;
    MEM16(p + 52) = 0;
    MEM16(p + 94) = 0;
    MEM16(p + 92) = 0;
    MEM16(p + 0x92) = 0;
    MEM16(p + 0x90) = 0;
    MEM16(p + 0x94) = MEM16(p + 0x94) + 1;
    MEM16(p + 0x96) = MEM16(p + 0x96) + 1;
    MEM16(p + 0x98) = MEM16(p + 0x98) + 1;
}

/* export 17: a model's animation id started (+0x66) at its first frame (*0x0609CFE0; +0x6A that less 1), the
 * clock and the end flags cleared, the speed 1 (the rest speed +0x60 for animation 0), the parts posed
 * (the animation loaded for one flagged 0x1000: its data (+0x18) used, "!! Nothing Extern Anime" on the debug
 * screen when another is loaded) */
ORIG(0x06096E6C) void x014_anim_start(u8 *m, s32 id)
{
    u8 *e = x014_anim_find(m, id);
    if (!m)
        return;
    if (e && (MEM16(e) & 0x1000) && MEMS16(m + 104) != id) {
        s1st_debug_print(0x06096E54, 10, 6);
        return;
    }
    MEM16(m + 102) = id;
    if (!e)
        return;
    MEM32(0x0609CFE0) = x014_anim_first((s32)e);
    MEM32(m + 92) = 0;
    MEM32(m + 88) = 0;
    m[0x100] = 0;
    m[0x101] = 0;
    m[0x102] = 0;
    m[0x107] = 0;
    m[0x110] = 0;
    m[0x111] = 0;
    m[0x112] = 0;
    m[0x113] = 0;
    MEM16(m + 62) = 0;
    MEM16(m + 106) = MEM32(0x0609CFE0);
    if (!MEM16(m + 102))
        MEM32(m + 84) = MEM32(m + 96);
    else
        MEM32(m + 84) = 0x10000;
    MEM32(0x0609CFDC) = (MEM16(e) & 0x1000) ? MEM32(m + 24) : MEM32(m + 12);
    if (MEM32(0x0609CFDC))
        x014_model_parts(m, 0x06096C9C);
    MEM16(m + 106) = MEM32(0x0609CFE0) - 1;
    x014_events_clear(m);
    x014_anim_events(m);
}

/* a model's animation started, loaded first when it is one of the loaded kind (waiting for the load) */
ORIG(0x06096FB8) void x014_anim_play(u8 *m, s32 id)
{
    u8 *e;
    if (!m)
        return;
    e = x014_anim_find(m, id);
    if (!e)
        return;
    if (MEM16(e) & 0x1000) {
        x014_anim_load(m, id);
        if (MEMS16(m + 104) == -1)
            return;
        while (MEM16(0x0609D4C0))
            s1st_frame_wait(1);
    }
    x014_anim_start(m, id);
}

static inline __attribute__((always_inline)) s32 absdiff(s32 a, s32 b)
{
    return a - b >= 0 ? a - b : b - a;
}

/* a part posed at frame *0x0609CFE0 playing forwards (*0x0609CFD8 1: between the first key later than it and the one
 * before) or backwards (between the first key at it or later and the one before): its tweens set from the earlier
 * key to the later, that far on; its key counters past them */
ORIG(0x06097030) void x014_part_seek(u8 *p)
{
    u32 *tr = (u32 *)(MEM32(0x0609CFDC) + (MEMS16(p + 2) << 6));
    s32 dir = MEMS8(0x0609CFD8);
    s32 pn = 0, pp = 0, sn = 0, sp = 0, tn = 0, tp = 0;
    s32 i, x, y, z, w;
    s16 *f;
    if (dir == 1) {
        for (i = 0, f = (s16 *)tr[3]; i < (s32)tr[0]; i++, f++)
            if (*f > MEMS32(0x0609CFE0)) {
                pn = i;
                pp = i - 1;
                if (pp < 0)
                    pp = 0;
                break;
            }
        for (i = 0, f = (s16 *)tr[5]; i < (s32)tr[2]; i++, f++)
            if (*f > MEMS32(0x0609CFE0)) {
                sn = i;
                sp = i - 1;
                if (sp < 0)
                    sp = 0;
                break;
            }
        for (i = 0, f = (s16 *)tr[4]; i < (s32)tr[1]; i++, f++)
            if (*f > MEMS32(0x0609CFE0)) {
                tn = i;
                tp = i - 1;
                if (tp < 0)
                    tp = 0;
                break;
            }
    } else {
        for (i = 0, f = (s16 *)tr[3]; i < (s32)tr[0]; i++, f++)
            if (*f >= MEMS32(0x0609CFE0)) {
                pp = i;
                pn = i - 1;
                if (pn < 0)
                    pn = 0;
                break;
            }
        for (i = 0, f = (s16 *)tr[5]; i < (s32)tr[2]; i++, f++)
            if (*f >= MEMS32(0x0609CFE0)) {
                sp = i;
                sn = i - 1;
                if (sn < 0)
                    sn = 0;
                break;
            }
        for (i = 0, f = (s16 *)tr[4]; i < (s32)tr[1]; i++, f++)
            if (*f >= MEMS32(0x0609CFE0)) {
                tp = i;
                tn = i - 1;
                if (tn < 0)
                    tn = 0;
                break;
            }
    }
    MEM32(p + 28) = ((u32 *)tr[6])[pp];
    MEM32(p + 40) = ((u32 *)tr[6])[pn];
    MEM32(p + 32) = ((u32 *)tr[7])[pp];
    MEM32(p + 44) = ((u32 *)tr[7])[pn];
    MEM32(p + 36) = ((u32 *)tr[8])[pp];
    MEM32(p + 48) = ((u32 *)tr[8])[pn];
    MEM32(p + 68) = ((u32 *)tr[13])[sp];
    MEM32(p + 80) = ((u32 *)tr[13])[sn];
    MEM32(p + 72) = ((u32 *)tr[14])[sp];
    MEM32(p + 84) = ((u32 *)tr[14])[sn];
    MEM32(p + 76) = ((u32 *)tr[15])[sp];
    MEM32(p + 88) = ((u32 *)tr[15])[sn];
    MEM32(p + 0x80) = ((s16 *)tr[9])[tp] << 2;
    MEM32(p + 0x84) = ((s16 *)tr[10])[tp] << 2;
    MEM32(p + 0x88) = ((s16 *)tr[11])[tp] << 2;
    MEM32(p + 0x8C) = ((s16 *)tr[12])[tp] << 2;
    MEM32(p + 112) = ((s16 *)tr[9])[tn] << 2;
    MEM32(p + 116) = ((s16 *)tr[10])[tn] << 2;
    MEM32(p + 120) = ((s16 *)tr[11])[tn] << 2;
    MEM32(p + 124) = ((s16 *)tr[12])[tn] << 2;
    MEM16(p + 52) = absdiff(((s16 *)tr[3])[pn], ((s16 *)tr[3])[pp]);
    MEM16(p + 92) = absdiff(((s16 *)tr[5])[sn], ((s16 *)tr[5])[sp]);
    MEM16(p + 0x90) = absdiff(((s16 *)tr[4])[tn], ((s16 *)tr[4])[tp]);
    MEM16(p + 54) = absdiff(MEMS32(0x0609CFE0), ((s16 *)tr[3])[pp]);
    MEM16(p + 94) = absdiff(MEMS32(0x0609CFE0), ((s16 *)tr[5])[sp]);
    MEM16(p + 0x92) = absdiff(MEMS32(0x0609CFE0), ((s16 *)tr[4])[tp]);
    if (!MEM16(p + 52)) {
        MEM16(p + 52) = 1;
        MEM16(p + 54) = 0;
    }
    if (!MEM16(p + 92)) {
        MEM16(p + 92) = 1;
        MEM16(p + 94) = 0;
    }
    if (!MEM16(p + 0x90)) {
        MEM16(p + 0x90) = 1;
        MEM16(p + 0x92) = 0;
    }
    x = s1st_mulfx(MEM32(p + 0x80), MEM32(p + 112));
    y = s1st_mulfx(MEM32(p + 0x84), MEM32(p + 116));
    z = s1st_mulfx(MEM32(p + 0x88), MEM32(p + 120));
    w = s1st_mulfx(MEM32(p + 0x8C), MEM32(p + 124));
    if (x + y + z + w < 0)
        p[1] = p[1] | 1;
    else
        p[1] = 0xFE;
    p[1] = 0xFE;
    MEM32(p + 0x9C) = 0xF0F0F0F0;
    x014_part_tween(p);
    MEM16(p + 0x94) = dir + pn;
    MEM16(p + 0x96) = dir + sn;
    MEM16(p + 0x98) = dir + tn;
}

/* export 19: a model's animation id from frame frame (0: x014_anim_start): the clock there, the switches cleared for
 * another animation, the parts sought to it in the model's direction (+0x10C) */
ORIG(0x06097490) void x014_anim_seek(u8 *m, s32 id, s32 frame)
{
    u8 *e = x014_anim_find(m, id);
    if (!m || !e)
        return;
    if (!frame) {
        x014_anim_start(m, id);
        return;
    }
    MEM32(0x0609CFE0) = x014_anim_first((s32)e) + frame;
    if (MEMS16(m + 102) != id) {
        m[0x107] = 0;
        MEM16(m + 62) = 0;
        m[0x110] = 0;
        m[0x111] = 0;
        m[0x112] = 0;
        m[0x113] = 0;
    }
    MEM16(m + 102) = id;
    MEM32(m + 92) = frame << 16;
    MEM32(m + 88) = 0;
    if (!MEM16(m + 102))
        MEM32(m + 84) = MEM32(m + 96);
    else
        MEM32(m + 84) = 0x10000;
    MEM32(0x0609CFE0) = MEM32(0x0609CFE0) - (s8)m[0x10C];
    MEM32(0x0609CFDC) = (MEM16(e) & 0x1000) ? MEM32(m + 24) : MEM32(m + 12);
    MEM8(0x0609CFD8) = m[0x10C];
    if (MEM32(0x0609CFDC))
        x014_model_parts(m, 0x06097030);
    MEM16(m + 106) = MEM32(0x0609CFE0);
    x014_events_clear(m);
    x014_anim_events(m);
}

/* export 20: a model's animation speed (not below 0) */
ORIG(0x060975C8) void x014_anim_speed(u8 *m, s32 v)
{
    if (m) {
        if (v < 0)
            v = 0;
        MEM32(m + 84) = v;
    }
}

/* export 21: a model's animation direction (1 or -1; anything else 1), the animation sought to its frame now when it
 * changes */
ORIG(0x060975DC) void x014_anim_dir(u8 *m, s32 d)
{
    if (!m)
        return;
    if (d != 1 && d != -1)
        d = 1;
    if ((s8)m[0x10C] == d)
        return;
    m[0x10C] = d;
    x014_anim_seek(m, MEMS16(m + 102), MEMS16(m + 92));
}

/* the events of kind 6 (4 bytes each from the entry's +8: {frame, kind}, to -1) at or before an animation's frame k;
 * nothing calls it */
ORIG(0x0609761C) s32 x014_events_before(u8 *m, s32 id, s32 k)
{
    u8 *e = x014_anim_find(m, id);
    s16 *v = e ? (s16 *)MEM32(e + 8) : 0;
    s32 n = 0;
    if (!m || !e || !v)
        return 0;
    for (k += x014_anim_first((s32)e); *v != -1; v += 2)
        if (v[1] == 6 && v[0] <= k)
            n++;
    return n;
}

/* event number n (from 0) of kind in a model's animation id: its frame from the animation's first; for kinds 4 and
 * 5 when it has none, the model's own (+0x40, +0x42); 0 without */
ORIG(0x0609768C) s32 x014_event_frame(u8 *m, s32 id, s32 kind, s32 n)
{
    u8 *e = x014_anim_find(m, id);
    s16 *v = e ? (s16 *)MEM32(e + 8) : 0;
    s32 f = 0;
    if (!m || !e || !v)
        return 0;
    f = -1;
    for (; *v != -1; v += 2)
        if (v[1] == kind) {
            f = v[0] - x014_anim_first((s32)e);
            if (!n)
                break;
            n--;
        }
    if (f == -1) {
        if (kind == 4 && MEM16(m + 64))
            f = MEMS16(m + 64) - x014_anim_first((s32)e);
        if (kind == 5 && MEM16(m + 66))
            f = MEMS16(m + 66) - x014_anim_first((s32)e);
    }
    if (f == -1)
        f = 0;
    return f;
}

/* the first event of kind in a model's animation: its frame */
ORIG(0x06097758) s32 x014_event_first(u8 *m, s32 id, s32 kind)
{
    return x014_event_frame(m, id, kind, 0);
}

/* the events of kind in a model's animation (with the model's own for 4 and 5) */
ORIG(0x0609776C) s32 x014_event_count(u8 *m, s32 id, s32 kind)
{
    u8 *e = x014_anim_find(m, id);
    s16 *v = e ? (s16 *)MEM32(e + 8) : 0;
    s32 n = 0;
    if (!m || !e || !v)
        return 0;
    for (; *v != -1; v += 2)
        if (v[1] == kind)
            n++;
    if (kind == 4 && MEM16(m + 64))
        n++;
    if (kind == 5 && MEM16(m + 66))
        n++;
    return n;
}

/* the hits (events of kind 6) in a model's animation */
ORIG(0x060977E8) s32 x014_hit_count(u8 *m, s32 id)
{
    return x014_event_count(m, id, 6);
}

/* a model's event flags (+0xE8-0xF3, +0xF8-0xFF) cleared */
ORIG(0x060977FC) void x014_events_clear(u8 *m)
{
    if (!m)
        return;
    m[0xE8] = 0;
    m[0xE9] = 0;
    m[0xEA] = 0;
    m[0xEB] = 0;
    m[0xEC] = 0;
    m[0xED] = 0;
    m[0xEE] = 0;
    m[0xEF] = 0;
    m[0xF0] = 0;
    m[0xF1] = 0;
    m[0xF2] = 0;
    m[0xF3] = 0;
    m[0xF8] = 0;
    m[0xF9] = 0;
    m[0xFA] = 0;
    m[0xFB] = 0;
    m[0xFC] = 0;
    m[0xFD] = 0;
    m[0xFE] = 0;
    m[0xFF] = 0;
}

/* a model's frame counter (+0x6A) on by its direction (below 0: 0, nothing more) and the flags of the events there:
 * kinds 0-8 and 10 (+0xE8, +0xE9, +0xEC, +0xED, +0xEA, +0xEB, +0xEE, +0xEF, +0xF0, +0xF2), 22-29 (+0xF8-0xFF), a
 * sound for the others with a high byte (+0xF3, +0x11A its low byte); kinds 4 and 5 also at the model's own frames
 * (+0x40, +0x42) */
ORIG(0x060978A8) void x014_anim_events(u8 *m)
{
    u8 *e = x014_anim_find(m, MEMS16(m + 102));
    s16 *v = e ? (s16 *)MEM32(e + 8) : 0;
    s32 f, k;
    if (!m || !e || !v)
        return;
    f = (s16)(MEM16(m + 106) + (s8)m[0x10C]);
    MEM16(m + 106) = f;
    if (f < 0) {
        MEM16(m + 106) = 0;
        return;
    }
    for (; *v != -1; v += 2) {
        if (v[0] != f)
            continue;
        k = v[1];
        if (k == 0)
            m[0xE8] = 1;
        else if (k == 1)
            m[0xE9] = 1;
        else if (k == 4)
            m[0xEA] = 1;
        else if (k == 5)
            m[0xEB] = 1;
        else if (k == 2)
            m[0xEC] = 1;
        else if (k == 3)
            m[0xED] = 1;
        else if (k == 6)
            m[0xEE] = 1;
        else if (k == 7)
            m[0xEF] = 1;
        else if (k == 8)
            m[0xF0] = 1;
        else if (k == 10)
            m[0xF2] = 1;
        else if (k == 22)
            m[0xF8] = 1;
        else if (k == 23)
            m[0xF9] = 1;
        else if (k == 24)
            m[0xFA] = 1;
        else if (k == 25)
            m[0xFB] = 1;
        else if (k == 26)
            m[0xFC] = 1;
        else if (k == 27)
            m[0xFD] = 1;
        else if (k == 28)
            m[0xFE] = 1;
        else if (k == 29)
            m[0xFF] = 1;
        else if (k & 0xFF00) {
            m[0xF3] = 1;
            MEM16(m + 0x11A) = (u8)v[1];
        }
    }
    if (MEM16(m + 64) && MEMS16(m + 64) == f)
        m[0xEA] = 1;
    if (MEM16(m + 66) && MEMS16(m + 66) == f)
        m[0xEB] = 1;
}

/* ---- the vanishing: a plane rising through a model (the record *0x0609CFE4: +0x10 its height, +0x14 7 below, +0x1C
 * its rise a frame, +0x18 1 when nothing is left above it) -------------------------------------------------------- */

/* a polygon list cut by the plane: polygons (by their first point, as placed) below the band hidden (attribute +1
 * 127), in it given the mode bit 0x100; any at or above the band's foot keeps the effect going */
ORIG(0x06097A5C) void x014_vanish_list(u32 list)
{
    s32 v[3];
    u32 pts = MEM32(list), i;
    u8 *pl = (u8 *)MEM32(list + 8), *a = (u8 *)MEM32(list + 16), *o = (u8 *)MEM32(0x0609CFE4);
    s32 hi, lo, gone = 1;
    if (!o)
        return;
    hi = MEM32(o + 16);
    lo = MEM32(o + 20);
    for (i = 0; i < MEM32(list + 12); i++, a += 12, pl += 20) {
        s1st_13224(pts + MEMS16(pl + 12) * 12, v);
        if (v[1] < lo)
            a[1] = 127;
        else {
            gone = 0;
            if (v[1] < hi)
                MEM16(a + 4) = MEM16(a + 4) | 0x100;
        }
    }
    if (!gone)
        MEM32(MEM32(0x0609CFE4) + 24) = 0;
}

/* a part's callback: its polygon list cut, through its own placement for parts 48 and 0x81 */
ORIG(0x06097B00) void x014_vanish_cb(u8 *part)
{
    s32 mtx[12];
    u32 c;
    if (!MEM32(part + 4))
        return;
    c = part[0];
    if (c == 48 || c == 0x81) {
        s1st_15620();
        s1st_142CC(MEM32(part + 12), MEM32(part + 16), MEM32(part + 20));
        x014_quat_matrix(part + 24, mtx);
        s1st_C7F0(mtx);
        x014_vanish_list(MEM32(part + 4));
        s1st_15650();
    } else
        x014_vanish_list(MEM32(part + 4));
}

/* the vanishing's frame (a status effect's step, its record +8 1): the plane risen, the model's parts cut, the
 * effect ended when nothing is left */
ORIG(0x06097B74) void x014_vanish_step(u8 *fx, u8 *m)
{
    if (MEMS16(fx + 8) != 1)
        return;
    MEM32(fx + 24) = 1;
    MEM32(fx + 16) = MEM32(fx + 16) + MEM32(fx + 28);
    MEM32(fx + 20) = MEM32(fx + 16) + 0xFFF90000;
    s1st_15676();
    MEM32(0x0609CFE4) = (u32)fx;
    x014_model_items_placed(m, 0x06097B00);
    s1st_15650();
    if (MEM32(fx + 24))
        x014_fx_end((u32)fx);
}

/* a model's vanishing started: the plane from its foot (its point 2 less its half-height), rising a sixteenth of the
 * half-height a frame; its record */
ORIG(0x06097BE0) u8 *x014_vanish_start(u8 *m)
{
    s32 v[3];
    u8 *fx;
    if (!m)
        return 0;
    fx = x014_fx_attach(m, 0x06097B74);
    if (!fx)
        return 0;
    x014_cam_point(m, v, 2);
    MEM32(fx + 16) = v[1] - MEM32(m + 0x1AC);
    MEM32(fx + 28) = MEMS32(m + 0x1AC) / 16;
    return fx;
}

#if OPT_POLYGON_DEFEAT
/* ---- option POLYGON_DEFEAT (polygon_defeat.h; the owner's GT1, 6 Dec 2026): a defeated model falls apart into its parts as Jubei's
 * Instant Kill breaks its target (EFFECT.BIN block 17: e17_part_draw, e17_fly_init and e17_main_task's flight, the same numbers), in
 * place of the vanishing. Six HELPERs in dead slot tails (x014_model_step's, x014_anim_step's, x014_ribbon_step's, x014_cam_fit's,
 * x014_floor_colours' and x014_events_clear's); the parts' records at PD_AT (the combat scene's free work RAM: docs/RAM_SLACK.md) */

/* a part's record filled when the model is measured (the part's placement on the matrix, under the unit matrix): that matrix (the
 * part's in the model), the centre of its objects' box (block 17's e17_obj_box), that centre's height in the model, a speed of 4.0
 * out along it from the model's origin and a spin of up to 0.1 turn either way on each axis at random (e17_fly_init); scale 1.0, or
 * 0 for a part the model would not show (hide: a zero scale on its way), never drawn */
HELPER(0x0609783C)
ORIG(0x0609783C) void x014_pd_rec(PdPart *r, u8 *n, s32 hide)
{
    PdVars *v = PD_V;
    u8 *it;
    s32 w[3], s;
    s32 (*p)[3];
    u32 i, k;
    s1st_0A274(r->mtx);
    for (k = 0; k < 3; k++) {
        v->lo[k] = 0x27100000;
        v->hi[k] = -0x27100000;
    }
    for (it = (u8 *)MEM32(n + 12); it; it = (u8 *)MEM32(it + 8))
        if (MEM32(it + 4))
            for (i = 0, p = (s32 (*)[3])MEM32(MEM32(it + 4)); i < MEM32(MEM32(it + 4) + 4); i++, p++)
                for (k = 0; k < 3; k++) {
                    if (v->hi[k] < (*p)[k])
                        v->hi[k] = (*p)[k];
                    if (v->lo[k] > (*p)[k])
                        v->lo[k] = (*p)[k];
                }
    for (k = 0; k < 3; k++) {
        r->mid[k] = (v->hi[k] + v->lo[k]) / 2;
        r->pos[k] = 0;
        r->ang[k] = 0;
    }
    s1st_13224((u32)r->mid, w);
    r->wy = w[1];
    s = s1st_divfx(s1st_sqrtfx(s1st_mulfx(w[0], w[0]) + s1st_mulfx(w[1], w[1]) + s1st_mulfx(w[2], w[2])), 0x40000);
    for (k = 0; k < 3; k++) {
        r->v[k] = s1st_mulfx(w[k], s);
        r->spin[k] = s1st_mulfx(0x1999, s1st_rand16() - 0x8000);
    }
    r->scale = hide ? 0 : 0x10000;
}

/* a part and its later siblings measured, each with its children, each part taking the next record (every part, whatever its
 * scale, so that the records stay in step with the drawing whatever the model's animation does later; past PD_MAX only counted):
 * its placement as x014_part_draw makes it (+0x10 position, +0x60 turn, +0x38 scale), its record (x014_pd_rec) */
HELPER(0x060955B8)
ORIG(0x060955B8) void x014_pd_measure(u8 *n, s32 hide)
{
    PdVars *v = PD_V;
    s32 mtx[12], own;
    for (; n; n = (u8 *)MEM32(n + 8)) {
        own = hide || !MEM32(n + 56) || !MEM32(n + 60) || !MEM32(n + 64);
        s1st_15620();
        s1st_142CC(MEM32(n + 16), MEM32(n + 20), MEM32(n + 24));
        x014_quat_matrix(n + 96, mtx);
        s1st_C7F0(mtx);
        s1st_156F0(MEM32(n + 56), MEM32(n + 60), MEM32(n + 64));
        if (v->n < PD_MAX)
            x014_pd_rec(&PD_PARTS[v->n], n, own);
        v->n++;
        if (MEM32(n + 4))
            x014_pd_measure((u8 *)MEM32(n + 4), own);
        s1st_15650();
    }
}

/* a part and its later siblings drawn, each with its children, under the model's placement: the record's offset, matrix, turn
 * (z, y, x) and scale about its centre, then its items as x014_part_draw draws them (polygon lists 0 and 0x80 lit by +1, table 2
 * by the light itself; placed items 48 and 0x81 not with +0x108; no point kept); from PD_FADE it fades out (a mesh, then gone) */
HELPER(0x06095160)
ORIG(0x06095160) void x014_pd_draw(u8 *n)
{
    PdVars *v = PD_V;
    PdPart *r;
    u8 *it, *a;
    s32 mtx[12], t;
    u32 c, list, i;
    for (; n; n = (u8 *)MEM32(n + 8)) {
        t = v->age - PD_FADE - (v->n & 15);                  /* its fade out: PD_MESH frames as a mesh, then gone */
        r = &PD_PARTS[v->n++];
        if (t >= PD_MESH)
            r->scale = 0;
        if (r->scale) {
            s1st_15620();
            s1st_055BC(r->pos[0], r->pos[1], r->pos[2]);
            s1st_C7F0(r->mtx);
            s1st_055BC(r->mid[0], r->mid[1], r->mid[2]);
            s1st_09B54(r->ang[2]);
            s1st_09ADC(r->ang[1]);
            s1st_09A64(r->ang[0]);
            s1st_156F0(r->scale, r->scale, r->scale);
            s1st_055BC(-r->mid[0], -r->mid[1], -r->mid[2]);
            for (it = (u8 *)MEM32(n + 12); it; it = (u8 *)MEM32(it + 8)) {
                c = it[0];
                list = MEM32(it + 4);
                if (!list || ((c == 48 || c == 0x81) && v->model[0x108]))
                    continue;
                if (t >= 0)
                    for (i = MEM32(list + 12), a = (u8 *)MEM32(list + 16); i; i--, a += 12)
                        MEM16(a + 4) = MEM16(a + 4) | 0x100;        /* as x014_vanish_list: the mesh bit */
                s1st_15620();
                if (c != 0 && c != 0x80) {
                    s1st_142CC(MEM32(it + 12), MEM32(it + 16), MEM32(it + 20));
                    if (c == 48 || c == 0x81) {
                        x014_quat_matrix(it + 24, mtx);
                        s1st_C7F0(mtx);
                        s1st_156F0(MEM32(it + 40), MEM32(it + 44), MEM32(it + 48));
                    }
                }
                s1st_13424(x014_ramp_of((s8)it[1]));
                s1st_13374(list, (u32)((c == 0 || c == 0x80) && (s8)it[1] == 2 ? v->light : v->light_s));
                s1st_15650();
            }
            s1st_15650();
        }
        if (MEM32(n + 4))
            x014_pd_draw((u8 *)MEM32(n + 4));
    }
}

/* the parts moved a frame as block 17 moves them: each flies on, slows to 0.95 a frame in x and z, turns, shrinks to 0.99 a frame,
 * falls 0.3 a frame faster above the floor, on it bounces back at half its speed (stopped below 0.5) with its spin halved, until it
 * lies still (spin 0) */
HELPER(0x060927A4)
ORIG(0x060927A4) void x014_pd_move(void)
{
    PdPart *r = PD_PARTS;
    s32 i, k, a;
    for (i = 0; i < PD_V->n; i++, r++) {
        for (k = 0; k < 3; k++) {
            r->pos[k] += r->v[k];
            r->ang[k] += r->spin[k];
        }
        r->v[0] = s1st_mulfx(r->v[0], 0xF333);
        r->v[2] = s1st_mulfx(r->v[2], 0xF333);
        r->scale = s1st_mulfx(r->scale, 0xFD70);
        if (r->pos[1] + r->wy < 0) {
            r->v[1] += 0x4CCC;
        } else if (r->v[1] <= 0) {
            r->pos[1] = -r->wy;
            r->spin[0] = r->spin[1] = r->spin[2] = 0;
        } else {
            a = r->v[1] < 0 ? -r->v[1] : r->v[1];
            if (a <= 0x7FFF)
                r->v[1] = 0;
            r->v[1] = -r->v[1] / 2;
            for (k = 0; k < 3; k++)
                r->spin[k] /= 2;
        }
    }
}

/* the breaking model's frame (a status effect's step; its record's +PD_DONE set once it is over): the parts drawn under the
 * scene's camera (0x06023A60) and the model's placement, lit as x014_model_draw and x014_model_render light the model (its pulse
 * ramp, the light 0x0609D350 through the camera over its scale, table 2 the light itself; unit 38's from straight above), then
 * moved (x014_pd_move). After PD_SETTLE frames, every part gone, the fall goes on (x014_fall_step). The model itself stays hidden
 * (+0x106, each frame: a spell's effect, still running at its hit, may show its target again at its end) */
HELPER(0x06099C84)
ORIG(0x06099C84) void x014_pd_step(u8 *fx, u8 *m)
{
    PdVars *v = PD_V;
    s32 l[3], lv[3], k;
    s1st_1342A((u16)x014_pulse_colour(MEMS16(m + 0x116)));
    s1st_15620();
    s1st_CC60(0x06023A60);
    for (k = 0; k < 3; k++)
        l[k] = MEM32(0x0609D350 + 4 * k);
    s1st_E914((u32)l, lv);
    for (k = 0; k < 3; k++) {
        v->light_s[k] = s1st_divfx(MEM32(m + 44 + 4 * k), lv[k]);
        v->light[k] = l[k];
    }
    if (WIDE_3D_ON)
        v->light[0] = (s32)(((long long)l[0] * WIDE_X) >> 16);
    if (MEMS16(m + 68) == 38) {
        l[0] = l[1] = 0;
        l[2] = 0xFFFF0000;
        s1st_E914((u32)l, v->light);
    }
    s1st_09CC8(v->light_s);
    x014_model_matrix(m);
    v->n = 0;
    v->model = m;
    v->age = MEMS16(fx + 14);
    m[0x106] = 0;
    x014_pd_draw((u8 *)MEM32(m + 16));
    s1st_15650();
    x014_pd_move();
    if (v->age >= PD_SETTLE)
        fx[PD_DONE] = 1;
}

/* a defeated model's break started (x014_fall_step's step 5, its record fall): the model measured in its pose now, its effects ended
 * (the hit's flash too: its own light back), hidden (+0x106) and given the step x014_pd_step; its record. 0, and nothing done, for a
 * model already hidden, while another model is breaking (one set of records), or for one of more than PD_MAX parts */
HELPER(0x06093188)
ORIG(0x06093188) u8 *x014_pd_start(u8 *fall, u8 *m)
{
    PdVars *v = PD_V;
    u8 *r = (u8 *)MEM32(0x0609A550);
    s32 i;
    if (!m || !m[0x106] || !MEM32(m + 16))
        return 0;
    for (i = 0; i <= 31; i++, r += 40)
        if (MEM32(r + 4) == (u32)FN(0x06099C84))         /* x014_pd_step */
            return 0;
    v->n = 0;
    s1st_15676();
    x014_pd_measure((u8 *)MEM32(m + 16), 0);
    s1st_15650();
    if (v->n > PD_MAX)
        return 0;
    x014_model_light(m, -1);
    x014_fx_end_all(m, 0);
    MEM32(fall + 4) = 0x06097C44;
    r = x014_fx_attach(m, FN(0x06099C84));              /* x014_pd_step */
    if (r)
        m[0x106] = 0;
    return r;
}
#endif

/* a model's fall (a status effect's step, its record: +8 the step, +0xE its frames, +0x20 the vanishing): 1 its fall
 * animation's events played out (16 with an event 8; else after 20 frames the rest), then animation 0xE0 if it has
 * one (2, 3: started and played out), 4 until it is low enough (y above -5) or 60 frames, 5 the vanishing started
 * (sound 0x24A; none: the effect ends), 6 ended with it, the model hidden (+0x106). POLYGON_DEFEAT: 5 reached at once for a
 * model that breaks (its record's +PD_WANT, x014_fall_start): the break (x014_pd_start; the fall from its first step when it
 * can't), 6 ended when the break is over, the model then done with (+0x1A5, as Instant Kill leaves it) */
ORIG(0x06097C44) void x014_fall_step(u8 *fx, u8 *m)
{
    s16 s;
    s1st_debug_number(MEMS16(fx + 8), 10, 12);
    s = MEM16(fx + 8);
    if (s == 1) {
        if (x014_event_count(m, 16, 8)) {
            if (x014_anim_busy(m))
                return;
            MEM16(fx + 8) = MEM16(fx + 8) + 1;
            if (x014_anim_find(m, 0xE0))
                return;
            MEM16(fx + 14) = 0;
        } else {
            if (MEMS16(fx + 14) != 20)
                return;
            x014_anim_start(m, -1);
            MEM16(fx + 8) = MEM16(fx + 8) + 1;
            if (x014_anim_find(m, 0xE0))
                return;
            MEM16(fx + 14) = 0;
        }
        MEM16(fx + 8) = 4;
    } else if (s == 2) {
        x014_anim_start(m, 0xE0);
        m[0x101] = 1;
        MEM16(fx + 8) = MEM16(fx + 8) + 1;
    } else if (s == 3) {
        if (x014_anim_busy(m))
            return;
        MEM16(fx + 8) = MEM16(fx + 8) + 1;
    } else if (s == 4) {
        if (MEMS32(m + 36) > (s32)0xFFFB0000 || MEMS16(fx + 14) > 60)
            MEM16(fx + 8) = s + 1;
    } else if (s == 5) {
#if OPT_POLYGON_DEFEAT
        if (fx[PD_WANT]) {
            MEM32(fx + 32) = (u32)x014_pd_start(fx, m);
            if (!MEM32(fx + 32)) {
                fx[PD_WANT] = 0;
                MEM16(fx + 14) = 0;
                MEM16(fx + 8) = 1;
                return;
            }
            s1st_sound(0x24A);
            MEM16(fx + 8) = MEM16(fx + 8) + 1;
            return;
        }
#endif
        x014_fx_end_all(m, 0);
        MEM32(fx + 4) = 0x06097C44;
        s1st_sound(0x24A);
        MEM32(fx + 32) = (u32)x014_vanish_start(m);
        MEM16(fx + 8) = MEM16(fx + 8) + 1;
        if (!MEM32(fx + 32))
            x014_fx_end((u32)fx);
    } else if (s == 6) {
#if OPT_POLYGON_DEFEAT
        /* a break's record ends only with the model or the scene: its PD_DONE byte (the vanishing's record never sets it) */
        if (MEM32(fx + 32) && (!MEM32(MEM32(fx + 32) + 4) || MEM8(MEM32(fx + 32) + PD_DONE))) {
#else
        if (MEM32(fx + 32) && !MEM32(MEM32(fx + 32) + 4)) {
#endif
            x014_fx_end((u32)fx);
            if (m)
                m[0x106] = 0;
#if OPT_POLYGON_DEFEAT
            if (m && fx[PD_WANT])
                m[0x1A5] = 1;
#endif
            MEM8(0x0609D107) = 0;
        }
    }
}

/* a model's fall started (x014_fall_step; not for +0x1A5 or the models 0x203F, 0x2091, 0x20B9): its end flags reset,
 * the step "playing" (+0x101), *0x0609D107 set; its record. POLYGON_DEFEAT: a model that breaks goes straight to step 5 */
ORIG(0x06097DBC) u8 *x014_fall_start(u8 *m)
{
    u8 *fx;
    if (!m || m[0x1A5])
        return 0;
#if OPT_PD_MODEL_CASES
    if (MEMS16(m + 70) == 0x203F || MEMS16(m + 70) == 0x2091 ||
        (MEMS16(m + 70) == 0x20B9 && (!OPT_SCENARIO_BANKS || BANK_ACTIVE == BANK_S3)))    /* S3's gate only */
        return 0;
#else
    if (MEMS16(m + 70) == 0x203F || MEMS16(m + 70) == 0x2091 || MEMS16(m + 70) == 0x20B9)
        return 0;
#endif
    fx = x014_fx_attach(m, 0x06097C44);
    if (fx) {
        m[0x100] = 0;
        m[0x102] = 0;
        m[0x101] = 1;
        MEM8(0x0609D107) = 1;
#if OPT_POLYGON_DEFEAT
        if (MEMS16(fx + 8) == 1 && pd_wants(m, MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82))) {
            fx[PD_WANT] = 1;                        /* it breaks now: no fall */
            MEM16(fx + 8) = 5;
        }
#endif
    }
    return fx;
}

/* a hit flash's frame: the model's own light back after 6 frames */
ORIG(0x06097E34) void x014_flash_light_step(u8 *fx, u8 *m)
{
    if (MEMS16(fx + 8) == 1 && MEMS16(fx + 14) == 6) {
        x014_model_light(m, -1);
        x014_fx_end((u32)fx);
    }
}

/* a hit's flash on a model: light 7 for 6 frames (none when the model has its own light); its record */
ORIG(0x06097E6C) u8 *x014_flash_light(u8 *m)
{
    u8 *fx;
    if (!m)
        return 0;
    fx = x014_fx_attach(m, 0x06097E34);
    if (fx && MEMS16(m + 0x118) == -1)
        x014_model_light(m, 7);
    return fx;
}

/* a knockback's frame: the model pushed along its facing by +0x14 while its z is within +0x18 (held there), for 4
 * frames */
ORIG(0x06097EB0) void x014_knockback_step(u8 *fx, u8 *m)
{
    s32 d = MEM32(fx + 20), lim = MEM32(fx + 24), z;
    if (MEMS16(fx + 8) != 1)
        return;
    z = MEMS32(m + 40);
    if (z < 0)
        z = -z;
    if (lim > z) {
        s1st_15676();
        x014_model_matrix(m);
        s1st_09BCC(0, 0, d, (s32 *)(m + 32));
        s1st_15650();
        if (MEMS32(m + 40) > lim)
            MEM32(m + 40) = lim;
    }
    if (MEMS16(fx + 14) == 4)
        x014_fx_end((u32)fx);
}

/* a model knocked back by d a frame (as far as z 128; sound 0x23E); its record */
ORIG(0x06097F34) u8 *x014_knockback(u8 *m, s32 d)
{
    u8 *fx;
    if (!m)
        return 0;
    fx = x014_fx_attach(m, 0x06097EB0);
    if (fx) {
        MEM32(fx + 20) = d;
        MEM32(fx + 24) = 0x800000;
        MEM16(fx + 12) = 1;
        s1st_sound(0x23E);
    }
    return fx;
}

/* a camera point swinging round a model's centre (a status effect's step): 40 away in y and z at 1/16 turn a frame,
 * into the camera's target (+0x10 0) or position (else), flagged (*0x0609D0F8, *0x0609D0F9) */
ORIG(0x06097F80) void x014_orbit_step(u8 *fx, u8 *m)
{
    s32 v[3];
    s32 which = MEM32(fx + 16), a;
    s16 f = MEM16(fx + 14);
    if (MEMS16(fx + 8) != 1)
        return;
    x014_model_mid(m, (u8 *)v);
    a = (s16)(f << 12);
    if (!which) {
        MEM32(0x0609D0E0) = v[0] + s1st_mulfx(s1st_057E0(a), 0);
        MEM32(0x0609D0E0 + 4) = v[1] + s1st_mulfx(s1st_057E0(a), 0x280000);
        MEM32(0x0609D0E0 + 8) = v[2] + s1st_mulfx(s1st_sin(a), 0x280000);
        MEM8(0x0609D0E0 + 24) = 1;
    } else {
        MEM32(0x0609D0E0 + 12) = v[0] + s1st_mulfx(s1st_057E0(a), 0);
        MEM32(0x0609D0E0 + 16) = v[1] + s1st_mulfx(s1st_057E0(a), 0x280000);
        MEM32(0x0609D0E0 + 20) = v[2] + s1st_mulfx(s1st_sin(a), 0x280000);
        MEM8(0x0609D0E0 + 25) = 1;
    }
}

/* a camera point swinging round a model started (x014_orbit_step; which 0 the target, else the position); its
 * record */
ORIG(0x06098060) u32 x014_orbit_start(u8 *m, s32 which)
{
    u8 *fx;
    if (!m)
        return 0;
    fx = x014_fx_attach(m, 0x06097F80);
    if (fx)
        MEM32(fx + 16) = which;
    return (u32)fx;
}

/* a swinging camera point ended, its flag (*0x0609D0F8 / *0x0609D0F9) cleared */
ORIG(0x06098088) void x014_orbit_end(u32 fx)
{
    s32 which;
    if (!fx)
        return;
    which = MEM32(fx + 16);
    x014_fx_end(fx);
    if (which)
        MEM8(0x0609D0F9) = 0;
    else
        MEM8(0x0609D0F8) = 0;
}

/* two streaks at a model's point +0x10 (a status effect's step), each 28-38 long from 3-8 out in a random direction,
 * in colour +0x14 */
ORIG(0x060980B8) void x014_streaks_step(u8 *fx, u8 *m)
{
    s32 v[3], a[3], b[3];
    u32 colour = MEM16(fx + 22);
    s32 i, d1, d2, rx, ry, delay;
    if (MEMS16(fx + 8) != 1)
        return;
    x014_model_pt(m, MEM32(fx + 16), (u8 *)v);
    for (i = 0; i <= 1;) {
        d1 = ((s1st_rand_below(10) + 25) << 16) + 0x30000;
        d2 = (s1st_rand_below(5) << 16) + 0x30000;
        rx = s1st_rand_below(0x100) << 8;
        ry = s1st_rand_below(0x100) << 8;
        delay = i >> 1;
        s1st_15676();
        s1st_055BC(v[0], v[1], v[2]);
        s1st_09ADC((s16)ry);
        s1st_09A64((s16)rx);
        s1st_09BCC(0, 0, -d1, a);
        s1st_09BCC(0, 0, -d2, b);
        s1st_15650();
        i++;
        x014_streak_new(a, b, colour, delay);
    }
}

/* streaks at a model's point k in colour, the model lit by light (not -1) unless it has its own; its record */
ORIG(0x060981B4) u32 x014_streaks_start(u8 *m, s32 k, u32 colour, s32 light)
{
    u8 *fx;
    if (!m)
        return 0;
    fx = x014_fx_attach(m, 0x060980B8);
    if (!fx)
        return 0;
    MEM32(fx + 16) = k;
    MEM32(fx + 20) = (u16)colour;
    MEM32(fx + 24) = light;
    if (light != -1 && MEMS16(m + 0x118) == -1)
        x014_model_light(m, light);
    return (u32)fx;
}

/* a model record (448 bytes) cleared and its defaults set: shown, no animations, speeds and scale 1, its own light
 * none, playing forwards */
ORIG(0x06098218) void x014_model_reset(u8 *m)
{
    u32 *w = (u32 *)m;
    u32 i;
    if (!m)
        return;
    for (i = 0; i <= 111; i++)
        *w++ = 0;
    m[0x106] = 1;
    MEM16(m + 102) = -1;
    MEM16(m + 104) = -1;
    MEM16(m + 108) = -1;
    MEM32(m + 84) = 0x10000;
    MEM32(m + 96) = 0x10000;
    MEM16(m + 0x118) = -1;
    m[0x10C] = 1;
    MEM32(m + 44) = 0x10000;
    MEM32(m + 48) = 0x10000;
    MEM32(m + 52) = 0x10000;
}

/* a part's callback: the part freed */
ORIG(0x06098274) void x014_part_free_cb(u8 *p)
{
    x014_part_free(p);
}

/* export 3: a model's effects ended and its parts freed */
ORIG(0x06098288) void x014_model_free(u8 *m)
{
    if (!m)
        return;
    x014_fx_end_all(m, 0);
    x014_model_parts(m, 0x06098274);
    MEM32(m + 16) = 0;
}

/* fn on a part, its children and its later siblings */
ORIG(0x060982B8) void x014_parts_walk(u8 *p, u32 fn)
{
    ((void (*)(u8 *))fn)(p);
    if (MEM32(p + 4))
        x014_parts_walk((u8 *)MEM32(p + 4), fn);
    if (MEM32(p + 8))
        x014_parts_walk((u8 *)MEM32(p + 8), fn);
}

/* export 7: fn on every part of a model */
ORIG(0x060982E8) void x014_model_parts(u8 *m, u32 fn)
{
    if (m && MEM32(m + 16) && fn)
        x014_parts_walk((u8 *)MEM32(m + 16), fn);
}

/* fn on each item of a part, its children's and its later siblings' */
ORIG(0x06098308) void x014_items_walk(u8 *p, u32 fn)
{
    u8 *it;
    for (it = (u8 *)MEM32(p + 12); it; it = (u8 *)MEM32(it + 8))
        ((void (*)(u8 *))fn)(it);
    if (MEM32(p + 4))
        x014_items_walk((u8 *)MEM32(p + 4), fn);
    if (MEM32(p + 8))
        x014_items_walk((u8 *)MEM32(p + 8), fn);
}

/* export 8: fn on every item of a model */
ORIG(0x0609834C) void x014_model_items(u8 *m, u32 fn)
{
    if (m && MEM32(m + 16) && fn)
        x014_items_walk((u8 *)MEM32(m + 16), fn);
}

/* fn on each item of a part as placed (its position, turn and scale applied; nothing of it or its children with a
 * scale of 0), its children's and its later siblings' */
ORIG(0x0609836C) void x014_items_walk_placed(u8 *p, u32 fn)
{
    s32 mtx[12];
    u8 *it;
    if (MEM32(p + 56) && MEM32(p + 60) && MEM32(p + 64)) {
        s1st_15620();
        s1st_142CC(MEM32(p + 16), MEM32(p + 20), MEM32(p + 24));
        x014_quat_matrix(p + 96, mtx);
        s1st_C7F0(mtx);
        s1st_156F0(MEM32(p + 56), MEM32(p + 60), MEM32(p + 64));
        for (it = (u8 *)MEM32(p + 12); it; it = (u8 *)MEM32(it + 8))
            ((void (*)(u8 *))fn)(it);
        if (MEM32(p + 4))
            x014_items_walk_placed((u8 *)MEM32(p + 4), fn);
        s1st_15650();
    }
    if (MEM32(p + 8))
        x014_items_walk_placed((u8 *)MEM32(p + 8), fn);
}

/* export 9: fn on every item of a model as placed, the model's own placement first */
ORIG(0x06098410) void x014_model_items_placed(u8 *m, u32 fn)
{
    if (m && MEM32(m + 16) && fn) {
        x014_model_matrix(m);
        x014_items_walk_placed((u8 *)MEM32(m + 16), fn);
    }
}

/* export 10: the same without the model's own placement */
ORIG(0x06098448) void x014_model_items_local(u8 *m, u32 fn)
{
    if (m && MEM32(m + 16) && fn)
        x014_items_walk_placed((u8 *)MEM32(m + 16), fn);
}

/* ---- the status effects: 32 records of 40 bytes at *0x0609A550 ({+0 the model, +4 the step (0 free), +8 its
 * state, +0xC frames to wait, +0xE frames run, +0x10 on its own}) ------------------------------------------------ */

/* a model's effect running fn (0: any), 0 for none */
ORIG(0x06098468) u8 *x014_fx_find(u8 *m, u32 fn)
{
    u8 *r = (u8 *)MEM32(0x0609A550);
    s32 i;
    for (i = 0; i <= 31; i++, r += 40)
        if (MEM32(r + 4) && MEM32(r) == (u32)m && (!fn || MEM32(r + 4) == fn))
            return r;
    return 0;
}

/* a free record, or 0 with "Empty PC_FUNC Work" on the debug screen */
ORIG(0x060984B0) u8 *x014_fx_free(void)
{
    u8 *r = (u8 *)MEM32(0x0609A550), *f = 0;
    s32 i;
    for (i = 0; i <= 31; i++, r += 40)
        if (!MEM32(r + 4)) {
            f = r;
            break;
        }
    if (!f)
        s1st_debug_print(0x0609849C, 10, 27);
    return f;
}

/* a record cleared and given its model and step, state 1 */
ORIG(0x060984F4) void x014_fx_init(u8 *r, u8 *m, u32 fn)
{
    u32 *w = (u32 *)r;
    u32 i;
    if (!r)
        return;
    for (i = 0; i <= 9; i++)
        *w++ = 0;
    MEM32(r) = (u32)m;
    MEM32(r + 4) = fn;
    MEM16(r + 8) = 1;
}

/* export 57: a model's effect fn started (the one running when there is one); its record */
ORIG(0x0609851C) u8 *x014_fx_attach(u8 *m, u32 fn)
{
    u8 *r = x014_fx_find(m, fn);
    if (r)
        return r;
    r = x014_fx_free();
    x014_fx_init(r, m, fn);
    return r;
}

/* export 58: an effect ended */
ORIG(0x0609855C) void x014_fx_end(u32 r)
{
    if (r)
        MEM32(r + 4) = 0;
}

/* export 59: a model's effects running fn (0: all) ended */
ORIG(0x06098568) void x014_fx_end_all(u8 *m, u32 fn)
{
    u8 *r;
    while ((r = x014_fx_find(m, fn)))
        x014_fx_end((u32)r);
}

/* the effects' frame: each waiting one counts down, each running one's step called (record, model), its frames
 * counted */
ORIG(0x060985A0) void x014_fx_step(void)
{
    u8 *r = (u8 *)MEM32(0x0609A550);
    s32 i;
    for (i = 0; i <= 31; i++, r += 40) {
        u32 fn = MEM32(r + 4);
        if (!fn || !MEM32(r))
            continue;
        if (MEMS16(r + 12))
            MEM16(r + 12) = MEM16(r + 12) - 1;
        else if (MEM16(r + 8)) {
            ((void (*)(u8 *, u8 *))fn)(r, (u8 *)MEM32(r));
            MEM16(r + 14) = MEM16(r + 14) + 1;
        }
    }
}

/* all effects ended */
ORIG(0x0609860C) void x014_fx_clear(void)
{
    s32 i;
    for (i = 0; i <= 31; i++)
        MEM32(MEM32(0x0609A550) + i * 40 + 4) = 0;
}

/* ---- the part records: 110 of 0xA4 bytes at *0x0609A554 (+0 the part's number, -1 free) ----------------------- */

/* the part records in use (the debug display's count) */
ORIG(0x0609862C) s32 x014_parts_used(void)
{
    u8 *p = (u8 *)MEM32(0x0609A554);
    s32 n = 0, i;
    for (i = 0; i <= 109; i++, p += 0xA4)
        if ((s8)p[0] != -1)
            n++;
    return n;
}

/* a free part record, or 0 with "Empty USR_OBJ Work" on the debug screen */
ORIG(0x06098668) u8 *x014_part_alloc(void)
{
    u8 *p = (u8 *)MEM32(0x0609A554), *f = 0;
    s32 i;
    for (i = 0; i <= 109; i++, p += 0xA4)
        if ((s8)p[0] == -1) {
            f = p;
            break;
        }
    if (!f)
        s1st_debug_print(0x06098654, 10, 27);
    return f;
}

/* a part record set up: cleared, number 0, scale 1, no child or sibling */
ORIG(0x060986B0) void x014_part_init(u8 *p)
{
    u32 *w = (u32 *)p;
    u32 i;
    if (!p)
        return;
    for (i = 0; i <= 40; i++)
        *w++ = 0;
    p[0] = 0;
    MEM32(p + 56) = 0x10000;
    MEM32(p + 60) = 0x10000;
    MEM32(p + 64) = 0x10000;
    MEM32(p + 4) = 0;
    MEM32(p + 8) = 0;
}

/* a new part */
ORIG(0x060986E8) u8 *x014_part_new(void)
{
    u8 *p = x014_part_alloc();
    x014_part_init(p);
    return p;
}

/* a part made p's first child (the old first one made the new part's) */
ORIG(0x0609870C) u8 *x014_part_child(u8 *p)
{
    u8 *c = x014_part_new();
    if (c) {
        MEM32(c + 4) = MEM32(p + 4);
        MEM32(p + 4) = (u32)c;
    }
    return c;
}

/* a part made p's next sibling */
ORIG(0x0609872C) u8 *x014_part_sibling(u8 *p)
{
    u8 *c = x014_part_new();
    if (c) {
        MEM32(c + 8) = MEM32(p + 8);
        MEM32(p + 8) = (u32)c;
    }
    return c;
}

/* a part record freed, its items too */
ORIG(0x0609874C) void x014_part_free(u8 *p)
{
    if (p) {
        p[0] = 0xFF;
        x014_items_free(p);
    }
}

/* all part records free */
ORIG(0x06098768) void x014_parts_init(void)
{
    s32 i;
    for (i = 0; i <= 109; i++)
        MEM8(MEM32(0x0609A554) + i * 0xA4) = 0xFF;
}

/* a point of the current matrix's space in world space (through the camera's inverse, 0x06023A30) */
ORIG(0x0609878C) void x014_point_world(s32 x, s32 y, s32 z, s32 *out)
{
    s32 mtx[12];
    s1st_0A274(mtx);
    s1st_CC60(0x06023A30);
    s1st_C7F0(mtx);
    s1st_09BCC(x, y, z, out);
}

/* the near hand's swing (its item; *0x0609CFE8: the four corners of the trail): where the hand was (its +0x28,
 * now too at frame 0) and is, a beam (colour ramp +0x34) between this hand's and the far hand's every other frame
 * while on (*0x0609D4C4 the alternation) */
ORIG(0x060987E4) void x014_hand_near(u8 *it, s32 on, s32 n)
{
    s32 v[3];
    s1st_15620();
    x014_point_world(0, 0, 0, v);
    s1st_15650();
    if (!n) {
        MEM32(it + 40) = v[0];
        MEM32(it + 44) = v[1];
        MEM32(it + 48) = v[2];
    }
    MEM32(0x0609CFE8) = MEM32(it + 40);
    MEM32(0x0609CFE8 + 4) = MEM32(it + 44);
    MEM32(0x0609CFE8 + 8) = MEM32(it + 48);
    MEM32(0x0609CFE8 + 12) = v[0];
    MEM32(0x0609CFE8 + 16) = v[1];
    MEM32(0x0609CFE8 + 20) = v[2];
    MEM32(it + 40) = v[0];
    MEM32(it + 44) = v[1];
    MEM32(it + 48) = v[2];
    if (on) {
        if (MEM8(0x0609D4C4)) {
            MEM8(0x0609D4C4) = 0;
            x014_beam_new(MEM32(it + 52), (s32 *)0x0609CFE8, (s32 *)(0x0609CFE8 + 12), (s32 *)(0x0609CFE8 + 24),
                          (s32 *)(0x0609CFE8 + 36));
        } else
            MEM8(0x0609D4C4) = 1;
    }
}

/* the far hand's (the trail's other two corners) */
ORIG(0x06098890) void x014_hand_far(u8 *it, s32 on, s32 n)
{
    s32 v[3];
    s1st_15620();
    x014_point_world(0, 0, 0, v);
    s1st_15650();
    if (!n) {
        MEM32(it + 40) = v[0];
        MEM32(it + 44) = v[1];
        MEM32(it + 48) = v[2];
    }
    MEM32(0x0609CFE8 + 36) = MEM32(it + 40);
    MEM32(0x0609CFE8 + 40) = MEM32(it + 44);
    MEM32(0x0609CFE8 + 44) = MEM32(it + 48);
    MEM32(0x0609CFE8 + 24) = v[0];
    MEM32(0x0609CFE8 + 28) = v[1];
    MEM32(0x0609CFE8 + 32) = v[2];
    MEM32(it + 40) = v[0];
    MEM32(it + 44) = v[1];
    MEM32(it + 48) = v[2];
    if (on) {
        if (MEM8(0x0609D4C4)) {
            MEM8(0x0609D4C4) = 0;
            x014_beam_new(MEM32(it + 52), (s32 *)0x0609CFE8, (s32 *)(0x0609CFE8 + 12), (s32 *)(0x0609CFE8 + 24),
                          (s32 *)(0x0609CFE8 + 36));
        } else
            MEM8(0x0609D4C4) = 1;
    }
}

/* ---- the items: 146 records of 56 bytes at *0x0609A558 ({+0 number (0xFF free), +2, +4 polygon list, +8 next,
 * +0xC position, +0x18 turn, +0x24 scale}) ------------------------------------------------------------------ */

/* the items in use (the debug display's count) */
ORIG(0x0609893C) s32 x014_items_used(void)
{
    u8 *p = (u8 *)MEM32(0x0609A558);
    s32 n = 0, i;
    for (i = 0; i <= 0x91; i++, p += 56)
        if (p[0] != 0xFF)
            n++;
    return n;
}

/* a free item record, or 0 with "Empty PART Work" on the debug screen */
ORIG(0x06098978) u8 *x014_item_alloc(void)
{
    u8 *p = (u8 *)MEM32(0x0609A558), *f = 0;
    s32 i;
    for (i = 0; i <= 0x91; i++, p += 56)
        if (p[0] == 0xFF) {
            f = p;
            break;
        }
    if (!f)
        s1st_debug_print(0x06098968, 10, 27);
    return f;
}

/* an item set up: cleared, its polygon list and number, scale x 1 */
ORIG(0x060989C4) void x014_item_init(u8 *it, u32 list, s32 k)
{
    u32 *w = (u32 *)it;
    u32 i;
    if (!it)
        return;
    for (i = 0; i <= 13; i++)
        *w++ = 0;
    MEM32(it + 36) = 0x10000;
    MEM32(it + 4) = list;
    it[0] = k;
    MEM16(it + 2) = -1;
}

/* a new item */
ORIG(0x060989F4) u8 *x014_item_new(u32 list, s32 k)
{
    u8 *it = x014_item_alloc();
    x014_item_init(it, list, k);
    return it;
}

/* an item added to a part (first on its list) */
ORIG(0x06098A24) u8 *x014_item_add(u8 *p, u32 list, u32 k)
{
    u8 *it;
    if (!p)
        return 0;
    it = x014_item_new(list, k);
#if OPT_FIX_PARTS_POOL
    if (!it)
        return 0;       /* pool full: no store through a null record, the list head kept */
#endif
    MEM32(it + 8) = MEM32(p + 12);
    MEM32(p + 12) = (u32)it;
    return it;
}

/* an item record freed */
ORIG(0x06098A4C) void x014_item_free(u8 *it)
{
    if (it)
        it[0] = 0xFF;
}

/* a part's items freed */
ORIG(0x06098A58) void x014_items_free(u8 *p)
{
    u32 it;
    if (!p || !MEM32(p + 12))
        return;
    it = MEM32(p + 12);
    do {
        x014_item_free((u8 *)it);
        it = MEM32(MEM32(p + 12) + 8);
        MEM32(p + 12) = it;
    } while (it);
}

/* all item records free */
ORIG(0x06098A88) void x014_items_init(void)
{
    s32 i;
    for (i = 0; i <= 0x91; i++)
        MEM8(MEM32(0x0609A558) + i * 56) = 0xFF;
}

/* colour ramp k (the table at 0x0609A91C) */
ORIG(0x06098AA8) u16 *x014_ramp_of(s32 k)
{
    return (u16 *)MEM32(0x0609A91C + k * 4);
}

/* export 31: colour ramp k set */
ORIG(0x06098AB8) void x014_ramp_set(s32 k, u32 v)
{
    MEM32(0x0609A91C + k * 4) = v;
}

/* ---- model ids: below 0x2000 a pack entry (pack id / 16, entry id & 15), from 0x2000 a file of its own -------- */

/* export 73: a unit's model: a character's by its id, class tier (X002 export 37) and X002 export 64 (0-3); a
 * monster's 0x2000 + its kind's (x014_monster_model; 0 past the table), four of them on other models; -1 for none */
ORIG(0x06098AC8) s32 x014_model_of_unit(s32 unit)
{
    s32 t, v, id;
    if (unit == -1)
        return -1;
    if (!(unit & 0x80)) {
        t = x002_tier(unit);
        v = x002_export64(unit);
        if (v > 3)
            v = 0;
        if (unit > 59)
            unit = 0;
        return unit * 16 + t * 4 + v;
    }
    id = x014_monster_model(MON_ID(s3_unit_record(unit)));
    if (id >= x014_monster_models())
        id = 0;
    id |= 0x2000;
#if OPT_FIX_BANK_VOICES
    /* S1's and S2's battles: only the bank's list is drawn as a party model (banks.h BANK_VOICE_CHR: S2's Produn) */
    if (BANK_BATTLE_S1S2 && (BANK_BATTLE_S1 || MON_ID(s3_unit_record(unit)) != 0xA7))
        return id;
#endif
    if (id == 0x2070)
        id = 0x2F4;
    if (id == 0x2080)
        id = 0x2A4;
    if (id == 0x209C)
        id = 0x384;
    if (id == 0x20A7)
        id = 0x324;
    return id;
}

/* a model's pack (id / 16; -1 for a file of its own) */
ORIG(0x06098B90) s32 x014_pack_of(s32 id)
{
    if (id > 0x1FFF)
        return -1;
    return id / 16;
}

/* export 81: a model's pose for the weapon item k (the table at 0x0609A9E0: {pack, item, pose}, 6 bytes each): 1
 * for a file of its own, else the table's or (not there) 1 with a weapon, 0 without */
ORIG(0x06098BB4) s32 x014_weapon_pose(s32 id, s32 k)
{
    s16 *e;
    s32 pk, r = 0;
    if (id == -1)
        return 0;
    if (id > 0x1FFF)
        return 1;
    pk = x014_pack_of(id);
    if (k)
        r = 1;
    for (e = (s16 *)0x0609A9E0; e[0] != -1; e += 3)
        if (e[0] == pk && e[1] == k)
            return e[2];
    return r;
}

/* export 86: a pack's record (12 bytes at 0x0609AA00: {file, entry size, entries' mask}; the first for -1,
 * 0x80 on, or empty) */
ORIG(0x06098C24) u32 *x014_pack(s32 n)
{
    u8 *e;
    if (n == -1)
        n = 0;
    if (n & 0x80)
        n = 0;
    e = (u8 *)0x0609AA00 + n * 12;
#if BANK_PD_COMBAT
    if (n == 59)                        /* Jane's row (X8PC59X): S3's table ends at 58 (59 is the attack animation table); the PD Standalone's
                                         * base file holds it at the end of the stage table's room (pd_base.py PACK_JANE) */
        e = (u8 *)0x0609A1B0;
#endif
    if (!MEM32(e + 8))
        e = (u8 *)0x0609AA00;
    return (u32 *)e;
}

/* a model's entry in its pack: the entries present before it (0 when it isn't) */
ORIG(0x06098C58) s32 x014_pack_entry(s32 id)
{
    u32 *pk = x014_pack(id / 16);
    s32 k = id & 15, n = 0, i;
    u32 b, mask;
    if (!(pk[2] & s1st_shl(1, k)))
        return 0;
    mask = pk[2];
    for (i = 0, b = 1; i < k; i++, b += b)
        if (mask & b)
            n++;
    return n;
}

/* export 74: a model's file: its pack's, or its own (id - 0x1CAD); one of 10 bytes or less is 0x396 (-1 with debug flag
 * 0x120) */
ORIG(0x06098CC4) s32 x014_model_file(s32 id)
{
    s32 f;
    if (id == -1)
        return -1;
    if (id <= 0x1FFF)
        f = x014_pack(id / 16)[0];
    else
        f = id + (s32)0xFFFFE353;
    /* OPT_SCENARIO_BANKS: the bank's own monster models (past S3's 0xD2) are files of its own (banks.h BANK_BATTLE) */
    if (BANK_BATTLE_READY && id > 0x1FFF && (u32)(id - 0x2000 - BANK_BATTLE->model_first) < BANK_BATTLE->model_count)
        f = ((const u16 *)BANK_BATTLE->model_files_at)[id - 0x2000 - BANK_BATTLE->model_first];
    if (x014_file_size(f) > 10)
        return f;
    if (x002_flag(0x120))
        return -1;
    return 0x396;
}

/* export 75 */
ORIG(0x06098D34) s32 x014_const_3B0(void)
{
    return BANK_PD_COMBAT ? 0x3C0 : 0x3B0;
}

/* export 76: the monster models (files 0x353-0x424) */
ORIG(0x06098D3C) s32 x014_monster_models(void)
{
    if (BANK_BATTLE_READY && BANK_BATTLE->model_count)     /* OPT_SCENARIO_BANKS: and the bank's own after them */
        return BANK_BATTLE->model_first + BANK_BATTLE->model_count;
    return 0x425 - 0x353;
}

/* a unit's attack animation of kind k (the table at 0x0609ACC4, 122 entries {unit (-1 any), k, animation}); else
 * 0x60 when the model has it, else 0x30 */
ORIG(0x06098D50) s32 x014_attack_anim(u8 *m, s32 k)
{
    u8 *e;
    s32 r, i;
    if (!m)
        return -1;
    r = x014_anim_find(m, 0x60) ? 0x60 : 0x30;
#if OPT_EXTENDED_SPECIALS
    /* XS1: a special past 255 has no row in this table (a byte compare): the specials block's animation rows (spec_anim inline here, the
     * default r when none names the special and the unit). xs8 (8 Dec 2026): it was a helper in X003 (0x06038830, xs2: X003 with
     * retail-debug-mode had 80 bytes of room), and that pinned helper left X003 40 bytes over with the switch (the fit check of
     * xs5); X014 has 3,688 bytes spare, so the code is inline here and X003 has no helper */
    if (k > 255)
        return spec_anim(m, k, r);
#endif
    for (i = 0, e = (u8 *)0x0609ACC4; i <= 121; i++, e += 4)
        if ((MEMS16(e) == -1 || MEMS16(e) == MEMS16(m + 68)) && e[2] == (u32)k)
            return e[3];
    return r;
}

/* a value for a model (its own id from 0x2000, else its unit) and a, b (99 any) from the table at 0x0609AEAC (5
 * entries {key (-1 any), a, b, value}); 64 when none matches, -1 without a model */
ORIG(0x06098DBC) s32 x014_model_param(u8 *m, s32 a, s32 b)
{
    u8 *e;
    s32 key, i;
    if (!m)
        return -1;
    key = MEMS16(m + 70) > 0x1FFF ? MEMS16(m + 70) : MEMS16(m + 68);
    for (i = 0, e = (u8 *)0x0609AEAC; i <= 4; i++, e += 6)
        if ((MEMS16(e) == -1 || MEMS16(e) == key) && e[2] == (u32)a && (e[3] == 99 || e[3] == (u32)b))
            return MEMS16(e + 4);
#if BANK_PD_COMBAT
    if (a == 76)                        /* difference 38: the PD's sixth row {any, 76, any, 240}: spell 0x4C's staging */
        return 240;
#endif
    return 64;
}

#if OPT_WIDE_MONSTER_IDS
/* OPT_WIDE_MONSTER_IDS (16 Nov 2026): the look reads of x014_miss_kind, x014_monster_model and x014_model_scale_of live in four
 * HELPER functions (not original functions), so each of those three keeps to its own slot in the packed build (with the looks
 * inline they are 252, 132 and 180 bytes against slots of 164, 36 and 64; with every switch on the packed X014 found no place
 * for x014_model_scale_of, which would then stay the original's code and lose the option). x014_look_row, x014_unit_row and
 * x014_model_wide in the dead tail of x014_part_keys' slot (its C ends at 0x060967F8), x014_scale_wide in x014_part_seek's (its C
 * ends at 0x06097394; the helper takes the slot's last 180 bytes).
 * The battle's look row of a base type (registry_monsters.h mon_look_row), one copy for x014_miss_kind and x014_monster_model */
HELPER(0x060967F8)
__attribute__((noinline, noclone))
ORIG(0x060967F8) const MonLook *x014_look_row(u16 id)
{
    return mon_look_row(id);
}

/* the look row of a monster unit's base type (record +0x72, else +0x78), for x014_miss_kind: a HELPER after x014_look_row */
HELPER(0x06096850)
__attribute__((noinline, noclone))
ORIG(0x06096850) const MonLook *x014_unit_row(s32 unit)
{
    return x014_look_row(MON_ID(s3_unit_record(unit)));
}
#endif

/* export 80: a target's miss kind: 1 for the characters listed at 0x0609AECA and the monsters at 0x0609AEFC, 2 for
 * the models 0x203F, 0x2041 and 0x203B, else 0 */
ORIG(0x06098E3C) s32 x014_miss_kind(s32 unit)
{
    s16 *e;
    s32 id, r = 0;
    if (unit == -1)
        return 0;
    if (!(unit & 0x80)) {
        for (e = (s16 *)0x0609AECA; *e != -1; e++)
            if (*e == unit)
                return 1;
        return 0;
    }
#if OPT_WIDE_MONSTER_IDS
    /* the look row's miss kind (the writer worked out the list and the three special models) */
    {
        const MonLook *l = x014_unit_row(unit);
        if (l && l->miss != 0xFF) return l->miss;
    }
#endif
    id = x014_model_of_unit(unit);
    for (e = (s16 *)0x0609AEFC; *e != -1; e++)
        if ((s16)(*e | 0x2000) == id) {
            r = 1;
            break;
        }
    if (id == 0x203F)
        r = 2;
    if (id == 0x2041)
        r = 2;
    if (id == 0x203B)
        r = 2;
    return r;
}

/* a model's scale (by its own id from 0x2000, else its unit; the table at 0x0609AF64 {key, scale} to -1); 1 */
#if OPT_WIDE_MONSTER_IDS
/* OPT_WIDE_MONSTER_IDS: the body below (with the look row's scale) is x014_scale_wide, a HELPER at the end of x014_part_seek's
 * slot (see x014_look_row), and this function its jump: with the look the body is 180 bytes against this 64-byte slot */
s32 x014_scale_wide(u8 *m);
ORIG(0x06098EE0) s32 x014_model_scale_of(u8 *m)
{
    return x014_scale_wide(m);
}

HELPER(0x060973DC)
ORIG(0x060973DC) s32 x014_scale_wide(u8 *m)
#else
ORIG(0x06098EE0) s32 x014_model_scale_of(u8 *m)
#endif
{
    s32 *e;
    s32 key;
    if (!m)
        return 0x10000;
    key = MEMS16(m + 70) > 0x1FFF ? MEMS16(m + 70) : MEMS16(m + 68);
#if OPT_WIDE_MONSTER_IDS
    /* a monster model (0x2000 | model): the look row of a type that uses it (the scale column; 0: not derived) */
    if (key > 0x1FFF && key < 0x4000) {
        const MonLook *l = mon_look_of_model((u16)(key & 0x1FFF));
        if (l && l->scale) return l->scale;
    }
#endif
    for (e = (s32 *)0x0609AF64; e[0] != -1; e += 2)
        if (e[0] == key)
            return e[1];
    return 0x10000;
}

/* export 78: a spell's or special's EFFECT.BIN slot: entry k of the 74 at 0x0609B0D0, or with 0x8000 of the 37
 * at 0x0609B164 (k's low byte, wrapped) */
ORIG(0x06098F28) s32 x014_effect_slot(s32 k)
{
    u32 b = (u8)k;
#ifdef PLATFORM_PC
    /* OPT_WIDE_SPELLS: the spell's full id (X013 noted it with the word, wide_spells.h pc_spell_fx_id); from the original's count up
     * the slot is the PC's table (PC_SZ_FX_SPELL, docs/PC_SIZES.md P9), below it the original's mapping as before */
    if (OPT(WIDE_SPELLS) && !(k & 0x8000)) {
        b = pc_spell_fx_id(k);
        if (b >= (BANK_PD_COMBAT ? 78u : 74u)) return ((s16 *)PC_SZ_FX_SPELL)[b];
    }
#endif
#if BANK_PD_COMBAT
    /* the PD's 78 (difference 38): its spells 74-77 take blocks 70, 65, 33 and 71 (the PD's EFFECT.BIN, pd_effects.py);
     * the table's last four entries don't fit before S3's special table, so they are here */
    if (!(k & 0x8000)) {
        b %= 78;
        return b < 74 ? ((s16 *)0x0609B0D0)[b] : (b == 74 ? 70 : b == 75 ? 65 : b == 76 ? 33 : 71);
    }
#else
    if (!(k & 0x8000))
        return ((s16 *)0x0609B0D0)[b % 74];
#endif
#ifdef PLATFORM_PC
    /* a special's block: from 37 up the PC's table, PC_SZ_FX_SPECIAL[k & 0x3FF] (the descriptor's type in the low byte); below it the original's */
    if ((k & 0x3FF) >= 37)
        return ((s16 *)PC_SZ_FX_SPECIAL)[k & 0x3FF];
#endif
    return ((s16 *)0x0609B164)[b % 37];
}

/* export 79 */
ORIG(0x06098F94) s32 x014_const_74(void)
{
    return BANK_PD_COMBAT ? 78 : 74;
}

/* export 85: a spell's or special's EFFECT.BIN slot is 38 */
ORIG(0x06098F98) s32 x014_effect_slot_is38(s32 k)
{
    return x014_effect_slot(k) == 38;
}

/* the aura's polygons: a 7 x 12 band of quads on a 8 x 12 grid of points (list +8, attributes +0x10), lit from ring
 * 2 on, ring 4's hidden */
ORIG(0x06098FB4) void x014_aura_polys(u32 unused, u32 list)
{
    s32 j, i, n, base;
    u8 *pl, *a;
    for (j = 0, base = 0; j <= 6; j++, base += 12)
        for (i = 0; i <= 11; i++) {
            n = base + i;
            pl = (u8 *)MEM32(list + 8) + n * 20;
            MEM16(pl + 12) = base + i % 12;
            MEM16(pl + 14) = base + (i + 1) % 12;
            MEM16(pl + 16) = base + (i + 1) % 12 + 12;
            MEM16(pl + 18) = base + i % 12 + 12;
            a = (u8 *)MEM32(list + 16) + n * 12;
            a[0] = 1;
            if (j > 1)
                a[1] = (a[1] & 0xFC) | 1;
            if (i == 4)
                a[1] = 127;
        }
}

/* the aura's points for a model (8 rings of 12 into list's points, through its scale +0x1B4): each ring higher and
 * wider, wavering with the frame counter */
ORIG(0x0609909C) void x014_aura_points(u8 *m, u32 *list)
{
    s32 j, i, r, up, tri, fr, ang = 0, ph = 0, w = 0;
    s32 y, x;
    fr = MEM32(0x060214CC) >> 1;
    s1st_15676();
    s1st_156F0(0x10000, 0x10000, 0x8000);
    s1st_156F0(MEM32(m + 0x1B4), MEM32(m + 0x1B8), MEM32(m + 0x1BC));
    s1st_09ADC((s16)0xB000);
    for (j = 0; j <= 7; j++, w += 0x3333) {
        r = j * j * 0x1C28 + 0x3CCCC;
        for (i = 0, ang = 0; i <= 11; i++, ang += 0x2AAA) {
            tri = i > 5 ? 11 - i : i;
            y = j * 0x1E666 + s1st_mulfx(w + 0x8000, s1st_sin((s16)ang));
            if (j)
                y += s1st_mulfx(0xB333, s1st_057E0((s16)(fr * 0x444 + tri * 0x5555)));
            x = s1st_mulfx(w, s1st_057E0((s16)(fr * 0xAAA + tri * 0xAAAA + ph)));
            s1st_09BCC(r + x, y, 0, (s32 *)(list[0] + (j * 12 + i) * 12));
            s1st_09ADC(0x1555);
        }
        ph += 0x2000;
    }
    s1st_15650();
}

/* the second aura's polygons: a 7 x 32 band of quads on a 8 x 32 grid of points, all lit by the model's light */
ORIG(0x06099218) void x014_aura2_polys(u32 unused, u32 list)
{
    s32 j, i, n, base;
    u8 *pl, *a;
    for (j = 0, base = 0; j <= 6; j++, base += 32)
        for (i = 0; i <= 31; i++) {
            n = base + i;
            pl = (u8 *)MEM32(list + 8) + n * 20;
            MEM16(pl + 12) = base + i % 32;
            MEM16(pl + 14) = base + (i + 1) % 32;
            MEM16(pl + 16) = base + (i + 1) % 32 + 32;
            MEM16(pl + 18) = base + i % 32 + 32;
            a = (u8 *)MEM32(list + 16) + n * 12;
            a[0] = 1;
            a[1] = (a[1] & 0xFC) | 2;
        }
}

/* the second aura's points (8 rings of 32), as x014_aura_points with its own spacing */
ORIG(0x060992E4) void x014_aura2_points(u8 *m, u32 *list)
{
    s32 j, i, r, tri, fr, ang, ph = 0, w = 0, base = 0;
    s32 y, x;
    fr = MEM32(0x060214CC) >> 1;
    s1st_15676();
    s1st_156F0(0x10000, 0x10000, 0x8000);
    s1st_156F0(MEM32(m + 0x1B4), MEM32(m + 0x1B8), MEM32(m + 0x1BC));
    s1st_09ADC((s16)0xB000);
    for (j = 0; j <= 7; j++, w += 0x3333) {
        r = j * j * 0x147A + 0x70000;
        for (i = 0, ang = 0; i <= 31; i++, ang += 0x1000) {
            tri = i > 15 ? 31 - i : i;
            y = j * 0x2B333 + s1st_mulfx(w + 0x8000, s1st_sin((s16)ang));
            if (j)
                y += s1st_mulfx(0xB333, s1st_057E0((s16)(fr * 0x444 + (tri << 13))));
            x = s1st_mulfx(w, s1st_057E0((s16)(fr * 0xAAA + (tri << 14) + ph)));
            s1st_09BCC(r + x, y, 0, (s32 *)(list[0] + (base + i) * 12));
            s1st_09ADC(0x800);
        }
        base += 32;
        ph += 0x2000;
    }
    s1st_15650();
}

/* a polygon list's normals from each polygon's first three points */
ORIG(0x06099464) void x014_list_normals(u32 *list)
{
    u32 pts = list[0], i;
    u8 *pl = (u8 *)list[2];
    for (i = 0; i < list[3]; i++, pl += 20)
        s1st_0CD64(pts + MEM16(pl + 12) * 12, pts + MEM16(pl + 14) * 12, pts + MEM16(pl + 16) * 12, (u32)pl);
}

/* a polygon list's point normals (16-bit, 6 bytes each into +0x14): each the sum of its polygons' normals made unit
 * length, / 16 */
ORIG(0x060994E4) void x014_list_point_normals(u32 *list)
{
    s32 sx, sy, sz, len, xx, yy;
    u32 k, i;
    u8 *pl;
    s16 *o = (s16 *)list[5];
    for (k = 0; k < list[1]; o += 3) {
        sx = 0;
        sy = 0;
        sz = 0;
        for (i = 0, pl = (u8 *)list[2]; i < list[3]; i++, pl += 20)
            if (MEM16(pl + 12) == k || MEM16(pl + 14) == k || MEM16(pl + 16) == k || MEM16(pl + 18) == k) {
                sx += MEM32(pl);
                sy += MEM32(pl + 4);
                sz += MEM32(pl + 8);
            }
        xx = s1st_mulfx(sx, sx);
        yy = s1st_mulfx(sy, sy);
        len = s1st_sqrtfx(xx + yy + s1st_mulfx(sz, sz));
        k++;
        o[0] = s1st_divfx(len, sx) >> 4;
        o[1] = s1st_divfx(len, sy) >> 4;
        o[2] = s1st_divfx(len, sz) >> 4;
    }
}

/* an item's callback: a placed item (48) made 0x81, its scale moved into *0x0609D018 and made 1 */
ORIG(0x060995F4) void x014_aura_item_cb(u8 *it)
{
    if (it[0] != 48)
        return;
    it[0] = 0x81;
    MEM32(MEM32(0x0609D018)) = MEM32(it + 40);
    MEM32(MEM32(0x0609D018) + 4) = MEM32(it + 44);
    MEM32(MEM32(0x0609D018) + 8) = MEM32(it + 48);
    MEM32(it + 40) = 0x10000;
    MEM32(it + 44) = 0x10000;
    MEM32(it + 48) = 0x10000;
}

/* a ghostly model's aura set up (+0x10A 1 or 2; its variant 1's polygon list): its placed item's scale kept in
 * +0x1B4, the band's polygons built, the normals due (+0x10E) */
ORIG(0x06099628) void x014_aura_init(u8 *m)
{
    u32 l;
    if (!m)
        return;
    l = ((u32 *)*(u32 *)MEM32(m))[1];
    if (l == 0xFFFFFFFF)
        return;
    MEM32(0x0609D018) = (u32)(m + 0x1B4);
    x014_model_items(m, 0x060995F4);
    if ((s8)m[0x10A] == 1)
        x014_aura_polys((u32)m, l);
    else if ((s8)m[0x10A] == 2)
        x014_aura2_polys((u32)m, l);
    m[0x10E] = 1;
}

/* a ghostly model's aura's frame: its points moved, the normals made the first time */
ORIG(0x06099698) void x014_aura_step(u8 *m)
{
    u32 l;
    if (!m)
        return;
    l = ((u32 *)*(u32 *)MEM32(m))[1];
    if (l == 0xFFFFFFFF)
        return;
    if ((s8)m[0x10A] == 1)
        x014_aura_points(m, (u32 *)l);
    else if ((s8)m[0x10A] == 2)
        x014_aura2_points(m, (u32 *)l);
    if (m[0x10E]) {
        m[0x10E] = 0;
        x014_list_normals((u32 *)l);
        x014_list_point_normals((u32 *)l);
    }
}

/* a quaternion's length squared (16.16), the divider started on 2 / it (its quotient read at 0xFFFFFF14 after), the
 * matrix's translation cleared */
ORIG(0x06099708) s32 x014_quat_len2(s32 *q, s32 *mtx)
{
    s32 n = (s32)(((long long)q[0] * q[0] + (long long)q[1] * q[1] + (long long)q[2] * q[2] +
                   (long long)q[3] * q[3]) >> 16);
    MEM32(0xFFFFFF10) = 2;
    MEM32(0xFFFFFF00) = n;
    MEM32(0xFFFFFF14) = 0;
    mtx[9] = 0;
    mtx[10] = 0;
    mtx[11] = 0;
    return n;
}

/* export 87: the fit's points cleared */
ORIG(0x06099734) void x014_fit_clear(void)
{
    MEM32(0x0609D09C) = 0;
}

/* export 88: a point and its radius added to the fit (8 at most: 0x0609D01C, 0x0609D07C) */
ORIG(0x06099740) void x014_fit_add(s32 *v, s32 r)
{
    s32 n = MEM32(0x0609D09C);
    if (n > 7)
        return;
    MEM32(0x0609D01C + n * 12) = v[0];
    MEM32(0x0609D01C + n * 12 + 4) = v[1];
    MEM32(0x0609D01C + n * 12 + 8) = v[2];
    MEM32(0x0609D07C + n * 4) = r;
    MEM32(0x0609D09C) = n + 1;
}

/* export 89: the fit's view angles (x, y) */
ORIG(0x06099784) void x014_fit_angles(s32 x, s32 y)
{
    MEM16(0x0609D0A0) = x;
    MEM16(0x0609D0A2) = y;
}

/* export 90: the camera fitted round the fit's points for its view angles: each screen edge's angle (half-widths
 * 140 and 64 at the focal length *0x060FFC68), the points' extents against them, the camera where all show and its
 * distance from the nearest; its position into 0x0609D4E0 and its target (a quarter focal length further) into
 * 0x0609D4D0, from back back */
ORIG(0x0609979C) void x014_cam_fit(s32 back)
{
    s32 v[3];
    s32 f = MEM32(0x060FFC68), half, a0, a1, a2, a3, c, d, k, i, r;
    s32 xmin, xmax, ymin, ymax, zmin, px, py, pz1, pz2, z, t0, t1, t2, tx0, tx1, ty0, ty1, cx, cy;
    ymin = 0x75300000;
    xmin = ymin;
    ymax = 0x8AD00000;
    xmax = ymax;
    half = s1st_div(f, s1st_shl(1, MEM8(0x060FFCAC)));
    a0 = (s16)s1st_atan(f, 0x8C0000);
    a1 = (s16)s1st_atan(f, 0xFF740000);
    a2 = (s16)s1st_atan(f, 0x400000);
    a3 = (s16)s1st_atan(f, 0xFFC00000);
    s1st_15676();
    s1st_09ADC(a0);
    s1st_09A64((s16)-MEMS16(0x0609D0A0));
    s1st_09ADC((s16)-MEMS16(0x0609D0A2));
    for (i = 0; i < MEMS32(0x0609D09C); i++) {
        s1st_13224(0x0609D01C + i * 12, v);
        if (v[0] - MEMS32(0x0609D07C + i * 4) < xmin)
            xmin = v[0] - MEMS32(0x0609D07C + i * 4);
    }
    s1st_15650();
    s1st_15676();
    s1st_09ADC(a1);
    s1st_09A64((s16)-MEMS16(0x0609D0A0));
    s1st_09ADC((s16)-MEMS16(0x0609D0A2));
    for (i = 0; i < MEMS32(0x0609D09C); i++) {
        s1st_13224(0x0609D01C + i * 12, v);
        if (v[0] + MEMS32(0x0609D07C + i * 4) > xmax)
            xmax = v[0] + MEMS32(0x0609D07C + i * 4);
    }
    s1st_15650();
    s1st_15676();
    s1st_09A64((s16)(-a2 - MEMS16(0x0609D0A0)));
    s1st_09ADC((s16)-MEMS16(0x0609D0A2));
    for (i = 0; i < MEMS32(0x0609D09C); i++) {
        s1st_13224(0x0609D01C + i * 12, v);
        if (v[1] - MEMS32(0x0609D07C + i * 4) < ymin)
            ymin = v[1] - MEMS32(0x0609D07C + i * 4);
    }
    s1st_15650();
    s1st_15676();
    s1st_09A64((s16)(-a3 - MEMS16(0x0609D0A0)));
    s1st_09ADC((s16)-MEMS16(0x0609D0A2));
    for (i = 0; i < MEMS32(0x0609D09C); i++) {
        s1st_13224(0x0609D01C + i * 12, v);
        if (v[1] + MEMS32(0x0609D07C + i * 4) > ymax)
            ymax = v[1] + MEMS32(0x0609D07C + i * 4);
    }
    s1st_15650();
    c = (s16)(a0 - a1 - 0x4000);
    k = -s1st_divfx(s1st_sin(c), xmin);
    px = s1st_mulfx(s1st_057E0(a1), k);
    pz1 = s1st_mulfx(s1st_sin(a1), k);
    k = s1st_divfx(s1st_sin(c), xmax);
    px += s1st_mulfx(s1st_057E0(a0), k);
    pz1 += s1st_mulfx(s1st_sin(a0), k);
    d = (s16)(a2 - a3 - 0x4000);
    k = -s1st_divfx(s1st_sin(d), ymin);
    py = s1st_mulfx(s1st_057E0(a3), k);
    pz2 = s1st_mulfx(s1st_sin(a3), k);
    k = s1st_divfx(s1st_sin((s16)-d), ymax);
    py += s1st_mulfx(s1st_057E0(a2), k);
    pz2 += s1st_mulfx(s1st_sin(a2), k);
    s1st_15676();
    z = pz1 >= pz2 ? pz1 : pz2;
    s1st_055BC(-px, -py, z);
    s1st_09A64((s16)-MEMS16(0x0609D0A0));
    s1st_09ADC((s16)-MEMS16(0x0609D0A2));
    ymin = 0x75300000;
    xmin = ymin;
    ymax = 0x8AD00000;
    xmax = ymax;
    zmin = half;
    for (i = 0; i < MEMS32(0x0609D09C); i++) {
        s1st_13224(0x0609D01C + i * 12, v);
        r = MEMS32(0x0609D07C + i * 4);
        if (v[2] - r < zmin)
            zmin = v[2] - r;
        if (v[0] - r < xmin)
            xmin = v[0] - r;
        if (v[0] + r > xmax)
            xmax = v[0] + r;
        if (v[1] - r < ymin)
            ymin = v[1] - r;
        if (v[1] + r > ymax)
            ymax = v[1] + r;
    }
    s1st_15650();
    t0 = s1st_div(f, s1st_shl(1, MEM8(0x060FFCAC))) - zmin;
    k = s1st_tan(a0);
    t0 += z;
    t1 = t0 - pz1;
    tx0 = s1st_mulfx(t1, k);
    tx1 = s1st_mulfx(t1, s1st_tan(a1));
    k = s1st_tan(a2);
    t2 = t0 - pz2;
    ty0 = s1st_mulfx(t2, k);
    ty1 = s1st_mulfx(t2, s1st_tan(a3));
    cx = (xmax + xmin) / 2;
    cy = (ymax + ymin) / 2;
    if (cx < tx1)
        cx = tx1;
    if (cx > tx0)
        cx = tx0;
    if (cy < ty1)
        cy = ty1;
    if (cy > ty0)
        cy = ty0;
    py += cy;
    px += cx;
    s1st_15676();
    s1st_09ADC(MEMS16(0x0609D0A2));
    s1st_09A64(MEMS16(0x0609D0A0));
    z = back - t0;
    s1st_09BCC(px, py, z, (s32 *)0x0609D4E0);
    s1st_09BCC(px, py, z + f / 4, (s32 *)0x0609D4D0);
    s1st_15650();
}

static inline __attribute__((always_inline)) u32 bit_get(u32 *buf, u32 **p)
{
    u32 b = *buf >> 31, w;
    *buf <<= 1;
    if (b && !*buf) {
        w = *(*p)++;
        b = w >> 31;
        *buf = (w << 1) | 1;
    }
    return b;
}

/* an animation unpacked (src: {samples, the bit stream's offset}, then 16-bit raw values): two channels taking turns,
 * each sample a raw value, or after a value below 0x249 a code from the bit stream (ones, each adding 3 bits and 8 x
 * the base + 1, a zero, the bits); zigzag-decoded and added to the channel's prediction (2 x its last less the one
 * before), 16 bits each into dst */
ORIG(0x06099D24) void x014_anim_unpack(u32 src, u32 dst)
{
    u32 *s = (u32 *)src, *bits;
    u16 *raw, *d = (u16 *)dst;
    u32 n, buf = 0x80000000, a = 0, h = 0, m = 0, m2 = 0, mn, v, t, base;
    s32 k;
    n = *s++;
    raw = (u16 *)(s + 1);
    bits = (u32 *)((u8 *)s + *s);
    if (!n)
        return;
    do {
        if (!m)
            v = *raw++;
        else {
            base = 0;
            k = 0;
            while (bit_get(&buf, &bits)) {
                base = base * 8 + 1;
                k += 3;
            }
            v = 0;
            for (; k; k--)
                v = v * 2 + bit_get(&buf, &bits);
            v += base;
        }
        mn = (s32)v < 0x249;
        v = ((s32)v >> 1) ^ -(v & 1);
        v += a;
        *d++ = v;
        t = v * 2 - h;
        h = (v << 16) | (h >> 16);
        a = (t << 16) | (a >> 16);
        m = m2;
        m2 = mn;
    } while (--n);
}

/* a monster kind's model (pairs at 0x0609CED0 to 0xFF; the kind itself when not there) */
#if OPT_WIDE_MONSTER_IDS
/* OPT_WIDE_MONSTER_IDS: the body below (with the look row's model) is x014_model_wide, a HELPER after x014_unit_row in
 * x014_part_keys' tail (see x014_look_row), and this function its jump: with the look the body (76 bytes) outgrows this 36-byte slot */
s32 x014_model_wide(s32 kind);
ORIG(0x06099DE0) s32 x014_monster_model(s32 kind)
{
    return x014_model_wide(kind);
}

HELPER(0x0609687C)
ORIG(0x0609687C) s32 x014_model_wide(s32 kind)
#else
ORIG(0x06099DE0) s32 x014_monster_model(s32 kind)
#endif
{
    u8 *p = (u8 *)0x0609CED0;
    u32 k, mdl;
#if OPT_WIDE_MONSTER_IDS
    /* the look row's model column (phase 5; mon_look_model's test through x014_look_row); the pairs stay for a type without one */
    const MonLook *l = x014_look_row((u16)kind);
    if (l && l->model != 0xFFFF) return l->model;
#endif
    if (BANK_BATTLE_READY && BANK_BATTLE->models_at) p = (u8 *)BANK_BATTLE->models_at;    /* OPT_SCENARIO_BANKS */
    for (;;) {
        k = *p++;
        mdl = *p++;
        if (k == 0xFF)
            return kind;
        if (k == (u32)kind)
            return mdl;
    }
}

/* a string copied; dst */
ORIG(0x06099E04) u8 *x014_strcpy(u8 *dst, const u8 *src)
{
    u8 *d = dst, c;
    do {
        c = *src++;
        *d++ = c;
    } while (c);
    return dst;
}

/* export 91: nothing */
ORIG(0x06099798) void x014_export91(void)
{
}
