/*
 * The objects of the PsyQ library that the game C uses (docs/sdk.md, "Library
 * data that the game code reads"). psyq.h declares them.
 *
 * The library functions set them (libgs.c), but the functions of LIBCD are not
 * ready. They have no values on the disc: they are in the BSS of the exe. The one library table
 * with values, D_8005509C, is in src/main/data_trig.c, and the loader fills it.
 */
#include "psyq.h"

s32 D_80094BE4;             /* a flag of the CD stream */
s16 D_80097260[2];          /* the drawing offset of each frame buffer, x */
s16 D_80097264[2];          /* the drawing offset of each frame buffer, y */
DRAWENV D_80097278;         /* the drawing environment of LIBGS */
DISPENV D_800972D8;         /* the display environment of LIBGS */
s16 D_800972FC;             /* the index of the active frame buffer */
u8 *D_80097480;             /* the address of the next packet */
