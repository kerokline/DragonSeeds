/* The tables of the battle display, JOB/VS.X:
   US 0x8009E4E0-0x8009E66C, JP 0x8009C8E8-0x8009CA74.
   The values come from the disc (docs/native-data.md). */
#include "vs.h"

#define DISC_DATA "job/vs/data_hud.h"
#include "disc_data.h"

DISC_CONST s32 gRangeMarkOrbits[3][2] DISC_INIT(gRangeMarkOrbits, LAYOUT);
DISC_CONST DigitSprite gHudDigitSprites[3][10] DISC_INIT(gHudDigitSprites, SPRITE);
DISC_CONST s32 gHudDigitPalettes[3] DISC_INIT(gHudDigitPalettes, LAYOUT);
