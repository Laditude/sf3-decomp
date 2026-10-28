/* X014 (S3 V1.001, base 0x06088000, file 0x1D3, 85,744 bytes): the combat scenes. Loaded at 0x06088000 (X017,
 * X018, X032 and X035 share the address) for a battle's actions: X007 calls export 33 (0x06089A4C) with the two
 * sides, and the scene runs X013's command script (ENGINE_NOTES "Combat scenes, X014"). Slots 0-91 are exports
 * (0x06088000 + 12 k), slots 92-132 data words ({pointer, 0, 0}), slot 133 an export again. The code is
 * 0x06088648-0x06099E18, data after it, variables past the file's end from 0x0609CEF0. Functions not in this file
 * are still the original machine code (tools/decomp/hybrid.py). */
#include "sf3.h"

/* 1ST */
#define s1st_0D198          CALLF(0x0600D198, void, (u32))
#define s1st_D108           CALLF(0x0600D108, void, (s32, s32))
#define s1st_D114           CALLF(0x0600D114, void, (u32))
#define s1st_DFEC           CALLF(0x0600DFEC, void, (u32))
#define s1st_E06C           CALLF(0x0600E06C, void, (s32))
#define s1st_E078           CALLF(0x0600E078, void, (u32, s32))
#define s1st_0D04C          CALLF(0x0600D04C, s32, (s32 *, s32, s32 *, s32))
#define s1st_print_str      CALLF(0x0600D298, void, (u32, u16 *))  /* an ASCII string into text cells */
#define s1st_print_hex      CALLF(0x0600D2B4, void, (u32, u16 *))  /* eight hex digits into text cells */
#define s1st_print_number   CALLF(0x0600CB34, void, (u32, u16 *))  /* an SGL fixed-point number into text cells */
#define s1st_to_bcd         CALLF(0x0600E8B0, u32, (s32))          /* a number as 8 BCD digits */
#define s1st_057E0          CALLF(0x060057E0, s32, (s32))          /* SGL's cosine (16.16 of an angle) */
#define s1st_sin            CALLF(0x06005804, s32, (s32))          /* SGL's slSin */
#define s1st_05544          CALLF(0x06005544, void, (u16 *, s32))  /* a sprite command drawn at a depth */
#define s1st_055BC          CALLF(0x060055BC, void, (s32, s32, s32))
#define s1st_09ADC          CALLF(0x06009ADC, void, (s32))
#define s1st_09BCC          CALLF(0x06009BCC, void, (s32, s32, s32, s32 *))
#define s1st_09A64          CALLF(0x06009A64, void, (s32))
#define s1st_09B54          CALLF(0x06009B54, void, (s32))
#define s1st_09D18          CALLF(0x06009D18, void, (s32))
#define s1st_09D28          CALLF(0x06009D28, void, (void))
#define s1st_09D50          CALLF(0x06009D50, void, (void))
#define s1st_09CF8          CALLF(0x06009CF8, void, (s32, s32))
#define s1st_09CC8          CALLF(0x06009CC8, void, (s32 *))
#define s1st_isqrt          CALLF(0x0600A6B8, s32, (s32))          /* integer square root */
#define s1st_sqrtfx         CALLF(0x0600A6E4, s32, (s32))          /* square root << 8 */
#define s1st_mulfx          CALLF(0x0600A6AC, s32, (s32, s32))     /* 16.16 multiply */
#define s1st_atan           CALLF(0x0600A6F0, s32, (s32, s32))     /* an angle (SGL's slAtan) */
#define s1st_CCF0           CALLF(0x0600CCF0, void, (s32))         /* the view angle (sets the zoom *0x060FFC68) */
#define s1st_DEC0           CALLF(0x0600DEC0, void, (u32))
#define s1st_C7D4           CALLF(0x0600C7D4, void, (s32))
#define s1st_CB28           CALLF(0x0600CB28, void, (s32, s32))
#define s1st_C90C           CALLF(0x0600C90C, void, (void))
#define s1st_C9F4           CALLF(0x0600C9F4, void, (s32 *, s32 *))   /* a point's screen position */
#define s1st_CD5C           CALLF(0x0600CD5C, void, (s32))
#define s1st_CF84           CALLF(0x0600CF84, void, (s32, s32, u32))
#define s1st_CFA8           CALLF(0x0600CFA8, void, (s32, s32, u32))
#define s1st_C91C           CALLF(0x0600C91C, s32, (u32, u32))     /* a part's bounding sphere on screen (>= 0) */
#define s1st_CCD4           CALLF(0x0600CCD4, void, (s32, s32, u32, u32))   /* the 3D window (x0, y0, x1, y1) */
#define s1st_E914           CALLF(0x0600E914, void, (u32, s32 *))
#define s1st_E2AC           CALLF(0x0600E2AC, void, (s32))
#define s1st_E590           CALLF(0x0600E590, void, (s32))
#define s1st_E59C           CALLF(0x0600E59C, void, (s32, s32))
#define s1st_E5A8           CALLF(0x0600E5A8, void, (s32))
#define s1st_E5BC           CALLF(0x0600E5BC, void, (s32))
#define s1st_E5EC           CALLF(0x0600E5EC, void, (s32, s32, s32, s32, s32, u32, u32))   /* the projection window */
#define s1st_E6BC           CALLF(0x0600E6BC, void, (s32))
#define s1st_9BF8           CALLF(0x06009BF8, void, (u32, u32, s32))   /* the camera (position, target, roll) */
#define s1st_A234           CALLF(0x0600A234, void, (s32, s32))
#define s1st_A274           CALLF(0x0600A274, void, (u32))
#define s1st_CC60           CALLF(0x0600CC60, void, (u32))
#define s1st_FAE8           CALLF(0x0600FAE8, void, (void))
#define s1st_9D0C           CALLF(0x06009D0C, void, (s32, s32))
#define s1st_rand16         CALLF(0x0600E820, s32, (void))
#define s1st_CC7C           CALLF(0x0600CC7C, void, (u32))
#define s1st_load_part      CALLF(0x060124DC, s32, (s32, u32, u32, u32))   /* part of a file queued (id, address,
                                                                      offset, bytes) */
