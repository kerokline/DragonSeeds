#include "sm.h"

extern Unk24 D_8010DF18[];
extern Unk24 D_8010DCC0[];

/* US 0x800DD8E4 */
void MuscleGame_CutOneCandle(void) {
    if (D_8010DF18[1].x < 0x88) {
        D_8010DF18[1].x += 2;
        D_8010DCC0[2].x += 2;
        D_8010DF18[1].r -= 0x10;
        D_8010DF18[1].g -= 0x10;
        D_8010DF18[1].b -= 0x10;
        D_8010DCC0[2].r -= 0x10;
        D_8010DCC0[2].g -= 0x10;
        D_8010DCC0[2].b -= 0x10;
    }
}
