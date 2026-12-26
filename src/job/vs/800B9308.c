#include "vs.h"

void Fx_BuildPrims(u8 *arg0);

/* US 0x800B9308 */
void Fx_Init(s32 arg0, u8 *arg1) {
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
            gFxActionDone[j][i] = 1;
        }
    }
    Fx_BuildPrims(arg1);
}
