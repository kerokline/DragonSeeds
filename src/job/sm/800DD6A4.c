#include "sm.h"

/* US 0x800DD6A4 */
void MuscleGame_CutTwoCandles(void) {
    if (D_8010DF18[1].x < 0x88) {
        D_8010DF18[1].x += 2;
        gMuscleFlameSprites[2].x += 2;
        D_8010DE60[1].x += 2;
        gMuscleFlameSprites[1].x += 2;
        D_8010DF18[1].r -= 0x10;
        D_8010DF18[1].g -= 0x10;
        D_8010DF18[1].b -= 0x10;
        gMuscleFlameSprites[2].r -= 0x10;
        gMuscleFlameSprites[2].g -= 0x10;
        gMuscleFlameSprites[2].b -= 0x10;
        D_8010DE60[1].r -= 0x10;
        D_8010DE60[1].g -= 0x10;
        D_8010DE60[1].b -= 0x10;
        gMuscleFlameSprites[1].r -= 0x10;
        gMuscleFlameSprites[1].g -= 0x10;
        gMuscleFlameSprites[1].b -= 0x10;
    }
}
