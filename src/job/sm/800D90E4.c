#include "sm.h"

/* Functions in the US exe. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800D90E4 */
void MuscleGame_DrawConfirmIcon(void) {
    if (gMuscleGameState == 0) {
#ifdef VERSION_JP
        gMiniGameButtonIcons[1].x = -0x50;
        gMiniGameButtonIcons[1].y = 0x54;
#else
        gMiniGameButtonIcons[1].x = -0x58;
        gMiniGameButtonIcons[1].y = 0x36;
#endif
    } else {
        gMiniGameButtonIcons[1].x = -0x98;
        gMiniGameButtonIcons[1].y = 0x34;
    }
    GsSortFastSprite(&gMiniGameButtonIcons[1], &gOt2[gActiveBuffer], 1);
}
