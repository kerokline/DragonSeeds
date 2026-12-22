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

/* US 0x800ACD94 */
void Fx_InitChargeMeshLarge(s16 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    PrimGT4 *p;
    u16 *p16;

    gFxReadPtr = (u16 *)(arg1 + 0x142E);
    D_800EC05C = *gFxReadPtr++;
    for (j = 0; j < (s16)D_800EC05C; j++) {
        D_800ECA48[j].vx = *gFxReadPtr++;
        D_800ECA48[j].vy = *gFxReadPtr++;
        D_800ECA48[j].vz = *gFxReadPtr++;
    }
    p16 = gFxReadPtr;
    p16++;
    gFxReadPtr = p16 + 1;
    D_800EC058 = *gFxReadPtr++;
    D_800EC998 = gFxReadPtr;
    for (j = 0; j < (s16)D_800EC058; j++) {
        Fx_ReadUvFace(j);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < (s16)D_800EC058; j++) {
            D_800ECFF8[arg0 * 2 + i][j].tag = 0x0C000000;
            p = (PrimGT4 *)&D_800ECFF8[arg0 * 2 + i][j];
            p->rgbc0 = 0x3E808080;
            p->rgb1 = 0x3E808080;
            p->rgb2 = 0x3E808080;
            p->rgb3 = 0x3E808080;
            p->uv0 = D_800EBEB0[j].unk[2] + (D_800EBEB0[j].unk[3] << 8) + (D_800EBEB0[j].unk[1] << 16);
            D_800EC6F0 = p;
            p->uv1 = D_800EBEB0[j].unk[4] + (D_800EBEB0[j].unk[5] << 8) + ((D_800EBEB0[j].unk[0] + 0x20) << 16);
            p->uv2 = D_800EBEB0[j].unk[6] + (D_800EBEB0[j].unk[7] << 8);
            p->uv3 = D_800EBEB0[j].unk[8] + (D_800EBEB0[j].unk[9] << 8);
        }
    }
}