#define s1st_handle_layout  CALLF(0x06013A80, s32, (s32, s32, s32, s32, u32, s32))   /* a VDP1 texture slot laid out */
#define s1st_callbacks_reset CALLF(0x06010BA8, void, (void))        /* GFS's file handles reset */
#define s1st_load_flush     CALLF(0x06011F7C, void, (void))        /* every queued read dropped */
#define s1st_load_drop      CALLF(0x06012020, void, (s32))         /* one file's reads dropped */
#define s1st_121B8          CALLF(0x060121B8, s32, (s32))          /* a queued read still pending (its entry) */
#define s1st_121D8          CALLF(0x060121D8, s32, (void))         /* reads still in progress */
#define s1st_load_wait      CALLF(0x060120D8, void, (void))        /* until the load queue is empty */
#define s1st_file_busy      CALLF(0x060121F8, s32, (s32))          /* a file still queued or reading */
#define s1st_load_at        CALLF(0x06012510, s32, (s32, u32, s32, s32))   /* part of a file loaded now (id, address,
                                                                      offset, bytes) */
#define s1st_queue_load     CALLF(0x060124BC, void, (s32, u32))    /* a whole file queued (id, address) */
#define s1st_13814          CALLF(0x06013814, s32, (s32))
#define s1st_13C94          CALLF(0x06013C94, void, (void))
#define s1st_fade_wait      CALLF(0x06014090, void, (void))
#define s1st_fade_in        CALLF(0x06014260, void, (s32, s32))
#define s1st_145B4          CALLF(0x060145B4, void, (u32, s32, s32))
#define s1st_1568A          CALLF(0x0601568A, void, (s32))
#define s1st_15676          CALLF(0x06015676, s32, (void))
#define s1st_156F0          CALLF(0x060156F0, void, (s32, s32, s32))
#define s1st_15018          CALLF(0x06015018, void, (void))
#define s1st_task_remove    CALLF(0x06010D14, s32, (u32))
#define s1st_sound          CALLF(0x060128E8, s32, (s32))          /* a sound command queued */
#define s1st_1342A          CALLF(0x0601342A, void, (u32))
#define s1st_13BEC          CALLF(0x06013BEC, u32, (s32))          /* a sprite slot's VDP1 address */
#define s1st_1417C          CALLF(0x0601417C, void, (s32, s32, s16 *))   /* a colour offset set (id, frames, rgb) */
#define s1st_142CC          CALLF(0x060142CC, void, (s32, s32, s32))
#define s1st_1464C          CALLF(0x0601464C, void, (u32, s32 *, s32 *))
#define s1st_15620          CALLF(0x06015620, s32, (void))
#define s1st_15650          CALLF(0x06015650, s32, (void))
#define s1st_15740          CALLF(0x06015740, s32, (u32))
#define s1st_div            CALLF(0x06020E14, s32, (s32, s32))
#define s1st_decompress     CALLF(0x06012FF8, s32, (u32, u32))     /* (source, destination) */
#define s1st_16CE6          CALLF(0x06016CE6, void, (u32))
#define s1st_dma_copy       CALLF(0x06016E04, s32, (u32, u32, s32))   /* (destination, source, bytes) */
#define s1st_16ED4          CALLF(0x06016ED4, void, (u8 *, u32, s32))
#define s1st_task_add       CALLF(0x06010C64, s32, (u32, s32))
#define s1st_frame_wait     CALLF(0x060111C0, s32, (s32))          /* n frames */
#define s1st_11560          CALLF(0x06011560, void, (void))        /* an empty function */
#define s1st_rand_below     CALLF(0x060137BC, s32, (s32))          /* 0..n-1 */
#define s1st_vram_used      CALLF(0x06013C0C, u32, (void))
#define s1st_text_cell      CALLF(0x06013C7C, u16 *, (s32, s32))   /* the text cell at (x, y) */
#define s1st_debug_print    CALLF(0x060142E8, void, (u32, s32, s32))   /* (text, x, y); only in debug mode */
#define s1st_debug_value    CALLF(0x0601431C, void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_debug_number   CALLF(0x06014354, void, (s32, s32, s32))   /* (value, x, y); only in debug mode */
#define s1st_debug_mark     CALLF(0x060146C4, void, (void))
#define s1st_1514C          CALLF(0x0601514C, void, (void))
#define s1st_memcpy         CALLF(0x06020F08, void, (void *, const void *, u32))
#define s1st_memset         CALLF(0x06020EB4, void *, (void *, s32, u32))

