/* The strings of Movie_Start and Movie_WaitFrame (JOB/DM.X): US
   0x8009DD0C-0x8009DD34, JP 0x8009C36C-0x8009C394. The strings after them
   belong to the MDEC library. The values come from the disc
   (docs/native-data.md). */
#include "dm.h"

#define DISC_DATA "job/dm/data_movie.h"
#include "disc_data.h"

DISC_CONST char gMovieFile[13] DISC_INIT(gMovieFile, FILES);
DISC_CONST char gMovieTimeoutText[24] DISC_INIT(gMovieTimeoutText, STRING);
