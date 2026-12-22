#include "common.h"

extern s16 D_8008A962;
extern s32 gSceneState[8];
extern s32 D_800863A0;
extern s16 D_8008A778[];
extern u8 D_8009386C;
extern void (*gSmSceneFuncs[])(void);
extern void (*D_8010D11C)(void);

/* US 0x8009FDD4 */
void Sm_Main(void) {
    s32 i;
    void (*fn)(void);

    if (D_8008A962 != 0) {
        for (i = 7; i >= 0; i--) {
            gSceneState[i] = 0;
        }
        if (D_800863A0 == 0) {
            gSceneState[0] = 0;
        } else {
            gSceneState[0] = 7;
        }
        *(s32 *)D_8008A778 = 0x10000;
        D_8009386C = 0;
        D_8008A962 = 0;
    }
    if (D_8008A778[0] == 1 && D_8009386C != 0) {
        D_8009386C = 0;
        *(s32 *)D_8008A778 = 0x10012;
    }
    fn = gSmSceneFuncs[D_8008A778[0]];
    D_8010D11C = fn;
    fn();
}
