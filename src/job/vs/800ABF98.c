#include "common.h"

typedef struct {
    u16 unk[10];
} Struct_800EBEB0;

extern u16 *gFxReadPtr;
extern Struct_800EBEB0 D_800EBEB0[];

/* US 0x800ABF98 */
void Fx_ReadUv(s16 arg0) {
    D_800EBEB0[arg0].unk[0] = gFxReadPtr[0];
    D_800EBEB0[arg0].unk[1] = gFxReadPtr[1];
    D_800EBEB0[arg0].unk[2] = gFxReadPtr[2];
    D_800EBEB0[arg0].unk[3] = gFxReadPtr[3];
    D_800EBEB0[arg0].unk[4] = gFxReadPtr[4];
    D_800EBEB0[arg0].unk[5] = gFxReadPtr[5];
    D_800EBEB0[arg0].unk[6] = gFxReadPtr[6];
    D_800EBEB0[arg0].unk[7] = gFxReadPtr[7];
    D_800EBEB0[arg0].unk[8] = gFxReadPtr[8];
    D_800EBEB0[arg0].unk[9] = gFxReadPtr[9];
    gFxReadPtr += 10;
}
