/* reserve_limits.h: written by tools/decomp/gen_reserve_limits.py (do not edit). The deployment limits of each
 * scenario's opening run of battles whose force table takes fewer than 12 members (OPT_RESERVES_ALWAYS, X002
 * x002_force_fit_export): RL_FIRST_b the run's first battle id, RL_GROUP_b the force group (its table), RL_N_b the
 * battles, RL_W0_b / RL_W1_b their limits 4 bits each, the first battle in the low bits of W0. Bank b: 0 S3, 1 S1,
 * 2 S2 (the PD and other banks: none, 12). */
#ifndef RESERVE_LIMITS_H
#define RESERVE_LIMITS_H
/* S3: battles 0x51-0x58: 5, 5, 6, 6, 7, 8, 11, 10 */
#define RL_FIRST_0 0x51
#define RL_GROUP_0 3
#define RL_N_0 8
#define RL_W0_0 0xAB876655u
#define RL_W1_0 0x00000000u
/* S1: battles 0x01-0x0b: 4, 4, 5, 6, 6, 6, 8, 8, 9, 10, 10 */
#define RL_FIRST_1 0x01
#define RL_GROUP_1 1
#define RL_N_1 11
#define RL_W0_1 0x88666544u
#define RL_W1_1 0x00000AA9u
/* S2: battles 0x29-0x35: 4, 4, 6, 7, 7, 7, 7, 8, 9, 9, 10, 9, 10 */
#define RL_FIRST_2 0x29
#define RL_GROUP_2 2
#define RL_N_2 13
#define RL_W0_2 0x87777644u
#define RL_W1_2 0x000A9A99u
#endif
