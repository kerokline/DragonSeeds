#include "sm.h"

extern Unk24 D_8010DF18[];
extern Unk24 D_8010DCC0[];

/* US 0x800DD8E4 */
void MuscleGame_CutOneCandle(void) {
    if (D_8010DF18[1].unk4 < 0x88) {
        D_8010DF18[1].unk4 += 2;
        D_8010DCC0[2].unk4 += 2;
        D_8010DF18[1].unk14 -= 0x10;
        D_8010DF18[1].unk15 -= 0x10;
        D_8010DF18[1].unk16 -= 0x10;
        D_8010DCC0[2].unk14 -= 0x10;
        D_8010DCC0[2].unk15 -= 0x10;
        D_8010DCC0[2].unk16 -= 0x10;
    }
}
