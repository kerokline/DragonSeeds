#include "common.h"

/* A POLY_FT4-sized primitive, written as 32-bit words. */
typedef struct {
    u32 tag;
    u32 rgbc0;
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
extern s16 D_800ECBD4;
extern PrimFT4 *D_800EC808[][8];
extern PrimFT4 *D_800EC6F0;
extern Struct_800EBEB0 D_800EBEB0[];
extern s16 D_800EBCE0[][10];
extern s16 D_800EC328[][20];

/* US 0x800AE018 */
void Fx_InitHitBurst(s32 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    s16 k;
    u32 c;
    PrimFT4 *p;

    gFxReadPtr = (u16 *)(arg1 + 0xA);
    D_800ECBD4 = *gFxReadPtr++;
    gFxReadPtr++;
    for (j = 0; j < D_800ECBD4; j++) {
        Fx_ReadUv(j);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            for (k = 0; k < 6; k++) {
                D_800EC808[arg0 * 2 + i][j][k].tag = 0x09000000;
                c = 0x2E808080;
                if (j < 4) {
                    c = 0x2C808080;
                }
                p = &D_800EC808[arg0 * 2 + i][j][k];
                p->rgbc0 = c;
                D_800EC6F0 = p;
                p->uv0 = D_800EBEB0[j].unk[2] + (D_800EBEB0[j].unk[3] << 8) + (D_800EBEB0[j].unk[0] << 16);
                p->uv1 = D_800EBEB0[j].unk[4] + (D_800EBEB0[j].unk[5] << 8) + ((D_800EBEB0[j].unk[1] + 0x60) << 16);
                p->uv2 = D_800EBEB0[j].unk[6] + (D_800EBEB0[j].unk[7] << 8);
                p->uv3 = D_800EBEB0[j].unk[8] + (D_800EBEB0[j].unk[9] << 8);
            }
            D_800EBCE0[i][j] = j * 2;
            D_800EC328[i][j] = 0;
        }
    }
}
