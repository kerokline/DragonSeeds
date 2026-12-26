/*
 * The objects of the PsyQ library that the game C uses (docs/sdk.md, "Library
 * data that the game code reads"). psyq.h declares them.
 *
 * The library functions set them (libgs.c, cd_stream.c). They have no values on the
 * disc: they are in the BSS of the exe. The one library table
 * with values, rcossin_tbl, is in src/main/data_trig.c, and the loader fills it.
 */
#include "psyq.h"

s32 StCdIntrFlag;             /* a flag of the CD stream */
s16 PSDBASEX[2];          /* the drawing offset of each frame buffer, x */
s16 PSDBASEY[2];          /* the drawing offset of each frame buffer, y */
DRAWENV GsDRAWENV;         /* the drawing environment of LIBGS */
DISPENV GsDISPENV;         /* the display environment of LIBGS */
s16 gActiveBuffer;             /* the index of the active frame buffer */
u8 *GsOUT_PACKET_P;             /* the address of the next packet */
