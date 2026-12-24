#include "vs.h"

/* US 0x800ABEF4 */
void Fx_ReadUvFace(s16 arg0) {
    gFxUvList[arg0].unk[0] = gFxReadPtr[4];
    gFxUvList[arg0].unk[1] = gFxReadPtr[5];
    gFxUvList[arg0].unk[2] = gFxReadPtr[6];
    gFxUvList[arg0].unk[3] = gFxReadPtr[7];
    gFxUvList[arg0].unk[4] = gFxReadPtr[8];
    gFxUvList[arg0].unk[5] = gFxReadPtr[9];
    gFxUvList[arg0].unk[6] = gFxReadPtr[10];
    gFxUvList[arg0].unk[7] = gFxReadPtr[11];
    gFxUvList[arg0].unk[8] = gFxReadPtr[12];
    gFxUvList[arg0].unk[9] = gFxReadPtr[13];
    gFxReadPtr += 26;
}
