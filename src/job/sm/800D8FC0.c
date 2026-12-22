#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

extern s16 D_800972FC;
extern Unk24 gMiniGameRoundSprite;
extern Unk24 D_8010DFA8[];
extern u8 gOt2[][20];

/* US 0x800D8FC0 */
void MuscleGame_DrawTarget(void) {
    GsSortFastSprite(&gMiniGameRoundSprite, gOt2[D_800972FC], 0);
    GsSortFastSprite(&D_8010DFA8[0], gOt2[D_800972FC], 0);
    GsSortFastSprite(&D_8010DFA8[1], gOt2[D_800972FC], 0);
}
