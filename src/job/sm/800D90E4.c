#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

extern s32 gMuscleGameState;
extern Unk24 D_8010DE18[];
extern Unk24 D_8010DE3C;
extern s16 D_800972FC;
extern u8 gOt2[][20];

/* US 0x800D90E4 */
void MuscleGame_DrawConfirmIcon(void) {
    if (gMuscleGameState == 0) {
#ifdef VERSION_JP
        D_8010DE18[1].unk4 = -0x50;
        D_8010DE18[1].unk6 = 0x54;
#else
        D_8010DE18[1].unk4 = -0x58;
        D_8010DE18[1].unk6 = 0x36;
#endif
    } else {
        D_8010DE18[1].unk4 = -0x98;
        D_8010DE18[1].unk6 = 0x34;
    }
    GsSortFastSprite(&D_8010DE3C, gOt2[D_800972FC], 1);
}