/* X002 (0x0602A000) */
#define GS                  ((u8 *)MEM32(0x0602A054))              /* the game state: +0x1A the battle's map, +0xFA Voice */
#define x002_item           CALLF(0x0602A1EC, u8 *, (s32))         /* export 41: an item's 24-byte row */
#define x002_recompute      CALLF(0x0602A1B0, void, (s32))         /* export 36: a unit's current stats recomputed */
#define x002_maxhp_add      CALLF(0x0602A2AC, void, (s32, s32))
#define x002_maxmp_add      CALLF(0x0602A2B8, void, (s32, s32))
#define x002_nibble         CALLF(0x0602A0FC, u32, (u32))          /* export 21: a 4-bit field (the force at 4 x id) */
#define x002_hp_add         CALLF(0x0602A294, void, (s32, s32))    /* a unit's HP + n, kept within 0..max */
#define x002_mp_add         CALLF(0x0602A2A0, void, (s32, s32))    /* its MP + n */
#define x002_prefetch_map   CALLF(0x0602A030, void, (void))        /* the battle map's files queued */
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
#define x014_93FB8          CALLF(0x06093FB8, void, (u8 *, s32 *, s32 *, s32 *))
#define x014_940C8          CALLF(0x060940C8, void, (u8 *, s32, s32, s32))   /* a model's position */
#define x014_940D8          CALLF(0x060940D8, void, (u8 *, s32, s32, s32))   /* its scale */
#define x014_940E8          CALLF(0x060940E8, void, (u8 *, s32, s32, s32))   /* its rotation */
#define x014_948CC          CALLF(0x060948CC, s32, (u8 *, s32, s32, s32, s32, s32, s32))
#define x014_97490          CALLF(0x06097490, void, (u8 *, s32, s32))
#define x014_97758          CALLF(0x06097758, s32, (u8 *, s32, s32))
#define x014_98288          CALLF(0x06098288, void, (u8 *))
#define x014_98D50          CALLF(0x06098D50, s32, (u8 *, s32))
#define x014_98DBC          CALLF(0x06098DBC, s32, (u8 *, s32, s32))
#define x014_effect_slot    CALLF(0x06098F28, s32, (s32))          /* a spell's or special's EFFECT.BIN slot */
#define x014_91870          CALLF(0x06091870, void, (void))
#define x014_91890          CALLF(0x06091890, void, (void))
#define x014_92E44          CALLF(0x06092E44, void, (s32, s32, s32, s32, s32))
#define x014_92FF8          CALLF(0x06092FF8, void, (void))
#define x014_938AC          CALLF(0x060938AC, void, (void))
#define x014_94184          CALLF(0x06094184, void, (void))
#define x014_94A10          CALLF(0x06094A10, void, (void))        /* the model loads' step */
#define x014_953AC          CALLF(0x060953AC, void, (u8 *, s32))
#define x014_95528          CALLF(0x06095528, void, (void))        /* the animation loads' step */
#define x014_96C3C          CALLF(0x06096C3C, void, (u8 *))
#define x014_model_of_unit  CALLF(0x06098AC8, s32, (s32))          /* a unit's combat model (-1 none) */
#define x014_98BB4          CALLF(0x06098BB4, s32, (s32, s32))
#define x014_model_file     CALLF(0x06098CC4, s32, (s32))          /* a model's file (-1 none) */
#define x014_9860C          CALLF(0x0609860C, void, (void))
#define x014_92EC4          CALLF(0x06092EC4, s32, (s32))
#define x014_95C40          CALLF(0x06095C40, void, (u8 *, s32 *))
#define x014_96134          CALLF(0x06096134, void, (u8 *, s32))
#define x014_968EC          CALLF(0x060968EC, void, (u8 *))
#define x014_975C8          CALLF(0x060975C8, void, (u8 *, s32))
#define x014_98060          CALLF(0x06098060, u32, (u8 *, s32))
#define x014_98088          CALLF(0x06098088, void, (u32))
#define x014_981B4          CALLF(0x060981B4, u32, (u8 *, s32, u32, s32))
#define x014_9855C          CALLF(0x0609855C, void, (u32))
#define x014_917F8          CALLF(0x060917F8, void, (void))
#define x014_936A8          CALLF(0x060936A8, void, (void))
#define x014_preload        CALLF(0x06094854, void, (s32))         /* export 0: a model preloaded */
#define x014_96E6C          CALLF(0x06096E6C, void, (u8 *, s32))
#define x014_985A0          CALLF(0x060985A0, void, (void))
#define x014_90990          CALLF(0x06090990, void, (u8 *))
#define x014_90F5C          CALLF(0x06090F5C, s32, (void))         /* the hit's frame step: 0 when done */
#define x014_96FB8          CALLF(0x06096FB8, void, (u8 *, s32))   /* a model's animation started */
#define x014_9776C          CALLF(0x0609776C, s32, (u8 *, s32, s32))
#define x014_977E8          CALLF(0x060977E8, s16, (u8 *, s32))
#define x014_97DBC          CALLF(0x06097DBC, u8 *, (u8 *))       /* a model's running effect (0 none) */
#define x014_97E6C          CALLF(0x06097E6C, void, (u8 *))
#define x014_96BF4          CALLF(0x06096BF4, s32, (u8 *))
#define x014_fx_add         CALLF(0x0609851C, u8 *, (u8 *, u32))   /* a model's per-frame effect added (callback) */
#define x014_fx_remove      CALLF(0x06098568, s32, (u8 *, u32))    /* and removed */
#define x014_93C88          CALLF(0x06093C88, s32, (s32 *, u32))
#define x014_932F0          CALLF(0x060932F0, void, (void))
#define x014_938B8          CALLF(0x060938B8, void, (void))
#define x014_98AA8          CALLF(0x06098AA8, u16 *, (s32))        /* a scenery's colour ramp */
#define x014_914A8          CALLF(0x060914A8, s32, (void))
#define x014_94660          CALLF(0x06094660, s32, (s32))          /* a file's size in sectors */
#define x014_92A44          CALLF(0x06092A44, u8 *, (s32 *, s32 *, s32, s32))
#define x014_99734          CALLF(0x06099734, void, (void))
#define x014_99740          CALLF(0x06099740, void, (s32 *, s32))
#define x014_99784          CALLF(0x06099784, void, (s32, s32))
#define x014_9979C          CALLF(0x0609979C, void, (u32))
#define x014_runner         CALLF(0x0609142C, void, (void))        /* the script runner */
#define x014_91714          CALLF(0x06091714, s32, (void))
#define x014_91C90          CALLF(0x06091C90, void, (u8 *, s32, s32))
#define x014_91E64          CALLF(0x06091E64, void, (u8 *))
#define x014_91FAC          CALLF(0x06091FAC, void, (u8 *))
#define x014_92164          CALLF(0x06092164, void, (u8 *))
#define x014_921F8          CALLF(0x060921F8, void, (u8 *))
#define x014_922E8          CALLF(0x060922E8, void, (u8 *))
#define x014_92BF4          CALLF(0x06092BF4, void, (u8 *, s32, s32))
#define x014_93A60          CALLF(0x06093A60, void, (u8 *, s32, u8 *))
#define x014_93BB4          CALLF(0x06093BB4, void, (u8 *, u8 *))
#define x014_95424          CALLF(0x06095424, void, (u8 *, s32))
#define x014_963A0          CALLF(0x060963A0, s32, (s32))
#define x014_963B8          CALLF(0x060963B8, u8 *, (u8 *, s32))   /* a model's animation n (0: none) */
#define x014_9862C          CALLF(0x0609862C, s32, (void))
#define x014_9893C          CALLF(0x0609893C, s32, (void))
#define x014_strcpy         CALLF(0x06099E04, u8 *, (u8 *, const u8 *))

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
ORIG(0x06090630) void x014_horizon(void);
ORIG(0x06090824) s32 x014_range_class(u8 *m);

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
    s32 v = x014_963A0((s32)x014_963B8(m, MEMS16(m + 0x66)));
    MEM32(h + 8) = MEM32(h + 4);
    MEM32(h + 4) = MEM32(h);
    MEM32(h) = (v << 16) + MEM32(m + 0x5C);
    s1st_print_number(MEM32(h + 8), s1st_text_cell(31, y));
    s1st_print_str(label, s1st_text_cell(30, y));
}

