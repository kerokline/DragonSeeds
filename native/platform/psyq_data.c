/*
 * The objects of the PsyQ library that the game C uses (docs/sdk.md, "Library
 * data that the game code reads"). psyq.h declares them.
 *
 * The library functions set most of them, and those functions are not ready.
 * D_8005509C is a table with values on the PS1. It has no values here yet.
 */
#include "psyq.h"

SinCos D_8005509C[4096];    /* the sine table of the RotMatrix functions */
s32 D_80094BE4;             /* a flag of the CD stream */
s16 D_80097260[2];          /* the drawing offset of each frame buffer, x */
s16 D_80097264[2];          /* the drawing offset of each frame buffer, y */
DRAWENV D_80097278;         /* the drawing environment of LIBGS */
RECT D_800972D8;            /* the clip area of LIBGS */
s16 D_800972FC;             /* the index of the active frame buffer */
u8 *D_80097480;             /* the address of the next packet */
