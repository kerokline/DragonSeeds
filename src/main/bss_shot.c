/* The BSS of the flying object of the special training, US 0x8009D650-0x8009D718
   (the Shot_ functions). It is after the BSS of the library. Only the US
   config uses this file. bss_jp.c has the JP objects. */
#include "exe_types.h"
#include "bss.h"

u8 D_8009D650[2] BSS;
GsRVIEW2 D_8009D658 BSS8;
/* The C uses [0] to [2] of this object and of the last two. Each has a multiple
   of 8 on the two discs, so its size is 8 bytes. */
s16 D_8009D678[4] BSS8;
GsCOORDINATE2 D_8009D680 BSS8;
SVECTOR D_8009D6D0 BSS8;
u16 D_8009D6D8 BSS;
/* The end is weak. The model file gives the number of parts, and the next object
   starts after 2 of them on US. On JP there is space for 100. */
GsDOBJ2 D_8009D6E0[SHOT_OBJS] BSS8;
u8 D_8009D700 BSS;
s16 D_8009D708[4] BSS8;
s16 D_8009D710[4] BSS8;

/* After the definitions: include/bss.h. */
#include "exe.h"
