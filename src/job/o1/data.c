/* The data of JOB/O1.X: US 0x8009E460-0x8009E774, JP 0x8009C824-0x8009CAC4.
   The values come from the disc (docs/native-data.md). The order of the
   objects is their order in the image. */
#include "o1.h"

#define DISC_DATA "job/o1/data.h"
#include "disc_data.h"

u16 gStoryText[STORY_TEXT_LEN] DISC_INIT(gStoryText);
Rect16 D_8009E6AC[11] DISC_INIT(D_8009E6AC);
/* Type not known: no C reads it. */
u8 D_8009E704[4] DISC_INIT(D_8009E704);
DlgWork gDlgWork DISC_INIT(gDlgWork);
/* Type not known: no C reads it. */
u8 D_8009E72C[4] DISC_INIT(D_8009E72C);
s32 gStorySceneStep DISC_INIT(gStorySceneStep);
/* Type not known: no C reads it. */
u8 D_8009E734[4] DISC_INIT(D_8009E734);
s32 D_8009E738[15] DISC_INIT(D_8009E738);
