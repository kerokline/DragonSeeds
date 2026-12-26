/* The strings of NewGame_CheckCard (JOB/DM.X): US 0x8009D958-0x8009D982, JP
   0x8009BFF0-0x8009C009. LoadGame_Run also uses gSaveFilePrefix. The values come
   from the disc (docs/native-data.md). */
#include "dm.h"

#define DISC_DATA "job/dm/data_newgame.h"
#include "disc_data.h"

DISC_CONST char gCardBlocksFormat[11] DISC_INIT(gCardBlocksFormat, STRING);
DISC_CONST char gSaveFilePrefix[13] DISC_INIT(gSaveFilePrefix, STRING);
#ifndef VERSION_JP
DISC_CONST char gCardHasSaveDebugText[6] DISC_INIT(gCardHasSaveDebugText, STRING);
DISC_CONST char gCardFullDebugText[6] DISC_INIT(gCardFullDebugText, STRING);
#endif