ORIG(0x0608895C) void x014_debug_display(void)
{
    u8 *m;
    if (!MEM8(0x06023A1E) || !DEBUG_ON)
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
        s1st_print_hex(s1st_to_bcd(x014_9862C()), cell);
    }
    {
        u16 *cell = s1st_text_cell(31, 16);
        s1st_print_hex(s1st_to_bcd(x014_9893C()), cell);
    }
    {
        u16 *cell = s1st_text_cell(31, 17);
        s1st_print_hex(s1st_to_bcd(x014_91714()), cell);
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
            x014_95424(SIDE0, v);
            while (MEM16(0x0609D4C0))
                s1st_frame_wait(1);
            v = x014_anim_pick(SIDE1, MEMS16(0x0609D0B8), MEMS16(0x0609D0BA));
            MEM16(0x0609D0B8) = v;
            x014_95424(SIDE1, v);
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
                x014_93BB4(SIDE0, fx);
                x014_921F8(fx);
                x014_922E8(fx);
                x014_93A60(SIDE0, 17, fx);
                x014_91FAC(fx);
                x014_93BB4(SIDE1, fx);
                x014_91C90(fx, 0xA0000, (s16)s1st_rand16());
                x014_91E64(fx);
                x014_92164(fx);
                for (i = 0; i < 64; i++)
                    x014_92BF4(fx, 1, 0);
            }
            if (PAD2_HELD & 0x20) {
                u8 *m = SIDE0;
                x014_93A60(SIDE1, 17, fx);
                x014_93BB4(m, fx);
                x014_92BF4(fx, s1st_rand_below(6) + 1, 0);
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
    x014_97490(m, anim, x014_97758(m, anim, 6));
    x014_93FB8(m, v, v + 3, v + 6);
    *start = v[2];
    *end = v[8];
    x014_97490(m, cur, frame);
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
                p = x014_963B8(m, k);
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
                p = x014_963B8(m, MEMS16(0x0609D0B8));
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
        x014_940C8(SIDE0, 0, 0, C - A);
        x014_940E8(SIDE0, 0, -0x8000, 0);
        x014_940D8(SIDE0, 0x10000, 0xE666, 0x10000);
    }
    if (b) {
        x014_940C8(SIDE1, 0, 0, B + C);
        x014_940E8(SIDE1, 0, 0, 0);
        x014_940D8(SIDE1, 0x10000, 0xE666, 0x10000);
    }
    if ((m = SIDE0) != 0 && m[0x10B])
        x014_940E8(m, 0, -0x7000, 0);
}

/* side 0 raised 10 and turned to face side 1 */
ORIG(0x06089624) void x014_face(void)
{
    s32 p0[3], p1[3];
    s32 d = 0xA0000;
    u8 *m = SIDE0;
    x014_940C8(m, MEMS32(m + 0x20), MEMS32(m + 0x24), MEMS32(m + 0x28) + 0xA0000);
    x014_cam_point(SIDE0, p0, 0);
    x014_cam_point(SIDE1, p1, 0);
    if ((m = SIDE1) != 0)
        d = MEM8(0x0609D13C) ? MEMS32(m + 0x80) : -MEMS32(m + 0x80);
    x014_940E8(SIDE0, 0, (s16)s1st_atan(p0[2] - p1[2], d), 0);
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
    if (x014_948CC(m, side, a, b, c, d, MEM32(slot)) == -1)
        MEM32(var) = 0;
}

