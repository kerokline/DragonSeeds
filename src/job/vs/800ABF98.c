#include "vs.h"

/* US 0x800ABF98 */
void Fx_ReadUv(s16 arg0) {
    gFxUvList[arg0].unk[0] = gFxReadPtr[0];
    gFxUvList[arg0].unk[1] = gFxReadPtr[1];
    gFxUvList[arg0].unk[2] = gFxReadPtr[2];
    gFxUvList[arg0].unk[3] = gFxReadPtr[3];
    gFxUvList[arg0].unk[4] = gFxReadPtr[4];
    gFxUvList[arg0].unk[5] = gFxReadPtr[5];
    gFxUvList[arg0].unk[6] = gFxReadPtr[6];
    gFxUvList[arg0].unk[7] = gFxReadPtr[7];
    gFxUvList[arg0].unk[8] = gFxReadPtr[8];
    gFxUvList[arg0].unk[9] = gFxReadPtr[9];
    gFxReadPtr += 10;
}
