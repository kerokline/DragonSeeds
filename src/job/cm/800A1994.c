#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4[2];
    s32 unkC[2][4];
} D_800A84E8_t;

extern s32 D_800A8490;
extern D_800A84E8_t D_800A84E8;

/* US 0x800A1994 (JOB/CM.X) */
void func_800A1994(void) {
    s32 i;

    D_800A8490 = 0;
    D_800A84E8.unk0 = 0;
    for (i = 0; i < 2; i++) {
        D_800A84E8.unk4[i] = 0;
        D_800A84E8.unkC[i][0] = 0;
        D_800A84E8.unkC[i][1] = 0;
        D_800A84E8.unkC[i][2] = 0;
        D_800A84E8.unkC[i][3] = 0;
    }
}
