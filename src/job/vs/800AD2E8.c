#include "common.h"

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
} Prim4;

typedef struct {
    s16 unk[10];
} Struct_800EBEB0;

void func_800ABF98(s16 arg0);

extern u16 *D_800EB8F4;
extern Prim4 *D_800ED740[];
extern Prim4 *D_800EC6F0;
extern Struct_800EBEB0 D_800EBEB0[];
extern s16 D_800ED798;

/* US 0x800AD2E8 */
void func_800AD2E8(s16 arg0, u8 *arg1) {
    s16 i;
    s16 k;
    s16 n;
    Prim4 *p;
    Struct_800EBEB0 *src;

    D_800EB8F4 = (u16 *)(arg1 + 0x8DC);
    n = *D_800EB8F4;
    D_800EB8F4 += 2;
    for (i = 0; i < n; i++) {
        func_800ABF98(i);
    }
    for (k = 0; k < 2; k++) {
        for (i = 0; i < 8; i++) {
            D_800ED740[arg0 * 2 + k][i].tag = 0x0C000000;
            p = &D_800ED740[arg0 * 2 + k][i];
            p->rgbc0 = 0x3E808080;
            p->rgb1 = 0x3E808080;
            p->rgb2 = 0x3E808080;
            p->rgb3 = 0x3E808080;
            src = &D_800EBEB0[i];
            p->uv0 = src->unk[2] + (src->unk[3] << 8) + (src->unk[0] << 16);
            D_800EC6F0 = p;
            p->uv1 = src->unk[4] + (src->unk[5] << 8) + ((src->unk[1] + 0x20) << 16);
            p->uv2 = src->unk[6] + (src->unk[7] << 8);
            p->uv3 = src->unk[8] + (src->unk[9] << 8);
        }
    }
    D_800ED798 = 0;
}
