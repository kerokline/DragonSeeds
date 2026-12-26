/* The strings and the messages of the save screen, JOB/SM.X: .rodata US
   0x8009D9E8-0x8009DA52, JP 0x8009C058-0x8009C0CE; .data US
   0x800E4F44-0x800E5BCC, JP 0x800E093C-0x800E1250. The values come from the
   disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_save.h"
#include "disc_data.h"

DISC_CONST char gSaveFilePrefix[13] DISC_ALIGNED DISC_INIT(gSaveFilePrefix, FILES);
/* The title of the save file. */
DISC_CONST char gSaveTitleStart[SAVE_TITLE_SIZE] DISC_ALIGNED
    DISC_INIT(gSaveTitleStart, STRING);
#ifdef VERSION_JP
/* The second part of the title. */
DISC_CONST char gSaveTitleEnd[19] DISC_INIT(gSaveTitleEnd, STRING);
#endif
DISC_CONST char gSaveContinueDebugText[6] DISC_INIT(gSaveContinueDebugText, STRING);
DISC_CONST char gSaveNewContinueDebugText[10] DISC_INIT(gSaveNewContinueDebugText, STRING);
DISC_CONST char gSaveFileNameFormat[4] DISC_INIT(gSaveFileNameFormat, STRING);
DISC_CONST char gSaveNameCountFormat[4] DISC_INIT(gSaveNameCountFormat, STRING);
DISC_CONST char gSaveNewNewDebugText[9] DISC_INIT(gSaveNewNewDebugText, STRING);
DISC_CONST char gSaveSumFormat[11] DISC_INIT(gSaveSumFormat, STRING);
DISC_CONST char gSaveDeleteFailedDebugText[10] DISC_INIT(gSaveDeleteFailedDebugText, STRING);

/* The messages of the save screen: 3 rows each. */
GlyphS D_800E4F44[3][SAVE_MSG_COLS] DISC_INIT(D_800E4F44, TEXT);
GlyphS D_800E4FD4[3][SAVE_MSG_COLS] DISC_INIT(D_800E4FD4, TEXT);
GlyphS D_800E5064[3][SAVE_MSG_COLS] DISC_INIT(D_800E5064, TEXT);
GlyphS D_800E50F4[3][SAVE_MSG_COLS] DISC_INIT(D_800E50F4, TEXT);
GlyphS D_800E5184[3][SAVE_MSG_COLS] DISC_INIT(D_800E5184, TEXT);
GlyphS D_800E5214[3][SAVE_MSG_COLS] DISC_INIT(D_800E5214, TEXT);
GlyphS D_800E52A4[3][SAVE_MSG_COLS] DISC_INIT(D_800E52A4, TEXT);
GlyphS D_800E5334[3][SAVE_MSG_COLS] DISC_INIT(D_800E5334, TEXT);
GlyphS D_800E53C4[3][SAVE_MSG_COLS] DISC_INIT(D_800E53C4, TEXT);
GlyphS D_800E5454[3][SAVE_MSG_COLS] DISC_INIT(D_800E5454, TEXT);
GlyphS D_800E54E4[3][SAVE_MSG_COLS] DISC_INIT(D_800E54E4, TEXT);
GlyphS D_800E5574[3][SAVE_MSG_COLS] DISC_INIT(D_800E5574, TEXT);
GlyphS D_800E5604[3][SAVE_MSG_COLS] DISC_INIT(D_800E5604, TEXT);
GlyphS D_800E5694[3][SAVE_MSG_COLS] DISC_INIT(D_800E5694, TEXT);
GlyphS D_800E5724[3][SAVE_MSG_COLS] DISC_INIT(D_800E5724, TEXT);
GlyphS D_800E57B4[3][SAVE_MSG_COLS] DISC_INIT(D_800E57B4, TEXT);
GlyphS D_800E5844[3][SAVE_MSG_COLS] DISC_INIT(D_800E5844, TEXT);
GlyphS D_800E58D4[3][SAVE_MSG_COLS] DISC_INIT(D_800E58D4, TEXT);
GlyphS gSaveNoSpaceText[3][SAVE_COLS] DISC_INIT(gSaveNoSpaceText, TEXT);
GlyphS gSavePickFileText[2][SAVE_COLS] DISC_INIT(gSavePickFileText, TEXT);
GlyphS gSaveOverwriteText[3][SAVE_COLS] DISC_INIT(gSaveOverwriteText, TEXT);
GlyphS gSaveOverwriteKeepCardText[2][SAVE_COLS] DISC_INIT(gSaveOverwriteKeepCardText, TEXT);
/* The message of each step of a save or a load. */
GlyphS *gSaveMessageTexts[18] DISC_INIT(gSaveMessageTexts, TEXT);
GlyphS gSaveKeepCardText[2][SAVE_COLS] DISC_INIT(gSaveKeepCardText, TEXT);
GlyphS gSaveSlotLabel[8] DISC_INIT(gSaveSlotLabel, TEXT);
