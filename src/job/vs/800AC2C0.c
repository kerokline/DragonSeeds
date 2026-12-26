#include "vs.h"

/* A POLY_FT4-sized primitive, written as 32-bit words. */
typedef struct {
    u32 tag;
    u32 rgbc;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
    u32 xy3;
    u32 uv3;
} PrimFT4;

void Fx_ReadUvFace(s16 arg0);

/* US 0x800AC2C0 */
void Fx_InitReflectBurstStorm(s16 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    PrimFT4 *p;
    u16 *p16;

    gFxReadPtr = (u16 *)(arg1 + 0xE02);
    gReflectStormVertCount = *gFxReadPtr++;
    for (j = 0; j < (s16)gReflectStormVertCount; j++) {
        gReflectStormVerts[j].vx = *gFxReadPtr++;
        gReflectStormVerts[j].vy = *gFxReadPtr++;
        gReflectStormVerts[j].vz = *gFxReadPtr++;
    }
    p16 = gFxReadPtr;
    p16++;
    gFxReadPtr = p16 + 1;
    gReflectStormFaceCount = *gFxReadPtr++;
    gReflectStormFaces = gFxReadPtr;
    for (j = 0; j < (s16)gReflectStormFaceCount; j++) {
        Fx_ReadUvFace(j);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < (s16)gReflectStormFaceCount; j++) {
            gReflectStormPrims[arg0 * 2 + i][j].tag = 0x09000000;
            p = (PrimFT4 *)&gReflectStormPrims[arg0 * 2 + i][j];
            p->rgbc = 0x2E808080;
            p->uv0 = gFxUvList[j].unk[2] + (gFxUvList[j].unk[3] << 8) + (gFxUvList[j].unk[1] << 16);
            gFxCurPrim = p;
            p->uv1 = gFxUvList[j].unk[4] + (gFxUvList[j].unk[5] << 8) + ((gFxUvList[j].unk[0] + 0x20) << 16);
            p->uv2 = gFxUvList[j].unk[6] + (gFxUvList[j].unk[7] << 8);
            p->uv3 = gFxUvList[j].unk[8] + (gFxUvList[j].unk[9] << 8);
        }
        if (arg0 < 2) {
            gFxReflectFrame[arg0] = 0;
        }
    }
}
