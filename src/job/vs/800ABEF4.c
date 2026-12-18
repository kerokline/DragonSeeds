#include "common.h"

typedef struct {
    u16 unk[10];
} Struct_800EBEB0;

extern u16 *D_800EB8F4;
extern Struct_800EBEB0 D_800EBEB0[];

/* US 0x800ABEF4 */
void func_800ABEF4(s16 arg0) {
    D_800EBEB0[arg0].unk[0] = D_800EB8F4[4];
    D_800EBEB0[arg0].unk[1] = D_800EB8F4[5];
    D_800EBEB0[arg0].unk[2] = D_800EB8F4[6];
    D_800EBEB0[arg0].unk[3] = D_800EB8F4[7];
    D_800EBEB0[arg0].unk[4] = D_800EB8F4[8];
    D_800EBEB0[arg0].unk[5] = D_800EB8F4[9];
    D_800EBEB0[arg0].unk[6] = D_800EB8F4[10];
    D_800EBEB0[arg0].unk[7] = D_800EB8F4[11];
    D_800EBEB0[arg0].unk[8] = D_800EB8F4[12];
    D_800EBEB0[arg0].unk[9] = D_800EB8F4[13];
    D_800EB8F4 += 26;
}
