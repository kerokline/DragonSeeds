#include "common.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
} Unk8008A750;

extern Unk8008A750 gFade;

/* US 0x80014A68 */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    gFade.unk0 = arg0;
    gFade.unk4 = arg1;
    gFade.unk8 = arg2;
    gFade.unkC = arg3;
    gFade.unk6 = 1;
}
