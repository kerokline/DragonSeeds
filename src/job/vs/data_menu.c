/* The sprites of the command menu and of the end of a battle, JOB/VS.X:
   US 0x8009E324-0x8009E464, JP 0x8009C744-0x8009C86C.
   The values come from the disc (docs/native-data.md). */
#include "vs.h"

#define DISC_DATA "job/vs/data_menu.h"
#include "disc_data.h"

/* No C of the US disc reads it. */
DISC_CONST Row12 D_8009E324[2] DISC_INIT(D_8009E324, SPRITE);
DISC_CONST Row24 D_8009E33C[2][2] DISC_INIT(D_8009E33C, SPRITE);
DISC_CONST s32 D_8009E39C[2][2] DISC_INIT(D_8009E39C, SPRITE);
DISC_CONST s32 gBattleTimeLimits[4] DISC_INIT(gBattleTimeLimits, STATS);
DISC_CONST Row12 D_8009E3BC[6] DISC_INIT(D_8009E3BC, SPRITE);
DISC_CONST EndSprite gEndSprites[END_SPRITES] DISC_INIT(gEndSprites, SPRITE);