ORIG(0x06089758) void x014_side_free(s32 side)
{
    u32 var = side == 0 ? 0x06099E3C : 0x06099E40;
    x014_98288((u8 *)MEM32(var));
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
        k = x014_98D50(m, arg);
    if (anim == 0x40 && MEMS16(0x0609D160) != 0)
        k = x014_98DBC(m, MEMS16(0x0609D160), MEMS16(0x0609D0B6));
    if (MEMS16(m + 0x46) == 0x2086 && arg == 0xDF)
        k = 0x40;
    if (k == -1 || x014_963B8(m, k))
        return k;
    if (k == 0x40) k = 0x50;
    if (k == 0x90) k = 0x80;
    if (k == 0xA0) k = 0x90;
    if ((u32)(k - 0xF1) <= 8) k = 0xF0;
    if (x014_963B8(m, k))
        return k;
    if (k == 0x90) k = 0x80;
    if (k == 0x50) k = 0x40;
    if (x014_963B8(m, k))
        return k;
    if (k == 0x60) k = 0x30;
    if (k == 0x40) k = 0x30;
    if (k == 0x80) k = 0x30;
    if (k == 0xF0) k = 0x30;
    if (k == 0x70) k = 0x30;
    if (x014_963B8(m, k))
        return k;
    if (k == 0x30) k = 0x60;
    if (!x014_963B8(m, k))
        k = 0;
    return k;
}

/* ---- export 33: the combat scene --------------------------------------------------------------------------- */

