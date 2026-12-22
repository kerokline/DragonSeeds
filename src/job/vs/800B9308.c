#include "common.h"

void Fx_BuildPrims(s32 arg0);

extern s16 gFxOn[][2];
extern s16 gFxDone[][2];
extern s16 gFxAction[][2];
extern s16 D_800EC6F8[][2];

/* US 0x800B9308 */
void Fx_Init(s32 arg0, s32 arg1) {
    s16 i;
    s16 j;

    for (j = 0; j < 30; j++) {
        gFxOn[j][0] = 0;
        gFxOn[j][1] = 0;
        gFxDone[j][0] = 1;
        gFxDone[j][1] = 1;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            gFxAction[j][i] = 0;
            D_800EC6F8[j][i] = 1;
        }
    }
    Fx_BuildPrims(arg1);
}
