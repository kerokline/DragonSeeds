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

void Fx_ReadUv(s16 arg0);

extern u16 *gFxReadPtr;
extern PrimFT4 *D_800ECF98[][5];
extern PrimFT4 *D_800EC6F0;
extern Struct_800EBEB0 D_800EBEB0[];
extern s16 D_800ED598[][15];
extern s16 D_800ED480[][15];
extern s16 gFxChargeTimer[];

/* US 0x800AD4AC */
void Fx_InitStormShotArcs(s16 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    s16 k;
    PrimFT4 *p;

    gFxReadPtr = (u16 *)(arg1 + 0x980);
    for (j = 0; j < 5; j++) {
        gFxReadPtr += 2;
        Fx_ReadUv(j);
    }
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 5; k++) {
            for (j = 0; j < 15; j++) {
                D_800ECF98[arg0 * 2 + i][k][j].tag = 0x09000000;
                p = &D_800ECF98[arg0 * 2 + i][k][j];
                p->rgbc = 0x2E44E4E4;
                p->uv0 = D_800EBEB0[k].unk[2] + (D_800EBEB0[k].unk[3] << 8) + (D_800EBEB0[k].unk[0] << 16);
                D_800EC6F0 = p;
                p->uv1 = D_800EBEB0[k].unk[4] + (D_800EBEB0[k].unk[5] << 8) + ((D_800EBEB0[k].unk[1] + 0x20) << 16);
                p->uv2 = D_800EBEB0[k].unk[6] + (D_800EBEB0[k].unk[7] << 8);
                p->uv3 = D_800EBEB0[k].unk[8] + (D_800EBEB0[k].unk[9] << 8);
            }
        }
    }
    for (j = 0; j < 15; j++) {
        k = j;
        while (k >= 5) {
            k -= 5;
        }
        D_800ED598[arg0][j] = (j << 12) / 5;
        D_800ED480[arg0][j] = k;
    }
    gFxChargeTimer[arg0] = 0;
}
