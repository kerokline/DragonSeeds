#include "vs.h"

/* US 0x8009FAC0 */
void Fx_ResetState(void) {
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 16; j++) {
            D_800ED520[i][j] = j;
            D_800EC798[i][j] = j * 128;
            D_800ED5D8[i][j] = j * 1024;
            gAquaShotMediumSteps[i][j] = j;
            gAquaShotAnglesY[i][j] = j * 128;
            gAquaShotAnglesX[i][j] = j * 1024;
            gStormShotMediumSteps[i][j] = j;
            gStormShotAnglesY[i][j] = j * 128;
            gStormShotAnglesX[i][j] = j * 1024;
            gFireShotAnglesX[i][j] = j * 1024;
            gFireShotAnglesY[i][j] = j * 128;
            D_800EC328[i][j] = 0;
            D_800ECF38[i][j] = 0;
        }
        gHitBurstFrame[i] = 0;
        gShotFrame[i] = 0;
        gStrikeImpactFrame[i] = 0;
        gStrikeFrame[i] = 0;
        gFxChargeTimer[i] = 0;
        gAquaShotFrame[i] = 0;
        gStormShotFrame[i] = 0;
        gFxReflectFrame[i] = 0;
        D_800EB870[i] = 0;
        gModelBaseHeightSet[i] = 0;
        gWaitFrame[i] = 0;
    }
}
