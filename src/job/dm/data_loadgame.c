/* The strings of LoadGame_Run (JOB/DM.X): US 0x8009D9B0-0x8009DA49, JP
   0x8009C038-0x8009C0CD. The values come from the disc
   (docs/native-data.md). */
#include "dm.h"

#define DISC_DATA "job/dm/data_loadgame.h"
#include "disc_data.h"

DISC_CONST char gLoadGamePollFormat[10] DISC_INIT(gLoadGamePollFormat, STRING);
#ifdef VERSION_JP
/* The blank name. On US it is in data_entry.c. */
DISC_CONST NameString gBlankNameString DISC_INIT(gBlankNameString, STRING);
#else
DISC_CONST BlankTitle gBlankSaveTitle DISC_INIT(gBlankSaveTitle, STRING);
#endif
DISC_CONST char gLoadFirstFileFormat[14] DISC_INIT(gLoadFirstFileFormat, STRING);
DISC_CONST char gLoadFirstNameFormat[14] DISC_INIT(gLoadFirstNameFormat, STRING);
DISC_CONST char gLoadFirstSumFormat[13] DISC_INIT(gLoadFirstSumFormat, STRING);
DISC_CONST char gLoadFirstErrorText[9] DISC_INIT(gLoadFirstErrorText, STRING);
DISC_CONST char gLoadSecondFileFormat[14] DISC_INIT(gLoadSecondFileFormat, STRING);
DISC_CONST char gLoadSecondNameFormat[14] DISC_INIT(gLoadSecondNameFormat, STRING);
DISC_CONST char gLoadSecondSumFormat[13] DISC_INIT(gLoadSecondSumFormat, STRING);
DISC_CONST char gLoadSecondErrorText[9] DISC_INIT(gLoadSecondErrorText, STRING);
