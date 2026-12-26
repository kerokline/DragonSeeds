/* The BSS of the flying object of the special training, US 0x8009D650-0x8009D718
   (the Shot_ functions). It is after the BSS of the library. Only the US
   config uses this file. bss_jp.c has the JP objects. */
#include "exe_types.h"
#include "bss.h"

u8 gShotDirs[2] BSS;
GsRVIEW2 gShotView BSS8;
/* The C uses [0] to [2] of this object and of the last two. Each has a multiple
   of 8 on the two discs, so its size is 8 bytes. */
s16 gShotSteps[4] BSS8;
GsCOORDINATE2 gShotCoord BSS8;
SVECTOR gShotRot BSS8;
u16 gShotFramesLeft BSS;
/* The end is weak. The model file gives the number of parts, and the next object
   starts after 2 of them on US. On JP there is space for 100. */
GsDOBJ2 gShotObjs[SHOT_OBJS] BSS8;
u8 gShotObjCount BSS;
s16 gShotEnd[4] BSS8;
s16 gShotStart[4] BSS8;

/* After the definitions: include/bss.h. */
#include "exe.h"
