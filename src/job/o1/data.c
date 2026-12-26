/* The data of JOB/O1.X: US 0x8009E460-0x8009E774, JP 0x8009C824-0x8009CAC4.
   The values come from the disc (docs/native-data.md). The order of the
   objects is their order in the image. */
#include "o1.h"

#define DISC_DATA "job/o1/data.h"
#include "disc_data.h"

Glyph gStoryText[STORY_TEXT_LEN] DISC_INIT(gStoryText, TEXT);
Rect16 gPictureRects[11] DISC_INIT(gPictureRects, SPRITE);
/* Type not known: no C reads it. */
u8 D_8009E704[4] DISC_INIT(D_8009E704, UNKNOWN);
DlgWork gDlgWork DISC_INIT(gDlgWork, STATE);
/* Type not known: no C reads it. */
u8 D_8009E72C[4] DISC_INIT(D_8009E72C, UNKNOWN);
s32 gStorySceneStep DISC_INIT(gStorySceneStep, STATE);
/* Type not known: no C reads it. */
u8 D_8009E734[4] DISC_INIT(D_8009E734, UNKNOWN);
s32 gStoryVars[15] DISC_INIT(gStoryVars, STATE);
