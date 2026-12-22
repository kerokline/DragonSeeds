#include "common.h"

typedef struct {
    u16 unk[10];
} Struct_800EBEB0;

extern u16 *gFxReadPtr;
extern Struct_800EBEB0 D_800EBEB0[];

/* US 0x800ABEF4 */
void Fx_ReadUvFace(s16 arg0) {
    D_800EBEB0[arg0].unk[0] = gFxReadPtr[4];
    D_800EBEB0[arg0].unk[1] = gFxReadPtr[5];
    D_800EBEB0[arg0].unk[2] = gFxReadPtr[6];
    D_800EBEB0[arg0].unk[3] = gFxReadPtr[7];
    D_800EBEB0[arg0].unk[4] = gFxReadPtr[8];
    D_800EBEB0[arg0].unk[5] = gFxReadPtr[9];
    D_800EBEB0[arg0].unk[6] = gFxReadPtr[10];
    D_800EBEB0[arg0].unk[7] = gFxReadPtr[11];
    D_800EBEB0[arg0].unk[8] = gFxReadPtr[12];
    D_800EBEB0[arg0].unk[9] = gFxReadPtr[13];
    gFxReadPtr += 26;
}
