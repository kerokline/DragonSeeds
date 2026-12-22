#include "common.h"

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

typedef struct {
    s16 unk[10];
} Struct_800EBEB0;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Struct_800EC440;

void Fx_ReadUvFace(s16 arg0);

extern u16 *gFxReadPtr;
extern u16 D_800ED770;
extern Struct_800EC440 D_800EC440[];
extern u16 D_800EDAF8;
extern u16 *D_800EC1E4;
extern PrimFT4 *D_800ECA00[];
extern PrimFT4 *D_800EC6F0;
extern Struct_800EBEB0 D_800EBEB0[];
extern s16 D_800EBEA8[];

/* US 0x800AC2C0 */
void Fx_InitReflectBurstStorm(s16 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    PrimFT4 *p;
    u16 *p16;

    gFxReadPtr = (u16 *)(arg1 + 0xE02);
    D_800ED770 = *gFxReadPtr++;
    for (j = 0; j < (s16)D_800ED770; j++) {
        D_800EC440[j].unk0 = *gFxReadPtr++;
        D_800EC440[j].unk2 = *gFxReadPtr++;
        D_800EC440[j].unk4 = *gFxReadPtr++;
    }
    p16 = gFxReadPtr;
    p16++;
    gFxReadPtr = p16 + 1;
    D_800EDAF8 = *gFxReadPtr++;
    D_800EC1E4 = gFxReadPtr;
    for (j = 0; j < (s16)D_800EDAF8; j++) {
        Fx_ReadUvFace(j);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < (s16)D_800EDAF8; j++) {
            D_800ECA00[arg0 * 2 + i][j].tag = 0x09000000;
            p = &D_800ECA00[arg0 * 2 + i][j];
            p->rgbc = 0x2E808080;
            p->uv0 = D_800EBEB0[j].unk[2] + (D_800EBEB0[j].unk[3] << 8) + (D_800EBEB0[j].unk[1] << 16);
            D_800EC6F0 = p;
            p->uv1 = D_800EBEB0[j].unk[4] + (D_800EBEB0[j].unk[5] << 8) + ((D_800EBEB0[j].unk[0] + 0x20) << 16);
            p->uv2 = D_800EBEB0[j].unk[6] + (D_800EBEB0[j].unk[7] << 8);
            p->uv3 = D_800EBEB0[j].unk[8] + (D_800EBEB0[j].unk[9] << 8);
        }
        if (arg0 < 2) {
            D_800EBEA8[arg0] = 0;
        }
    }
}
