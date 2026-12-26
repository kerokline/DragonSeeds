/* The strings of Card_RunSavePanel (JOB/VM.X): US 0x8009D934-0x8009D964,
   JP 0x8009BD4C-0x8009BD88. The values come from the disc
   (docs/native-data.md). */
#include "vm.h"

#define DISC_DATA "job/vm/data_save.h"
#include "disc_data.h"

DISC_CONST char gSaveTitleStart[SAVE_TITLE_SIZE] DISC_INIT(gSaveTitleStart, STRING);
#ifdef VERSION_JP
DISC_CONST char gSaveTitleEnd[19] DISC_INIT(gSaveTitleEnd, STRING);
#endif
DISC_CONST char gSaveSumFormat[11] DISC_INIT(gSaveSumFormat, STRING);
DISC_CONST char gSaveFileNameFormat[4] DISC_INIT(gSaveFileNameFormat, STRING);
DISC_CONST char gSaveSizeFormat[4] DISC_INIT(gSaveSizeFormat, STRING);
