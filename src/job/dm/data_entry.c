/* The strings of NewGame_LoadPictures, NameEntry_Reset and Movie_PlayLogo
   (JOB/DM.X): US 0x8009DC94-0x8009DCDC, JP 0x8009C314-0x8009C33C. The values
   come from the disc (docs/native-data.md). */
#include "dm.h"

#define DISC_DATA "job/dm/data_entry.h"
#include "disc_data.h"

DISC_CONST char gNewGamePicturesFile[10] DISC_INIT(gNewGamePicturesFile, FILES);
DISC_CONST char gNewGameScenesFile[10] DISC_INIT(gNewGameScenesFile, FILES);
#ifndef VERSION_JP
/* The blank name. On JP it is in data_loadgame.c. */
DISC_CONST NameString gBlankNameString DISC_INIT(gBlankNameString, STRING);
#endif
DISC_CONST char gLogoMovieFile[16] DISC_INIT(gLogoMovieFile, FILES);