static inline __attribute__((always_inline)) void side_anim(u32 side, u32 anim, u32 arg)
{
    u8 *m = (u8 *)MEM32(side);
    if (m) {
        s32 v = x014_anim_pick(m, MEMS16(anim), MEMS16(arg));
        MEM16(anim) = v;
        x014_953AC((u8 *)MEM32(side), (s16)v);
        x014_95424((u8 *)MEM32(side), MEMS16(anim));
        while (MEM16(0x0609D4C0))
            x014_95528();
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
    DEBUG_ON = MEM8(0x06023A1E);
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
    s1st_E5EC(0, 44, (s16)(MEMS16(0x060FFC80) - 1), (s16)(MEMS16(0x060FFC82) - 45), 0x7FFF, MEM16(0x060FFC80) >> 1,
              MEM16(0x060FFC82) >> 1);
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
    x014_94184();
    x014_9860C();
    x014_91870();
    x014_vdp2_init();
    x014_938AC();
    x014_scenery_init(MEMS16(GS + 0x1A));
    x014_91890();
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
        pose0 = x014_98BB4(model0, MEMS16(s3_unit_record(unit0) + 0x2C));
    pose1 = model1 == -1 ? 0 : x014_98BB4(model1, MEMS16(s3_unit_record(unit1) + 0x2C));
    MEM16(0x0609A524) = 0;
    MEM16(0x0609D4C0) = 0;
    MEM16(0x0609D264) = 0;
    MEM16(0x0609D262) = 0;
    x014_debug_load(0, 2);
    x014_side_new(0, unit0, model0, pose0, 0);
    while (MEM16(0x0609A524))
        x014_94A10();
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
        x014_94A10();
    side_anim(0x06099E40, 0x0609D0B8, 0x0609D0BA);
    if (file1 != -1)
        s1st_load_drop(file1);
    x014_debug_load(0, 5);
    if (GS[0xFA])                                          /* Voice on: the voice module */
        s1st_queue_load(0x1E3, 0x060A0000);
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
    s1st_fade_in(115, 20);
    x003_export22();
    x014_debug_load(0, 7);
    MEM8(0x0609D171) = 0;
    MEM8(0x0609D170) = 0;
    x015_export6();
    x014_hud_show(0);
    x014_hud_show(1);
    x014_debug_load(0, 8);
    x014_92FF8();
    x014_92E44(0, 0xCA16, 0xE6BF, 60, 0);
    x014_92E44(1, 0xD210, 0xFF35, 45, 0);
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
        s1st_load_flush();
        x002_prefetch_map();
        x014_debug_load(99, 4);
        m = SIDE0;
        if (MEMS16(m + 0x66) == MEMS16(0x0609D148) || MEMS16(m + 0x66) == 0x50) {
            if (m[0x10B])
                s1st_frame_wait(20);
            else
                x014_96C3C(m);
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
    s1st_1342A((u16)x014_92EC4(MEMS16(m + 0x116)));
    light[0] = MEM32(0x0609D350);
    light[1] = MEM32(0x0609D354);
    light[2] = MEM32(0x0609D358);
    if (m == SIDE0 && MEM8(0x0609D0E0 + 24)) {
        x014_93A60(m, 9, (u8 *)pt);
        s1st_1464C(0x0609D0E0, pt, light);
    }
    if (m == SIDE1 && MEM8(0x0609D0E0 + 25)) {
        x014_93A60(m, 9, (u8 *)pt);
        s1st_1464C(0x0609D0E0 + 12, pt, light);
    }
    x014_95C40(m, light);
    x014_968EC(m);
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
        x014_93A60(m, 9, (u8 *)at);
    else
        x014_93BB4(m, (u8 *)at);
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
        MEM32(0x06099E4C) = x014_981B4(SIDE0, a, (u16)b, c);
        MEM32(0x06099E50) = x014_98060(SIDE0, 0);
    } else {
        MEM32(0x06099E54) = x014_981B4(SIDE1, a, (u16)b, c);
        MEM32(0x06099E58) = x014_98060(SIDE1, 1);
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
        x014_975C8(SIDE0, 0x10000);
        x014_975C8(SIDE1, 0x10000);
        x014_96134(SIDE0, -1);
        x014_96134(SIDE1, -1);
        x014_9855C(MEM32(0x06099E4C));
        x014_9855C(MEM32(0x06099E54));
        x014_98088(MEM32(0x06099E50));
        x014_98088(MEM32(0x06099E58));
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
        x014_975C8(SIDE0, 0);
        x014_975C8(SIDE1, 0);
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
    if (MEM8(0x06023A1E) && (PAD2_EDGE & 0x800)) {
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
            x014_936A8();
        }
    } else if (!MEM8(0x0609D102))
        x014_stages_draw();
    x014_flash_step();
    s1st_CC60(0x06023A60);
    x014_985A0();
    if (SIDE0)
        SIDE0[0x109] = MEM8(0x0609D0BC);
    if (SIDE1)
        SIDE1[0x109] = MEM8(0x0609D165);
    s1st_CC60(0x06023A60);
    x014_model_draw(SIDE0);
    x014_model_draw(SIDE1);
    x014_model_box(SIDE0, (u32 *)0x0609CEA8);
    x014_model_box(SIDE1, (u32 *)(0x0609CEA8 + 20));
    x014_917F8();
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
    x014_94A10();
    x014_95528();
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
            pose = x014_98BB4(x014_model_of_unit(MEMS16(0x0609D16C)), cls);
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
    if (id != -1)
        id = effect_entry();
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
        x014_97490(m, MEMS16(m + 0x194), n);
        other = 0x06099E40;
    } else {
        r = -d - n;
        m = SIDE1;
        x014_97490(m, MEMS16(m + 0x194), n);
        other = 0x06099E3C;
    }
    m = (u8 *)MEM32(other);
    if (r > 0) {
        x014_96E6C(m, 0);
        m = (u8 *)MEM32(other);
        MEM16(m + 0x6E) = r;
        MEM16(m + 0x6C) = MEM16(m + 0x194);
    } else
        x014_97490(m, MEMS16(m + 0x194), -r);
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
    if (!x014_9776C((u8 *)MEM32(side), anim, 4))
        MEM16((u8 *)MEM32(side) + 0x40) = x014_963A0((s32)x014_963B8((u8 *)MEM32(side), anim)) + f;
    if (!x014_9776C((u8 *)MEM32(side), anim, 5))
        MEM16((u8 *)MEM32(side) + 0x42) = x014_963A0((s32)x014_963B8((u8 *)MEM32(side), anim)) + f;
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
            e = x014_97DBC(SIDE1);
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
        MEM16(0x0609D116) = x014_977E8(SIDE0, anim0);
    else if (MEM16(SIDE1 + 0x1A0) != 0 && MEM16(SIDE0 + 0x1A0) == 0) {
        MEM16(0x0609D116) = x014_977E8(SIDE0, anim0);
        if (MEM16(SIDE0 + 0x196))
            SIDE1[0x1A4] = 1;
    } else {
        MEM16(0x0609D116) = x014_977E8(SIDE1, anim1);
        SIDE0[0x1A4] = 1;
        MEM8(0x0609D166) = 1;
    }
    MEM16(0x0609D0E0 + 52) = 0;
    x014_effect_run();
    if (MEM16(SIDE0 + 0x196)) {
        x003_msg_arg_set(MEMS16(SIDE0 + 0x196), 7);
        x014_banner(0x89D, 25);
    }
    a = x014_97758(SIDE0, anim0, 6);
    b = x014_97758(SIDE1, anim1, 6);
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
        x014_96E6C(SIDE1, 0);
        MEM16(SIDE1 + 0x6E) = 0;
        MEM16(SIDE1 + 0x6C) = -1;
    }
    w = a - (x014_close_view() ? 12 : 20);
    if (w < 0)
        w = 0;
    MEM16(0x0609D368) = 0;
    while (x014_90F5C()) {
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
    x014_96FB8(m, MEMS16(0x0609D148));
    if (m)
        m[0x100] = 1;
    s1st_print_str(0x0608B954, s1st_text_cell(10, 5));
    if (MEM16(MEM32(0x0609D144) + 12))
        x014_fade_back(20);
    if (!x014_9776C(m, MEMS16(0x0609D148), 6))
        w = 30;
    else {
        w = x014_97758(m, MEMS16(0x0609D148), 6);
        lim = MEMS16(0x0609D160) == 30 ? 90 : 45;
        if (w > lim)
            w = lim;
    }
    if (MEM16(MEM32(0x0609D144) + 12) && w <= 19)
        w = 20;
    s = MEMS16(0x0609D160);
    if (s == 50) w = 0;
    if (s == 66) w = 0;
    if (s == 33) w = 0;
    if (s == 34) w = 0;
    if (s == 61) w = 0;
    if (s == 72) w = 0;
    s1st_frame_wait(w);
    s1st_print_str(0x0608B95C, s1st_text_cell(10, 5));
    fx = x014_98060(m, 0);
    s1st_print_str(0x0608B964, s1st_text_cell(10, 5));
    x014_effect_run();
    s1st_print_str(0x0608B96C, s1st_text_cell(10, 5));
    x014_98088(fx);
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
    x014_96FB8(m, MEMS16(0x0609D148));
    if (m)
        m[0x100] = 1;
    if (MEMS16(0x0609D36C) != -1 && MEM16(MEM32(0x0609D144) + 12))
        x014_fade_back(20);
    if (!x014_9776C(m, MEMS16(0x0609D148), 6))
        w = 30;
    else {
        w = x014_97758(m, MEMS16(0x0609D148), 6);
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

/* the right side hit for dmg (HP - dmg); waits for the effect (*0x0609CF28) or 15 frames */
ORIG(0x0608BCA0) void x014_hit(s32 dmg)
{
    u8 *m = SIDE1;
    s32 i;
    if (!m)
        return;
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
        x014_96FB8(m, 16);
        x014_90990(m);
        x014_97E6C(m);
        m[MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82) <= 0 ? 0x101 : 0x102] = 1;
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
        x014_96FB8(m, 16);
        x014_90990(m);
        x014_97E6C(m);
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
    x014_96FB8(m, 16);
    x014_97E6C(m);
    if (MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x82) <= 0)
        m[0x101] = 1;
    s1st_frame_wait(20);
}

