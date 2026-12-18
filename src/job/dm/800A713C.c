#include "common.h"
typedef struct { s16 unk0; s16 unk2; } S;
extern S D_8008A960;
extern s32 D_80092138;
extern s32 D_800AFCC4[];
/* US 0x800A713C (JOB/DM.X) */
void func_800A713C(void) {
    s32 i;
    if (D_8008A960.unk2 != 0) D_8008A960.unk2 = 0;
    i = D_80092138 & 1;
    *(s32 *)&D_8008A960 = D_800AFCC4[i];
}
