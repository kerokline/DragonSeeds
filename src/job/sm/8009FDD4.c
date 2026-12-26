#include "sm.h"

/* US 0x8009FDD4 */
void Sm_Main(void) {
    s32 i;
    void (*fn)(void);

    if (gStoryState.s.unk2 != 0) {
        for (i = 7; i >= 0; i--) {
            gSceneState[i] = 0;
        }
        if (gSession[0].unk40 == 0) {
            gSceneState[0] = 0;
        } else {
            gSceneState[0] = 7;
        }
        gSmScene.w = 0x10000;
        gDragonDeparted = 0;
        gStoryState.s.unk2 = 0;
    }
    if (gSmScene.s.unk0 == 1 && gDragonDeparted != 0) {
        gDragonDeparted = 0;
        gSmScene.w = 0x10012;
    }
    fn = gSmSceneFuncs[gSmScene.s.unk0];
    gSmSceneFunc = fn;
    fn();
}
