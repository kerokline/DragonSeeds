/* The strings of Card_RunSavePanel (JOB/TM.X): US 0x8009D93C-0x8009D96C,
   JP 0x8009BD54-0x8009BD90. The values come from the disc
   (docs/native-data.md). */
#include "tm.h"

#define DISC_DATA "job/tm/data_save.h"
#include "disc_data.h"

DISC_CONST char D_8009D93C[SAVE_TITLE_SIZE] DISC_INIT(D_8009D93C, STRING);
#ifdef VERSION_JP
DISC_CONST char D_8009BD68_jp[19] DISC_INIT(D_8009BD68_jp, STRING);
#endif
DISC_CONST char D_8009D958[11] DISC_INIT(D_8009D958, STRING);
DISC_CONST char D_8009D964[4] DISC_INIT(D_8009D964, STRING);
DISC_CONST char D_8009D968[4] DISC_INIT(D_8009D968, STRING);
