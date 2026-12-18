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
} Prim;

typedef struct {
    s16 unk[10];
} Struct_800EBEB0;

void func_800ABF98(s16 arg0);

extern u16 *D_800EB8F4;
extern Prim *D_800ECB90[][4];
extern Prim *D_800EC6F0;
extern Struct_800EBEB0 D_800EBEB0[];

/* US 0x800AC8FC */
void func_800AC8FC(s16 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    s16 k;
    Prim *p;
    Struct_800EBEB0 *e;

    for (j = 0; j < 4; j++) {
        if (j == 0) {
            D_800EB8F4 = (u16 *)(arg1 + 0x84C);
        } else if (j == 1) {
            D_800EB8F4 = (u16 *)(arg1 + 0x864);
        } else if (j == 2) {
            D_800EB8F4 = (u16 *)(arg1 + 0x87C);
        } else if (j == 3) {
            D_800EB8F4 = (u16 *)(arg1 + 0x894);
        }
        D_800EB8F4 += 2;
        func_800ABF98(j);
    }
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 4; k++) {
            for (j = 0; j < 16; j++) {
                D_800ECB90[arg0 * 2 + i][k][j].tag = 0x09000000;
                p = &D_800ECB90[arg0 * 2 + i][k][j];
                p->rgbc = 0x2C808080;
                p->uv0 = D_800EBEB0[k].unk[2] + (D_800EBEB0[k].unk[3] << 8) + (D_800EBEB0[k].unk[0] << 16);
                D_800EC6F0 = p;
                p->uv1 = D_800EBEB0[k].unk[4] + (D_800EBEB0[k].unk[5] << 8) + ((D_800EBEB0[k].unk[1] + 0x20) << 16);
                p->uv2 = D_800EBEB0[k].unk[6] + (D_800EBEB0[k].unk[7] << 8);
                p->uv3 = D_800EBEB0[k].unk[8] + (D_800EBEB0[k].unk[9] << 8);
            }
        }
    }
}
