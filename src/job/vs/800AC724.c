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

void func_800ABF98(s16 arg0);

extern u16 *D_800EB8F4;
extern PrimFT4 *D_800EC7F8[];
extern PrimFT4 *D_800EC6F0;
extern Struct_800EBEB0 D_800EBEB0[];

/* US 0x800AC724 */
void func_800AC724(s32 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    s16 k;
    s32 n;
    s32 m;
    PrimFT4 *p;
    s32 t;
    PrimFT4 **tbl;

    D_800EB8F4 = (u16 *)(arg1 + 0xAE);
    n = *D_800EB8F4++;
    D_800EB8F4++;
    for (j = 0; j < (s16)n; j++) {
        func_800ABF98(j);
    }
    i = 0;
    m = (s16)n;
#ifdef VERSION_JP
    /* JP shifts the row before the goto loop, and loads the table in it. */
    t = (arg0 << 16) >> 15;
#define AC724_ROW(j) D_800EC7F8[t + i][j]
#else
    tbl = D_800EC7F8;
    t = arg0 << 16;
#define AC724_ROW(j) tbl[(t >> 15) + i][j]
#endif
loop:
    /* REFACTOR(weight): loop-depth weight for the inner loop without invariant motion, as in 0x800AC548 */
    do {
        for (j = 0; j < 50; j++) {
            AC724_ROW(j).tag = 0x09000000;
            p = &AC724_ROW(j);
            p->rgbc0 = 0x2E808080;
            k = j - j / m * n;
            D_800EC6F0 = p;
            p->uv0 = D_800EBEB0[k].unk[2] + (D_800EBEB0[k].unk[3] << 8) + (D_800EBEB0[k].unk[0] << 16);
            p->uv1 = D_800EBEB0[k].unk[4] + (D_800EBEB0[k].unk[5] << 8) + ((D_800EBEB0[k].unk[1] + 0x20) << 16);
            p->uv2 = D_800EBEB0[k].unk[6] + (D_800EBEB0[k].unk[7] << 8);
            p->uv3 = D_800EBEB0[k].unk[8] + (D_800EBEB0[k].unk[9] << 8);
        }
    } while (0);
    i++;
    if (i < 2) {
        goto loop;
    }
}
