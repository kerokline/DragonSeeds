#include "vs.h"

/* A POLY_GT4-sized primitive, written as 32-bit words. */
typedef struct {
    u32 tag;
    u32 rgbc0;
    u32 xy0;
    u32 uv0;
    u32 rgb1;
    u32 xy1;
    u32 uv1;
    u32 rgb2;
    u32 xy2;
    u32 uv2;
    u32 rgb3;
    u32 xy3;
    u32 uv3;
} PrimGT4;

void Fx_ReadUvFace(s16 arg0);

/* US 0x800ACB0C */
void Fx_InitChargeMeshMedium(s16 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    PrimGT4 *p;
    u16 *p16;

    gFxReadPtr = (u16 *)(arg1 + 0x442);
    gChargeMediumVertCount = *gFxReadPtr++;
    for (j = 0; j < (s16)gChargeMediumVertCount; j++) {
        gChargeMediumVerts[j].vx = *gFxReadPtr++;
        gChargeMediumVerts[j].vy = *gFxReadPtr++;
        gChargeMediumVerts[j].vz = *gFxReadPtr++;
    }
    p16 = gFxReadPtr;
    p16++;
    gFxReadPtr = p16 + 1;
    gChargeMediumFaceCount = *gFxReadPtr++;
    gChargeMediumFaces = gFxReadPtr;
    for (j = 0; j < (s16)gChargeMediumFaceCount; j++) {
        Fx_ReadUvFace(j);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < (s16)gChargeMediumFaceCount; j++) {
            gChargeMediumPrims[arg0 * 2 + i][j].tag = 0x0C000000;
            p = (PrimGT4 *)&gChargeMediumPrims[arg0 * 2 + i][j];
            p->rgbc0 = 0x3E808080;
            p->rgb1 = 0x3E808080;
            p->rgb2 = 0x3E808080;
            p->rgb3 = 0x3E808080;
            p->uv0 = gFxUvList[j].unk[2] + (gFxUvList[j].unk[3] << 8) + (gFxUvList[j].unk[1] << 16);
            gFxCurPrim = p;
            p->uv1 = gFxUvList[j].unk[4] + (gFxUvList[j].unk[5] << 8) + ((gFxUvList[j].unk[0] + 0x20) << 16);
            p->uv2 = gFxUvList[j].unk[6] + (gFxUvList[j].unk[7] << 8);
            p->uv3 = gFxUvList[j].unk[8] + (gFxUvList[j].unk[9] << 8);
        }
    }
}
