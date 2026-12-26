/* The strings of Card_RunLoadPanel (JOB/TM.X): US 0x8009D754-0x8009D7F3,
   JP 0x8009BB74-0x8009BC0F. The values come from the disc
   (docs/native-data.md). */
#include "tm.h"

#define DISC_DATA "job/tm/data_load.h"
#include "disc_data.h"

DISC_CONST char gSaveFilePrefix[13] DISC_INIT(gSaveFilePrefix, FILES);
DISC_CONST char gBlankSaveTitle[BLANK_TITLE_SIZE] DISC_INIT(gBlankSaveTitle, STRING);
DISC_CONST char gLoadFirstFileFormat[14] DISC_INIT(gLoadFirstFileFormat, STRING);
DISC_CONST char gLoadFirstNameFormat[14] DISC_INIT(gLoadFirstNameFormat, STRING);
DISC_CONST char gLoadFirstSumFormat[20] DISC_INIT(gLoadFirstSumFormat, STRING);
DISC_CONST char gLoadFirstErrorText[9] DISC_INIT(gLoadFirstErrorText, STRING);
DISC_CONST char gLoadSecondFileFormat[14] DISC_INIT(gLoadSecondFileFormat, STRING);
DISC_CONST char gLoadSecondNameFormat[14] DISC_INIT(gLoadSecondNameFormat, STRING);
DISC_CONST char gLoadSecondSumFormat[13] DISC_INIT(gLoadSecondSumFormat, STRING);
DISC_CONST char gLoadDragonCountFormat[7] DISC_INIT(gLoadDragonCountFormat, STRING);
