/* The strings of NewGame_RunScenes (JOB/DM.X): US 0x8009DBE8-0x8009DBF0, JP
   0x8009C268-0x8009C270. The values come from the disc
   (docs/native-data.md). */
#include "dm.h"

#define DISC_DATA "job/dm/data_scenes.h"
#include "disc_data.h"

DISC_CONST char gNewGameNameFormat[4] DISC_INIT(gNewGameNameFormat, STRING);
DISC_CONST char gNewGameBattleDebugText[4] DISC_INIT(gNewGameBattleDebugText, STRING);