/* cmd 26: a side's effect awaited (up to 300 frames) */
ORIG(0x0608BF4C) void x014_cmd_effect_wait(void)
{
    u8 *e = x014_97DBC(cmd_side());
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
    x014_wait_skip(MEMS8(0x06099E74 + (GS[0xFC] & 3)));     /* Message Speed */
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
    if (MEMS16(fx + 8) == 1 && MEM32(fx + 16) && !x014_96BF4(m)) {
        x014_975C8(m, 0x20000);
        x014_96E6C(m, MEM32(fx + 16));
    }
}

/* cmd 63: unit, value: record +0xA8; the model poses (0x70, 0x50 or 0x40) */
ORIG(0x0608CC20) void x014_cmd_statusA8(void)
{
    s32 unit = cmd_word(), v = cmd_word(), anim = 0;
    u8 *m = x014_side_of(unit), *fx;
    s3_unit_record(unit)[0xA8] = v;
    if (v && m) {
        if (x014_963B8(m, 0x70))
            anim = 0x70;
        else if (x014_963B8(m, 0x50))
            anim = 0x50;
        else if (x014_963B8(m, 0x40))
            anim = 0x40;
        x014_96FB8(m, anim);
        fx = x014_fx_add(m, 0x0608CBD4);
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
    x014_93A60(m, 9, (u8 *)v);
    v[1] -= MEMS32(m + 0x84) / 2;
    x014_92164((u8 *)v);
}

ORIG(0x0608CDCC) void x014_fx_9E(u8 *m, s32 on)
{
    if (!m)
        return;
    if (on) {
        x014_fx_add(m, 0x0608CD18);
        MEM32(m + 0x60) = 0;
    } else {
        x014_fx_remove(m, 0x0608CD18);
        MEM32(m + 0x60) = 0x10000;
    }
}

ORIG(0x0608CE10) void x014_fx_A4_step(u8 *fx, u8 *m)
{
    s32 v[3];
    if (MEMS16(fx + 8) != 1 || !fx_tick(fx))
        return;
    x014_93A60(m, 9, (u8 *)v);
    v[1] -= MEMS32(m + 0x84) / 2;
    x014_922E8((u8 *)v);
}

ORIG(0x0608CEC4) void x014_fx_A4(u8 *m, s32 on)
{
    if (!m)
        return;
    if (on) {
        MEM16(m + 0x118) = 0;
        MEM16(m + 0x116) = 0;
        x014_96134(m, 0);
        x014_fx_add(m, 0x0608CE10);
    } else {
        MEM16(m + 0x118) = -1;
        x014_96134(m, -1);
        x014_fx_remove(m, 0x0608CE10);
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
    x014_93A60(m, 9, (u8 *)v);
    v[1] -= MEMS32(m + 0x84) / 2;
    x014_921F8((u8 *)v);
}

ORIG(0x0608CF84) void x014_fx_9F(u8 *m, s32 on)
{
    if (!m)
        return;
    if (on)
        x014_fx_add(m, 0x0608CF28);
    else
        x014_fx_remove(m, 0x0608CF28);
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
        x014_96E6C(m, 32);
        m[0x100] = 1;
    }
}

ORIG(0x0608D034) void x014_fx_A2(u8 *m, s32 on)
{
    if (!m)
        return;
    if (on)
        x014_fx_add(m, 0x0608CFFC);
    else
        x014_fx_remove(m, 0x0608CFFC);
}

ORIG(0x0608D064) void x014_fx_A3(u8 *m, s32 on)
{
    s32 v = on ? 9 : -1;
    MEM16(m + 0x118) = v;
    x014_96134(m, v);
}

ORIG(0x0608D090) void x014_fx_A8(u8 *m, s32 on)
{
    if (!m)
        return;
    if (on) {
        MEM16(m + 0x118) = 0;
        MEM16(m + 0x116) = 1;
        x014_96134(m, 0);
        MEM32(m + 0x60) = 0x20000;
    } else {
        MEM16(m + 0x118) = -1;
        x014_96134(m, -1);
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

/* a level-up sparkle at a random height of the model */
ORIG(0x0608D1A4) void x014_sparkle(u8 *m)
{
    s32 q[3], p[3];
    s32 h;
    if (!m)
        return;
    x014_93BB4(m, (u8 *)p);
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
        u8 *e = x014_92A44(q, p, 0xF208, 0);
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
    x014_debug_load(1, 3);
    if (gold > 0) {
        u8 *gs;
        s32 g;
        x003_msg_arg_set(gold, 5);
        x014_message(0x91D, 1);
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
        x014_message(0x91C, 1);
        r = s3_unit_record(MEMS16(exp_side() + 0x44));
        r[0x95] = r[0x95] + exp;
    }
    x014_debug_load(1, 5);
    s1st_load_wait();
    x014_debug_load(1, 6);
    s1st_frame_wait(4);
    x014_debug_load(1, 7);
    x014_levelup(MEMS16(exp_side() + 0x44));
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
    s16 *g = x031_level_up(unit), *p;
    u8 *r, *m;
    s32 anim, w, msg;
    u32 fx;
    s16 rgb[3];
    if (!g)
        return 0;
    r = s3_unit_record(unit);
    if (!x002_nibble(unit << 2))
        return 0;
    m = x014_side_of(unit);
    MEM32(0x06099E78) = (u32)m;
    while (MEM16(0x0609D264))
        s1st_frame_wait(1);
    anim = x014_anim_pick(m, 0x50, 0);
    x014_96C3C(m);
    x014_96FB8(m, anim);
    x014_975C8(m, 0x10000);
    w = x014_97758(m, anim, 0) - 10;
    if (w < 0)
        w = 0;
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
    fx = x014_98060(m, 0);
    s1st_task_add(0x0608D270, 0x100);
    s1st_frame_wait(10);
    s1st_sound(0);
    s1st_frame_wait(1);
    s1st_sound(0x106);
    x014_hud_swap(x014_side_of(unit));
    x003_msg_arg_set(unit, 1);
    p = g;
    x003_msg_arg_set(*p++, 5);
    msg = 0x91F;
    x014_message(msg, 0);
    x014_msg_wait();
    s1st_frame_wait(20);
    if (*p != -1) {
        u8 *s = r + *p * 2;
        if (s[0x25] > 1) {
            s1st_sound(0x257);
            x003_msg_arg_set(r[*p * 2 + 0x24], 4);
            x003_msg_arg_set(r[*p * 2 + 0x25], 5);
            x014_message(msg + 2, 0);                      /* 0x921: a spell's level */
        } else if (s[0x24]) {
            s1st_sound(0x257);
            x003_msg_arg_set(r[*p * 2 + 0x24], 4);
            x014_message(msg + 1, 0);                      /* 0x920: a new spell */
        }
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
    x014_98088(fx);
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
            x014_93A60(m, 9, (u8 *)out);
            out[1] = MEMS32(m + 0x24) + MEMS32(m + 0x78);
        } else
            x014_93A60(m, 9, (u8 *)out);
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
    x014_99784(pitch, yaw);
    x014_9979C(at);
    if (MEMS32(0x0609D4E4) >= (s32)0xFFFE0000) {
        step = pitch;
        for (i = 0; i < 10; i++) {
            step = (s16)(step / 2);
            if (MEMS32(0x0609D4E4) >= (s32)0xFFFE0000)
                pitch = (s16)(pitch - step);
            else
                pitch = (s16)(pitch + step);
            x014_99784(pitch, yaw);
            x014_9979C(at);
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
        x014_99740(v, s1st_mulfx(r, k));
    }
}

ORIG(0x0608E214) void x014_cam_aim1(u8 *m)
{
    x014_99734();
    x014_cam_aim(m, 2);
}

/* the camera aimed between two models (the second at its base height when its animation is 0) */
ORIG(0x0608E234) void x014_cam_aim2(u8 *a, u8 *b)
{
    x014_99734();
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
    x014_99734();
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
            MEM32(MEM32(st + 24) + n * 16 + 12) = s1st_mulfx(x014_93C88(e, MEM32(st + 24) + n * 16), 0x20000);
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
        x014_938B8();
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
            x014_932F0();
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
    s1st_1342A((u16)x014_92EC4(MEMS16(0x0609D34C)));
    src = x014_98AA8(MEMS16(0x0609D2B8));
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
    x014_93BB4(SIDE0, (u8 *)pos);
    pz = &pos[2];
    s1st_09BCC(pos[0], pos[1], *pz, (s32 *)0x0609D340);
    x014_93BB4(SIDE1, (u8 *)pos);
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
    MEM16(0x0609D2BA) = 0xFE40;
    MEM16(0x0609D34C) = 0;
    MEM16(0x0609D2B8) = 15;
}

/* a falling particle (rain, snow: 24 bytes {x, y, vx, vy, depth, ground}) started again at the top */
ORIG(0x0608FEA4) void x014_particle_new(s32 *p)
{
    s32 r, d;
    if (!p)
        return;
    p[0] = 0xFF2E0000 + s1st_mulfx(s1st_rand16(), 0x1540000);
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
        s1st_05544(cmd, p[4] + x014_914A8());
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
        if (MEMS16(GS + 0x1A) == 0x1AC) {
            s32 h = v / 2;
            dst[i] = (h << 10) | (v << 5) | 0x8000 | h;
        } else
            dst[i] = (v << 10) | (v << 5) | 0x8000 | v;
    }
}

/* ---- the scenery: a battle map's record (16 bytes at 0x06099EDC: {map, stage or stage table, sky, +8 BTLENKEI
 * entry, +10 flags (1 night, 2 light from the side), +12 the sky's gradient kind}) ------------------------------ */

/* the scenery's colours, light and sky set up for a battle map; particles on maps 0x1A3, 0x20, 0x18B and 0x7CF */
ORIG(0x060901BC) void x014_scenery_init(s32 map)
{
    u8 *sc = x014_stage_of(map);
    s32 i, kind;
    s16 a;
    u16 *d;
    s1st_memcpy(x014_98AA8(2), (const void *)MEM32(0x0609A23C + (MEM16(sc + 10) & 1) * 4), 64);
    if (MEM16(sc + 10) & 1) {
        x014_ramp(x014_98AA8(1), 13, 5, 27, 12);
        x014_ramp(x014_98AA8(15), 5, 5, 20, 0);
    } else {
        x014_ramp(x014_98AA8(1), 17, 9, 31, 12);
        x014_ramp(x014_98AA8(15), 8, 8, 23, 0);
    }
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
    x014_particles_init();
}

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
    if (x014_94660(v) <= 10)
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
 * {x, y, scale} at *0x0609A244) made to hold the line at the horizon below it (*0x0609D103: 1 the table reset) */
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
 * 0 without a model */
ORIG(0x060907B0) __attribute__((optimize("no-bit-tests"))) s32 x014_weapon_kind(u8 *m)
{
    u8 c;
    if (!m)
        return 0;
    c = x002_item(MEMS16(s3_unit_record(MEMS16(m + 0x44)) + 0x2C))[2];
    if (c == 0 || c == 32 || c == 50 || c == 51 || c == 52 || c == 60 || c == 61 || c == 62 || c == 70 || c == 71 ||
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
    x014_975C8(SIDE0, 0x10000);
    x014_975C8(SIDE1, 0x10000);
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
