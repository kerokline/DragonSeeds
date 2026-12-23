/* The two text sprites of the JP boot exe, JP 0x80058F90-0x80058FF0. They are
   before the BSS of the library. On US they are in bss.c. Only the JP config uses
   this file. */
#include "exe_types.h"
#include "bss.h"

GsSPRITE gTextSpriteOt2 BSS8;
u8 gUnused_80058FB8_jp[8] BSS8;
GsSPRITE gTextSprite BSS8;
u8 gUnused_80058FE8_jp[8] BSS8;

/* After the definitions: include/bss.h. */
#include "exe.h"
