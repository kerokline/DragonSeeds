/* The strings of Card_RunSavePanel (JOB/TM.X): US 0x8009D93C-0x8009D96C,
   JP 0x8009BD54-0x8009BD90. The values come from the disc
   (docs/native-data.md). */
#include "tm.h"

#define DISC_DATA "job/tm/data_save.h"
#include "disc_data.h"

DISC_CONST char gSaveTitleStart[SAVE_TITLE_SIZE] DISC_INIT(gSaveTitleStart, STRING);
#ifdef VERSION_JP
DISC_CONST char gSaveTitleEnd[19] DISC_INIT(gSaveTitleEnd, STRING);
#endif
DISC_CONST char gSaveSumFormat[11] DISC_INIT(gSaveSumFormat, STRING);
DISC_CONST char gSaveFileNameFormat[4] DISC_INIT(gSaveFileNameFormat, STRING);
DISC_CONST char gSaveSizeFormat[4] DISC_INIT(gSaveSizeFormat, STRING);
