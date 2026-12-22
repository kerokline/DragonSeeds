/* The strings of NewGame_CheckCard (JOB/DM.X): US 0x8009D958-0x8009D982, JP
   0x8009BFF0-0x8009C009. LoadGame_Run also uses D_8009D964. The values come
   from the disc (docs/native-data.md). */
#include "dm.h"

#define DISC_DATA "job/dm/data_newgame.h"
#include "disc_data.h"

DISC_CONST char D_8009D958[11] DISC_INIT(D_8009D958, STRING);
DISC_CONST char D_8009D964[13] DISC_INIT(D_8009D964, STRING);
#ifndef VERSION_JP
DISC_CONST char D_8009D974[6] DISC_INIT(D_8009D974, STRING);
DISC_CONST char D_8009D97C[6] DISC_INIT(D_8009D97C, STRING);
#endif
