/* The Premium Disc's own engine parts in C (docs/PD_STANDALONE.md phase 2, 17 Nov 2026: X026, X044 ...), compiled for
 * two layouts from one source:
 * - the PD Standalone (default): our engine is S3's, so the C names S3's places: 1ST's functions and data at S3's
 *   addresses, S3's file ids (the image keeps S3's id order), the shared text in S3's numbering (the PD's own banks
 *   in S3's numbering, PD_STANDALONE 5.3);
 * - the PD disc itself (-DPD_DISC_LAYOUT, HYBRID_EXTRA_CFLAGS): the original PD's places, for the function tests
 *   against the PD's own modules on states of the original PD (emu/funcdiff.py).
 * Everything else these modules name (the export tables of X002, X003, X011/X021, X022 ..., X002's game state
 * pointer 0x0602A054, the module's own code and variables) is at the same place on both. */
#ifndef PD_H
#define PD_H

/* a 1ST address (S3's) in the layout built for: the PD's 1ST is S3's with 0x0601293C 44 bytes shorter, so its code
 * and data from S3's 0x06012DE2 lie 44 bytes lower, and from 0x060217EA (after the sound id map's 4 bytes) 48 lower,
 * its work area after the file too (PD_STANDALONE 5.1) */
#ifdef PD_DISC_LAYOUT
#define PD_1ST(a)   ((a) >= 0x06012DE2 && (a) < 0x060217E6 ? (a) - 44 : (a) >= 0x060217EA && (a) < 0x0602A000 ? (a) - 48 : (a))
#else
#define PD_1ST(a)   (a)
#endif
/* a 1ST function by its S3 address (as FN1ST) */
#define PFN1ST(a)   FN1ST(PD_1ST(a))

/* a value that differs by layout: S3's numbering in the standalone (a file id in S3's order, a shared message id in
 * S3's numbering), the PD's own on the PD disc */
#ifdef PD_DISC_LAYOUT
#define PDV(s3, pd) (pd)
#else
#define PDV(s3, pd) (s3)
#endif

#endif
