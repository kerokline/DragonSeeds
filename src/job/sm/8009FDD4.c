#include "common.h"
#include "exe.h"

extern s32 gSceneState[8];
extern void (*gSmSceneFuncs[])(void);
extern void (*D_8010D11C)(void);

/* US 0x8009FDD4 */
void Sm_Main(void) {
    s32 i;
    void (*fn)(void);

    if (gStoryState.s.unk2 != 0) {
        for (i = 7; i >= 0; i--) {
            gSceneState[i] = 0;
        }
        if (D_80086360[0].unk40 == 0) {
            gSceneState[0] = 0;
        } else {
            gSceneState[0] = 7;
        }
        D_8008A778.w = 0x10000;
        D_8009386C = 0;
        gStoryState.s.unk2 = 0;
    }
    if (D_8008A778.s.unk0 == 1 && D_8009386C != 0) {
        D_8009386C = 0;
        D_8008A778.w = 0x10012;
    }
    fn = gSmSceneFuncs[D_8008A778.s.unk0];
    D_8010D11C = fn;
    fn();
}
